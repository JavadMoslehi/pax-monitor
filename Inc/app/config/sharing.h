#ifndef APP_CONFIG_SHARING_H
#define APP_CONFIG_SHARING_H

typedef struct {
    unsigned short u_overall_discount;
    unsigned short u_mer_discount;
    unsigned short u_mer_dis_part[9];
    unsigned char  u_reserved[9];
    unsigned char  ub_w_sale_id;
    unsigned char  u_name[24 + 1];
    unsigned char  organization_code[8];
    unsigned char  u_service_code[8];
    unsigned char  u_seq_code[8];
    unsigned char  u_year_code[8];
    unsigned char  u_period_code[8];
    unsigned char  u_bank_code[8];
} sharing;

#endif /* APP_CONFIG_SHARING_H */
