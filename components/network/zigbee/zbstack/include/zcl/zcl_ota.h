#ifndef _ZCL_OTA_H
#define _ZCL_OTA_H

#include "zcl_common.h"

/*The OTA client cluster works in fact in an automatic manner. No external trigger is needed. The normal flow is:

   #1 Upon a successful startup, OTA client starts a delay timer (fixed timer duration + jitter) to avoid potential
      traffic congestion, e.g. if the entire network has been power cycled.
      The initial startup delay after startup is 15s, and the delay jitter is 60s.

   #2 Once this timeout expires, OTA client will automatically start locating an OTA server on the network, using
      ZDO match descriptor

   #3 If location successful, OTA client starts OTA image query in turn After an image query has been completed, 
      OTA client will schedule the next query internally (8 hours periodically)

   #4 On receipt of an Image Notify command, if location process is already done, OTA client will cancel the 
      current query schedule and performs an query immediately (unicast) or with a slight jitter delay (broadcast)
*/

// attribute id
enum {
    ZCL_ATTR_UPGRADE_SERVER_ID                 = 0x0000,
    ZCL_ATTR_FILE_OFFSET                       = 0x0001,
    ZCL_ATTR_CURRENT_FILE_VERSION              = 0x0002,
//    ZCL_ATTR_CURRENT_ZIGBEE_STACK_VERSION      = 0x0003,
    ZCL_ATTR_DOWNLOADED_FILE_VERSION           = 0x0004,
    ZCL_ATTR_DOWNLOADED_ZIGBEE_STACK_VERSION   = 0x0005,
    ZCL_ATTR_IMAGE_UPGRADE_STATUS              = 0x0006,
    ZCL_ATTR_MANUFACTURER_ID                   = 0x0007,
    ZCL_ATTR_IMAGE_TYPE_ID                     = 0x0008,
    ZCL_ATTR_MINIMUM_BLOCK_REQUEST_DELAY       = 0x0009,
};

// command id
enum {
    ZCL_CMD_OTA_IMAGE_NOTIFY                   = 0x00, // s->c, o
    ZCL_CMD_OTA_QUERY_NEXT_IMAGE_REQUEST       = 0x01, // c->s, m
    ZCL_CMD_OTA_QUERY_NEXT_IMAGE_RESPONSE      = 0x02, // s->c, m
    ZCL_CMD_OTA_IMAGE_BLOCK_REQUEST            = 0x03, // c->s, m
    ZCL_CMD_OTA_IMAGE_PAGE_REQUEST             = 0x04, // c->s, o
    ZCL_CMD_OTA_IMAGE_BLOCK_RESPONSE           = 0x05, // s->c, m
    ZCL_CMD_OTA_UPGRADE_END_REQUEST            = 0x06, // c->s, m
    ZCL_CMD_OTA_UPGRADE_END_RESPONSE           = 0x07, // s->c, m
    ZCL_CMD_OTA_QUERY_SPECIFIC_FILE_REQUEST    = 0x08, // c->s, o
    ZCL_CMD_OTA_QUERY_SPECIFIC_FILE_RESPONSE   = 0x09, // s->c, o
};

enum{
    ZCL_OTA_STATUS_SUCC = 0x00,
    ZCL_OTA_STATUS_IMG_VERIFY_FAILED = 0x01,
};

enum{
    //No evtParam
    ZCL_EVT_OTA_START = 0x00,
    //No evtParam
    ZCL_EVT_OTA_ABORT = 0x01,
    // evtParam definition for this evtId:
    // byte[0]: status code, ZCL_OTA_STATUS_SUCC or ZCL_OTA_STATUS_IMG_HASH_CHECK_FAILED
    //ZCL_EVT_OTA_IMAGE_CMPLT = 0x02, ZCL_OTA_STATUS_IMG_CRC_CHECK_FAILED
    ZCL_EVT_OTA_IMAGE_CMPLT = 0x02,
    //No evtParam
    ZCL_EVT_OTA_NEW_IMAGE_APPLY = 0x03
};

typedef void (*_zbAppOtaCb_t)(uint8_t eventId);
zbRet_t zcl_otaSendQueryNextImage(struct _zclTxParam * apsParam, uint16_t hardwareVer);
zbRet_t zcl_otaGetProgress(uint8_t srcEp, uint32_t *currOffset, uint32_t *totalSize, uint32_t *percentage);
zbRet_t zcl_otaEnableDowngrade(uint8_t srcEp, bool enable);

#endif //_ZCL_OTA_H
