#ifndef APP_CONFIG_SHIFT_BATCHH_INFO_H
#define APP_CONFIG_SHIFT_BATCHH_INFO_H

#include "app/merchant/business_id.h"

typedef  struct  tagShiftBatchhInfo
{
	uint32_t	m_dw_shift_no;
	char	m_sz_date1[8+1];
	char	m_sz_time1[6+1];
	char	m_sz_date2[8+1];
	char	m_sz_time2[6+1];
	char    m_sz_user_id[10+1];
	int	    m_by_shift_type;//normal : m_byShiftType = 0 ,normal : user = 1, Automatic : m_byShiftType = 2

}shift_batchh_info;

#endif /* APP_CONFIG_SHIFT_BATCHH_INFO_H */
