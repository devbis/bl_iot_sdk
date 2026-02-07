#ifndef _ZCL_SCENES_H
#define _ZCL_SCENES_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_SCENES_SCENE_COUNT         = 0x0000,
    ZCL_ATTR_SCENES_CURR_SCENE          = 0x0001,
    ZCL_ATTR_SCENES_CURR_GROUP          = 0x0002,
    ZCL_ATTR_SCENES_SCENE_VALID         = 0x0003,
    ZCL_ATTR_SCENES_NAME_SUPPORT        = 0x0004,
//    ZCL_ATTR_SCENES_LAST_CONFIG_BY      = 0x0005,
};

// command id
enum {
    ZCL_CMD_SCENES_ADD_SCENE                    = 0x00,
    ZCL_CMD_SCENES_VIEW_SCENE                   = 0x01,
    ZCL_CMD_SCENES_REMOVE_SCENE                 = 0x02,
    ZCL_CMD_SCENES_REMOVE_ALL_SCENES            = 0x03,
    ZCL_CMD_SCENES_STORE_SCENE                  = 0x04,
    ZCL_CMD_SCENES_RECALL_SCENE                 = 0x05,
    ZCL_CMD_SCENES_GET_SCENE_MEMBERSHIP         = 0x06,

//    ZCL_CMD_SCENES_ENHANCED_ADD_SCENE           = 0x40,
//    ZCL_CMD_SCENES_ENHANCED_VIEW_SCENE          = 0x41,
//    ZCL_CMD_SCENES_COPY_SCENE                   = 0x42,
};

struct _zclAddSceneExtensionFieldSets {
    uint16_t clusterId;
    uint8_t  length;
    uint8_t  *extensionFieldSet; // attributes (value) in this clusterId, one by one
};

// zbRet_t zcl_scenesSendAddScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, 
//                                    uint16_t transitionTime, const char *const sceneName, uint8_t extensionCount,
//                                    struct _zclAddSceneExtensionFieldSets *extensionFiledSets);
// zbRet_t zcl_scenesSendViewScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId);
// zbRet_t zcl_scenesSendRemoveScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId);
// zbRet_t zcl_scenesSendRemoveAllScene(struct _zclTxParam * apsParam, uint16_t groupId);
// zbRet_t zcl_scenesSendStoreScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId);
// zbRet_t zcl_scenesSendRecallScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, uint16_t transitionTime);
// zbRet_t zcl_scenesSendGetSceneMemberShip(struct _zclTxParam * apsParam, uint16_t groupId);
zbRet_t zcl_scenesSendAddScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, 
                                   uint16_t transitionTime, const char *const sceneName, uint8_t extensionCount,
                                   struct _zclAddSceneExtensionFieldSets *extensionFiledSets, _zclRespCb_t cb);
zbRet_t zcl_scenesSendViewScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, _zclRespCb_t cb);
zbRet_t zcl_scenesSendRemoveScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, _zclRespCb_t cb);
zbRet_t zcl_scenesSendRemoveAllScene(struct _zclTxParam * apsParam, uint16_t groupId, _zclRespCb_t cb);
zbRet_t zcl_scenesSendStoreScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, _zclRespCb_t cb);
zbRet_t zcl_scenesSendRecallScene(struct _zclTxParam * apsParam, uint16_t groupId, uint8_t sceneId, uint16_t transitionTime, _zclRespCb_t cb);
zbRet_t zcl_scenesSendGetSceneMemberShip(struct _zclTxParam * apsParam, uint16_t groupId, _zclRespCb_t cb);



//zbRet_t zcl_scenesSendEnhancedAdd(struct _zclTxParam * apsParam);
//zbRet_t zcl_scenesSendEnhancedView(struct _zclTxParam * apsParam);
//zbRet_t zcl_scenesSendEnhancedCopy(struct _zclTxParam * apsParam, uint8_t mode, 
//                               uint16_t groupIdFrom, uint8_t sceneIdFrom,
//                               uint16_t groupIdTo, uint8_t sceneIdTo);

#endif  // _ZCL_SCENES_H