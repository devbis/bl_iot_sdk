#ifndef _ZCL_WWAH_H
#define _ZCL_WWAH_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_WWAH_DISABLE_OTA_DOWN_GRADES                 = 0x0002,
    ZCL_ATTR_WWAH_MGMT_LEAVE_WITHOUT_REJION_ENABLED      = 0x0003,
    ZCL_ATTR_WWAH_NWK_RETRY_COUNT                        = 0x0004,
    ZCL_ATTR_WWAH_MAC_RETRY_COUNT                        = 0x0005,
    ZCL_ATTR_WWAH_ROUTER_CHECK_IN_ENABLED                = 0x0006,
    ZCL_ATTR_WWAH_TOUCH_LINK_INTERPAN_ENABLED            = 0x0007,
    ZCL_ATTR_WWAH_PARENT_CLASSIFICATION_ENABLED          = 0x0008,
    ZCL_ATTR_WWAH_APP_EVENT_RETRY_ENABLED                = 0x0009,
    ZCL_ATTR_WWAH_APP_RETRY_QUEUE_SIZE                   = 0x000A,
    ZCL_ATTR_WWAH_REJOIN_ENABLED                         = 0x000B,
    ZCL_ATTR_WWAH_MAC_POLL_FAILURE_WAIT_TIME             = 0x000C,
    ZCL_ATTR_WWAH_CONFIGURATION_MODE_ENABBLED            = 0x000D,
    ZCL_ATTR_WWAH_CURRENT_DEBUG_REPORT_ID                = 0x000E,
    ZCL_ATTR_WWAH_TC_SECURITY_ON_NWKKEY_ROTATION_ENABLED = 0x000F,
    ZCL_ATTR_WWAH_BAD_PARENT_RECOVERY_ENABLED            = 0x0010,
    ZCL_ATTR_WWAH_PENDING_NETWORK_UPDATE_CHANNEL         = 0x0011,
    ZCL_ATTR_WWAH_PENDING_NEETWORK_UPDATE_PAN_ID         = 0x0012,
    ZCL_ATTR_WWAH_OTA_MAX_OFFLINE_DURATION               = 0x0013 
};

// command id
enum {
    /*Client to Server*/
    ZCL_CMD_WWAH_ENABLE_APS_LINK_KEY_AUTH                       = 0x00,
    ZCL_CMD_WWAH_DISABLE_APS_LINK_KEY_AUTH                      = 0x01,
    ZCL_CMD_WWAH_APS_LINK_KEY_AUTH_QUERY                        = 0x02,
    ZCL_CMD_WWAH_REQ_NEW_APS_LINK_KEY                           = 0x03,
    ZCL_CMD_WWAH_ENABLE_APP_EVT_RETRY_ALGM                      = 0x04,
    ZCL_CMD_WWAH_DISABLE_APP_EVT_RETRY_ALGM                     = 0x05,
    ZCL_CMD_WWAH_REQ_TIME                                       = 0x06,
    ZCL_CMD_WWAH_ENABLE_REJOIN_ALGM                             = 0x07,
    ZCL_CMD_WWAH_DISABLE_REJOIN_ALGM                            = 0x08,
    ZCL_CMD_WWAH_SET_IAS_ZONE_ENROLL_METHOD                     = 0x09,
    ZCL_CMD_WWAH_CLEAR_BINDING_TABLE                            = 0x0A,
    ZCL_CMD_WWAH_ENABLE_PERIODIC_ROUTER_CHECKINS                = 0x0B,
    ZCL_CMD_WWAH_DISABLE_PERIODIC_ROUTER_CHECKINS               = 0x0C,
    ZCL_CMD_WWAH_SET_MAC_POLL_FAILURE_WAIT_TIME                 = 0x0D,
    ZCL_CMD_WWAH_SET_PENGING_NWK_UPDATE                         = 0x0E,
    ZCL_CMD_WWAH_REQUIRE_APS_ACKS_ON_UNICASTS                   = 0x0F,
    ZCL_CMD_WWAH_REMOVE_APS_ACKS_ON_UNICASTS_REQUIREMENT        = 0x10,
    ZCL_CMD_WWAH_APS_ACK_REQUIREMENT_QUERY                      = 0x11,
    ZCL_CMD_WWAH_DEBUG_REPORT_QUERY                            = 0x12,
    ZCL_CMD_WWAH_SURVEY_BEACONS                                 = 0x13,
    ZCL_CMD_WWAH_DISABLE_OTA_DOWNGRADES                         = 0x14,
    ZCL_CMD_WWAH_DISABLE_MGMT_LEAVE_WITHOUT_REJOIN              = 0x15,
    ZCL_CMD_WWAH_DISABLE_TOUCHLINK_INTER_MSG_SUP                = 0x16,
    ZCL_CMD_WWAH_ENABLE_PARENT_CLASSIFICATION                   = 0x17,
    ZCL_CMD_WWAH_DISABLE_PARENT_CLASSIFICATION                  = 0x18,
    ZCL_CMD_WWAH_ENABLE_TC_SEC_ON_NWK_KEY_ROTATION              = 0x19,
    ZCL_CMD_WWAH_ENABLE_BAD_PARENT_RECOVERY                     = 0x1A,
    ZCL_CMD_WWAH_DISABLE_BAD_PARENT_RECOVERY                    = 0x1B,
    ZCL_CMD_WWAH_ENABLE_CONFIGURATION_MODE                      = 0x1C,
    ZCL_CMD_WWAH_DISABLE_CONFIGURATION_MODE                     = 0x1D,
    ZCL_CMD_WWAH_USE_TC_FOR_CLUSTER                             = 0x1E,
    ZCL_CMD_WWAH_TC_FOR_CLUSTER_SERVER_QUERY                    = 0x1F, 

    /*Server to Client*/
    ZCL_CMD_WWAH_APS_LINK_KEY_AUTH_QUERY_RESP                   = 0x00,
    ZCL_CMD_WWAH_POWERING_OFF_NOTIFICATION                      = 0x01,
    ZCL_CMD_WWAH_POWERING_ON_NOTIFICATION                       = 0x02,
    ZCL_CMD_WWAH_SHORT_ADDR_CHANGE                              = 0x03,
    ZCL_CMD_WWAH_APS_ACK_REQUIREMENT_QUERY_RESP                 = 0x04,
    ZCL_CMD_WWAH_POWER_DESCRIPTOR_CHANGE                        = 0x05,
    ZCL_CMD_WWAH_NEW_DEBUG_REPORT_NOTIFICATION                  = 0x06,
    ZCL_CMD_WWAH_DEBUG_REPORT_QUERY_RESP                        = 0x07,
    ZCL_CMD_WWAH_TC_FOR_CLUSTER_SERVER_QUERY_RESP               = 0x08,
    ZCL_CMD_WWAH_SURVEY_BEACONS_RESP                            = 0x09   
};

zbRet_t zcl_wwahSendSimpleCmd(struct _zclTxParam * apsParam, uint8_t cmdId, _zclRespCb_t cb);
zbRet_t zcl_wwahSendEnableOrDisableApsLinkKeyAuthCmd(struct _zclTxParam * apsParam, bool enable, uint8_t numOfExemptClust, uint16_t *exemptClustList, _zclRespCb_t cb);
zbRet_t zcl_wwahSendApsLinkKeyAuthQueryCmd(struct _zclTxParam * apsParam, uint16_t clustId, _zclRespCb_t cb);
zbRet_t zcl_wwahSendRejoinAlgorithmCmd(struct _zclTxParam * apsParam, uint16_t fastRejoinToInSec, uint16_t durBetweenEachRejoinInsec, 
                                                   uint16_t fastRejoinFirstBackoffInSec, uint16_t maxBackoffTimeInSec, uint16_t maxBackoffIter,
                                                   _zclRespCb_t cb);
zbRet_t zcl_wwahSendEnablePeriodicRouterCheckInsCmd(struct _zclTxParam * apsParam, uint16_t checkInItvl, _zclRespCb_t cb);
zbRet_t zcl_wwahSendSetPendingNwkUpdateCmd(struct _zclTxParam * apsParam, uint8_t channel, uint16_t panId, _zclRespCb_t cb);
zbRet_t zcl_wwahSendReqApsAcksOnUnicastsCmd(struct _zclTxParam * apsParam, uint8_t numOfExemptClust, uint16_t *exemptClustList, _zclRespCb_t cb);
zbRet_t zcl_wwahDebugReportQueryCmd(struct _zclTxParam * apsParam, uint8_t debugReportId, _zclRespCb_t cb);
zbRet_t zcl_wwahSurveyBeaconsCmd(struct _zclTxParam * apsParam, uint8_t stdBeacons, _zclRespCb_t cb);
zbRet_t zcl_wwahSendUseTcforClusterCmd(struct _zclTxParam * apsParam, uint8_t numOfClust, uint16_t *clustList, _zclRespCb_t cb);
#endif //_ZCL_WWAH_H