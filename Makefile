# Clibc top-level Makefile
# vi: ft=make :

qstrip = $(strip $(subst ",,$(1)))

MAJOR_VERSION := 0
MINOR_VERSION := 37
SUBLEVEL      := 1
VERSION       := $(MAJOR_VERSION).$(MINOR_VERSION).$(SUBLEVEL)
export MAJOR_VERSION MINOR_VERSION SUBLEVEL VERSION

# KConfig
KCONFIG       := extra/config/conf
MCONFIG       := extra/config/mconf
KCONFIG_SRCS  := $(wildcard extra/config/*.c extra/config/*.h extra/config/Makefile \
                    extra/config/*.y extra/config/*.l extra/config/*_shipped)
KCONFIG_IN    := extra/Configs/Config.in
KCONFIG_CONFIG := .config
KCONFIG_HEADER := include/Clibc_Configuration.h
KCONFIG_DEPS  := $(wildcard extra/Configs/Config.*)

config-targets := config menuconfig oldconfig silentoldconfig syncconfig \
                  defconfig allyesconfig allnoconfig randconfig
cleaning-targets := clean realclean distclean mrproper help

ifeq ($(filter $(config-targets) $(cleaning-targets),$(MAKECMDGOALS)),)
-include $(KCONFIG_CONFIG)
endif

# Toolchain
CROSS_COMPILE := $(call qstrip,$(CLIBC_CROSS_COMPILE))
CC := $(CROSS_COMPILE)$(or $(call qstrip,$(CLIBC_CC)),gcc)
AR := $(CROSS_COMPILE)$(or $(call qstrip,$(CLIBC_AR)),ar)
LD := $(CROSS_COMPILE)$(or $(call qstrip,$(CLIBC_LD)),ld)
NM := $(CROSS_COMPILE)nm
INSTALL ?= install
RM := rm -f

ifeq ($(V),1)
Q :=
QUIET :=
else
Q := @
ifneq ($(findstring s,$(firstword -$(MAKEFLAGS))),)
QUIET :=
else
QUIET := 1
endif
endif

# Quiet build messages: [space][operation][six spaces][file]
quiet = $(if $(QUIET),@echo ' $(1)      $(2)')

# Flags
CLIBC_OPTIMIZATION := $(call qstrip,$(CLIBC_OPTIMIZATION))
ifeq ($(CLIBC_OPTIMIZATION),)
CLIBC_OPTIMIZATION := -O2
endif
CLIBC_WARNINGS := $(call qstrip,$(CLIBC_WARNINGS))
ifeq ($(CLIBC_WARNINGS),)
CLIBC_WARNINGS := -Wall -Wextra -Wpedantic
endif

CFLAGS := -std=c11 -ffreestanding -fno-builtin -fno-stack-protector -fno-pie \
          -fno-tree-loop-distribute-patterns \
          -fno-asynchronous-unwind-tables -nostdinc -Iinclude -Isrc \
          -MMD -MP -include $(KCONFIG_HEADER) \
          $(CLIBC_OPTIMIZATION) $(CLIBC_WARNINGS)
ifeq ($(CLIBC_DEBUG),y)
CFLAGS += -g
endif
ifeq ($(CLIBC_PIC),y)
CFLAGS += -fPIC
endif

# Sources selected by configuration
lib-srcs-y := src/syscall.c
lib-srcs-$(CLIBC_ENABLE_MALLOC) += src/malloc/malloc.c src/malloc/free.c
lib-srcs-$(CLIBC_ENABLE_STRING) += $(wildcard src/string/*.c)
lib-srcs-$(CLIBC_ENABLE_UNISTD) += $(wildcard src/unistd/*.c)
lib-srcs-$(CLIBC_ENABLE_CTYPE) += $(wildcard src/ctype/*.c)
lib-srcs-$(CLIBC_ENABLE_CTYPE) += $(wildcard src/strings/*.c)
lib-srcs-$(CLIBC_ENABLE_LIBGEN) += $(wildcard src/libgen/*.c)
lib-srcs-$(CLIBC_ENABLE_STDLIB) += $(wildcard src/stdlib/*.c)
lib-srcs-$(CLIBC_ENABLE_STDIO) += $(wildcard src/stdio/*.c)
lib-srcs-$(CLIBC_ENABLE_LOCALE) += $(wildcard src/locale/*.c)

LIB_SRCS := $(sort $(lib-srcs-y))
LIB_OBJS := $(LIB_SRCS:.c=.o)
LIB_DEPS := $(LIB_OBJS:.o=.d)
LIB      := libc.a
CRT0_OBJ := $(if $(CLIBC_ENABLE_CRT0),src/crt0.o,)

# Installation paths
prefix := $(call qstrip,$(CLIBC_PREFIX))
ifeq ($(prefix),)
prefix := /usr/local
endif
libdir := $(call qstrip,$(CLIBC_LIBDIR))
ifeq ($(libdir),)
libdir := $(prefix)/lib
endif
includedir := $(call qstrip,$(CLIBC_INCLUDEDIR))
ifeq ($(includedir),)
includedir := $(prefix)/include
endif
PUBLIC_HEADERS := $(filter-out $(KCONFIG_HEADER),$(wildcard include/*.h))

# Tests
TEST_SRCS :=
ifeq ($(CLIBC_ENABLE_STRING),y)
TEST_SRCS += tests/string.c
endif
ifeq ($(CLIBC_ENABLE_MALLOC),y)
TEST_SRCS += tests/malloc.c
endif
ifeq ($(CLIBC_ENABLE_UNISTD),y)
TEST_SRCS += tests/hello.c tests/unistd.c
endif
ifeq ($(CLIBC_ENABLE_LIBGEN),y)
TEST_SRCS += tests/libgen.c
endif
ifeq ($(CLIBC_ENABLE_LIBGEN),y)
TEST_SRCS += tests/locale.c
endif
ifeq ($(CLIBC_ENABLE_STDLIB),y)
TEST_SRCS += tests/stdlib.c
endif
ifeq ($(CLIBC_ENABLE_CTYPE),y)
TEST_SRCS += tests/ctype.c
endif
ifeq ($(CLIBC_ENABLE_STRINGS),y)
TEST_SRCS += tests/strings.c
endif
TEST_BINS := $(patsubst tests/%.c,tests/out/%,$(TEST_SRCS))

.PHONY: all lib tests check install clean realclean distclean mrproper help \
        $(config-targets)

ifeq ($(wildcard $(KCONFIG_CONFIG)),)
# Allow configuring/cleaning without a .config, but refuse to build until
# one exists.
ifneq ($(MAKECMDGOALS),)
ifneq ($(filter-out $(config-targets) $(cleaning-targets) all,$(MAKECMDGOALS)),)
$(error No .config found. Run 'make defconfig' or 'make menuconfig' first.)
endif
endif

all:
	@$(MAKE) --no-print-directory defconfig $(if $(filter 1,$(V)),,>/dev/null)
	@$(MAKE) --no-print-directory all
else
all: $(LIB) $(CRT0_OBJ)
endif

lib: all

$(KCONFIG_HEADER): $(KCONFIG_CONFIG) $(KCONFIG_DEPS) | $(KCONFIG)
	$(call quiet,GEN,$@)
	$(Q)$(KCONFIG) -S $(KCONFIG_IN) $(if $(filter 1,$(V)),,>/dev/null)
	$(Q)touch $@

$(LIB_OBJS): $(KCONFIG_HEADER)

$(LIB): $(LIB_OBJS)
	$(call quiet,AR,$@)
	$(Q)$(AR) rcs $@ $^

%.o: %.c
	$(call quiet,CC,$@)
	$(Q)$(CC) $(CFLAGS) -c $< -o $@

src/crt0.o: src/crt0.S
	$(call quiet,CC,$@)
	$(Q)$(CC) -c $< -o $@

-include $(LIB_DEPS)

$(KCONFIG): $(KCONFIG_SRCS)
	$(Q)$(MAKE) --no-print-directory -C extra/config QDIR=extra/config/ V=$(V) conf

$(MCONFIG): $(KCONFIG_SRCS)
	$(Q)$(MAKE) --no-print-directory -C extra/config QDIR=extra/config/ V=$(V) ncurses mconf

config: $(KCONFIG)
	$(Q)$(KCONFIG) $(KCONFIG_IN)

menuconfig: $(MCONFIG)
	$(Q)$(MCONFIG) $(KCONFIG_IN)

oldconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -o $(KCONFIG_IN)

silentoldconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -s $(KCONFIG_IN)

syncconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -S $(KCONFIG_IN)

defconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -d $(KCONFIG_IN)

allyesconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -y $(KCONFIG_IN)

allnoconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -n $(KCONFIG_IN)

randconfig: $(KCONFIG)
	$(Q)$(KCONFIG) -r $(KCONFIG_IN)

tests: $(TEST_BINS)

tests/out/%: tests/%.c src/crt0.o $(LIB)
	@mkdir -p $(@D)
	$(call quiet,CC,$@.o)
	$(Q)$(CC) $(CFLAGS) -c $< -o $@.o
	$(call quiet,LINK,$@)
	$(Q)$(LD) -static -nostdlib -o $@ src/crt0.o $@.o $(LIB)

check: tests
	@set -e; for t in $(TEST_BINS); do \
		echo "== $$t"; $$t; \
	done
	@if [ -n "$(TEST_BINS)" ]; then \
		echo "== checking for host libc symbols =="; \
		if $(NM) $(TEST_BINS) 2>/dev/null | grep -Eq '__libc_start_main|_IO_|__stack_chk'; then \
			echo "host libc symbols found"; exit 1; \
		fi; \
	fi

install: all
	$(Q)$(INSTALL) -d $(DESTDIR)$(libdir) $(DESTDIR)$(includedir)
	$(Q)$(INSTALL) -m 0644 $(LIB) $(DESTDIR)$(libdir)/
	$(if $(CRT0_OBJ),$(Q)$(INSTALL) -m 0644 $(CRT0_OBJ) $(DESTDIR)$(libdir)/)
	$(Q)$(INSTALL) -m 0644 $(PUBLIC_HEADERS) $(DESTDIR)$(includedir)/

clean:
	$(Q)set -e; for f in $(wildcard $(LIB) src/*.o src/*.d src/*/*.o src/*/*.d tests/out/*); do \
		[ -f "$$f" ] || continue; \
		$(if $(QUIET),printf ' CLEAN      %s\n' "$$f";) \
		rm -f "$$f"; \
	done
	$(Q)rm -rf tests/out

realclean: clean
	$(Q)$(MAKE) --no-print-directory -C extra/config clean

distclean: realclean
	@$(RM) $(KCONFIG_CONFIG) $(KCONFIG_CONFIG).old $(KCONFIG_CONFIG).cmd $(KCONFIG_HEADER)

mrproper: distclean

help:
	@echo 'Cleaning:'
	@echo '  clean       - delete temporary object files'
	@echo '  realclean   - delete object files and KConfig binaries'
	@echo '  distclean   - delete all non-source files (including .config)'
	@echo
	@echo 'Build:'
	@echo '  all         - build libc.a and crt0.o'
	@echo '  lib         - alias for all'
	@echo
	@echo 'Configuration:'
	@echo '  allnoconfig     - disable all symbols in .config'
	@echo '  allyesconfig    - enable all symbols in .config'
	@echo '  config          - text based configurator'
	@echo '  defconfig       - set .config to defaults'
	@echo '  menuconfig      - interactive curses-based configurator'
	@echo '  oldconfig       - resolve unresolved symbols in .config'
	@echo '  silentoldconfig - resolve unresolved symbols silently'
	@echo '  syncconfig      - regenerate include/Clibc_Configuration.h from .config'
	@echo '  randconfig      - generate a random .config'
	@echo
	@echo 'Installation:'
	@echo '  install     - install libc.a, crt0.o and headers'
	@echo
	@echo 'Development:'
	@echo '  check       - build and run the testsuite'
	@echo '  tests       - build the testsuite binaries'
	@echo
	@echo 'Environment variables:'
	@echo '  V=1             - verbose build'
	@echo '  -s              - silent build (no progress lines)'
	@echo '  CROSS_COMPILE=  - toolchain prefix'
	@echo '  DESTDIR=        - installation staging directory'
