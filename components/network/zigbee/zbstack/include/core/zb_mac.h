#ifndef _ZB_MAC_H
#define _ZB_MAC_H

// Mac Layer Status Values, from core spec
enum {
    ZB_MAC_SUCC                   = 0x00,
    ZB_MAC_BEACON_LOSS            = 0xe0,
    ZB_MAC_CHANL_ACCESS_FAILURE   = 0xe1,
    ZB_MAC_DENIED                 = 0xe2,
    ZB_MAC_DISABLE_TRX_FAILURE    = 0xe3,
    ZB_MAC_FRAME_TOO_LONG         = 0xe5,
    ZB_MAC_INVALID_GTS            = 0xe6,
    ZB_MAC_INVALID_HANDLE         = 0xe7,
    ZB_MAC_INVALID_PARAMETER      = 0xe8,
    ZB_MAC_NO_ACK                 = 0xe9,
    ZB_MAC_NO_BEACON              = 0xea,
    ZB_MAC_NO_DATA                = 0xeb,
    ZB_MAC_NO_SHORT_ADDR          = 0xec,
    ZB_MAC_OUT_OF_CAP             = 0xed,
    ZB_MAC_PAN_ID_CONFLICT        = 0xee,
    ZB_MAC_REALIGNMENT            = 0xef,

    ZB_MAC_COUNTER_ERROR          = 0xdb,
    ZB_MAC_IMPROPER_KEY_TYPE      = 0xdc,
    ZB_MAC_IMPROPER_SEC_LEVEL     = 0xdd,
    ZB_MAC_UNSUPPORTED_LEGACY     = 0xde,
    ZB_MAC_UNSUPPORTED_SEC        = 0xdf,

    ZB_MAC_TRAN_EXPIRED          = 0xf0,
    ZB_MAC_TRAN_OVERFLOW         = 0xf1,         
    ZB_MAC_TX_ACTIVE             = 0xf2,               
    ZB_MAC_UNAVAILABLE_KEY       = 0xf3,   
    ZB_MAC_UNSUPPORTED_ATTR      = 0xf4,    
    ZB_MAC_INVALID_ADDR          = 0xf5,      
    ZB_MAC_INVALID_ON_TIME_TOO_LONG = 0xf6, 
    ZB_MAC_PAST_TIME             = 0xf7,           
    ZB_MAC_TRACKING_OFF          = 0xf8,      
    ZB_MAC_INVALID_INDEX         = 0xf9,         
    ZB_MAC_LIMIT_REACHED         = 0xfa,
    ZB_MAC_READ_ONLY             = 0xfb,            
    ZB_MAC_SCAN_IN_PROG          = 0xfc,        
    ZB_MAC_SUPERFRAME_OVERLAP    = 0xfd 
};
#endif
