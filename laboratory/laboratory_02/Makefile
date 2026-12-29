# === Laboratory 02: plate detection with the Hough transform ===
SHELL := /bin/bash

BUILD_DIR  := build
IMAGES_ZIP := img/sel_data.zip
IMAGES_DIR := img/sel_data
OUTPUT_DIR := img/output
JOBS       ?= 4

# === Colors ===
GREEN  := \033[32m
BLUE   := \033[34m
RED    := \033[31m
NC     := \033[0m

.SILENT:

##@ General

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Laboratory 02: plate detection with the Hough transform$(NC)"
	echo ""
	awk 'BEGIN {FS = ":.*##"; printf "Usage:\n  make $(GREEN)<target>$(NC)\n"} /^[a-zA-Z_0-9-]+:.*##/ { printf "  $(GREEN)%-15s$(NC) %s\n", $$1, $$2 } /^##@/ { printf "\n$(BLUE)%s$(NC)\n", substr($$0, 5) }' $(firstword $(MAKEFILE_LIST))

##@ Build and run

.PHONY: build
build: ## Compile the program
	echo -e "$(BLUE)>> Building in $(BUILD_DIR)/...$(NC)"
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

.PHONY: dataset
dataset: ## Extract the 100 images and create the output folders
	unzip -nq $(IMAGES_ZIP) -d img
	mkdir -p $(OUTPUT_DIR)/gray $(OUTPUT_DIR)/gaussian $(OUTPUT_DIR)/median

.PHONY: run
run: build dataset ## Process some images, one after the other: make run IMAGES="0 5" (default 0)
	echo -e "$(BLUE)>> Processing: $(or $(IMAGES),0)$(NC)"
	./$(BUILD_DIR)/main $(or $(IMAGES),0)

# Each image is one process. The output of a process appears only if it fails.
.PHONY: run-all
run-all: build dataset ## Process the 100 images, JOBS=N at the same time (default 4)
	echo -e "$(BLUE)>> Processing with $(JOBS) processes...$(NC)"
	start=$$(date +%s); \
	numbers="$(IMAGES)"; \
	[ -n "$$numbers" ] || numbers=$$(ls $(IMAGES_DIR) | sed -n 's/\.jpg$$//p' | sort -n); \
	printf '%s\n' $$numbers | xargs -P $(JOBS) -I{} bash -c ' \
		start=$$(date +%s%N); \
		log=$$(./$(BUILD_DIR)/main {} 2>&1); code=$$?; \
		time=$$(( ($$(date +%s%N) - start) / 100000000 )); \
		if [ $$code -eq 0 ]; then \
			echo "image {}: $$((time / 10)).$$((time % 10)) s"; \
		else \
			printf "image {}: FAILED\n%s\n" "$$log" >&2; exit 1; \
		fi'; \
	code=$$?; \
	echo "Total: $$(( $$(date +%s) - start )) s"; \
	if [ $$code -ne 0 ]; then echo -e "$(RED)Error: some images failed.$(NC)" >&2; exit 1; fi
	echo -e "$(GREEN)>> The results are in $(OUTPUT_DIR)/$(NC)"

##@ Clean

.PHONY: clean
clean: ## Remove the build folder and the extracted images
	rm -rf $(BUILD_DIR) $(IMAGES_DIR)
	echo -e "$(GREEN)>> Removed $(BUILD_DIR)/ and $(IMAGES_DIR)/$(NC)"

.PHONY: clean-output
clean-output: ## Remove the output images
	rm -rf $(OUTPUT_DIR)
	echo -e "$(GREEN)>> Removed $(OUTPUT_DIR)/$(NC)"
