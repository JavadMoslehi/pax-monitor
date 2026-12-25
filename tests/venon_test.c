/* Host-only test. Fake device, storage and switch replies, no external I/O. */
#include "app/menu/menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "app/tx/transaction.h"
#include "app/tx/transaction_storage.h"
#include "app/ecd/ecd_switch_codec.h"
#include "app/ecd/ecd_iso8583_profile.h"
#include "service/transaction_flow.h"
#include "hps/iso8583/iso8583_engine.h"
#include "pal/device/pal_system.h"

network_settings_t g_terminal_network_settings;
static unsigned char disk[8192];
static file_management handle;

int file_management_write_in_file(file_management *f, void *p, int n) {
    assert(f == &handle && n > 0 && (size_t)n <= sizeof(disk));
    memcpy(disk,p,n);
    return n;
}
int file_management_read_from_file(file_management *f, void *p, int n) {
    assert(f == &handle && n > 0 && (size_t)n <= sizeof(disk));
    memcpy(p,disk,n);
    return n;
}
hps_status_t pal_system_read_serial_number(char *s, size_t n) {
    assert(n >= 13); strcpy(s,"123456789012"); return HPS_OK;
}
unsigned char terminal_config_get_connection_type(void) { return CONNECTION_TYPE_LAN; }
char *terminal_config_get_main_terminal_id(void) { return "12345678"; }
bool terminal_config_has_working_keys(void) { return true; }
int terminal_config_get_mac_key(char *s,int n) {
    assert(n >= 33); memset(s,'1',32); s[32]=0; return 0;
}
int terminal_config_management_stan(void) { assert(0); return 0; }
static int stan;
int terminal_config_next_stan(void) { return ++stan; }
bool terminal_config_save_file(void) { assert(0); return false; }
bool terminal_config_install_working_keys(const char *a,const char *b,const char *c) {
    (void)a; (void)b; (void)c; assert(0); return false;
}
#define FORBID_SETTER(name) void terminal_config_set_main_##name(char *s) { (void)s; assert(0); }
FORBID_SETTER(terminal_id)
FORBID_SETTER(merchant_id)
FORBID_SETTER(merchant_name)
FORBID_SETTER(merchant_phone_number)
FORBID_SETTER(merchant_postal_code)

static payment_exchange_t exchange;
static void check_request(transaction_t *t, const char *mti, const char *proc,
                          const char *func, const char *de48)
{
    uint8_t bytes[1024];
    hps_byte_buffer_t b = { bytes,sizeof(bytes),0 };
    iso8583_dto_t msg;
    char field[64];
    bool initial = !strcmp(mti,"0100") || !strcmp(mti,"0200");
    assert(transaction_flow_encode(&exchange,t,&b));
    assert(b.length > 5 && bytes[0]==0x60);
    assert(iso8583_message_unpack(&msg,hps_bytes_view_make(bytes+5,b.length-5),
                                  &ecd_iso8583_request_profile)==HPS_OK);
    assert(iso8583_get_mti(&msg,field) && !strcmp(field,mti));
    assert(iso8583_get_str(&msg,3,field,sizeof(field))==6 && !strcmp(field,proc));
    if (t->c_iso_msg_type==isoVenonRegister) assert(!iso8583_has_field(&msg,4));
    else assert(iso8583_get_str(&msg,4,field,sizeof(field))==12 && !strcmp(field,t->amount));
    assert(iso8583_get_str(&msg,62,field,sizeof(field))>=5 && !strncmp(field+2,func,3));
    assert(iso8583_has_field(&msg,48)==(de48!=NULL));
    if (de48) assert(iso8583_get_str(&msg,48,field,sizeof(field))==strlen(de48) && !strcmp(field,de48));
    assert(iso8583_has_field(&msg,2) && iso8583_has_field(&msg,64));
    assert(iso8583_has_field(&msg,35)==initial && iso8583_has_field(&msg,52)==initial);
    assert(iso8583_has_field(&msg,37)==(!strcmp(mti,"0220")));
    if (t->c_iso_msg_type==isoVenonRegister) {
        static const unsigned fields[]={2,3,11,12,13,22,24,25,35,41,48,49,52,62,64};
        size_t i;
        for (i=0;i<sizeof(fields)/sizeof(fields[0]);++i)
            assert(iso8583_has_field(&msg,fields[i]));
    }
    assert(msg.count == (initial ? (de48 && t->c_iso_msg_type!=isoVenonRegister ? 16 : 15) : (!strcmp(mti,"0220") ? 15 : 14)));
}

static bool reply(transaction_t *t, const char *mti, const char *proc, const char *stan,
                  const char *tid, const char *rc, const char *offer, const char *rrn)
{
    uint8_t bytes[1024] = {0x60,1,0x29,1,0x29};
    hps_byte_buffer_t out = {bytes+5,sizeof(bytes)-5,0};
    iso8583_dto_t m;
    iso8583_init(&m);
    assert(iso8583_message_set_mti(&m,mti));
    assert(iso8583_put_str(&m,3,proc) && iso8583_put_str(&m,4,"000000100000"));
    assert(iso8583_put_str(&m,11,stan) && iso8583_put_str(&m,39,rc) && iso8583_put_str(&m,41,tid));
    if (rrn) assert(iso8583_put_str(&m,37,rrn));
    if (offer) assert(iso8583_put_str(&m,48,offer));
    assert(iso8583_message_pack(&out,&m,&ecd_iso8583_response_profile)==HPS_OK);
    return transaction_flow_decode(&exchange,t,bytes,(int)out.length+5);
}

static transaction_t sample(void)
{
    transaction_t t={0};
    t.c_iso_msg_type=isoVenonInquiry;
    t.reference.stan=123;
    t.date_time.gregorian.year=2026;
    t.date_time.gregorian.month=12;
    t.date_time.gregorian.day=23;
    strcpy(t.terminal_id,"12345678");
    strcpy(t.card.track2,"1234567890123456=3012101000000000");
    strcpy(t.card.encrypted_pin,"1111111111111111");
    strcpy(t.amount,"000000100000");
    return t;
}

/* Verify the actual legacy bytes as well as a round trip. In particular,
 * nonzero padding in the runtime type must never reach the record. */
static void check_storage_layout(void)
{
    static const char expected[]="V2123456789012";
    transaction_t t=sample(), stored={0};
    size_t i, n=(size_t)transaction_storage_size();
    assert(n>=sizeof(expected) && n<=sizeof(disk));
    t.c_iso_msg_type=isoVenonPurchase;
    strcpy(t.amount,"999999999999");
    memset(&t.service.venon,0x5a,sizeof(t.service.venon));
    t.service.venon.market='2';
    strcpy(t.service.venon.credit,"123456789012");
    assert(transaction_storage_write_pending(&handle,&t)==(int)n);
    for(i=0;i+sizeof(expected)<=n;++i) {
        if(!memcmp(disk+i,expected,sizeof(expected))) break;
    }
    assert(i+sizeof(expected)<=n);
    assert(transaction_storage_read(&handle,&stored)==(int)n);
    assert(stored.service.venon.market=='2');
    assert(!strcmp(stored.service.venon.credit,"123456789012"));
    disk[i+sizeof(expected)-1]='9';
    assert(transaction_storage_read(&handle,&stored)==0);
    disk[i+sizeof(expected)-1]=0;
    disk[i]='X';
    assert(transaction_storage_read(&handle,&stored)==0);
    printf("PASS storage: venon_t=%zu, slot=%zu, record=%zu, offset=%zu\n",
           sizeof(venon_t),sizeof(expected),n,i);
}

static void scenario(const char *offer, bool use, const char *de48, const char *paid)
{
    transaction_t t=sample(), stored={0};
    char card[13];
    assert(!transaction_is_financial_type(&t));
    check_request(&t,"0100","100111","108",NULL);
    assert(reply(&t,"0110","100111","000123","12345678","00",offer,NULL));
    assert(t.result.action_code==0 && !transaction_can_confirm(&t));
    assert(venon_select_credit(&t.service.venon,t.amount,use));
    assert(venon_paid_amount(&t.service.venon,t.amount,card) && !strcmp(paid,card));
    t.c_iso_msg_type=isoVenonPurchase;
    t.reference.stan=124;
    assert(transaction_is_financial_type(&t));
    check_request(&t,"0200","100112","282",de48);
    t.result.communication_error=COMM_ERR_RECEIVETIMEOUT;
    assert(transaction_should_it_be_reversed(&t) && !transaction_can_confirm(&t));
    assert(transaction_storage_write_pending(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    assert(!strstr(stored.card.track2,"3012101") && strcmp(stored.card.encrypted_pin,t.card.encrypted_pin));
    stored.c_iso_msg_type=transaction_followup_kind(&stored,false);
    check_request(&stored,"0420","100112","400",de48);
    assert(reply(&stored,"0430","100112","000124","12345678","00",NULL,NULL));
    check_request(&t,"0200","100112","282",de48);
    assert(reply(&t,"0210","100112","000124","12345678","00",NULL,"123456789123"));
    assert(transaction_can_confirm(&t) && !transaction_should_it_be_reversed(&t));
    assert(transaction_storage_write_pending(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    stored.c_iso_msg_type=transaction_followup_kind(&stored,true);
    check_request(&stored,"0220","100112","215",de48);
    assert(reply(&stored,"0230","100112","000124","12345678","00",NULL,"123456789123"));
    assert(transaction_storage_write(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    assert(!strcmp(stored.card.track2,"123456******3456="));
    assert(stored.service.venon.market==t.service.venon.market);
    assert(!strcmp(stored.service.venon.credit,t.service.venon.credit));
}
/* Exercise the customer controller, transaction_send and transport together.
 * The UI, device, file system and switch are in-memory test doubles. */
#include "app/customer/customer_flow.h"
#include "app/i18n/text.h"
#include "hal/net/hal_exchange_lock.h"
#include "app/terminal/followup_queue.h"
#include <stdarg.h>

enum fault { NORMAL, DECLINED, TIMEOUT, SHORT_WRITE, DISK_FULL, SAVE_FAILED, BAD_OFFER, PENDING, DUPLICATE, BAD_PHONE, BAD_CODE, CANCEL_PHONE, CANCEL_CODE, CANCEL_PIN, NO_STAN };
static enum fault fault;
static int registrations, receipts, print_prompt, duplicate_prompt, input_count;
static bool registering;
#ifndef RELEASE
unsigned int log_mod_to_id(unsigned int m) { return m; }
bool hps_log_should_emit(unsigned int m,unsigned char l,int s,int f) { return false; }
void debug_log_emit(unsigned char l,unsigned int m,const char *s,const char *f,long n,const char *fmt,...) { assert(0); }
void debug_log_hex(unsigned char l,unsigned int m,const char *s,const char *f,long n,const char *title,const void *data,size_t len) { assert(0); }
void transaction_debug_at(const char *s,const transaction_t *tx,const char *file,const char *func,long line) { assert(!registering); }
enum terminal_debug_followup terminal_config_debug_current(void) { return TERMINAL_DEBUG_OFF; }
void terminal_config_debug_end(void) {}
void terminal_config_debug_begin(void) {}
bool terminal_config_debug_hold_active(void) { return false; }
#endif
static int inquiries, debits, encryptions, has_file, confirm, key;
static char selected[16];
Timer g_menu_timer;
bool m_force_disconnect;
int g_network_socket;
static hps_lock_t test_lock;

const hps_lock_t *hal_exchange_lock(void) { return &test_lock; }
bool followup_allowed(void) { return true; }
bool terminal_has_pending_transactions(void) { return has_file || fault==PENDING; }
file_management *file_management_open_file(const char *name) { (void)name; return has_file ? &handle : NULL; }
file_management *file_management_create_file(const char *name) {
    (void)name;
    if(fault==DISK_FULL) return NULL;
    has_file=1;
    return &handle;
}
void file_management_close_file(file_management *f) { assert(f==&handle); }
bool terminal_config_save_stan(void) { return fault!=NO_STAN && (fault!=SAVE_FAILED || stan!=124); }
unsigned char terminal_config_get_ssl_status(void) { return 0; }
unsigned char terminal_config_get_customer_reciept_status(void) { return 1; }
void terminal_get_date_time(hps_datetime_t *d) { *d=sample().date_time.gregorian; }
void timer_start(Timer *t) { assert(t==&g_menu_timer); }
void keyboard_clear_buffer(void) {}
char keyboard_wait_for_key(Timer *t,const char *keys,unsigned short poll) {
    (void)t; (void)keys; (void)poll; return (char)key;
}
void screen_get_size(int *w,int *h) { *w=128;*h=64; }
int display_gif_start(int x,int y,char *s) { (void)x; (void)y; (void)s; return 0; }
int display_gif_stop(int id) { (void)id; return 0; }
const char *text_get(text_id_t id) {
    if(id==TXT_ID_VENON_ALREADY_REGISTERED) ++duplicate_prompt;
    if(id==TXT_ID_VENON) return "Venon";
    if(id==TXT_ID_VENON_REGISTER) return "Register";
    if(id==TXT_ID_PURCHASE) return "Purchase";
    return "test";
}
sharing g_terminal_sharings[5];
void font_convert_legacy_text(char *s,int32_t n,bool reverse) { assert(0); }
void timer_set_time_out(Timer *t,unsigned short n) { t->timeout=n; }
unsigned short timer_get_time_out(Timer *t) { return t->timeout; }

extern menu_result test_enter_venon(void);
extern unsigned int test_menu_usage(void);
static int choice;
menu_result_t ui_show_menu(menu_t *menu) {
    assert(g_menu_timer.timeout==5 SECONDS);
    assert(!strcmp(menu->title,"Venon") && menu->submenu.length==2);
    assert(!strcmp(menu->submenu.data[0]->title,"Register"));
    assert(!strcmp(menu->submenu.data[1]->title,"Purchase"));
    if (!choice) return MENU_STAY;
    menu->selected_index=choice;
    return menu_action(menu_get_submenu(menu));
}
bool ui_show_dialog(int type,int count,...) {
    if(type==DIALOG_CANCEL_OK) {
        if(registering) { assert(count==2); ++print_prompt; return confirm; }
        va_list args;
        assert(count==2);
        va_start(args,count);
        (void)va_arg(args,const char *);
        assert(!strcmp(va_arg(args,char *),key==KBD_KEY1 ? "70,000" : "100,000"));
        va_end(args);
        return confirm;
    }
    return true;
}
bool ui_show_communication_error(int err,int print) { (void)err;(void)print;return true; }
bool ui_show_transaction_error2(transaction_t *t,int print) { (void)t;(void)print;return true; }
unsigned char screen_is_color(void) { return 1; }
void screen_clear(void) {}
int show_message_box(const char *title,const char *msg,unsigned char t,icon_position_t pos,int dialog) { return 0; }
bool ui_get_number_range(char *s,size_t min,size_t max,int line,bool dot,bool group,bool reject_zero) {
    assert(registering && min==max && !dot && !group && !reject_zero);
    if (++input_count==1) {
        assert(max==11);
        strcpy(s,fault==BAD_PHONE?"08123456789":"09123456789");
        return fault!=CANCEL_PHONE;
    }
    assert(input_count==2 && max==10);
    strcpy(s,fault==BAD_CODE?"0012345678":"0012345679");
    return fault!=CANCEL_CODE;
}
bool receipt_print_transaction(transaction_t *t,int copy) {
    assert(registering && t->c_iso_msg_type==isoVenonRegister && transaction_is_successful(t));
    assert(!t->amount[0] && !t->service.venon_registration.mobile[0] &&
           !t->service.venon_registration.national_code[0] && !t->card.encrypted_pin[0]);
    assert(t->reference.stan==123 && !strcmp(t->reference.rrn,"100000000001"));
    ++receipts;
    return true;
}
bool ui_get_amount(char *a,bool market) { if(choice) assert(g_menu_timer.timeout==30 SECONDS); (void)market; strcpy(a,"000000100000");return true; }
bool ui_get_merchant_id_and_terminal_id_from_user(char *tid,char *mid,char pass) {
    (void)pass; strcpy(tid,"12345678");strcpy(mid,"000000000000001");return true;
}
bool cust_check_printer_paper(void) { return true; }
bool cust_check_trans_limit(transaction_t *t) { (void)t; return true; }
void cust_customer_reset(void) {}
bool cust_get_pin(bool second,char *amount) { assert(!registering || (second && !amount && input_count==2));return fault!=CANCEL_PIN; }
void customer_initialize_transaction(transaction_t *t,char kind) {
    transaction_t card=sample();
    assert(kind==(registering?isoVenonRegister:isoVenonInquiry));
    t->c_iso_msg_type=kind;
    t->card=card.card;
    t->date_time=card.date_time;
    t->result.action_code=-1;
    t->reference.stan=terminal_config_next_stan();
    strcpy(t->card.encrypted_pin,"1234");
}
void common_encrypt_pin(transaction_t *t) {
    assert(t->c_iso_msg_type==(registering?isoVenonRegister:isoVenonInquiry));
    ++encryptions;
    strcpy(t->card.encrypted_pin,"1111111111111111");
}
customer_transaction_result_t customer_execute_transaction(transaction_t *t,int connected,bool retry) {
    assert(!retry && !connected && t->reference.stan==124 && !t->reference.rrn[0]);
    assert(t->c_iso_msg_type==isoVenonPurchase && t->result.action_code==-1);
    transaction_send(t,connected);
    if(fault==TIMEOUT || fault==SHORT_WRITE) assert(transaction_should_it_be_reversed(t));
    return CUSTOMER_TRANSACTION_HANDLED;
}
int net_connect(void) { return 1; }
void net_disconnect(void) {}
bool hal_net_temporary_dial(void) { return false; }
int mdm_send(unsigned char *p,int n) { (void)p;(void)n;assert(0);return 0; }
int mdm_recv(unsigned char *p,unsigned short *n) { (void)p;(void)n;assert(0);return 0; }
int net_send_raw(int sock,net_transport_proto proto,const unsigned char *data,int n) {
    iso8583_dto_t m;
    char mti[5];
    (void)sock;(void)proto;
    assert(n>7);
    assert(iso8583_message_unpack(&m,hps_bytes_view_make(data+7,n-7),&ecd_iso8583_request_profile)==HPS_OK);
    assert(iso8583_get_mti(&m,mti));
    if(registering) {
        char field[32];
        assert(!strcmp(mti,"0100") && !has_file && !debits && !inquiries && ++registrations==1);
        assert(!iso8583_has_field(&m,4) && iso8583_has_field(&m,52));
        assert(iso8583_get_str(&m,3,field,sizeof(field))==6 && !strcmp(field,"100110"));
        assert(iso8583_get_str(&m,48,field,sizeof(field))==22 && !strcmp(field,"09123456789|0012345679"));
        return fault==SHORT_WRITE ? n-1 : n;
    }
    if(!strcmp(mti,"0100")) {
        assert(!has_file && !debits && !iso8583_has_field(&m,48));
        ++inquiries;
    } else {
        assert(!strcmp(mti,"0200") && has_file && inquiries==1);
        assert(iso8583_get_str(&m,48,selected,sizeof(selected)));
        ++debits;
        if(fault==SHORT_WRITE) return n-1;
    }
    return n;
}
int net_recv_framed(int sock,net_transport_proto proto,unsigned char *bytes,int cap) {
    iso8583_dto_t m;
    hps_byte_buffer_t b={bytes+7,(size_t)cap-7,0};
    (void)sock;(void)proto;
    if((debits || registering) && fault==TIMEOUT) return -13;
    iso8583_init(&m);
    assert(iso8583_message_set_mti(&m,debits?"0210":"0110"));
    assert(iso8583_put_str(&m,3,registering?"100110":debits?"100112":"100111"));
    assert(iso8583_put_str(&m,11,debits?"000124":"000123"));
    assert(iso8583_put_str(&m,37,debits?"100000000002":"100000000001"));
    assert(iso8583_put_str(&m,39,fault==DUPLICATE?"02":fault==DECLINED?"51":"00"));
    assert(iso8583_put_str(&m,41,"12345678"));
    if(!debits && !registering) assert(iso8583_put_str(&m,48,fault==BAD_OFFER?"2|bad":"2|30000"));
    assert(iso8583_message_pack(&b,&m,&ecd_iso8583_response_profile)==HPS_OK);
    bytes[0]=(unsigned char)((b.length+5)>>8);
    bytes[1]=(unsigned char)(b.length+5);
    bytes[2]=0x60;
    return (int)b.length+7;
}

static void checkout(enum fault f,int k,int consent,int expected)
{
    customer_result_t result;
    fault=f; key=k; confirm=consent;
    test_lock=hps_lock_single_owner();
    inquiries=debits=encryptions=has_file=0;
    stan=122;
    result=customer_venon_purchase();
    assert(inquiries==(f==PENDING?0:1) && encryptions==inquiries);
    assert(debits==expected && has_file==expected);
    if (expected) assert(!strcmp(selected,k==KBD_KEY1?"2|30000":"2|0"));
    assert((result==CUSTOMER_OK)==(expected && f==NORMAL));
}

static void register_user(enum fault f,int print,int sends)
{
    customer_result_t result;
    fault=f; confirm=print; registering=true;
    test_lock=hps_lock_single_owner();
    registrations=receipts=print_prompt=duplicate_prompt=input_count=0;
    inquiries=debits=encryptions=has_file=0;
    stan=122;
    result=customer_venon_register();
    assert((result==CUSTOMER_OK)==(f==NORMAL));
    assert(!inquiries && !debits && !has_file && registrations==sends && encryptions==sends);
    assert(print_prompt==(f==NORMAL) && receipts==(print && f==NORMAL));
    assert(duplicate_prompt==(f==DUPLICATE));
    registering=false;
}

static void check_menu(void)
{
    unsigned i;
    g_menu_timer.timeout=17 SECONDS;
    choice=0;
    for (i=0;i<140u;++i) {
        assert(test_enter_venon()==MENU_STAY);
        assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    }
    fault=NORMAL; confirm=1; test_lock=hps_lock_single_owner();
    registrations=receipts=print_prompt=duplicate_prompt=input_count=0;
    inquiries=debits=encryptions=has_file=0;
    stan=122; registering=true; choice=1;
    assert(test_enter_venon()==MENU_EXIT_ALL);
    assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    assert(registrations==1 && receipts==1 && !inquiries && !debits && !has_file);
    stan=122; registering=false; choice=2; key=KBD_KEY1;
    assert(test_enter_venon()==MENU_EXIT_ALL);
    assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    assert(registrations==1 && inquiries==1 && debits==1 && has_file);
    choice=0; has_file=0;
    puts("PASS Venon menu: both callbacks, cancel, timeout restoration and pool release");
}

static void registration_protocol(void)
{
    transaction_t r=sample();
    uint8_t bytes[1024];
    hps_byte_buffer_t b={bytes,sizeof(bytes),0};
    r.c_iso_msg_type=isoVenonRegister;
    r.amount[0]=0;
    assert(!transaction_profile(isoVenonRegister)->confirmation);
    assert(!transaction_profile(isoVenonRegister)->reversal);
    assert(!transaction_is_financial_type(&r));
    assert(!transaction_flow_encode(&exchange,&r,&b));
    strcpy(r.service.venon_registration.mobile,"09123456789");
    strcpy(r.service.venon_registration.national_code,"0012345679");
    r.card.encrypted_pin[0]=0;
    assert(!transaction_flow_encode(&exchange,&r,&b));
    strcpy(r.card.encrypted_pin,"1111111111111111");
    check_request(&r,"0100","100110","108","09123456789|0012345679");
    assert(!reply(&r,"0210","100110","000123","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100111","000123","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100110","000122","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100110","000123","12345679","00",NULL,NULL));
    assert(reply(&r,"0110","100110","000123","12345678","00","ignored",NULL));
    assert(!venon_mobile_valid("09123") && !venon_mobile_valid("0912345678a"));
    assert(!venon_national_code_valid("001234567x") && !venon_national_code_valid("123"));
    register_user(NORMAL,1,1);
    register_user(NORMAL,0,1);
    register_user(DUPLICATE,1,1);
    register_user(DECLINED,1,1);
    register_user(TIMEOUT,1,1);
    register_user(SHORT_WRITE,1,1);
    register_user(BAD_PHONE,1,0);
    register_user(BAD_CODE,1,0);
    register_user(CANCEL_PHONE,1,0);
    register_user(CANCEL_CODE,1,0);
    register_user(CANCEL_PIN,1,0);
    register_user(NO_STAN,1,0);
    puts("PASS Venon registration: fields, input, 00/02, receipt, cancellation, no financial replay");
}

int main(void)
{
    transaction_t t=sample();
    venon_t max={'2',"999999999999"};
    char paid[13];
    unsigned i;
    const char *bad[]={NULL,"2|","3|5","2|1x","2|100001","2|1234567890123","2|-1","1|xx","2|1|0"};
    assert(venon_paid_amount(&max,"999999999999",paid) && !strcmp(paid,"000000000000"));
    assert(!venon_total_valid("") && !venon_total_valid("0") && !venon_total_valid("1000000000000"));
    check_menu();
    registration_protocol();
    check_storage_layout();
    scenario("1|",false,"1|","000000100000");
    scenario("1|0",false,"1|","000000100000");
    scenario("2|000000030000",true,"2|000000030000","000000070000");
    scenario("2|30000",false,"2|0","000000100000");
    scenario("2|0",false,"2|0","000000100000");
    scenario("2|100000",true,"2|100000","000000000000");
    check_request(&t,"0100","100111","108",NULL);
    for(i=0;i<sizeof(bad)/sizeof(bad[0]);++i) {
        assert(!reply(&t,"0110","100111","000123","12345678","00",bad[i],NULL));
        assert(!transaction_should_it_be_reversed(&t));
    }
    assert(!reply(&t,"0210","100111","000123","12345678","00","1|",NULL));
    assert(!reply(&t,"0110","100112","000123","12345678","00","1|",NULL));
    assert(!reply(&t,"0110","100111","000122","12345678","00","1|",NULL));
    assert(!reply(&t,"0110","100111","000123","12345679","00","1|",NULL));
    assert(reply(&t,"0110","100111","000123","12345678","51",NULL,NULL));
    assert(t.result.action_code==51 && !t.service.venon.market);
    t.c_iso_msg_type=isoVenonPurchase;
    t.service.venon.market='1';
    check_request(&t,"0200","100112","282","1|");
    assert(!reply(&t,"0210","100112","000123","12345678","00",NULL,NULL));
    assert(transaction_should_it_be_reversed(&t));
    assert(reply(&t,"0210","100112","000123","12345678","91",NULL,NULL));
    assert(transaction_should_it_be_reversed(&t));
    assert(reply(&t,"0210","100112","000123","12345678","51",NULL,NULL));
    assert(!transaction_should_it_be_reversed(&t) && !transaction_can_confirm(&t));
    t.c_iso_msg_type=isoSale;
    assert(transaction_followup_kind(&t,true)==isoPurchaseConfirm);
    assert(transaction_followup_kind(&t,false)==isoPurchaseReversal);
    checkout(NORMAL,KBD_KEY1,1,1);
    checkout(NORMAL,KBD_KEY2,1,1);
    checkout(NORMAL,KBD_CANCEL,1,0);
    checkout(NORMAL,0,1,0);
    checkout(NORMAL,KBD_KEY1,0,0);
    checkout(DECLINED,KBD_KEY1,1,0);
    checkout(BAD_OFFER,KBD_KEY1,1,0);
    checkout(PENDING,KBD_KEY1,1,0);
    checkout(DISK_FULL,KBD_KEY1,1,0);
    checkout(SAVE_FAILED,KBD_KEY1,1,0);
    checkout(TIMEOUT,KBD_KEY1,1,1);
    checkout(SHORT_WRITE,KBD_KEY2,1,1);
    puts("PASS Venon: checkout, cancellation, storage failures, no debit replay");
    puts("PASS Venon: ISO8583, split, matching, declines, storage, confirmation and reversal");
    return 0;
}
