#!/usr/bin/env bash
#
# demo.sh — populate testlog with synthetic but realistic data and
# show off the tool. Safe to re-run; it wipes the database first.
#
# Usage:  ./scripts/demo.sh
# From:   the project root (the directory containing CMakeLists.txt).

set -euo pipefail

# Move to the project root regardless of where the script is invoked from.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "${SCRIPT_DIR}/.."

DB="testlog.db"
BIN="./build/testlog"

# --- Setup ------------------------------------------------------------------

echo ">>> Building testlog (if needed)..."
if [[ ! -x "${BIN}" ]]; then
    cmake -B build > /dev/null
    cmake --build build > /dev/null
fi

echo ">>> Wiping previous database..."
rm -f "${DB}"

echo ">>> Initializing database..."
"${BIN}" init

echo

# --- Builds -----------------------------------------------------------------

echo ">>> Logging firmware builds..."
"${BIN}" build add --version v1.2.0     --target STM32F407 --notes "sensor fusion baseline"
"${BIN}" build add --version v1.2.1     --target STM32F407 --notes "hotfix: I2C timeout"
"${BIN}" build add --version v1.3.0-rc1 --target STM32H743 --notes "port to Cortex-M7"
"${BIN}" build add --version v1.3.0-rc1 --target STM32F103 --notes "regression on legacy target"

echo

# --- Runs and results -------------------------------------------------------

echo ">>> Running regression suite against build 1 (v1.2.0)..."
"${BIN}" run add --build 1 --suite regression --tester bchen > /dev/null
"${BIN}" result add --run 1 --test test_uart_baud_9600   --status pass --duration 12 > /dev/null
"${BIN}" result add --run 1 --test test_uart_baud_115200 --status pass --duration 14 > /dev/null
"${BIN}" result add --run 1 --test test_watchdog_reset   --status pass --duration 87 > /dev/null
"${BIN}" result add --run 1 --test test_spi_loopback     --status fail --duration 45 --message "expected ACK within 50ms, got timeout" > /dev/null
"${BIN}" result add --run 1 --test test_i2c_temp_sensor  --status skip --message "sensor not present on this board" > /dev/null
"${BIN}" result add --run 1 --test test_adc_calibration  --status pass --duration 23 > /dev/null

echo ">>> Running smoke suite against build 1..."
"${BIN}" run add --build 1 --suite smoke --tester jenkins-ci > /dev/null
"${BIN}" result add --run 2 --test test_boot_sequence    --status pass --duration 412 > /dev/null
"${BIN}" result add --run 2 --test test_clock_init       --status pass --duration 8   > /dev/null
"${BIN}" result add --run 2 --test test_gpio_self_check  --status pass --duration 15  > /dev/null

echo ">>> Running regression suite against build 2 (v1.2.1 hotfix)..."
"${BIN}" run add --build 2 --suite regression --tester bchen > /dev/null
"${BIN}" result add --run 3 --test test_uart_baud_9600   --status pass --duration 11 > /dev/null
"${BIN}" result add --run 3 --test test_uart_baud_115200 --status pass --duration 14 > /dev/null
"${BIN}" result add --run 3 --test test_watchdog_reset   --status pass --duration 89 > /dev/null
"${BIN}" result add --run 3 --test test_spi_loopback     --status pass --duration 38 --message "fixed: i2c hotfix also resolved spi timing" > /dev/null
"${BIN}" result add --run 3 --test test_i2c_temp_sensor  --status skip --message "sensor not present on this board" > /dev/null
"${BIN}" result add --run 3 --test test_adc_calibration  --status pass --duration 24 > /dev/null

echo ">>> Running hil suite against build 3 (v1.3.0-rc1 on M7)..."
"${BIN}" run add --build 3 --suite hil --tester bchen > /dev/null
"${BIN}" result add --run 4 --test test_motor_pwm_ramp       --status pass --duration 1240 > /dev/null
"${BIN}" result add --run 4 --test test_encoder_quadrature   --status pass --duration 320  > /dev/null
"${BIN}" result add --run 4 --test test_can_bus_arbitration  --status fail --duration 88 --message "lost arbitration on high-priority frame" > /dev/null
"${BIN}" result add --run 4 --test test_imu_dma_throughput   --status pass --duration 510  > /dev/null

echo

# --- Show off ---------------------------------------------------------------

echo ">>> testlog build list"
echo "---"
"${BIN}" build list
echo

echo ">>> testlog run list"
echo "---"
"${BIN}" run list
echo

echo ">>> testlog run show 1"
echo "---"
"${BIN}" run show 1
echo

echo ">>> testlog stats --build 1"
echo "---"
"${BIN}" stats --build 1
echo

echo ">>> testlog stats --build 2"
echo "---"
"${BIN}" stats --build 2
echo

echo ">>> Demo complete. Database is at ${DB}; explore freely with '${BIN} run show <id>' etc."
