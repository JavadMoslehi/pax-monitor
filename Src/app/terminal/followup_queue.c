#include "service/transaction_flow.h"
#include "app/terminal/followup_queue.h"
#include "app/terminal/terminal.h"
#include "app/tx/transaction.h"
#include "app/config/terminal_config.h"
#include "service/payment_switch.h"
#include "hal/net/hal_network_io.h"
#include "pal/storage/pal_storage.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

#define SLOT_COUNT 32
#define EMPTY 0
#define LIVE 0xa5
#define DONE 0x5a
#define MODE_FILE "FollowMode"

/* Fixed-width, versioned Monitor records. Never persist PIN, track, PAN,
 * voucher secrets, session keys or raw payment packets in either queue. */
typedef struct {
    uint8_t state;
    uint8_t version;
    uint8_t confirmation;
    uint8_t kind;
    uint32_t sequence;
    uint32_t stan;
    uint32_t operator_code;
    hps_datetime_t date;
    char tid[9], rrn[13], amount[13], mobile[12], bill[19], pay[19], sale[20];
    uint32_t check;
} entry_t;

typedef struct {
    int head;
    int space;
    int count;
    uint32_t highest;
    entry_t first;
} inventory_t;

static const char *queue_file(bool confirm)
{
    return confirm ? "Q0220" : "Q0420";
}

static uint32_t checksum(const entry_t *e)
{
    const unsigned char *p = (const unsigned char *)e;
    size_t i;
    uint32_t crc = 0xffffffffu;
    unsigned bit;
    /* Marker is committed separately. CRC detects torn payloads, not tampering. */
    for (i = 1u; i < offsetof(entry_t, check); ++i) {
        crc ^= p[i];
        for (bit = 0u; bit < 8u; ++bit)
            crc = (crc >> 1u) ^ ((crc & 1u) ? 0xedb88320u : 0u);
    }
    return ~crc;
}

static bool same_id(const entry_t *a, const entry_t *b)
{
    return a->stan == b->stan && a->date.year == b->date.year &&
        a->date.month == b->date.month && a->date.day == b->date.day &&
        hps_memcmp(a->tid, b->tid, sizeof(a->tid)) == 0;
}

/* Return -1 on corruption, 1 for an exact retry, 0 otherwise. */
static int inspect(bool confirm, inventory_t *inv, const entry_t *candidate)
{
    file_management *f;
    entry_t e;
    int i, found = 0;
    long bytes;
    hps_zero_obj(*inv);
    inv->head = -1;
    inv->space = -1;
    if (pal_storage_file_exists_status(queue_file(confirm)) == -1) {
        inv->space = 0;
        return 0;
    }
    f = file_management_open_file(queue_file(confirm));
    if (!f) return -1;
    bytes = file_management_get_file_size_on_bytes(f);
    if (bytes < 0 || bytes > (long)(SLOT_COUNT * sizeof(e))) found = -1;
    for (i = 0; found >= 0 && i < bytes / (long)sizeof(e); ++i) {
        if (file_management_read_from_file(f, &e, sizeof(e)) != (int)sizeof(e)) {
            found = -1;
            break;
        }
        if (e.state == DONE || e.state == EMPTY) {
            if (inv->space < 0) inv->space = i;
            continue;
        }
        if (e.state != LIVE || e.version != 1u || e.confirmation != (uint8_t)confirm ||
            e.check != checksum(&e) || e.sequence == 0u || e.tid[8] != 0) {
            found = -1;
            break;
        }
        if (candidate && same_id(candidate, &e)) {
            entry_t copy = *candidate;
            copy.sequence = e.sequence;
            if (checksum(&copy) != e.check) {
                found = -1;
                break;
            }
            found = 1;
        }
        if (e.sequence > inv->highest) inv->highest = e.sequence;
        if (inv->head < 0 || e.sequence < inv->first.sequence) {
            inv->first = e;
            inv->head = i;
        }
        ++inv->count;
    }
    /* A short append was never committed. Only reuse it with an EMPTY marker. */
    if (found >= 0 && bytes % (long)sizeof(e) != 0 &&
        (file_management_read_from_file(f, &e.state, 1) != 1 || e.state != EMPTY))
        found = -1;
    file_management_close_file(f);
    if (inv->space < 0 && i < SLOT_COUNT) inv->space = i;
    return found;
}

static bool write_at(bool confirm, int slot, void *data, int size)
{
    const char *name = queue_file(confirm);
    file_management *f = file_management_open_file(name);
    bool ok;
    if (!f && slot == 0 && pal_storage_file_exists_status(name) == -1)
        f = file_management_create_file(name);
    if (!f) return false;
    ok = file_management_seek_in_file(f, slot * (int)sizeof(entry_t), FILE_SEEK_FROM_START) &&
        file_management_write_in_file(f, data, size) == size;
    file_management_close_file(f);
    return ok;
}

int followup_count(bool confirm)
{
    inventory_t inv;
    return inspect(confirm, &inv, NULL) < 0 ? -1 : inv.count;
}

static int mode = -1;
static bool supported(void)
{
    unsigned char type = terminal_config_get_connection_type();
    return !terminal_config_get_ssl_status() &&
        (type == CONNECTION_TYPE_GPRS || type == CONNECTION_TYPE_WIFI || type == CONNECTION_TYPE_LAN);
}

bool followup_enabled(void)
{
    if (mode < 0) {
        file_management *f = file_management_open_file(MODE_FILE);
        uint8_t value = 0;
        if (!f) {
            if (pal_storage_file_exists_status(MODE_FILE) == -1) mode = 0;
        } else {
            if (file_management_read_from_file(f, &value, 1) == 1 &&
                (value == LIVE || value == DONE)) mode = value == LIVE;
            file_management_close_file(f);
        }
    }
    return mode == 1;
}

static bool worker_busy(void);

bool followup_set_enabled(bool enabled)
{
    uint8_t value = enabled ? LIVE : DONE;
    file_management *f;
    int written;
    if (worker_busy() || terminal_has_pending_transactions() || followup_count(true) != 0 ||
        followup_count(false) != 0 || (enabled && !supported())) return false;
    f = file_management_create_file(MODE_FILE);
    if (!f) return false;
    written = file_management_write_in_file(f, &value, 1);
    file_management_close_file(f);
    mode = -1;
    return written == 1 && followup_enabled() == enabled && mode >= 0;
}

bool followup_allowed(void)
{
    inventory_t inv;
    if (!followup_enabled()) return mode == 0;
    return supported() && !terminal_has_pending_transactions() &&
        inspect(false, &inv, NULL) == 0 && inv.space >= 0 &&
        inspect(true, &inv, NULL) == 0 && inv.space >= 0;
}

bool followup_store(const transaction_t *t, bool confirm)
{
    entry_t e;
    inventory_t inv;
    int result;
    uint8_t mark = LIVE;
    if (!t || !followup_enabled() || t->receipt.is_test || t->reference.stan <= 0 ||
        hps_cstr_length(t->terminal_id) != 8u) return false;
    if (!confirm && !transaction_should_it_be_reversed(t)) return false;
    if (confirm && !transaction_can_confirm(t)) return false;
    hps_zero_obj(e);
    e.version = 1u;
    e.kind = (uint8_t)t->c_iso_msg_type;
    e.confirmation = (uint8_t)confirm;
    e.stan = (uint32_t)t->reference.stan;
    e.date = t->date_time.gregorian;
    hps_cstr_copy(e.tid, sizeof(e.tid), t->terminal_id);
    hps_cstr_copy(e.amount, sizeof(e.amount), t->amount);
    hps_cstr_copy(e.rrn, sizeof(e.rrn), t->reference.rrn);
    switch (transaction_profile(t->c_iso_msg_type)->payload) {
    case FLOW_TOPUP:
        hps_cstr_copy(e.mobile, sizeof(e.mobile), t->service.recharge.mobile_number);
        e.operator_code = t->service.recharge.operator_type;
        break;
    case FLOW_VOUCHER:
        e.operator_code = t->service.recharge.operator_type;
        break;
    case FLOW_BILL:
        hps_cstr_copy(e.bill, sizeof(e.bill), t->service.bill.bill_id);
        hps_cstr_copy(e.pay, sizeof(e.pay), t->service.bill.payment_id);
        break;
    case FLOW_PURCHASE:
        hps_cstr_copy(e.sale, sizeof(e.sale), t->service.purchase.sale_id);
        break;
    default: return false;
    }
    if (inspect(!confirm, &inv, &e) != 0) return false;
    result = inspect(confirm, &inv, &e);
    if (result == 1) return true;
    if (result < 0 || inv.space < 0 || inv.highest == 0xffffffffu) return false;
    e.sequence = inv.highest + 1u;
    e.check = checksum(&e);
    if (!write_at(confirm, inv.space, &e, sizeof(e)) ||
        !write_at(confirm, inv.space, &mark, 1)) return false;
    return inspect(confirm, &inv, &e) == 1;
}

/* A dedicated asynchronous socket never changes g_network_socket. Only the
 * event loop calls this state machine. No sleep, wait loop or foreground UI. */
enum phase { FQ_IDLE, FQ_WRITING, FQ_READING, FQ_ACK };
typedef struct {
    enum phase phase;
    bool confirm;
    int socket;
    int slot;
    unsigned char link;
    uint32_t started;
    uint32_t last[2];
    uint32_t delay[2];
    uint32_t next_scan;
    entry_t entry;
    payment_exchange_t exchange;
    uint8_t frame[1024];
    int position;
    int limit;
} worker_t;
static worker_t worker;

static bool worker_busy(void)
{
    return worker.phase != FQ_IDLE;
}

static bool retire(void)
{
    file_management *f = file_management_open_file(queue_file(worker.confirm));
    entry_t current;
    uint8_t mark = DONE;
    bool ok;
    if (!f) return false;
    ok = file_management_seek_in_file(f, worker.slot * (int)sizeof(current), FILE_SEEK_FROM_START) &&
        file_management_read_from_file(f, &current, sizeof(current)) == (int)sizeof(current);
    file_management_close_file(f);
    if (!ok) return false;
    if (current.state == DONE) return true;
    if (current.state != LIVE || current.sequence != worker.entry.sequence ||
        current.check != worker.entry.check || checksum(&current) != current.check) return false;
    if (!write_at(worker.confirm, worker.slot, &mark, 1)) return false;
    hps_zero_obj(current);
    current.state = DONE;
    (void)write_at(worker.confirm, worker.slot, &current, sizeof(current));
    return true;
}

static void finish(bool ok, uint32_t now)
{
    unsigned q = worker.confirm ? 1u : 0u;
    if (worker.socket >= 0) hal_network_io.socket_close(worker.socket);
    worker.socket = -1;
    worker.last[q] = now;
    worker.delay[q] = ok ? 0u : (worker.delay[q] == 0u ? 5000u :
        (worker.delay[q] < 30000u ? worker.delay[q] * 2u : 60000u));
    LOG_INFO(LOG_MOD_TERMINAL, "FIFO confirm=%d stan=%lu ok=%d elapsed_ms=%lu retry_ms=%lu",
        (int)worker.confirm, (unsigned long)worker.entry.stan, (int)ok,
        (unsigned long)(now - worker.started), (unsigned long)worker.delay[q]);
    hps_secure_zero(worker.frame, sizeof(worker.frame));
    hps_secure_zero(&worker.entry, sizeof(worker.entry));
    worker.phase = FQ_IDLE;
}

static bool known_terminal(const char *tid)
{
    int i;
    if (hps_cstr_equals(tid, terminal_config_get_main_terminal_id()) ||
        hps_cstr_equals(tid, terminal_config_get_charge_terminal_id())) return true;
    for (i = 0; i < terminal_config_get_sub_length_business_id(); ++i)
        if (hps_cstr_equals(tid, terminal_config_get_sub_terminal_id(i))) return true;
    return false;
}

static void restore(transaction_t *t)
{
    const entry_t *e = &worker.entry;
    hps_zero_obj(*t);
    t->c_iso_msg_type = (char)e->kind;
    t->c_iso_msg_type = transaction_followup_kind(t, worker.confirm);
    t->reference.stan = (int)e->stan;
    t->date_time.gregorian = e->date;
    t->result.action_code = -1;
    hps_cstr_copy(t->terminal_id, sizeof(t->terminal_id), e->tid);
    hps_cstr_copy(t->amount, sizeof(t->amount), e->amount);
    hps_cstr_copy(t->reference.rrn, sizeof(t->reference.rrn), e->rrn);
    hps_cstr_copy(t->service.recharge.mobile_number, sizeof(t->service.recharge.mobile_number), e->mobile);
    t->service.recharge.operator_type = (simcard_operator)e->operator_code;
    hps_cstr_copy(t->service.bill.bill_id, sizeof(t->service.bill.bill_id), e->bill);
    hps_cstr_copy(t->service.bill.payment_id, sizeof(t->service.bill.payment_id), e->pay);
    hps_cstr_copy(t->service.purchase.sale_id, sizeof(t->service.purchase.sale_id), e->sale);
}

static bool begin(void)
{
    transaction_t request;
    hps_byte_buffer_t buf;
    bool lan = worker.link == CONNECTION_TYPE_LAN;
    const char *ip = lan ? g_terminal_network_settings.lan.host_ip : g_terminal_network_settings.gprs.host_ip;
    unsigned short port = lan ? g_terminal_network_settings.lan.host_port : g_terminal_network_settings.gprs.host_port;
    if (!known_terminal(worker.entry.tid) || !terminal_config_has_working_keys() ||
        !port || !ip[0] || !hal_network_io.async_open) return false;
    if (worker.link == CONNECTION_TYPE_GPRS &&
        hal_network_io.get_route() != hal_network_io.cellular_route) return false;
    if (worker.link == CONNECTION_TYPE_WIFI &&
        hal_network_io.get_route() != hal_network_io.wifi_route) return false;
    restore(&request);
    hps_zero_obj(worker.exchange);
    if (hps_byte_buffer_init(&buf, worker.frame + 2, sizeof(worker.frame) - 2u) != HPS_OK ||
        !transaction_flow_encode(&worker.exchange, &request, &buf) ||
        !buf.length || buf.length > 1000u) return false;
    worker.frame[0] = (uint8_t)(buf.length >> 8u);
    worker.frame[1] = (uint8_t)buf.length;
    worker.position = 0;
    worker.limit = (int)buf.length + 2;
    worker.socket = hal_network_io.async_open(ip, port, lan);
    if (worker.socket < 0) return false;
    worker.phase = FQ_WRITING;
    return true;
}

static bool accepted(void)
{
    transaction_t response;
    restore(&response);
    return transaction_flow_decode(&worker.exchange, &response, worker.frame + 2, worker.limit - 2) &&
        response.result.action_code == 0 && response.result.communication_error == COMM_ERR_SUCCESSFUL;
}

void followup_poll(bool link_ready)
{
    inventory_t inv;
    int i, n, left;
    uint32_t now;
    if (!followup_enabled()) return;
    now = hal_network_io.time_ms();
    if (worker.phase == FQ_ACK) {
        if ((uint32_t)(now - worker.next_scan) < 500u) return;
        worker.next_scan = now;
        if (retire()) finish(true, now);
        return;
    }
    if (!link_ready) {
        if (worker_busy()) finish(false, now);
        return;
    }
    if (worker.phase == FQ_IDLE) {
        if (!supported() || terminal_has_pending_transactions() ||
            (uint32_t)(now - worker.next_scan) < 1000u) return;
        worker.next_scan = now;
        for (i = 0; i < 2; ++i) {
            unsigned q;
            worker.confirm = !worker.confirm;
            q = worker.confirm ? 1u : 0u;
            if ((uint32_t)(now - worker.last[q]) < worker.delay[q]) continue;
            if (inspect(worker.confirm, &inv, NULL) < 0 || !inv.count) continue;
            worker.entry = inv.first;
            worker.slot = inv.head;
            worker.link = terminal_config_get_connection_type();
            worker.started = now;
            worker.socket = -1;
            if (!begin()) finish(false, now);
            return;
        }
        return;
    }
    if (!supported() || worker.link != terminal_config_get_connection_type() ||
        (uint32_t)(now - worker.started) >= 30000u) {
        finish(false, now);
        return;
    }
    left = worker.limit - worker.position;
    n = hal_network_io.async_transfer(worker.socket, worker.frame + worker.position, left,
                                      worker.phase == FQ_WRITING);
    if (n < 0 || n > left) {
        finish(false, now);
        return;
    }
    worker.position += n;
    if (worker.position != worker.limit) return;
    if (worker.phase == FQ_WRITING) {
        worker.phase = FQ_READING;
        worker.position = 0;
        worker.limit = 2;
    } else if (worker.limit == 2) {
        int length = (int)worker.frame[0] * 256 + worker.frame[1];
        if (length <= 0 || length > 1000) finish(false, now);
        else worker.limit = length + 2;
    } else if (accepted()) {
        hal_network_io.socket_close(worker.socket);
        worker.socket = -1;
        worker.phase = FQ_ACK;
        worker.next_scan = now - 500u;
    } else finish(false, now);
}
