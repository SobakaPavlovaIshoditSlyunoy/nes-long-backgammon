#!/usr/bin/env bash
# macOS build for the nesdoug NES template (same steps as compile.bat).
set -euo pipefail

cd "$(dirname "$0")"

SRC="hello"
ROM="backgammon"

for tool in cc65 ca65 ld65; do
	if ! command -v "$tool" >/dev/null 2>&1; then
		echo "error: $tool not found. Install the toolchain with: brew install cc65" >&2
		exit 1
	fi
done

# Point cc65 at its install prefix when the shell has not set CC65_HOME.
# Homebrew keeps includes and nes.lib in ../share/cc65 next to the real binary.
if [[ -z "${CC65_HOME:-}" ]]; then
	bin_dir="$(cd "$(dirname "$(command -v cc65)")" && pwd -P)"
	if [[ -d "$bin_dir/../share/cc65" ]]; then
		CC65_HOME="$(cd "$bin_dir/../share/cc65" && pwd)"
		export CC65_HOME
	fi
fi

mkdir -p BUILD

cc65 -Oirs "${SRC}.c" --add-source
ca65 crt0.s
ca65 "${SRC}.s" -g
ld65 -C nrom_32k_vert.cfg -o "${ROM}.nes" crt0.o "${SRC}.o" nes.lib -Ln labels.txt --dbgfile dbg.txt

rm -f crt0.o "${SRC}.o"

mv -f labels.txt BUILD/
mv -f "${SRC}.s" BUILD/
mv -f "${ROM}.nes" BUILD/

echo "Built BUILD/${ROM}.nes"
