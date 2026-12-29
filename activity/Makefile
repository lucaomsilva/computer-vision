# === Class activities ===
# This file has no build commands: NN-<target> calls class_NN/Makefile.
# A new folder class_NN with a Makefile needs no change here.
SHELL := /bin/bash

NUMBERS := $(patsubst class_%/Makefile,%,$(sort $(wildcard class_*/Makefile)))

# === Colors ===
GREEN := \033[32m
BLUE  := \033[34m
NC    := \033[0m

.SILENT:

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Class activities$(NC)"
	echo ""
	echo -e "Usage:\n  make $(GREEN)NN-<target>$(NC)    for example: make 03-run EX=02"
	echo ""
	for n in $(NUMBERS); do \
		printf "  $(GREEN)%-8s$(NC) %s\n" "$$n-..." "$$(sed -n '1s/^# *//p' class_$$n/README.md 2>/dev/null)"; \
	done
	echo ""
	echo "NN is the number of the class. NN-help shows the targets of one activity."

.PHONY: FORCE
FORCE:

define RULE
$(1)-%: FORCE
	$$(MAKE) --no-print-directory -C class_$(1) $$*
endef
$(foreach n,$(NUMBERS),$(eval $(call RULE,$(n))))
