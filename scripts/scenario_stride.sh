#!/bin/bash

# ==============================================================
# Cenário que favorece o Stride
# ==============================================================

POLICIES=("fcfs" "round-robin" "mlfq" "stride")
MAX_PAR=1
CONTROLLER="./bin/controller"
RUNNER="./bin/runner"
TOTAL=${#POLICIES[@]}
TEST_NUM=0

cd "$(dirname "$0")/.." || exit 1

echo "A compilar o projeto..."
make clean 
make 

mkdir -p logs
rm -f logs/*.log

echo "Compilação concluída. Cenário: favorece Stride"


run_scenario() {
    local policy=$1
    TEST_NUM=$((TEST_NUM + 1))

    echo "========================================"
    echo "[TEST $TEST_NUM/$TOTAL] política: $policy | max_parallels: $MAX_PAR"
    echo "========================================"

    $CONTROLLER $MAX_PAR $policy &
    CONTROLLER_PID=$!
    sleep 1

    for i in {1..12}; do
        $RUNNER -e 1 sleep 5 &
    done

    sleep 0.5

    $RUNNER -e 2 sleep 1 &
    $RUNNER -e 3 sleep 1 &
    $RUNNER -e 4 sleep 1 &
    $RUNNER -e 5 sleep 1 &

    sleep 1

    $RUNNER -s
    wait $CONTROLLER_PID

    echo "[TEST $TEST_NUM/$TOTAL] concluído."
    echo ""

    if [ $TEST_NUM -lt $TOTAL ]; then
        sleep 2
    fi
}

for policy in "${POLICIES[@]}"; do
    run_scenario "$policy"
done

echo "========================================"
echo "Todos os $TOTAL cenários concluídos."
echo "Logs disponíveis em: logs/"
echo "========================================"
