# === Computer vision course work ===
# This file has no build commands. It calls laboratory/Makefile and
# activity/Makefile, and these call the Makefile of the assignment.
SHELL := /bin/bash

LABORATORIES := $(patsubst laboratory/laboratory_%/Makefile,%,$(sort $(wildcard laboratory/laboratory_*/Makefile)))
ACTIVITIES   := $(patsubst activity/class_%/Makefile,%,$(sort $(wildcard activity/class_*/Makefile)))

# === Colors ===
GREEN := \033[32m
BLUE  := \033[34m
NC    := \033[0m

.SILENT:

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Computer vision course work$(NC)"
	echo ""
	echo -e "Usage:\n  make $(GREEN)<assignment>-<target>$(NC)    for example: make laboratory-01-run EX=06"
	echo ""
	for n in $(LABORATORIES); do \
		printf "  $(GREEN)%-20s$(NC) %s\n" "laboratory-$$n-..." "$$(sed -n '1s/^# *//p' laboratory/laboratory_$$n/README.md 2>/dev/null)"; \
	done
	for n in $(ACTIVITIES); do \
		printf "  $(GREEN)%-20s$(NC) %s\n" "activity-$$n-..." "$$(sed -n '1s/^# *//p' activity/class_$$n/README.md 2>/dev/null)"; \
	done
	echo ""
	echo "<assignment>-help shows the targets of one assignment."

.PHONY: FORCE
FORCE:

laboratory-%: FORCE
	$(MAKE) --no-print-directory -C laboratory $*

activity-%: FORCE
	$(MAKE) --no-print-directory -C activity $*
