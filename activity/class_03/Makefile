# === Class 03 activity: thresholding and filtering ===
SHELL := /bin/bash

BUILD_DIR := build
CELLS_DIR := img/cells
JOBS      ?= 4

# The exercises are the files src/exercise_NN.cpp. EX accepts 2 or 02.
EXERCISES := $(patsubst src/exercise_%.cpp,%,$(sort $(wildcard src/exercise_*.cpp)))
EX_ID     := $(if $(filter 1 2 3 4 5 6 7 8 9,$(EX)),0$(EX),$(EX))

# === Colors ===
GREEN  := \033[32m
BLUE   := \033[34m
YELLOW := \033[33m
RED    := \033[31m
NC     := \033[0m

.SILENT:

##@ General

.PHONY: help
help: ## Show this help message
	echo -e "$(BLUE)Class 03 activity: thresholding and filtering$(NC)"
	echo ""
	awk 'BEGIN {FS = ":.*##"; printf "Usage:\n  make $(GREEN)<target>$(NC)\n"} /^[a-zA-Z_0-9-]+:.*##/ { printf "  $(GREEN)%-15s$(NC) %s\n", $$1, $$2 } /^##@/ { printf "\n$(BLUE)%s$(NC)\n", substr($$0, 5) }' $(firstword $(MAKEFILE_LIST))
	echo ""
	echo "Exercises: $(EXERCISES)"

##@ Build and run

.PHONY: build
build: ## Compile all the exercises (JOBS=N, default 4)
	echo -e "$(BLUE)>> Building in $(BUILD_DIR)/...$(NC)"
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --parallel $(JOBS)

.PHONY: run
run: ## Compile and run one exercise: make run EX=02. Exercise 03 accepts IMAGES=<file or folder>
	if [ -z "$(filter $(EX_ID),$(EXERCISES))" ]; then \
		echo -e "$(RED)Error: EX='$(EX)' is not an exercise.$(NC) Use: make run EX=NN, with NN in: $(EXERCISES)" >&2; \
		exit 2; \
	fi
	$(MAKE) --no-print-directory build
	echo -e "$(BLUE)>> Running exercise $(EX_ID)...$(NC)"
	./$(BUILD_DIR)/exercise_$(EX_ID) $(IMAGES)

.PHONY: dataset
dataset: ## Count the cell images in img/cells/ (you download them, see README.md)
	if [ ! -d $(CELLS_DIR) ]; then \
		echo -e "$(RED)Error: $(CELLS_DIR)/ does not exist.$(NC) README.md tells how to download the cell images." >&2; \
		exit 2; \
	fi
	echo "$(CELLS_DIR)/ has $$(find $(CELLS_DIR) -maxdepth 1 -type f | wc -l) files. The exercise asks for 100 images."

##@ Clean

.PHONY: clean
clean: ## Remove the build folder. The images stay
	rm -rf $(BUILD_DIR)
	echo -e "$(GREEN)>> Removed $(BUILD_DIR)/$(NC)"
