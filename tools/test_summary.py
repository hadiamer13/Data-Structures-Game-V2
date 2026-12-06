#!/usr/bin/env python3
"""Convert a doctest XML report into a Markdown results table.

Run from DS-Project/ after building the test binary:
  ./vaultescape_tests -r=xml -o=../docs/evidence/test_results.xml
  python tools/test_summary.py ../docs/evidence/test_results.xml ../docs/evidence/test_results.md
"""
import sys
import xml.etree.ElementTree as ET


def cell(text):
    return str(text).replace("|", "\\|")


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        return 1

    root = ET.parse(sys.argv[1]).getroot()
    rows = []
    passed = 0
    failed = 0
    skipped = 0
    assertions = 0

    for case in root.iter("TestCase"):
        name = case.get("name", "")
        filename = case.get("filename", "")
        line = case.get("line", "")

        if case.get("skipped") == "true":
            skipped += 1
            rows.append((name, filename, line, 0, "SKIPPED"))
            continue

        result = case.find("OverallResultsAsserts")
        if result is None:
            rows.append((name, filename, line, 0, "NOT RUN"))
            failed += 1
            continue

        count = int(result.get("successes", "0")) + int(result.get("failures", "0"))
        assertions += count
        if result.get("test_case_success") == "true":
            passed += 1
            status = "PASS"
        else:
            failed += 1
            status = "FAIL"
        rows.append((name, filename, line, count, status))

    with open(sys.argv[2], "w", encoding="utf-8") as out:
        out.write("# Test results\n\n")
        out.write(f"Test cases: {len(rows)}. Passed: {passed}. Failed: {failed}. "
                  f"Skipped: {skipped}. Assertions: {assertions}.\n\n")
        out.write("| # | Test case | File | Line | Assertions | Result |\n")
        out.write("|---|---|---|---|---|---|\n")
        for i, (name, filename, line, count, status) in enumerate(rows, 1):
            out.write(f"| {i} | {cell(name)} | {cell(filename)} | {line} | {count} | {status} |\n")

    print(f"{passed} passed, {failed} failed, {skipped} skipped. Written to {sys.argv[2]}")
    return 0 if failed == 0 else 2


if __name__ == "__main__":
    sys.exit(main())