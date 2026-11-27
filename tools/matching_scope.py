#!/usr/bin/env python3
"""Summarize the frozen matching scope, optionally against a full ./match report."""

import argparse
from collections import Counter
import csv
from pathlib import Path
import re


SCOPE = Path(__file__).resolve().parents[1] / "docs" / "matching-scope.tsv"
EXPECTED_SIZE = 3415


def read_report(path):
    report = {}
    summary = None
    with path.open() as lines:
        for line in lines:
            entry = re.match(r"^(0x[0-9a-fA-F]+)\s+(\S+)", line)
            if entry:
                address = int(entry.group(1), 16)
                if address in report:
                    raise ValueError(f"duplicate report address {address:#x}")
                report[address] = "match" if entry.group(2) == "MATCH" else "started"
            total = re.fullmatch(r"(\d+)/(\d+) functions match", line.strip())
            if total:
                summary = tuple(map(int, total.groups()))
    if summary != (sum(status == "match" for status in report.values()), len(report)):
        raise ValueError("expected a complete ./match report with its final summary")
    return report


def print_counts(label, statuses):
    counts = Counter(statuses)
    print(f"{label}: {counts['match']}/{EXPECTED_SIZE} matched, "
          f"{counts['started']} started but unmatched, {counts['unstarted']} unstarted")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path, nargs="?", help="complete output from ./match")
    args = parser.parse_args()
    with SCOPE.open(newline="") as source:
        rows = list(csv.DictReader(source, delimiter="\t"))
    addresses = [int(row["address"], 16) for row in rows]
    if len(addresses) != EXPECTED_SIZE or addresses != sorted(set(addresses)):
        parser.error(f"scope must contain {EXPECTED_SIZE} unique addresses in order")
    print_counts("Original", (row["original_status"] for row in rows))
    print_counts("Freeze", (row["freeze_status"] for row in rows))
    if args.report:
        try:
            report = read_report(args.report)
        except (OSError, ValueError) as error:
            parser.error(str(error))
        print_counts("Report", (report.get(address, "unstarted") for address in addresses))


if __name__ == "__main__":
    main()
