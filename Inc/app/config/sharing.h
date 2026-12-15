#ifndef APP_CONFIG_SHARING_H
#define APP_CONFIG_SHARING_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"

typedef struct {
    unsigned short u_overall_discount;
    unsigned short u_mer_discount;
    unsigned short u_mer_dis_part[9];
    hps_vec_storage(u_reserved, unsigned char, 9);
    unsigned char  ub_w_sale_id;
    hps_cstr_bytes_field(u_name, unsigned char, 24);
    hps_vec_storage(organization_code, unsigned char, 8);
    hps_vec_storage(u_service_code, unsigned char, 8);
    hps_vec_storage(u_seq_code, unsigned char, 8);
    hps_vec_storage(u_year_code, unsigned char, 8);
    hps_vec_storage(u_period_code, unsigned char, 8);
    hps_vec_storage(u_bank_code, unsigned char, 8);
} sharing;

#endif /* APP_CONFIG_SHARING_H */
