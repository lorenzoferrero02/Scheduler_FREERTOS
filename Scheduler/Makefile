# The directory that contains FreeRTOS source code
FREERTOS_ROOT   := ../../../FreeRTOS/FreeRTOS

PROJECT_ROOT := .
SRC_DIR      := $(PROJECT_ROOT)/src
INC_DIR      := $(PROJECT_ROOT)/include
OUTPUT_DIR   := $(SRC_DIR)/Output

# Path relativo per FreeRTOS 
KERNEL_DIR      := $(FREERTOS_ROOT)/Source
KERNEL_PORT_DIR := $(KERNEL_DIR)/portable/GCC/ARM_CM3

# Output files
DEMO_NAME := demo
ELF       := $(OUTPUT_DIR)/$(DEMO_NAME).elf
MAP       := $(OUTPUT_DIR)/$(DEMO_NAME).map

# ------------------------------------------------
# TOOLCHAIN & ARCHITECTURE
# ------------------------------------------------
CC   := arm-none-eabi-gcc
LD   := arm-none-eabi-gcc
SIZE := arm-none-eabi-size

MACHINE := mps2-an385 
CPU     := cortex-m3

# ------------------------------------------------
# INCLUDES & VPATH
# ------------------------------------------------
INCLUDE_DIRS := -I$(KERNEL_DIR)/include \
                -I$(KERNEL_PORT_DIR) \
                -I$(INC_DIR)


VPATH += $(KERNEL_DIR) \
         $(KERNEL_PORT_DIR) \
         $(KERNEL_DIR)/portable/MemMang \
         $(SRC_DIR) \
		 $(SRC_DIR)/Test

# ------------------------------------------------
# COMPILER FLAGS
# ------------------------------------------------
CFLAGS := $(INCLUDE_DIRS)
CFLAGS += -ffreestanding -mcpu=$(CPU) -mthumb
CFLAGS += -Wall -Wextra -Wshadow -g3 -Os
CFLAGS += -ffunction-sections -fdata-sections
# To test
TEST_MODE ?= 0              
CFLAGS += -DTEST_MODE=$(TEST_MODE)  



# ------------------------------------------------
# LINKER FLAGS
# ------------------------------------------------
LDFLAGS := -T $(SRC_DIR)/mps2_m3.ld
LDFLAGS += -nostartfiles -specs=nano.specs -specs=nosys.specs
LDFLAGS += -Xlinker -Map=$(MAP) -Xlinker --gc-sections
LDFLAGS += -mcpu=$(CPU) -mthumb

# ------------------------------------------------
# SOURCE FILES
# ------------------------------------------------
SOURCE_FILES += $(KERNEL_DIR)/list.c
SOURCE_FILES += $(KERNEL_DIR)/tasks.c
SOURCE_FILES += $(KERNEL_DIR)/timers.c
SOURCE_FILES += $(KERNEL_DIR)/queue.c 
SOURCE_FILES += $(KERNEL_DIR)/event_groups.c
SOURCE_FILES += $(KERNEL_DIR)/portable/MemMang/heap_4.c
SOURCE_FILES += $(KERNEL_DIR)/portable/GCC/ARM_CM3/port.c

# Sorgenti Progetto (in src/)
SOURCE_FILES += $(SRC_DIR)/main.c
SOURCE_FILES += $(SRC_DIR)/scheduler.c
SOURCE_FILES += $(SRC_DIR)/trace_module.c
SOURCE_FILES += $(SRC_DIR)/uart.c
SOURCE_FILES += $(SRC_DIR)/developer.c
SOURCE_FILES += $(SRC_DIR)/error_handler.c
SOURCE_FILES += $(SRC_DIR)/startup.c

# --- Test sources ---
TEST_SOURCES += $(SRC_DIR)/Test/test_suites.c
TEST_SOURCES += $(SRC_DIR)/Test/test_runner.c
TEST_SOURCES += $(SRC_DIR)/Test/test_report.c
TEST_SOURCES += $(SRC_DIR)/Test/main_test.c

# Include only if TEST_MODE=1
ifeq ($(TEST_MODE),1)
SOURCE_FILES += $(TEST_SOURCES)
endif


# ------------------------------------------------
# BUILD RULES
# ------------------------------------------------
OBJS        := $(SOURCE_FILES:%.c=%.o)
OBJS_NOPATH := $(notdir $(OBJS))
OBJS_OUTPUT := $(OBJS_NOPATH:%.o=$(OUTPUT_DIR)/%.o)

all: $(ELF)

$(ELF): $(OBJS_OUTPUT) $(SRC_DIR)/mps2_m3.ld Makefile
	@echo "\n--- Final Linking ---"
	$(LD) $(LDFLAGS) $(OBJS_OUTPUT) -o $(ELF)
	@echo "\n--- Size ---"
	$(SIZE) $(ELF)

$(OUTPUT_DIR)/%.o : %.c Makefile | $(OUTPUT_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

$(OUTPUT_DIR):
	mkdir -p $(OUTPUT_DIR)

clean:
	rm -rf $(OUTPUT_DIR)

test:
	$(MAKE) clean
	$(MAKE) TEST_MODE=1


# ------------------------------------------------
# EMULATION & DEBUG
# ------------------------------------------------
QEMU_FLAGS_DBG = -s -S 

qemu_start:
	qemu-system-arm -machine $(MACHINE) -cpu $(CPU) -kernel $(ELF) -monitor none -nographic -serial stdio

qemu_debug:
	qemu-system-arm -machine $(MACHINE) -cpu $(CPU) -kernel $(ELF) -monitor none -nographic -serial stdio $(QEMU_FLAGS_DBG)

gdb_start:
	gdb-multiarch $(ELF)