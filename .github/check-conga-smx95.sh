#!/usr/bin/env bash
# Checks a finished conga-SMX95 build. Usage: check-conga-smx95.sh <build directory>
set -euo pipefail

build=${1:?usage: $0 <build directory>}
failed=0

check() { # description, wanted, found
	if [ "$2" = "$3" ]; then
		echo "ok    $1: $3"
	else
		echo "FAIL  $1: wanted '$2', found '$3'"
		failed=1
	fi
}

prop() { # device tree, node, property
	fdtget "$build/$1" "$2" "$3" 2>/dev/null || echo missing
}

full=dts/dt.dtb
spl=spl/u-boot-spl.dtb
console=/soc/bus@44000000/serial@44380000
emmc=/soc/bus@42800000/mmc@42850000
sdcard=/soc/bus@42800000/mmc@42860000
norflash=/soc/bus@42000000/spi@425e0000

check "model" "congatec conga-SMX95" "$(prop $full / model)"
for dtb in $full $spl; do
	check "$dtb console" okay "$(prop "$dtb" $console status)"
	check "$dtb eMMC" okay "$(prop "$dtb" $emmc status)"
	check "$dtb SD card" okay "$(prop "$dtb" $sdcard status)"
	check "$dtb SPI flash" okay "$(prop "$dtb" $norflash status)"
done
check "eMMC bus width" 8 "$(prop $full $emmc bus-width)"
check "SD card stays at 3.3 V" "" "$(prop $full $sdcard no-1-8-v)"

# The System Manager owns the PMIC bus. U-Boot must not touch it.
check "PMIC bus" disabled "$(prop $full /soc/bus@44000000/i2c@44340000 status)"

# SPL is loaded at 0x20480000 and its early heap ends at the stack, 0x204d6000.
size=$(stat -c %s "$build/spl/u-boot-spl.bin")
limit=$((0x204d6000 - 0x20480000 - 0x10000 - 0x4000))
if [ "$size" -le "$limit" ]; then
	echo "ok    SPL size: $size of $limit bytes"
else
	echo "FAIL  SPL size: $size, limit $limit bytes"
	failed=1
fi

exit $failed
