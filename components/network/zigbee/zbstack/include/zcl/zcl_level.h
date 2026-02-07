#ifndef _ZCL_LEVELCONTROL_H
#define _ZCL_LEVELCONTROL_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_LEVEL_CURR_LEVEL                 = 0x0000,

    ZCL_ATTR_LEVEL_ON_LEVEL                   = 0x0011,
};

// command id
enum {
    ZCL_CMD_LEVEL_MOVE_TO_LEVEL               = 0x00,
    ZCL_CMD_LEVEL_MOVE                        = 0x01,
    ZCL_CMD_LEVEL_STEP                        = 0x02,
    ZCL_CMD_LEVEL_STOP                        = 0x03,
    ZCL_CMD_LEVEL_MOVE_TO_LEVEL_WITH_ONOFF    = 0x04,
    ZCL_CMD_LEVEL_MOVE_WITH_ONOFF             = 0x05,
    ZCL_CMD_LEVEL_STEP_WITH_ONOFF             = 0x06,
    ZCL_CMD_LEVEL_STOP_WITH_ONOFF             = 0x07,	
};

// cluster callback event id (evtId definition)
enum {
    // evtParam definition for this evtId:
    // byte[0]: current level value
    ZCL_EVT_LEVEL_UPDATE_CURR_LEVEL           = 0x00,

    // byte[0]: command id
    // byte[1]: command payload length
    // byte[2:]: command payload
    ZCL_EVT_LEVEL_CLIENT_CMD_RECEIVED     = 0x01,
};

//zbRet_t zcl_levelSendMoveToLevel(struct _zclTxParam * apsParam,
//                                         uint8_t level, uint16_t transitionTime);
//zbRet_t zcl_levelSendMove(struct _zclTxParam * apsParam,
//                                uint8_t mode, uint8_t rate);
//zbRet_t zcl_levelSendStep(struct _zclTxParam * apsParam,
//                               uint8_t stepMode, uint8_t stepSize, uint16_t transitionTime);
//zbRet_t zcl_levelSendStop(struct _zclTxParam * apsParam);

//zbRet_t zcl_levelSendMoveToLevelWithOnOff(struct _zclTxParam * apsParam, uint8_t level, uint16_t transitionTime);
zbRet_t zcl_levelSendMoveToLevelWithOnOff(struct _zclTxParam * apsParam, uint8_t level, uint16_t transitionTime, _zclRespCb_t cb);

//zbRet_t zcl_levelSendMoveWithOnOff(struct _zclTxParam * apsParam,
//                                             uint8_t mode, uint8_t rate);
//zbRet_t zcl_levelSendStepWithOnOff(struct _zclTxParam * apsParam,
//                                            uint8_t stepMode, uint8_t stepSize,
//                                            uint16_t transitionTime);
//zbRet_t zcl_levelSendStopWithOnOff(struct _zclTxParam * apsParam);
#endif //_ZCL_LEVELCONTROL_H