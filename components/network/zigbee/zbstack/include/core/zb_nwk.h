#ifndef _ZB_NWK_H
#define _ZB_NWK_H

#include "zb_common.h"


// NWK Layer Status Values, from core spec
enum {
    ZB_NWK_SUCC                   = 0x00,
    ZB_NWK_INVALID_PARAMETER      = 0xc1,
    ZB_NWK_INVALID_REQUEST        = 0xc2,
    ZB_NWK_NOT_PERMITTED          = 0xc3,
    ZB_NWK_STARTUP_FAILURE        = 0xc4,
    ZB_NWK_ALREADY_PRESENT        = 0xc5,
    ZB_NWK_SYNC_FAILURE           = 0xc6,
    ZB_NWK_NEIGHBOR_TABLE_FULL    = 0xc7,
    ZB_NWK_UNKNOWN_DEVICE         = 0xc8,
    ZB_NWK_UNSUPPORTED_ATTRIBUTE  = 0xc9,
    ZB_NWK_NO_NETWORKS            = 0xca,
    ZB_NWK_MAX_FRM_CNTR           = 0xcc,
    ZB_NWK_NO_KEY                 = 0xcd,
    ZB_NWK_Bad_Ccm_Output         = 0xce,
    ZB_NWK_ROUTE_DISCOVERY_FAILED = 0xd0,
    ZB_NWK_ROUTE_ERROR            = 0xd1,
    ZB_NWK_BTT_TABLE_FULL         = 0xd2,
    ZB_NWK_FRAME_NOT_BUFFERED     = 0xd3,
};

//this API is for device to leave network.Parameter deviceIeeeAddr[] shall only be set to all 0 
//or ieee address of itself or ieee address of its child.
zbRet_t zb_nlmeLeave(uint8_t deviceIeeeAddr[8], bool removeChildren, bool rejoin);

void zb_dumpRouteDiscoveryTable(void);
void zb_dumpRoutingeTable(void);
void zb_dumpNeighborTable(void);
void zb_dumpAddressMap(void);
void zb_dumpBroadcastTable(void);
void zb_dumpChildTable(void);
void zb_dumpNWKNIB(void);

#endif
