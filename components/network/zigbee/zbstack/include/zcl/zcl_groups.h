#ifndef _ZCL_GROUPS_H
#define _ZCL_GROUPS_H

#include "zcl_common.h"

// attribute id
enum {
    ZCL_ATTR_GROUPS_NAMESUPPORT         = 0x0000,

};

// command id
enum {
    ZCL_CMD_GROUPS_ADD_GROUP                    = 0x00,
    ZCL_CMD_GROUPS_VIEW_GROUP                   = 0x01,
    ZCL_CMD_GROUPS_GET_GROUP_MEMBERSHIP         = 0x02,

    ZCL_CMD_GROUPS_REMOVE_GROUP                 = 0x03,
    ZCL_CMD_GROUPS_REMOVE_ALL_GROUPS            = 0x04,
    ZCL_CMD_GROUPS_ADD_GROUP_IF_IDENTIFY        = 0x05,
};


// zbRet_t zcl_groupsSendAddGroup(struct _zclTxParam * apsParam, uint16_t groupId, const char *const groupName);
// zbRet_t zcl_groupsSendViewGroup(struct _zclTxParam * apsParam, uint16_t groupId);
// zbRet_t zcl_groupsSendGetGroupMemberShip(struct _zclTxParam * apsParam, uint8_t groupCount, uint16_t* groupList);
// zbRet_t zcl_groupsSendRemoveGroup(struct _zclTxParam * apsParam, uint16_t groupId);
// zbRet_t zcl_groupsSendRemoveAllGroups(struct _zclTxParam * apsParam);
// zbRet_t zcl_groupsSendAddGroupsIfIdentify(struct _zclTxParam * apsParam, uint16_t groupId, const char *const groupName);

zbRet_t zcl_groupsSendAddGroup(struct _zclTxParam * apsParam, uint16_t groupId, const char *const groupName, _zclRespCb_t cb);
zbRet_t zcl_groupsSendViewGroup(struct _zclTxParam * apsParam, uint16_t groupId, _zclRespCb_t cb);
zbRet_t zcl_groupsSendGetGroupMemberShip(struct _zclTxParam * apsParam, uint8_t groupCount, uint16_t* groupList, _zclRespCb_t cb);
zbRet_t zcl_groupsSendRemoveGroup(struct _zclTxParam * apsParam, uint16_t groupId, _zclRespCb_t cb);
zbRet_t zcl_groupsSendRemoveAllGroups(struct _zclTxParam * apsParam, _zclRespCb_t cb);
zbRet_t zcl_groupsSendAddGroupsIfIdentify(struct _zclTxParam * apsParam, uint16_t groupId, const char *const groupName, _zclRespCb_t cb);

#endif  // _ZCL_GROUPS_H
