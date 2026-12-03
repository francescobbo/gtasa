#pragma once
#define DBT_DEVICEARRIVAL 0x8000
#define DBT_DEVICEREMOVECOMPLETE 0x8004
#define DBT_DEVTYP_VOLUME 0x2
typedef struct _DEV_BROADCAST_HDR { DWORD dbch_size, dbch_devicetype, dbch_reserved; } DEV_BROADCAST_HDR;
typedef struct _DEV_BROADCAST_VOLUME {
    DWORD dbcv_size, dbcv_devicetype, dbcv_reserved, dbcv_unitmask; WORD dbcv_flags;
} DEV_BROADCAST_VOLUME;
#define DBTF_MEDIA 0x1
