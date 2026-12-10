#!/usr/bin/env bash
set -u

LOG_FILE="logs/sample_diag.log"

echo "[Step 1] Building ATE Diagnostic Engine..."
make clean && make

echo "[Step 2] Running Hardware Diagnostics -> ${LOG_FILE}"
./diag_engine | tee "${LOG_FILE}"

echo "[Step 3] Parsing Diagnostic Results..."
python3 scripts/parse_diag_log.py "${LOG_FILE}"
