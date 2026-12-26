#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
src="Src/app/i18n/text.c Src/app/i18n/language.c Src/hps/i18n/hps_i18n.c"
$cc -IInc -std=c89 -pedantic-errors -Wall -Wextra -Werror $src tests/i18n/test_text.c -o "$d/text"
"$d/text"
$cc -IInc -std=gnu99 -DRELEASE -ffunction-sections -fdata-sections -Wl,--gc-sections \
    $src tests/i18n/test_dialog.c Src/app/ui/app_ui.c Src/hps/base/hps_object_text.c Src/hps/string/cstr.c Src/hps/memory/hps_mem.c -o "$d/dialog"
"$d/dialog"
echo 'PASS bilingual catalog, menu language change, fallback, borrowed strings and dialog capacity'
$cc -IInc -std=c89 -pedantic-errors -Wall -Wextra -Werror Src/hps/i18n/hps_i18n.c tests/i18n/test_hps_i18n.c -o "$d/independent"
"$d/independent"
echo 'PASS freestanding i18n API with two contexts and three languages'
