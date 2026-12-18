CC ?= gcc
AR ?= ar
LD ?= ld

CFLAGS  = -std=c11 -O2 -g -ffreestanding -fno-builtin -fno-stack-protector \
          -fno-pie -fno-asynchronous-unwind-tables \
          -nostdinc -Iinclude -Isrc \
          -Wall -Wextra -MMD -MP
LDFLAGS = -static -nostdlib

LIB_SRCS = $(shell find src -name '*.c')
LIB_OBJS = $(LIB_SRCS:.c=.o)
LIB_DEPS = $(LIB_SRCS:.c=.d)

BINS  = $(patsubst test/%.c,test/%,$(wildcard test/*.c))
TESTS = $(filter-out test/test_args,$(filter test/test_%,$(BINS)))

all: libc.a $(BINS)

src/crt0.o: src/crt0.S
	$(CC) -c $< -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

libc.a: $(LIB_OBJS)
	$(AR) rcs $@ $^

test/%.o: test/%.c
	$(CC) $(CFLAGS) -Itest -c $< -o $@

$(BINS): test/%: src/crt0.o test/%.o libc.a
	$(LD) $(LDFLAGS) -o $@ src/crt0.o test/$*.o libc.a

run: test/hello
	./test/hello

tests: $(TESTS)
	@for t in $(TESTS); do echo "== $$t"; ./$$t || exit 1; done

check: all
	@echo "== headers fora do projeto (deve estar vazio) =="
	@cat $(LIB_DEPS) test/*.d | grep -E '(^| )/' || true
	@echo "== tipo de binario =="
	@file test/hello
	@ldd test/hello 2>&1 || true
	@echo "== simbolos da glibc (deve estar vazio) =="
	@nm test/hello | grep -E '__libc_start_main|_IO_|__stack_chk' || true

clean:
	rm -f $(LIB_OBJS) $(LIB_DEPS) src/crt0.o test/*.o test/*.d libc.a $(BINS)

-include $(LIB_DEPS) $(wildcard test/*.d)

.PHONY: all run tests check clean