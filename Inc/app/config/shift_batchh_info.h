#ifndef APP_CONFIG_SHIFT_BATCHH_INFO_H
#define APP_CONFIG_SHIFT_BATCHH_INFO_H
#include "hps/string/hps_fixed_str.h"

#include "app/merchant/business_id.h"

typedef  struct  tagShiftBatchhInfo
{
	uint32_t	m_dw_shift_no;
	hps_cstr_field(m_sz_date1, 8);
	hps_cstr_field(m_sz_time1, 6);
	hps_cstr_field(m_sz_date2, 8);
	hps_cstr_field(m_sz_time2, 6);
	hps_cstr_field(m_sz_user_id, 10);
	int	    m_by_shift_type;//normal : m_byShiftType = 0 ,normal : user = 1, Automatic : m_byShiftType = 2

}shift_batchh_info;

#endif /* APP_CONFIG_SHIFT_BATCHH_INFO_H */
