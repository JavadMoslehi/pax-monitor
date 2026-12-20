#include "app/ecd/ecd_merchant_name.h"
#include "hps/memory/hps_memory.h"
#include "app/ecd/ecd_switch_codec.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/cstr.h"
#include <assert.h>

/* Synthetic 0210. DE35 is 37 digits long, with a spare low nibble at offset 92. */
int main(void)
{
    transaction_dto_t dto;
    hps_vec_storage(frame, uint8_t, 264) = {
        0x01, 0x06, 0x60, 0x01, 0x29, 0x01, 0x29, 0x02, 0x10, 0x7E, 0xF8, 0x05,
        0x80, 0x2E, 0x81, 0x80, 0x04, 0x16, 0x41, 0x11, 0x11, 0x11, 0x11, 0x11,
        0x11, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x34, 0x56, 0x00,
        0x00, 0x00, 0x12, 0x34, 0x56, 0x00, 0x00, 0x00, 0x12, 0x34, 0x56, 0x12,
        0x15, 0x20, 0x04, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x06, 0x23, 0x20, 0x35, 0x12, 0x15, 0x00, 0x21, 0x01, 0x29,
        0x10, 0x37, 0x41, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0xD0, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x30,
        0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
        0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
        0x31, 0x01, 0x19, 0x37, 0x39, 0x37, 0x33, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
        0x41, 0x41, 0x33, 0x36, 0x34, 0x00, 0x17, 0x31, 0x34, 0x32, 0x30, 0x30,
        0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
    };
    {
        uint8_t out[1024];
        size_t used = 0;
        txndto_init(&dto, TXN_OP_TOPUP_CONFIRM);
        dto.stan = 6;
        ecd_terminal_id_set(&dto.terminal_id, "12345678");
        ecd_mobile_number_set(&dto.mobile_number, "09120000000");
        ecd_rrn_set(&dto.rrn, "123456789012");
        ecd_amount_set(&dto.amount, "000000100000");
        assert(ecd_switch_pack_wire(&dto, NULL, NULL, out, sizeof(out), &used));
        assert(used > 9 && out[7] == 0x02 && out[8] == 0x20);
        frame[92] = 0x0f;
        assert(!ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
        frame[8] = 0x30;
        txndto_init(&dto, TXN_OP_TOPUP_CONFIRM);
        assert(ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
        frame[8] = 0x10;
        frame[92] = 0x00;
    }
    txndto_init(&dto, TXN_OP_PURCHASE);
    {
        char mti[5], proc[7], func[4];
        assert(ecd_switch_get_op_codes(TXN_OP_TOPUP_CONFIRM, mti, proc, func));
        assert(!hps_cstr_compare(mti, "0220"));
        assert(!hps_cstr_compare(proc, "500000"));
        assert(!hps_cstr_compare(func, "215"));
    }
    assert(ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
    assert(dto.stan == 6u);
    assert(hps_cstr_compare(ecd_response_code_cstr(&dto.response_code), "00") == 0);
    {
        hps_vec_storage(reply, uint8_t, 306);
        const char *amounts = "0001364C0000000020000002364C000000001000";
        size_t pos = sizeof(frame) - 19u;
        hps_memcpy(reply, frame, pos);
        reply[1] = 0x30;
        reply[7] = 0x01;
        reply[15] |= 0x04;
        reply[26] = 0x31;
        reply[pos] = 0;
        reply[pos + 1u] = 0x40;
        hps_memcpy(reply + pos + 2u, amounts, 40u);
        hps_memcpy(reply + pos + 42u, frame + pos, 19u);
        txndto_init(&dto, TXN_OP_BALANCE_INQUIRY);
        assert(ecd_switch_unpack_wire(reply, sizeof(reply), true, &dto));
        assert(!hps_cstr_compare(ecd_balance_cstr(&dto.avail_balance), "000000001000"));
        assert(!hps_cstr_compare(ecd_balance_cstr(&dto.ledger_balance), "000000002000"));
        reply[92] = 0x0B;
        assert(!ecd_switch_unpack_wire(reply, sizeof(reply), true, &dto));
        txndto_init(&dto, TXN_OP_PURCHASE);
    }
    {
        hps_cstr_define(name, 63);
        assert(ecd_merchant_name_to_utf8("97A896", name, sizeof(name)));
        assert(!hps_cstr_compare(name, "تست"));
        assert(ecd_merchant_name_to_utf8("\x97\xA8\x96", name, sizeof(name)));
        assert(!hps_cstr_compare(name, "تست"));
        assert(ecd_merchant_name_to_utf8("تست", name, sizeof(name)));
        assert(ecd_merchant_name_to_utf8("D8AAD8B3D8AA", name, sizeof(name)));
        assert(!hps_cstr_compare(name, "تست"));
        assert(!ecd_merchant_name_to_utf8("CAFE", name, sizeof(name)));
        assert(!ecd_merchant_name_to_utf8("97A896", name, 5u));
    }
    frame[92] |= 0x0Fu;
    assert(ecd_switch_unpack_wire(frame + 2, sizeof(frame) - 2u, false, &dto));
    frame[92] = 0x0Bu;
    assert(!ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
    frame[92] = 0;
    frame[8] = 0;
    assert(!ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
    frame[111] = '9';
    frame[112] = '6';
    assert(ecd_switch_unpack_wire(frame, sizeof(frame), true, &dto));
    assert(hps_cstr_compare(ecd_response_code_cstr(&dto.response_code), "96") == 0);
    assert(!ecd_switch_unpack_wire(frame, sizeof(frame) - 1u, true, &dto));
    return 0;
}
