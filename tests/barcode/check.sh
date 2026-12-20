set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
${CC:-cc} -IInc -std=c89 -pedantic-errors -Wall -Wextra -Werror tests/barcode/test_barcode.c Src/hps/barcode/*.c Src/hal/ui/hal_raster.c Src/hps/memory/hps_mem.c Src/hps/base/hps_policy.c -o "$d/test"
(cd "$d" && ./test)
(cd "$d" && printf "%s\n" "aaa5b0bd33ca8a4e945297cb8d74f839602aa2799da59b54cf28c2847b00b4a8  qr.pbm" "3b75e06e9bb98553499efb84ae312abbb384cec7d4b7adb4203eb0e03ee5ef06  linear.pbm" | sha256sum -c -)
echo 'PASS barcode and raster'
