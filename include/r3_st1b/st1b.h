#ifndef ST1B_H
#define ST1B_H

#include "common.h"
#include "stage_common/stage.h"

// From r3_st03 (ST03_ACTOR_CTL).
// A 0x20-byte control block of ST1B_ACTOR (at +0x348 and +0x368).
typedef struct
{
    uint16 flags_0;         // 00
    uint16 value_2;         // 02
    sint16 timer_4;         // 04
    sint16 value_6;         // 06
    sint16 value_8;         // 08
    sint16 timer_A;         // 0A
    STCOM_SVECTOR target_C; // 0C: where the actor turns or walks to
    uint32 hit_14;          // 14: damage in the low 24 bits, kind bits above
    uint16 value_18;        // 18
    uint16 value_1A;        // 1A
    uint16 value_1C;        // 1C
    uint16 value_1E;        // 1E
} ST1B_ACTOR_CTL;

// From r3_st03 (ST03_ACTOR).
// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the blocks at +0x348
// and +0x368 named.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 value_4;                          // 04
    uint8 reserved05[3];                    // 05
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 timer_C;                          // 0C
    sint8 value_D;                          // 0D
    sint8 value_E;                          // 0E
    sint8 value_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0x28];                 // 7C
    uint8 frame_A4;                         // A4
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0x10];                 // B4
    STCOM_SVECTOR view_pos_C4;              // C4
    uint8 reservedCC[0x8C];                 // CC
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST1B_ACTOR_CTL ctl;                     // 348
    ST1B_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST1B_ACTOR;

// From r3_st03 (STCOM01_CTL).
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
} ST1B_STCOM01_CTL;

// From r3_st03 (STCOM01_WORK).
// The work slot stcom01's routines run on. Freed through ROCK_NEO.EXE's Close_EM_WORK, so it is
// one of the 0x3C0-byte slots at Em_work_tbl there (GAME_WORK_3C0 in ROCK_NEO's game.h, which
// names other fields; the two views aren't reconciled yet). Only the fields used so far.
typedef struct ST1B_STCOM01_WORK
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
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    uint32 box_78;                          // 78
    uint8 reserved7C[0x2B];                 // 7C
    sint8 step_ctl_A7;                      // A7: negative ends routine_2's step
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC: animation (stcom01_walk_anim picks it)
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x1E8];               // 160
    ST1B_STCOM01_CTL ctl;                   // 348
    uint8 reserved36A[0x56];                // 36A
} ST1B_STCOM01_WORK;

// From r3_st0d (ST0D_ORBIT, ST0D_ORBITER).
// The circle a ST1B_ORBITER runs round (+0xCC).
typedef struct
{
    sint16 x_0;         // CC: center
    sint16 y_2;         // CE
    sint16 z_4;         // D0
    sint16 speed_6;     // D2: added to the angle every frame
    sint16 angle_8;     // D4
    uint8 reservedA[2]; // D6
    sint32 radius_C;    // D8
} ST1B_ORBIT;

// A 0x10C-byte slot (Open_SHL_WORK) whose model runs round a circle (st1b_orbit_move).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 reserved01[7];                    // 01
    uint8 routine_0;                        // 08
    uint8 reserved09[3];                    // 09
    sint8 value_C;                          // 0C: nonzero: Model_work_init2 sets it up
    sint8 radius_D;                         // 0D: radius / 10
    sint8 speed_E;                          // 0E
    sint8 reverse_F;                        // 0F: runs the other way round
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x28];                 // 64
    STCOM_MATRIX matrix;                    // 8C
    STCOM_SVECTOR position_AC;              // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[0x14];                 // B8
    ST1B_ORBIT orbit;                       // CC
    uint8 reservedDC[0x30];                 // DC
} ST1B_ORBITER;

// The room-entry request Room_entry (Room_entry_dest_x..Room_entry_fade_out are also reached
// through their own symbols).
typedef struct
{
    uint8 reserved00[8]; // 00
    sint16 dest_x;       // 08
    sint16 dest_y;       // 0A
    sint16 dest_z;       // 0C
    uint8 reserved0E[4]; // 0E
    sint16 rot;          // 12
    sint8 mode;          // 14
    uint8 flags15;       // 15
    uint8 stage;         // 16
    uint8 room;          // 17
    uint8 fade_in;       // 18
    uint8 fade_out;      // 19
} ST1B_ENTRY;

// Game_work fields st1b_event_49_step_4 updates when the stage ends (play time at +0xC, its copy at
// +0x14, a saturating count at +0x18).
#define ST1B_GAME_TIME_C   (*(uint32 *)((uint8 *)&Game_work + 0xC))
#define ST1B_GAME_TIME_14  (*(uint32 *)((uint8 *)&Game_work + 0x14))
#define ST1B_GAME_COUNT_18 (*(uint16 *)((uint8 *)&Game_work + 0x18))
#define ST1B_GAME_FLAG_1A  (*(uint16 *)((uint8 *)&Game_work + 0x1A))
#define ST1B_GAME_VALUE_5B (*((sint8 *)&Game_work + 0x5B))

// The routines of st1b_em0a_08_tbl: the work slot and the halfwords at its +0x328.
typedef void (*ST1B_BASE_FUNC)(STAGE_OBJ *wp, sint16 *base);

// A view of the work slots r3_st1b's remaining routines take, with the fields named by offset
// (generated from their accesses; the objects differ, so a field may mean different things).
typedef struct ST1B_VIEW ST1B_VIEW;

typedef void (*ST1B_VIEW_FUNC)(ST1B_VIEW *wp);
struct ST1B_VIEW
{
    sint8 flags_0;   // 0
    uint8 value_1;   // 1
    uint8 kind_2;    // 2
    uint8 variant_3; // 3
    uint8 value_4;   // 4
    uint8 value_5;   // 5
    uint8 value_6;   // 6
    uint8 value_7;   // 7
    uint8 routine_0; // 8
    uint8 routine_1; // 9
    uint8 routine_2; // A
    uint8 routine_3; // B
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_C;                                  // C
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    sint16 vel_x_44;                        // 44
    uint8 reserved46[0x2];                  // 46
    sint16 vel_z_48;                        // 48
    uint8 reserved4A[0xA];                  // 4A
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 value_64;                        // 64
    uint8 reserved66[0x8];                  // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[0x8];                  // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0x1C];                 // 7C
    sint32 value_98;                        // 98
    uint8 reserved9C[0x8];                  // 9C
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_A4;                 // A4
    uint8 reservedA8[0x4];  // A8
    STCOM_SVECTOR vec_AC;   // AC
    sint32 value_B4;        // B4
    uint8 reservedB8[0x14]; // B8
    uint16 value_CC;        // CC
    sint16 value_CE;        // CE
    uint16 value_D0;        // D0
    uint16 value_D2;        // D2
    sint16 value_D4;        // D4
    uint8 reservedD6[0x2];  // D6
    sint32 value_D8;        // D8
    uint8 reservedDC[0x20]; // DC
    uint8 value_FC;         // FC
    uint8 reservedFD[0x5B]; // FD
    sint32 value_158;       // 158
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_15C;                  // 15C
    uint8 reserved160[0x20];  // 160
    sint16 value_180;         // 180
    sint16 value_182;         // 182
    sint16 value_184;         // 184
    uint8 reserved186[0x35A]; // 186
    uint16 value_4E0;         // 4E0
    uint8 value_4E2;          // 4E2
    uint8 value_4E3;          // 4E3
    sint16 value_4E4;         // 4E4
    sint16 value_4E6;         // 4E6
    uint8 reserved4E8[0x2];   // 4E8
    sint16 value_4EA;         // 4EA
    uint8 reserved4EC[0xB8];  // 4EC
};

// The block at +0x4E0 of ST1B_TALKER.
typedef struct
{
    uint16 flags_0;  // 00
    uint8 anim_2;    // 02: the animation to go back to
    uint8 routine_3; // 03
    sint16 angle_4;  // 04: the rotation.y to turn back to
    sint16 turn_6;   // 06: turn speed
} ST1B_TALK;

// A 0x5A4-byte work slot of a villager who talks, with its talk block at +0x4E0.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    uint8 value_C;                          // 0C
    uint8 reserved0D[7];                    // 0D
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x43];                 // 64
    sint8 step_ctl_A7;                      // A7: negative at the end of the animation
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[0x432];                // AE
    ST1B_TALK talk;                         // 4E0
    uint8 reserved4E8[0xBC];                // 4E8
} ST1B_TALKER;

typedef void (*ST1B_TALKER_FUNC)(ST1B_TALKER *wp);

extern STAGE_ROOM2_FUNC st1b_event_56_tbl[];
extern STAGE_SLOT_FUNC *st1b_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st1b_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st1b_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st1b_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st1b_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st1b_w50_kind_tbl[];
extern uint8 st1b_exit_lock_ids[];
extern uint8 st1b_exit_lock_tbl[][8];
extern uint8 st1b_room0_script_4_list[];
extern STAGE_OBJ_FUNC st1b_em0a_00_pose_tbl[];
extern STAGE_OBJ_FUNC st1b_em11_00_pose_tbl[];
extern STAGE_OBJ_FUNC st1b_em25_00_pose_tbl[];
extern STAGE_ACTOR_FUNC st1b_em39_01_tbl[];
extern STCOM_FIXED_VECTOR st1b_stcom04_cam_target;
extern STAGE_MOUTH *st1b_w5a4_05_eyes[];
extern sint16 st1b_w5a4_05_eyes_timer[];
extern STAGE_MOUTH *st1b_w5a4_05_mouth[];
extern sint16 st1b_w5a4_05_mouth_timer[];
extern STAGE_LIP_CUES st1b_w5a4_05_lip_cues;
extern STAGE_MOUTH *st1b_w5a4_05_eyes_tbl[];
extern STAGE_MOUTH *st1b_w5a4_05_mouth_tbl[];
extern STAGE_FUNC st1b_w5a4_05_pose_tbl[];
extern STAGE_OBJ_FUNC st1b_w5a4_06_01_idle_tbl[];
extern STAGE_MOUTH *st1b_w5a4_06_00_eyes[];
extern sint16 st1b_w5a4_06_00_eyes_timer[];
extern STAGE_MOUTH *st1b_w5a4_06_00_mouth[];
extern sint16 st1b_w5a4_06_00_mouth_timer[];
// The lip-sync script pointers also read and written as scalars (the same symbols).
extern STAGE_MOUTH *st1b_w5a4_05_eyes_S __asm__("st1b_w5a4_05_eyes");
extern STAGE_MOUTH *st1b_w5a4_05_mouth_S __asm__("st1b_w5a4_05_mouth");
extern STAGE_MOUTH *st1b_w5a4_06_00_eyes_S __asm__("st1b_w5a4_06_00_eyes");
extern STAGE_MOUTH *st1b_w5a4_06_00_mouth_S __asm__("st1b_w5a4_06_00_mouth");
extern STAGE_LIP_CUES st1b_w5a4_06_00_lip_cues;
extern STAGE_MOUTH *st1b_w5a4_06_00_eyes_tbl[];
extern STAGE_MOUTH *st1b_w5a4_06_00_mouth_tbl[];
extern STAGE_FUNC st1b_w5a4_06_00_pose_tbl[];
extern uint8 st1b_room_list_ee8[];
extern uint8 st1b_room_list_f3c[];
extern uint8 st1b_room_list_f88[];
extern uint8 st1b_room_list_fd4[];
extern uint8 st1b_room_list_1020[];
extern uint8 st1b_room_list_106c[];
extern uint8 st1b_room_list_10b8[];
extern uint8 st1b_room_list_116c[];
extern uint8 st1b_room_list_11b8[];
extern uint8 st1b_room_list_1204[];
extern uint8 st1b_event_camera[];
extern STAGE_SCRIPT_ENTRY st1b_event_slot_tbl[];
extern STAGE_ROOM_FUNC st1b_event_script[];
extern uint8 st1b_w5a4_06_01_wait_tbl[];
extern uint8 st1b_room2_script_4_list;
extern uint8 st1b_room6_script_list;
extern STAGE_OBJ_FUNC st1b_w5a4_06_01_tbl[];
extern ST1B_TALKER_FUNC st1b_w5a4_06_01_talk_tbl[];
extern void *st1b_room_layer_tbl[];
extern void *st1b_room_spawn_tbl[];
extern void *st1b_room_exit_tbl[];
extern uint8 st1b_room_fog_tbl[][0x28];
extern uint8 st1b_room_shade_tbl[][8];
extern sint32 st1b_room_shade_idx[];
extern STAGE_ROOM_FUNC *st1b_room_script_tbl[];
extern uint8 st1b_room1_script_4_list[];
extern STAGE_ROOM_FUNC st1b_first_script_tbl[];
extern STAGE_SCRIPT_ENTRY st1b_level_slots[];
extern uint8 st1b_room7_slots_0[];
extern uint8 st1b_room7_slots_1[];
extern uint8 st1b_level_slot_counts[];
extern uint8 st1b_level_slot_counts_room8[];
extern uint8 st1b_event_49_camera[];
extern STAGE_SCRIPT_ENTRY st1b_event_49_slots[];
extern uint8 st1b_event_49_script[];
extern ST1B_BASE_FUNC st1b_em0a_08_tbl[];
extern uint8 D_8010E724[][0x20];
extern uint8 D_8010E764[];
extern ST1B_VIEW_FUNC st1b_em14_00_pose_tbl[];
extern STAGE_SLOT_FUNC st1b_em25_05_tbl[];
extern uint8 st1b_em39_01_box[];
extern STAGE_MOUTH_CUE st1b_w5a4_05_eyes_cues_48[];
extern STAGE_MOUTH_CUE st1b_w5a4_05_mouth_cues_48[];
extern STAGE_MOUTH_CUE st1b_w5a4_05_eyes_cues[];
extern STAGE_MOUTH_CUE st1b_w5a4_05_mouth_cues[];
extern uint8 st1b_w5a4_06_01_box[];
extern ST1B_TALKER_FUNC st1b_w5a4_06_01_action_tbl[];
extern STAGE_MOUTH_CUE st1b_w5a4_06_00_eyes_cues_48[];
extern STAGE_MOUTH_CUE st1b_w5a4_06_00_mouth_cues_48[];
extern STAGE_MOUTH_CUE st1b_w5a4_06_00_eyes_cues[];
extern STAGE_MOUTH_CUE st1b_w5a4_06_00_mouth_cues[];
extern sint32 st1b_eve1c_flag_tbl[];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern void *D_80164008[];

void st1b_event_56_run(STAGE_ROOM *wp);
void st1b_slot_tbl_set(void);
void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);
void st1b_room_reset(void);
void Sce_slot_open_list(uint8 *);
void st1b_room0_script_4(STAGE_ROOM *wp);
void st1b_em0a_08_close(STAGE_OBJ *wp);
void st1b_em0a_00_main(STAGE_OBJ *wp);
void st1b_em0a_00_init(STAGE_WORK *wp);
void st1b_em11_00_main(STAGE_OBJ *wp);
void st1b_em11_00_init(STAGE_WORK *wp);
void st1b_actor_anim_15_6284(STAGE_OBJ *wp);
void st1b_actor_anim_16_62d0(STAGE_OBJ *wp);
void st1b_em14_00_init(STAGE_OBJ *wp);
void st1b_em14_00_main(ST1B_VIEW *wp);
void st1b_em25_05_close(STAGE_OBJ *wp);
void st1b_actor_anim_15_6afc(STAGE_OBJ *wp);
void st1b_actor_anim_16_6b48(STAGE_OBJ *wp);
void st1b_em25_00_main(STAGE_OBJ *wp);
void st1b_em25_00_init(STAGE_OBJ *wp);
void st1b_em39_01_move(STAGE_ACTOR *wp);
sint32 st1b_stcom04_talk_check(ST1B_ACTOR *wp);
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
void st1b_w5a4_05_lips_part0_show(STAGE_WORK *wp);
void st1b_w5a4_05_lips_part1_show(STAGE_WORK *wp);
void st1b_w5a4_05_lips_update(STAGE_OBJ *wp);
void st1b_w5a4_05_lips_cue(STAGE_OBJ *wp);
void st1b_actor_anim_13(STAGE_OBJ *wp);
void st1b_w5a4_05_main(STAGE_WORK *wp);
void st1b_w5a4_05_init(STAGE_OBJ *wp);
void st1b_w5a4_06_01_close(STAGE_OBJ *wp);
void st1b_w5a4_06_01_idle(STAGE_OBJ *wp);
void st1b_w5a4_06_00_lips_part0_show(STAGE_WORK *wp);
void st1b_w5a4_06_00_lips_part1_show(STAGE_WORK *wp);
void st1b_w5a4_06_00_lips_update(STAGE_OBJ *wp);
void st1b_w5a4_06_00_lips_cue(STAGE_OBJ *wp);
void st1b_w5a4_06_00_main(STAGE_WORK *wp);
void st1b_w5a4_06_00_init(STAGE_OBJ *wp);
void st1b_room_list_open_ee8(STAGE_ROOM *wp);
void st1b_room_list_open_f3c(STAGE_ROOM *wp);
void st1b_room_list_open_f88(STAGE_ROOM *wp);
void st1b_room_list_open_fd4(STAGE_ROOM *wp);
void st1b_room_list_open_1020(STAGE_ROOM *wp);
void st1b_room_list_open_106c(STAGE_ROOM *wp);
void st1b_room_list_open_10b8(STAGE_ROOM *wp);
void st1b_room5_script_9(STAGE_ROOM *wp);
void st1b_room_list_open_1120(STAGE_ROOM *wp);
void st1b_room_list_open_116c(STAGE_ROOM *wp);
void st1b_room_list_open_11b8(STAGE_ROOM *wp);
void st1b_room_list_open_1204(STAGE_ROOM *wp);
sint32 st1b_room3_first_script(void);
void st1b_event_init(STAGE_ROOM_WORK *wp);
void st1b_w5a4_06_01_idle_1(STAGE_OBJ *wp);
void st1b_event_49_script_step_4(STAGE_ROOM *wp);
void st1b_event_script_step_1(STAGE_ROOM *wp);
void st1b_event_script_step_4(STAGE_ROOM *wp);
void st1b_event_script_step_9(STAGE_ROOM *wp);
void st1b_event_script_step_3(STAGE_ROOM *wp);
void st1b_event_56_step_2(STAGE_ROOM *wp);
void st1b_event_49_script_step_3(STAGE_ROOM *wp);
void st1b_actor_anim_1d(STAGE_OBJ *wp);
void st1b_actor_anim_1b(STAGE_OBJ *wp);
void st1b_w5a4_06_01_idle_0(STAGE_OBJ *wp);
sint32 st1b_room1_first_script(STAGE_ROOM_WORK *wp);
sint32 st1b_room2_first_script(STAGE_ROOM_WORK *wp);
void st1b_event_script_step_5(STAGE_ROOM *wp);
void st1b_w5a4_06_00_pose_1(STAGE_OBJ *wp);
void st1b_room6_script_4(STAGE_ROOM_WORK *wp);
void st1b_level_slots_open(void);
sint32 st1b_room8_first_script(STAGE_ROOM_WORK *wp);
void st1b_room2_script_4(STAGE_ROOM_WORK *wp);
void st1b_event_script_step_7(STAGE_ROOM *wp);
void st1b_room6_script(STAGE_ROOM_WORK *wp);
void st1b_em11_00_pose_1(STAGE_OBJ *wp);
void st1b_event_script_step_0(STAGE_ROOM *wp);
void st1b_em0a_08_init(STAGE_OBJ *wp, uint16 *arg1);
void st1b_event_script_step_6(STAGE_ROOM *wp);
void st1b_w5a4_06_01_move(STAGE_OBJ *wp);
void st1b_em0a_00_pose_1(STAGE_OBJ *wp);
void st1b_event_49_script_step_2(STAGE_ROOM *wp);
void st1b_event_49_script_step_0(STAGE_ROOM *wp);
void st1b_event_script_step_2(STAGE_ROOM *wp);
void st1b_event_script_step_10(STAGE_ROOM *wp);
void st1b_event_49_script_step_1(STAGE_ROOM *wp);
void st1b_em39_01_init(ST1B_VIEW *wp);
void st1b_w5a4_06_01_init(ST1B_VIEW *wp);
void Sce_slot_open_keep(uint8 *);
sint32 st1b_room0_first_script(STAGE_ROOM_WORK *wp);
void st1b_em25_05_move(ST1B_VIEW *wp);

// ROCK_NEO.EXE's camera work (scene.h): its position (16.16) and the value at +0x30.

extern ST1B_ENTRY Room_entry;

#endif
