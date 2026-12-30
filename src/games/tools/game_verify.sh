#!/bin/bash
# game_verify.sh : run the per-function compare on the real code/game sources; print anything not exact.
cd /ProjectRYNO/dl/code/game || exit 1
total=0
failed=0
for n in $(awk '/^GAME_SN(_C)?_NAMES = / {ext = ($1 == "GAME_SN_NAMES" ? ".cpp" : ".c"); for (i=3; i<=NF; ++i) print $i ext}' /ProjectRYNO/dl/Makefile | tr -d '\r'); do
	o=$(python3 /ProjectRYNO/tools/game_test.py "$PWD/$n" 2>&1) || failed=1
	echo "$o" | grep -v 'EXACT\|exact$' | sed "s|^|$n: |" | cut -c1-120
	total=$((total + $(echo "$o" | grep -c EXACT)))
done
echo "exact in sources: $total"
exit "$failed"
