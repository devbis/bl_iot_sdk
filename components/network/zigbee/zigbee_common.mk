CFLAGS   += -DCFG_FREERTOS
CFLAGS   += -DARCH_RISCV

CFLAGS   += -DCFG_ZIGBEE_ENABLE
CPPFLAGS += -DCFG_ZIGBEE_ENABLE

ifeq ($(CONFIG_CHIP_NAME),BL702)
CFLAGS   += -DBL702
CPPFLAGS += -DBL702
endif

ifeq ($(CONFIG_CHIP_NAME),BL606p)
CFLAGS   += -DBL606P
CPPFLAGS += -DBL606P
endif

ifeq ($(CONFIG_CHIP_NAME),BL616)
CFLAGS   += -DBL616
CPPFLAGS += -DBL616
endif

ifeq ($(CONFIG_CHIP_NAME),BL808)
CFLAGS   += -DBL808
CPPFLAGS += -DBL808
endif

ifeq ($(CONFIG_DBG_RUN_ON_FPGA), 1)
CFLAGS   += -DCFG_DBG_RUN_ON_FPGA
endif

ifeq ($(CONFIG_BUILD_ROM_CODE),1)
CFLAGS += -DBUILD_ROM_CODE
endif

ifeq ($(CONFIG_ZIGBEE_PDS),1)
CFLAGS += -DCFG_ZIGBEE_PDS
endif

CPPFLAGS += -DCFG_ZIGBEE_TOUCHLINK
CFLAGS += -DCFG_ZIGBEE_TOUCHLINK

# in gcc include\sys\_types.h, default type of time_t is 64 bit
# because in the version "gcc-arm-none-eabi-7-2018-q2-update-win32\arm-none-eabi\include\sys\_types.h"
# or "riscv64-unknown-elf\include\sys\_types.h", time_t's default type is 64 bit
# add macro _USE_LONG_TIME_T to config time_t as 32bit, not 64 bit 
CFLAGS   += -D_USE_LONG_TIME_T
CPPFLAGS += -D_USE_LONG_TIME_T

CPPFLAGS += -D__COMPACT_DEFAULT_STOCK=
ifeq ($(CONFIG_ZBSTACK_DEBUG), 1)
COMPONENT_ADD_LDFLAGS += -L $(COMPONENT_PATH)/lib -l zbstackexd
else
COMPONENT_ADD_LDFLAGS += -L $(COMPONENT_PATH)/lib -l zbstackex
endif