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

// The camera work as 0x39 words, for the copy saved in Camera_save.
typedef struct
{
    uint32 w[0x39];
} CAM_SAVE;

// The camera work at 0x800A3958 (0xE4 bytes).
typedef struct
{
    uint8 routine_0;           // 00
    uint8 mode_1;              // 01
    uint8 cur_weight_2;        // 02: the current view's weight in the blend with alt_* (0: off)
    uint8 weight_cut_3;        // 03: the weights add up to 0x100 - this
    uint8 mode_4;              // 04: 1 follows the player, 3 the scene camera
    uint8 follow_mode_5;       // 05
    uint8 behind_mode_6;       // 06: camera_behind_player: 1 far, 2 near
    uint8 swing_7;             // 07: the shake Swing_Camera sets
    uint8 aim_mode_8;          // 08: 0 none, 1 behind the player, 3 aiming
    sint8 blend_step_9;        // 09
    sint8 blend_timer_A;       // 0A: 0x40 to 0, -1 when no blend runs
    uint8 reserved0B;          // 0B
    sint32 dist_0C;            // 0C
    sint32 rot_10;             // 10
    sint32 height_14;          // 14
    sint32 ofs_dist_18;        // 18
    sint32 ofs_rot_1C;         // 1C
    sint32 ofs_height_20;      // 20
    sint32 dist_24;            // 24
    sint32 rot_28;             // 28
    sint32 height_2C;          // 2C
    sint32 alt_dist_30;        // 30
    sint32 alt_rot_34;         // 34
    sint32 alt_height_38;      // 38
    sint32 dist_3C;            // 3C
    sint32 rot_40;             // 40
    sint32 height_44;          // 44
    CAM_VEC pos_48;            // 48
    CAM_VEC ofs_pos_58;        // 58
    CAM_VEC pos_68;            // 68
    CAM_VEC alt_pos_78;        // 78
    CAM_VEC pos_88;            // 88
    CAM_VEC pos_98;            // 98
    CAM_VEC pos_prev_A8;       // A8: last frame's pos_98
    CAM_ROT rot_B8;            // B8
    uint32 work_C0[8];         // C0
    struct PL_WORK *target_E0; // E0
} CAM_WORK;

// The camera work (Capcom's Camera_work). Camera_aim_end reaches it through a cast view instead:
// GCC then folds each field address to its own lui/%lo rather than keeping &aim_mode_8 in a
// register.
#define CAMERA_WORK_VIEW (*(CAM_WORK *)(uint8 *)&Camera_work)

extern CAM_WORK Camera_work;

#endif
