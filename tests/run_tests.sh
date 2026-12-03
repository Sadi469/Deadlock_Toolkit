#!/usr/bin/env bash
set -e
echo "Build check passed if executable exists."
test -x build/deadlock-detectives
echo "Starter automated check: executable created."
