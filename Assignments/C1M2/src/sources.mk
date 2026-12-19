SOURCES := main.c memory.c
INCLUDES := -I../include/common
ifeq ($(PLATFORM),MSP432)
SOURCES += startup_msp432p401r_gcc.c system_msp432p401r.c interrupts_msp432p401r_gcc.c
INCLUDES += -I../include/CMSIS -I../include/msp432
else ifneq ($(PLATFORM),HOST)
$(error PLATFORM must be HOST or MSP432)
endif
