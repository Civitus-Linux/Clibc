# KConfig host build Makefile

HOSTCC      ?= cc
HOSTCFLAGS  ?= -O2 -Wall
HOSTLDFLAGS ?=
KCFLAGS     := $(HOSTCFLAGS) -Wno-unused-function -Wno-pointer-sign \
               -Wno-unused-but-set-variable
PKG_CONFIG  ?= pkg-config
RM          := rm -f
QDIR        ?=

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

# Detect ncurses. Prefer ncursesw when available.
NCURSES_LIBS := $(shell $(PKG_CONFIG) --libs ncursesw 2>/dev/null)
ifeq ($(strip $(NCURSES_LIBS)),)
NCURSES_LIBS := $(shell $(PKG_CONFIG) --libs ncurses 2>/dev/null)
endif
ifeq ($(strip $(NCURSES_LIBS)),)
ifneq ($(wildcard /usr/include/ncursesw/ncurses.h),)
NCURSES_LIBS := -lncursesw
else ifneq ($(wildcard /usr/include/ncurses.h),)
NCURSES_LIBS := -lncurses
else ifneq ($(wildcard /usr/include/curses.h),)
NCURSES_LIBS := -lcurses
endif
endif

NCURSES_CFLAGS :=
ifneq ($(wildcard /usr/include/ncursesw/ncurses.h),)
NCURSES_CFLAGS += -I/usr/include/ncursesw
CURSES_LOC := <ncurses.h>
else ifneq ($(wildcard /usr/include/ncurses.h),)
CURSES_LOC := <ncurses.h>
else ifneq ($(wildcard /usr/include/curses.h),)
CURSES_LOC := <curses.h>
else
CURSES_LOC := <curses.h>
endif
NCURSES_CFLAGS += $(shell $(PKG_CONFIG) --cflags ncursesw 2>/dev/null)
ifneq ($(strip $(NCURSES_LIBS)),)
NCURSES_DEFINES := -DCURSES_LOC='$(CURSES_LOC)'
endif

CONF_SRC   := conf.c
MCONF_SRC  := mconf.c checklist.c menubox.c textbox.c yesno.c inputbox.c util.c msgbox.c
SHARED_SRC := zconf.tab.c
SHARED_DEPS := lkc.h lkc_proto.h lkc_defs.h expr.h zconf.tab.h

CONF_OBJS   := $(CONF_SRC:.c=.o)
MCONF_OBJS  := $(MCONF_SRC:.c=.o)
SHARED_OBJS := $(SHARED_SRC:.c=.o)

.PHONY: all ncurses clean distclean help

all: ncurses conf mconf

conf: $(CONF_OBJS) $(SHARED_OBJS)
	$(call quiet,LD,$(QDIR)$@)
	$(Q)$(HOSTCC) $(HOSTLDFLAGS) $^ -o $@

mconf: $(MCONF_OBJS) $(SHARED_OBJS)
	$(call quiet,LD,$(QDIR)$@)
	$(Q)$(HOSTCC) $(HOSTLDFLAGS) $^ -o $@ $(NCURSES_LIBS)

$(CONF_OBJS): %.o: %.c $(SHARED_DEPS)
	$(call quiet,CC,$(QDIR)$@)
	$(Q)$(HOSTCC) $(KCFLAGS) -I. -c $< -o $@

$(MCONF_OBJS): %.o: %.c $(SHARED_DEPS)
	$(call quiet,CC,$(QDIR)$@)
	$(Q)$(HOSTCC) $(KCFLAGS) $(NCURSES_CFLAGS) $(NCURSES_DEFINES) -I. -c $< -o $@

lkc_defs.h: lkc_proto.h
	$(call quiet,GEN,$(QDIR)$@)
	$(Q)sed < $< > $@ 's/P(\([^,]*\),.*/#define \1 (\*\1_p)/'

###
# The following requires flex/bison.
# By default we use the _shipped versions; uncomment the following
# line if you are modifying the flex/bison source.
#LKC_GENPARSER := 1

ifdef LKC_GENPARSER

%.tab.c %.tab.h: %.y
	bison -t -d -v -b $* -p $(notdir $*) $<

lex.%.c: %.l
	flex -P$(notdir $*) -o$@ $<

else

lex.zconf.o: lex.zconf.c $(SHARED_DEPS)
	$(call quiet,CC,$(QDIR)$@)
	$(Q)$(HOSTCC) $(KCFLAGS) -I. -c $< -o $@

lex.zconf.c: lex.zconf.c_shipped
	$(call quiet,GEN,$(QDIR)$@)
	$(Q)cp $< $@

zconf.tab.o: zconf.tab.c lex.zconf.c confdata.c expr.c symbol.c menu.c $(SHARED_DEPS)
	$(call quiet,CC,$(QDIR)$@)
	$(Q)$(HOSTCC) $(KCFLAGS) -I. -c $< -o $@

zconf.tab.c: zconf.tab.c_shipped
	$(call quiet,GEN,$(QDIR)$@)
	$(Q)cp $< $@

zconf.tab.h: zconf.tab.h_shipped
	$(call quiet,GEN,$(QDIR)$@)
	$(Q)cp $< $@

endif

ncurses:
	@printf 'int main(void) { return 0; }\n' > lxtemp.c
	@if $(HOSTCC) $(HOSTCFLAGS) $(NCURSES_CFLAGS) $(NCURSES_DEFINES) \
		lxtemp.c $(NCURSES_LIBS) -o lxtemp 2>/dev/null; then \
		$(RM) lxtemp.c lxtemp; \
	else \
		$(RM) lxtemp.c lxtemp; \
		echo ">> Unable to find the Ncurses libraries."; \
		echo ">> You must have Ncurses installed in order"; \
		echo ">> to use 'make menuconfig'"; \
		echo ">> Maybe you want to try 'make config', which"; \
		echo ">> doesn't depend on the Ncurses libraries."; \
		exit 1; \
	fi

clean:
	$(Q)$(RM) *.o conf mconf lxtemp.c lxtemp \
		lex.zconf.c zconf.tab.c zconf.tab.h lkc_defs.h

distclean: clean

help:
	@echo 'KConfig targets:'
	@echo '  all        - build conf and mconf'
	@echo '  conf       - text based configurator'
	@echo '  mconf      - curses based configurator'
	@echo '  ncurses    - check that Ncurses is available'
	@echo '  clean      - delete build files'
	@echo '  distclean  - delete all generated files'
