# Compiler
CC = clang

# Flags & Configuration
INCLUDE_FLAGS = -Ishared/include -Ilvm/include
C_STANDARD = -std=gnu23
WARN_FLAGS = -Wall -Wextra -Werror -Wundef \
	-Wpedantic -Wstrict-prototypes \
	-Wconversion -Wsign-conversion \
	-Wsign-compare -Wshift-negative-value \
	-Wshift-count-negative -Wshift-count-overflow

COMPILE_FLAGS = $(C_STANDARD) $(INCLUDE_FLAGS) $(WARN_FLAGS)

# Paths
SHARED_SRC_PATH = shared/src
SHARED_OBJ_PATH = shared/obj

SOURCES := $(wildcard $(SHARED_SRC_PATH)/*.c)
OBJECTS := $(SOURCES:$(SHARED_SRC_PATH)/%.c=$(SHARED_OBJ_PATH)/%.o)

# Compile Sources
all: $(OBJECTS)

$(SHARED_OBJ_PATH)/%.o: $(SHARED_SRC_PATH)/%.c
	@mkdir -p $(SHARED_OBJ_PATH)
	$(CC) $(COMPILE_FLAGS) -c $< -o $@
	@echo "Succesfully Compiled Sources"


clean:
	rm -rf $(SHARED_OBJ_PATH)