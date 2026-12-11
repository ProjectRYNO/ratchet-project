#!/bin/bash
# game_harvest.sh : integrate every exact, not-yet-integrated function from the worker test files.
# Run in the container. Rerun the full checkpoint afterwards; only that proves a match.
# Every new EXACT function must also pass relchk.py (relocated-symbol order against retail), because
# game_test.py masks relocated fields; a function that fails or cannot be checked is skipped and listed.
RELCHK=${RELCHK:-/ProjectRYNO/tools/relchk.py}
cd /ProjectRYNO/dl/build/game-work || exit 1
for f in A[C-Z]*.cpp B[A-Z]*.cpp C[A-Z]*.cpp; do
	python3 /ProjectRYNO/tools/game_test.py "$PWD/$f" 2>&1 | grep EXACT | awk -v f="$f" '{sub(/:/,"",$1); print f, $1}'
done > /tmp/ex.txt
grep -E '^  [A-Za-z_0-9]+: 0x' /ProjectRYNO/dl/config/decompiled_functions.yaml | sed 's/^  //; s/:.*//' | sort -u > /tmp/have.txt
awk 'NR==FNR {have[$1]=1; next} !($2 in have)' /tmp/have.txt /tmp/ex.txt > /tmp/new_exact.txt
: > /tmp/new.txt
: > /tmp/relchk_skipped.txt
# one relchk run (one compile) per staging file; keep only functions reported RELCHK PASS
awk '{print $1}' /tmp/new_exact.txt | sort -u | while read -r f; do
	fns=$(awk -v f="$f" '$1 == f {print $2}' /tmp/new_exact.txt | sort -u)
	python3 "$RELCHK" "$f" $fns > /tmp/relchk.out 2>&1
	for fn in $fns; do
		if grep -q "^RELCHK PASS $fn:" /tmp/relchk.out; then
			echo "$f $fn" >> /tmp/new.txt
		else
			echo "$f $fn" >> /tmp/relchk_skipped.txt
			echo "relchk skip: $f $fn"
			awk -v fn="$fn" '$0 ~ "^RELCHK [A-Z]+ " fn ":" {p=1; print "    " $0; next} /^RELCHK / {p=0} p {print "    " $0}' /tmp/relchk.out | head -8
			grep -q '^RELCHK ' /tmp/relchk.out || sed 's/^/    /' /tmp/relchk.out | head -8
		fi
	done
done
echo "relchk skipped: $(wc -l < /tmp/relchk_skipped.txt) (list in /tmp/relchk_skipped.txt)"
echo "new functions: $(awk '{print $2}' /tmp/new.txt | sort -u | wc -l)"
awk '{print $2}' /tmp/new.txt | sort -u | while read -r fn; do
	ls /tmp/ckroot/dl/code/asm/nonmatchings/game/*/"$fn".s 2>/dev/null | head -1 | awk -F/ '{print $(NF-1)}'
done | sort -u > /tmp/objs.txt
cd /ProjectRYNO/dl || exit 1
xargs -r python3 /ProjectRYNO/tools/game_register.py < /tmp/objs.txt | cut -c1-70
python3 /ProjectRYNO/tools/game_integrate.py /tmp/new.txt 2>&1 | cut -c1-200
xargs -r python3 /ProjectRYNO/tools/game_labels.py < /tmp/objs.txt
