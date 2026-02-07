#ifndef _ZCL_ONOFF_H
#define _ZCL_ONOFF_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_ONOFF_ONOFF         = 0x0000,

//    ZCL_ATTR_ONOFF_G_SCENE_CTRL  = 0x4000,
//    ZCL_ATTR_ONOFF_ON_TIME       = 0x4001,
//    ZCL_ATTR_ONOFF_OFF_WAIT_TIME = 0x4002,
};

// command id
enum {
    ZCL_CMD_ONOFF_OFF            = 0x00,
    ZCL_CMD_ONOFF_ON             = 0x01,
    ZCL_CMD_ONOFF_TOGGLE         = 0x02,

//    ZCL_CMD_ONOFF_OFF_W_EFFECT   = 0x40,
//    ZCL_CMD_ONOFF_ON_W_RECALL    = 0x41,
//    ZCL_CMD_ONOFF_ON_W_TIMED_OFF = 0x42,
};

// onoff status
enum {
    ZCL_ONOFF_STATUS_OFF         = 0x00,
    ZCL_ONOFF_STATUS_ON          = 0x01,
};

// cluster callback event id (evtId definition)
enum {
    // evtParam definition for this evtId:
    // byte[0]: onoff value
    ZCL_EVT_ONOFF_UPDATE_ONOFF   = 0x00,
};

// zbRet_t zcl_onOffSendOff(struct _zclTxParam * apsParam);
// zbRet_t zcl_onOffSendOn(struct _zclTxParam * apsParam);
// zbRet_t zcl_onOffSendToggle(struct _zclTxParam * apsParam);
zbRet_t zcl_onOffSendOff(struct _zclTxParam * apsParam, _zclRespCb_t cb);
zbRet_t zcl_onOffSendOn(struct _zclTxParam * apsParam, _zclRespCb_t cb);
zbRet_t zcl_onOffSendToggle(struct _zclTxParam * apsParam, _zclRespCb_t cb);

//zbRet_t zcl_onOffSendOffWithEffect(struct _zclTxParam * apsParam, uint8_t effectId, uint8_t effectVar);
//zbRet_t zcl_onOffSendOnWithRecallGlobalScene(struct _zclTxParam * apsParam);
//zbRet_t zcl_onOff_SendOnWithTimedOff(struct _zclTxParam * apsParam, uint8_t onoffCtrl, uint16_t onTime, uint16_t offWaitTime);

#endif
