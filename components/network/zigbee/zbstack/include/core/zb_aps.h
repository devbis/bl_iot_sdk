#ifndef _ZB_APS_H
#define _ZB_APS_H

/**************************************************************
* APS (Application Support Sub-Layer)

* Provides an interface between the network layer(NWK) and the application
* layer(APL) through a general set of services that are used by both the ZDO and
* the manufacturer-defined application objects.

* The services are provided by two entities: APSDE && APSME

**************************************************************/

#include "zb_common.h"


// APS Sub-layer Status Values, from core spec
enum {
    ZB_APS_SUCC                  = 0x00,
    ZB_APS_ASDU_TOO_LONG         = 0xA0,
    ZB_APS_DEFRAG_DEFERRED       = 0xA1,
    ZB_APS_DEFRAG_UNSUPPORTED    = 0xA2,
    ZB_APS_ILLEGAL_REQUEST       = 0xA3,
    ZB_APS_INVALID_BINDING       = 0xA4,
    ZB_APS_INVALID_GROUP         = 0xA5,
    ZB_APS_INVALID_PARAMETER     = 0xA6,
    ZB_APS_NO_ACK                = 0xA7,
    ZB_APS_NO_BOUND_DEVICE       = 0xA8,
    ZB_APS_NO_SHORT_ADDRESS      = 0xA9,
    ZB_APS_NOT_SUPPORTED         = 0xAA,
    ZB_APS_SECURED_LINK_KEY      = 0xAB,
    ZB_APS_SECURED_NWK_KEY       = 0xAC,
    ZB_APS_SECURITY_FAIL         = 0xAD,
    ZB_APS_TABLE_FULL            = 0xAE,
    ZB_APS_UNSECURED             = 0xAF,
    ZB_APS_UNSUPPORTED_ATTRIBUTE = 0xB0,
};

enum {
    ZB_APS_ADDR_MODE_INDIRECT = 0x00,     // DstAddress and DstEndpoint not present
    ZB_APS_ADDR_MODE_GROUP    = 0x01,     // 16-bit group address present, DstEndpoint not present
    ZB_APS_ADDR_MODE_SHORT    = 0x02,     // 16-bit DstAddress and DstEndpoint present
    ZB_APS_ADDR_MODE_IEEE     = 0x03,     // 64-bit DstAddress and DstEndpoint present
};

enum {
    ZB_APS_TX_OPTIONS_SEC_EN_TRANS   = 0x01,
    ZB_APS_TX_OPTIONS_USE_NWK_KEY    = 0x02,
    ZB_APS_TX_OPTIONS_ACK_TRANS      = 0x04,
    ZB_APS_TX_OPTIONS_FRAG_PERMIT    = 0x08,
    ZB_APS_TX_OPTIONS_EXT_NONCE      = 0x10,
};
/**************************************************************
* APSME (Application support sub-layer management entity) \

* APSME Shall provide a management service to allow an (user) application to 
* interact with the (local) stack;

* Provide services to application objects, include as:
*   * Binding management services
*   * AIB(APS information base) management
*   * Security services;
*   * Group Management services;
**************************************************************/
zbRet_t zb_apsmeAddGrpReq(uint16_t groupAddress, uint8_t endpoint);
zbRet_t zb_apsmeRmGrpReq(uint16_t groupAddress, uint8_t endpoint);
zbRet_t zb_apsmeRmAllGrpReq(uint8_t endpoint);
zbRet_t zb_apsmeBindReq(uint8_t   srcEp,
                         uint16_t  clusterId,
                         uint8_t dstAddrMode,
                         union _zbAddr *dstAddr,
                         uint8_t dstBindEp);
zbRet_t zb_apsmeUnbindReq(uint8_t  srcEp,
                          uint16_t clustId,
                          uint8_t  dstAddrMode,
                          uint8_t  dstAddr[8],
                          uint8_t  dstEp);

//zbRet_t zb_apsdeDataReq(uint8_t * dataReq);
//zbRet_t zb_getApsDataMaxPyldLen(uint8_t deliveryMode, union _zbAddr dstAddr, uint16_t flags);

#endif
