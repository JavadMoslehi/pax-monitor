#ifndef _TRANSACTION_TYPES_H
#define _TRANSACTION_TYPES_H

#include "app/base/primitive_types.h"
#include "app/time/date_time.h"

#include "app/tx/transaction_types_limits.h"


#define MAXIMUM_NUMBER_OF_MOBILE_NUMBER         11


#define _DEF_IP         "217.218.94.203"
#define _DEF_PO         17777
#define _DEF_APN        "KICCC"
#define _DEF_TERMINALID "03005709"
#define _DEF_VOUCHERID  "03005706"
#define TYPE_OIL 1
#define TYPE_GAS 2
#define _DEF_MERCH_ID   "222490000460"

#include "app/tx/simcard_operator.h"

#include "app/tx/topup_type.h"

#include "app/tx/service_type.h"

#include "app/tx/qr.h"

#include "app/tx/transaction_type.h"


#define WATER_BILLS_ID   '1'
#define ELECT_BILLS_ID   '2'
#define GAS_BILLS_ID     '3'
#define PHONE_BILLS_ID   '4'
#define MOBILE_BILLS_ID  '5'
#define SHAHR_BILLS_ID   '6'

#endif /* _TRANSACTION_TYPES_H */
