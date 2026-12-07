#include "hps/container/hps_fixed_vec.h"
#include "hps/memory/hps_memory.h"

/* ==================== Generic Typed Fixed Vector ==================== */

void hps_vec_rt_init(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz) {
    if (!data || !len) return;
    hps_memset(data, 0, cap * elem_sz);
    *len = 0u;
}

void hps_vec_rt_wipe(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz) {
    if (!data || !len) return;
    hps_secure_zero(data, cap * elem_sz);
    *len = 0u;
}

hps_status hps_vec_rt_validate(const void *src, size_t count, size_t elem_sz, hps_elem_policy_fn policy) {
    size_t i;
    const unsigned char *bytes;
    if (count > 0u && !src) return HPS_ERR_NULL_ARG;
    if (!policy) return HPS_OK;
    bytes = (const unsigned char *)src;
    for (i = 0u; i < count; ++i) {
        if (!policy(bytes + (i * elem_sz))) {
            return HPS_ERR_POLICY_VIOLATION;
        }
    }
    return HPS_OK;
}

hps_status hps_vec_rt_assign(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy) {
    hps_status st;
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (count > cap) return HPS_ERR_OVERFLOW;
    st = hps_vec_rt_validate(src, count, elem_sz, policy);
    if (st != HPS_OK) return st;
    if (count > 0u) {
        hps_memmove(data, src, count * elem_sz);
    }
    if (count < cap) {
        hps_memset((unsigned char *)data + (count * elem_sz), 0, (cap - count) * elem_sz);
    }
    *len = count;
    return HPS_OK;
}

hps_status hps_vec_rt_append(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy) {
    hps_status st;
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (count > (cap - *len)) return HPS_ERR_OVERFLOW;
    st = hps_vec_rt_validate(src, count, elem_sz, policy);
    if (st != HPS_OK) return st;
    if (count > 0u) {
        hps_memmove((unsigned char *)data + (*len * elem_sz), src, count * elem_sz);
        *len += count;
    }
    return HPS_OK;
}

hps_status hps_vec_rt_push(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz,
                          const void *HPS_RESTRICT elem, hps_elem_policy_fn policy) {
    if (!data || !len || !elem) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (*len == cap) return HPS_ERR_OVERFLOW;
    if (policy && !policy(elem)) return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy((unsigned char *)data + (*len * elem_sz), elem, elem_sz);
    *len += 1u;
    return HPS_OK;
}

hps_status hps_vec_rt_pop(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, void *HPS_RESTRICT out_elem) {
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (*len == 0u) return HPS_ERR_UNDERFLOW;
    *len -= 1u;
    if (out_elem) {
        hps_memcpy(out_elem, (unsigned char *)data + (*len * elem_sz), elem_sz);
    }
    hps_memset((unsigned char *)data + (*len * elem_sz), 0, elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_get_at(const void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index, void *HPS_RESTRICT out_elem) {
    if (!data || !out_elem) return HPS_ERR_NULL_ARG;
    if (index >= len) return HPS_ERR_OUT_OF_RANGE;
    hps_memcpy(out_elem, (const unsigned char *)data + (index * elem_sz), elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_set_at(void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index,
                            const void *HPS_RESTRICT elem, hps_elem_policy_fn policy) {
    if (!data || !elem) return HPS_ERR_NULL_ARG;
    if (index >= len) return HPS_ERR_OUT_OF_RANGE;
    if (policy && !policy(elem)) return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy((unsigned char *)data + (index * elem_sz), elem, elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_erase_at(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, size_t index) {
    unsigned char *bytes;
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (index >= *len) return HPS_ERR_OUT_OF_RANGE;
    bytes = (unsigned char *)data;
    if (index + 1u < *len) {
        hps_memmove(bytes + (index * elem_sz),
                bytes + ((index + 1u) * elem_sz),
                (*len - index - 1u) * elem_sz);
    }
    *len -= 1u;
    hps_memset(bytes + (*len * elem_sz), 0, elem_sz);
    return HPS_OK;
}

bool hps_vec_rt_equals(const void *a, size_t len_a, const void *b, size_t len_b, size_t elem_sz) {
    if (!a || !b || len_a != len_b) return false;
    return (len_a == 0u) ? true : (hps_memcmp(a, b, len_a * elem_sz) == 0);
}
