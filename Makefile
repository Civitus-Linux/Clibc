CC     ?= gcc
AR     ?= ar
LD     ?= ld
GCCINC := $(shell $(CC) -print-file-name=include)

CFLAGS  = -std=c11 -O2 -g -ffreestanding -fno-builtin -fno-stack-protector \
          -fno-pie -fno-asynchronous-unwind-tables \
          -nostdinc -Iinclude -isystem $(GCCINC) \
          -Wall -Wextra -MMD -MP
LDFLAGS = -static -nostdlib

LIB_SRCS = $(wildcard src/*.c)
LIB_OBJS = $(LIB_SRCS:.c=.o)

BINS  = $(patsubst test/%.c,test/%,$(wildcard test/*.c))
TESTS = $(filter-out test/test_args,$(filter test/test_%,$(BINS)))

all: clibc.a $(BINS)

src/crt0.o: src/crt0.S
	$(CC) -c $< -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clibc.a: $(LIB_OBJS)
	$(AR) rcs $@ $^

test/%.o: test/%.c
	$(CC) $(CFLAGS) -Itest -c $< -o $@

$(BINS): test/%: src/crt0.o test/%.o clibc.a
	$(LD) $(LDFLAGS) -o $@ src/crt0.o test/$*.o clibc.a

run: test/hello
	./test/hello

tests: $(TESTS)
	@for t in $(TESTS); do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -f src/*.o src/*.d test/*.o test/*.d clibc.a $(BINS)

-include $(wildcard src/*.d test/*.d)

.PHONY: all run tests check clean