#!/usr/bin/env bash
# CEP:FILE: scripts/setup-llvm-23.sh
# CEP:WHAT: Installs the pinned LLVM 23.1 toolchain on Debian/Ubuntu from apt.llvm.org, or unpacks the official release tarball when apt is unavailable.
# CEP:WHY: The repository pins C++26 and LLVM 23.1.x (README Build section); the compiler needs llvm-23-dev headers, cmake configs, and component libraries at one prefix.
# CEP:STATUS: complete
# CEP:FAILURE: exits nonzero when the version check fails, the apt repository cannot be added, or the tarball route cannot download or unpack the release.
# CEP:ASSUMES: run on Debian or Ubuntu with root or passwordless sudo for the apt route; curl and tar exist for the tarball route.
# CEP:COST: one apt install (hundreds of MiB) or one 1.9 GB tarball download and unpack.
# CEP:EVIDENCE: the Build section of README.md names this script as the first build step.

set -euo pipefail

readonly k_pin_major=23
readonly k_pin_minor=1
readonly k_tar_version=23.1.7
readonly k_tar_url="https://github.com/llvm/llvm-project/releases/download/llvmorg-${k_tar_version}/LLVM-${k_tar_version}-Linux-X64.tar.xz"

usage() {
    printf 'usage: %s [--apt|--tarball DEST]\n' "$0" >&2
    printf '  --apt        install llvm-23-dev from apt.llvm.org (default)\n' >&2
    printf '  --tarball DEST\n' >&2
    printf '               unpack the official release tarball under DEST and print\n' >&2
    printf '               the CMAKE_PREFIX_PATH to pass to cmake\n' >&2
    exit 3
}

mode=apt
dest=""
while [ "$#" -gt 0 ]; do
    case "$1" in
        --apt) mode=apt ;;
        --tarball)
            mode=tarball
            if [ "$#" -lt 2 ]; then usage; fi
            dest=$2
            shift
            ;;
        -h|--help) usage ;;
        *) usage ;;
    esac
    shift
done

if [ "$mode" = tarball ]; then
    if [ -z "$dest" ]; then usage; fi
    mkdir -p "$dest"
    tmp=$(mktemp -d)
    trap 'rm -rf "$tmp"' EXIT
    printf 'downloading %s\n' "$k_tar_url"
    curl -fsSL "$k_tar_url" -o "$tmp/llvm.tar.xz"
    printf 'unpacking under %s\n' "$dest"
    tar -xf "$tmp/llvm.tar.xz" -C "$dest" --strip-components=1 \
        "LLVM-${k_tar_version}-Linux-X64/include" \
        "LLVM-${k_tar_version}-Linux-X64/lib/cmake" \
        "LLVM-${k_tar_version}-Linux-X64/lib/libLLVM" \
        "LLVM-${k_tar_version}-Linux-X64/lib/libLTO" \
        "LLVM-${k_tar_version}-Linux-X64/lib/libPolly" \
        "LLVM-${k_tar_version}-Linux-X64/lib/libRemarks" \
        "LLVM-${k_tar_version}-Linux-X64/bin/llvm-config" \
        "LLVM-${k_tar_version}-Linux-X64/bin/clang" \
        "LLVM-${k_tar_version}-Linux-X64/bin/clang++" \
        "LLVM-${k_tar_version}-Linux-X64/bin/llvm-tblgen"
    printf 'configure with:\n'
    printf '  cmake -B build -G Ninja -DCMAKE_PREFIX_PATH=%s\n' "$dest"
    exit 0
fi

# apt route: add the apt.llvm.org signing key and repository, then install.
if [ "$(id -u)" -eq 0 ]; then
    sudo_=""
else
    sudo_="sudo"
fi

codename=$(. /etc/os-release && printf '%s' "${VERSION_CODENAME:?unknown}")
case "$codename" in
    unknown) printf 'cannot determine distribution codename\n' >&2; exit 1 ;;
esac

printf 'adding apt.llvm.org repository for %s\n' "$codename"
$sudo_ apt-get update -qq
$sudo_ apt-get install -y -qq ca-certificates curl gnupg lsb-release
keyring=/usr/share/keyrings/llvm-archive-keyring.gpg
curl -fsSL "https://apt.llvm.org/llvm-snapshot.gpg.key" | $sudo_ gpg --dearmor -o "$keyring"
printf 'deb [signed-by=%s] https://apt.llvm.org/%s/ llvm-toolchain-%s-%s main\n' \
    "$keyring" "$codename" "$k_pin_major" "$k_pin_minor" \
    | $sudo_ tee "/etc/apt/sources.list.d/llvm-toolchain.list" >/dev/null
$sudo_ apt-get update -qq

printf 'installing llvm-%s-dev\n' "$k_pin_major"
$sudo_ apt-get install -y -qq "llvm-${k_pin_major}-dev" "clang-${k_pin_major}" "llvm-${k_pin_major}-tools"

found=$("llvm-config-${k_pin_major}" --version 2>/dev/null || true)
case "$found" in
    "${k_pin_major}.${k_pin_minor}"*) printf 'LLVM %s ready\n' "$found" ;;
    "") printf 'llvm-config-%s not on PATH\n' "$k_pin_major" >&2; exit 1 ;;
    *) printf 'LLVM version %s does not match pin %s.x\n' "$found" "$k_pin_major" >&2; exit 1 ;;
esac

printf 'configure with:\n'
printf '  cmake -B build -G Ninja\n'
exit 0

# CEP:ID: SCRIPTS-100
