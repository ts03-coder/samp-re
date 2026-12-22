#!/bin/sh
# Run from Git Bash. Logs are retained under SCRATCHPAD or /tmp/samp-re-scratchpad.
set -u

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd) || exit 1
cd "$ROOT" || exit 1
export PYTHONIOENCODING=utf-8
GHIDRA_HOME=${GHIDRA_HOME:-/c/Users/the_16bit/AppData/Roaming/craft-anything/engines/ghidra/ghidra_12.1.4_PUBLIC}
JAVA_HOME=${JAVA_HOME:-C:/Users/the_16bit/AppData/Roaming/craft-anything/engines/jdk/jdk-21.0.12.1+1}
export JAVA_HOME
SCRATCHPAD=${SCRATCHPAD:-${TMPDIR:-/tmp}/samp-re-scratchpad}
mkdir -p "$SCRATCHPAD" || exit 1
LOG_DIR=$(mktemp -d "$SCRATCHPAD/verify.XXXXXXXX") || exit 1
LOG_DIR_WIN=$(cygpath -w "$LOG_DIR") || exit 1
PROJECT=$(cygpath -m "$ROOT/ghidra/project") || exit 1
SCRIPTS=$(cygpath -m "$ROOT/ghidra/scripts") || exit 1
SYMBOLS=$(cygpath -m "$ROOT/ghidra/symbols.csv") || exit 1
EXPORT=$(cygpath -m "$ROOT/export") || exit 1

run() {
    stage=$1
    shift
    printf '%s\n' "== $stage"
    if "$@" >"$LOG_DIR/$stage.log" 2>&1; then
        return 0
    else
        status=$?
        printf '%s\n' "$stage failed (exit $status); see $LOG_DIR/$stage.log" >&2
        return "$status"
    fi
}

build() {
    (cd "$ROOT/samp-re" && cmake --build --preset release)
}

ghidra() {
    "$GHIDRA_HOME/support/analyzeHeadless.bat" "$PROJECT" samp -process samp.dll \
        -noanalysis -scriptPath "$SCRIPTS" \
        -postScript ApplySymbols.java "$SYMBOLS" -postScript ApplyTypes.java \
        -postScript ExportAll.java "$EXPORT"
}

failed=
run build build || failed=build
if [ -z "$failed" ]; then run sync_symbols python -P tools/sync_symbols.py || failed=sync_symbols; fi
if [ -z "$failed" ]; then
    run ghidra ghidra || failed=ghidra
    # "bundle event for non-GhidraBundle" is harmless noise from the OSGi cache when scripts are recompiled.
    if [ -z "$failed" ] && { grep -E '(^|[[:space:]])ERROR([[:space:]:]|$)|REPORT SCRIPT ERROR' "$LOG_DIR/ghidra.log" \
            | grep -vq 'bundle event for non-GhidraBundle' \
            || ! grep -q 'Save succeeded' "$LOG_DIR/ghidra.log"; }; then
        printf '%s\n' "Ghidra reported errors; see $LOG_DIR/ghidra.log" >&2
        failed=ghidra
    fi
fi
# These four checks only read files and don't depend on each other, so they run in parallel; split comes after them because it writes decomp/.
if [ -z "$failed" ]; then
    run check_abi python -P tools/check_abi.py & pid_abi=$!
    run check_callees python -P tools/check_callees.py & pid_callees=$!
    run check_raw_addr python -P tools/check_raw_addr.py & pid_raw=$!
    run check_void_returns python -P tools/check_void_returns.py & pid_void=$!
    wait "$pid_void" || failed=check_void_returns
    wait "$pid_raw" || failed=check_raw_addr
    wait "$pid_callees" || failed=check_callees
    wait "$pid_abi" || failed=check_abi
fi
if [ -z "$failed" ]; then run split python -P tools/split_modules.py || failed=split; fi

python -P - "$LOG_DIR_WIN" "$failed" <<'PY'
import pathlib
import re
import sys

logs = pathlib.Path(sys.argv[1])
failed = sys.argv[2]
ok = not failed

def read(name):
    path = logs / (name + ".log")
    return path.read_text(encoding="utf-8", errors="replace") if path.exists() else ""

def metric(name, text, pattern, expected=None):
    global ok
    matches = re.findall(pattern, text, re.MULTILINE)
    if len(matches) != 1:
        print(f"{name}: unavailable (expected exactly one result)")
        ok = False
        return None
    value = int(matches[0])
    print(f"{name}: {value}" + (f" (expected {expected})" if expected is not None else ""))
    if expected is not None and value != expected:
        ok = False
    return value

known_void = {
    "100152ea -> CPlayerPed::SetAimZ : movzx eax, byte ptr [esi + 0x1e]",
    "10015fd1 -> CPlayerPed::GiveWeapon : movzx eax, byte ptr [esi + 0x27]",
    "1001642a -> CVehicle::SetSirenOn : movzx eax, byte ptr [ebp + 0x51]",
    "1001844d -> AddInfoMessageImpl : movzx eax, byte ptr [esp + 0xf]",
    "1001c306 -> CMenuPool::New : mov esi, eax",
    "1001e9cf -> CVehicle::SetHealth : movzx eax, word ptr [esi]",
    "1001ea8b -> CVehicle::SetTireDamageStatus : movzx eax, word ptr [esi]",
    "10065925 -> CConfig::AddEntry : test eax, eax",
    "10065985 -> CConfig::AddEntry : test eax, eax",
    "10065a25 -> CConfig::AddEntry : test eax, eax",
    "1006c133 -> CEntity::SetModelIndex : mov esi, eax",
    "100a0e17 -> game::UnprotectMemory : movzx eax, byte ptr [esp + 0xc]",
    "100b7937 -> CLicensePlate::Create : mov dword ptr [esi + 0x8f], eax",
}

print("\n== Summary")
abi = read("check_abi")
metric("mismatches", abi, r"^mismatches:\s*(\d+)\s*$", 0)
metric("duplicates", abi, r"^duplicates:\s*(\d+)\s*$", 0)
callees = read("check_callees")
problems = metric("callee problems", callees, r"^проблем:\s*(\d+)\s*$", 0)
missing = sum(len(line.split("нет вызовов: ", 1)[1].split(", "))
              for line in callees.splitlines() if "нет вызовов: " in line)
print(f"missing callees: {missing if problems is not None else 'unavailable'}")
if missing:
    ok = False
metric("raw address hits", read("check_raw_addr"), r"^hits:\s*(\d+)\s*$", 46)
if (logs / "check_void_returns.log").exists() and failed != "check_void_returns":
    new_void = [line for line in read("check_void_returns").splitlines()
                if line.strip() and line not in known_void]
    print(f"new void-returns: {len(new_void)}")
    for line in new_void:
        print(f"  {line}")
    if new_void:
        ok = False
else:
    print("new void-returns: unavailable")
    ok = False
progress = re.findall(r"^Своих функций SA-MP: (\d+), реконструировано: (\d+)\.$",
                      read("split"), re.MULTILINE)
if len(progress) == 1 and int(progress[0][1]) <= int(progress[0][0]):
    total, restored = progress[0]
    print(f"progress: {restored} з {total}")
else:
    print("progress: unavailable")
    ok = False
if failed:
    print(f"failed stage: {failed}; later stages were not run")
print(f"logs: {logs}")
sys.exit(0 if ok else 1)
PY
