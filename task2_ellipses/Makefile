ROOT := ..
include $(ROOT)/mk/common.mk

LIB   := $(COMMON_LIB) $(T1_LIB) $(T3_LIB) $(T4_LIB) $(T2_LIB)
TESTS := $(BUILD)/task2_tests$(EXE)
LDLIBS += -lm

all: $(TESTS)

$(TESTS): $(call obj,$(LIB) tests/test_task2.c)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDLIBS)

test: $(TESTS) | output
	@cd output && ../$(TESTS) | tee test_results.txt

run: $(TESTS) | output
	@cd output && ../$(TESTS)
