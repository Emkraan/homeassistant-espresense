#!/usr/bin/env bash
# Fails when a change that this build adds to upstream ESPresense is missing from the source.
# The sync to upstream v5.0.1 dropped both, and the unit test still passed, because it only
# includes main/NetWatchdog.h. Add a line here for every new change (see NOTICE).
set -uo pipefail
cd "$(dirname "$0")/.." || exit 1
failed=0
fail() {
    echo "missing: $1"
    failed=1
}

grep -q 'Settings::integer("net_lost_reboot"' main/main.cpp || fail "the net_lost_reboot setting (main/main.cpp)"
grep -q 'netWatchdogTick(' main/main.cpp || fail "the call of the network watchdog (main/main.cpp)"
grep -q 'DEFAULT_NET_LOST_REBOOT' main/defaults.h || fail "the default of net_lost_reboot (main/defaults.h)"
grep -q 'github.com/Emkraan/homeassistant-espresense/releases/latest/download/' main/Updater.cpp ||
    fail "our own firmware address (main/Updater.cpp)"
if grep -nE 'return "https://(github.com/ESPresense|espresense.com)/' main/Updater.cpp; then
    fail "our own firmware address: an update would install the official firmware (main/Updater.cpp)"
fi
grep -q 'checkRelease();' main/Updater.cpp || fail "the look for the newest release (main/Updater.cpp)"
grep -q 'sendUpdateDiscovery("Firmware"' main/Updater.cpp ||
    fail "the Home Assistant update entity (main/Updater.cpp)"
[ "$(grep -c 'sendFirmware()' main/Updater.cpp)" -ge 3 ] ||
    fail "the state of the update entity (main/Updater.cpp)"

[ "$failed" -eq 0 ] && echo "every change of this build is in the source"
exit "$failed"
