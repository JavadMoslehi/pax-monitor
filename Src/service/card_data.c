#include "app/i18n/text.h"
#include "service/card_data.h"
#include "app/i18n/language.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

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
	text_id_t name;
} card_issuer_bin_entry_t;

static const card_issuer_bin_entry_t k_card_issuer_bins[] = {
	{ "603799", TXT_ID_BANK_MELLI_IRAN },
	{ "603769", TXT_ID_BANK_SADERAT },
	{ "610433", TXT_ID_BANK_MELLAT },
	{ "589210", TXT_ID_BANK_SEPAH },
	{ "627353", TXT_ID_BANK_TEJARAT },
	{ "585983", TXT_ID_BANK_TEJARAT },
	{ "627488", TXT_ID_KARAFARIN_BANK },
	{ "603770", TXT_ID_BANK_KESHAVARZI },
	{ "639217", TXT_ID_BANK_KESHAVARZI },
	{ "627884", TXT_ID_PARSIAN_BANK },
	{ "622106", TXT_ID_PARSIAN_BANK },
	{ "628023", TXT_ID_BANK_MASKAN },
	{ "589463", TXT_ID_REFAH_BANK },
	{ "502229", TXT_ID_BANK_PASARGAD },
	{ "639347", TXT_ID_BANK_PASARGAD },
	{ "627412", TXT_ID_EN_BANK },
	{ "627381", TXT_ID_BANK_SEPAH_ANSAR },
	{ "621986", TXT_ID_SAMAN_BANK },
	{ "639346", TXT_ID_SINA_BANK },
	{ "504706", TXT_ID_SHAHR_BANK },
	{ "502806", TXT_ID_SHAHR_BANK },
	{ "639607", TXT_ID_SARMAYEH_BANK },
	{ "627760", TXT_ID_POST_BANK_OF_IRAN },
	{ "606373", TXT_ID_MEHR_IRAN_BANK },
	{ "636214", TXT_ID_AYANDEH_BANK },
	{ "627961", TXT_ID_BANK_OF_INDUSTRY_MINE },
	{ "502938", TXT_ID_DAY_BANK },
	{ "628157", TXT_ID_TOSEE_CREDIT_INST },
	{ "627648", TXT_ID_EXPORT_DEV_BANK },
	{ "207177", TXT_ID_EXPORT_DEV_BANK },
	{ "504172", TXT_ID_RESALAT_BANK },
	{ "502908", TXT_ID_TOSEE_TAAVON_BANK },
	{ "505785", TXT_ID_IRAN_ZAMIN_BANK },
	{ "505416", TXT_ID_TOURISM_BANK },
	{ "636949", TXT_ID_BANK_SEPAH_HEKMAT },
	{ "639599", TXT_ID_BANK_SEPAH_GHAVAMIN },
	{ "639591", TXT_ID_BANK_SEPAH_GHAVAMIN },
	{ "505809", TXT_ID_MIDDLE_EAST_BANK },
	{ "585947", TXT_ID_MIDDLE_EAST_BANK },
	{ "505801", TXT_ID_BANK_SEPAH_KOSAR },
	{ "606256", TXT_ID_MELAL_CREDIT_INST },
	{ "300033", TXT_ID_SETAREGAN_SEPIR },
	{ "581874", TXT_ID_IRAN_VENEZUELA_BANK },
	{ "507677", TXT_ID_NOOR_CREDIT_INST },
	{ "186214", TXT_ID_AYANDEH_BANK },
	{ "636795", TXT_ID_CENTRAL_BANK_OF_IRAN },
	{ "16606", TXT_ID_CENTRAL_BANK_OF_IRAN },
	{ "639370", TXT_ID_CENTRAL_BANK_OF_IRAN },
};

const char* card_get_issuer_bank_name_utf8(const char* szBin) {
	unsigned int i;
	if (!szBin || szBin[0] == '\0') return TXT(UNKNOWN_ISSUER);
	if (hps_cstr_compare_n(szBin, "16606", 5) == 0) return TXT(CENTRAL_BANK_OF_IRAN);
	for (i = 0u; i < (unsigned int)(sizeof(k_card_issuer_bins) / sizeof(k_card_issuer_bins[0])); ++i) {
		if (hps_cstr_compare_n(szBin, k_card_issuer_bins[i].bin, 6) == 0) {
			return text_get(k_card_issuer_bins[i].name);
		}
	}
	return TXT(UNKNOWN_ISSUER);
}
