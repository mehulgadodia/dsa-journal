# Daily DSA - compile and run one C solution.
#
#   make run FOLDER=0001-two-sum     compile and run that problem
#   make 0001-two-sum                same thing, shorter
#   make all                         compile and run every problem
#   make clean                       remove the build/ directory
#
# gcc is required. Override the compiler with `make CC=clang ...`.

# Default to gcc; `make CC=clang ...` still overrides it.
ifeq ($(origin CC),default)
CC      := gcc
endif
CFLAGS  ?= -std=c17 -Wall -Wextra -O2
BUILD   ?= build

# Every folder that has a solution.c is a runnable problem.
PROBLEMS := $(notdir $(patsubst %/solution.c,%,$(wildcard */solution.c)))

.PHONY: help all clean run $(PROBLEMS)

help:
	@echo "make run FOLDER=0001-two-sum   compile and run one problem"
	@echo "make 0001-two-sum              same thing"
	@echo "make all                       compile and run every problem"
	@echo "make clean                     remove build/"
	@echo ""
	@echo "problems: $(PROBLEMS)"

all: $(PROBLEMS)

# `make 0001-two-sum` forwards to `make run FOLDER=0001-two-sum`.
$(PROBLEMS):
	@$(MAKE) --no-print-directory run FOLDER=$@

run:
	@test -n "$(FOLDER)" || { echo "usage: make run FOLDER=0001-two-sum" >&2; exit 2; }
	@test -f "$(FOLDER)/solution.c" || { echo "error: $(FOLDER)/solution.c not found" >&2; exit 2; }
	@mkdir -p "$(BUILD)"
	$(CC) $(CFLAGS) -o "$(BUILD)/$(FOLDER)" "$(FOLDER)/solution.c"
	@echo "== $(FOLDER)"
	@"./$(BUILD)/$(FOLDER)"

clean:
	rm -rf "$(BUILD)"
