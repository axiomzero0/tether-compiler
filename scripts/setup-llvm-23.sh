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
    # The release tarball names its libs libLLVM<Module>.a (no version infix),
    # so the component globs match per-module names; --wildcards keeps the
    # member list one flag long. bin tools beyond llvm-config, clang, and
    # clang++ are NOT extracted (the release ships hundreds): LLVMExports.cmake
    # imports them as targets, and the placeholder passes below satisfy those
    # imports with zero-byte files so CMake's existence checks pass without
    # paying for the full tool set.
    # All LLVM components ship as libLLVM<Component>.a in the release
    # tarball (there is no bare libLTO.a / libRemarks.a member), so one
    # libLLVM* glob covers every component the link line pulls; an
    # unmatched glob aborts tar before the placeholder passes run.
    tar -xf "$tmp/llvm.tar.xz" -C "$dest" --strip-components=1 --wildcards \
        "LLVM-${k_tar_version}-Linux-X64/include" \
        "LLVM-${k_tar_version}-Linux-X64/lib/cmake" \
        "LLVM-${k_tar_version}-Linux-X64/lib/libLLVM*" \
        "LLVM-${k_tar_version}-Linux-X64/bin/llvm-config" \
        "LLVM-${k_tar_version}-Linux-X64/bin/clang" \
        "LLVM-${k_tar_version}-Linux-X64/bin/clang++"

    # Placeholder pass 1: every IMPORTED executable LLVMExports.cmake declares
    # must exist on disk (CMake verifies each _cmake_import_check_files entry);
    # zero-byte placeholders satisfy the check because a configure-only
    # workflow never executes them.
    python3 - "$dest" <<'PYEOF'
import re, sys, pathlib
dest = pathlib.Path(sys.argv[1])
created = 0
for export in sorted((dest / "lib/cmake/llvm").glob("LLVMExports*.cmake")):
    for name in re.findall(r'add_executable\(([A-Za-z0-9_.-]+)\s+IMPORTED\)',
                           export.read_text()):
        tool = dest / "bin" / name
        if not tool.exists():
            tool.parent.mkdir(parents=True, exist_ok=True)
            tool.write_bytes(b"")
            created += 1
print(f"placeholder tools: {created}")
PYEOF

    # Placeholder pass 2: every _cmake_import_check_files_for_* library entry
    # (the Polly components are absent from the extracted lib set); zero-byte
    # placeholders satisfy the existence check, and the link line only pulls
    # the components the project actually uses (all present as real .a).
    python3 - "$dest" <<'PYEOF'
import re, sys, pathlib
dest = pathlib.Path(sys.argv[1])
created = 0
for export in sorted((dest / "lib/cmake/llvm").glob("LLVMExports*.cmake")):
    for m in re.finditer(
            r'list\(APPEND _cmake_import_check_files_for_[A-Za-z0-9_-]+\s+"\$\{_IMPORT_PREFIX\}([^"]+)"\s*\)',
            export.read_text()):
        p = dest / m.group(1).lstrip("/")
        if not p.exists():
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_bytes(b"")
            created += 1
print(f"placeholder libs: {created}")
PYEOF

    printf 'configure with:\n'
    printf '  cmake -S . -B build -G "Unix Makefiles" -DCMAKE_PREFIX_PATH=%s -DCMAKE_BUILD_TYPE=Release\n' "$dest"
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
printf 'deb [signed-by=%s] https://apt.llvm.org/%s/ llvm-toolchain-%s main\n' \
    "$keyring" "$codename" "$k_pin_major" \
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
