ROOT := ..
include $(ROOT)/mk/common.mk

LIB   := $(COMMON_LIB) $(T1_LIB) $(T3_LIB) $(T5_LIB) $(T6_LIB)
TESTS := $(BUILD)/task6_tests$(EXE)
PLOTTER := $(BUILD)/plotter$(EXE)
DATA := rainfall.txt

all: $(TESTS) $(PLOTTER)

$(TESTS): $(call obj,$(LIB) tests/test_task6.c)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS) -lm

$(PLOTTER): $(call obj,$(COMMON_LIB) $(T1_LIB) $(T3_LIB) $(T5_LIB) $(T6_LIB) tests/plotter_main.c)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS) -lm

test: $(TESTS) $(PLOTTER) | output
	@cd output && ../$(TESTS) --no-viewer ../$(DATA) > test_results.txt 2>&1 && ../$(PLOTTER) ../$(DATA) chart.bmp >> test_results.txt 2>&1 && cat test_results.txt

run: $(TESTS) $(PLOTTER) | output
	@cd output && ../$(PLOTTER) ../$(DATA) chart.bmp && ../$(TESTS) ../$(DATA)
