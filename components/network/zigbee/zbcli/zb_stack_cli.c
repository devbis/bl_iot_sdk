#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <bl_uart.h>
#include "cli.h"

#include "utils_string.h"
#include "zb_common.h"
#include "zb_zdp.h"
#include "zb_aps.h"
#include "zb_psb.h"
#include "zcl_common.h"
#include "zcl_identify.h"
#include "zcl_groups.h"
#include "zcl_scenes.h"
#include "zcl_onOff.h"
#include "zcl_level.h"
#include "zcl_ota.h"
#include "zcl_color.h"
#include "zb_nwk.h"
#include "zb_mac.h"
#include "zcl_wwah.h"

#include "zb_stack_cli.h"
#if defined(BL702)
#include "bl702_glb.h"
#elif defined(BL616)
#include "bl606p_glb.h"
#elif defined(BL808)
#include "bl808_glb.h"
#endif

static struct _zclTxParam glb_zclTxParam;

static void zigbee_apsRadiusSetup(uint8_t radius)
{
    glb_zclTxParam.radius = radius;
}

static void zigbee_apsFrameDstAddrSetup(uint8_t dstAddrMode, union _zbAddr dstAddr)
{
    glb_zclTxParam.dstAddrMode = dstAddrMode;

    if((dstAddrMode == ZB_APS_ADDR_MODE_SHORT) || (dstAddrMode == ZB_APS_ADDR_MODE_GROUP))
    {
        glb_zclTxParam.dstAddr.shortAddr = dstAddr.shortAddr;
    }
    else if (dstAddrMode == ZB_APS_ADDR_MODE_IEEE)
    {
        memcpy(glb_zclTxParam.dstAddr.ieeeAddr, dstAddr.ieeeAddr, sizeof(dstAddr.ieeeAddr));
    }
    else
    {
        printf("Reserved dstAddrMode \r\n");
    }
}

static void zigbee_apsFrameEPSetup(uint8_t srcEp, uint8_t dstEp)
{
    glb_zclTxParam.srcEp = srcEp;
    glb_zclTxParam.dstEp = dstEp;
}

static void zigbee_apsFrameProfileIdSetup(uint16_t profileId)
{
    glb_zclTxParam.profileId = profileId;
}

static void zigbee_setFrameDirection(uint8_t dir)
{
    glb_zclTxParam.dir = dir;
}

static void zigbee_apsFrameTxOptionsSetup(uint8_t txOptions)
{
    glb_zclTxParam.txOptions = txOptions;
}

static void zigbee_apsFrameDefaultRespSetup(bool enable)
{
    glb_zclTxParam.disZclDefaultResp= !enable;
}


/***************************
* ZDP Callback
****************************/
zbRet_t zdp_nwkAddrRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }
    if(respMessage)
    {
        printf("zdp_nwkAddrRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_nwkAddrRspCb status 0x%x\r\n", respMessage->nwkAddrResp.status);
        
        for(uint8_t i = 0; i < sizeof(respMessage->nwkAddrResp.ieeeAddrRemoteDev); i++)
        {
            printf("ieeeAddr[%d]: 0x%x\r\n", i, respMessage->nwkAddrResp.ieeeAddrRemoteDev[i]);
        }
    
        printf("nwkAddrRemoteDev: 0x%2x\r\n", respMessage->nwkAddrResp.nwkAddrRemoteDev);
    }
    return ZB_SUCC;
}

zbRet_t zdp_ieeeAddrRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("zdp_ieeeAddrRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_ieeeAddrRspCb status 0x%x\r\n", respMessage->ieeeAddrResp.status);
        
        for(uint8_t i = 0; i < 8; i++)
        {
            printf("ieeeAddrRemoteDev[%d]: 0x%x\r\n",
                   i, respMessage->ieeeAddrResp.ieeeAddrRemoteDev[i]);
        }
    }
    printf("addr :0x%2x\r\n", respMessage->ieeeAddrResp.nwkAddrRemoteDev);
    return ZB_SUCC;
}

zbRet_t zdp_nodeDescRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("Enter zdp_nodeDescRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_nodeDescRspCb status 0x%x nwk:0x%2x \r\n",
                respMessage->nodeDescResp.status,
                respMessage->nodeDescResp.nwkAddrOfInterest);
        
        for(uint8_t i = 0; i < sizeof(respMessage->nodeDescResp.nodeDescriptor);i++)
        {
            printf("nodeDescriptor[%d]:0x%x\r\n", i, respMessage->nodeDescResp.nodeDescriptor[i]);
        }
    }
    return ZB_SUCC;
}

zbRet_t zdp_powerDescRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }
    if(respMessage)
    {
        printf("Enter zdp_powerDescRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_powerDescRspCb status 0x%x nwkAddrOfInterest:0x%x \r\n",
                respMessage->powerDescResp.status,
                respMessage->powerDescResp.nwkAddrOfInterest);
        printf("PowerDescriptor[0]: 0x%x,\r\nPowerDescriptor[0]: 0x%x\r\n",
                respMessage->powerDescResp.powerDescriptor[0],
                respMessage->powerDescResp.powerDescriptor[1]);
    }

    return ZB_SUCC;
}

zbRet_t zdp_simpleDescRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("zdp_simpleDescRspCb status 0x%x, addr:0x%2x\r\n",
                respMessage->simpleDescResp.status,
                srcAddrOfResponse);
    
        if(respMessage->simpleDescResp.status == 0)
        {
            for(uint8_t i = 0; i < respMessage->simpleDescResp.inputClustCount; i++)
            {
                printf("input cluster: 0x%2x\r\n", respMessage->simpleDescResp.inputClustList[i]);
            }
    
            for(uint8_t i = 0; i < respMessage->simpleDescResp.outputClustCount; i++)
            {
                printf("output cluster: 0x%2x\r\n", respMessage->simpleDescResp.outputClustList[i]);
            }
        }
     }
    return ZB_SUCC;
}

zbRet_t zdp_activeEpRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }
    if(respMessage)
    {
        printf("zdp_activeEpRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_activeEpRspCb status:0x%x, nwk:0x%2x, activeEPCnt:0x%x \r\n",
               respMessage->activeEpResp.status,
               respMessage->activeEpResp.nwkAddrOfInterest,
               respMessage->activeEpResp.activeEPCount);
        for(uint8_t i = 0; i < respMessage->activeEpResp.activeEPCount; i++)
        {
            printf("active ep[%d] 0x%x\r\n", i, respMessage->activeEpResp.activeEPList[i]);
        }
    }

    return ZB_SUCC;
}

zbRet_t zdp_matchDescRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }
    if(respMessage)
    {
        printf("zdp_matchDescRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_matchDescRspCb status 0x%x nwk:0x%2x, match ep length:0x%x \r\n",
                respMessage->matchDescResp.status,
                respMessage->matchDescResp.nwkAddrOfInterest,
                respMessage->matchDescResp.matchLength);
     
        for(uint8_t i = 0; i < respMessage->matchDescResp.matchLength; i++)
        {
            printf("match Ep[%d]: 0x%x\r\n", i, respMessage->matchDescResp.matchList[i]);
        }
    }
    return ZB_SUCC;
}

zbRet_t zdp_serverDisRspCb(uint16_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("zdp_serverDisRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_serverDisRspCb status 0x%x serverMask:0x%2x\r\n",
                respMessage->sysServerDiscoveryResp.status,
                respMessage->sysServerDiscoveryResp.serverMask);
    }
    
    return ZB_SUCC;
}

zbRet_t zdp_bindRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("zdp_bindRspCb status:0x%x, src: 0x%2x\r\n",
               respMessage->bindResp.status,
               srcAddrOfResponse);
    }
    return ZB_SUCC;
}

zbRet_t zdp_unbindRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }
    if(respMessage)
    {
        printf("zdp_unbindRspCb status:0x%x, src: 0x%2x\r\n",
               respMessage->unbindResp.status,
               srcAddrOfResponse);
    }
    return ZB_SUCC;
}

zbRet_t zdp_mgmtLQIRspCb(uint16_t apsConfirmStatus,  uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("zdp_mgmtLQIRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_mgmtLQIRspCb status 0x%x neighborTableEntries:0x%x\r\n"
               "startIndex: 0x%x, neighborTableListCount:0x%x\r\n",
                respMessage->mgmtLQIResp.status,
                respMessage->mgmtLQIResp.neighborTableEntries,
                respMessage->mgmtLQIResp.startIndex,
                respMessage->mgmtLQIResp.neighborTableListCount);
    
        for(uint8_t i = 0; i < respMessage->mgmtLQIResp.neighborTableListCount; i++)
        {
            printf("nwkAddr:0x%2x, mask1:0x%x, mask2:0x%x, depth:0x%x, lqi:0x%x\r\n", 
                   respMessage->mgmtLQIResp.neighborTableList[i].networkAddress,
                   respMessage->mgmtLQIResp.neighborTableList[i].maskUnion1,
                   respMessage->mgmtLQIResp.neighborTableList[i].maskUnion2,
                   respMessage->mgmtLQIResp.neighborTableList[i].depth,
                   respMessage->mgmtLQIResp.neighborTableList[i].lqi);
        }
    }

    return ZB_SUCC;
}

zbRet_t zdp_mgmtRTGRspCb(uint16_t apsConfirmStatus,  uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("Enter zdp_mgmtRTGRspCb: 0x%2x\r\n", srcAddrOfResponse);
        printf("zdp_mgmtRTGRspCb status 0x%x routingTableEntries:0x%x \r\n"
               "startIndex: 0x%x, routingTableListCount:0x%x\r\n",
                respMessage->mgmtRtgResp.status,
                respMessage->mgmtRtgResp.routingTableEntries,
                respMessage->mgmtRtgResp.startIndex,
                respMessage->mgmtRtgResp.routingTableListCount);
        
        for(uint8_t i = 0; i < respMessage->mgmtRtgResp.routingTableListCount; i++)
        {
            printf("dstAddr:0x%2x, mask:0x%x, nextHopAddr:0x%2x\r\n",
                   respMessage->mgmtRtgResp.routingTableList[i].dstAddr,
                   respMessage->mgmtRtgResp.routingTableList[i].maskUnion1,
                   respMessage->mgmtRtgResp.routingTableList[i].nextHopAddr);
        }
    }
    return ZB_SUCC;
}

zbRet_t zdp_nwkUpdateNotifyCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("%s: 0x%2x\r\n", __func__, srcAddrOfResponse);
        printf("%s: status 0x%x scannedChannels:0x%lx, totalTransmissions:%d\r\n"
               "transFailures:%d, scannedChannelsListCnt:%d\r\n",__func__, 
                respMessage->mgmtNwkUpdateNotify.status,
                respMessage->mgmtNwkUpdateNotify.scannedChannels,
                respMessage->mgmtNwkUpdateNotify.totalTransmissions,
                respMessage->mgmtNwkUpdateNotify.transFailures, 
                respMessage->mgmtNwkUpdateNotify.scannedChannelsListCnt);
    
 
        for(uint8_t i = 0; i < respMessage->mgmtNwkUpdateNotify.scannedChannelsListCnt; i++)
        {
            printf("Energe value[%d]: 0x%x\r\n", i, respMessage->mgmtNwkUpdateNotify.energyVals[i]);
        }
    }
    return ZB_SUCC;
}

zbRet_t zdp_mgmtLeaveRspCb(uint8_t apsConfirmStatus, uint16_t srcAddrOfResponse, union _zdpResp *respMessage)
{
    if(apsConfirmStatus && !respMessage)
    {
        printf("%s, aps confirm error (0x%x)\r\n", __func__, apsConfirmStatus);
        return ZB_ERR_FAIL;
    }

    if(respMessage)
    {
        printf("%s: 0x%2x\r\n", __func__, srcAddrOfResponse);
        printf("%s: status 0x%x \r\n",__func__, 
                respMessage->mgmtLeaveResp.status);
    }

    return ZB_SUCC;
}

void zb_zcl_resp_error(uint8_t nStatus)
{
     switch(nStatus){
        case ZB_MAC_NO_ACK:
            printf("No mac ack\r\n");
        break;
        case ZB_NWK_ROUTE_ERROR:
            printf("nwk route error\r\n");
        break;
        case ZB_APS_NO_ACK:
            printf("aps no ack\r\n");
        break;
        case ZCL_STATUS_TIMEOUT:
            printf("zcl timeout\r\n");
        break;
        default:
            printf("Error code is 0x%x\r\n", nStatus);
     }
}

zbRet_t zcl_generalCommandRespCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_generalCommandRespCb\r\n");

    if (respCbHdr->apsConfirmStatus) {
        printf("Error: status=0x%2x\r\n", respCbHdr->apsConfirmStatus);
        return ZB_SUCC;
    }

    switch (respCbHdr->respCmdId)
    {
        case ZCL_CMD_READ_ATTR_RESP:
            {
                printf("Number of attributes : 0x%x\r\n", respMessage->readAttrResp.dataSize);

                for (uint8_t i = 0; i < respMessage->readAttrResp.dataSize; i++)
                {
                    printf("read attr[%d] is 0x%x\r\n", i, respMessage->readAttrResp.data[i]);
                }
            }
            break;
        case ZCL_CMD_WRITE_ATTR_RESP:
            {
                printf("Write attr response, status=0x%x\r\n", respMessage->writeAttrResp.status);

                for (uint8_t i = 0; i < respMessage->writeAttrResp.numOfRecords; i++)
                {
                    printf("write attrId=0x%x result is 0x%x\r\n", respMessage->writeAttrResp.writeAttrStatusList[i].attrId, respMessage->writeAttrResp.writeAttrStatusList[i].status);
                }
            }
            break;
        case ZCL_CMD_CONFIG_REPORT_RESP:
            {
                printf("Config report response status=0x%x\r\n", respMessage->configReportResp.status);

                for (uint8_t i = 0; i < respMessage->configReportResp.numOfRecords; i++)
                {
                    printf("cfg report for attrId=0x%x, result is 0x%x\r\n", respMessage->configReportResp.attrStatusRecordList[i].attrId, respMessage->configReportResp.attrStatusRecordList[i].status);
                }
            }
            break;
        case ZCL_CMD_READ_REPORT_CFG_RESP:
            {
                printf("Number of attributes : 0x%x\r\n", respMessage->readReportCfgResp.numOfRecords);
                for (uint8_t i = 0; i < respMessage->readReportCfgResp.numOfRecords; i++)
                {
                    printf("recv cfg of attr=0x%x: dir=0x%d, status=0x%x, dataType=0x%x, minItvl=%d, maxItvl=%d, reportableChange=%lld, timeout=%d\r\n",
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].attrId,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].dir,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].status,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].attrDataType,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].minReportInterval,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].maxReportInterval,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].reportChange,
                            respMessage->readReportCfgResp.attrReportCfgRecordList[i].timeout);
                }
            }
            break;
        case ZCL_CMD_DISC_ATTR_RESP:
            {
                printf("Number of attributes : 0x%x\r\n", respMessage->discoverAttrResp.numOfRecords);
                for (uint8_t i = 0; i < respMessage->discoverAttrResp.numOfRecords; i++)
                {
                    printf("attr=0x%x, dataType=0x%x\r\n",
                           respMessage->discoverAttrResp.attrReportList[i].attrId,
                           respMessage->discoverAttrResp.attrReportList[i].attrDataType);
                }
                printf("Discover complete is : %d\r\n", respMessage->discoverAttrResp.discoveryComplete);
            }
            break;
        default:
            break;
    }

    return ZB_SUCC;
}

void zbcli_startup(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_nwk_leave(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_form_network(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_channel(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_permit_join(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_rejoin(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_role(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_change_role(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_form_distributed_nwk(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_concentrator(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_register_dev(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zdp_bind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_unbind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_nwk_addr_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_ieee_addr_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_active_ep_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_match_simple_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_simple_des_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_node_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_power_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_leave_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zdp_nwk_update_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_apsme_add_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_apsme_rm_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_apsme_rm_all_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_apsme_bind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_apsme_unbind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_cfg_report(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_read_report_cfg(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_identify(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_identify_query(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_add_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_view_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_get_group_membership(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_remove_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_removeAll_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_add_group_if_identifying(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_add_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_view_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_remove_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_removeAll_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_store_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_recall_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_get_scene_membership(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_onoff(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_move_to_level_with_onoff(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_ota_start(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_ota_progress_get(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_ota_enable_downgrade(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_move_to_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_step_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_to_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_step_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_to_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_step_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_to_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_step_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_move_to_hue_and_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_en_move_to_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_en_move_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_en_step_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_en_move_to_hue_and_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_stop_move_step(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_color_loop_set(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_zcl_disc_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_read_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_write_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_reset(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_reboot(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_get_mac(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_tx_power(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_get_local_clust_list(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_local_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_get_local_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_get_link_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_link_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

void zbcli_enable_defresp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_tx_options(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
#if defined(CFG_ZIGBEE_TOUCHLINK)
void zbcli_enable_touchLink(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_set_touchlink_product_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
#endif

void zbcli_set_frame_dir(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_simple_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_enable_aps_link_key_auth_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_disable_aps_link_key_auth_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_aps_link_key_auth_query_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_enable_rejoin_algorithm_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_enable_periodic_router_checkins_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_set_pending_nwk_update_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_req_aps_acks_on_unicasts_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_debug_report_query_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_survey_beacon_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);
void zbcli_zcl_wwah_use_tc_for_cluster_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv);

// Zigbee Cli Description
const struct cli_command zbCustomerCmdSet[] STATIC_CLI_CMD_ATTRIBUTE = {
// NWK: zb network refer commands
{ "zb_start", "startup network auto, after set_role 0/1/2", zbcli_startup},
{ "zb_nwk_leave", "request the device to leave network", zbcli_nwk_leave },
{ "zb_form", "form network with a fixed PANID and Channel", zbcli_form_network },
{ "zb_set_channel", "set channel(mask) ", zbcli_set_channel},
{ "zb_rejoin", "rejoin network", zbcli_rejoin},
{ "zb_permit", "permit join", zbcli_permit_join },
{ "zb_set_role", "set zigbee device role", zbcli_set_role },
{ "zb_change_role", "change zigbee device role", zbcli_change_role },
{ "zb_form_distributed_nwk", "form a distributed network", zbcli_form_distributed_nwk },

{ "zb_register_dev", "register the device(include ep and cluster)", zbcli_register_dev },

// Keys Management
{ "zb_get_link_key", "get non-TC device(such as zr) link key", zbcli_get_link_key},
{ "zb_set_link_key", "set non-TC device(such as zr) link key", zbcli_set_link_key},


// ZDP: zb device and service discovery clients service commands 
{ "zb_zdp_nwk_addr_req", "send network address request", zbcli_zdp_nwk_addr_req },
{ "zb_zdp_ieee_addr_req", "send IEEE address request", zbcli_zdp_ieee_addr_req },
{ "zb_zdp_node_desc_req", "send node description request", zbcli_zdp_node_desc_req },
{ "zb_zdp_power_desc_req", "send power description request", zbcli_zdp_power_desc_req },
{ "zb_zdp_simple_des_req", "send simple description request", zbcli_zdp_simple_des_req },
{ "zb_zdp_active_ep_req", "send active endpoint request", zbcli_zdp_active_ep_req },
{ "zb_zdp_match_desc_req", "send match simple descriptor request", zbcli_zdp_match_simple_desc_req },
{ "zb_zdp_leave_req", "send mgmt leave req", zbcli_zdp_leave_req},
{ "zb_zdp_nwk_update_req", "send mgmt network update request", zbcli_zdp_nwk_update_req},

// ZDP: zb bind/unbind
{ "zb_zdp_bind", "send bind", zbcli_zdp_bind_req },
{ "zb_zdp_unbind", "send unbind", zbcli_zdp_unbind_req },

// APSME:
{ "zb_apsme_add_group", "add local ep group", zbcli_apsme_add_group },
{ "zb_apsme_rm_group", "remove local ep group", zbcli_apsme_rm_group},
{ "zb_apsme_rmall_group", "remove all local ep group", zbcli_apsme_rm_all_group},
{ "zb_apsme_bind", "apsme bind", zbcli_apsme_bind_req},
{ "zb_apsme_unbind", "apsme unbind", zbcli_apsme_unbind_req},

// ZCL: zb zcl general commands
{ "zb_zcl_read", "send zcl read", zbcli_zcl_read_attr },
{ "zb_zcl_write", "send zcl write", zbcli_zcl_write_attr },
{ "zb_zcl_cfg_report", "send config report cmd", zbcli_zcl_cfg_report },
{ "zb_zcl_read_report_cfg", "send config report cmd", zbcli_zcl_read_report_cfg },
{ "zb_zcl_disc_attr", "discover attributes", zbcli_zcl_disc_attr },
// ZCL: zb zcl clusters commands
{ "zb_zcl_identify", "send identify", zbcli_zcl_identify },
{ "zb_zcl_identify_query", "send identify query", zbcli_zcl_identify_query },

{ "zb_zcl_group_add", "send add group cmd", zbcli_zcl_add_group },
{ "zb_zcl_group_view", "send view group cmd", zbcli_zcl_view_group },
{ "zb_zcl_group_get_group_membership", "send get group membership cmd", zbcli_zcl_get_group_membership },
{ "zb_zcl_group_remove", "send remove group cmd", zbcli_zcl_remove_group },
{ "zb_zcl_group_removeAll", "send removeAll group cmd", zbcli_zcl_removeAll_group },
{ "zb_zcl_group_add_group_if_identifying", "send add group if device is identifying", zbcli_zcl_add_group_if_identifying },

{ "zb_zcl_scene_add_scene", "send add scene cmd", zbcli_zcl_add_scene },
{ "zb_zcl_scene_view_scene", "send view scene cmd", zbcli_zcl_view_scene },
{ "zb_zcl_scene_remove_scene", "send remove scene cmd", zbcli_zcl_remove_scene },
{ "zb_zcl_scene_removeAll_scene", "send remove scene cmd", zbcli_zcl_removeAll_scene },
{ "zb_zcl_scene_store_scene", "send remove scene cmd", zbcli_zcl_store_scene },
{ "zb_zcl_scene_recall_scene", "send remove scene cmd", zbcli_zcl_recall_scene },
{ "zb_zcl_scene_get_scene_membership", "send remove scene cmd", zbcli_zcl_get_scene_membership },

{ "zb_zcl_onoff", "send zcl on-off cmd", zbcli_zcl_onoff },
{ "zb_enable_defresp", "enble or disable defresp", zbcli_enable_defresp },
{ "zb_set_txoptions", "set tx options", zbcli_set_tx_options },
{ "zb_zcl_set_dir", "set zcl frame direction", zbcli_set_frame_dir },

{ "zb_zcl_move_to_level_with_onoff", "send zcl move to level with onoff", zbcli_zcl_move_to_level_with_onoff},

{ "zb_zcl_ota_start", "send a OTA QueryNextImageReq", zbcli_zcl_ota_start},
{ "zb_zcl_ota_progress_get", "get progress of current ota", zbcli_zcl_ota_progress_get},
{ "zb_zcl_ota_enable_downgrade", "enable ota downgrade", zbcli_zcl_ota_enable_downgrade},

{ "zb_zcl_move_to_color_temp", "send zcl move to color temperature", zbcli_zcl_move_to_color_temp},
{ "zb_zcl_move_color_temp", "send zcl move color temperature", zbcli_zcl_move_color_temp},
{ "zb_zcl_step_color_temp", "send zcl step color temperature", zbcli_zcl_step_color_temp},
{ "zb_zcl_move_to_color", "send zcl move to color", zbcli_zcl_move_to_color},
{ "zb_zcl_move_color", "send zcl move color", zbcli_zcl_move_color},
{ "zb_zcl_step_color", "send zcl step color", zbcli_zcl_step_color},
{ "zb_zcl_move_to_hue", "send zcl move to hue", zbcli_zcl_move_to_hue},
{ "zb_zcl_move_hue", "send zcl move hue", zbcli_zcl_move_hue},
{ "zb_zcl_step_hue", "send zcl step hue", zbcli_zcl_step_hue},
{ "zb_zcl_move_to_saturation", "send zcl move to saturation", zbcli_zcl_move_to_saturation},
{ "zb_zcl_move_saturation", "send zcl move saturation", zbcli_zcl_move_saturation},
{ "zb_zcl_step_saturation", "send zcl step saturation", zbcli_zcl_step_saturation},
{ "zb_zcl_move_to_hue_and_saturation", "send zcl move to hue and saturation", zbcli_zcl_move_to_hue_and_saturation},
{ "zb_zcl_en_move_to_hue", "send zcl enhanced move to hue", zbcli_zcl_en_move_to_hue},
{ "zb_zcl_en_move_hue", "send zcl enhanced move hue", zbcli_zcl_en_move_hue},
{ "zb_zcl_en_step_hue", "send zcl enhanced step hue", zbcli_zcl_en_step_hue},
{ "zb_zcl_en_move_to_hue_and_saturation", "send zcl enhanced move to hue and saturation", zbcli_zcl_en_move_to_hue_and_saturation},
{ "zb_zcl_stop_move_step", "send zcl stop move step", zbcli_zcl_stop_move_step},
{ "zb_zcl_color_loop_set", "send zcl color loop set", zbcli_zcl_color_loop_set},

//wwah command
{ "zb_zcl_wwah_simple_cmd", "send zcl wwah cmd without payload", zbcli_zcl_wwah_simple_cmd},
{ "zb_zcl_wwah_enable_aps_link_key_auth_cmd", "send zcl wwah enable aps link key authorization", zbcli_zcl_wwah_enable_aps_link_key_auth_cmd},
{ "zb_zcl_wwah_disable_aps_link_key_auth_cmd", "send zcl wwah disable aps link key authorization", zbcli_zcl_wwah_disable_aps_link_key_auth_cmd},
{ "zb_zcl_wwah_aps_link_key_auth_query_cmd", "send zcl wwah aps link key authorization query", zbcli_zcl_wwah_aps_link_key_auth_query_cmd},
{ "zb_zcl_wwah_enable_rejoin_algorithm_cmd", "send zcl wwah enable rejoin algorithm", zbcli_zcl_wwah_enable_rejoin_algorithm_cmd},
{ "zb_zcl_wwah_enable_periodic_router_checkins_cmd", "send zcl wwah enable periodic router check-ins", zbcli_zcl_wwah_enable_periodic_router_checkins_cmd},
{ "zb_zcl_wwah_set_pending_nwk_update_cmd", "send zcl wwah set pending nwk update", zbcli_zcl_wwah_set_pending_nwk_update_cmd},
{ "zb_zcl_wwah_req_aps_acks_on_unicasts_cmd", "send zcl wwah require aps acks on unicasts", zbcli_zcl_wwah_req_aps_acks_on_unicasts_cmd},
{ "zb_zcl_wwah_debug_report_query_cmd", "send zcl wwah debug report query", zbcli_zcl_wwah_debug_report_query_cmd},
{ "zb_zcl_wwah_survey_beacon_cmd", "send zcl wwah survey beacon", zbcli_zcl_wwah_survey_beacon_cmd},
{ "zb_zcl_wwah_use_tc_for_cluster_cmd", "send zcl wwah use trust center for cluster", zbcli_zcl_wwah_use_tc_for_cluster_cmd},

// Common: zb local
{ "zb_reset", "reset the zigbee flash", zbcli_reset },
{ "zb_reboot", "software reboot chip", zbcli_reboot },
{ "zb_get_mac", "get local mac", zbcli_get_mac},
{ "zb_set_tx_power", "set tx poewr, 0/10/14", zbcli_set_tx_power},
{ "zb_get_clust_list", "get local cluster lists", zbcli_get_local_clust_list},
{ "zb_set_local_attr", "set local zcl attributes", zbcli_set_local_attr},
{ "zb_get_local_attr", "get local zcl attributes", zbcli_get_local_attr},

//touchlink 
#if defined(CFG_ZIGBEE_TOUCHLINK)
{ "zb_enable_touchlink", "Enable or disable touchlink", zbcli_enable_touchLink},
{ "zb_set_touchlink_product_key", "set touchlink product key", zbcli_set_touchlink_product_key},
#endif
};

/*
* Network Magangement API
*/
void zbcli_startup(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_start \r\n");
        return;
    }
    else
    {
        zb_start();
    }
}

void zbcli_nwk_leave(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t device_ieee_addr[8];
    uint8_t remove_children = 0, rejoin =0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 3;
    zbRet_t ret = ZB_SUCC;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_nwk_leave <device_ieee_addr> <remove_children> <rejoin>\r\n"
                "device_ieee_addr - <uint8_t array[8]>: the 64-bit IEEE adress of the entity to be removed from the nwk\r\n"
                "remove_children - <bool>: whether to remove children\r\n"
                "rejoin - <bool>: need rejoin \r\n");
        return;
    }
    else
    {
        get_bytearray_from_string(&argv[para_cnt++], device_ieee_addr, 8);
        get_uint8_from_string(&argv[para_cnt++], &remove_children);
        get_uint8_from_string(&argv[para_cnt++], &rejoin);

        ret = zb_nlmeLeave(device_ieee_addr, remove_children, rejoin);
        if(ret)
            printf("%s, failed with status 0x%x\r\n", __func__, ret);
    }
}

void zbcli_form_network(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t wPANID = 0xffff;
    uint8_t channel = 11;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_form <channel> <PANID>\r\n"
                "channel - <uint8_t>: zigbee network channel 11-26 \r\n"
                "PANID - <uin16_t>: network pan id\r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &channel);
        get_uint16_from_string(&argv[para_cnt++], &wPANID);

        zb_setChannelMask(ALL_802_15_4_CHANNELS_MASK & (1 << channel));
        zb_setPanId(wPANID);
        zb_start();
    }
}

void zbcli_set_channel(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t channel = 11;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_channel <channel> r\n"
                "channel - <uint8_t>: zigbee network channel 11-26 \r\n"
                );
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &channel);
        if((channel >= 11) && (channel <= 26))
        {
            zb_setChannelMask(ALL_802_15_4_CHANNELS_MASK & (1 << channel));
        }
    }
}

void zbcli_rejoin(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t bSecuredRejoin = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_rejoin <bRejoinSecured>\r\n"
                "bRejoinSecured <boolean> 0: TC rejoin; 1: secured rejoin\r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &bSecuredRejoin);
        zb_rejoin(bSecuredRejoin);
    }
}

void zbcli_permit_join(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t nPermitDuration=0; 
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_permit <duration>\r\n"
                "duration - <uint8_t> permit join time, 0-255 seconds, 0 means close, 255 means forever");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &nPermitDuration);
        zb_permitJoin(nPermitDuration);
    }
}

void zbcli_set_role(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t nDeviceRole;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_role <nDeviceRole>\r\n"
                "nDeviceRole - <uint8_t> 0(ZC)|1(ZR)|2(ZED)\r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &nDeviceRole);
        zb_setRole(nDeviceRole);
    }
}

void zbcli_change_role(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t nDeviceRole;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_change_role <nDeviceRole>\r\n"
                "nDeviceRole - <uint8_t> 0(ZC)|1(ZR)|2(ZED)\r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &nDeviceRole);
        zb_changeRole(nDeviceRole);
    }
}

void zbcli_form_distributed_nwk(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_form_distributed_nwk\r\n");
        return;
    }
    else
    {
        zb_formDistributedNwk();
    }
}

void zbcli_register_dev(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t ep = 0;
    uint16_t profile_id = 0;
    uint16_t device_id = 0;
    uint8_t input_clust_num, output_clust_num = 0;
    uint16_t *input_clust_id=NULL;
    uint16_t *output_clust_id=NULL;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_register_dev <ep_num> <profile_id> <device_id> <inputClustNum> <inputClust1> <inputClustN...> <outputClustNum> <outputClust1> <outputClustN...>\r\n"
                "ep_num - <uint8_t> endpoint num to register\r\n"
                "profile_id - <uint16_t> profile ID\r\n"
                "device_id - <uint16_t> device id/type\r\n"
                "inputClustNum - <uint8_t> input cluster num in total \r\n"
                "inputClust... - <uint16_t> input cluster ids ... (follows inputClustNum uint16_t ) \r\n"
                "outputClustNum - <uint8_t> output cluster num in total \r\n"
                "outputClust... - <uint16_t> output cluster ids ... (follows outputClustNum uint16_t )\r\n");
       return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &ep);
        get_uint16_from_string(&argv[para_cnt++], &profile_id);
        get_uint16_from_string(&argv[para_cnt++], &device_id);

        get_uint8_from_string(&argv[para_cnt++], &input_clust_num);
        if(input_clust_num != 0)
        {
            input_clust_id = (uint16_t *)pvPortMalloc(input_clust_num * 2);

            for(uint8_t i = 0; i < input_clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], input_clust_id+i);
            }
        }
        else
        {
            input_clust_id = NULL;
        }

        get_uint8_from_string(&argv[para_cnt++], &output_clust_num);
        if(output_clust_num != 0)
        {
            output_clust_id = (uint16_t *)pvPortMalloc(output_clust_num * 2);
            for(uint8_t i = 0; i < output_clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], output_clust_id+i);
            }
        }
        else
        {
            output_clust_id = NULL;
        }

        zbRet_t status;
        status = zb_registerDevice(ep, profile_id, device_id,
                                   input_clust_num, input_clust_id,
                                   output_clust_num, output_clust_id);

        printf("Dynamic register ep status is 0x%x\r\n", status);
        vPortFree(input_clust_id);
        vPortFree(output_clust_id);
        input_clust_id = NULL;
        output_clust_id =NULL;
    }

}

void zbcli_zdp_bind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint16_t cluster_id = 0;
    uint8_t src_ep = 0;
    uint8_t src_mac[8] = {0,};
    uint8_t dst_ep = 0;
    uint8_t dst_mac[8] = {0,};

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_bind <dst_addr> <clusterID> <src_ep> <src_mac> <dst_ep> <dst_mac> \r\n"
                "<dst_addr> - <uint16_t> dest node address\r\n"
                "clusterID - <uint16_t> cluster ID\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "src_mac - <uint8_t*> source mac address, usually the remote mac \r\n"
                "dst_ep - <uint8_t> dst endpoint \r\n"
                "dst_mac - <uint8_t*> dst mac address, usually the local mac \r\n");
       return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_bytearray_from_string(&argv[para_cnt++], src_mac, 8);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_bytearray_from_string(&argv[para_cnt++], dst_mac, 8);

        // bind src_mac to dst_mac; eg. report attr value from src_mac to dst_mac;
        // dst_mac 0xB4E8420004BB0000  -->> input from cli  param 0000BB040042E8B4
        zb_zdpBindReq(dst_addr, src_mac, src_ep, cluster_id, 
                      ZB_APS_ADDR_MODE_IEEE, dst_mac ,dst_ep,
                      zdp_bindRspCb);
    }
}


void zbcli_zdp_unbind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint16_t cluster_id = 0;
    uint8_t src_ep = 0;
    uint8_t src_mac[8] = {0,};
    uint8_t dst_ep = 0;
    uint8_t dst_mac[8] = {0,};

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_unbind <dst_addr> <clusterID> <src_ep> <src_mac> <dst_ep> <dst_mac> \r\n"
                "<dst_addr> - <uint16_t> dest node address\r\n"
                "clusterID - <uint16_t> cluster ID\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "src_mac - <uint8_t*> source mac address \r\n"
                "dst_ep - <uint8_t> dst endpoint \r\n"
                "dst_mac - <uint8_t*> dst mac address \r\n");

        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_bytearray_from_string(&argv[para_cnt++], src_mac, 8);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_bytearray_from_string(&argv[para_cnt++], dst_mac, 8);
        
        zb_zdpUnbindReq(dst_addr, src_mac, src_ep, cluster_id, 
                      ZB_APS_ADDR_MODE_IEEE, dst_mac ,dst_ep,
                      zdp_unbindRspCb);
    }
}


///////////////////////////////////////////////////////////////////////////////////
// Service Discovery API in ZDP(zigbee device profile)
///////////////////////////////////////////////////////////////////////////////////
void zbcli_zdp_nwk_addr_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;

    uint8_t ieeeAddr[8] = {0,};

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_nwk_addr_req <ieeeAddr> \r\n"
                "ieeeAddr - <uint8_t*> mac addr \r\n");
        return;
    }
    else
    {
        get_bytearray_from_string(&argv[para_cnt++], ieeeAddr, 8);

        zb_zdpNwkAddrReq(0xffff, ieeeAddr, SINGLE_DEVICE_RESPONSE, 0x00,
                         zdp_nwkAddrRspCb);
    }

}

void zbcli_zdp_ieee_addr_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    
    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_ieee_addr_req <dst_addr> <nwk_addr>\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "nwk_addr - <uint16_t> nwk addr to match(usual use dst_addr)\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);

        zb_zdpIeeeAddrReq(dst_addr, nwk_addr, SINGLE_DEVICE_RESPONSE, 0x00,
                          zdp_ieeeAddrRspCb);
    }

}

void zbcli_zdp_node_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    
    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_node_desc_req <dst_addr> <nwk_addr> \r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "nwk_addr - <uint16_t> network address of the remote device for which the node descriptor is required.\r\n"
                );
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);

        zb_zdpNodeDescReq(dst_addr, nwk_addr, zdp_nodeDescRspCb);
    }
}

void zbcli_zdp_power_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;

    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_power_desc_req <dst_ep> <nwk_addr> \r\n"
               "dst_addr - <uint16_t> dst addr \r\n"
               "nwk_addr - <uint16_t> network address of the remote device for which the power descriptor is required.\r\n"
               );

        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);

        zb_zdpPowerDescReq(dst_addr, nwk_addr, zdp_powerDescRspCb);
    }
}

void zbcli_zdp_simple_des_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;

    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;
    uint8_t dst_ep = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 3;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_simple_des_req <dst_addr> <nwk_addr> <dst_ep> \r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "nwk_addr - <uint16_t> nwk addr \r\n"
                "dst_ep - <uint8_t> dst endpoint \r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);

        zb_zdpSimpleDescReq(dst_addr, nwk_addr, dst_ep, zdp_simpleDescRspCb);
    }
}

void zbcli_zdp_active_ep_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    
    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_active_ep_req <dst_addr> <nwk_addr>\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "nwk_addr - <uint16_t> nwk addr \r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);

        zb_zdpActiveEpReq(dst_addr, nwk_addr, zdp_activeEpRspCb);
    }
}

void zbcli_zdp_match_simple_desc_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    
    uint16_t dst_addr = 0;
    uint16_t nwk_addr = 0;
    uint16_t in_clust_list[2]={0}; // Just for a API test, list of input/output clusters is an option;
    uint16_t out_clust_list[2]={0}; // Just for a API test, list of input/output clusters is an option;
    uint16_t profile_id = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_match_desc_req <dst_addr> <nwk_addr> <profile_id> <in_clust1> <in_clust2> <out_clust1> <out_clust2>\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "nwk_addr - <uint16_t> dst addr \r\n"
                "profile_id - <uint16_t> profile id \r\n"
                "in_clust1 - <uint16_t> first input cluster id to match \r\n"
                "in_clust2 - <uint16_t> second input cluster id to match \r\n"
                "out_clust1 - <uint16_t> first output cluster id to match \r\n"
                "out_clust2 - <uint16_t> second output cluster id to match \r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint16_from_string(&argv[para_cnt++], &nwk_addr);
        get_uint16_from_string(&argv[para_cnt++], &profile_id);
        get_uint16_from_string(&argv[para_cnt++], in_clust_list);
        get_uint16_from_string(&argv[para_cnt++], in_clust_list+1);
        get_uint16_from_string(&argv[para_cnt++], out_clust_list);
        get_uint16_from_string(&argv[para_cnt++], out_clust_list+1);

        zb_zdpMatchDescReq(dst_addr, nwk_addr, profile_id, 
                           2, in_clust_list, 2, out_clust_list,
                           zdp_matchDescRspCb);
    }
}

void zbcli_zdp_leave_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_short_addr = 0;
    uint8_t device_ieee_addr[8] = {0};
    uint8_t remove_children = 0, rejoin = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    zbRet_t ret = ZB_SUCC;
    
    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_leave_req <dst_short_addr><device_ieee_addr> <remove_children> <rejoin>\r\n"
                "dst_short_addr - <uint16_t>: dstination short address\r\n"
                "device_ieee_addr - <uint8_t array[8]>: the 64-bit IEEE adress of the entity to be removed from the nwk\r\n"
                "remove_children - <bool>: whether to remove children\r\n"
                "rejoin - <bool>: need rejoin \r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_short_addr);
        get_bytearray_from_string(&argv[para_cnt++], device_ieee_addr, 8);
        get_uint8_from_string(&argv[para_cnt++], &remove_children);
        get_uint8_from_string(&argv[para_cnt++], &rejoin);

        ret = zb_zdpMgmtLeaveReq(dst_short_addr,  device_ieee_addr, remove_children, rejoin, zdp_mgmtLeaveRspCb);
        if(ret)
            printf("%s, failed with status 0x%x\r\n", __func__, ret);
    }
}

void zbcli_zdp_nwk_update_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    
    uint16_t dst_addr = 0;
    uint32_t scan_channels = 0;
    uint8_t scan_dur = 0;
    uint8_t scan_cnt = 0;
    uint8_t update_id = 0;
    uint16_t nwk_manager_addr = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM +6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zdp_nwk_update_req <dst_addr> <scan_channels> <scan_dur> <scan_cnt>\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "scan_channels - <uint32_t> scan channels \r\n"
                "scan_dur - <uint8_t> scan duration \r\n"
                "scan_cnt - <uint8_t> scan count \r\n"
                "update_id - <uint8_t> network update id \r\n"
                "nwk_manager_addr - <uint16_t> network manager address\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint32_from_string(&argv[para_cnt++], &scan_channels);
        get_uint8_from_string(&argv[para_cnt++], &scan_dur);
        get_uint8_from_string(&argv[para_cnt++], &scan_cnt);
        get_uint8_from_string(&argv[para_cnt++], &update_id);
        get_uint16_from_string(&argv[para_cnt++], &nwk_manager_addr);

        zb_zdpMgmtNwkUpdateReq(dst_addr, scan_channels, scan_dur, scan_cnt, update_id, nwk_manager_addr, zdp_nwkUpdateNotifyCb);
    }
}

void zbcli_apsme_add_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t grp_id = 0;
    uint8_t ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_apsme_add_group <grp_id> <ep>\r\n"
                "grp_id - <uint16_t> group id \r\n"
                "ep - <uint8_t> endpoint \r\n"
        );
        return;
    }
    else
    {

        get_uint16_from_string(&argv[para_cnt++], &grp_id);
        get_uint8_from_string(&argv[para_cnt++], &ep);

        zb_apsmeAddGrpReq(grp_id, ep);
    }
}

void zbcli_apsme_rm_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t grp_id = 0;
    uint8_t ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_apsme_rm_group <grp_id> <ep>\r\n"
                "grp_id - <uint16_t> group id \r\n"
                "ep - <uint8_t> endpoint \r\n"
        );
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &grp_id);
        get_uint8_from_string(&argv[para_cnt++], &ep);

        zb_apsmeRmGrpReq(grp_id, ep);
    }
}

void zbcli_apsme_rm_all_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_apsme_rm_all_group <ep>\r\n"
                "ep - <uint8_t> endpoint \r\n"
        );
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &ep);

        zb_apsmeRmAllGrpReq(ep);
    }
}

void zbcli_apsme_bind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t cluster_id = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    union _zbAddr dstAddr;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_aspme_bind <clusterID> <src_ep> <dst_ep> <dst_mac> \r\n"
                "clusterID - <uint16_t> cluster ID\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint \r\n"
                "dst_mac - <uint8_t*> dst mac address, usually the local mac \r\n");
       return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_bytearray_from_string(&argv[para_cnt++], dstAddr.ieeeAddr, 8);

        zb_apsmeBindReq(src_ep, cluster_id, ZB_APS_ADDR_MODE_IEEE, &dstAddr ,dst_ep);
    }
}

void zbcli_apsme_unbind_req(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t cluster_id = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t dst_mac[8] = {0,};

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_aspme_unbind <clusterID> <src_ep> <dst_ep> <dst_mac> \r\n"
                "clusterID - <uint16_t> cluster ID\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint \r\n"
                "dst_mac - <uint8_t*> dst mac address, usually the local mac \r\n");
       return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_bytearray_from_string(&argv[para_cnt++], dst_mac, 8);

        zb_apsmeUnbindReq(src_ep, cluster_id, 
                          ZB_APS_ADDR_MODE_IEEE, dst_mac ,dst_ep);
    }
}

zbRet_t zcl_identifyQueryRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
        {
            printf("Enter: zcl_identifyQueryRspCb, recived aps_confirm\r\n");
            return ZB_SUCC;
        }

        //zcl response
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("Enter: zcl_identifyQueryRspCb\r\n");
            printf("responder address : 0x%x, responder ep: 0x%x, recived_cmd_id:0x%x\r\n",
                      respCbHdr->responderAddr,
                      respCbHdr->responderEp,
                      respCbHdr->respCmdId);
           
            printf("Default: cmd 0x%x\r\n", respMessage->defaultResp.cmdId);
            printf("Default: status 0x%x\r\n", respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("Enter: zcl_identifyQueryRspCb\r\n");
            printf("responder address : 0x%x, responder ep: 0x%x, recived_cmd_id:0x%x\r\n",
                    respCbHdr->responderAddr,
                    respCbHdr->responderEp,
                    respCbHdr->respCmdId);
    
            printf("timeout 0x%2x\r\n", respMessage->identifyQueryResp.timeout);
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_identify(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t identify_time = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_identify <dst_addr> <src_ep> <dst_ep> <identify_time>\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "identify_time - <uint16_t> identify time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        get_uint16_from_string(&argv[para_cnt++], &identify_time);

       ret = zcl_identifySendIdentify(&glb_zclTxParam, identify_time, zcl_identifyQueryRspCb);
       if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }    
}
void zbcli_zcl_identify_query(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 3;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_identify_query <dst_addr> <src_ep> <dst_ep> \r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_identifySendIdentifyQuery(&glb_zclTxParam, zcl_identifyQueryRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }    
}

zbRet_t zcl_addGroupRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_addGroupRspCb, status=0x%x\r\n",respCbHdr->apsConfirmStatus);
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;

        //ZCL response
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x\r\n", respMessage->addGroupResp.status, respMessage->addGroupResp.groupId);
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_add_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_add <src_ep> <dst_ep> <dst_addr> <groupid> <grp_name>\r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to add\r\n"
                "grp_name - <string> group name at most 16 len\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_groupsSendAddGroup(&glb_zclTxParam, groupID, argv[para_cnt++], zcl_addGroupRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}


zbRet_t zcl_viewGroupRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_viewGroupRspCb\r\n");

     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x, groupName: %s\r\n", respMessage->viewGroupResp.status, respMessage->viewGroupResp.groupId, respMessage->viewGroupResp.groupName);
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_view_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_view <src_ep> <dst_ep> <dst_addr> <groupid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_groupsSendViewGroup(&glb_zclTxParam, groupID, zcl_viewGroupRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

zbRet_t zcl_getGroupMemberShipRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_getGroupMemberShipRspCb\r\n");
     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("capacity : 0x%02x\r\n", respMessage->getGroupMembershipResp.capacity);
            printf("groupCount : 0x%02x\r\n", respMessage->getGroupMembershipResp.groupCount);
            for(uint8_t i=0; i<respMessage->getGroupMembershipResp.groupCount; i++)
            {
                printf("groupList[%d] : 0x%04x\r\n", i, respMessage->getGroupMembershipResp.groupList[i]);
            }   
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_get_group_membership(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t groupCount = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t *groupList = NULL;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_get_group_membership <src_ep> <dst_ep> <dst_addr> <groupCount> <groupList>\r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupCount - <uint8_t> group count to get\r\n"
                "groupList - <uin16_t *> groups lists...\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint8_from_string(&argv[para_cnt++], &groupCount);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        if(groupCount != 0)
        {
            groupList = (uint16_t *)pvPortMalloc(groupCount * 2);

            for(uint8_t i = 0; i < groupCount; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], groupList+i);
            }
        }

        ret = zcl_groupsSendGetGroupMemberShip(&glb_zclTxParam, groupCount, groupList, zcl_getGroupMemberShipRspCb);

        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);

        if(groupList != NULL)
        {
            vPortFree(groupList);
            groupList = NULL;
        }
    }

}

zbRet_t zcl_removeGroupRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_removeGroupRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x\r\n", respMessage->addGroupResp.status, respMessage->addGroupResp.groupId);
        }
   }
    
    return ZB_SUCC;
}
void zbcli_zcl_remove_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_remove <src_ep> <dst_ep> <dst_addr> <groupid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to add\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_groupsSendRemoveGroup(&glb_zclTxParam, groupID, zcl_removeGroupRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_removeAllGroupRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_removeAllGroupRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_removeAll_group(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 3;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_removeAll <src_ep> <dst_ep> <dst_addr>\r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        //zb_zcl_removeAll_group(src_ep, dst_ep, dst_addr);
        ret = zcl_groupsSendRemoveAllGroups(&glb_zclTxParam, zcl_removeAllGroupRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_addGroupIfIdentifyRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_addGroupIfIdentifyRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_add_group_if_identifying(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_group_add_group_if_identifying <src_ep> <dst_ep> <dst_addr> <groupid> <grp_name>\r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to add\r\n"
                "grp_name - <string> group name at most 16 len\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_groupsSendAddGroupsIfIdentify(&glb_zclTxParam, groupID, argv[para_cnt++], zcl_addGroupIfIdentifyRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}



zbRet_t zcl_addSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_addSceneRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x, sceneID : 0x%02x\r\n", 
                    respMessage->addSceneResp.status, respMessage->addSceneResp.groupId, respMessage->addSceneResp.sceneId);
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_add_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t sceneID = 0;
    uint16_t transitionTime = 0xffff;
    char *sceneName = NULL;
    uint8_t extSetsCount = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 8;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_add_scene <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> "
                               "<transitonTime> <sceneName> <extSetsCount> <extension>\r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n"
                "sceneid - <uint8_t> scene id \r\n"\
                "transitionTime - <uint16_t> transition time\r\n"
                "sceneName - <string> scene name \r\n"
                "extSetsCount - <uint8_t> extension set number\r\n"
                "extension - <var> exntension field sets\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);
        get_uint8_from_string(&argv[para_cnt++], &sceneID);
        get_uint16_from_string(&argv[para_cnt++], &transitionTime);
        sceneName = argv[para_cnt++];
        get_uint8_from_string(&argv[para_cnt++], &extSetsCount);

        

        struct _zclAddSceneExtensionFieldSets *extensionFiledSets = NULL;
        if(extSetsCount > 0)
        {
            extensionFiledSets = (struct _zclAddSceneExtensionFieldSets *) pvPortMalloc(extSetsCount * sizeof(struct _zclAddSceneExtensionFieldSets));

            for(uint8_t i = 0; i < extSetsCount; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], &extensionFiledSets[i].clusterId);
                get_uint8_from_string(&argv[para_cnt++], &extensionFiledSets[i].length);
                extensionFiledSets[i].extensionFieldSet = (uint8_t*)pvPortMalloc( sizeof(uint8_t) * extensionFiledSets[i].length);
                get_bytearray_from_string(&argv[para_cnt++], extensionFiledSets[i].extensionFieldSet, extensionFiledSets[i].length);
            }
        }

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendAddScene(&glb_zclTxParam, groupID, sceneID,
                            transitionTime, sceneName, extSetsCount,
                            extensionFiledSets, zcl_addSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);

        if(extSetsCount > 0)
        {
            for(uint8_t i = 0; i < extSetsCount; i++)
            {
                vPortFree(extensionFiledSets[i].extensionFieldSet);
                extensionFiledSets[i].extensionFieldSet = NULL;
            }

            vPortFree(extensionFiledSets);
            extensionFiledSets = NULL;
        }
    }
}


zbRet_t zcl_viewSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_viewSceneRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype ==  ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x, sceneID : 0x%02x\r\n", 
                    respMessage->viewSceneResp.status, respMessage->viewSceneResp.groupId, respMessage->viewSceneResp.sceneId);
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_view_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t sceneID = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_view_scene <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n"
                "sceneid - <uint8_t> scene id \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);
        get_uint8_from_string(&argv[para_cnt++], &sceneID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendViewScene(&glb_zclTxParam, groupID, sceneID, zcl_viewSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}


zbRet_t zcl_removeSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_removeSceneRspCb\r\n");
     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
            
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x, sceneID : 0x%02x\r\n", 
                    respMessage->removeSceneResp.status, respMessage->removeSceneResp.groupId, respMessage->removeSceneResp.sceneId);
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_remove_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t sceneID = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_remove_scene <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n"
                "sceneid - <uint8_t> scene id \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);
        get_uint8_from_string(&argv[para_cnt++], &sceneID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendRemoveScene(&glb_zclTxParam, groupID, sceneID, zcl_removeSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

zbRet_t zcl_removeAllSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_removeAllSceneRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
            
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x\r\n", 
                    respMessage->removeAllSceneResp.status, respMessage->removeAllSceneResp.groupId);
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_removeAll_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_removeAll_scene <src_ep> <dst_ep> <dst_addr> <groupid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendRemoveAllScene(&glb_zclTxParam, groupID, zcl_removeAllSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

zbRet_t zcl_storeSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_storeSceneRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, groupID : 0x%04x, sceneID : 0x%02x\r\n", 
                    respMessage->storeSceneResp.status, respMessage->storeSceneResp.groupId, respMessage->storeSceneResp.sceneId);
        }
    }

    return ZB_SUCC;
}
void zbcli_zcl_store_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t sceneID = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_store_scene <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n"
                "sceneid - <uint8_t> scene id \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);
        get_uint8_from_string(&argv[para_cnt++], &sceneID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendStoreScene(&glb_zclTxParam, groupID, sceneID, zcl_storeSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

zbRet_t zcl_recallSceneRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_recallSceneRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_recall_scene(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t sceneID = 0;
    uint16_t transitionTime = 0xffff;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_recall_scene <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n"
                "sceneid - <uint8_t> scene id \r\n"
                "transitionTime - <uint16_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);
        get_uint8_from_string(&argv[para_cnt++], &sceneID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendRecallScene(&glb_zclTxParam, groupID, sceneID, transitionTime, zcl_recallSceneRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

zbRet_t zcl_getSceneMembershipRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_getSceneMembershipRspCb\r\n");

    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
        {
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        }
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            printf("status : 0x%02x, capacity : 0x%02x, groupID : 0x%04x, sceneCount : 0x%02x\r\n", 
                    respMessage->getSceneMembershipResp.status, respMessage->getSceneMembershipResp.capacity, respMessage->getSceneMembershipResp.groupId, respMessage->getSceneMembershipResp.sceneCount);
    
            for(uint8_t i=0; i<respMessage->getSceneMembershipResp.sceneCount; i++)
            {
                printf("sceneList[%d] : 0x%02x\r\n", i, respMessage->getSceneMembershipResp.sceneList[i]);
            }
        }
    }
    return ZB_SUCC;
}
void zbcli_zcl_get_scene_membership(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t groupID = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_scene_scene_get_scene_membership <src_ep> <dst_ep> <dst_addr> <groupid> <sceneid> \r\n"
                "src_ep - <uint8_t> src endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "dst_addr - <uint16_t> dst short address\r\n"
                "groupid - <uint16_t> group ID to view\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint16_from_string(&argv[para_cnt++], &groupID);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_scenesSendGetSceneMemberShip(&glb_zclTxParam, groupID, zcl_getSceneMembershipRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

void zbcli_enable_defresp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t enable;
    get_uint8_from_string(&argv[para_cnt], &enable);
    
    zigbee_apsFrameDefaultRespSetup(enable);
}

void zbcli_set_frame_dir(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t dir;
    get_uint8_from_string(&argv[para_cnt], &dir);

    zigbee_setFrameDirection(dir);
}

void zbcli_set_tx_options(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t txoption;
    get_uint8_from_string(&argv[para_cnt], &txoption);
    zigbee_apsFrameTxOptionsSetup(txoption);
}

zbRet_t zcl_OnOffRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_OnOffRspCb, status=0x%x\r\n", respCbHdr->apsConfirmStatus);
    if(respCbHdr->flag.BF.isApsConfirm)
        return ZB_SUCC;
    else
        printf("In response message,cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    return ZB_SUCC;
}

void zbcli_zcl_onoff(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t cmd_id = 0xff; //<0=off|1=on|2=toggle>
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_onoff <addr_mode> <dst_addr> <src_ep> <dst_ep> <cmd_id>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "cmd_id - <uint8_t> command id <0=off|1=on|2=toggle> \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &cmd_id);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS);//set ZB_APS_TX_OPTIONS_ACK_TRANS if need APSACK
        zigbee_apsFrameDefaultRespSetup(1);


        if(cmd_id == ZCL_CMD_ONOFF_OFF)
        {
            ret = zcl_onOffSendOff(&glb_zclTxParam, zcl_OnOffRspCb);
            if(ret)
                printf("Failed to send command, error_code(0x%x)\r\n", ret);
        }
        else if(cmd_id == ZCL_CMD_ONOFF_ON)
        {
            ret = zcl_onOffSendOn(&glb_zclTxParam, zcl_OnOffRspCb);
            if(ret)
                printf("Failed to send command, error_code(0x%x)\r\n", ret);
        }
        else if(cmd_id == ZCL_CMD_ONOFF_TOGGLE)
        {
            ret = zcl_onOffSendToggle(&glb_zclTxParam, zcl_OnOffRspCb);
            if(ret)
                printf("Failed to send command, error_code(0x%x)\r\n", ret);
        }
    }
}


zbRet_t zcl_MoveToLevelWithOnOffRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToLevelWithOnOffRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;    
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_move_to_level_with_onoff(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t level = 0;
    uint16_t transition_time =0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_level_with_onoff <dst_addr> <src_ep> <dst_ep> <level> <transition_time>\r\n"
               "dst_addr - <uint16_t> dst short address\r\n"
               "src_ep - <uint8_t> src endpoint\r\n"
               "dst_ep - <uint8_t> dst endpoint\r\n"
               "level - <uint8_t> currrent level \r\n"
               "transition time - <uint16_t> transition time \r\n"
               );
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);
        get_uint8_from_string(&argv[para_cnt++], &level);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);

        ret = zcl_levelSendMoveToLevelWithOnOff(&glb_zclTxParam, level, transition_time, zcl_MoveToLevelWithOnOffRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

void zbcli_zcl_ota_start(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t server_ep = 0;
    uint8_t src_ep = 0;
    uint16_t hardware_ver = 0xffff;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;
    int ret  =0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_ota_start <server_ep> <server_addr> <src_ep> <hardware_ver>\r\n"
               "server_ep - <uint8_t> server ep for OTA\r\n"
               "server_addr - <uint16_t> server addr for OTA\r\n"
               "src_ep - <uint8_t> local ep to query OTA\r\n"
               "hardware_ver - <uint16_t> hardware version \r\n"
               );
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        get_uint8_from_string(&argv[para_cnt++], &server_ep);
        get_uint16_from_string(&argv[para_cnt++], &dstAddr.shortAddr); // server_addr
        get_uint8_from_string(&argv[para_cnt++], &src_ep);

        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, server_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        get_uint16_from_string(&argv[para_cnt++], &hardware_ver);

        ret = zcl_otaSendQueryNextImage(&glb_zclTxParam, hardware_ver);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }

}

void zbcli_zcl_ota_progress_get(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint32_t percentage = 0;
    uint32_t curr_offset = 0;
    uint32_t image_size = 0;
    uint8_t src_ep = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_ota_progress_get <src_ep> \r\n"
               "src_ep - <uint8_t> local ep \r\n"
               );
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &src_ep);

        zcl_otaGetProgress(src_ep, &curr_offset, &image_size, &percentage);
        printf("OTA Progress[%d][%ld%%]: %ld / %ld\r\n", src_ep, percentage, curr_offset, image_size);
    }

}

void zbcli_zcl_ota_enable_downgrade(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t srcEp = 1;
    uint8_t enable = 0;
    zbRet_t status;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;
   
    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_ota_enable_downgrade <ep>  <enable>r\n"
                "ep - <uint8_t>: local endpoint \r\n"
                "enable - <uint8_t>: enable or disalbe \r\n"
                );
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &srcEp);
        get_uint8_from_string(&argv[para_cnt++], &enable);
        status = zcl_otaEnableDowngrade(srcEp, enable);
        if(ZB_SUCC == status)
        {
            printf("enable or disable ota downgrade successfully\r\n");
        }
        else
        {
            printf("Fail to enable or disable ota downgrade with error 0x%x\r\n", status);   
        }
    }
}

zbRet_t zcl_StopMoveStepRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_StopMoveStepRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;    
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_stop_move_step(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_stop_move_step <addr_mode> <dst_addr> <src_ep> <dst_ep>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendStopMoveStep(&glb_zclTxParam, zcl_StopMoveStepRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_ColorLoopSetRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_ColorLoopSetRspCb, status=0x%x\r\n", respCbHdr->apsConfirmStatus);

    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;    
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_color_loop_set(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t update_flags = 0;
    uint8_t action = 0;
    uint8_t direction = 0;
    uint16_t time = 0;
    uint16_t start_hue = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 9;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_color_loop_set <addr_mode> <dst_addr> <src_ep> <dst_ep> <update_flags> <action> <direction> <time> <start_hue>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "update_flags - <uint8_t> color loop attributes to update before the color loop is started\r\n"
                "action - <uint8_t> the action to take for the color loop\r\n"
                "direction - <uint8_t> the direction for the color loop\r\n"
                "time - <uint16_t> the number of seconds over which to perform a full color loop\r\n"
                "start_hue - <uint16_t> the starting hue to use for the color loop\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &update_flags);
        get_uint8_from_string(&argv[para_cnt++], &action);
        get_uint8_from_string(&argv[para_cnt++], &direction);
        get_uint16_from_string(&argv[para_cnt++], &time);
        get_uint16_from_string(&argv[para_cnt++], &start_hue);

        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendColorLoopSet(&glb_zclTxParam, update_flags, action, direction, time, start_hue, zcl_ColorLoopSetRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveToSaturationRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToSaturationRspCb\r\n");
    if(respCbHdr->flag.BF.isApsConfirm)
        return ZB_SUCC;
    
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)    
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_move_to_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t saturation = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_saturation <addr_mode> <dst_addr> <src_ep> <dst_ep> <saturation> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "saturation - <uint8_t> the saturation to be moved to\r\n"
                "transition_time - <uint16_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &saturation);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveToSaturation(&glb_zclTxParam, saturation, transition_time, zcl_MoveToSaturationRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveSaturationRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveSaturationRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
         
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)    
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}

void zbcli_zcl_move_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t move_mode = 0;
    uint8_t rate = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_saturation <addr_mode> <dst_addr> <src_ep> <dst_ep> <move_mode> <rate>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "move_mode - <uint8_t> Stop(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "rate - <uint8_t> the rate of movement in steps per second\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &move_mode);
        get_uint8_from_string(&argv[para_cnt++], &rate);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveSaturation(&glb_zclTxParam, move_mode, rate, zcl_MoveSaturationRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_StepSaturationRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_StepSaturationRspCb\r\n");
     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)  
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}

void zbcli_zcl_step_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t step_mode = 0;
    uint8_t step_size = 0;
    uint8_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_step_saturation <addr_mode> <dst_addr> <src_ep> <dst_ep> <step_mode> <step_size> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "step_mode - <uint8_t> Reserved(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "step_size - <uint8_t> The change to be added to (or subtracted from) the current value of the device’s saturation\r\n"
                "transition_time - <uint8_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &step_mode);
        get_uint8_from_string(&argv[para_cnt++], &step_size);
        get_uint8_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendStepSaturation(&glb_zclTxParam, step_mode, step_size, transition_time, zcl_StepSaturationRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
        
    }
}

zbRet_t zcl_MoveToHueAndSaturationRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToHueAndSaturationRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)  
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_move_to_hue_and_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t hue = 0;
    uint8_t saturation = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_hue_and_saturation <addr_mode> <dst_addr> <src_ep> <dst_ep> <hue> <saturation> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "hue - <uint8_t> the hue to be moved to\r\n"
                "saturation - <uint8_t> the saturation to be moved to\r\n"
                "transition_time - <uint16_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &hue);
        get_uint8_from_string(&argv[para_cnt++], &saturation);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveToHueAndSaturation(&glb_zclTxParam, hue, saturation, transition_time, zcl_MoveToHueAndSaturationRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_EnMoveToHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_EnMoveToHueRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_en_move_to_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t eHue = 0;
    uint8_t dir = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_en_move_to_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <eHue> <dir> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "eHue - <uint16_t> the hue to be moved to\r\n"
                "dir - <uint8_t> Shortest distance(0x00),Longest distance(0x01),Up(0x02),Down(0x03)\r\n"
                "transition_time - <uint16_t> transition time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &eHue);
        get_uint8_from_string(&argv[para_cnt++], &dir);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendEnMoveToHue(&glb_zclTxParam, eHue, dir, transition_time, zcl_EnMoveToHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_EnMoveHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_EnMoveHueRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_en_move_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t move_mode = 0;
    uint16_t rate = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_en_move_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <move_mode> <rate>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "move_mode - <uint8_t> Stop(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "rate - <uint16_t> the rate of movement in steps per second\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &move_mode);
        get_uint16_from_string(&argv[para_cnt++], &rate);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendEnMoveHue(&glb_zclTxParam, move_mode, rate, zcl_EnMoveHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_EnStepHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_EnStepHueRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_en_step_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t step_mode = 0;
    uint16_t step_size = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_en_step_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <step_mode> <step_size> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "step_mode - <uint8_t> Reserved(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "step_size - <uint16_t> The change to be added to (or subtracted from) the current value of the device’s enhanced hue\r\n"
                "transition_time - <uint16_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &step_mode);
        get_uint16_from_string(&argv[para_cnt++], &step_size);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendEnStepHue(&glb_zclTxParam, step_mode, step_size, transition_time, zcl_EnStepHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_EnMoveToHueAndSaturationRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_EnMoveToHueAndSaturationRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_en_move_to_hue_and_saturation(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t eHue = 0;
    uint8_t saturation = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_en_move_to_hue_and_saturation <addr_mode> <dst_addr> <src_ep> <dst_ep> <eHue> <saturation> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "eHue - <uint16_t> the enhanced hue to be moved to\r\n"
                "saturation - <uint8_t> the saturation to be moved to\r\n"
                "transition_time - <uint16_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &eHue);
        get_uint8_from_string(&argv[para_cnt++], &saturation);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendEnMoveToHueAndSaturation(&glb_zclTxParam, eHue, saturation, transition_time, zcl_EnMoveToHueAndSaturationRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveToHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToHueRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_move_to_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t hue = 0;
    uint8_t dir = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <hue> <dir> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "hue - <uint8_t> the hue to be moved to\r\n"
                "dir - <uint8_t> Shortest distance(0x00),Longest distance(0x01),Up(0x02),Down(0x03)\r\n"
                "transition_time - <uint16_t> transition time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &hue);
        get_uint8_from_string(&argv[para_cnt++], &dir);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveToHue(&glb_zclTxParam, hue, dir, transition_time, zcl_MoveToHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveHueRspCb\r\n");
     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_move_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t move_mode = 0;
    uint8_t rate = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <move_mode> <rate>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "move_mode - <uint8_t> Stop(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "rate - <uint8_t> the rate of movement in steps per second\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &move_mode);
        get_uint8_from_string(&argv[para_cnt++], &rate);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveHue(&glb_zclTxParam, move_mode, rate, zcl_MoveHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_StepHueRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_StepHueRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_step_hue(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t step_mode = 0;
    uint8_t step_size = 0;
    uint8_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_step_hue <addr_mode> <dst_addr> <src_ep> <dst_ep> <step_mode> <step_size> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "step_mode - <uint8_t> Reserved(0x00), Up(0x01), Reserved(0x02), Down(0x03)\r\n"
                "step_size - <uint8_t> The change to be added to (or subtracted from) the current value of the device’s hue\r\n"
                "transition_time - <uint8_t> transition time\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &step_mode);
        get_uint8_from_string(&argv[para_cnt++], &step_size);
        get_uint8_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendStepHue(&glb_zclTxParam, step_mode, step_size, transition_time, zcl_StepHueRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveToColorRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToColorRspCb\r\n");

    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_move_to_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t color_x = 0;
    uint16_t color_y = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_color <addr_mode> <dst_addr> <src_ep> <dst_ep> <color_x> <color_y> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "color_x - <uint16_t> the normalized chromaticity value x\r\n"
                "color_y - <uint16_t> the normalized chromaticity value y\r\n"
                "transition_time - <uint16_t> transition time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &color_x);
        get_uint16_from_string(&argv[para_cnt++], &color_y);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveToColor(&glb_zclTxParam, color_x, color_y, transition_time, zcl_MoveToColorRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveColorRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveColorRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_move_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t rate_x = 0;
    uint16_t rate_y = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_color <addr_mode> <dst_addr> <src_ep> <dst_ep> <rate_x> <rate_y>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "rate_x - <int16_t> the rate of movement in steps per second\r\n"
                "rate_y - <int16_t> the rate of movement in steps per second\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &rate_x);
        get_uint16_from_string(&argv[para_cnt++], &rate_y);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveColor(&glb_zclTxParam, rate_x, rate_y, zcl_MoveColorRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_StepColorRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_StepColorRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_step_color(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    int16_t step_x = 0;
    int16_t step_y = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_step_color <addr_mode> <dst_addr> <src_ep> <dst_ep> <step_x> <step_y> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "step_x - <int16_t> the change to be added to the device's CurrentX attribute respectively\r\n"
                "step_y - <int16_t> the change to be added to the device's CurrentY attribute respectively\r\n"
                "transition_time - <uint16_t> transition time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], (uint16_t*)&step_x);
        get_uint16_from_string(&argv[para_cnt++], (uint16_t*)&step_y);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendStepColor(&glb_zclTxParam, step_x, step_y, transition_time, zcl_StepColorRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveToColorTempRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveToColorTempRspCb\r\n");

    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    
    return ZB_SUCC;
}
void zbcli_zcl_move_to_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t color_temp = 0;
    uint16_t transition_time = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_to_color_temp <addr_mode> <dst_addr> <src_ep> <dst_ep> <color_temp> <transition_time>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "color_temp - <uint16_t> Color Temperature Mireds \r\n"
                "transition_time - <uint16_t> transition time \r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;

        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &color_temp);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveToColorTemp(&glb_zclTxParam, color_temp, transition_time, zcl_MoveToColorTempRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_MoveColorTempRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_MoveColorTempRspCb\r\n");
     if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}
void zbcli_zcl_move_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t move_mode = 0;
    uint16_t rate = 0;
    uint16_t color_temp_min = 0;
    uint16_t color_temp_max = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 8;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_move_color_temp <addr_mode> <dst_addr> <src_ep> <dst_ep> <move_mode> <rate> <color_temp_min> <color_temp_max>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "move_mode - <uint8_t> Stop(0x00),Up(0x01),Reserved(0x02),Down(0x03)\r\n"
                "rate - <uint16_t> the rate of movement in steps per second\r\n"
                "color_temp_min - <uint16_t> a lower bound on the ColorTemperatureMireds attribute for the current move operation\r\n"
                "color_temp_max - <uint16_t> a upper bound on the ColorTemperatureMireds attribute for the current move operation\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &move_mode);
        get_uint16_from_string(&argv[para_cnt++], &rate);
        get_uint16_from_string(&argv[para_cnt++], &color_temp_min);
        get_uint16_from_string(&argv[para_cnt++], &color_temp_max);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendMoveColorTemp(&glb_zclTxParam, move_mode, rate, color_temp_min, color_temp_max, zcl_MoveColorTempRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_StepColorTempRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_StepColorTempRspCb\r\n");
    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)    
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
    }
    return ZB_SUCC;
}

void zbcli_zcl_step_color_temp(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t step_mode = 0;
    uint16_t step_size = 0;
    uint16_t transition_time = 0;
    uint16_t color_temp_min = 0;
    uint16_t color_temp_max = 0;
    int ret = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 9;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_step_color_temp <addr_mode> <dst_addr> <src_ep> <dst_ep> <step_mode> <step_size> <transition_time> <color_temp_min> <color_temp_max>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst addr \r\n"
                "src_ep - <uint8_t> source endpoint \r\n"
                "dst_ep - <uint8_t> dst endpoint id \r\n"
                "step_mode - <uint8_t> Reserved(0x00),Up(0x01),Reserved(0x02),Down(0x03)\r\n"
                "step_size - <uint16_t> specifies the change to be added to (or subtracted from) the current value of the device’s color temperature.\r\n"
                "transition_time - <uint16_t> transition time \r\n"
                "color_temp_min - <uint16_t> a lower bound on the ColorTemperatureMireds attribute for the current move operation\r\n"
                "color_temp_max - <uint16_t> a upper bound on the ColorTemperatureMireds attribute for the current move operation\r\n");
        return;
    }
    else
    {
        union _zbAddr dstAddr;
        
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &step_mode);
        get_uint16_from_string(&argv[para_cnt++], &step_size);
        get_uint16_from_string(&argv[para_cnt++], &transition_time);
        get_uint16_from_string(&argv[para_cnt++], &color_temp_min);
        get_uint16_from_string(&argv[para_cnt++], &color_temp_max);
        
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_colorSendStepColorTemp(&glb_zclTxParam, step_mode, step_size, transition_time, color_temp_min, color_temp_max, zcl_StepColorTempRspCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

zbRet_t zcl_wwahRspCb(struct _zclRespCbHdr *respCbHdr, union _zclResp *respMessage)
{
    printf("Enter: zcl_WwahRspCb\r\n");

    if(respCbHdr->apsConfirmStatus)
    {
        zb_zcl_resp_error(respCbHdr->apsConfirmStatus);
    }
    else
    {
        if(respCbHdr->flag.BF.isApsConfirm)
            return ZB_SUCC;
        
        if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_GLOBAL)
            printf("cmdId : 0x%02x, status : 0x%02x\r\n", respMessage->defaultResp.cmdId, respMessage->defaultResp.status);
        else if(respCbHdr->flag.BF.zclfrmtype == ZCL_FRAME_TYPE_CMD_CLUSTER)
        {
            if(respCbHdr->respCmdId == ZCL_CMD_WWAH_APS_LINK_KEY_AUTH_QUERY_RESP) 
            {
                printf("Aps link key authorization query response\r\n");
                printf("clusterId:0x%x, apsLinkKeyAuthStatus:0x%x\r\n", respMessage->apsLinkKeyAuthQueryResp.clusterId, 
                      respMessage->apsLinkKeyAuthQueryResp.authStatus);
            }
            else if(respCbHdr->respCmdId == ZCL_CMD_WWAH_APS_ACK_REQUIREMENT_QUERY_RESP)
            {
                printf("Aps ack requirement query response\r\n");
                printf("numberOfExemptClusters:0x%x\r\n", respMessage->apsAckReqQueryResp.numOfExemptCluster);
                if(respMessage->apsAckReqQueryResp.numOfExemptCluster)
                {
                    printf("exempt clusters list:\r\n");
                    for(uint8_t i = 0; i < respMessage->apsAckReqQueryResp.numOfExemptCluster; i++)
                    {
                        printf("cluster[%d]=0x%x\r\n", i, respMessage->apsAckReqQueryResp.clusterIdList[i]);    
                    }
                }
            }
            else if(respCbHdr->respCmdId == ZCL_CMD_WWAH_TC_FOR_CLUSTER_SERVER_QUERY_RESP)
            {
                printf("Trust Center for Cluster Server Query Response\r\n");
                printf("numberOfClusters:0x%x\r\n", respMessage->tcForClusterSvrQueryResp.numOfCluster);
                if(respMessage->tcForClusterSvrQueryResp.numOfCluster)
                {
                    printf("clusters list:\r\n");
                    for(uint8_t i = 0; i < respMessage->tcForClusterSvrQueryResp.numOfCluster; i++)
                    {
                        printf("cluster[%d]=0x%x\r\n", i, respMessage->tcForClusterSvrQueryResp.clusterIdList[i]);    
                    }
                }
            }
            else if(respCbHdr->respCmdId == ZCL_CMD_WWAH_SURVEY_BEACONS_RESP)
            {
                printf("Survey Beacons Response\r\n");
                printf("numberOfClusters:0x%x\r\n", respMessage->surveryBeaconResp.numOfBeacons);
                if(respMessage->surveryBeaconResp.numOfBeacons)
                {
                    for(uint8_t i = 0; i < respMessage->surveryBeaconResp.numOfBeacons; i++)
                    {
                        printf("beaconSurvey[%d]\r\n", i);
                        printf("deviceShort=0x%x\r\n", respMessage->surveryBeaconResp.beaconSurveyList[i].deviceShortAddr);
                        printf("rssi=%d\r\n", respMessage->surveryBeaconResp.beaconSurveyList[i].rssi);
                        printf("classificationMask=0x%x\r\n", respMessage->surveryBeaconResp.beaconSurveyList[i].classifiationMask);
                    }
                }
            }
        }
    }
    
    return ZB_SUCC;
}
    
void zbcli_zcl_wwah_simple_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t cmd_id = 0xff;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_simple_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <cmd_id>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "cmd_id - <uint8_t> command id <0=off|1=on|2=toggle> \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &cmd_id);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendSimpleCmd(&glb_zclTxParam, cmd_id, zcl_wwahRspCb);
        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_enable_aps_link_key_auth_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t clust_num = 0;
    uint16_t *clust_list = NULL;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_enable_aps_link_key_auth_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <num_of_exempt_clus> <exempt_clusts>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "num_of_exempt_clus  - <uint8_t> exempt cluster num in total\r\n"
                "exempt_clusts... - <uint16_t> cluster ids ... \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &clust_num);

        if(clust_num > 10)
        {
            printf("%s, The maximum value of number of clusters to exempt is 10\r\n", __func__);
            return;
        }
             
        if(clust_num)
        {
            clust_list = (uint16_t *)pvPortMalloc(sizeof(uint16_t) * clust_num);
            if(!clust_list)
            {
                printf("%s,Fails to allocate buffer for cluster list\r\n", __func__);
                return;
            }
            for(uint8_t i = 0; i< clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], clust_list+i);
            }
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendEnableOrDisableApsLinkKeyAuthCmd(&glb_zclTxParam, true, clust_num, clust_list,  zcl_wwahRspCb);
        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);

        vPortFree(clust_list);
    }
}

void zbcli_zcl_wwah_disable_aps_link_key_auth_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t clust_num = 0;
    uint16_t *clust_list = NULL;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_disable_aps_link_key_auth_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <num_of_exempt_clus> <exempt_clusts>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "num_of_exempt_clus  - <uint8_t> exempt cluster num in total\r\n"
                "exempt_clusts... - <uint16_t> cluster ids ... \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &clust_num);
        if(clust_num > 10)
        {
            printf("%s, The maximum value of number of clusters to exempt is 10\r\n", __func__);
            return;
        }
        if(clust_num)
        {
            clust_list = (uint16_t *)pvPortMalloc(sizeof(uint16_t) * clust_num);
            if(!clust_list)
            {
                printf("%s,Fails to allocate buffer for cluster list\r\n", __func__);
                return;
            }
            for(uint8_t i = 0; i< clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], clust_list+i);
            }
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendEnableOrDisableApsLinkKeyAuthCmd(&glb_zclTxParam, false, clust_num, clust_list,  zcl_wwahRspCb);
        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);

        vPortFree(clust_list);
    }
}

void zbcli_zcl_wwah_aps_link_key_auth_query_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t clust_id = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_aps_link_key_auth_query_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <clust_id>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "clust_id- <uint16_t> cluster id \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &clust_id);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendApsLinkKeyAuthQueryCmd(&glb_zclTxParam, clust_id,  zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_enable_rejoin_algorithm_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t fast_rejoin_timeout_s = 0;
    uint16_t dur_s = 0;
    uint16_t first_backoff_s = 0;
    uint16_t max_backoff_s = 0;
    uint16_t max_backoff_iters = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 9;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_enable_rejoin_algorithm_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <fast_rejoin_timeout_s> <dur_s> <first_backoff_s> <max_backoff_s> <max_backoff_iters>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "fast_rejoin_timeout_s - <uint16_t> fast rejoin timeout in seconds\r\n"
                "dur_s - <uint16_t> duration between each rejoin in seconds\r\n"
                "first_backoff_s - <uint16_t> fast rejoin first backoff in seconds\r\n"
                "max_backoff_s - <uint16_t> max backoff time in seconds\r\n"
                "max_backoff_iters - <uint16_t> max backoff iterations\r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &fast_rejoin_timeout_s);
        get_uint16_from_string(&argv[para_cnt++], &dur_s);
        get_uint16_from_string(&argv[para_cnt++], &first_backoff_s);
        get_uint16_from_string(&argv[para_cnt++], &max_backoff_s);
        get_uint16_from_string(&argv[para_cnt++], &max_backoff_iters);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendRejoinAlgorithmCmd(&glb_zclTxParam, fast_rejoin_timeout_s, dur_s, first_backoff_s, max_backoff_s,  max_backoff_iters, zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_enable_periodic_router_checkins_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t check_in_intvl = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_enable_periodic_router_checkins_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <check_in_intvl>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "check_in_intvl- <check_in_intvl> check-in interval... \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &check_in_intvl);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendEnablePeriodicRouterCheckInsCmd(&glb_zclTxParam, check_in_intvl,  zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_set_pending_nwk_update_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t channel;
    uint16_t pan_id = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_set_pending_nwk_update_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <channel> <pan_id>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "channel - <uint8_t> channel\r\n"
                "pan_id - <pan_id> pand id \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &channel);
        get_uint16_from_string(&argv[para_cnt++], &pan_id);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendSetPendingNwkUpdateCmd(&glb_zclTxParam, channel, pan_id, zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_req_aps_acks_on_unicasts_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t clust_num = 0;
    uint16_t *clust_list = NULL;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_req_aps_acks_on_unicasts_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <num_of_exempt_clus> <exempt_clusts>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "num_of_exempt_clus  - <uint8_t> exempt cluster num in total\r\n"
                "exempt_clusts... - <uint16_t> cluster ids ... \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &clust_num);

        if(clust_num > 10)
        {
            printf("%s, The maximum value of number of clusters to exempt is 10\r\n", __func__);
            return;
        }
             
        if(clust_num)
        {
            clust_list = (uint16_t *)pvPortMalloc(sizeof(uint16_t) * clust_num);
            if(!clust_list)
            {
                printf("%s,Fails to allocate buffer for cluster list\r\n", __func__);
                return;
            }
            for(uint8_t i = 0; i< clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], clust_list+i);
            }
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendReqApsAcksOnUnicastsCmd(&glb_zclTxParam, clust_num, clust_list,  zcl_wwahRspCb);
        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);

        vPortFree(clust_list);
    }
}

void zbcli_zcl_wwah_debug_report_query_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t debug_report_id = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_aps_debug_report_query_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <debug_report_id>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "debug_report_id - <uint8_t> debug rerport id \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &debug_report_id);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahDebugReportQueryCmd(&glb_zclTxParam, debug_report_id,  zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_survey_beacon_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t std_beacons = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_survey_beacon_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <std_beacons>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "std_beacons - <uint8_t> standard beacons \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &std_beacons);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSurveyBeaconsCmd(&glb_zclTxParam, std_beacons, zcl_wwahRspCb);

        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);
    }
}

void zbcli_zcl_wwah_use_tc_for_cluster_cmd(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t addr_mode;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint8_t clust_num = 0;
    uint16_t *clust_list = NULL;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_wwah_req_aps_acks_on_unicasts_cmd <addr_mode> <dst_addr> <src_ep> <dst_ep> <num_of_clus> <clust_id_list>\r\n"
                "addr_mode - <uint8_t> 0: indirect, 1: group, 2:short, 3:ieee\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "num_of_clus  - <uint8_t> cluster num in total\r\n"
                "clust_id_list... - <uint16_t> cluster ids ... \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &addr_mode);
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint8_from_string(&argv[para_cnt++], &clust_num);

        if(clust_num == 0)
        {
            printf("%s, invalid value of number of clusters\r\n", __func__);
            return;
        }
             
        if(clust_num)
        {
            clust_list = (uint16_t *)pvPortMalloc(sizeof(uint16_t) * clust_num);
            if(!clust_list)
            {
                printf("%s,Fails to allocate buffer for cluster list\r\n", __func__);
                return;
            }
            for(uint8_t i = 0; i< clust_num; i++)
            {
                get_uint16_from_string(&argv[para_cnt++], clust_list+i);
            }
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(addr_mode, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zigbee_apsFrameTxOptionsSetup(ZB_APS_TX_OPTIONS_ACK_TRANS|ZB_APS_TX_OPTIONS_SEC_EN_TRANS);

        ret = zcl_wwahSendUseTcforClusterCmd(&glb_zclTxParam, clust_num, clust_list,  zcl_wwahRspCb);
        if(ret)
            printf("Fails to send wwah command with error(0x%x)\r\n", ret);

        vPortFree(clust_list);
    }
}

void zbcli_zcl_read_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t cluster_id = 0xffff;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 5;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_read <dst_addr> <src_ep> <dst_ep> <cluster> <attr1> [attr2] [...]\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "cluster - <uint16_t> cluster id\r\n"
                "attr1 - <uint16_t> attribute to read \r\n"
                "...\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);

        const unsigned int attr_num_to_read = argc - 1 - 4;//exclude zigbee zcl_read
        uint16_t *attribute_ids_to_read = (uint16_t *)pvPortMalloc(attr_num_to_read * sizeof(uint16_t));

        for(uint8_t i  = 0; i < attr_num_to_read; i++)
        {
            get_uint16_from_string(&argv[para_cnt++], attribute_ids_to_read+i);
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        ret = zcl_sendReadAttr(&glb_zclTxParam, cluster_id,
                         attr_num_to_read, attribute_ids_to_read, zcl_generalCommandRespCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
        
        vPortFree(attribute_ids_to_read);
        attribute_ids_to_read = NULL;
    }
}

void zbcli_zcl_write_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t cluster_id = 0xffff;
    uint16_t attr_id = 0xffff;
    uint8_t type = 0xff;
    uint16_t dataLen = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 7;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_write <dst_addr> <src_ep> <dst_ep> <cluster> <attr> <type> <value> \r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "cluster - <uint16_t> cluster id\r\n"
                "attr - <uint16_t> attribute id\r\n"
                "type - <uint8_t> attribute type\r\n"
                "value - <> attribute value to write\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint16_from_string(&argv[para_cnt++], &attr_id);
        get_uint8_from_string(&argv[para_cnt++], &type);

        dataLen = strlen(argv[para_cnt])/2;

        uint8_t dataSize = zcl_getAttrSizeByType(type, NULL);
        if (ZCL_ATTR_TYPE_OCTET_STRING == type || ZCL_ATTR_TYPE_CHAR_STRING == type)
        {
            dataSize = 1 + dataLen;
        } 
        else if (ZCL_ATTR_TYPE_LONG_OCTET_STRING == type || ZCL_ATTR_TYPE_LONG_CHAR_STRING == type)
        {
            dataSize = 2 + dataLen;
        }

        if(dataSize != 0)
        {
            uint8_t *data = (uint8_t *)pvPortMalloc(dataSize);
            if (ZCL_ATTR_TYPE_OCTET_STRING == type || ZCL_ATTR_TYPE_CHAR_STRING == type)
            {
                *data = dataLen;
                get_bytearray_from_string(&argv[para_cnt++], data+1, dataLen);
            }
            else if (ZCL_ATTR_TYPE_LONG_OCTET_STRING == type || ZCL_ATTR_TYPE_LONG_CHAR_STRING == type)
            {
                *(uint16_t*)data = dataLen;
                get_bytearray_from_string(&argv[para_cnt++], data+2, dataLen);
            }
            else
            {
                get_bytearray_from_string(&argv[para_cnt++], data, dataLen);
            }

            union _zbAddr dstAddr;
            dstAddr.shortAddr = dst_addr;
            zigbee_apsRadiusSetup(0);
            zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
            zigbee_apsFrameEPSetup(src_ep, dst_ep);
            zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

            // set recordNum(recCount) to 1, just for a cli demo 
            struct _zclWriteAttrRecord cliWriteAttrRecord;
            cliWriteAttrRecord.attrId = attr_id;
            cliWriteAttrRecord.dataType = type;
            cliWriteAttrRecord.attrData = data;
    
            zbRet_t ret = zcl_sendWriteAttr(&glb_zclTxParam, cluster_id, 1, &cliWriteAttrRecord, zcl_generalCommandRespCb);
            if(ret)
                printf("Failed to send command, error_code(0x%x)\r\n", ret);

            vPortFree(data);
            data = NULL;
        }
        else
        {
            printf("unsupported data type\r\n");
        }
    }
}

void zbcli_zcl_cfg_report(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;

    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t wClusterID = 0;
    uint16_t wAttributeID = 0;
    uint8_t dir = 0;
    uint8_t nType = 0;
    uint16_t wMinimumInterval = 0;
    uint16_t wMaximumInterval = 0;
    uint64_t reportableChange = 0;
    uint16_t timeout = 0;

    if(argc != (PRE_CLI_PARAM_NUM + 7) && argc != (PRE_CLI_PARAM_NUM + 10))
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_cfg_report <dst16> <src_ep> <dst_ep> <cluster> <dir> <attr> "
                "[<type> <min> <max> <reportChange>] or  [<timeout>]\r\n"
                "dst16 - <uint16_t> dest short addr\r\n"
                "src_ep - <uint8_t> srouce endpoint\r\n"
                "dst_ep - <uint8_t> dest endpoint\r\n"
                "cluster - <uint16_t> cluster id\r\n"
                "dir - <uint8_t> direction\r\n"
                "attr - <uint16_t> attribute id\r\n"
                "type - <uint8_t> zigbee attribute type\r\n"
                "min - <uin16_t> minimum interval\r\n"
                "max - <uint16_t> maximum intervale\r\n>"
                "reportChange - <uint8_t []> based on the type\r\n"
                "timeout - <uint16_t> timeout period\r\n"
                );
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &wClusterID);
        get_uint8_from_string(&argv[para_cnt++], &dir);
        get_uint16_from_string(&argv[para_cnt++], &wAttributeID);
        

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        if (ZCL_REPORT_DIRECTION_REPORTED == dir) 
        {
            get_uint8_from_string(&argv[para_cnt++], &nType);
            get_uint16_from_string(&argv[para_cnt++], &wMinimumInterval);
            get_uint16_from_string(&argv[para_cnt++], &wMaximumInterval);

            uint8_t dataSize = zcl_getAttrSizeByType(nType, NULL);
            get_bytearray_from_string(&argv[para_cnt++], (uint8_t *)&reportableChange, dataSize);
        } 
        else 
        {
            get_uint16_from_string(&argv[para_cnt++], &timeout);
        }

        // set recordNum(recCount) to 1, just for a cli demo
        struct _zclReportCfgRec cliCfgRptConfigRecord[1];
        cliCfgRptConfigRecord[0].dir = dir;
        cliCfgRptConfigRecord[0].attrId = wAttributeID;
        cliCfgRptConfigRecord[0].dataType = nType;
        cliCfgRptConfigRecord[0].minInterval = wMinimumInterval;
        cliCfgRptConfigRecord[0].maxInterval = wMaximumInterval;
        cliCfgRptConfigRecord[0].reportChange = reportableChange;
        cliCfgRptConfigRecord[0].timeoutPeriod = timeout;

        zbRet_t ret = zcl_sendCfgReport(&glb_zclTxParam, wClusterID, 1, (struct _zclReportCfgRec *)&cliCfgRptConfigRecord, zcl_generalCommandRespCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
        reportableChange = NULL;
    }
}

void zbcli_zcl_read_report_cfg(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t cluster_id = 0xffff;
    uint8_t dir = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;
    int ret = 0;

    if(argc < EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_read_report_cfg <dst_addr> <src_ep> <dst_ep> <cluster> <dir> <attr1> [attr2] [...]\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "cluster - <uint16_t> cluster id\r\n"
                "dir - <uint8_t> direction\r\n"
                "attr1 - <uint16_t> attribute to read \r\n"
                "...\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &cluster_id);
        get_uint8_from_string(&argv[para_cnt++], &dir);

        const unsigned int attr_num_to_read = argc - 1 - 5;//exclude cmd iteself
        struct _zclReadReportAttrRec *readReportAttrRecords = (struct _zclReadReportAttrRec *)pvPortMalloc(attr_num_to_read * sizeof(struct _zclReadReportAttrRec));
        for(uint8_t i  = 0; i < attr_num_to_read; i++)
        {
            readReportAttrRecords[i].dir = dir;
            get_uint16_from_string(&argv[para_cnt++], &readReportAttrRecords[i].attrId);
        }

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zbRet_t ret = zcl_sendReadReportCfg(&glb_zclTxParam, cluster_id, attr_num_to_read, readReportAttrRecords, zcl_generalCommandRespCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
        vPortFree(readReportAttrRecords);
    }
}

void zbcli_zcl_disc_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint16_t dst_addr = 0;
    uint8_t src_ep = 0;
    uint8_t dst_ep = 0;
    uint16_t clust_id = 0xffff;
    uint16_t start_attr_id = 0xffff;
    uint8_t max_num = 0x0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;
    
    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_zcl_disc_attr <dst_addr> <src_ep> <dst_ep> <clust_id> <start_attr_id> <attr num to read>\r\n"
                "dst_addr - <uint16_t> dst short addr\r\n"
                "src_ep - <uint8_t> source endpoint\r\n"
                "dst_ep - <uint8_t> dst endpoint\r\n"
                "clust_id - <uint16_t> cluster id \r\n"
                "start_attr_id <uint16_t> start attribute id \r\n"
                "max_num - <uint8_t> max attributes num to read\r\n");
        return;
    }
    else
    {
        get_uint16_from_string(&argv[para_cnt++], &dst_addr);
        get_uint8_from_string(&argv[para_cnt++], &src_ep);
        get_uint8_from_string(&argv[para_cnt++], &dst_ep);
        get_uint16_from_string(&argv[para_cnt++], &clust_id);
        get_uint16_from_string(&argv[para_cnt++], &start_attr_id);
        get_uint8_from_string(&argv[para_cnt++], &max_num);

        union _zbAddr dstAddr;
        dstAddr.shortAddr = dst_addr;
        zigbee_apsRadiusSetup(0);
        zigbee_apsFrameDstAddrSetup(ZB_APS_ADDR_MODE_SHORT, dstAddr);
        zigbee_apsFrameEPSetup(src_ep, dst_ep);
        zigbee_apsFrameProfileIdSetup(ZB_PROFILE_ID_HA);

        zbRet_t ret = zcl_sendDiscoverAttr(&glb_zclTxParam, clust_id, start_attr_id, max_num, zcl_generalCommandRespCb);
        if(ret)
            printf("Failed to send command, error_code(0x%x)\r\n", ret);
    }
}

void zbcli_reset(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    zb_resetToFactoryDefault();
}

void zbcli_reboot(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    GLB_SW_System_Reset();
}

void zbcli_set_tx_power(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t power_dbm;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_tx_power <power>\r\n"
                "power - <uint8_t> 0/10/14 \r\n");
        return;
    }
    else
    {   
        get_uint8_from_string(&argv[para_cnt++], &power_dbm);
        zb_setTxPower((int8_t)power_dbm);
    }
}

void zbcli_get_local_clust_list(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t ep;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_get_clust_list <ep>\r\n"
                "ep - <uint8_t> endpoint \r\n");
        return;
    }
    else
    {   
        get_uint8_from_string(&argv[para_cnt++], &ep);
        uint16_t *serverList = NULL;
        uint8_t serverClustNum = zb_getDeviceInClustCnt(ep);
        if(serverClustNum != 0)
        {
            serverList = (uint16_t*)pvPortMalloc(serverClustNum * sizeof(uint16_t));
        }

        uint8_t clientClustNum = zb_getDeviceOutClustCnt(ep);
        uint16_t *clientList = NULL;
        if(clientClustNum != 0)
        {
            clientList = (uint16_t*)pvPortMalloc(clientClustNum * sizeof(uint16_t));
        }

        zb_getDeviceClustList(ep, serverList, clientList);

        for(uint8_t i =0; i < serverClustNum; i++)
        {
            printf("Server Cluster ID is 0x%2x\r\n", serverList[i]);
        }
        for(uint8_t i =0; i < clientClustNum; i++)
        {
            printf("Client Cluster ID is 0x%2x\r\n", clientList[i]);
        }

        vPortFree(serverList);
        vPortFree(clientList);
        serverList = NULL;
        clientList = NULL;

        uint8_t epList[MAX_DY_CLUST_APP] = {0xff, 0xff, 0xff, 0xff, 0xff};
        zb_getLocalEpList(epList);
        for(uint8_t i =0; i < MAX_DY_CLUST_APP; i++)
        {
            printf("Ep[%d] is 0x%x\r\n", i, epList[i]);
        }
    }
}

void zbcli_get_mac(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t addr[8];
    extern int bl_wireless_mac_addr_get(uint8_t mac[8]);
    bl_wireless_mac_addr_get(addr);
    for (uint8_t i = 0; i < 8; i++)
    {
        // mac[0] is the lowest byte, mac[7] is the highest byte
        // mac[0] is transmitted first in air packet
        printf("mac[%d]%x \r\n",i, addr[i]);
    }
}

void zbcli_set_local_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    zbRet_t status;
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t srcEp = 0;
    uint8_t dir = 0;
	uint16_t clusterId, attrId;
	uint8_t type;
	uint8_t *data = NULL;
    uint16_t dataLen = 0;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 6;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_local_attr <srcEp> <clusterId> <attrId> <Type> <data>\r\n"
                "srcEp - <uint8_t> local endpoint to set \r\n"
                "dir - <uint8_t> cluster server (0) or client(1) \r\n"
                "clusterId - <uint16_t> cluster id to set \r\n"
                "attrId - <uint16_t> attribtue id to set \r\n"
                "Type - <uint8_t> attribute type \r\n"
                "data - <uint8_t *> data to set \r\n");
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &srcEp);
        get_uint8_from_string(&argv[para_cnt++], &dir);
		get_uint16_from_string(&argv[para_cnt++], &clusterId);
		get_uint16_from_string(&argv[para_cnt++], &attrId);
		get_uint8_from_string(&argv[para_cnt++], &type);
        dataLen = strlen(argv[para_cnt])/2;

        uint8_t dataSize = zcl_getAttrSizeByType(type, NULL);
        if (ZCL_ATTR_TYPE_OCTET_STRING == type || ZCL_ATTR_TYPE_CHAR_STRING == type)
        {
            dataSize = 1 + dataLen;
        } 
        else if (ZCL_ATTR_TYPE_LONG_OCTET_STRING == type || ZCL_ATTR_TYPE_LONG_CHAR_STRING == type)
        {
            dataSize = 2 + dataLen;
        }
        
        if(dataSize != 0)
        {
            data = (uint8_t *)pvPortMalloc(dataSize);

			// for cli using get_bytearray_from_string to get para for 'data'
			// in application, user replace it by your own code;
            if (ZCL_ATTR_TYPE_OCTET_STRING == type || ZCL_ATTR_TYPE_CHAR_STRING == type)
            {
                *data = dataLen;
                get_bytearray_from_string(&argv[para_cnt++], data+1, dataLen);
            }
            else if (ZCL_ATTR_TYPE_LONG_OCTET_STRING == type || ZCL_ATTR_TYPE_LONG_CHAR_STRING == type)
            {
                *(uint16_t*)data = dataLen;
                get_bytearray_from_string(&argv[para_cnt++], data+2, dataLen);
            }
            else
            {
                get_bytearray_from_string(&argv[para_cnt++], data, dataLen);
            }

            if(ZCL_CLUST_DIR_IN == dir) 
            {
			    status = zcl_setAttr(clusterId, attrId, data, dataSize, srcEp);
            }
            else
            {
                status = zcl_setClientAttr(clusterId, attrId, data, dataSize, srcEp);
            }

            if (status != ZB_SUCC)
            {
                printf("Error: set attr failed, status=0x%x\r\n", status);
            }

            vPortFree(data);
			data = NULL;
        } 
        else
        {
            printf("unsupported data type\r\n");
        }
    } 
}

void zbcli_get_local_attr(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    zbRet_t status;
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t srcEp;
    uint16_t clusterId, attrId;
    uint8_t maxSize = 0x80;
    uint8_t dir = 0;
    uint8_t *data = NULL;
    uint8_t dataSize = 0;

    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 4;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_get_local_attr <srcEp> <clusterId> <attrId> <Type>\r\n"
                "srcEp - <uint8_t> local endpoint to set \r\n"
                "dir - <uint8_t> cluster server (0) or client(1) \r\n"
                "clusterId - <uint16_t> cluster id to set \r\n"
                "attrId - <uint16_t> attribtue id to set \r\n");

        return;
    }
    else
    {   
        get_uint8_from_string(&argv[para_cnt++], &srcEp);
        get_uint8_from_string(&argv[para_cnt++], &dir);
        get_uint16_from_string(&argv[para_cnt++], &clusterId);
        get_uint16_from_string(&argv[para_cnt++], &attrId);

        data = (uint8_t *)pvPortMalloc(maxSize);
        if(ZCL_CLUST_DIR_IN == dir) 
        {
            status = zcl_getAttr(clusterId, attrId, data, &dataSize, srcEp);
        }
        else
        {
            status = zcl_getClientAttr(clusterId, attrId, data, &dataSize, srcEp);
        }

        if (status == ZB_SUCC)
        {
            for (uint8_t i = 0; i < dataSize; i++)
            {
                printf("zcl get data: 0x%x\r\n", data[i]);
            }

        }
        else{
            printf("Error: get attr failed, status=0x%x\r\n", status);
        }
        vPortFree(data);
    }
}

void zbcli_get_link_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t link_key[16] = {0,};

    zbRet_t status = zb_psb_get(ZB_PSB_SAS_PRECONFIG_LINK_KEY, link_key);

    if(ZB_SUCC == status)
    {
        printf("Link Key: KeyValue ");
        for(uint8_t i = 0; i < 16; i++)
            printf("%02x", link_key[i]);
        printf("\r\n---------------------------------\r\n");            
    }
    else
    {
        printf("Get link key fail: 0x%x\r\n", status);
    }
}

void zbcli_set_link_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t link_key[16] = {0,};
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_link_key  <link_key>\r\n"
                "link_key - <uint8_t*> link key with the paired mac_addr\r\n");

        return;
    }
    else
    {   
        get_bytearray_from_string(&argv[para_cnt++], link_key, 16);

        zbRet_t status = zb_psb_set(ZB_PSB_SAS_PRECONFIG_LINK_KEY, link_key);
        if(ZB_SUCC == status)
        {
            printf("Set dev link key success: 0x%x\r\n", status);
        }
        else
        {
            printf("Set dev link key fail: 0x%x\r\n", status);   
        }
    }
}

#if defined(CFG_ZIGBEE_TOUCHLINK)
void zbcli_enable_touchLink(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t srcEp = 1;
    uint8_t enable = 0;
    zbRet_t status;
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 2;
   
    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_enable_touchLink <ep>  <enable>r\n"
                "ep - <uint8_t>: local endpoint \r\n"
                "enable - <uint8_t>: enable or disalbe \r\n"
                );
        return;
    }
    else
    {
        get_uint8_from_string(&argv[para_cnt++], &srcEp);
        get_uint8_from_string(&argv[para_cnt++], &enable);
        status = zb_enableTouchlink(srcEp, enable);
        if(ZB_SUCC == status)
        {
            printf("enable or disable touchlink successfully\r\n");
        }
        else
        {
            printf("Fail to enable or disable touchlink with error 0x%x\r\n", status);   
        }
    }
}

void zbcli_set_touchlink_product_key(char* pcWriteBuffer, int xWriteBufferLen, int argc, char** argv)
{
    uint8_t para_cnt = PRE_CLI_PARAM_NUM;
    uint8_t key[16] = {0,};
    const uint8_t EXPECTED_PARA_CNT = PRE_CLI_PARAM_NUM + 1;

    if(argc != EXPECTED_PARA_CNT)
    {
        printf("Wrong number of args\r\n");
        printf("zb_set_touchlink_product_key  <touchlink_product_key>\r\n"
                "touchlink_product_key - <uint8_t*>\r\n");

        return;
    }
    else
    {   
        get_bytearray_from_string(&argv[para_cnt++], key, 16);

        zbRet_t status = zb_setTouchlinkProductKey(key);
        
        if(ZB_SUCC == status)
        {
            printf("Set touchlink product key successfully: 0x%x\r\n", status);
        }
        else
        {
            printf("Fail to set touchlink product key: 0x%x\r\n", status);   
        }
    }
}
#endif

int zb_cli_register(void)
{
    // static command(s) do NOT need to call aos_cli_register_command(s) to register.
    // However, calling aos_cli_register_command(s) here is OK but is of no effect as cmds_user are included in cmds list.
    // XXX NOTE: Calling this *empty* function is necessary to make cmds_user in this file to be kept in the final link.
    //aos_cli_register_commands(btStackCmdSet, sizeof(btStackCmdSet)/sizeof(btStackCmdSet[0]));
    return 0;
}

