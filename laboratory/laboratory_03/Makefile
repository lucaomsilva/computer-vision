# === Laboratory 03: morphological granulometry ===
SHELL := /bin/bash

# === Experiment: change these values here or in the command line ===
CLASSES          ?=
IMAGES_PER_CLASS ?= 10
SIZE             ?= 200

BUILD_DIR   := build
DATASET_DIR := img/kth-tips
OUTPUT_DIR  := output
CSV         ?= $(OUTPUT_DIR)/signatures.csv

DATASET_URL    := https://www.csc.kth.se/cvap/databases/kth-tips/kth_tips_grey_200x200.tar
DATASET_SHA256 := 08d8d321979a91c5fdaa59ae01bc57ca647bbf1ae98278087bdae6bd7d8a4275
DATASET_TAR    := img/kth-tips.tar

# === Colors ===
GREEN  := \033[32m
BLUE   := \033[34m
RED    := \033[31m
NC     := \033[0m

.SILENT:

##@ General

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Laboratory 03: morphological granulometry$(NC)"
	echo ""
	awk 'BEGIN {FS = ":.*##"; printf "Usage:\n  make $(GREEN)<target>$(NC)\n"} /^[a-zA-Z_0-9-]+:.*##/ { printf "  $(GREEN)%-15s$(NC) %s\n", $$1, $$2 } /^##@/ { printf "\n$(BLUE)%s$(NC)\n", substr($$0, 5) }' $(firstword $(MAKEFILE_LIST))

##@ Data

.PHONY: dataset
dataset: ## Download KTH-TIPS in gray levels (24 MB) to img/kth-tips/
	if [ -d $(DATASET_DIR) ]; then \
		echo "$(DATASET_DIR)/ exists already."; \
	else \
		set -e; \
		mkdir -p $(DATASET_DIR).part; \
		curl -fL --progress-bar -o $(DATASET_TAR) $(DATASET_URL); \
		if ! echo "$(DATASET_SHA256)  $(DATASET_TAR)" | sha256sum -c --quiet; then \
			echo -e "$(RED)Error: $(DATASET_TAR) is not the expected file.$(NC)" >&2; \
			exit 1; \
		fi; \
		tar -xf $(DATASET_TAR) -C $(DATASET_DIR).part --strip-components=1; \
		mv $(DATASET_DIR).part $(DATASET_DIR); \
		rm -f $(DATASET_TAR); \
		echo -e "$(GREEN)>> Created $(DATASET_DIR)/$(NC)"; \
	fi

.PHONY: classes
classes: ## List the classes of the database
	if [ ! -d $(DATASET_DIR) ]; then \
		echo -e "$(RED)Error: $(DATASET_DIR)/ does not exist.$(NC) Run first: make dataset" >&2; \
		exit 2; \
	fi
	for d in $(DATASET_DIR)/*/; do basename "$$d"; done

##@ Build and run

.PHONY: build
build: ## Compile the programs
	echo -e "$(BLUE)>> Building in $(BUILD_DIR)/...$(NC)"
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --parallel 2

.PHONY: run
run: ## Write the signatures to a CSV file: make run CLASSES="a b c" [IMAGES_PER_CLASS=N] [SIZE=N]
	if [ ! -d $(DATASET_DIR) ]; then \
		echo -e "$(RED)Error: $(DATASET_DIR)/ does not exist.$(NC) Run first: make dataset" >&2; \
		exit 2; \
	fi
	if [ -z "$(strip $(CLASSES))" ]; then \
		echo -e "$(RED)Error: CLASSES is empty.$(NC) Choose the classes in the Makefile, or use: make run CLASSES=\"a b c\"" >&2; \
		echo "The command 'make classes' lists the classes." >&2; \
		exit 2; \
	fi
	$(MAKE) --no-print-directory build
	mkdir -p $(dir $(CSV))
	echo -e "$(BLUE)>> Computing the signatures...$(NC)"
	./$(BUILD_DIR)/signatures $(DATASET_DIR) $(CSV) $(IMAGES_PER_CLASS) $(SIZE) $(CLASSES)

.PHONY: charts
charts: build ## Draw the charts of the CSV file in output/charts/
	mkdir -p $(OUTPUT_DIR)/charts
	./$(BUILD_DIR)/charts $(CSV) $(OUTPUT_DIR)/charts

##@ Clean

.PHONY: clean
clean: ## Remove the build folder. The database and the results stay
	rm -rf $(BUILD_DIR)
	echo -e "$(GREEN)>> Removed $(BUILD_DIR)/$(NC)"
