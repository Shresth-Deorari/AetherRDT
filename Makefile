CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
INCLUDES = -Iinclude
SRCDIR = src
TESTDIR = tests
OBJDIR = build
BINDIR = bin

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Test programs
TESTS = sender receiver

.PHONY: all clean test

all: $(BINDIR)/sender $(BINDIR)/receiver

# Create directories
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

# Compile object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Build sender
$(BINDIR)/sender: $(OBJECTS) $(TESTDIR)/sender.c | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJECTS) $(TESTDIR)/sender.c -o $@

# Build receiver
$(BINDIR)/receiver: $(OBJECTS) $(TESTDIR)/receiver.c | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJECTS) $(TESTDIR)/receiver.c -o $@

# Performance test
test: $(BINDIR)/sender $(BINDIR)/receiver
	@echo "Building test data..."
	@mkdir -p data logs
	@dd if=/dev/urandom of=data/input_sample.txt bs=1024 count=100 2>/dev/null
	@echo "Test data created: data/input_sample.txt (100KB)"
	@echo ""
	@echo "Run performance test:"
	@echo "Terminal 1: ./bin/receiver data/received_output.txt"
	@echo "Terminal 2: ./bin/sender data/input_sample.txt 127.0.0.1"

clean:
	rm -rf $(OBJDIR) $(BINDIR) logs/*.log logs/*.csv

install: all
	cp $(BINDIR)/* /usr/local/bin/