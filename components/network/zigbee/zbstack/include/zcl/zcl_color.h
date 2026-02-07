#ifndef _ZCL_COLOR_H
#define _ZCL_COLOR_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_CURRENT_HUE                       = 0x0000, // m0
    ZCL_ATTR_CURRENT_SATURATION                = 0x0001, // m0
    ZCL_ATTR_REMAINING_TIME                    = 0x0002, // o
    ZCL_ATTR_CURRENT_X                         = 0x0003, // m3
    ZCL_ATTR_CURRENT_Y                         = 0x0004, // m3
//    ZCL_ATTR_DRIFT_COMPENSATION                = 0x0005, // o
//    ZCL_ATTR_COMPENSATION_TEXT                 = 0x0006, // o
    ZCL_ATTR_COLOR_TEMPERATURE                 = 0x0007, // m4
    ZCL_ATTR_COLOR_MODE                        = 0x0008, // m
    ZCL_ATTR_COLOR_OPTIONS                     = 0x000f, // m

    ZCL_ATTR_ENHANCED_CURRENT_HUE              = 0x4000, // m1
    ZCL_ATTR_ENHANCED_COLOR_MODE               = 0x4001, // m
//    ZCL_ATTR_COLOR_LOOP_ACTIVE                 = 0x4002, // m2
//    ZCL_ATTR_COLOR_LOOP_DIRECTION              = 0x4003, // m2
//    ZCL_ATTR_COLOR_LOOP_TIME                   = 0x4004, // m2
//    ZCL_ATTR_COLOR_LOOP_START_ENHANCED_HUE     = 0x4005, // m2
//    ZCL_ATTR_COLOR_LOOP_STORED_ENHANCED_HUE    = 0x4006, // m2

    ZCL_ATTR_COLOR_CAPABILITIES                = 0x400a, // m
    ZCL_ATTR_COLOR_TEMP_PHYSICAL_MIN_MIREDS    = 0x400b, // m4
    ZCL_ATTR_COLOR_TEMP_PHYSICAL_MAX_MIREDS    = 0x400c, // m4
//    ZCL_ATTR_COLOR_COUPLE_COLOR_TEMP_TO_LEVEL_MIN_MIREDS    = 0x400c, // m4*
//    ZCL_ATTR_COLOR_STARTUP_COLOR_TEMP_MIREDS   = 0x4010, // m4*

};

// command id
enum {
    ZCL_CMD_MOVE_TO_HUE                           = 0x00, // c->s, o
    ZCL_CMD_MOVE_HUE                              = 0x01, // c->s, o
    ZCL_CMD_STEP_HUE                              = 0x02, // c->s, o
    ZCL_CMD_MOVE_TO_SATURATION                    = 0x03, // c->s, o
    ZCL_CMD_MOVE_SATURATION                       = 0x04, // c->s, o
    ZCL_CMD_STEP_SATURATION                       = 0x05, // c->s, o
    ZCL_CMD_MOVE_TO_HUE_AND_SATURATION            = 0x06, // c->s, o
    ZCL_CMD_MOVE_TO_COLOR                         = 0x07, // c->s, m
    ZCL_CMD_MOVE_COLOR                            = 0x08, // c->s, m
    ZCL_CMD_STEP_COLOR                            = 0x09, // c->s, m
    ZCL_CMD_MOVE_TO_COLOR_TEMPERATURE             = 0x0a, // c->s, o
    
    ZCL_CMD_ENHANCED_MOVE_TO_HUE                  = 0x40, // c->s, m
    ZCL_CMD_ENHANCED_MOVE_HUE                     = 0x41, // c->s, m
    ZCL_CMD_ENHANCED_STEP_HUE                     = 0x42, // c->s, m
    ZCL_CMD_ENHANCED_MOVE_TO_HUE_AND_SATURATION   = 0x43, // c->s, m
    ZCL_CMD_COLOR_LOOP_SET                        = 0x44, // c->s, m
    ZCL_CMD_STOP_MOVE_STEP                        = 0x47, // c->s, m
    ZCL_CMD_MOVE_COLOR_TEMPERATURE                = 0x4b, // c->s, m
    ZCL_CMD_STEP_COLOR_TEMPERATURE                = 0x4c, // c->s, m

};


// cluster callback event id (evtId definition)
enum {
    //byte[0]: current hue
    ZCL_EVT_COLOR_UPDATE_CURRENT_HUE           = 0x00,
    //byte[0]: current saturation
    ZCL_EVT_COLOR_UPDATE_CURRENT_SATURATION,
    //byte[0:1]: current x
    ZCL_EVT_COLOR_UPDATE_CURRENT_X,
    //byte[0:1]: current y
    ZCL_EVT_COLOR_UPDATE_CURRENT_Y,
    //byte[0:1]: current mired
    ZCL_EVT_COLOR_UPDATE_TEMP_MIREDS,
    //byte[0:1]: enhanced current hue
    ZCL_EVT_COLOR_UPDATE_ENHANCEDCURRENT_HUE,

    // byte[0]: command id
    // byte[1]: command payload length
    // byte[2:]: command payload
    ZCL_EVT_COLOR_CLIENT_CMD_RECEIVED          = 0x10,
};



zbRet_t zcl_colorSendStopMoveStep(struct _zclTxParam * apsParam, _zclRespCb_t cb);
zbRet_t zcl_colorSendColorLoopSet(struct _zclTxParam * apsParam, uint8_t uFlags, uint8_t act, uint8_t dir, uint16_t time, uint16_t sHue, _zclRespCb_t cb);

zbRet_t zcl_colorSendMoveToColorTemp(struct _zclTxParam * apsParam, uint16_t colorTemp, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendMoveColorTemp(struct _zclTxParam * apsParam, uint8_t moveMode, uint16_t rate, uint16_t colorTempMin, uint16_t colorTempMax, _zclRespCb_t cb);
zbRet_t zcl_colorSendStepColorTemp(struct _zclTxParam * apsParam, uint8_t stepMode, uint16_t stepSize, uint16_t transTime, uint16_t colorTempMin, uint16_t colorTempMax, _zclRespCb_t cb);

zbRet_t zcl_colorSendMoveToColor(struct _zclTxParam * apsParam, uint16_t colorX, uint16_t colorY, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendMoveColor(struct _zclTxParam * apsParam, int16_t rateX, int16_t rateY, _zclRespCb_t cb);
zbRet_t zcl_colorSendStepColor(struct _zclTxParam * apsParam, int16_t stepX, int16_t stepY, uint16_t transTime, _zclRespCb_t cb);

zbRet_t zcl_colorSendMoveToHue(struct _zclTxParam * apsParam, uint8_t hue, uint8_t dir, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendMoveHue(struct _zclTxParam * apsParam, uint8_t moveMode, uint8_t rate, _zclRespCb_t cb);
zbRet_t zcl_colorSendStepHue(struct _zclTxParam * apsParam, uint8_t stepMode, uint8_t stepSize, uint8_t transTime, _zclRespCb_t cb);

zbRet_t zcl_colorSendMoveToSaturation(struct _zclTxParam * apsParam, uint8_t saturation, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendMoveSaturation(struct _zclTxParam * apsParam, uint8_t moveMode, uint8_t rate, _zclRespCb_t cb);
zbRet_t zcl_colorSendStepSaturation(struct _zclTxParam * apsParam, uint8_t stepMode, uint8_t stepSize, uint8_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendMoveToHueAndSaturation(struct _zclTxParam * apsParam, uint8_t hue, uint8_t saturation, uint16_t transTime, _zclRespCb_t cb);

zbRet_t zcl_colorSendEnMoveToHue(struct _zclTxParam * apsParam, uint16_t eHue, uint8_t dir, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendEnMoveHue(struct _zclTxParam * apsParam, uint8_t moveMode, uint16_t rate, _zclRespCb_t cb);
zbRet_t zcl_colorSendEnStepHue(struct _zclTxParam * apsParam, uint8_t stepMode, uint16_t stepSize, uint16_t transTime, _zclRespCb_t cb);
zbRet_t zcl_colorSendEnMoveToHueAndSaturation(struct _zclTxParam * apsParam, uint16_t eHue, uint8_t saturation, uint16_t transTime, _zclRespCb_t cb);



#endif //_ZCL_COLOR_H

