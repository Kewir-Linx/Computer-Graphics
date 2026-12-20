ROOT := ..
include $(ROOT)/mk/common.mk

LIB   := $(COMMON_LIB)
TESTS := $(BUILD)/task6_tests$(EXE)
PLOTTER := $(BUILD)/plotter$(EXE)
DATA := rainfall.txt

all: $(TESTS) $(PLOTTER)

$(TESTS): $(call obj,$(LIB) tests/test_task6.c)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS)

$(PLOTTER): $(call obj,$(LIB) $(T6_LIB))
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS) -lm

test: $(TESTS) $(PLOTTER) | output
	@cd output && ../$(TESTS) --no-viewer && ../$(PLOTTER) ../rainfall.txt chart.bmp

run: $(TESTS) $(PLOTTER) | output
	@cd output && ../$(TESTS) --no-viewer && ../$(PLOTTER) $(DATA) chart.bmp
