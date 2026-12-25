#ifndef APP_ISO8583_MESSAGE_KIND_H
#define APP_ISO8583_MESSAGE_KIND_H

#include "hps/enum/traits.h"

enum eIso {
	isoBeg, /* Start sentinel. */
    isoBalanceInquiry,
    isoSale,
    isoSalewID,
    isoBillPaymentInq,
    isoBillPayment,
	isoNormalCharge,
    isoVerify,
    isoReversal,
    isoReversalCharge,
	isoManagement,
	isoVerifyCharge,
	isoDirectCharge,
    isoPurchaseConfirm,
    isoPurchaseReversal,
    isoBillConfirm,
    isoVoucherConfirm,
    isoBillReversal,
    isoVoucherReversal,
    isoTopupReversal,
    isoTopupConfirm,
    isoVenonInquiry,
    isoVenonPurchase,
    isoVenonConfirm,
    isoVenonReversal,
    isoVenonRegister,
    isoEnd /* End sentinel. */
};

#define E_ISO_ITEMS(item_) \
    item_(isoBeg, "isoBeg") \
    item_(isoBalanceInquiry, "isoBalanceInquiry") \
    item_(isoSale, "isoSale") \
    item_(isoSalewID, "isoSalewID") \
    item_(isoBillPaymentInq, "isoBillPaymentInq") \
    item_(isoBillPayment, "isoBillPayment") \
    item_(isoNormalCharge, "isoNormalCharge") \
    item_(isoVerify, "isoVerify") \
    item_(isoReversal, "isoReversal") \
    item_(isoReversalCharge, "isoReversalCharge") \
    item_(isoManagement, "isoManagement") \
    item_(isoVerifyCharge, "isoVerifyCharge") \
    item_(isoDirectCharge, "isoDirectCharge") \
    item_(isoPurchaseConfirm, "isoPurchaseConfirm") \
    item_(isoPurchaseReversal, "isoPurchaseReversal") \
    item_(isoBillConfirm, "isoBillConfirm") \
    item_(isoVoucherConfirm, "isoVoucherConfirm") \
    item_(isoBillReversal, "isoBillReversal") \
    item_(isoVoucherReversal, "isoVoucherReversal") \
    item_(isoTopupReversal, "isoTopupReversal") \
    item_(isoTopupConfirm, "isoTopupConfirm") \
    item_(isoVenonInquiry, "isoVenonInquiry") \
    item_(isoVenonPurchase, "isoVenonPurchase") \
    item_(isoVenonConfirm, "isoVenonConfirm") \
    item_(isoVenonReversal, "isoVenonReversal") \
    item_(isoVenonRegister, "isoVenonRegister") \
    item_(isoEnd, "isoEnd")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(enum eIso, e_iso, E_ISO_ITEMS);
#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_MESSAGE_KIND_H */
