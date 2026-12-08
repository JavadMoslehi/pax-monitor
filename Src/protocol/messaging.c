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
		return TR("سهمیه وجود ندارد", "Error Transaction Canceled");
	case 19:
	case 40:
	case 90:
	case 34:
	case 43:
	case 63:
		//return TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation");
		return TR("تراکنش اصلاحیه", "Tran Error Unknown Error");
	case 3:
		return TR("از تراکنش صرف نظر شد", "Error Merchant Invalid");
	case 5:
		return TR("پذیرنده نامعتبر است", "Error Card Or Center");
	case 38:
		return TR("شماره کارت نامعتبر است", "Error Card Blocked");
	case 12:
		return TR("سیلندر", "Error Amount Invalid");
	case 23:
	case 30:
	case 58:
	case 61:
	case 65:
	case 31:
	case 62:
		return TR("تراکنش ناموفق", "Tran Error Invalid Transaction");
	case 14:
		return TR("ایراد کارت یا مرکز", "Error Card Number Invalid");
	case 15:
	case 39:
	case 41:
	case 42:
	case 52:
	case 53:
	case 54:
	case 56:
	case 33:
		return TR("تراکنش نامعتبر است", "Tran Error Invalid Card");
	case 55:
		return TR("کارت نامعتبر است", "Tran Error Wrong PIN");
	case 51:
		return TR("رمز نامعتبر است", "Tran Error Not Enough Balance");
	case 48:
		return TR("خطای تعریف نشده", "Tran Error Repetitive Bill");
	case 44:
		return TR("انجام شد", "Tran Error Inavalid Bill Or Pay");
	case 13:
		return TR("خرید شارژ رایتل", "Print Outoflimit Amount");
	case 75:
		return TR("خطادر فرمت پیام دریافتی", "Tran Error PIN Blocked");
	case 7:
		return TR("اتصال به مرکز", "Management Error Terminalid");
	case 8:
		return TR("شماره پایانه نامعتبر", "Management Error Merchantid");
	case 9:
		return TR("شماره پذیرنده نامعتبر", "Management Error Serialnumber");
	case 10:
		return TR("تخفیف (ریال)", "Print Wrong Original Rrn");
	case 64:
		return TR("تغییری وجود ندارد", "Management Error Not Supported Trans");
	case 2:
		return TR("مبلغ تراکنش اشتباه است", "Print Repetitive Refund");
	case 57:
		return TR("شماره مرجع اصلی پیدانشد", "Print Wrong Original Amt");
	case 11:
		return TR("تراکنش برگشت تکراری است", "Print Invalid Card On Terminal");
	case 18:
		return TR("کارت برترمینال مجازنیست", "Print Expired Refund Time");
	case 25:
	case 72:
		return TR("سه شنبه های بدون خودرو", "Error Not Valid Termid");
	case 59:
		return TR("کارت مسدود شد", "Error Oil Exceeded");
	case 73:
		return TR("چاپ تنظیمات ارتباطی", "Error No Share");
	case 74:
		return TR("میزان سوخت مجاز نیست", "Error Oil Code Invalid");
	case 80:
		return TR("دوخطی پیگیری", "Tran Error Not Respns Sw");
	case 91:
		return TR("کد سوخت نامعتبر", "Error Issuer No Response");
	}
	return TR("تراکنش اصلاحیه", "Tran Error Unknown Error");
}
void msg_get_error_message(int n_error_code, const char** pMsg1, const char** pMsg2, const char** pMsg3) {
	const char* n_message1 = NULL;
	const char* nMessage2 = NULL;
	const char* nMessage3 = NULL;
	switch (n_error_code) {
	case 1:
		n_message1 = TR("پردازش اطلاعات", "Response Code Card Issuer Canceled Transaction 1");
		nMessage2 = TR("صادر کننده کارت", "Response Code Card Issuer Canceled Transaction 1");
		nMessage3 = TR("از پاسخ به تراکنش", "Response Code Card Issuer Canceled Transaction 1");
		break;
	case 3:
		nMessage2 = TR("انصراف داد", "Response Code Merchant Center Is Not Valid 3");
		nMessage3 = TR("مرکز فروش", "Response Code Merchant Center Is Not Valid 3");
		break;
	case 5:
		nMessage2 = TR("نامعتبر است", "Response Code Transaction Skiped 5");
		nMessage3 = TR("به تراکنش", "Response Code Transaction Skiped 5");
		break;
	case 6:
		nMessage2 = TR("رسیدگی نشد", "Response Code Error");
		break;
	case 8:
		n_message1 = TR("بروز خطا", "Response Code Accepted By Card Owner 8");
		nMessage2 = TR("با تشخیص هویت", "Response Code Accepted By Card Owner 8");
		nMessage3 = TR("صاحب کارت تراکنش", "Response Code Accepted By Card Owner 8");
		break;
	case 9:
		nMessage2 = TR("موفق می باشد", "Response Code Request Is In Proccess 9");
		nMessage3 = TR("درخواست درحال", "Response Code Request Is In Proccess 9");
		break;
	case 12:
		nMessage2 = TR("انجام است", "Response Code Transaction Is Not Valid 12");
		break;
	case 14:
		nMessage2 = TR("تراکنش نامعتبر", "Response Code Invalid Card Number 14");
		nMessage3 = TR("شماره کارت", "Response Code Invalid Card Number 14");
		break;
	case 15:
		nMessage2 = TR("نامعتبر است", "Response Code Card Issuer Is Not Valid 15");
		nMessage3 = TR("صادر کننده کارت", "Response Code Card Issuer Is Not Valid 15");
		break;
	case 16:
		nMessage2 = TR("نامعتبر است", "Response Code Transaction Is Acceptable 16");
		nMessage3 = TR("تراکنش", "Response Code Transaction Is Acceptable 16");
		break;
	case 19:
		nMessage2 = TR("قابل قبول است", "Response Code Send Transaction Further 19");
		nMessage3 = TR("تراکنش مجددا", "Response Code Send Transaction Further 19");
		break;
	case 23:
		nMessage2 = TR("ارسال گردد", "Response Code Sended Wage Is Not Valid 23");
		nMessage3 = TR("کارمزد ارسالی", "Response Code Sended Wage Is Not Valid 23");
		break;
	case 24:
		n_message1 = TR("DefaultGeteway", "Error 24");
		nMessage2 = TR("تعداد اقساط", "Error 24");
		nMessage3 = TR("نمی تواند کمتر", "Error 24");
		break;
	case 26:
		n_message1 = TR("کافی نیست", "Error 26");
		nMessage2 = TR("اعتبار دوره طرح", "Error 26");
		break;
	case 27:
		n_message1 = TR("کافی نیست", "Error 27");
		nMessage2 = TR("اطلاعات طرح", "Error 27");
		break;
	case 28:
		n_message1 = TR("یافت نشد", "Error 28");
		nMessage2 = TR("طرح فعال", "Error 28");
		break;
	case 29:
		n_message1 = TR("نمی باشد", "Error 29");
		nMessage2 = TR("اعتبار طرح", "Error 29");
		break;
	case 30:
		nMessage2 = TR("پذیرفته نیست", "Response Code Message Template Is Wrong 30");
		nMessage3 = TR("اشکال در", "Response Code Message Template Is Wrong 30");
		break;
	case 31:
		nMessage2 = TR("قالب پیام", "Response Code Switch Not Support Merchant Bank 31");
		nMessage3 = TR("سوییچ بانک را", "Response Code Switch Not Support Merchant Bank 31");
		break;
	case 33:
	case 54:
		nMessage2 = TR("پشتیبانی نمی کند", "Response Code Card Expired 33");
		break;
	case 35:
		n_message1 = TR("از یک باشد", "Error 35");
		nMessage2 = TR("تعداد اقساط از", "Error 35");
		nMessage3 = TR("حداکثر تعداد مجاز", "Error 35");
		break;
	case 34:
		nMessage2 = TR("کارت منقضی شده", "Response Code Card Suspected To Be Copied 34 59");
		nMessage3 = TR("کارت مضنون", "Response Code Card Suspected To Be Copied 34 59");
		break;
	case 59:
		nMessage2 = TR("کارت منقضی شده", "Response Code Card Suspected To Be Copied 34 59");
		nMessage3 = TR("کارت مضنون", "Response Code Card Suspected To Be Copied 34 59");
		break;
	case 60:
		n_message1 = TR("اقساطی کمتراست", "Error 60");
		nMessage2 = TR("مبلغ خرید اقساطی", "Error 60");
		nMessage3 = TR("ازحداکثر مبلغ خرید", "Error 60");
		break;
	case 36:
	case 62:
		nMessage2 = TR("به تقلب است", "Response Code Card Is Limited 36 62");
		break;
	case 38:
	case 75:
		n_message1 = TR("کارت محدود شده", "Response Code Wrong PIN Enterd More 38 75");
		nMessage2 = TR("رمز اشتباه", "Response Code Wrong PIN Enterd More 38 75");
		nMessage3 = TR("بیش از حد", "Response Code Wrong PIN Enterd More 38 75");
		break;
	case 39:
		nMessage2 = TR("وارد شده", "Response Code Card Has Not Creadit Account 39");
		nMessage3 = TR("کارت حساب اعتباری", "Response Code Card Has Not Creadit Account 39");
		break;
	case 40:
		nMessage2 = TR("ندارد", "Response Code Not Supported Operation 40");
		nMessage3 = TR("تراکنش درخواستی", "Response Code Not Supported Operation 40");
		break;
	case 41:
		nMessage2 = TR("پشتیبانی نمیشود", "Response Code Card Losted 41");
		nMessage3 = TR("کارت مفقودی", "Response Code Card Losted 41");
		break;
	case 42:
		nMessage2 = TR("میباشد", "Response Code Card Has Not Common Account 42");
		nMessage3 = TR("کارت حساب عمومی", "Response Code Card Has Not Common Account 42");
		break;
	case 43:
		nMessage2 = TR("ندارد", "Response Code Card Thefted 43");
		break;
	case 44:
		n_message1 = TR("بیشتر است", "Error 44");
		nMessage2 = TR("مبلغ خرید اقساطی", "Error 44");
		nMessage3 = TR("ازحداقل مبلغ خرید", "Error 44");
		break;
	case 45:
		n_message1 = TR("بروز رسانی", "Error 45");
		nMessage2 = TR("کارت اعتبار", "Error 45");
		break;
	case 46:
		n_message1 = TR("ندارد", "Error 46");
		nMessage2 = TR("کارت اعتبار", "Error 46");
		break;
	case 47:
		n_message1 = TR("فعال ندارد", "Error 47");
		nMessage2 = TR("کارت اعتبار", "Error 46");
		break;
	case 48:
		n_message1 = TR("پایان یافته است", "Error 48");
		nMessage2 = TR("اعتبار کل کارت", "Error 48");
		break;
	case 49:
		n_message1 = TR("کافی نیست", "Error 49");
		nMessage2 = TR("اعتبار دوره کارت", "Error 49");
		break;
	case 50:
		n_message1 = TR("کافی نیست", "Error 50");
		nMessage2 = TR("اعتبار کل طرح", "Error 50");
		break;
	case 51:
		nMessage2 = TR("ندارد", "Response Code Insufficient Balance 51");
		break;
	case 52:
		n_message1 = TR("موجودی ناکافی", "Response Code Card Has Not Current Account 52");
		nMessage2 = TR("کارت", "Response Code Card Has Not Current Account 52");
		nMessage3 = TR("حساب جاری", "Response Code Card Has Not Current Account 52");
		break;
	case 53:
		n_message1 = TR("ندارد", "Response Code Card Has Not Debt Account 53");
		nMessage2 = TR("کارت", "Response Code Card Has Not Debt Account 53");
		nMessage3 = TR("حساب قرض الحسنه", "Response Code Card Has Not Debt Account 53");
		break;
	case 56:
		nMessage2 = TR("ندارد", "Response Code Card Is Not Valid 56");
		nMessage3 = TR("کارت نامعتبر", "Response Code Card Is Not Valid 56");
		break;
	case 57:
		n_message1 = TR("می باشد", "Response Code Transaction Valid By Owner 57");
		nMessage2 = TR("تراکنش توسط", "Response Code Transaction Valid By Owner 57");
		nMessage3 = TR("دارنده کارت", "Response Code Transaction Valid By Owner 57");
		break;
	case 58:
		n_message1 = TR("مجاز است", "Response Code Transaction Invalid By Terminal 58");
		nMessage2 = TR("انجام تراکنش", "Response Code Transaction Invalid By Terminal 58");
		nMessage3 = TR("توسط این پایانه", "Response Code Transaction Invalid By Terminal 58");
		break;
	case 61:
		nMessage2 = TR("مجاز نیست", "Response Code Amount Is Greater Than Limit 61");
		nMessage3 = TR("مجاز نیست", "Response Code Amount Is Greater Than Limit 61");
		break;
	case 63:
		nMessage2 = TR("بیش از حد مجاز", "Response Code Fault Security 63");
		nMessage3 = TR("تمهیدات امنیتی", "Response Code Fault Security 63");
		break;
	case 65:
		nMessage2 = TR("نقض گردید", "Response Code Transaction Count Is Great 65");
		nMessage3 = TR("درخواست تراکنش", "Response Code Transaction Count Is Great 65");
		break;
	case 55:
		nMessage2 = TR("بیش از حد مجاز", "Response Code Invalid PIN");
		break;
	case 37:
		nMessage2 = TR("رمز نامعتبر است", "Response Code Invalid Destination Card 37");
		nMessage3 = TR("کارت مقصد", "Response Code Invalid Destination Card 37");
		break;
	case 69:
		n_message1 = TR("را وارد کنید", "Error 69");
		nMessage2 = TR("این ترمینال", "Error 69");
		break;
	case 70:
		n_message1 = TR("مجاز نمی باشد", "Error 70");
		nMessage2 = TR("این فروشگاه", "Error 70");
		break;
	case 71:
		n_message1 = TR("مجاز نمی باشد", "Error 71");
		nMessage2 = TR("این شعبه", "Error 71");
		break;
	case 72:
		n_message1 = TR("مجاز نی باشد", "Error 72");
		nMessage2 = TR("کد تراکنش", "Error 72");
		break;
	case 73:
		n_message1 = TR("صحیح نمی باشد", "Error 73");
		nMessage2 = TR("اشکال در", "Error 73");
		break;
	case 74:
		nMessage2 = TR("نا معتبر است", "Response Code Sourec And Destination Is Same 74");
		nMessage3 = TR("حساب مبدا و", "Response Code Sourec And Destination Is Same 74");
		break;
	case 77:
		nMessage2 = TR("مقصد یکسان است", "Response Code Invalid Date 77");
		nMessage3 = TR("روز مالی تراکنش", "Response Code Invalid Date 77");
		break;
	case 78:
		nMessage2 = TR("نامعتبر است", "Response Code Card Is Inactive 78");
		break;
	case 79:
		nMessage2 = TR("کارت فعال نیست", "Response Code Joined Account Is Invalid 79");
		nMessage3 = TR("حساب متصل به کارت", "Response Code Joined Account Is Invalid 79");
		break;
	case 13:
		n_message1 = TR("نامعتبر است", "Response Code Reversal Balance Is Invalid 13");
		nMessage2 = TR("مبلغ", "Response Code Reversal Balance Is Invalid 13");
		nMessage3 = TR("تراکنش اصلاحیه", "Response Code Reversal Balance Is Invalid 13");
		break;
	case 64:
		nMessage2 = TR("نامعتبر است", "Response Code Transaction Balance Is Invalid 64");
		nMessage3 = TR("مبلغ تراکنش", "Response Code Transaction Balance Is Invalid 64");
		break;
	case 25:
		nMessage2 = TR("نامعتبر است", "Response Code Transaction Not Found 25");
		break;
	case 91:
		n_message1 = TR("تراکنش یافت نشد", "Response Code Inactive Switch Or Issuer 91");
		nMessage2 = TR("صادر کننده", "Response Code Inactive Switch Or Issuer 91");
		nMessage3 = TR("یا سوییچ", "Response Code Inactive Switch Or Issuer 91");
		break;
	case 92:
		nMessage2 = TR("فعال نمی باشد", "Response Code Not Found Route To Send Transaction 92");
		nMessage3 = TR("مسیر برای ارسال", "Response Code Not Found Route To Send Transaction 92");
		break;
	case 93:
	case 90:
		nMessage2 = TR("تراکنش یافت نشد", "Response Code Transaction Not Done Successful 93 90");
		nMessage3 = TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90");
		break;
	case 94:
		nMessage2 = TR("انجام نشد", "Response Code Repetitive Transaction Send 94");
		nMessage3 = TR("ارسال تراکنش", "Response Code Repetitive Transaction Send 94");
		break;
	case 96:
		nMessage2 = TR("تکراری", "Response Code System Fault In Transaction 96");
		break;
	case 80:
		nMessage2 = TR("بروز خطای سیستمی", "Response Code Transaction Incomplete 80");
		nMessage3 = TR("تراکنش", "Response Code Transaction Incomplete 80");
		break;
	case 81:
		n_message1 = TR("اقساطی بیشتراست", "Error 81");
		nMessage2 = TR("اعتبار اقساطی", "Error 81");
		nMessage3 = TR("کل کارت", "Error 81");
		break;
	case 82:
		n_message1 = TR("کافی نمی باشد", "Error 82");
		nMessage2 = TR("اعتبار اقساطی", "Error 82");
		nMessage3 = TR("دوره کارت", "Error 82");
		break;
	case 83:
		n_message1 = TR("کافی نمی باشد", "Error 83");
		break;
	case 84:
		n_message1 = TR("انجام نگردید", "Response Code Destination Bank Is Inactive 84");
		nMessage2 = TR("سامانه", "Response Code Destination Bank Is Inactive 84");
		nMessage3 = TR("یا بانک مقصد", "Response Code Destination Bank Is Inactive 84");
		break;
	case 97:
		n_message1 = TR("غیر فعال است", "Response Code Change Key Process 97");
		nMessage2 = TR("فرایند تغییر", "Response Code Change Key Process 97");
		nMessage3 = TR("کلید درحال انجام", "Response Code Change Key Process 97");
		break;
	case 17:
		nMessage2 = TR("است", "Response Code Canceled By User 17");
		nMessage3 = TR("مشتری تراکنش", "Response Code Canceled By User 17");
		break;
	case 20:
		nMessage2 = TR("را لغو کرد", "Response Code Recieved Code Is Invalid 20");
		nMessage3 = TR("پاسخ دریافتی", "Response Code Recieved Code Is Invalid 20");
		break;
	case 21:
		nMessage2 = TR("نامعتبر است", "Response Code No Operation 21");
		nMessage3 = TR("هیچ عملیاتی", "Response Code No Operation 21");
		break;
	case 22:
		nMessage2 = TR("انجام نشد", "Response Code Merchant Internal Errror 22");
		break;
	case 68:
		nMessage2 = TR("خطای داخلی", "Response Code Recieve Response With Too Delay 68");
		nMessage3 = TR("پاسخ با تاخیر", "Response Code Recieve Response With Too Delay 68");
		break;

	case 2:
	case 4:
	case 7:
	case 67:
	case -1:
		break;
	default:
		nMessage2 = TR("رسیدگی نشد", "Response Code Error");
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
		nMessage2 = TR("موجودی(ریال)", "Internal Error");
		nMessage3 = TR("خطای داخلی", "Internal Error");
		break;
	case COMM_ERR_BUSY:
		nMessage2 = TR("دریافت گردید", "Comm Error Busy");
		break;
	case COMM_ERR_NODIALTONE:
		nMessage2 = TR("خط اشغال است", "Comm Error Nodialtone");
		nMessage3 = TR("خط تلفن", "Comm Error Nodialtone");
		break;
	case COMM_ERR_NOSERVER:
		//nMessage2 = TR("وجود ندارد", "Comm Error Noserver");
		//nMessage3 = TR("ارتباط با مرکز", "Comm Error Noserver");
		nMessage2 = TR("مانده در دسترس", "Communication With Center Is Not Established");
		break;
	case COMM_ERR_NOSETTING:
		nMessage2 = TR("مقدور نمی باشد", "Comm Error Nosetting");
		nMessage3 = TR("تنظیمات ارتباطی", "Comm Error Nosetting");
		break;
	case COMM_ERR_SENDINGFAILED:
		n_message1 = TR("موجود نمی باشد", "Comm Error Sendingfailed");
		nMessage2 = TR("خطا در", "Comm Error Sendingfailed");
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
	case COMM_ERR_RECEIVEERROR:	
		nMessage2 = TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation");
		break;
	case COMM_ERR_BADFORMAT:
		nMessage2 = TR("تراکنش ناموفق بود.", "Comm Error Badformat");
		break;
	case PPP_ERR_NOCARIER:
		nMessage2 = TR("دریافت اطلاعات", "Ppp Error Nocarier");
		nMessage3 = TR("امکان برقراری", "Ppp Error Nocarier");
		break;
	case PPP_ERR_CONNECTFAILED:
		nMessage2 = TR("ارتباط نیست", "Ppp Error Connectfailed");
		break;
	case PPP_ERR_OTHERERROR:
		nMessage2 = TR("خطا در ارتباط", "Ppp Error Othererror");
		break;
	case PPP_ERR_NO_CHANNEL:
		nMessage2 = TR("بروز خطای ارتباطی", "Ppp Error No Channel");
		nMessage3 = TR("کانال ارتباطی", "Ppp Error No Channel");
		break;
	case PPP_ERR_NO_MODEM:
		nMessage2 = TR("وجود ندارد", "Ppp Error No Modem");
		break;
	case PPP_ERR_CANNOT_CONFIGURE:
		n_message1 = TR("مودم وجود ندارد", "Ppp Error Cannot Configure");
		nMessage2 = TR("تنظیمات ارتباطی", "Ppp Error Cannot Configure");
		nMessage3 = TR("قابل اعمال", "Ppp Error Cannot Configure");
		break;
	case PPP_ERR_CANNOT_START:
		nMessage2 = TR("نمی باشد", "Ppp Error Cannot Start");
		nMessage3 = TR("بروز خطا", "Ppp Error Cannot Start");
		break;
	case PPP_ERR_CANNOT_CONNECT:
		n_message1 = TR("در شروع ارتباط", "Ppp Error Cannot Connect");
		nMessage2 = TR("امکان", "Ppp Error Cannot Connect");
		nMessage3 = TR("برقراری ارتباط", "Ppp Error Cannot Connect");
		break;
	case PPP_ERR_CONNECTION_REFUSED:
		nMessage2 = TR("مقدور نمی باشد", "Ppp Error Connection Refused");
		nMessage3 = TR("ممانعت از", "Ppp Error Connection Refused");
		break;
	case PPP_ERR_HOST_DOWN:
		nMessage2 = TR("برقراری ارتباط", "Ppp Error Host Down");
		break;
	case PPP_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("مرکز در دسترس نیست", "Ppp Error Host Unreachable");
		nMessage3 = TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable");
		break;
	case PPP_ERR_TIMEOUT:
		nMessage2 = TR("اشتباه است", "Ppp Error Timeout");
		break;
	case LAN_ERR_NO_CHANNEL:
		nMessage2 = TR("اتمام وقت", "LAN Error No Channel");
		nMessage3 = TR("کانال ارتباطی", "LAN Error No Channel");
		break;
	case LAN_ERR_NO_ETHERNET:
		nMessage2 = TR("شبکه وجود ندارد", "LAN Error No Ethernet");
		nMessage3 = TR("ارتباط شبکه", "LAN Error No Ethernet");
		break;
	case LAN_ERR_CANNOT_CONFIGURE:
		nMessage2 = TR("موجود نیست", "LAN Error Cannot Configure");
		nMessage3 = TR("تنظیمات شبکه", "LAN Error Cannot Configure");
		break;
	case LAN_ERR_CANNOT_START:
		nMessage2 = TR("قابل اعمال نیست", "LAN Error Cannot Start");
		nMessage3 = TR("بروز خطا در", "LAN Error Cannot Start");
		break;
	case LAN_ERR_CANNOT_CONNECT:
		n_message1 = TR("شروع ارتباط شبکه", "LAN Error Cannot Connect");
		nMessage2 = TR("امکان برقراری", "LAN Error Cannot Connect");
		nMessage3 = TR("ارتباط شبکهای", "LAN Error Cannot Connect");
		break;
	case LAN_ERR_CONNECTION_REFUSED:
		n_message1 = TR("مقدور نمی باشد", "LAN Error Connection Refused");
		nMessage2 = TR("ممانعت", "LAN Error Connection Refused");
		nMessage3 = TR("از برقراری", "LAN Error Connection Refused");
		break;
	case LAN_ERR_HOST_DOWN:
		nMessage2 = TR("ارتباط شبکه", "LAN Error Host Down");
		nMessage3 = TR("مرکز", "LAN Error Host Down");
		break;
	case LAN_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("در دسترس نیست", "LAN Error Host Unreachable");
		nMessage3 = TR("تنظیمات ارتباطی", "LAN Error Host Unreachable");
		break;
	case LAN_ERR_TIMEOUT:
		nMessage2 = TR("شبکه اشتباه است", "LAN Error Timeout");
		break;
	default:
		nMessage2 = TR("تراکنش ناموفق بود.", "Comm Error Badformat");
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



