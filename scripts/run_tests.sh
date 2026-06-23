#!/bin/bash

POLICIES=("fcfs" "round-robin" "mlfq" "stride" "random")
MAX_PARALLELS=(1 3)
CONTROLLER="./bin/controller"
RUNNER="./bin/runner"
TOTAL=$(( ${#POLICIES[@]} * ${#MAX_PARALLELS[@]} ))
TEST_NUM=0

cd "$(dirname "$0")/.." || exit 1

echo "A compilar o projeto..."
make clean 
make 


mkdir -p logs
rm -f logs/*.log

echo "Compilação concluída. A iniciar $TOTAL cenários de teste."
echo ""

run_scenario() {
    local policy=$1
    local max=$2

    TEST_NUM=$((TEST_NUM + 1))
    echo "=================================================================="
    echo "[TEST $TEST_NUM/$TOTAL] política: $policy with max_parallels: $max"
    echo "=================================================================="

    $CONTROLLER $max $policy &
    CONTROLLER_PID=$!
    sleep 1

    $RUNNER -e 1 sleep 1 &
    $RUNNER -e 1 sleep 1 &
    $RUNNER -e 1 sleep 2 &

    $RUNNER -e 2 sleep 3 &
    $RUNNER -e 2 sleep 4 &

    $RUNNER -e 3 sleep 7 &
    $RUNNER -e 3 sleep 9 &

    $RUNNER -e 4 sleep 1 &
    $RUNNER -e 4 sleep 6 &

    $RUNNER -e 5 sleep 1 &
    $RUNNER -e 5 sleep 1 &
    $RUNNER -e 5 sleep 1 &
    $RUNNER -e 5 sleep 2 &

    sleep 1

    $RUNNER -s
    wait $CONTROLLER_PID

    echo "[TEST $TEST_NUM/$TOTAL] concluído."
    echo ""

    # pausa entre cenários exceto no último
    if [ $TEST_NUM -lt $TOTAL ]; then
        sleep 2
    fi
}

for policy in "${POLICIES[@]}"; do
    for max in "${MAX_PARALLELS[@]}"; do
        run_scenario "$policy" "$max"
    done
done

echo "========================================"
echo "Todos os $TOTAL cenários concluídos."
echo "Logs disponíveis em: logs/"
echo "========================================"