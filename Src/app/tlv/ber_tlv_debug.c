#include "app/tlv/ber_tlv.h"
#include "app/log/debug.h"

void ber_tlv_debug_node(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *node) {
    int32_t i;

    if (!enabled || node == NULL || !log_is_enabled(LOG_MOD_TLV, LOG_LVL_TRACE)) {
        return;
    }
    debug_log_emit(LOG_LVL_TRACE, LOG_MOD_TLV, file, func, line,
                   "TLV: tag=%lX bytes=%lu children=%lu",
                   (unsigned long)node->tag, (unsigned long)node->length,
                   (unsigned long)node->number_of_child);
    for (i = 0; i < node->number_of_child; ++i) {
        ber_tlv_debug_node(enabled, file, func, line, node->child[i]);
    }
}
void ber_tlv_debug_array(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *arr, int32_t count) {
    if (arr && count > 0) { int32_t i; for (i = 0; i < count; i++) ber_tlv_debug_node(enabled, file, func, line, &arr[i]); }
}
