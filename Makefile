# COME5101 group project - root Makefile
#
# Add a task folder here once it has sources and a Makefile of its own.
TASKS := task1_styled_lines

.DEFAULT_GOAL := all

.PHONY: all test run clean check-rules help $(TASKS)

help:
	@echo "make all | test | run | check-rules | clean | help"
	@echo "make <task>        e.g. make task1_styled_lines"

all:
	@for t in $(TASKS); do "$(MAKE)" -C $$t || exit 1; done

test:
	@for t in $(TASKS); do "$(MAKE)" -C $$t test || exit 1; done

run:
	@for t in $(TASKS); do "$(MAKE)" -C $$t run || exit 1; done

# `make task1_styled_lines` builds just that task.
$(TASKS):
	@"$(MAKE)" -C $@

check-rules:
	@sh scripts/check_forbidden_calls.sh

clean:
	@for t in $(TASKS); do "$(MAKE)" -C $$t clean || exit 1; done
