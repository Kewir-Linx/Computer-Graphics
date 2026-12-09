ROOT := ..
include $(ROOT)/mk/common.mk

LIB   := $(COMMON_LIB) $(T1_LIB)
TESTS := $(BUILD)/task1_tests$(EXE)

all: $(TESTS)

$(TESTS): $(call obj,$(LIB) tests/test_task1.c)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS)

test: $(TESTS) | output
	@cd output && ../$(TESTS) | tee test_results.txt

run: $(TESTS) | output
	@cd output && ../$(TESTS)
