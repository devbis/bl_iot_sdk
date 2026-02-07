#ifndef _ZB_COMMON_H
#define _ZB_COMMON_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "zb_err.h"

/** channel mask for zigbee, 802.15.4, channel range from 11-26 , equal to low to high bits */
#define ALL_802_15_4_CHANNELS_MASK 0x07FFF800UL

/** @brief Define trust center address for distributed network - all f's */
#define DISTRIBUTED_TRUST_CENTER_ADDRESS    0xFFFFFFFFFFFFFFFFULL

// refer to docs-05-3474-21 3.6.5 Tablle 3.59
// 0xfff8-0xfffa are also the reserved addr for zigbee broadcast
#define BROADCAST_ADDR_ALL_DEVICES_IN_PAN        0xffff
#define BROADCAST_ADDR_RESERVED                  0xfffe 
#define BROADCAST_ADDR_MAC_RX_ON_WHEN_IDLE       0xfffd
#define BROADCAST_ADDR_ALL_ROUTERS_AND_COOR      0xfffc
#define BROADCAST_ADDR_LOW_POWER_ROUTERS_ONLY    0xfffb
#define BROADCAST_ADDR_RESERVED_LOWEST           0xfff8

#define MAX_DY_CLUST_APP       5

union _zbAddr {
    uint16_t shortAddr; // nwk addr or group addr
    uint8_t  ieeeAddr[8];
};

// register zigbee callback
// zb callback event id (evtId definition)
enum {
    // evtParam definition for this evtId:
    // byte[0]: status
    // byte[1]: RoleType
    ZB_EVT_STARTUP_COMPLETE = 0x00,

    // evtParam definition for this evtId:
    // byte[0]: removeChildren
    // byte[1]: rejoin
    ZB_EVT_NWK_LEAVE,

    // evtParam definition for this evtId:
    // byte[0:1]: device short addr
    // byte[2:3]: parent short addr
    ZB_EVT_AUTH,
};
typedef zbRet_t (* _zbCb_t)(uint8_t evtId, uint8_t * evtParam);
zbRet_t  zb_registerCb(_zbCb_t cb);

zbRet_t  zb_stackInit(void);
char * zb_getLibVer(void);

enum {
    ZB_ROLE_COORDINATOR     = 0x00,
    ZB_ROLE_ROUTER          = 0x01,
    ZB_ROLE_ENDDEVICE       = 0x02, // rx on when idle=true
    ZB_ROLE_LOWPOWER_ROUTER = 0x81,
    ZB_ROLE_SLEEP_ENDDEVICE = 0x82, 
};

// zb_setRole() is for factory new device (haven't join a network), and shall be called before zb_start()
zbRet_t zb_setRole(uint8_t role);
// zb_changeRole() is for non-factory new device (already in a network) to change its role, i.e. change from ZB_ROLE_ACTIVE_ENDDEVIE to ZB_ROLE_ROUTER.
// device will do security rejoin by calling zb_changeRole().
// zb_changeRole() shall be called after zb_start().
// only support the switch between router and non sleepy end device.
zbRet_t zb_changeRole(uint8_t deviceRole);
// if role is set to coordinator and user want to specify coordinator channel and PANID, 
// zb_setChannel() and zb_setPanId() shall be called before zb_start()
zbRet_t  zb_setChannelMask(uint32_t channelMask);
zbRet_t  zb_setPanId(uint16_t panId);
// if device is factory new, i.e. haven't join a network, call zb_start() to
//   if device type is Coordinator, form centralized network.
//   if device type is Router or End-device, scan network and join if any open network is found
// if device is not factory new, call zb_start() to
//   if device type is Coordinator or Router, restore network and start sending Link Status
//   if device type is End-Device, restore network and start sending Data Request to parent without rejoin
zbRet_t  zb_start(void);
zbRet_t  zb_formDistributedNwk(void);
zbRet_t  zb_rejoin(bool securedRejoin);
zbRet_t  zb_permitJoin(uint8_t permitDuration);
zbRet_t  zb_setNwkManagerAddr(uint16_t managerAddr);

bool zb_is_coordinator(void);
bool zb_isJoined(void);
uint16_t zb_getPanId(void);
uint16_t zb_getShortAddr(void);
zbRet_t  zb_getIeeeAddr(uint8_t * ieeeAddr);
zbRet_t  zb_getIeeeAddrByShortAddr(uint16_t short_addr, uint8_t ieeeAddr[8]);
uint8_t  zb_getChannel(void);
zbRet_t  zb_setChannel(uint8_t channelId);


enum {
    TX_POWER_0dBm = 0,
    TX_POWER_10dBm = 10,
    TX_POWER_14dBm = 14
};
zbRet_t  zb_setTxPower(int8_t txPower);


zbRet_t  zb_zedSetPollInterval(uint32_t pollInterval);
zbRet_t  zb_zedStartPolling(void);
zbRet_t  zb_zedStopPolling(void);

#if 0
uint32_t zb_zedGetIdleDuration(void); // return idle duration, in unit of us
zbRet_t  zb_zedStoreTime(void);
zbRet_t  zb_zedRestoreTime(uint32_t sleepDuration); // current time = stored time + sleep duration, sleepDuration is in unit of us
zbRet_t  zb_zedStoreRegs(void);
zbRet_t  zb_zedRestoreRegs(void);
#endif

//reset to factory default while preserving the outgoing nwk frame counter
zbRet_t  zb_resetToFactoryDefault(void);
//fully factory reset
zbRet_t zb_fullFactoryReset(void);

zbRet_t zb_registerDevice(uint8_t ep, uint16_t profileId, uint16_t deviceId, 
                            uint8_t inClustNum, uint16_t * inClustList,
                            uint8_t outClustNum, uint16_t * outClustList);
uint8_t zb_getDeviceOutClustCnt(uint8_t ep);
uint8_t zb_getDeviceInClustCnt(uint8_t ep);
zbRet_t zb_getDeviceClustList(uint8_t ep, 
                                  uint16_t *inClustList, 
                                  uint16_t *outClustList);
bool  zb_isClustExist(uint8_t ep, uint16_t clustId, uint8_t dir);
void zb_getLocalEpList(uint8_t *epList);
bool  zb_isEpExist(uint8_t ep);

#if defined(CFG_ZIGBEE_TOUCHLINK)
zbRet_t zb_setTouchlinkProductKey(uint8_t key[16]);
//touchlink is enabled by default. Application can use this API to disable it, 
//e.g. some application would like to disable touchlink in centralized network
zbRet_t zb_enableTouchlink(uint8_t srcEp, bool enable);
#endif

#endif
