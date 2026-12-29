#!/usr/bin/env bash
# Container entrypoint.
set -e

if [ -f /workspace/.venv/bin/activate ]; then
    
    . /workspace/.venv/bin/activate
fi

exec "$@"
