#include "protocol/messaging.h"
#include "hal/hal_net.h"
#include "app/language.h"
#include <stddef.h>

const char* msg_get_error_message2(int n_error_code) {
	switch (n_error_code) {
	case 0:
	case -1:
		return NULL;
	case 1:
		return TR("تراکنش لغو شد", "Transaction canceled");
	case 19:
	case 40:
	case 90:
	case 34:
	case 43:
	case 63:
		//return TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation");
		return TR("خطای نامشخص تراکنش", "Unknown transaction error");
	case 3:
		return TR("پذیرنده نامعتبر است", "Invalid merchant");
	case 5:
		return TR("خطای کارت یا مرکز", "Card or host error");
	case 38:
		return TR("کارت مسدود است", "Card blocked");
	case 12:
		return TR("مبلغ نامعتبر است", "Invalid amount");
	case 23:
	case 30:
	case 58:
	case 61:
	case 65:
	case 31:
	case 62:
		return TR("تراکنش نامعتبر است", "Invalid transaction");
	case 14:
		return TR("شماره کارت نامعتبر است", "Invalid card number");
	case 15:
	case 39:
	case 41:
	case 42:
	case 52:
	case 53:
	case 54:
	case 56:
	case 33:
		return TR("کارت نامعتبر است", "Invalid card");
	case 55:
		return TR("رمز کارت نادرست است", "Incorrect card PIN");
	case 51:
		return TR("موجودی کافی نیست", "Insufficient balance");
	case 48:
		return TR("قبض قبلا پرداخت شده است", "Bill already paid");
	case 44:
		return TR("شناسه قبض یا پرداخت نامعتبر است", "Invalid bill or payment ID");
	case 13:
		return TR("مبلغ خارج از محدوده است", "Amount out of range");
	case 75:
		return TR("رمز کارت مسدود است", "Card PIN blocked");
	case 7:
		return TR("شناسه پایانه نامعتبر است", "Invalid terminal ID");
	case 8:
		return TR("شناسه پذیرنده نامعتبر است", "Invalid merchant ID");
	case 9:
		return TR("شماره سریال نامعتبر است", "Invalid serial number");
	case 10:
		return TR("شماره مرجع اصلی نامعتبر است", "Invalid original reference");
	case 64:
		return TR("تراکنش پشتیبانی نمی شود", "Unsupported transaction");
	case 2:
		return TR("برگشت تکراری", "Duplicate refund");
	case 57:
		return TR("مبلغ تراکنش اصلی نامعتبر است", "Invalid original amount");
	case 11:
		return TR("کارت برای این پایانه مجاز نیست", "Card not allowed on this terminal");
	case 18:
		return TR("مهلت برگشت تمام شد", "Refund period expired");
	case 25:
	case 72:
		return TR("شماره پایانه نامعتبر است", "Invalid terminal ID");
	case 59:
		return TR("مقدار سوخت بیش از حد مجاز است", "Fuel limit exceeded");
	case 73:
		return TR("تنظیمات تسهیم یافت نشد", "Sharing configuration not found");
	case 74:
		return TR("کد سوخت نامعتبر است", "Invalid fuel code");
	case 80:
		return TR("سوئیچ پاسخ نداد", "No response from switch");
	case 91:
		return TR("بانک صادرکننده پاسخ نداد", "No response from card issuer");
	}
	return TR("خطای نامشخص تراکنش", "Unknown transaction error");
}
void msg_get_error_message(int n_error_code, const char** pMsg1, const char** pMsg2, const char** pMsg3) {
	const char* n_message1 = NULL;
	const char* nMessage2 = NULL;
	const char* nMessage3 = NULL;
	switch (n_error_code) {
	case 1:
		nMessage2 = TR("صادرکننده رد کرد", "Declined by issuer");
		break;
	case 3:
		nMessage2 = TR("پذیرنده نامعتبر است", "Invalid merchant");
		break;
	case 5:
		nMessage2 = TR("تراکنش رد شد", "Transaction declined");
		break;
	case 6:
		nMessage2 = TR("خطای تراکنش", "Transaction error");
		break;
	case 8:
		nMessage2 = TR("تایید دارنده کارت", "Cardholder accepted");
		break;
	case 9:
		nMessage2 = TR("درخواست در حال پردازش", "Request pending");
		break;
	case 12:
		nMessage2 = TR("تراکنش نامعتبر است", "Invalid transaction");
		break;
	case 14:
		nMessage2 = TR("شماره کارت نامعتبر", "Invalid card number");
		break;
	case 15:
		nMessage2 = TR("صادرکننده نامعتبر", "Invalid issuer");
		break;
	case 16:
		nMessage2 = TR("تراکنش قابل قبول است", "Transaction accepted");
		break;
	case 19:
		nMessage2 = TR("تراکنش را دوباره بفرستید", "Resend transaction");
		break;
	case 23:
		nMessage2 = TR("کارمزد نامعتبر است", "Invalid fee");
		break;
	case 24:
		nMessage2 = TR("تعداد اقساط نامعتبر", "Invalid installments");
		break;
	case 26:
		nMessage2 = TR("اعتبار دوره کافی نیست", "Period credit too low");
		break;
	case 27:
		nMessage2 = TR("اطلاعات طرح ناقص است", "Incomplete plan details");
		break;
	case 28:
		nMessage2 = TR("طرح فعال یافت نشد", "No active plan");
		break;
	case 29:
		nMessage2 = TR("اعتبار طرح کافی نیست", "Plan credit too low");
		break;
	case 30:
		nMessage2 = TR("قالب پیام نامعتبر", "Invalid message format");
		break;
	case 31:
		nMessage2 = TR("بانک پشتیبانی نمی شود", "Bank not supported");
		break;
	case 33:
	case 54:
		nMessage2 = TR("کارت منقضی شده", "Card expired");
		break;
	case 35:
		nMessage2 = TR("تعداد اقساط بیش از حد", "Too many installments");
		break;
	case 34:
		nMessage2 = TR("کارت مشکوک است", "Suspected card");
		break;
	case 59:
		nMessage2 = TR("کارت مشکوک است", "Suspected card");
		break;
	case 60:
		nMessage2 = TR("مبلغ بیش از حداکثر", "Amount exceeds maximum");
		break;
	case 36:
	case 62:
		nMessage2 = TR("کارت محدود است", "Card restricted");
		break;
	case 38:
	case 75:
		nMessage2 = TR("تعداد رمز اشتباه بیش از حد", "Too many incorrect PINs");
		break;
	case 39:
		nMessage2 = TR("حساب اعتباری ندارد", "No credit account");
		break;
	case 40:
		nMessage2 = TR("عملیات پشتیبانی نمی شود", "Unsupported operation");
		break;
	case 41:
		nMessage2 = TR("کارت مفقودی است", "Card reported lost");
		break;
	case 42:
		nMessage2 = TR("حساب عمومی ندارد", "No universal account");
		break;
	case 43:
		nMessage2 = TR("کارت سرقتی است", "Card reported stolen");
		break;
	case 44:
		nMessage2 = TR("مبلغ کمتر از حداقل", "Amount below minimum");
		break;
	case 45:
		nMessage2 = TR("به روزرسانی کارت لازم است", "Card update required");
		break;
	case 46:
		nMessage2 = TR("اعتبار کارت در دسترس نیست", "Card credit unavailable");
		break;
	case 47:
		nMessage2 = TR("طرح فعال وجود ندارد", "No active plan");
		break;
	case 48:
		nMessage2 = TR("اعتبار کل کارت پایان یافته", "Card credit exhausted");
		break;
	case 49:
		nMessage2 = TR("اعتبار دوره کارت کافی نیست", "Card period credit too low");
		break;
	case 50:
		nMessage2 = TR("اعتبار کل طرح کافی نیست", "Plan credit too low");
		break;
	case 51:
		nMessage2 = TR("موجودی کافی نیست", "Insufficient balance");
		break;
	case 52:
		nMessage2 = TR("حساب جاری ندارد", "No current account");
		break;
	case 53:
		nMessage2 = TR("حساب قرض الحسنه ندارد", "No savings account");
		break;
	case 56:
		nMessage2 = TR("کارت نامعتبر است", "Invalid card");
		break;
	case 57:
		nMessage2 = TR("تراکنش برای دارنده مجاز نیست", "Not allowed for cardholder");
		break;
	case 58:
		nMessage2 = TR("تراکنش برای پایانه مجاز نیست", "Not allowed at terminal");
		break;
	case 61:
		nMessage2 = TR("مبلغ بیش از حد مجاز", "Amount over limit");
		break;
	case 63:
		nMessage2 = TR("خطای اعتبارسنجی پیام", "Security check failed");
		break;
	case 65:
		nMessage2 = TR("تعداد تراکنش بیش از حد", "Transaction count over limit");
		break;
	case 55:
		nMessage2 = TR("رمز کارت نادرست است", "Incorrect PIN");
		break;
	case 37:
		nMessage2 = TR("کارت مقصد نامعتبر است", "Invalid destination card");
		break;
	case 69:
		nMessage2 = TR("عملیات برای پایانه مجاز نیست", "Terminal not authorized");
		break;
	case 70:
		nMessage2 = TR("فروشگاه مجاز نیست", "Merchant not authorized");
		break;
	case 71:
		nMessage2 = TR("شعبه مجاز نیست", "Branch not authorized");
		break;
	case 72:
		nMessage2 = TR("کد تراکنش نامعتبر است", "Invalid transaction code");
		break;
	case 73:
		nMessage2 = TR("اشکال در تنظیمات تراکنش", "Transaction setup error");
		break;
	case 74:
		nMessage2 = TR("مبدا و مقصد یکسان است", "Same source and destination");
		break;
	case 77:
		nMessage2 = TR("تاریخ مالی نامعتبر است", "Invalid settlement date");
		break;
	case 78:
		nMessage2 = TR("کارت فعال نیست", "Card inactive");
		break;
	case 79:
		nMessage2 = TR("حساب متصل نامعتبر است", "Invalid linked account");
		break;
	case 13:
		nMessage2 = TR("مبلغ اصلاحیه نامعتبر", "Invalid reversal amount");
		break;
	case 64:
		nMessage2 = TR("مبلغ تراکنش نامعتبر", "Invalid transaction amount");
		break;
	case 25:
		nMessage2 = TR("تراکنش یافت نشد", "Transaction not found");
		break;
	case 91:
		nMessage2 = TR("مرکز پاسخگو نیست", "Issuer or switch unavailable");
		break;
	case 92:
		nMessage2 = TR("مسیر ارسال یافت نشد", "No route for transaction");
		break;
	case 93:
	case 90:
		nMessage2 = TR("تراکنش تکمیل نشد", "Transaction incomplete");
		break;
	case 94:
		nMessage2 = TR("تراکنش تکراری است", "Duplicate transaction");
		break;
	case 96:
		nMessage2 = TR("خطای سیستمی", "System error");
		break;
	case 80:
		nMessage2 = TR("تراکنش کامل نشد", "Transaction incomplete");
		break;
	case 81:
		nMessage2 = TR("اعتبار کل اقساط کافی نیست", "Installment credit too low");
		break;
	case 82:
		nMessage2 = TR("اعتبار دوره اقساط کافی نیست", "Period credit too low");
		break;
	case 83:
		nMessage2 = TR("اعتبار کافی نیست", "Insufficient credit");
		break;
	case 84:
		nMessage2 = TR("بانک مقصد در دسترس نیست", "Destination bank unavailable");
		break;
	case 97:
		nMessage2 = TR("در حال تغییر کلید", "Key change in progress");
		break;
	case 17:
		nMessage2 = TR("تراکنش توسط کاربر لغو شد", "Canceled by user");
		break;
	case 20:
		nMessage2 = TR("پاسخ دریافتی نامعتبر", "Invalid response");
		break;
	case 21:
		nMessage2 = TR("عملیاتی انجام نشد", "No operation performed");
		break;
	case 22:
		nMessage2 = TR("خطای داخلی پذیرنده", "Merchant internal error");
		break;
	case 68:
		nMessage2 = TR("پاسخ با تاخیر رسید", "Response arrived late");
		break;

	case 2:
	case 4:
	case 7:
	case 67:
	case -1:
		break;
	default:
		nMessage2 = TR("خطای تراکنش", "Transaction error");
		break;
	}
	if (pMsg1) {
		*pMsg1 = n_message1;
	}
	if (pMsg2) {
		*pMsg2 = nMessage2;
	}
	if (pMsg3) {
		*pMsg3 = nMessage3;
	}
}



void com_get_error_message(int n_error_code, const char** pMsg1, const char** pMsg2, const char** pMsg3){
    const char* n_message1 = NULL;
    const char* nMessage2 = NULL;
    const char* nMessage3 = NULL;
	
	switch (n_error_code) {
	case -1:
		nMessage2 = TR("خطای داخلی", "Internal error");
		break;
	case COMM_ERR_BUSY:
		nMessage2 = TR("خط تلفن اشغال است", "Line busy");
		break;
	case COMM_ERR_NODIALTONE:
		nMessage2 = TR("بوق آزاد وجود ندارد", "No dial tone");
		break;
	case COMM_ERR_NOSERVER:
		//nMessage2 = TR("وجود ندارد", "Comm Error Noserver");
		//nMessage3 = TR("ارتباط با مرکز", "Comm Error Noserver");
		nMessage2 = TR("ارتباط با مرکز برقرار نشد", "Could not connect to host");
		break;
	case COMM_ERR_NOSETTING:
		nMessage2 = TR("تنظیمات ارتباط ناقص است", "Network settings missing");
		break;
	case COMM_ERR_SENDINGFAILED:
		nMessage2 = TR("ارسال پیام ناموفق بود", "Message send failed");
		break;
		
		
	//// BUGGY
	//case COMM_ERR_RECEIVETIMEOUT:
	//	nMessage2 = TR("ارسال داده ها", "Comm Error Receivetimeout");
	//	break;
	//case COMM_ERR_RECEIVEERROR:
	//	nMessage2 = TR("اتمام وقت دریافت", "Comm Error Receiveerror");
	//	nMessage3 = TR("خطا در", "Comm Error Receiveerror");
	//	break;





	case COMM_ERR_RECEIVETIMEOUT:
		nMessage2 = TR("مهلت دریافت پاسخ تمام شد", "Response timed out");
		break;
	case COMM_ERR_RECEIVEERROR:
		nMessage2 = TR("دریافت پاسخ ناموفق بود", "Response read failed");
		break;
	case COMM_ERR_BADFORMAT:
		nMessage2 = TR("قالب پاسخ نامعتبر است", "Invalid response format");
		break;
	case PPP_ERR_NOCARIER:
		nMessage2 = TR("ارتباط مودم قطع شد", "Modem carrier lost");
		break;
	case PPP_ERR_CONNECTFAILED:
		nMessage2 = TR("اتصال مودم برقرار نشد", "Modem connection failed");
		break;
	case PPP_ERR_OTHERERROR:
		nMessage2 = TR("خطا در اتصال مودم", "Modem connection error");
		break;
	case PPP_ERR_NO_CHANNEL:
		nMessage2 = TR("کانال مودم در دسترس نیست", "No modem channel");
		break;
	case PPP_ERR_NO_MODEM:
		nMessage2 = TR("مودم در دسترس نیست", "Modem unavailable");
		break;
	case PPP_ERR_CANNOT_CONFIGURE:
		nMessage2 = TR("تنظیم مودم ناموفق بود", "Modem setup failed");
		break;
	case PPP_ERR_CANNOT_START:
		nMessage2 = TR("راه اندازی مودم ناموفق بود", "Modem start failed");
		break;
	case PPP_ERR_CANNOT_CONNECT:
		nMessage2 = TR("اتصال مودم برقرار نشد", "Could not connect modem");
		break;
	case PPP_ERR_CONNECTION_REFUSED:
		nMessage2 = TR("اتصال مودم رد شد", "Modem connection refused");
		break;
	case PPP_ERR_HOST_DOWN:
		nMessage2 = TR("مرکز در دسترس نیست", "Host is down");
		break;
	case PPP_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("مرکز قابل دسترسی نیست", "Host unreachable");
		break;
	case PPP_ERR_TIMEOUT:
		nMessage2 = TR("مهلت اتصال مودم تمام شد", "Modem timed out");
		break;
	case LAN_ERR_NO_CHANNEL:
		nMessage2 = TR("کانال شبکه در دسترس نیست", "No Ethernet channel");
		break;
	case LAN_ERR_NO_ETHERNET:
		nMessage2 = TR("شبکه کابلی در دسترس نیست", "Ethernet unavailable");
		break;
	case LAN_ERR_CANNOT_CONFIGURE:
		nMessage2 = TR("تنظیم شبکه ناموفق بود", "Ethernet setup failed");
		break;
	case LAN_ERR_CANNOT_START:
		nMessage2 = TR("راه اندازی شبکه ناموفق بود", "Ethernet start failed");
		break;
	case LAN_ERR_CANNOT_CONNECT:
		nMessage2 = TR("اتصال شبکه برقرار نشد", "Ethernet connect failed");
		break;
	case LAN_ERR_CONNECTION_REFUSED:
		nMessage2 = TR("اتصال شبکه رد شد", "Ethernet connection refused");
		break;
	case LAN_ERR_HOST_DOWN:
		nMessage2 = TR("مرکز در دسترس نیست", "Host is down");
		break;
	case LAN_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("مرکز قابل دسترسی نیست", "Host unreachable");
		break;
	case LAN_ERR_TIMEOUT:
		nMessage2 = TR("مهلت اتصال شبکه تمام شد", "Ethernet timed out");
		break;
	default:
		nMessage2 = TR("قالب پاسخ نامعتبر است", "Invalid response format");
		break;
	}
    
    if (pMsg1){
        *pMsg1 = n_message1;
    }
    if (pMsg2){
        *pMsg2 = nMessage2;
    }
    if (pMsg3){
        *pMsg3 = nMessage3;
    }
}

void com_show_starting(void) {
    ui_show_connecting();
}



