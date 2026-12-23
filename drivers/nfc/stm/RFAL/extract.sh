#!/bin/bash
#
# Install the STMicroelectronics RFAL library into this directory from one or
# more RFAL packages, for example STSW-ST25RFAL005 (ST25R300/ST25R500) and
# STSW-ST25RFAL004 (ST25R100/ST25R200). Packages for different chips ship the
# same common code and differ only in their chip-specific parts
# (source/st25rXXX/, doc/ST25RXXX_*).
#
# If the packages have different RFAL versions, the common code is taken from
# the newest one. The existing RFAL tree is replaced, so pass all the packages
# you need at once.
#
# Usage: extract.sh <RFAL package zip> [<RFAL package zip>...]

set -euo pipefail

if [[ $# -lt 1 ]]; then
	echo "Usage: $0 <RFAL package zip> [<RFAL package zip>...]" >&2
	exit 1
fi

RFAL_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

# The supported RFAL version is defined as |rfal_version| in the documentation
supported="$(sed -n 's/^\.\. |rfal_version| replace:: *//p' "$RFAL_DIR/../../../../docs/shortcuts.txt" 2>/dev/null || true)"

rfal_version() { awk '$2 == "RFAL_VERSION" { sub(/U$/, "", $3); print $3 }' "$1/include/rfal_rf.h"; }
format_version() { printf 'v%d.%d.%d' $(($1 >> 16 & 0xFF)) $(($1 >> 8 & 0xFF)) $(($1 & 0xFF)); }

zips=("$@")
pkgs=()
versions=()
newest=0
for i in "${!zips[@]}"; do
	pkg="$TMP_DIR/pkg$i"
	unzip -q "${zips[i]}" -d "$pkg"
	if [[ ! -f "$pkg/include/rfal_rf.h" ]]; then
		echo "ERROR: ${zips[i]} is not an RFAL package (include/rfal_rf.h not found)" >&2
		exit 1
	fi
	pkgs+=("$pkg")
	versions+=("$(rfal_version "$pkg")")
	if (( versions[i] > versions[newest] )); then
		newest=$i
	fi
done

for i in "${!pkgs[@]}"; do
	if (( versions[i] < versions[newest] )); then
		echo "WARNING: ${zips[i]} contains RFAL $(format_version "${versions[i]}")," \
		     "which is older than RFAL $(format_version "${versions[newest]}") in ${zips[newest]}." >&2
		echo "WARNING: Using the common code from the newest package." \
		     "Chip drivers from older packages might not be compatible with it." >&2
	fi
done

if [[ -n "$supported" && "$(format_version "${versions[newest]}")" != "v$supported" ]]; then
	echo "WARNING: RFAL $(format_version "${versions[newest]}") is not the supported version v$supported." >&2
fi

# Replace the RFAL tree; this drops any other chip variants (README.md and extract.sh are kept)
rm -rf "$RFAL_DIR/doc" "$RFAL_DIR/include" "$RFAL_DIR/source"

# Copy the newest package last, so that its common code takes precedence
for i in "${!pkgs[@]}"; do
	if [[ $i -ne $newest ]]; then
		cp -r "${pkgs[i]}/." "$RFAL_DIR/"
	fi
done
cp -r "${pkgs[newest]}/." "$RFAL_DIR/"

chips="$(find "$RFAL_DIR/source" -mindepth 1 -maxdepth 1 -type d -printf '%f\n' | sort | paste -sd ' ')"
echo "RFAL $(format_version "${versions[newest]}") installed in $RFAL_DIR (chip drivers: $chips)"
