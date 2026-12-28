config ?= debug
asan ?= true

CC := clang
CFLAGS := -Wall -Wextra -std=c11
DEBUG_FLAGS := -DDEBUG -g
RELEASE_FLAGS := -DNDEBUG -O3
IFLAGS := -I./include
EXECUTABLE := main.bin
SOURCES := $(wildcard tests/*.c)

ifeq ($(OS),Windows_NT)
	EXECUTABLE = main.exe
ifeq ($(asan),true)
	DEBUG_FLAGS += -fsanitize=address
	ARCH := $(firstword $(subst -, ,$(shell $(CC) -dumpmachine)))
	# if not defined it links with the msvc one
	ASAN_DLL := $(subst /,\,$(shell $(CC) -print-resource-dir)/lib/windows/clang_rt.asan_dynamic-$(ARCH).dll)
endif
else
	CFLAGS += -lm
ifeq ($(asan),true)
	DEBUG_FLAGS += -fsanitize=address
endif
endif

ifeq ($(config), debug)
	CFLAGS += $(DEBUG_FLAGS)
else
	CFLAGS += $(RELEASE_FLAGS)
endif

all: build run

run:
	./build/$(EXECUTABLE)

.PHONY: build
build:
	@-mkdir build
	$(CC) $(SOURCES) -o build/$(EXECUTABLE) $(IFLAGS) $(CFLAGS)
ifeq ($(OS),Windows_NT)
ifeq ($(asan),true)
ifeq ($(config), debug)
	@copy /Y "$(ASAN_DLL)" build >nul
endif
endif
endif
