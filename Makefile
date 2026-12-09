PROJ = Main
SRC_DIR = src
INC_DIR = include

ifeq ($(OS),Windows_NT)
    # Native Windows build using MSYS2 UCRT64. Override with: make MSYS2=D:/msys64
    MSYS2 ?= C:/msys64
    PREFIX = $(MSYS2)/ucrt64
    SHELL := $(MSYS2)/usr/bin/sh.exe
    export PATH := $(PREFIX)/bin;$(MSYS2)/usr/bin;$(PATH)

    BUILD = build/windows
    TARGET = $(BUILD)/$(PROJ).exe
    SDL_FLAGS = -I$(PREFIX)/include/SDL2 -Dmain=SDL_main -I$(INC_DIR)/enet/include
    LIBS = -L$(PREFIX)/lib -lmingw32 -lSDL2main -lSDL2_ttf -lSDL2 $(INC_DIR)/enet/enet64.lib -lws2_32 -lwinmm -static-libgcc -static-libstdc++
    DLLS = $(BUILD)/SDL2.dll $(BUILD)/libwinpthread-1.dll $(BUILD)/SDL2_ttf.dll
else
    BUILD = build/linux
    TARGET = $(BUILD)/$(PROJ)
    SDL_FLAGS = $(shell sdl2-config --cflags)
    LIBS = $(shell sdl2-config --libs) -lSDL2_ttf
endif


rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
SRCS = $(call rwildcard,$(SRC_DIR),*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD)/%.o)
FLAGS = -I$(INC_DIR) $(SDL_FLAGS) -g -MMD -MP -std=c++20

.PHONY: run build clean

run: build
	./$(TARGET)

build: $(TARGET) $(DLLS)

$(TARGET): $(OBJS)
	g++ $^ -o $@ $(LIBS)

$(DLLS): $(BUILD)/%.dll: %.dll
	@mkdir -p $(@D)
	cp $< $@

$(BUILD)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	g++ $(FLAGS) -c $< -o $@

$(BUILD)/%.dll: $(PREFIX)/bin/%.dll
	@mkdir -p $(BUILD)
	cp $< $@

clean:
	rm -rf build

-include $(OBJS:.o=.d)
