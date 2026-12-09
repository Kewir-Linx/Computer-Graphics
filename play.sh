#!/bin/sh
# play.sh - build a task and run it, images end up in <task>/output/
#
#   ./play.sh                          build + run task1_styled_lines
#   ./play.sh task1_styled_lines       build + run that task
#   ./play.sh all                      build every task
#   ./play.sh clean                    remove build artifacts
#   ./play.sh help                     show this message
set -e
cd "$(dirname "$0")"

TASK="${1:-task1_styled_lines}"

case "$TASK" in
-h | --help | help)
    sed -n '3,9p' "$0" | sed 's/^# \{0,1\}//'
    exit 0
    ;;
all | clean)
    make "$TASK"
    exit 0
    ;;
esac

if [ ! -d "$TASK" ]; then
    echo "play.sh: no task folder called '$TASK'" >&2
    echo "available: $(ls -d task*/ 2>/dev/null | tr -d / | tr '\n' ' ')" >&2
    exit 1
fi

echo "==> building $TASK"
make -C "$TASK"

echo "==> running $TASK"
make -C "$TASK" run

echo "==> done, see $TASK/output/"
ls "$TASK/output"
