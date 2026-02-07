#ifndef _ZB_ZDP_H
#define _ZB_ZDP_H

/**************************************************************
* ZDP (Zigbee Device Profile, Profile ID is 0x0000 as ZDO)

* The ZigBee Device Profile operates like any ZigBee profile by defining clusters.
* Here, clusters/cluster ID is defined in different ZDP commands, such as:
* NWK_addr_req , cluster ID is 0x0000, Bind_req, cluster ID is 0x0021
* Unlike application specific profiles(such as ZHA), the clusters within the ZDP
* define capabilities supported in all ZigBee devices.

* ZDP supports as below:
*   * Device and Service Discovery
*   * End Device Bind 
*   * Bind and unbind
*   * Binding Table management

* All ZDP commands shall be transmitted via the APS data service(APS frame 
* control -> frame type is 'data')
* The EP is used as 0x00 in all the ZDP commands;

**************************************************************/

#include "zb_common.h"
#include "zcl_common.h"

// ZDP Enumeration, from core spec
enum {
    ZB_ZDP_SUCC                      = 0x00,
    ZB_ZDP_INV_REQUEST_TYPE          = 0x80,
    ZB_ZDP_DEVICE_NOT_FOUND          = 0x81,
    ZB_ZDP_INVALID_EP                = 0x82,
    ZB_ZDP_NOT_ACTIVE                = 0x83,
    ZB_ZDP_NOT_SUPPORTED             = 0x84,
    ZB_ZDP_TIMEOUT                   = 0x85,
    ZB_ZDP_NO_MATCH                  = 0x86,
    ZB_ZDP_NO_ENTRY                  = 0x88,
    ZB_ZDP_NO_DESCRIPTOR             = 0x89,
    ZB_ZDP_INSUFFICIENT_SPACE        = 0x8a,
    ZB_ZDP_NOT_PERMITTED             = 0x8b,
    ZB_ZDP_TABLE_FULL                = 0x8c,
    ZB_ZDP_NOT_AUTHORIZED            = 0x8d,
    ZB_ZDP_DEVICE_BINDING_TABLE_FULL = 0x8e,
};

// ZDP Server Clusters
enum {
//Device and Service Discovery Server Service Clusters ID
    ZDP_CLUST_NWK_ADDR_RSP                       = 0x8000,
    ZDP_CLUST_IEEE_ADDR_RSP                      = 0x8001,
    ZDP_CLUST_NODE_DESC_RSP                      = 0x8002,
    ZDP_CLUST_POWER_DESC_RSP                     = 0x8003,
    ZDP_CLUST_SIMPLE_DESC_RSP                    = 0x8004,
    ZDP_CLUST_ACTIVE_EP_RSP                      = 0x8005,
    ZDP_CLUST_MATCH_DESC_RSP                     = 0x8006,
    ZDP_CLUST_COMPLEX_DESC_RSP                   = 0x8010,
    ZDP_CLUST_USER_DESC_RSP                      = 0x8011,
    ZDP_CLUST_DISCOVERY_CACHE_RSP                = 0x8012,
    ZDP_CLUST_USER_DESC_CONF                     = 0x8014,
    ZDP_CLUST_SYS_SERVER_DISCOVERY_RSP           = 0x8015,
    ZDP_CLUST_DISCOVERY_STORE_RSP                = 0x8016,
    ZDP_CLUST_NODE_DESC_STORE_RSP                = 0x8017,
    ZDP_CLUST_POWER_DESC_STORE_RSP               = 0x8018,
    ZDP_CLUST_ACTIVE_EP_STORE_RSP                = 0x8019,
    ZDP_CLUST_SIMPLE_DESC_STORE_RSP              = 0x801a,
    ZDP_CLUST_REMOVE_NODE_CACHE_RSP              = 0x801b,
    ZDP_CLUST_FIND_NODE_CACHE_RSP                = 0x801c,
    ZDP_CLUST_EXTENDED_SIMPLE_DESC_RSP           = 0x801d,
    ZDP_CLUST_EXTENDED_ACTIVE_EP_RSP             = 0x801e,
    ZDP_CLUST_PARENT_ANNCE_RSP                   = 0x801f,

// End Device Bind, Bind Server Service Cluster ID
    ZDP_CLUST_END_DEVICE_BIND_RSP                = 0x8020,
    ZDP_CLUST_BIND_RSP                           = 0x8021,
    ZDP_CLUST_UNBIND_RSP                         = 0x8022,
    ZDP_CLUST_BIND_REGISTER_RSP                  = 0x8023,
    ZDP_CLUST_REPLACE_DEVICE_RSP                 = 0x8024,
    ZDP_CLUST_STORE_BKUP_BIND_ENTRY_RSP          = 0x8025,
    ZDP_CLUST_REMOVE_BKUP_BIND_ENTRY_RSP         = 0x8026,
    ZDP_CLUST_BACKUP_BIND_TABLE_RSP              = 0x8027,
    ZDP_CLUST_RECOVER_BIND_TABLE_RSP             = 0x8028,
    ZDP_CLUST_BACKUP_SOURCE_BIND_RSP             = 0x8029,
    ZDP_CLUST_RECOVER_SOURCE_BIND_RSP            = 0x802a,

// Network Management Server Service Cluster ID
    ZDP_CLUST_MGMT_NWK_DISC_RSP                  = 0x8030,
    ZDP_CLUST_MGMT_LQI_RSP                       = 0x8031,
    ZDP_CLUST_MGMT_RTG_RSP                       = 0x8032,
    ZDP_CLUST_MGMT_BIND_RSP                      = 0x8033,
    ZDP_CLUST_MGMT_LEAVE_RSP                     = 0x8034,
    ZDP_CLUST_MGMT_DIRECT_JOIN_RSP               = 0x8035,
    ZDP_CLUST_MGMT_PERMIT_JOINING_RSP            = 0x8036,
    ZDP_CLUST_MGMT_CACHE_RSP                     = 0x8037,
    ZDP_CLUST_MGMT_NWK_UPDATE_NOTIFY             = 0x8038
};
	
enum {
    MULTICAST_BINDING   = 0x01,
    UNICAST_BINDING     = 0x03
};

enum {
    SINGLE_DEVICE_RESPONSE     = 0x00,
    EXTENDED_DEVICE_RESPONSE   = 0x01
};


#pragma pack(push, 1)
struct _zdpNwkAddrResp
{
    uint8_t   status;                   // ZB_ZDP_SUCC, ZB_ZDP_INV_REQUEST_TYPE, ZB_ZDP_DEVICE_NOT_FOUND
    uint8_t   ieeeAddrRemoteDev[8];
    uint16_t  nwkAddrRemoteDev;
    uint8_t   numAssocDev;              // Reqest Type should be extended response
    uint8_t   startIndex;
    uint16_t  *nwkAddrAssocDevList;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpIeeeAddrResp
{
    uint8_t   status;
    uint8_t   ieeeAddrRemoteDev[8];
    uint16_t  nwkAddrRemoteDev;
    uint8_t   numAssocDev;              // Reqest Type should be extended response
    uint8_t   startIndex;
    uint16_t  *nwkAddrAssocDevList;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpNodeDescResp
{
    uint8_t   status;
    uint16_t  nwkAddrOfInterest;

    // Bitmask 104 bits in total, see 2.3.2.3 Node Descriptor
    // Logical Type :                                 [0:2]
    // Complex Descriptor Available :        [3]
    // User Descriptor Available :              [4]
    // Reserved :                                      [5:7]
    // APS Flags :                                     [8:10]
    // Frequency Band :                            [11:15]
    // MAC capability flags :                      [16:23]
    // Manufacturer Code :                       [24:39]
    // Maximum buffer size :                     [40:47]
    // Maximum incoming transfer size :   [48:63]
    // Server mask :                                 [64:79]
    // Maximum outgoing transfer size :    [80:95]
    // Descriptor Capability Flags :            [96:103]
    uint8_t   nodeDescriptor[13]; 
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpPowerDescResp
{
    uint8_t   status;
    uint8_t   nwkAddrOfInterest;

    // Bitmask 16 bits in total, see 2.3.2.4 Node Power
    // Current Power Mode :                     [0:3]
    // Available Power Sources :               [4:7]
    // Current Power Source :                   [8:11]
    // Current Power Source Level :          [12:15]
    uint8_t   powerDescriptor[2];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpSimpleDescResp
{
    uint8_t   status;
    uint16_t  nwkAddrOfInterest;
    uint8_t   length;

    // Bitmask 48 bits in total for the next 6 bytes, see 2.3.2.5 Simple Descriptor
    // ONLY available when status is success
    // Endpoint :                                       [0:7]
    // Application profile identifier :            [8:15]
    // Application device identifier :            [16:31]
    // Application device version :              [32:35]
    // Reserved :                                       [36:39]
    uint8_t   endpoint;
    uint16_t  profileId;
    uint16_t  devId;
    uint8_t   devVer;

    uint8_t   inputClustCount;
    uint16_t  *inputClustList;
    uint8_t   outputClustCount;
    uint16_t  *outputClustList;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMatchDescResp
{
    uint8_t   status;
    uint16_t  nwkAddrOfInterest;
    uint8_t   matchLength;
    uint8_t   *matchList;   
};
#pragma pack(pop)


#pragma pack(push, 1)
struct _zdpActiveEpResp
{
    uint8_t   status;
    uint16_t  nwkAddrOfInterest;
    uint8_t   activeEPCount;
    uint8_t   *activeEPList;
};
#pragma pack(pop)


struct _zdpBindResp
{
    uint8_t   status;
};

struct _zdpUnbindResp
{
    uint8_t   status;
};

#pragma pack(push, 1)
struct _neighborTableListRecord
{
    uint8_t   extendedPANID[8];
    uint8_t   extendedAddress[8];
    uint16_t  networkAddress;
    // Bitmask 8 bits for maskUnion1
    // Device Type :           [0-1]
    // RxOnWhenIdle :       [2-3]
    // Relationship :           [4-6]
    // Reserved :               [7]
    uint8_t   maskUnion1;

    // Bitmask 8 bits for maskUnion2
    // Permit joining :           [0-1]
    // Reserved :                 [2-7]
    uint8_t   maskUnion2;

    uint8_t   depth;
    uint8_t   lqi;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _routingTableListRecord
{
    uint16_t dstAddr;
    // Bitmask 8 bits for maskUnion1
    // status :                          [0-2] 
    // memory Constrained:     [3]
    // Many-To-One :              [4]
    // Route Reord requiered :  [5]
    // Reserved:                       [6-7]
    uint8_t   maskUnion1;
    uint16_t nextHopAddr;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMgmtLQIResp
{
    uint8_t   status;
    uint8_t   neighborTableEntries;
    uint8_t   startIndex;
    uint8_t   neighborTableListCount; // valid range from 0x00-0x02
    // Bitmask for NeighborTableList Record Format
    struct    _neighborTableListRecord *neighborTableList;  
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMgmtRtgResp
{
    uint8_t   status;
    uint8_t   routingTableEntries;
    uint8_t   startIndex;    
    uint8_t   routingTableListCount;
    struct    _routingTableListRecord *routingTableList;  

};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMgmtLeaveResp
{
    uint8_t status;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMgmtNwkUpdateNotify
{
    uint8_t status;
    uint32_t scannedChannels;
    uint16_t totalTransmissions;    
    uint16_t  transFailures;
    uint8_t scannedChannelsListCnt;
    uint8_t *energyVals;  
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _bindingTableListRecord
{
    uint8_t   srcAddr[8];
    uint8_t   srcEndpoint;
    uint16_t  clusterId;
    uint8_t   dstAddrMode;
    uint8_t   dstAddr[8];
    uint8_t   dstEp;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpMgmtBindResp
{
    uint8_t   status;
    uint8_t   bindingTableEntries;
    uint8_t   startIndex;
    uint8_t   bindingTableListCount;
    struct    _bindingTableListRecord *bindingTableList;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct _zdpSysServerDiscoveryResp
{
    uint8_t   status;
    // Bitmask 16 bits in total, see 2.3.2.3.10 Server Mask Filed
    // Primary Trust Center :              [0]
    // Backup Trust Center :               [1]
    // Primary Binding Table Cache :   [2]
    // Backup Binding Table Cache :    [3]
    // Primary Discovery Cache :         [4]
    // Backup Discovery Cache :         [5]
    // Network Manager :                    [6]
    // Reserved :                                [7:8]
    // Stack Compliance Revision :      [9-15]
    uint16_t  serverMask; 
};
#pragma pack(pop)

union _zdpResp {
    // Device and Server Discovery Server
    struct _zdpNwkAddrResp             nwkAddrResp;
    struct _zdpIeeeAddrResp            ieeeAddrResp;
    struct _zdpNodeDescResp            nodeDescResp;
    struct _zdpPowerDescResp           powerDescResp;
    struct _zdpSimpleDescResp          simpleDescResp;
    struct _zdpActiveEpResp            activeEpResp;
    struct _zdpMatchDescResp           matchDescResp;
    struct _zdpSysServerDiscoveryResp  sysServerDiscoveryResp;

    //Bind Management Server Services
    struct _zdpBindResp                bindResp;
    struct _zdpUnbindResp              unbindResp;

    //Network Management Server Services
    struct _zdpMgmtLQIResp             mgmtLQIResp;
    struct _zdpMgmtRtgResp             mgmtRtgResp;
    struct _zdpMgmtLeaveResp           mgmtLeaveResp;
    struct _zdpMgmtNwkUpdateNotify     mgmtNwkUpdateNotify;
};

//if apsConfirmStatus is not SUCC(0x00), parameter addr and respMessage are invalid.
typedef zbRet_t (*_zdpRespCb_t)(uint8_t apsConfirmStatus, uint16_t addr, union _zdpResp *respMessage);
zbRet_t zdp_registerRespCb(uint16_t clustId, _zdpRespCb_t cb);

zbRet_t zb_zdpNwkAddrReq(uint16_t  dstAddr,
                         uint8_t   ieeeAddr[8],
                         uint8_t   reqType, // SINGLE_DEVICE_RESPONSE or EXTENDED_DEVICE_RESPONSE
                         uint8_t   startIndex,
                         _zdpRespCb_t cb);
zbRet_t zb_zdpIeeeAddrReq(uint16_t  dstAddr,
                          uint16_t  nwkAddr,
                          uint8_t   reqType, // // SINGLE_DEVICE_RESPONSE or EXTENDED_DEVICE_RESPONSE
                          uint8_t   startIndex,
                          _zdpRespCb_t cb);
zbRet_t zb_zdpNodeDescReq(uint16_t  dstAddr,
                          uint16_t  nwkAddr,
                          _zdpRespCb_t cb);
zbRet_t zb_zdpPowerDescReq(uint16_t  dstAddr,
                           uint16_t  nwkAddr,
                           _zdpRespCb_t cb);
zbRet_t zb_zdpSimpleDescReq(uint16_t  dstAddr,
                            uint16_t  nwkAddr,
                            uint8_t   targetEndPoint,
                            _zdpRespCb_t cb);
zbRet_t zb_zdpMatchDescReq(uint16_t  dstAddr,
                           uint16_t  nwkAddr,
                           uint16_t  profile,
                           uint8_t   inClusterCount,
                           uint16_t  *inClusterList,
                           uint8_t   outClusterCount,
                           uint16_t  *outClusterList,
                           _zdpRespCb_t cb);
//zbRet_t zb_zdpUserDescReq(uint16_t  dstAddr,
//                          uint16_t  nwkAddr,
//                          _zdpRespCb_t cb);
//zbRet_t zb_zdpUserDescSet(uint16_t  dstAddr,
//                          uint16_t  nwkAddrOfInterest,
//                          uint8_t   userLen,
//                          uint8_t   userDesc[16],
//                          _zdpRespCb_t cb);
zbRet_t zb_zdpActiveEpReq(uint16_t  dstAddr,
                          uint16_t  nwkAddr,
                          _zdpRespCb_t cb);
//zbRet_t zb_zdpEndDevBindReq(uint16_t  dstAddr,
//                            uint16_t  bindingTargetAddr,
//                            uint8_t   srcIeeeAddr[8],
//                            uint8_t   srcEp,
//                            uint16_t  profileID,
//                            uint8_t   inClusterCount,
//                            uint16_t  *inClusterList,
//                            uint8_t   outClusterCount,
//                            uint16_t  *outClusterList,
//                            _zdpRespCb_t cb);
zbRet_t zb_zdpBindReq(uint16_t  dstAddr,
                      uint8_t   srcBindAddr[8],
                      uint8_t   srcBindEp,
                      uint16_t  clusterId,
                      uint8_t   dstBindAddrMode,
                      uint8_t   dstBindAddr[8],
                      uint8_t   dstBindEp,
                      _zdpRespCb_t cb);
zbRet_t zb_zdpUnbindReq(uint16_t  dstAddr,
                        uint8_t   srcBindAddr[8],
                        uint8_t   srcBindEp,
                        uint16_t  clusterId,
                        uint8_t   dstBindAddrMode,
                        uint8_t   dstBindAddr[8],
                        uint8_t   dstBindEp,
                        _zdpRespCb_t cb);
zbRet_t zb_zdpMgmtLeaveReq(uint16_t dstAddr,
                         uint8_t deviceIeeeAddr[8], 
                         bool removeChildren, 
                         bool rejoin,
                         _zdpRespCb_t cb);
zbRet_t zb_zdpMgmtNwkUpdateReq(uint16_t dstAddr,
                        uint32_t  scanChannels, 
                        uint8_t scanDur, 
                        uint8_t scanCnt, 
                        uint8_t updateId, 
                        uint16_t nwkManagerAddr, 
                        _zdpRespCb_t cb);

//zbRet_t zb_zdpMgmtPermitJoinReq(uint16_t  dstAddr,
//                                uint8_t   permitDuration,
//                                uint8_t   tcSignificance,
//                                _zdpRespCb_t cb);
//zbRet_t zb_zdpMgmtLQIReq(uint16_t  dstAddr,
//                         uint8_t   startIndex,
//                         _zdpRespCb_t cb);
//zbRet_t zb_zdpMgmtRTGReq(uint16_t  dstAddr,
//                         uint8_t   startIndex,
//                         _zdpRespCb_t cb);
//zbRet_t zb_zdpMgmtBindReq(uint16_t  dstAddr,
//                          uint8_t   startIndex,
//                          _zdpRespCb_t cb);

//zbRet_t zb_zdpSysServerDiscoveryReq(uint16_t  dstAddr,
//                                    uint16_t  serverMask,
//                                    _zdpRespCb_t cb);


#endif // _ZB_ZDP_H
