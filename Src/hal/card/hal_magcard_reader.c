#include "hal/card/hal_magcard_reader.h"
#include "app/log/debug.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_magcard.h"



bool magnetic_card_reader_is_swiped() {
	return (pal_magcard_swiped() == 0);
}
int magnetic_card_reader_open(void) {
	pal_magcard_open();
	return 1;
}
void magnetic_card_reader_close(void) {
	pal_magcard_close();
}
int magnetic_card_reader_read(char* outputTrack2) {
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//magneticCardReader_reset();
	while (pal_magcard_swiped() != 0) {// no swipe?
		if (keyboard_is_pressed_cancle_key()) {// if cancel is pressed just return		
			return 0;
		}
		if (timer_is_timed_out(&timer)) {// if timeout's been reached return BUGGY
			return 0;
		}
	}
	unsigned char u_ret = pal_magcard_read(0, (unsigned char*)outputTrack2, 0);
	if ((u_ret & 0x02u) == 0u) {
		LOG_WARN(LOG_MOD_CARD, "Magstripe capture failed: sdk_rc=%u", (unsigned int)u_ret);
	} else {
		LOG_DBG(LOG_MOD_CARD, "Magstripe capture complete");
	}
	return (u_ret & 0x02u);
}
int magnetic_card_reader_read_without_waitting(char* outputTrack2) {
	unsigned char u_ret;
	if (pal_magcard_swiped() != 0) {// no swipe? just return
		return 0;
	}

	

	u_ret = pal_magcard_read(0, (unsigned char *)outputTrack2, 0);
	

	magnetic_card_reader_reset();

	if ((u_ret & 0x02u) == 0u) {
		LOG_WARN(LOG_MOD_CARD, "Magstripe capture failed: sdk_rc=%u", (unsigned int)u_ret);
	} else {
		LOG_DBG(LOG_MOD_CARD, "Magstripe capture complete");
	}
	return (u_ret & 0x02u);
}
void magnetic_card_reader_reset() {
	pal_magcard_reset();
}



/* Card Track2 parsing & issuer BIN resolution */

void common_extract_card_number(char* track2, char* cardno) {
    int n_eq_index;
    char* lpEq = hps_cstr_find_char(track2, '=');
    if (lpEq) {
        n_eq_index = lpEq - track2;
    }
    else {
        n_eq_index = 19;
    }
    hps_cstr_copy_padded(cardno, track2, n_eq_index);
    cardno[n_eq_index] = '\0';
}
void common_extract_emv_card_number(char* track2, char* cardno) {
	int n_eq_index;
	char* lpEq = hps_cstr_find_char(track2, 'D');
	if (lpEq) {
		n_eq_index = lpEq - track2;
	}
	else {
		n_eq_index = 19;
	}
	hps_cstr_copy_padded(cardno, track2, n_eq_index);
	cardno[n_eq_index] = '\0';
}
void common_extract_expire_date(char* track2, char* expiredate) {
    int n_eq_index;
    char* lpEq = hps_cstr_find_char(track2, '=');
    if (lpEq) {
        n_eq_index = lpEq - track2;
    }
    else {
        n_eq_index = 19;
    }
    hps_memset(expiredate, 0, 5);
    hps_cstr_copy_padded(expiredate, track2 + n_eq_index + 1, 4);
}
void common_format_track2_data(char* track2, char* output) {
    char* lpEq;
    hps_cstr_copy_unbounded(output, track2);
    lpEq = hps_cstr_find_char(output, '=');
    if (lpEq) {
        *lpEq = 'D';
    }
}
typedef struct {
	const char *bin;
	const char *fa;
	const char *en;
} card_issuer_bin_entry_t;

static const card_issuer_bin_entry_t k_card_issuer_bins[] = {
	{ "603799", "بانک ملی ایران", "Bank Melli Iran" },
	{ "603769", "بانک صادرات", "Bank Saderat" },
	{ "610433", "بانک ملت", "Bank Mellat" },
	{ "589210", "بانک سپه", "Bank Sepah" },
	{ "627353", "بانک تجارت", "Bank Tejarat" },
	{ "585983", "بانک تجارت", "Bank Tejarat" },
	{ "627488", "بانک کارآفرین", "Karafarin Bank" },
	{ "603770", "بانک کشاورزی", "Bank Keshavarzi" },
	{ "639217", "بانک کشاورزی", "Bank Keshavarzi" },
	{ "627884", "بانک پارسیان", "Parsian Bank" },
	{ "622106", "بانک پارسیان", "Parsian Bank" },
	{ "628023", "بانک مسکن", "Bank Maskan" },
	{ "589463", "بانک رفاه", "Refah Bank" },
	{ "502229", "بانک پاسارگاد", "Bank Pasargad" },
	{ "639347", "بانک پاسارگاد", "Bank Pasargad" },
	{ "627412", "اقتصاد نوین", "EN Bank" },
	{ "627381", "سپه(انصار سابق)", "Bank Sepah (Ansar)" },
	{ "621986", "بانک سامان", "Saman Bank" },
	{ "639346", "بانک سینا", "Sina Bank" },
	{ "504706", "بانک شهر", "Shahr Bank" },
	{ "502806", "بانک شهر", "Shahr Bank" },
	{ "639607", "بانک سرمایه", "Sarmayeh Bank" },
	{ "627760", "پست بانک ایران", "Post Bank of Iran" },
	{ "606373", "بانک مهر ایران", "Mehr Iran Bank" },
	{ "636214", "بانک آینده", "Ayandeh Bank" },
	{ "627961", "صنعت و معدن", "Bank of Industry & Mine" },
	{ "502938", "بانک دی", "Day Bank" },
	{ "628157", "اعتباری توسعه", "Tosee Credit Inst." },
	{ "627648", "توسعه صادرات", "Export Dev. Bank" },
	{ "207177", "توسعه صادرات", "Export Dev. Bank" },
	{ "504172", "بانک رسالت", "Resalat Bank" },
	{ "502908", "توسعه تعاون", "Tosee Taavon Bank" },
	{ "505785", "ایران زمین", "Iran Zamin Bank" },
	{ "505416", "بانک گردشگری", "Tourism Bank" },
	{ "636949", "سپه(حکمت سابق)", "Bank Sepah (Hekmat)" },
	{ "639599", "سپه(قوامین سابق)", "Bank Sepah (Ghavamin)" },
	{ "639591", "سپه(قوامین سابق)", "Bank Sepah (Ghavamin)" },
	{ "505809", "بانک خاورمیانه", "Middle East Bank" },
	{ "585947", "بانک خاورمیانه", "Middle East Bank" },
	{ "505801", "سپه(کوثر سابق)", "Bank Sepah (Kosar)" },
	{ "606256", "موسسه  ملل", "Melal Credit Inst." },
	{ "300033", "ستارگان سپیر", "Setaregan Sepir" },
	{ "581874", "ایران ونزوئل", "Iran-Venezuela Bank" },
	{ "507677", "موسسه اع. نور", "Noor Credit Inst." },
	{ "186214", "بانک آینده", "Ayandeh Bank" },
	{ "636795", "بانک مرکزی", "Central Bank of Iran" },
	{ "16606", "بانک مرکزی", "Central Bank of Iran" },
	{ "639370", "بانک مرکزی", "Central Bank of Iran" },
};

const char* card_get_issuer_bank_name_utf8(const char* szBin) {
	unsigned int i;
	if (!szBin || szBin[0] == '\0') return TR("بانک نامشخص", "Unknown Issuer");
	if (hps_cstr_compare_n(szBin, "16606", 5) == 0) return TR("بانک مرکزی", "Central Bank of Iran");
	for (i = 0u; i < (unsigned int)(sizeof(k_card_issuer_bins) / sizeof(k_card_issuer_bins[0])); ++i) {
		if (hps_cstr_compare_n(szBin, k_card_issuer_bins[i].bin, 6) == 0) {
			return TR(k_card_issuer_bins[i].fa, k_card_issuer_bins[i].en);
		}
	}
	return TR("بانک نامشخص", "Unknown Issuer");
}
