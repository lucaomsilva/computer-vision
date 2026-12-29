# === Laboratory 01: introduction to OpenCV ===
SHELL := /bin/bash

BUILD_DIR := build
JOBS      ?= 4

# The exercises are the files src/exercise_NN.cpp. EX accepts 6 or 06.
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
	echo -e "$(BLUE)Laboratory 01: introduction to OpenCV$(NC)"
	echo ""
	awk 'BEGIN {FS = ":.*##"; printf "Usage:\n  make $(GREEN)<target>$(NC)\n"} /^[a-zA-Z_0-9-]+:.*##/ { printf "  $(GREEN)%-15s$(NC) %s\n", $$1, $$2 } /^##@/ { printf "\n$(BLUE)%s$(NC)\n", substr($$0, 5) }' $(firstword $(MAKEFILE_LIST))
	echo ""
	echo "Exercises: $(EXERCISES)"

.PHONY: install
install: ## Install the compiler, CMake and OpenCV on Fedora (uses sudo)
	sudo dnf install -y @development-tools gcc-c++ cmake pkg-config opencv opencv-devel

##@ Build and run

.PHONY: build
build: ## Compile all the exercises (JOBS=N, default 4)
	echo -e "$(BLUE)>> Building in $(BUILD_DIR)/...$(NC)"
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --parallel $(JOBS)

.PHONY: run
run: ## Compile and run one exercise, for example: make run EX=06
	if [ -z "$(filter $(EX_ID),$(EXERCISES))" ]; then \
		echo -e "$(RED)Error: EX='$(EX)' is not an exercise.$(NC) Use: make run EX=NN, with NN in: $(EXERCISES)" >&2; \
		exit 2; \
	fi
	$(MAKE) --no-print-directory build
	echo -e "$(BLUE)>> Running exercise $(EX_ID)...$(NC)"
	./$(BUILD_DIR)/exercise_$(EX_ID)

.PHONY: test
test: build ## Show a green window, to check the OpenCV installation
	./$(BUILD_DIR)/main

.PHONY: simple
simple: ## Compile only src/main.cpp with g++, without CMake
	mkdir -p $(BUILD_DIR)
	g++ -Wall -Wextra -std=c++17 src/main.cpp -o $(BUILD_DIR)/main_simple $$(pkg-config --cflags --libs opencv4)
	echo -e "$(GREEN)>> Created $(BUILD_DIR)/main_simple$(NC)"

##@ Clean

.PHONY: clean
clean: ## Remove the build folder
	rm -rf $(BUILD_DIR)
	echo -e "$(GREEN)>> Removed $(BUILD_DIR)/$(NC)"
