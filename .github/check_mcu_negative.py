# SPDX-License-Identifier: GPL-2.0-only
"""Accept only the deliberately inverted haptic assertion on the control branch."""
import sys
import xml.etree.ElementTree as ET


EXPECTED = {
    "fomcu_settings_cached", "fomcu_commands_volatile",
    "fomcu_input_boundary", "fomcu_irq_status_precious",
}
DIAGNOSTIC = (
    "# fomcu_commands_volatile: EXPECTATION FAILED at drivers/mfd/flipper-one-mcu-test.c:21",
    "Expected regmap_check_range_table(((void *)0), 0x0400, table) to be false, but is true",
)


def verify(status, report):
    if status != "1":
        raise SystemExit(f"Expected KUnit exit 1 for the negative control, got {status}")
    root = ET.parse(report).getroot()
    if len(root) != 1:
        raise SystemExit("Expected one MCU test suite")
    suite = root[0]
    for node, name in ((root, "main"), (suite, "flipper-one-mcu")):
        counts = dict(name=name, tests="4", failures="1", errors="0", skipped="0")
        if node.tag != "testsuite" or any(node.get(k) != v for k, v in counts.items()):
            raise SystemExit(f"Unexpected suite or totals for {name}")
    if len(suite) != 4 or {case.get("name") for case in suite} != EXPECTED:
        raise SystemExit("Unexpected MCU test set")
    for case in suite:
        if case.tag != "testcase":
            raise SystemExit("Malformed MCU test case")
        if case.get("name") != "fomcu_commands_volatile":
            if len(case):
                raise SystemExit(f"Unexpected result in {case.get('name')}")
            continue
        if [child.tag for child in case] != ["failure", "system-out"]:
            raise SystemExit("Expected exactly one failure in the volatile command test")
        lines = tuple(line.strip() for line in case.findtext("system-out").splitlines())
        if lines != DIAGNOSTIC or case.findtext("failure") != "Test Failed":
            raise SystemExit("Failure does not match the inverted haptic assertion")


if __name__ == "__main__":
    verify(sys.argv[1], sys.argv[2])
    print("Negative control verified: only the inverted haptic expectation failed.")
