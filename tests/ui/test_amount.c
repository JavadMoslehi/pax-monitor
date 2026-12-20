#include "hps/ui/hps_menu.h"
#include <assert.h>
#include <string.h>

typedef struct {
    const char *keys;
    size_t index;
    char shown[32];
    size_t draws;
} input_case_t;

static int32_t poll(void *ctx)
{
    input_case_t *sample = ctx;
    int32_t key = sample->keys[sample->index];
    if (key == 0) return HPS_KEY_ENTER;
    ++sample->index;
    if (key == '.') return HPS_KEY_NONE;
    if (key == '+') return HPS_KEY_00;
    return key == '-' ? HPS_KEY_CLEAR : key;
}

static void draw(int32_t line, const char *text, void *ctx)
{
    input_case_t *sample = ctx;
    assert(line == 3 && strlen(text) < sizeof(sample->shown));
    ++sample->draws;
    memcpy(sample->shown, text, strlen(text) + 1u);
}

static void check(const char *keys, const char *raw, const char *formatted)
{
    hps_ui_ops_t ops = {0};
    hps_input_spec_t spec = {0};
    input_case_t sample = {0};
    char buf[13] = {0};
    sample.keys = keys;
    ops.poll_key = poll;
    ops.draw_center = draw;
    spec.line = 3;
    spec.mode = HPS_INPUT_AMOUNT;
    spec.max_len = 12u;
    spec.group_thousands = true;
    assert(hps_ui_read_input(&ops, &sample, &spec, buf, sizeof(buf), NULL) == HPS_OK);
    if (strchr(keys, '.') != NULL) assert(sample.draws == 4u);
    assert(strcmp(raw, buf) == 0);
    assert(strcmp(formatted, sample.shown) == 0);
}

static void check_digits(const char *keys, size_t limit, int allow_zero,
                         const char *expected, unsigned int draws)
{
    hps_ui_ops_t ops = {0};
    hps_input_spec_t spec = {0};
    input_case_t sample = {0};
    char buf[12] = {0};
    sample.keys = keys;
    ops.poll_key = poll;
    ops.draw_center = draw;
    spec.line = 3;
    spec.mode = HPS_INPUT_DIGITS;
    spec.min_len = 1u;
    spec.max_len = limit;
    spec.allow_leading_zero = allow_zero != 0;
    assert(hps_ui_read_input(&ops, &sample, &spec, buf, sizeof(buf), NULL) == HPS_OK);
    assert(sample.draws == draws);
    assert(strcmp(expected, buf) == 0);
    assert(strcmp(expected, sample.shown) == 0);
}

int main(void)
{
    check_digits("...09..123456789....4...", 11u, 1, "09123456789", 12u);
    check_digits("...0..3....5...-...2...", 1u, 0, "2", 4u);
    /* Initial draw, 2, double zero, clear. Polls and rejected zero do not redraw. */
    check("...0..2........+...-........", "20", "20");
    check("25", "25", "25");
    check("259", "259", "259");
    check("2595", "2595", "2,595");
    check("25952", "25952", "25,952");
    check("259525", "259525", "259,525");
    check("259525-", "25952", "25,952");
    check("123456789012", "123456789012", "123,456,789,012");
    return 0;
}
