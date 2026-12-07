#include "tlv/ber_tlv.h"
#include "app/debug.h"

void ber_tlv_debug_node(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *node) {
    int32_t i;
    if (!node) return;
    debug_send_to_port(enabled, file, func, line, "------------------------------------------------", NULL);
    debug_send_to_port(enabled, file, func, line, NULL, "{tag: %llX}", (unsigned long long)node->tag);
    debug_send_to_port(enabled, file, func, line, NULL, "{length: %04X}", (unsigned int)node->length);
    if (enabled) debug_log_hex(LOG_LVL_DBG, LOG_MOD_TLV, file, func, line, "value", node->value, (size_t)node->length);
    debug_send_to_port(enabled, file, func, line, NULL, "{numberOfChild: %04X}", node->number_of_child);
    for (i = 0; i < node->number_of_child; i++) { debug_send_to_port(enabled, file, func, line, "[", NULL); ber_tlv_debug_node(enabled, file, func, line, node->child[i]); debug_send_to_port(enabled, file, func, line, "]", NULL); }
    debug_send_to_port(enabled, file, func, line, "------------------------------------------------", NULL);
}
void ber_tlv_debug_array(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *arr, int32_t count) {
    if (arr && count > 0) { int32_t i; for (i = 0; i < count; i++) ber_tlv_debug_node(enabled, file, func, line, &arr[i]); }
}
