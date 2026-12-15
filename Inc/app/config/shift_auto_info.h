#ifndef APP_CONFIG_SHIFT_AUTO_INFO_H
#define APP_CONFIG_SHIFT_AUTO_INFO_H
#include "hps/string/hps_fixed_str.h"

#include "app/merchant/business_id.h"

typedef  struct  tagShiftAutoInfo
{
	uint32_t	m_dw_shift_no;
	hps_cstr_field(m_sz_time1, 6);
	hps_cstr_field(m_sz_time2, 6);

}shift_auto_info;

#endif /* APP_CONFIG_SHIFT_AUTO_INFO_H */
