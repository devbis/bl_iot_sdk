#ifndef _ZCL_IDENTIFY_H
#define _ZCL_IDENTIFY_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_IDENTIFY_IDENTIFY_TIME                 = 0x0000,
};

// command id
enum {
    ZCL_CMD_IDENTIFY_IDENTIFY_QUERY_RESPONSE        = 0x00, // s->c
    ZCL_CMD_IDENTIFY_IDENTIFY                       = 0x00, // c->s
    ZCL_CMD_IDENTIFY_IDENTIFY_QUERY                 = 0x01, // c->s
};

// cluster callback event id (evtId definition)
enum {
    // evtParam definition for this evtId:
    // byte[0]: identify time value
    ZCL_EVT_IDENTIFY_UPDATE_IDENTIFY_TIME           = 0x00,
};

// zbRet_t zcl_identifySendIdentify(struct _zclTxParam * apsParam, uint16_t indentifyTime);
// zbRet_t zcl_identifySendIdentifyQuery(struct _zclTxParam * apsParam, _zclRespCb_t cb);
zbRet_t zcl_identifySendIdentify(struct _zclTxParam * apsParam, uint16_t indentifyTime, _zclRespCb_t cb);
zbRet_t zcl_identifySendIdentifyQuery(struct _zclTxParam * apsParam, _zclRespCb_t cb);

#endif //_ZCL_IDENTIFY_H
