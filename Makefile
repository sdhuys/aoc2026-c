MODE   ?= debug
CFLAGS := -std=c17 -Wall -Wextra -g -Icommon
ifeq ($(MODE),release)
CFLAGS += -O2
else
CFLAGS += -fsanitize=address,undefined
endif

COMMON  := $(wildcard common/*.c)
DAYS := $(notdir $(wildcard days/*))
BINS := $(DAYS:%=build/$(MODE)/%)
DAY  ?= $(lastword $(sort $(DAYS)))

all: $(BINS)

build/$(MODE)/%: days/%/solve.c $(COMMON) $(wildcard common/*.h)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< $(COMMON) -o $@

run: build/$(MODE)/$(DAY)
	$< days/$(DAY)/input.txt

test: build/$(MODE)/$(DAY)
	$< days/$(DAY)/example.txt > days/$(DAY)/test_output.txt
	diff days/$(DAY)/test_output.txt days/$(DAY)/expected.txt

test-all: $(BINS)
	@fail=0; for d in $(DAYS); do \
	  [ -f days/$$d/expected.txt ] || continue; \
	  if build/$(MODE)/$$d days/$$d/example.txt > days/$$d/test_output.txt \
	     && diff days/$$d/test_output.txt days/$$d/expected.txt; \
	  then echo "ok   $$d"; else echo "FAIL $$d"; fail=1; fi; \
	done; exit $$fail

clean:
	rm -rf build days/*/test_output.txt

.PHONY: all run test test-all clean