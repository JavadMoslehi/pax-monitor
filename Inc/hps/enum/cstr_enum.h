/*  */
/* Created by j-moslehi on 26.10.26. */
/*  */

#ifndef OPEN5GS_CSTR_ENUM_H
#define OPEN5GS_CSTR_ENUM_H

#include "hps/base/hps_base.h"
#include "hps/memory/hps_memory.h"




#include "hps/base/hps_stddef.h"
#include "hps/base/hps_common.h"
/*
 * Internal mapping entry.
 */
typedef struct hps_cstr_enum_item_s {
    const char *literal;
    size_t length;
    int value;
} hps_cstr_enum_item_t;

/*
 * Avoid unused static-function warnings when the header
 * is included without using its conversion functions.
 */
#if defined(__GNUC__) || defined(__clang__)
#define HPS_CSTR_ENUM_UNUSED __attribute__((unused))
#else
#define HPS_CSTR_ENUM_UNUSED
#endif

/*
 * Internal conversion: string -> integer enum value.
 *
 * Returns zero (UNKNOWN) for invalid or unmatched input.
 */
static HPS_CSTR_ENUM_UNUSED int hps_cstr_enum_find(
    const char *text, size_t capacity,const hps_cstr_enum_item_t *items, size_t count) {
    size_t length = 0;
    size_t i = 0;
    if (text == NULL || capacity == 0U) { return 0; }
    length = 0U;
    while (length < capacity && text[length] != '\0') { ++length; }
    if (length == capacity) { return 0; }
    for (i = 0U; i < count; ++i) {
        if (length == items[i].length && hps_memcmp(text, items[i].literal, length) == 0) {
            return items[i].value;
        }
    }
    return 0;
}

/*
 * Internal conversion: integer enum value -> string.
 */
static HPS_CSTR_ENUM_UNUSED const char *hps_cstr_enum_name(
    int value, const hps_cstr_enum_item_t *items,size_t count){
    size_t i = 0;
    for (i = 0U; i < count; ++i) {
        if (items[i].value == value)
            return items[i].literal;
    }
    return "unknown";
}

/*
 * X-Macro helpers.
 */
#define HPS_DETAIL_CSTR_ENUM_ENTRY(prefix_, id_, literal_) \
    prefix_##_##id_,

#define HPS_DETAIL_CSTR_ENUM_ITEM(prefix_, id_, literal_) \
    { literal_, sizeof(literal_) - 1U, prefix_##_##id_ },

/*
 * Can be used at file scope or block scope.
 *
 * Generates:
 *  - Native enum type
 *  - Static const lookup table
 *
 * The table must contain at least one entry.
 * String keys must be NUL-free string literals.
 */
#define HPS_CSTR_ENUM_DEFINE_STATIC(type_name_, prefix_, table_) \
    typedef enum { \
        prefix_##_UNKNOWN = 0, \
        table_(HPS_DETAIL_CSTR_ENUM_ENTRY, prefix_) \
        prefix_##_COUNT \
    } type_name_; \
    static const hps_cstr_enum_item_t type_name_##_hps_items[] = { table_(HPS_DETAIL_CSTR_ENUM_ITEM, prefix_) }

/*
 * String -> typed enum.
 */
#define HPS_CSTR_ENUM_FROM(type_name_, text_, capacity_) \
    ((type_name_)hps_cstr_enum_find((text_), (capacity_), type_name_##_hps_items, \
        sizeof(type_name_##_hps_items) / sizeof(type_name_##_hps_items[0])))

/*
 * Typed enum -> string.
 */
#define HPS_CSTR_ENUM_TO(type_name_, value_) \
    hps_cstr_enum_name((int)(value_), type_name_##_hps_items, \
        sizeof(type_name_##_hps_items) / sizeof(type_name_##_hps_items[0]))





#endif /* OPEN5GS_CSTR_ENUM_H */
