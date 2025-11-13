#!/bin/bash
# ---------------------------------------------------------
#  Script de validation pour ex01 (RPN)
#  Utilisation : ./run_tests.sh [mode]
#  mode = loose (par défaut)
# ---------------------------------------------------------

TEST_FILE="rpn_tests_loose.txt"
[ "$1" == "strict" ] && TEST_FILE="rpn_tests_strict.txt"

if [ ! -f "$TEST_FILE" ]; then
    echo "❌ Fichier de test introuvable : $TEST_FILE"
    exit 1
fi
if [ ! -x "./RPN" ]; then
    echo "❌ Binaire ./RPN introuvable ou non exécutable"
    exit 1
fi

echo "=============================================="
echo "  🧮  Lancement des tests RPN ($TEST_FILE)"
echo "=============================================="

total=0
ok=0

while IFS= read -r line; do
    # ignorer lignes vides
    [ -z "$line" ] && continue

    # découper sur '==>'
    expr_part=${line%%==>*}
    expected_part=${line##*==>}

    # nettoyer expression : enlever guillemets + espaces
    expr=$(echo "$expr_part" | tr -d '"' | xargs)
    # nettoyer expected
    expected=$(echo "$expected_part" | xargs)

    [ -z "$expr" ] && continue
    total=$((total + 1))

    # IMPORTANT : passer toute l'expression comme UN seul argument
    output=$(./RPN "$expr" 2>&1)
    output=$(echo "$output" | tr -d '\r' | xargs)

    if [ "$output" = "$expected" ]; then
        printf "✅ %-25s -> %-6s\n" "$expr" "$output"
        ok=$((ok + 1))
    else
        printf "❌ %-25s -> got: %-6s | expected: %-6s\n" "$expr" "$output" "$expected"
    fi
done < "$TEST_FILE"

echo "----------------------------------------------"
echo "Résultats : $ok / $total tests réussis"
echo "----------------------------------------------"
