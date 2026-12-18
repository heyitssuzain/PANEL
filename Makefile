# Simple Makefile for Aurora project

.PHONY: build pack clean all

all: build pack

build:
	@echo "Building Aurora..."
	./scripts/build.bat

pack:
	@echo "Packaging Aurora..."
	./scripts/pack.bat

clean:
	@echo "Cleaning build files..."
	if exist build rmdir /s /q build
	if exist lib rmdir /s /q lib
	@echo "Clean completed."

test:
	@echo "Running test script..."
	./test_aurora.sh

install: build pack
	@echo "Installation complete. Library available at lib/arm64-v8a/libaurora-core.so"

.PHONY: help
help:
	@echo "Aurora Build System"
	@echo "==================="
	@echo "Available targets:"
	@echo "  all        - Build and pack (default)"
	@echo "  build      - Build the project"
	@echo "  pack       - Package the library"
	@echo "  clean      - Clean build files"
	@echo "  test       - Run test script"
	@echo "  install    - Build, pack, and show installation location"
	@echo "  help       - Show this help"