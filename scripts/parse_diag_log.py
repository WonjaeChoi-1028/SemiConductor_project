#!/usr/bin/env python3
"""ATE Diagnostic Log Parser & Fault Isolation Reporter."""

import re
import sys
from collections import Counter
from pathlib import Path

LOG_PATTERN = re.compile(r"^\[(PASS|FAIL)\]\s+MODULE=(\S+)\s+(.*)$")


def analyze_log(log_path: Path) -> None:
    if not log_path.exists():
        print(f"[ERROR] Log file not found: {log_path}")
        sys.exit(1)

    pass_cnt = 0
    fail_cnt = 0
    module_fails = Counter()
    fail_details = []

    with log_path.open("r", encoding="utf-8") as f:
        for line in f:
            match = LOG_PATTERN.match(line.strip())
            if not match:
                continue
            status, module, detail = match.groups()
            if status == "PASS":
                pass_cnt += 1
            else:
                fail_cnt += 1
                module_fails[module] += 1
                fail_details.append((module, detail))

    total = pass_cnt + fail_cnt
    pass_rate = (pass_cnt / total * 100.0) if total > 0 else 0.0

    print("\n" + "=" * 60)
    print("         ATE SW DIAG - AUTOMATED LOG ANALYSIS REPORT")
    print("=" * 60)
    print(f" Target Log : {log_path}")
    print(f" Total Tests: {total}  (PASS: {pass_cnt} / FAIL: {fail_cnt})")
    print(f" Yield Rate : {pass_rate:.2f}%")
    print("-" * 60)

    if fail_cnt == 0:
        print(" [OK] All hardware diagnostic items passed.")
    else:
        print(" [FAULT ISOLATION SUMMARY]")
        for mod, cnt in module_fails.items():
            print(f"  - Module [{mod}]: {cnt} failure(s) detected")
        print("\n [DETAILED FAILURE LOGS]")
        for idx, (mod, detail) in enumerate(fail_details, start=1):
            print(f"  {idx}. [{mod}] {detail}")
    print("=" * 60 + "\n")


if __name__ == "__main__":
    target = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("logs/sample_diag.log")
    analyze_log(target)
