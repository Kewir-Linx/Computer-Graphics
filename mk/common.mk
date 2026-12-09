# ------------------------------------------------------------------------------
# Shared build rules. Every task Makefile does:   ROOT := ..   include $(ROOT)/mk/common.mk
#
#   make            build the task's test/demo program
#   make test       build + run the tests, log written to output/test_results.txt
#   make run        run the program(s) and write images into output/
#   make clean      remove build artifacts
#
# Shared code (canvas, colours, ...) lives in common/ and is compiled into every
# task through $(COMMON_LIB) - it is reused, never copied. Headers are found in
# common/include and in every task's include/ folder.
# ------------------------------------------------------------------------------
.DEFAULT_GOAL := all

CC       ?= gcc
CFLAGS   ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
ROOT     ?= ..
BUILD    := build
LDLIBS   ?=

TASKS    := task1_styled_lines task2_ellipses task3_filling task4_transformations task5_clipping task6_plotter
INCLUDES := -I$(ROOT)/common/include -Iinclude $(foreach d,$(TASKS),-I$(ROOT)/$(d)/include)

ifeq ($(OS),Windows_NT)
  EXE := .exe
  # the canvas viewer opens a Win32 window (common/src/viewer.c)
  LDLIBS += -lgdi32 -luser32
else
  EXE :=
endif

# Empty placeholder files are not compiled yet: ISO C rejects empty translation
# units, so they would only add warnings. They join the build once they have code.
SRC_DIRS  := $(ROOT)/common/src $(foreach d,$(TASKS),$(ROOT)/$(d)/src)
EMPTY_SRC := $(shell find $(SRC_DIRS) -name '*.c' -size 0 2>/dev/null)

# the shared module every task reuses
COMMON_LIB := $(filter-out $(EMPTY_SRC),$(wildcard $(ROOT)/common/src/*.c))

# library sources of a task = everything in its src/
lib_src = $(filter-out $(EMPTY_SRC),$(wildcard $(ROOT)/$(1)/src/*.c))
T1_LIB := $(call lib_src,task1_styled_lines)
T2_LIB := $(call lib_src,task2_ellipses)
T3_LIB := $(call lib_src,task3_filling)
T4_LIB := $(call lib_src,task4_transformations)
T5_LIB := $(call lib_src,task5_clipping)
T6_LIB := $(call lib_src,task6_plotter)

obj = $(addprefix $(BUILD)/,$(notdir $(1:.c=.o)))

vpath %.c src tests $(ROOT)/common/src $(foreach d,$(TASKS),$(ROOT)/$(d)/src)

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

output:
	mkdir -p output

clean:
	rm -rf $(BUILD)

-include $(wildcard $(BUILD)/*.d)
.PHONY: all test run clean output
