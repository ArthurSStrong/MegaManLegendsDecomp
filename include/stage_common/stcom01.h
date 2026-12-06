#ifndef STCOM01_H
#define STCOM01_H

#include "common.h"
#include "stage_common/rock_neo.h"

// The block at +0x348 of the work slot; routines take its address for its routine byte.
typedef struct
{
    uint16 flags;        // 348
    uint8 value_2;       // 34A
    uint8 routine;       // 34B
    sint16 value_4;      // 34C
    sint16 turn;         // 34E: turn speed
    sint16 timer;        // 350: countdown
    sint16 value_A;      // 352
    STCOM_SVECTOR pos_C; // 354
    sint16 value_14;     // 35C
    sint16 value_16;     // 35E
    sint16 value_18;     // 360
    sint16 value_1A;     // 362
    sint16 value_1C;     // 364
    sint16 value_1E;     // 366
    uint16 range_20;     // 368: how near the player must come (stcom01_move_main)
} STCOM01_CTL;

// The work slot stcom01's routines run on. Freed through ROCK_NEO.EXE's Close_EM_WORK, so it is
// one of the 0x3C0-byte slots at Em_work_tbl there (GAME_WORK_3C0 in ROCK_NEO's game.h, which
// names other fields; the two views aren't reconciled yet). Only the fields used so far.
typedef struct STCOM01_WORK
{
    uint8 flags_0;                          // 00
    uint8 reserved01;                       // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    uint8 param_C;                          // 0C
    uint8 param_D;                          // 0D
    uint8 param_E;                          // 0E
    uint8 param_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C: position as 16.16
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR velocity;                 // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 rot_goal_64;                     // 64: angle the slot turns toward
    uint8 reserved66[8];                    // 66
    sint16 value_6E;                        // 6E
    uint8 reserved70[8];                    // 70
    uint32 value_78;                        // 78
    uint8 reserved7C[0x2B];                 // 7C
    sint8 state_A7;                         // A7: negative ends routine_2's step
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC: animation (stcom01_walk_anim picks it)
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 value_B0;                        // B0
    sint16 value_B2;                        // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x1E8];               // 160
    STCOM01_CTL ctl;                        // 348
    uint8 reserved36A[0x56];                // 36A
} STCOM01_WORK;

typedef void (*STCOM01_FUNC)(STCOM01_WORK *wp);

typedef struct
{
    sint32 a, b, c;
} STCOM01_PARAM3;

extern uint8 stcom01_box[];                  // data_10 (stcom01_move_init)
extern STCOM01_FUNC stcom01_move01_tbl[];    // routine_1 handlers (stcom01_move_main)
extern STCOM01_FUNC stcom01_move00_tbl[];    // routine_0 handlers (stcom01_move)
extern STCOM01_FUNC stcom01_stand_tbl[];     // routine_2 handlers (stcom01_move_stand)
extern STCOM01_FUNC stcom01_pace_tbl[];      // routine_2 handlers (stcom01_move_pace)
extern STCOM01_FUNC stcom01_lap_tbl[];       // routine_2 handlers (stcom01_move_lap)
extern STCOM01_FUNC stcom01_wander_tbl[];    // routine_2 handlers (stcom01_move_wander)
extern STCOM01_FUNC stcom01_talk_tbl[];      // ctl.routine handlers (stcom01_move_talk)
extern STCOM01_FUNC stcom01_talk2_tbl[];     // ctl.routine handlers (stcom01_move_talk2)
extern STCOM01_FUNC stcom01_talk_look_tbl[]; // ctl.routine handlers (stcom01_move_talk_look)
extern STCOM01_FUNC stcom01_talk_cam_tbl[];  // ctl.routine handlers (stcom01_move_talk_cam)
extern STCOM01_FUNC stcom01_talk_pose_tbl[]; // ctl.routine handlers (stcom01_move_talk_pose)
extern STCOM01_PARAM3 stcom01_shadow_tbl[];  // by kind_2: Model_Shadow_Trans's arguments
extern uint8 stcom01_speed_tbl[];            // speed by kind_2 (stcom01_speed)
extern uint8 stcom01_stand_wait_tbl[4][16];  // random wait times (stcom01_stand_init)
extern uint8 stcom01_pace_step_tbl[];        // 4 x 16 random steps, row by param_D bits 4-5
extern uint8 stcom01_pace_wait_tbl[2][16];   // random wait times (stcom01_pace_choose)
extern uint8 stcom01_D_0668[16];             // random wait times (stcom01_pace_choose)
extern uint8 stcom01_lap_step_tbl[16];       // random choice (stcom01_lap_choose)
extern uint8 stcom01_lap_wait_tbl[3][16];    // random wait times (stcom01_lap_choose)
extern uint8 stcom01_wander_step_tbl[16];    // random choice (stcom01_wander_choose)
extern uint8 stcom01_D_0700[16];             // random choice, kind 0x2A (stcom01_wander_choose)
extern uint8 stcom01_D_0710[16];             // random flags (stcom01_wander_choose)
extern uint8 stcom01_D_0720[16];             // random flags, kind 0x2A (stcom01_wander_choose)
extern uint8 stcom01_wander_wait_tbl[16];    // random wait times (stcom01_wander_choose)

// ROCK_NEO.EXE: steps the angle `rot` toward `goal` by at most `speed`; returns the step (0 when
// there). See rock_neo.h.
sint16 Muku_angle(sint32 goal, sint32 rot, sint32 speed);

sint32 stcom01_act_anim(uint8 kind);
sint32 stcom01_stand_anim(uint8 kind);
sint32 stcom01_walk_anim(uint8 kind);
uint8 stcom01_was_walking(STCOM01_WORK *wp);
void stcom01_move_main(STCOM01_WORK *wp);
void stcom01_talk_check(STCOM01_WORK *wp);
sint32 stcom01_speed(STCOM01_WORK *wp, uint8 mode);
uint8 stcom01_player_near(STCOM01_WORK *wp, sint32 a1, sint32 a2);

// ROCK_NEO.EXE (see rock_neo.h).
sint16 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
sint16 Scr_height_check(void *wp);

#endif // STCOM01_H
