#!/bin/bash

TEST_FILE="pmerge_tests.txt"

if [ ! -f "$TEST_FILE" ]; then
    echo "❌ Missing test file: $TEST_FILE"
    exit 1
fi

if [ ! -x "./PmergeMe" ]; then
    echo "❌ Missing executable: ./PmergeMe"
    exit 1
fi

echo "=============================================="
echo "  🚀 Running PmergeMe tests ($TEST_FILE)"
echo "=============================================="

total=0
ok=0

while IFS= read -r line; do
    [ -z "$line" ] && continue

    # split around '==>'
    input_part=${line%%==>*}
    expected_part=${line##*==>}

    # sanitize
    input=$(echo "$input_part" | xargs)
    expected=$(echo "$expected_part" | xargs)

    total=$((total + 1))

    # Run program
    output=$(./PmergeMe $input 2>&1)

    # Si programme affiche "Error" exactement
    if echo "$output" | grep -qx "Error"; then
        result="Error"
    else
        # Extraire la ligne "After: ..."
        result=$(echo "$output" | sed -n 's/^After: //p')
        # Nettoyer espaces et retours
        result=$(echo "$result" | tr -d '\r' | xargs)
    fi

    if [ "$result" = "$expected" ]; then
        printf "✅ %-25s -> %-25s\n" "$input" "$result"
        ok=$((ok + 1))
    else
        printf "❌ %-25s -> got: %-25s | expected: %-25s\n" "$input" "$result" "$expected"
    fi

done < "$TEST_FILE"

echo "----------------------------------------------"
echo "Result: $ok / $total tests passed"
echo "----------------------------------------------"
