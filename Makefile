CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -Iinclude -O2
LDFLAGS := -lm

ifeq ($(OS),Windows_NT)
    EXE := .exe
    RM_RF = if exist $(subst /,\,$(1)) rmdir /s /q $(subst /,\,$(1))
    RM_F = if exist $(subst /,\,$(1)) del /q $(subst /,\,$(1))
    MKDIR_P = if not exist $(subst /,\,$(1)) mkdir $(subst /,\,$(1))
else
    EXE :=
    RM_RF = rm -rf $(1)
    RM_F = rm -f $(1)
    MKDIR_P = mkdir -p $(1)
endif

BUILD_DIR := build
TARGET := convert$(EXE)
TEST_TARGET := test_runner$(EXE)

LIB_SRCS := \
	src/base_converter.c \
	src/unit_converter.c \
	src/cli_io.c \
	src/cli_menus.c \
	src/cli_args.c

APP_SRCS := convert.c $(LIB_SRCS)
APP_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(APP_SRCS))

TEST_LIB_SRCS := src/base_converter.c src/unit_converter.c
TEST_SRCS := \
	tests/test_runner.c \
	tests/test_base.c \
	tests/test_unit.c \
	$(TEST_LIB_SRCS)
TEST_OBJS := $(patsubst %.c,$(BUILD_DIR)/test_%.o,$(TEST_SRCS))

.PHONY: all test clean run

all: $(TARGET)

$(TARGET): $(APP_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@$(call MKDIR_P,$(dir $@))
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: %.c
	@$(call MKDIR_P,$(dir $@))
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	@$(call RM_RF,$(BUILD_DIR))
	@$(call RM_F,$(TARGET))
	@$(call RM_F,$(TEST_TARGET))
