# COME5101 group project - root Makefile
#
# Every task folder is built by its own Makefile through mk/common.mk.
TASKS := task1_styled_lines \
         task2_ellipses \
         task3_filling \
         task4_transformations \
         task5_clipping \
         task6_plotter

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
