#ifndef ROCK_NEO_SCE_CAMERA_H
#define ROCK_NEO_SCE_CAMERA_H

#include "common.h"

// 16.16 fixed-point word, also read as its integer half.
typedef union
{
    sint32 w;
    struct
    {
        uint16 frac;
        sint16 i;
    } h;
} SCENE_FIX;

// The scene camera at 0x800BC730: position, angles and their speeds (16.16), the shake
// offsets, and the camera script Sce_camera_script_exec walks.
typedef struct
{
    uint8 reserved00[3];
    uint8 follow_3;
    uint8 reserved04[4];
    uint8 mode_8;
    uint8 index_9;
    uint8 reserved0a[6];
    sint32 pos_10;
    sint32 pos_14;
    sint32 pos_18;
    uint8 reserved1c[4];
    sint32 vel_20;
    sint32 vel_24;
    sint32 vel_28;
    uint8 reserved2c[0x14];
    SCENE_FIX rot_40;
    SCENE_FIX rot_44;
    SCENE_FIX rot_48;
    uint8 reserved4c[4];
    sint32 rot_vel_50;
    sint32 rot_vel_54;
    sint32 rot_vel_58;
    uint8 reserved5c[0x14];
    sint32 pos_70;
    sint32 pos_74;
    sint32 pos_78;
    uint8 reserved7c[4];
    sint32 vel_80;
    sint32 vel_84;
    sint32 vel_88;
    uint8 reserved8c[0x14];
    sint32 off_A0;
    sint32 off_A4;
    sint32 off_A8;
    uint8 reservedac[4];
    sint32 ofs_x_B0;
    sint32 ofs_y_B4;
    sint32 ofs_z_B8;
    uint8 reservedbc[4];
    uint32 *cmd_C0;
} SCENE_CAM;

extern SCENE_CAM Sce_camera_work;

#endif
