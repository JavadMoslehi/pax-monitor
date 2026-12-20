#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "app/terminal/followup_queue.h"
#include "app/terminal/terminal.h"
#include "app/config/terminal_config.h"
#include "service/payment_switch.h"
#include "hal/net/hal_network_io.h"
#include "pal/storage/pal_storage.h"

static FILE *stream;
static file_management file;
static int partial, tls, mismatch, sent, index_rx, last_stan;
static uint32_t clock_ms;
network_settings_t g_terminal_network_settings;
transaction_settings_t g_terminal_transaction_settings;
static int dispatches;
void terminal_confirmation_of_financial_send(transaction_t *t)
{
    assert(t->c_iso_msg_type == isoDirectCharge);
    ++dispatches;
}
int pal_storage_file_exists_status(const char *path)
{
    FILE *p = fopen(path,"rb");
    if (!p) return -1;
    fclose(p);
    return 0;
}
file_management *file_management_create_file(const char *name)
{
    stream = fopen(name,"wb+");
    return stream ? &file : NULL;
}
file_management *file_management_open_file(const char *name)
{
    stream = fopen(name,"rb+");
    return stream ? &file : NULL;
}
void file_management_close_file(file_management *f) { assert(f == &file); fclose(stream); }
long file_management_get_file_size_on_bytes(file_management *f)
{
    long size;
    assert(f == &file);
    fseek(stream,0,SEEK_END);
    size = ftell(stream);
    rewind(stream);
    return size;
}
int file_management_seek_in_file(file_management *f,int offset,file_seek origin)
{
    assert(f == &file && origin == FILE_SEEK_FROM_START);
    return fseek(stream,offset,SEEK_SET) == 0;
}
int file_management_read_from_file(file_management *f,void *buf,int n)
{ assert(f == &file); return (int)fread(buf,1,n,stream); }
int file_management_write_in_file(file_management *f,void *buf,int n)
{ assert(f == &file); return (int)fwrite(buf,1,partial ? n/2 : n,stream); }
bool terminal_has_pending_transactions(void) { return false; }
unsigned char terminal_config_get_connection_type(void) { return CONNECTION_TYPE_LAN; }
unsigned char terminal_config_get_ssl_status(void) { return tls; }
char *terminal_config_get_main_terminal_id(void) { return "12345678"; }
char *terminal_config_get_charge_terminal_id(void) { return ""; }
int terminal_config_get_sub_length_business_id(void) { return 0; }
char *terminal_config_get_sub_terminal_id(int i) { (void)i; return ""; }
bool terminal_config_has_working_keys(void) { return true; }
static uint32_t ticks(void) { return clock_ms; }
static int open_socket(const char *ip,unsigned short port,int lan)
{ assert(*ip && port && lan); index_rx = 0; return 3; }
static int close_socket(int fd) { assert(fd == 3); return 0; }
static int transfer(int fd,unsigned char *p,int n,int sending)
{
    static const unsigned char reply[] = {0,1,42};
    assert(fd == 3 && n > 0);
    if (!sending) *p = reply[index_rx++];
    return 1;
}
const hal_network_io_t hal_network_io = {.time_ms=ticks,.async_open=open_socket,
    .socket_close=close_socket,.async_transfer=transfer};
static int pack(payment_exchange_t *x,hps_byte_buffer_t *b,transaction_t *t)
{
    (void)x;
    assert(t->c_iso_msg_type == (t->reference.stan == 3 ? isoTopupReversal : isoTopupConfirm));
    assert(!strcmp(t->service.recharge.mobile_number,"09120000000"));
    assert(!t->card.track2[0]);
    ++sent;
    last_stan = t->reference.stan;
    b->data[0] = 9;
    b->length = 1;
    return 1;
}
static int unpack(payment_exchange_t *x,const unsigned char *p,int n,transaction_t *t)
{ (void)x; assert(n == 1 && *p == 42); t->result.action_code = 0; return 1; }
static bool matches(const payment_exchange_t *x) { (void)x; return !mismatch; }
const payment_switch_t payment_switch = {.pack=pack,.unpack=unpack,.matches=matches};
static void poll_steps(int count)
{
    while (count-- > 0) { clock_ms += 100; followup_poll(true); }
}
int main(int argc,char **argv)
{
    transaction_t t = {0};
    int i;
    (void)argv;
    strcpy(g_terminal_network_settings.lan.host_ip,"127.0.0.1");
    g_terminal_network_settings.lan.host_port = 9000;
    t.c_iso_msg_type = isoDirectCharge;
    strcpy(t.terminal_id,"12345678");
    strcpy(t.service.recharge.mobile_number,"09120000000");
    strcpy(t.card.track2,"FAKE_TRACK_SENTINEL");
    for (i=0;i<2;++i) {
        g_terminal_transaction_settings.sending_confirmation_before_paper_recipt_status = i;
        dispatches = 0;
        transaction_send_confirmation_before_reciept(&t);
        assert(dispatches == i);
        transaction_send_confirmation_after_reciept(&t);
        assert(dispatches == 1);
    }
    t.reference.stan = 1;
    t.result.communication_error = COMM_ERR_SUCCESSFUL;
    if (argc == 1) {
        assert(!followup_enabled());
        tls = 1;
        assert(!followup_set_enabled(true));
        tls = 0;
        assert(followup_set_enabled(true));
        assert(!followup_store(&t,true));
        strcpy(t.reference.rrn,"123456789012");
        assert(!followup_store(&t,false));
        partial = 1;
        assert(!followup_store(&t,true));
        partial = 0;
        assert(followup_store(&t,true) && followup_store(&t,true));
        t.reference.stan = 2;
        assert(followup_store(&t,true));
        t.reference.stan = 3;
        t.result.action_code = -1;
        t.result.communication_error = COMM_ERR_RECEIVETIMEOUT;
        assert(followup_store(&t,false));
        assert(!followup_set_enabled(false) && !sent);
        return 0;
    }
    assert(followup_enabled() && followup_count(true)==2 && followup_count(false)==1);
    mismatch = 1;
    poll_steps(17);
    assert(last_stan == 1 && followup_count(true)==2);
    mismatch = 0;
    poll_steps(12);
    assert(last_stan == 3 && !followup_count(false));
    poll_steps(50);
    assert(last_stan == 1 && followup_count(true)==1);
    poll_steps(20);
    assert(last_stan == 2 && !followup_count(true));
    assert(followup_set_enabled(false) && followup_set_enabled(true));
    strcpy(t.reference.rrn,"123456789012");
    for (i=1;i<=32;++i) {
        t.reference.stan = i;
        assert(followup_store(&t,true));
    }
    t.reference.stan = 33;
    assert(!followup_allowed() && !followup_store(&t,true));
    stream = fopen("Q0220","rb+");
    fseek(stream,1,SEEK_SET);
    fputc(2,stream);
    fclose(stream);
    assert(followup_count(true)<0 && !followup_allowed());
    return 0;
}
