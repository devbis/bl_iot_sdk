#ifndef _ZB_ERR_H
#define _ZB_ERR_H

enum zbErrCode {
    ZB_SUCC                                     = 0x00000000,

    ZB_ERR_FAIL,
    ZB_ERR_TIMEOUT,
    ZB_ERR_UNSUPPORTED,
    ZB_ERR_NO_MEM,
    ZB_ERR_INVALID_PARAM,
    ZB_ERR_BUSY,
    ZB_ERR_NOT_FOUND,


    ZB_ERR_APS_BASE                             = 0x00001000,
    ZB_ERR_APS_ASDU_TOO_LONG                    = ZB_ERR_APS_BASE + 0xA0,
    ZB_ERR_APS_DEFRAG_DEFERRED                  = ZB_ERR_APS_BASE + 0xA1,
    ZB_ERR_APS_DEFRAG_UNSUPPORTED               = ZB_ERR_APS_BASE + 0xA2,
    ZB_ERR_APS_ILLEGAL_REQUEST                  = ZB_ERR_APS_BASE + 0xA3,
    ZB_ERR_APS_INVALID_BINDING                  = ZB_ERR_APS_BASE + 0xA4,
    ZB_ERR_APS_INVALID_GROUP                    = ZB_ERR_APS_BASE + 0xA5,
    ZB_ERR_APS_INVALID_PARAMETER                = ZB_ERR_APS_BASE + 0xA6,
    ZB_ERR_APS_NO_ACK                           = ZB_ERR_APS_BASE + 0xA7,
    ZB_ERR_APS_NO_BOUND_DEVICE                  = ZB_ERR_APS_BASE + 0xA8,
    ZB_ERR_APS_NO_SHORT_ADDRESS                 = ZB_ERR_APS_BASE + 0xA9,
    ZB_ERR_APS_NOT_SUPPORTED                    = ZB_ERR_APS_BASE + 0xAA,
    ZB_ERR_APS_SECURED_LINK_KEY                 = ZB_ERR_APS_BASE + 0xAB,
    ZB_ERR_APS_SECURED_NWK_KEY                  = ZB_ERR_APS_BASE + 0xAC,
    ZB_ERR_APS_SECURITY_FAIL                    = ZB_ERR_APS_BASE + 0xAD,
    ZB_ERR_APS_TABLE_FULL                       = ZB_ERR_APS_BASE + 0xAE,
    ZB_ERR_APS_UNSECURED                        = ZB_ERR_APS_BASE + 0xAF,
    ZB_ERR_APS_UNSUPPORTED_ATTRIBUTE            = ZB_ERR_APS_BASE + 0xB0,


    ZB_ERR_ZCL_BASE                             = 0x00002000,
    ZB_ERR_ZCL_FAIL                             = ZB_ERR_ZCL_BASE + 0x01,

    ZB_ERR_ZCL_NOT_AUTHORIZED                   = ZB_ERR_ZCL_BASE + 0x7e,
    ZB_ERR_ZCL_MALFORMED_CMD                    = ZB_ERR_ZCL_BASE + 0x80,
    ZB_ERR_ZCL_UNSUP_CLUST_CMD                  = ZB_ERR_ZCL_BASE + 0x81,
    ZB_ERR_ZCL_UNSUP_GENERAL_CMD                = ZB_ERR_ZCL_BASE + 0x82,
    ZB_ERR_ZCL_UNSUP_MANUF_CLUST_CMD            = ZB_ERR_ZCL_BASE + 0x83,
    ZB_ERR_ZCL_UNSUP_MANUF_GEN_CMD              = ZB_ERR_ZCL_BASE + 0x84,
    ZB_ERR_ZCL_INVALID_FIELD                    = ZB_ERR_ZCL_BASE + 0x85,
    ZB_ERR_ZCL_UNSUP_ATTR                       = ZB_ERR_ZCL_BASE + 0x86,
    ZB_ERR_ZCL_INVALID_VALUE                    = ZB_ERR_ZCL_BASE + 0x87,
    ZB_ERR_ZCL_READ_ONLY                        = ZB_ERR_ZCL_BASE + 0x88,
    ZB_ERR_ZCL_INSUFF_SPACE                     = ZB_ERR_ZCL_BASE + 0x89,
    ZB_ERR_ZCL_DUPE_EXISTS                      = ZB_ERR_ZCL_BASE + 0x8a,
    ZB_ERR_ZCL_NOT_FOUND                        = ZB_ERR_ZCL_BASE + 0x8b,
    ZB_ERR_ZCL_UNREPORTABLE_ATTR                = ZB_ERR_ZCL_BASE + 0x8c,
    ZB_ERR_ZCL_INVALID_TYPE                     = ZB_ERR_ZCL_BASE + 0x8d,
    ZB_ERR_ZCL_INVALID_SELECTOR                 = ZB_ERR_ZCL_BASE + 0x8e,
    ZB_ERR_ZCL_WRITE_ONLY                       = ZB_ERR_ZCL_BASE + 0x8f,
    ZB_ERR_ZCL_INCONSISTENT_STARTUP_STATE       = ZB_ERR_ZCL_BASE + 0x90,
    ZB_ERR_ZCL_DEFINED_OUT_OF_BAND              = ZB_ERR_ZCL_BASE + 0x91,

    ZB_ERR_ZCL_HW_FAIL                          = ZB_ERR_ZCL_BASE + 0xc0,
    ZB_ERR_ZCL_SW_FAIL                          = ZB_ERR_ZCL_BASE + 0xc1,
    ZB_ERR_ZCL_CALIB_ERR                        = ZB_ERR_ZCL_BASE + 0xc2,
    ZB_ERR_ZCL_UNSUP_CLUST                      = ZB_ERR_ZCL_BASE + 0xc3,
    ZB_ERR_ZCL_LIMIT_REACHED                    = ZB_ERR_ZCL_BASE + 0xc4,

    ZB_ERR_PSB_BASE                             = 0x00003000,
    ZB_ERR_PSB_NO_ENTRY_FOUND                   = ZB_ERR_PSB_BASE + 0x01,

    ZB_ERR_BDB_BASE                             = 0x00004000,
    ZB_ERR_BDB_IN_PROG                          = ZB_ERR_BDB_BASE + 0x01,
    ZB_ERR_BDB_NODE_ON_NETWORK                  = ZB_ERR_BDB_BASE + 0x02,
    ZB_ERR_BDB_FB_TARGET_FAILURE                = ZB_ERR_BDB_BASE + 0x03,
    ZB_ERR_BDB_FB_INIT_FAILURE                  = ZB_ERR_BDB_BASE + 0x04,
    ZB_ERR_BDB_DEV_BEHAVIOR_NO_MATCH            = ZB_ERR_BDB_BASE + 0x05,
};
typedef enum zbErrCode zbRet_t;

#endif
