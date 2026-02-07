toolchain := riscvgcc

# Component Makefile
## These include paths would be exported to project level
COMPONENT_ADD_INCLUDEDIRS += .

## not be exported to project level
#COMPONENT_PRIV_INCLUDEDIRS += .

COMPONENT_SRCS += zb_stack_cli.c

COMPONENT_OBJS := $(patsubst %.cpp,%.o, $(filter %.cpp,$(COMPONENT_SRCS))) $(patsubst %.c,%.o, $(filter %.c,$(COMPONENT_SRCS))) $(patsubst %.S,%.o, $(filter %.S,$(COMPONENT_SRCS)))

COMPONENT_SRCDIRS := .

		 
include $(COMPONENT_PATH)/../zigbee_common.mk