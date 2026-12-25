#include <assert.h>
#include <pthread.h>
#include <sched.h>
#include "service/payment_switch.h"
#include "service/payment_exchange.h"
#include "hal/net/hal_exchange_lock.h"
#include "pal/posix/pal_posix_sync.h"
#include "hal/net/hal_net.h"
#include "app/config/terminal_config.h"
#include "app/tx/transaction.h"
#include "app/ui/app_ui.h"

/* A second, synthetic wire format. No ECD or PAX objects are linked. */
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static hps_lock_t gate;
static int pending;
static int mode;
static unsigned count;
int g_network_socket = 7;

const hps_lock_t *hal_exchange_lock(void) { return &gate; }
bool hal_net_temporary_dial(void) { return false; }
unsigned char terminal_config_get_connection_type(void) { return CONNECTION_TYPE_LAN; }
unsigned char terminal_config_get_ssl_status(void) { return 0; }
bool ui_show_dialog(int kind, int n, ...) { (void)kind; (void)n; return false; }
int mdm_send(unsigned char *p, int n) { (void)p; (void)n; assert(0); return 0; }
int mdm_recv(unsigned char *p, unsigned short *n) { (void)p; (void)n; assert(0); return 0; }

static int pack(payment_exchange_t *ctx, hps_byte_buffer_t *b, transaction_t *tx)
{
    assert(!ctx->request_ready);
    ctx->tx_stan = tx->reference.stan;
    ctx->request_ready = true;
    return hps_byte_buffer_append_fill(b, (uint8_t)ctx->tx_stan, 1) == HPS_OK ? 1 : -1;
}

static int unpack(payment_exchange_t *ctx, const unsigned char *p, int n, transaction_t *tx)
{
    (void)tx;
    assert(n == 1);
    ctx->rx_stan = p[0];
    return 0;
}

static bool matches(const payment_exchange_t *ctx) { return ctx->rx_stan == ctx->tx_stan; }
static void trace_frame(const char *name, bool rx, bool framed, const uint8_t *p, size_t n)
{
    (void)name; (void)rx; (void)p;
    assert(framed && n == 3);
}
const payment_switch_t payment_switch = { 1, 2, NULL, pack, unpack, matches, trace_frame, NULL };

int net_send_raw(int fd, net_transport_proto proto, const unsigned char *p, int n)
{
    assert(fd == 7 && proto == NET_PROTO_TCP && n == 3 && p[0] == 0 && p[1] == 1);
    pending = p[2];
    sched_yield();
    return mode == 1 ? 2 : 3;
}

bool transaction_save_in_last_transaction_file(transaction_t *tx)
{
    assert(tx->reference.stan == pending);
    ++count;
    return true;
}

int net_recv_framed(int fd, net_transport_proto proto, unsigned char *p, int n)
{
    (void)fd; (void)proto;
    assert(n >= 3);
    p[0] = 0;
    p[1] = mode == 2 ? 2 : 1;
    p[2] = (unsigned char)(pending + (mode == 3));
    return mode == 4 ? -13 : 3;
}

static void *worker(void *arg)
{
    transaction_t tx = {0};
    tx.c_iso_msg_type = isoSale;
    int i;
    tx.reference.stan = *(int *)arg;
    for (i = 0; i < 1000; ++i) assert(net_send_in_background(&tx));
    return NULL;
}

bool terminal_has_pending_transactions(void) { return false; }
int main(void)
{
    pthread_t threads[4];
    int ids[] = {7, 12, 81, 93};
    transaction_t tx = {0};
    tx.c_iso_msg_type = isoSale;
    int i;
    assert(!net_send_in_background(&tx));
    assert(count == 0);
    assert(pal_posix_lock_bind(&gate, &mutex) == HPS_OK);
    for (mode = 1; mode <= 4; ++mode) {
        assert(!net_send_in_background(&tx));
        assert(tx.result.communication_error == (mode == 1 ? COMM_ERR_SENDINGFAILED :
            mode == 4 ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_BADFORMAT));
    }
    assert(count == 3);
    mode = 0;
    for (i = 0; i < 4; ++i) assert(pthread_create(&threads[i], NULL, worker, &ids[i]) == 0);
    for (i = 0; i < 4; ++i) assert(pthread_join(threads[i], NULL) == 0);
    assert(count == 4003);
    return 0;
}
