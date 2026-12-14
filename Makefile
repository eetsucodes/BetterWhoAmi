CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2
LDFLAGS ?=

TARGET  := whoami
SRC     := main.c
MAN     := whoami.1

PREFIX  ?= $(HOME)/.local
BINDIR  := $(PREFIX)/bin
MANDIR  := $(PREFIX)/share/man/man1

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $< -o $@

install: $(TARGET) $(MAN)
	install -d "$(DESTDIR)$(BINDIR)"
	install -m 755 $(TARGET) "$(DESTDIR)$(BINDIR)/$(TARGET)"
	install -d "$(DESTDIR)$(MANDIR)"
	install -m 644 $(MAN) "$(DESTDIR)$(MANDIR)/$(MAN)"

test: $(TARGET)
	./$(TARGET) --version
	./$(TARGET) --help
	./$(TARGET)
	@! ./$(TARGET) extra_arg 2>/dev/null

uninstall:
	rm -f "$(DESTDIR)$(BINDIR)/$(TARGET)"
	rm -f "$(DESTDIR)$(MANDIR)/$(MAN)"

clean:
	rm -f $(TARGET)

