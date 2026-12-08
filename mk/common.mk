# ------------------------------------------------------------------------------
# Shared build rules. Every task Makefile does:   ROOT := ..   include $(ROOT)/mk/common.mk
#
#   make            build the task's test/demo program
#   make test       build + run the tests, log written to output/test_results.txt
#   make run        run the program(s) and write images into output/
#   make clean      remove build artifacts
#
# Headers are found in the task's own include/ and in every other task's include/,
# so shared code (canvas, colours, ...) is reused, never copied.
# ------------------------------------------------------------------------------
.DEFAULT_GOAL := all

CC       ?= gcc
CFLAGS   ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
ROOT     ?= ..
BUILD    := build
LDLIBS   ?=

TASKS    := task1_styled_lines task2_ellipses task3_filling task4_transformations task5_clipping task6_plotter
INCLUDES := -Iinclude $(foreach d,$(TASKS),-I$(ROOT)/$(d)/include)

ifeq ($(OS),Windows_NT)
  EXE := .exe
else
  EXE :=
endif

# library sources of a task = everything in src/ (no *_main.c files yet)
lib_src = $(wildcard $(ROOT)/$(1)/src/*.c)
T1_LIB := $(call lib_src,task1_styled_lines)
T2_LIB := $(call lib_src,task2_ellipses)
T3_LIB := $(call lib_src,task3_filling)
T4_LIB := $(call lib_src,task4_transformations)
T5_LIB := $(call lib_src,task5_clipping)
T6_LIB := $(call lib_src,task6_plotter)

obj = $(addprefix $(BUILD)/,$(notdir $(1:.c=.o)))

vpath %.c src tests $(foreach d,$(TASKS),$(ROOT)/$(d)/src)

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
