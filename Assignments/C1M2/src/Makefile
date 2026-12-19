PLATFORM ?= HOST
.DEFAULT_GOAL := build
include sources.mk
ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /C
endif
CFLAGS := -std=c99 -g -O0 -Wall -Werror
CPPFLAGS := -D$(PLATFORM) $(INCLUDES)
LDFLAGS := -Wl,-Map=c1m2.map
ifeq ($(PLATFORM),MSP432)
CC := arm-none-eabi-gcc
ARM_BINUTILS ?= arm-none-eabi-
PREFIX := $(ARM_BINUTILS)
CFLAGS += -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
interrupts_msp432p401r_gcc.o interrupts_msp432p401r_gcc.asm: CFLAGS += -mgeneral-regs-only
SCRIPT := ../msp432p401r.lds
LDFLAGS += -nostdlib -T $(SCRIPT) -Wl,--build-id=none,-e,Reset_Handler
else
CC := gcc
endif
OBJS := $(SOURCES:.c=.o)
STAMP := .platform-$(PLATFORM)
.PHONY: all build clean compile-all
build all: c1m2.asm
	$(PREFIX)size c1m2.out
compile-all: $(OBJS)

$(STAMP):
ifeq ($(OS),Windows_NT)
	if exist .platform-* del /q .platform-*
else
	rm -f .platform-*
endif
	@echo $(PLATFORM) > $@

%.o: %.c $(STAMP) Makefile sources.mk
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@
%.i: %.c $(STAMP) Makefile sources.mk
	$(CC) $(CPPFLAGS) $(CFLAGS) -E $< -o $@
%.d: %.c $(STAMP)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MM -MP -MF $@ $<
%.asm: %.c $(STAMP) Makefile sources.mk
	$(CC) $(CPPFLAGS) $(CFLAGS) -S $< -o $@
c1m2.out: $(OBJS) $(SCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
ifeq ($(OS)-$(PLATFORM),Windows_NT-HOST)
	copy /y c1m2.out c1m2.exe >nul
endif
c1m2.asm: c1m2.out
	$(PREFIX)objdump -D $< > $@
clean:
ifeq ($(OS),Windows_NT)
	for %%f in (*.i *.d *.asm *.o c1m2.map c1m2.out c1m2.exe .platform-*) do @if exist "%%f" del /q "%%f"
else
	rm -f *.i *.d *.asm *.o c1m2.map c1m2.out c1m2.exe .platform-*
endif
ifneq ($(MAKECMDGOALS),clean)
-include $(wildcard $(OBJS:.o=.d))
endif
