#ifndef _ZCL_BASIC_H
#define _ZCL_BASIC_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_ZCL_VERSION                   = 0x0000, // m
    ZCL_ATTR_APPLICATION_VERSION           = 0x0001, // o
    ZCL_ATTR_STACK_VERSION                 = 0x0002, // o
    ZCL_ATTR_HW_VERSION                    = 0x0003, // o
    ZCL_ATTR_MANUFACTURER_NAME             = 0x0004, // o
    ZCL_ATTR_MODE_IDENTIFIER               = 0x0005, // o
    ZCL_ATTR_DATE_CODE                     = 0x0006, // o
    ZCL_ATTR_POWER_SOURCE                  = 0x0007, // m
    ZCL_ATTR_GENERIC_DEVICE_CLASS          = 0x0008, // o
    ZCL_ATTR_GENERIC_DEVICE_TYPE           = 0x0009, // o
    ZCL_ATTR_PRODUCT_CODE                  = 0x000a, // o
    ZCL_ATTR_PRODUCT_URL                   = 0x000b, // o
    //ZCL_ATTR_MANUFACTURER_VERSION_DETAILS  = 0x000c, // o
    //ZCL_ATTR_SERIAL_NUMBER                 = 0x000d, // o
    //ZCL_ATTR_PRODUCT_LABEL                 = 0x000e, // o
    ZCL_ATTR_LOCATION_DESCRIPTION          = 0x0010, // o
    ZCL_ATTR_PHYSICAL_ENVIRONMENT          = 0x0011, // o
    //ZCL_ATTR_DEVICE_ENABLED                = 0x0012, // o
    //ZCL_ATTR_ALARM_MASK                    = 0x0013, // o
    //ZCL_ATTR_DISABLE_LOCAL_CONFIG          = 0x0014, // o
    ZCL_ATTR_SW_BUILD_ID                   = 0x4000, // o
};

// command id
enum {
    ZCL_CMD_BASIC_RESET_TO_FACTORY_DEFAULTS     = 0x00, // c->s, o
}; 

#define MAX_LEN_ZCL_BASIC_ATTR_MANUFACTURE_NAME                 32
#define MAX_LEN_ZCL_BASIC_ATTR_MODEL_IDENTIFIER                 32
#define MAX_LEN_ZCL_BASIC_ATTR_DATE_CODE                        16
#define MAX_LEN_ZCL_BASIC_ATTR_PRODUCT_CODE                     16
#define MAX_LEN_ZCL_BASIC_ATTR_PRODUCT_URL                      50
#define MAX_LEN_ZCL_BASIC_ATTR_MANUFACTURE_VERSION_DETAILS      32
#define MAX_LEN_ZCL_BASIC_ATTR_SERIAL_NUM                       32
#define MAX_LEN_ZCL_BASIC_ATTR_PRODUCT_LABEL                    32
#define MAX_LEN_ZCL_BASIC_ATTR_LOCATION_DESCRIPTION             16
#define MAX_LEN_ZCL_BASIC_ATTR_SW_BUILD_ID                      16

// On receipt of this command, the devices resets all the attributes of all its clusters
// to their factory defaults; Note that networking functionality, bindings, groups, or
// other persisten data are not affected by this command
//zbRet_t zcl_basicSendResetToFactoryDefaults(struct _zclTxParam * apsParam);

#endif //_ZCL_BASIC_H

