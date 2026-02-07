#ifndef _ZB_PSB_H
#define _ZB_PSB_H

#include <stdint.h>
#include <string.h>
#include "zb_err.h"

enum _zbPsbId {
    ZB_PSB_NWK_ADDR = 0,                    // read only,  length(byte) = 2
    ZB_PSB_PANID,                           // read only,  length(byte) = 2
    ZB_PSB_CHANNEL,                         // read only,  length(byte) = 1
    ZB_PSB_MAC_CAPABILITIES,                // read only,  length(byte) = 1
    ZB_PSB_FLAGS,                           // read only,  length(byte) = 1, 
                                            //             bit0: PAN coordinator
                                            //             bit1: Permit Join
                                            //             bit2: Authenticated
                                            //             bit3: Authenticated valid
                                            //             bit4-7: depth

    ZB_PSB_ACTIVE_NWK_SEQ_NUM,              // read only,  length(byte) = 1
    ZB_PSB_NKW_UPDATE_ID,                   // read only,  length(byte) = 1
    ZB_PSB_EPID,                            // read only,  length(byte) = 8
    ZB_PSB_NWK_FRAME_COUNTER,               // read only,  length(byte) = 4
    ZB_PSB_ZED_PARENT_INFO,                 // read only,  length(byte) = 11, 8(ext addr) + 2 (short addr) + 1 (mac Capabilities)

    //ZB_PSB_SAS_TC_MASTER_KEY,             // read/write,  length(byte) = 16
    ZB_PSB_SAS_NWK_KEY,                     // read/write,  length(byte) = 16
    ZB_PSB_SAS_PRECONFIG_LINK_KEY,          // read/write,  length(byte) = 16
    ZB_PSB_SAS_EPID,                        // read/write,  length(byte) = 8
    ZB_PSB_SAS_TC_ADDR,                     // read/write,  length(byte) = 8
    ZB_PSB_SAS_CHANNEL_MASK,                // read/write,  length(byte) = 4
    ZB_PSB_SAS_PANID,                       // read/write,  length(byte) = 2
    ZB_PSB_SAS_SHORT_ADDR,                  // read/write,  length(byte) = 2
    ZB_PSB_SAS_NWK_MGR_ADDR,                // read/write,  length(byte) = 2
    ZB_PSB_SAS_STARTUP_CTRL,                // read/write,  length(byte) = 1
    ZB_PSB_SAS_USE_INSECURE_JOIN,           // read/write,  length(byte) = 1
    ZB_PSB_SAS_NWK_KEY_SEQ_NUM,             // read/write,  length(byte) = 1
    ZB_PSB_SAS_NWK_KEY_TYPE,                // read/write,  length(byte) = 1
    ZB_PSB_SAS_TIME_BETWEEN_SCAN,           // read/write,  length(byte) = 2
    ZB_PSB_SAS_REJOIN_INTERVAL,             // read/write,  length(byte) = 2
    ZB_PSB_SAS_MAX_REJOIN_INTERVAL,         // read/write,  length(byte) = 2
    ZB_PSB_SAS_SCAN_ATTEMPTS,               // read/write,  length(byte) = 1
    ZB_PSB_SAS_PARENT_RETRY_THRESHOLD,      // read/write,  length(byte) = 1
    ZB_PSB_SAS_INDIRECT_POLL_RATE,          // read/write,  length(byte) = 2
    ZB_PSB_SAS_IS_CONCENTRATOR,             // read/write,  length(byte) = 1
    ZB_PSB_SAS_CONCENTRATOR_RADIUS,         // read/write,  length(byte) = 1
    ZB_PSB_SAS_CONCENTRATOR_DISCOVERY_TIME, // read/write,  length(byte) = 1
    //ZB_PSB_SAS_TRANSMIT_PWR,              // read/write,  length(byte) = 1
    ZB_PSB_SAS_OPTIONS,                     // read/write,  length(byte) = 1
                                            //             bit0: always announce after reboot
    ZB_PSB_SAS_CHANNEL,                     // read/write,  length(byte) = 1
    ZB_PSB_SAS_NWK_UPDATE_ID,               // read/write,  length(byte) = 1

    ZB_PSB_APS_FRAME_CONTER,                // read only,  length(byte) = 4
};

#pragma pack(push, 1)
struct _zbPsbZedInfo
{
    uint8_t  extAddr[8];
    uint16_t shortAddr;
    uint8_t  relationship; // fixed to "child"
    uint8_t  macCapabilities;
    uint8_t  rsvd;
    uint8_t  config;
    uint8_t  timeout;
};

struct _zbPsbBindingTblEntry
{
    uint8_t  addr[8]; // if addrMode == 1, addr[0-3] contains group address
    uint8_t  ep;
    uint8_t  addrMode; // 1: group address; 3: extended address
};

struct _zbAppSecurityMaterialEntry
{
    uint8_t  addr[8];
    uint8_t  flags;
    uint8_t  global;    // 0: unique; 1: global
    uint8_t  keyType;   // 2: application link key; 4: trust center link key
    uint8_t  rvsd[5];
    uint8_t  key[16];
};

struct _zbPsbZclReportCfgEntry
{
    uint8_t  targetExtAddr[8];
    uint16_t targetShortAddr;
    uint8_t  targetEp;
    uint16_t attrId;
    uint16_t manufId;
    uint16_t minInterval;
    uint16_t maxInterval;
    uint8_t  options; // bit7: if set to 1, it is a manufacturer-specific attribute and manufId field is valid
    uint8_t  sizeOfReportChange;
    uint8_t  rsvd;
    uint8_t  reportChange[0];
};
#pragma pack(pop)

zbRet_t zb_psb_get(enum _zbPsbId id, uint8_t * data);
zbRet_t zb_psb_set(enum _zbPsbId id, uint8_t * data);

zbRet_t zb_psb_getNwkKey(uint8_t keySeqNum, uint8_t * data); // active or shadow network key

zbRet_t zb_psb_getZedInfoCount(uint8_t * count);
zbRet_t zb_psb_getZedInfo(uint8_t * count, struct _zbPsbZedInfo * data);
//zbRet_t zb_psb_getZedInfoByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t * count, struct _zbPsbZedInfo * data);

zbRet_t zb_psb_getBindingTableCount(uint8_t ep, uint16_t clustId, uint8_t * count);
zbRet_t zb_psb_getBindingTable(uint8_t ep, uint16_t clustId, uint8_t * count, struct _zbPsbBindingTblEntry * data);
//zbRet_t zb_psb_getBindingTable(uint8_t startIndex, uint8_t maxCount, uint8_t ep, uint16_t clustId, uint8_t * count, struct _zbPsbBindingTblEntry * data);

//zbRet_t zb_psb_getGroupTableCount(uint8_t ep, uint8_t * count);
//zbRet_t zb_psb_getGroupTable(uint8_t ep, uint8_t * count, uint16_t * groupID);
//zbRet_t zb_psb_getGroupTableByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t ep, uint8_t * count, uint16_t * groupID);

// the format of sceneTblEntry is:
//   name[], A string with up to 15 characters and a leading length byte
//   transitionTime, fixed to 2 byte
//   fields, A variable length set of attribute values for diverse clusters
//   transitionTime100ms, fixed to 1 byte
//   name[],
//   transitionTime,
//   fields,
//   transitionTime100ms,
//   ...
//   (repeated for 'count' times)
//zbRet_t zb_psb_getSceneTableCount(uint8_t ep, uint16_t groupId, uint8_t sceneId, uint8_t * count);
//zbRet_t zb_psb_getSceneTable(uint8_t ep, uint16_t groupId, uint8_t sceneId, uint8_t * count, uint8_t * sceneTblEntry);
//zbRet_t zb_psb_getSceneTableByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t ep, uint16_t groupId, uint8_t sceneId, uint8_t * count, uint8_t * sceneTblEntry);

//  TC Link Key Operations
//zbRet_t zb_psb_getAppSecurityMaterialCount(uint8_t * count);
//zbRet_t zb_psb_getAppSecurityMaterial(uint8_t * count, struct _zbAppSecurityMaterialEntry * data);
//zbRet_t zb_psb_addAppSecurityMaterial(struct _zbAppSecurityMaterialEntry *data);
//zbRet_t zb_psb_delAppSecurityMaterial(uint8_t *mac);

// the format of GP Proxy table entry is same as over-the-air format
//zbRet_t zb_psb_getGPProxyTableCount(uint8_t * count);
//zbRet_t zb_psb_getGPProxyTable(uint8_t * count, uint8_t * data);
//zbRet_t zb_psb_getGPProxyTableByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t * count, uint8_t * data);

// the format of GP Sink table entry is same as over-the-air format
//zbRet_t zb_psb_getGPSinkTableCount(uint8_t * count);
//zbRet_t zb_psb_getGPSinkTable(uint8_t * count, uint8_t * data);
//zbRet_t zb_psb_getGPSinkTableByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t * count, uint8_t * data);

// the GP Translation table entry is in an extended format with additional information
//zbRet_t zb_psb_getGPTransTableCount(uint8_t * count);
//zbRet_t zb_psb_getGPTransTable(uint8_t * count, uint8_t * data);
//zbRet_t zb_psb_getGPTransTableByIndex(uint8_t startIndex, uint8_t maxCount, uint8_t * count, uint8_t * data);

//zbRet_t zb_psb_getZclAttr(uint8_t ep, uint16_t clustId, uint16_t attrId, uint8_t * data);
//zbRet_t zb_psb_getManufZclAttr(uint8_t ep, uint16_t clustId, uint16_t attrId, uint8_t * data);
//zbRet_t zb_psb_getZclAttrRaw(uint8_t ep, uint16_t clustId, uint8_t * data);

//zbRet_t zb_psb_getZclReportCfgCount(uint8_t ep, uint16_t clustId, uint8_t * count);
//zbRet_t zb_psb_getZclReportCfg(uint8_t ep, uint16_t clustId, uint8_t * count, struct _zbPsbZclReportCfgEntry * data);

#endif
