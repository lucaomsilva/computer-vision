# === Laboratories ===
# This file has no build commands: NN-<target> calls laboratory_NN/Makefile.
# A new folder laboratory_NN with a Makefile needs no change here.
SHELL := /bin/bash

NUMBERS := $(patsubst laboratory_%/Makefile,%,$(sort $(wildcard laboratory_*/Makefile)))

# === Colors ===
GREEN := \033[32m
BLUE  := \033[34m
NC    := \033[0m

.SILENT:

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Laboratories$(NC)"
	echo ""
	echo -e "Usage:\n  make $(GREEN)NN-<target>$(NC)    for example: make 01-run EX=06"
	echo ""
	for n in $(NUMBERS); do \
		printf "  $(GREEN)%-8s$(NC) %s\n" "$$n-..." "$$(sed -n '1s/^# *//p' laboratory_$$n/README.md 2>/dev/null)"; \
	done
	echo ""
	echo "NN-help shows the targets of one laboratory."

.PHONY: FORCE
FORCE:

define RULE
$(1)-%: FORCE
	$$(MAKE) --no-print-directory -C laboratory_$(1) $$*
endef
$(foreach n,$(NUMBERS),$(eval $(call RULE,$(n))))
