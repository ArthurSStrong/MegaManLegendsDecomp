#ifndef ROCK_NEO_CAMERA_H
#define ROCK_NEO_CAMERA_H

#include "common.h"

// Camera vector block: 16 bytes copied as four words.
typedef struct
{
    sint32 x, y, z, w;
} CAM_VEC;

// GTE-style rotation angles and matrix, local view.
typedef struct
{
    sint16 vx;
    sint16 vy;
    sint16 vz;
    sint16 pad;
} CAM_ROT;

// The camera work as 0x39 words, for the copy saved in D_8009A478.
typedef struct
{
    uint32 w[0x39];
} CAM_SAVE;

// The camera work at 0x800A3958 (0xE4 bytes).
typedef struct
{
    uint8 routine_0;           // 00
    uint8 mode_1;              // 01
    uint8 flag_2;              // 02
    uint8 flag_3;              // 03
    uint8 mode_4;              // 04: 1 follows the player, 3 the scene camera
    uint8 flag_5;              // 05
    uint8 flag_6;              // 06
    uint8 flag_7;              // 07
    uint8 flag_8;              // 08
    sint8 step_9;              // 09
    sint8 angle_A;             // 0A
    uint8 reserved0B;          // 0B
    sint32 dist_0C;            // 0C
    sint32 rot_10;             // 10
    sint32 height_14;          // 14
    sint32 value_18;           // 18
    sint32 value_1C;           // 1C
    sint32 value_20;           // 20
    sint32 dist_24;            // 24
    sint32 rot_28;             // 28
    sint32 height_2C;          // 2C
    sint32 value_30;           // 30
    sint32 value_34;           // 34
    sint32 value_38;           // 38
    sint32 dist_3C;            // 3C
    sint32 rot_40;             // 40
    sint32 height_44;          // 44
    CAM_VEC pos_48;            // 48
    CAM_VEC vec_58;            // 58
    CAM_VEC pos_68;            // 68
    CAM_VEC vec_78;            // 78
    CAM_VEC pos_88;            // 88
    CAM_VEC pos_98;            // 98
    CAM_VEC vec_A8;            // A8
    CAM_ROT rot_B8;            // B8
    uint32 work_C0[8];         // C0
    struct PL_WORK *target_E0; // E0
} CAM_WORK;

// The camera work (Capcom's Camera_work). Camera_aim_end reaches it through a cast view instead:
// GCC then folds each field address to its own lui/%lo rather than keeping &flag_8 in a register.
#define CAMERA_WORK_VIEW (*(CAM_WORK *)(uint8 *)&Camera_work)

extern CAM_WORK Camera_work;

#endif
