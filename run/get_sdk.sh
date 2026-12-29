#!/usr/bin/env bash
# Bootstraps the west workspace inside the container:
#   1. Creates a Python venv at <repo>/.venv.
#   2. Installs west.
#   3. Runs `west init -l .`
#   4. `west update`
#   5. Installs Zephyr + NCS Python requirements into the venv.
set -e

WORKSPACE="${WORKSPACE:-/workspace}"
cd "${WORKSPACE}"

MODE="${1:-}"

if [ ! -f .venv/bin/activate ]; then
    echo "==> Creating Python venv at ${WORKSPACE}/.venv"
    python3 -m venv .venv
fi

. .venv/bin/activate

python -m pip install --upgrade pip wheel
python -m pip install west

if [ ! -f .west/config ]; then
    echo "==> west init -l ."
    cd manifest
    west init -l .
    cd ..
fi

echo "==> west update (${MODE:-full})"
if [ "$MODE" = "minimal" ]; then
    west update --narrow -o=--depth=1
else
    west update
fi

if [ -f extern/zephyr/scripts/requirements.txt ]; then
    echo "==> Installing zephyr Python requirements"
    python -m pip install -r extern/zephyr/scripts/requirements.txt
fi

west zephyr-export

west blobs fetch hal_espressif

west packages pip --install