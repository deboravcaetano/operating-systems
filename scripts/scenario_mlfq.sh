#!/bin/bash

# ==============================================================
# Cenário que favorece o MLFQ
# ==============================================================

POLICIES=("round-robin")
MAX_PAR=3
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

run_scenario() {
    local policy=$1
    TEST_NUM=$((TEST_NUM + 1))

    echo "========================================"
    echo "[TEST $TEST_NUM/$TOTAL] política: $policy | max_parallels: $MAX_PAR"
    echo "========================================"

    $CONTROLLER $MAX_PAR $policy &
    CONTROLLER_PID=$!
    sleep 1

    for i in {1..10}; do
        $RUNNER -e 1 sleep 2 &
    done

    for i in {1..10}; do
        $RUNNER -e 2 sleep 1 &
    done

    sleep 1

    $RUNNER -e 3 "echo ola > /dev/null" &
    $RUNNER -e 4 "date > /dev/null" &
    $RUNNER -e 5 "pwd > /dev/null" &

    sleep 1

    $RUNNER -e 6 "ls > /dev/null" &
    $RUNNER -e 7 "echo teste > /dev/null" &
    $RUNNER -e 8 "sleep 0" &

    sleep 1

    $RUNNER -e 9 "echo hello > /dev/null" &
    $RUNNER -e 10 "date > /dev/null" &
    $RUNNER -e 11 "pwd > /dev/null" &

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

