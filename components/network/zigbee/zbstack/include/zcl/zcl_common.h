#ifndef _ZCL_COMMON_H
#define _ZCL_COMMON_H

#include "zb_common.h"

#define ZB_PROFILE_ID_HA    0x0104

// ZCL Status Enumerations, from ZCL spec
enum {
    ZCL_STATUS_SUCCESS                    = 0x00,
    ZCL_STATUS_FAIL                       = 0x01,

    ZCL_STATUS_NOT_AUTHORIZED             = 0x7e,
    ZCL_STATUS_MALFORMED_CMD              = 0x80,
    ZCL_STATUS_UNSUP_CLUST_CMD            = 0x81,
    ZCL_STATUS_UNSUP_GENERAL_CMD          = 0x82,
    ZCL_STATUS_UNSUP_MANUF_CLUST_CMD      = 0x83,
    ZCL_STATUS_UNSUP_MANUF_GEN_CMD        = 0x84,
    ZCL_STATUS_INVALID_FIELD              = 0x85,
    ZCL_STATUS_UNSUP_ATTR                 = 0x86,
    ZCL_STATUS_INVALID_VALUE              = 0x87,
    ZCL_STATUS_READ_ONLY                  = 0x88,
    ZCL_STATUS_INSUFF_SPACE               = 0x89,
    ZCL_STATUS_DUPE_EXISTS                = 0x8a,
    ZCL_STATUS_NOT_FOUND                  = 0x8b,
    ZCL_STATUS_UNREPORTABLE_ATTR          = 0x8c,
    ZCL_STATUS_INVALID_TYPE               = 0x8d,
    ZCL_STATUS_INVALID_SELECTOR           = 0x8e,
    ZCL_STATUS_WRITE_ONLY                 = 0x8f,
    ZCL_STATUS_INCONSISTENT_STARTUP_STATE = 0x90,
    ZCL_STATUS_DEFINED_OUT_OF_BAND        = 0x91,
    ZCL_STATUS_TIMEOUT                    = 0x94,
    ZCL_STATUS_ABORT                      = 0x95,
    ZCL_STATUS_INVALID_IMAGE              = 0x96,
    ZCL_STATUS_WAIT_FOR_DATA              = 0x97,
    ZCL_STATUS_NO_IMAGE_AVAILABLE         = 0x98,
    ZCL_STATUS_REQUIRE_MORE_IMAGE         = 0x99,

    ZCL_STATUS_HW_FAIL                    = 0xc0,
    ZCL_STATUS_SW_FAIL                    = 0xc1,
    ZCL_STATUS_CALIB_ERR                  = 0xc2,
    ZCL_STATUS_UNSUP_CLUST                = 0xc3,
    ZCL_STATUS_LIMIT_REACHED              = 0xc4,
};

// ZCL command id
enum {
    ZCL_CMD_READ_ATTR                = 0x00,
    ZCL_CMD_READ_ATTR_RESP           = 0x01,
    ZCL_CMD_WRITE_ATTR               = 0x02,
    ZCL_CMD_WRITE_ATTR_UNDIV         = 0x03,
    ZCL_CMD_WRITE_ATTR_RESP          = 0x04,
    ZCL_CMD_WRITE_ATTR_NO_RESP       = 0x05,
    ZCL_CMD_CONFIG_REPORT            = 0x06,
    ZCL_CMD_CONFIG_REPORT_RESP       = 0x07,
    ZCL_CMD_READ_REPORT_CFG          = 0x08,
    ZCL_CMD_READ_REPORT_CFG_RESP     = 0x09,
    ZCL_CMD_REPORT_ATTR              = 0x0a,
    ZCL_CMD_DEFAULT_RESP             = 0x0b,
    ZCL_CMD_DISC_ATTR                = 0x0c,
    ZCL_CMD_DISC_ATTR_RESP           = 0x0d,
    ZCL_CMD_READ_ATTR_STRUCTED       = 0x0e,
    ZCL_CMD_WRITE_ATTR_STRUCTED      = 0x0f,
    ZCL_CMD_WRITE_ATTR_STRUCTED_RESP = 0x10,
    ZCL_CMD_DISC_CMD_RECVD           = 0x11,
    ZCL_CMD_DISC_CMD_RECVD_RESP      = 0x12,
    ZCL_CMD_DISC_CMD_GEND            = 0x13,
    ZCL_CMD_DISC_CMD_GEND_RESP       = 0x14,
    ZCL_CMD_DISC_ATTR_EXT            = 0x15,
    ZCL_CMD_DISC_ATTR_EXT_RESP       = 0x16,
};

// ZCL cluster id
enum {
    ZCL_CLUST_BASIC             = 0x0000,
    ZCL_CLUST_PWR_CFG           = 0x0001,
    ZCL_CLUST_DEV_TEMP_CFG      = 0x0002,
    ZCL_CLUST_IDENTIFY          = 0x0003,
    ZCL_CLUST_GROUPS            = 0x0004,
    ZCL_CLUST_SCENES            = 0x0005,
    ZCL_CLUST_ONOFF             = 0x0006,
    ZCL_CLUST_ONOFF_SWT_CFG     = 0x0007,
    ZCL_CLUST_LEVEL_CTRL        = 0x0008,
    ZCL_CLUST_ALARMS            = 0x0009,
    ZCL_CLUST_TIME              = 0x000A,
    ZCL_CLUST_LOCATION          = 0x000B,
    ZCL_CLUST_ANALOG_INPUT      = 0x000C,
    ZCL_CLUST_ANALOG_OUTPUT     = 0x000D,
    ZCL_CLUST_ANALOG_VALUE      = 0x000E,
    ZCL_CLUST_BINARY_INPUT      = 0x000F,
    ZCL_CLUST_BINARY_OUTPUT     = 0x0010,
    ZCL_CLUST_BINARY_VALUE      = 0x0011,
    ZCL_CLUST_MULTSTA_INPUT     = 0x0012,
    ZCL_CLUST_MULTSTA_OUTPUT    = 0x0013,
    ZCL_CLUST_MULTSTA_VALUE     = 0x0014,
    ZCL_CLUST_COMMISSIONING     = 0x0015,
    ZCL_CLUST_OTA               = 0x0019,
    ZCL_CLUST_KEY_ESTAB         = 0x0800,

    ZCL_CLUST_COLOR_CTRL        = 0x0300,
    ZCL_CLUST_BLST_CFG          = 0x0301,

    ZCL_CLUST_ILLUM_MEASURE     = 0x0400,
    ZCL_CLUST_ILLUM_LEVEL_SENSE = 0x0401,
    ZCL_CLUST_TEMP_MEASURE      = 0x0402,
    ZCL_CLUST_PRESS_MEASURE     = 0x0403,
    ZCL_CLUST_FLOW_MEASURE      = 0x0404,
    ZCL_CLUST_REL_HUM_MEASURE   = 0x0405,
    ZCL_CLUST_OCCUP_SENSE       = 0x0406,

    ZCL_CLUST_PUMP              = 0x0200,
    ZCL_CLUST_THERMO            = 0x0201,
    ZCL_CLUST_FAN_CTRL          = 0x0202,
    ZCL_CLUST_THERMO_UI         = 0x0204,

    ZCL_CLUST_SHADE             = 0x0100,
    ZCL_CLUST_DOOR_LOCK         = 0x0101,
    ZCL_CLUST_WINDOW_COVER      = 0x0102,

    ZCL_CLUST_IAS_ZONE          = 0x0500,
    ZCL_CLUST_IAS_ACE           = 0x0501,
    ZCL_CLUST_IAS_WD            = 0x0502,

    ZCL_CLUST_PRICE             = 0x0700,
    ZCL_CLUST_DRLC              = 0x0701,
    ZCL_CLUST_METER             = 0x0702,
    ZCL_CLUST_MESSAGE           = 0x0703,
    ZCL_CLUST_TUNNEL            = 0x0704,
    ZCL_CLUST_PREPAYMENT        = 0x0705,

    ZCL_CLUST_ZLL_COMMS         = 0x1000,
    ZCL_CLUST_WWAH              = 0xfc57,
};

// ZCL attribute types
enum {
    ZCL_ATTR_TYPE_NULL              = 0x00,
    ZCL_ATTR_TYPE_8BIT              = 0x08,
    ZCL_ATTR_TYPE_16BIT             = 0x09,
    ZCL_ATTR_TYPE_24BIT             = 0x0a,
    ZCL_ATTR_TYPE_32BIT             = 0x0b,
    ZCL_ATTR_TYPE_40BIT             = 0x0c,
    ZCL_ATTR_TYPE_48BIT             = 0x0d,
    ZCL_ATTR_TYPE_56BIT             = 0x0e,
    ZCL_ATTR_TYPE_64BIT             = 0x0f,
    ZCL_ATTR_TYPE_BOOL              = 0x10,
    ZCL_ATTR_TYPE_8BITMAP           = 0x18,
    ZCL_ATTR_TYPE_16BITMAP          = 0x19,
    ZCL_ATTR_TYPE_24BITMAP          = 0x1a,
    ZCL_ATTR_TYPE_32BITMAP          = 0x1b,
    ZCL_ATTR_TYPE_40BITMAP          = 0x1c,
    ZCL_ATTR_TYPE_48BITMAP          = 0x1d,
    ZCL_ATTR_TYPE_56BITMAP          = 0x1e,
    ZCL_ATTR_TYPE_64BITMAP          = 0x1f,
    ZCL_ATTR_TYPE_U8                = 0x20,
    ZCL_ATTR_TYPE_U16               = 0x21,
    ZCL_ATTR_TYPE_U24               = 0x22,
    ZCL_ATTR_TYPE_U32               = 0x23,
    ZCL_ATTR_TYPE_U40               = 0x24,
    ZCL_ATTR_TYPE_U48               = 0x25,
    ZCL_ATTR_TYPE_U56               = 0x26,
    ZCL_ATTR_TYPE_U64               = 0x27,
    ZCL_ATTR_TYPE_S8                = 0x28,
    ZCL_ATTR_TYPE_S16               = 0x29,
    ZCL_ATTR_TYPE_S24               = 0x2a,
    ZCL_ATTR_TYPE_S32               = 0x2b,
    ZCL_ATTR_TYPE_S40               = 0x2c,
    ZCL_ATTR_TYPE_S48               = 0x2d,
    ZCL_ATTR_TYPE_S56               = 0x2e,
    ZCL_ATTR_TYPE_S64               = 0x2f,
    ZCL_ATTR_TYPE_8BITENUM          = 0x30,
    ZCL_ATTR_TYPE_16BITENUM         = 0x31,
    ZCL_ATTR_TYPE_FLOAT_SEMI        = 0x38,
    ZCL_ATTR_TYPE_FLOAT_SINGLE      = 0x39,
    ZCL_ATTR_TYPE_FLOAT_DOUBLE      = 0x3a,
    ZCL_ATTR_TYPE_OCTET_STRING      = 0x41,
    ZCL_ATTR_TYPE_CHAR_STRING       = 0x42,
    ZCL_ATTR_TYPE_LONG_OCTET_STRING = 0x43,
    ZCL_ATTR_TYPE_LONG_CHAR_STRING  = 0x44,
    ZCL_ATTR_TYPE_ARRAY             = 0x48,
    ZCL_ATTR_TYPE_STRUCT            = 0x4c,
    ZCL_ATTR_TYPE_SET               = 0x50,
    ZCL_ATTR_TYPE_BAG               = 0x51,
    ZCL_ATTR_TYPE_TIME_OF_DAY       = 0xe0,
    ZCL_ATTR_TYPE_TIME_DATE         = 0xe1,
    ZCL_ATTR_TYPE_UTCTIME           = 0xe2,
    ZCL_ATTR_TYPE_CLUST_ID          = 0xe8,
    ZCL_ATTR_TYPE_ATTR_ID           = 0xe9,
    ZCL_ATTR_TYPE_BACNET_OID        = 0xea,
    ZCL_ATTR_TYPE_IEEE_ADDR         = 0xf0,
    ZCL_ATTR_TYPE_SEC_KEY           = 0xf1,
    ZCL_ATTR_TYPE_INVALID           = 0xff 
};

enum {
    ZCL_REPORT_DIRECTION_REPORTED = 0x00,
    ZCL_REPORT_DIRECTION_RECEIVED = 0x01,
};

enum {
    ZCL_FRAME_TYPE_CMD_GLOBAL,
    ZCL_FRAME_TYPE_CMD_CLUSTER,
};

//cluster In or Out: 0 in(usually the server); 1 out(usually the client); 
enum{
    ZCL_CLUST_DIR_IN = 0,
    ZCL_CLUST_DIR_OUT = 1
};

struct _zclRespCbHdr{
    union{
        struct{
        /*true: aps confirm; false: zcl response*/
        uint8_t isApsConfirm   : 1; /*[0]*/
        uint8_t zclfrmtype     : 1; /*[1]*/
        }BF;
        uint8_t byte;
    }flag;
    uint8_t apsConfirmStatus;
    uint16_t clustId;
    /*below fields are only valid when this is a zcl response*/
    uint8_t respCmdId;
    uint8_t responderEp;
    uint16_t responderAddr;
};

struct _zclTxParam {
    uint8_t      dstAddrMode;
    union _zbAddr dstAddr;
    uint8_t      dstEp;
    uint8_t      srcEp;
    uint16_t     profileId;
    uint8_t      txOptions; // TxOptions for APSDE-DATA.request primitive
    uint8_t      radius;    // radius for APSDE-DATA.request primitive, 0 means no limit for radius
    bool      disZclDefaultResp;
    uint8_t   dir; //1: server to client; 0: client to server  
};

struct _zclHeader {
    // bit0-1 : frame type
    // bit2 : manufacturer specific
    // bit3 : direction
    // bit4 : disable default response
    // bit5-7 : reserved
    uint8_t  frameControl;
    uint16_t manufacturerCode; // option based on the frame control bit2
    uint8_t  seqNum;
    uint8_t  cmdId;
};

struct _zclReadAttrStatusRecord {
    uint16_t attrId;
    uint8_t status;
    uint8_t dataType;
    uint8_t *attrData;
};

struct _zclWriteAttrRecord {
    uint16_t attrId;
    uint8_t  dataType;
    uint8_t *attrData;
};

struct _zclWriteAttrStatusRecord {
    uint16_t attrId;
    uint8_t status;
};

struct _zclReportCfgRec {
    uint8_t dir;
    uint16_t attrId;
    uint8_t dataType;
    uint16_t minInterval;
    uint16_t maxInterval;
    uint64_t reportChange; //exclude non-discrete data type
    uint16_t timeoutPeriod;
};

struct _zclCfgReportRespAttrStatusRec {
    uint8_t  status;
    uint8_t  dir;
    uint16_t attrId;
};

struct _zclReadReportAttrRec {
    uint8_t dir;
    uint16_t attrId;
};

struct _zclReadReportCfgRespRec {
    uint8_t status;
    uint8_t dir;
    uint16_t attrId;
    uint8_t attrDataType;
    uint16_t minReportInterval;
    uint16_t maxReportInterval;
    uint64_t reportChange;
    uint16_t timeout;
};

struct _zclReportAttrReportRec {
    uint16_t attrId;
    uint8_t attrDataType;
    uint8_t *attrData;
};

struct _zclDisAttrReportRec {
    uint16_t attrId;
    uint8_t attrDataType;
};

// ZCL General Command Response Frame
struct _zclReadAttrResp {
    uint8_t  dataSize;
    uint8_t  *data;
};

/*
Note that write attribute status records are not included for successfully written attributes, to save bandwidth.
In the case of successful writing of all attributes, only a single write attribute status record SHALL be in
cluded in the command, with the status field set to SUCCESS and the attribute identifier field omitted.
*/
struct _zclWriteAttrResp {
    uint8_t status;
    uint8_t numOfRecords;
    struct _zclWriteAttrStatusRecord *writeAttrStatusList;
};

/*
Note that attribute status records are not included for successfully configured attributes, to save bandwidth.
In the case of successful configuration of all attributes, only a single attribute status record SHALL be in
cluded in the command, with the status field set to SUCCESS and the direction and attribute identifier fields omitted.
*/
struct _zclCfgReportResp {
    uint8_t status;
    uint8_t numOfRecords;
    struct _zclCfgReportRespAttrStatusRec *attrStatusRecordList;
};

struct _zclReadReportCfgResp {
    uint8_t numOfRecords;
    struct _zclReadReportCfgRespRec *attrReportCfgRecordList;
};

struct _zclReportAttr {
    struct _zclReportAttrReportRec *attrReportList;
};

struct _zclDefaultResp {
    uint8_t cmdId;
    uint8_t status;
};

struct _zclDiscoverAttrResp {
    uint8_t numOfRecords;
    uint8_t discoveryComplete;
    struct _zclDisAttrReportRec *attrReportList;
};

struct _zclDiscoverCmdRecResp {
    uint8_t discoveryComplete;
    uint8_t *cmdIdList;
};

struct _zclDiscoverCmdGenResp {
    uint8_t discoveryComplete;
    uint8_t *cmdIdList;
};


//  ZCL Cluster Server Command Response Frame
struct _zclIdentifyIdentifyQueryResp {
    uint8_t  srcEp;
    uint8_t  dstEp;
    uint16_t srcAddr;
    uint16_t dstAddr;
    uint16_t timeout;
};

struct _zclAddRemoveGroupResp {
    uint8_t status;
    uint16_t groupId;
};

struct _zclViewGroupResp {
    uint8_t status;
    uint16_t groupId;
    uint8_t *groupName;
};

struct _zclGetGroupMembershipResp {
    uint8_t capacity;
    uint8_t groupCount;
    uint16_t *groupList;
};

struct _zclAddRemoveStoreSceneResp {
    uint8_t status;
    uint16_t groupId;
    uint8_t sceneId;
};

struct _zclRemoveAllSceneResp {
    uint8_t status;
    uint16_t groupId;
};

struct _zclCopySceneResp {
    uint8_t status;
    uint16_t groupIdentifierFrom;
    uint8_t sceneIdentifierFrom;
};

struct _zclGetSceneMembershipResp {
    uint8_t status;
    uint8_t capacity;
    uint16_t groupId;
    uint8_t sceneCount;
    uint8_t* sceneList;
};

struct _zclViewSceneResp {
    uint8_t status;
    uint16_t groupId;
    uint8_t sceneId;
};

struct _zclWwahApsLinkKeyAuthQueryResp{
    uint16_t clusterId;
    uint8_t authStatus;
};

struct _zclWwahApsAckReqQueryResp{
    uint8_t numOfExemptCluster;
    uint16_t *clusterIdList;
};

struct _zclWwahTcForClusterSvrQueryResp{
    uint8_t numOfCluster;
    uint16_t *clusterIdList;
};

struct _zclBeaconSurvey{
    uint16_t deviceShortAddr;
    int8_t rssi;
    uint8_t classifiationMask;
};

struct _zclWwahSurveyBeaconsResp{
    uint8_t numOfBeacons;
    struct _zclBeaconSurvey *beaconSurveyList;
};

union _zclResp
{
    // General Command Response Frame
    struct _zclReadAttrResp              readAttrResp;
    struct _zclWriteAttrResp             writeAttrResp;
    struct _zclCfgReportResp             configReportResp;
    struct _zclReadReportCfgResp         readReportCfgResp;
    struct _zclReportAttr                reportAttResp;
    struct _zclDefaultResp               defaultResp;
    struct _zclDiscoverAttrResp          discoverAttrResp;
    struct _zclDiscoverCmdRecResp        discoverCmdRecResp;
    struct _zclDiscoverCmdGenResp        discoverCmdGenResp;

    // Cluster Server Command
    struct _zclIdentifyIdentifyQueryResp identifyQueryResp;
    struct _zclAddRemoveGroupResp        addGroupResp;
    struct _zclAddRemoveGroupResp        removeGroupResp;
    struct _zclViewGroupResp             viewGroupResp;
    struct _zclGetGroupMembershipResp    getGroupMembershipResp;
    struct _zclAddRemoveStoreSceneResp   addSceneResp;
    struct _zclAddRemoveStoreSceneResp   removeSceneResp;
    struct _zclAddRemoveStoreSceneResp   storeSceneResp;
    struct _zclRemoveAllSceneResp        removeAllSceneResp;
    struct _zclCopySceneResp             copySceneResp;
    struct _zclGetSceneMembershipResp    getSceneMembershipResp;
    struct _zclViewSceneResp             viewSceneResp;
    struct _zclWwahApsLinkKeyAuthQueryResp apsLinkKeyAuthQueryResp;
    struct _zclWwahApsAckReqQueryResp        apsAckReqQueryResp;
    struct _zclWwahTcForClusterSvrQueryResp tcForClusterSvrQueryResp;
    struct _zclWwahSurveyBeaconsResp     surveryBeaconResp;  
};

// register cluster event callback(usually the attribute changed callback)
// definition of evtId/evtParam can be found in corresponding cluster header files, starting with keyword "ZCL_EVT_"
typedef zbRet_t (* _clustCb_t)(uint8_t ep, uint8_t evtId, uint8_t * evtParam);

// zcl command response callback
//only when apsConfirmStatus is SUCC(0x00) and isApsConfirm is false, respMessage is valid.
typedef zbRet_t (*_zclRespCb_t)(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage);

typedef zbRet_t (* _reportCb_t)(uint16_t clustId, uint8_t srcEp, uint16_t srcAddr, void *zclPayload, uint8_t zclPayloadLen);

// send ZCL general command to remote device
zbRet_t zcl_sendReadAttr (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t attrCount, const uint16_t * attrId, _zclRespCb_t cb);
zbRet_t zcl_sendWriteAttr (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t recCount, struct _zclWriteAttrRecord * attrRec, _zclRespCb_t cb);
zbRet_t zcl_sendWriteAttrUndiv (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t recCount, struct  _zclWriteAttrRecord * attrRec, _zclRespCb_t cb);
zbRet_t zcl_sendWriteAttrNoResp (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t recCount, struct  _zclWriteAttrRecord * attrRec, _zclRespCb_t cb);
zbRet_t zcl_sendCfgReport (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t recCount, struct  _zclReportCfgRec * rptRec, _zclRespCb_t cb);
zbRet_t zcl_sendReadReportCfg (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t recCount, struct  _zclReadReportAttrRec * attrRec, _zclRespCb_t cb);
zbRet_t zcl_sendDiscoverAttr (struct _zclTxParam * apsParam, uint16_t clustId, uint16_t startAttrId, uint8_t maxAttrId, _zclRespCb_t cb);
//zbRet_t zcl_sendDiscoverCmdReceived (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t startCmdId, uint8_t maxCmdId, _zclRespCb_t cb);
//zbRet_t zcl_sendDiscoverCmdGenerated (struct _zclTxParam * apsParam, uint16_t clustId, uint8_t startCmdId, uint8_t maxCmdId, _zclRespCb_t cb);


// operate attribute on local device
zbRet_t zcl_setAttr(uint16_t clustId, uint16_t attrId, uint8_t * data,  uint8_t size, uint8_t ep);
zbRet_t zcl_getAttr(uint16_t clustId, uint16_t attrId, uint8_t * data,  uint8_t * size, uint8_t ep);
zbRet_t zcl_setClientAttr(uint16_t clustId, uint16_t attrId, uint8_t * data,  uint8_t size, uint8_t ep);
zbRet_t zcl_getClientAttr(uint16_t clustId, uint16_t attrId, uint8_t * data,  uint8_t * size, uint8_t ep);
zbRet_t zcl_setLocalReport(uint8_t srcEp, uint16_t clusterId, uint16_t attrId, uint16_t minReportItvl,
                                       uint16_t maxReportItvl, uint8_t* reportableChange, uint8_t data_size);

// not support for all the data type, especially for the Discrete type;
// see 07-5123-07-ZigbeeClusterLibrary_Revision_7.pdf, 2.6.2 Data Types
// for variable-length attributes, *data is the pointer to the value storage and is used to calc size.
uint8_t zcl_getAttrSizeByType(uint8_t dataType, uint8_t *data);

zbRet_t zcl_registerClustCb(uint16_t clustId, _clustCb_t cb);
zbRet_t zcl_registerReportCb(_reportCb_t cb);

#endif
