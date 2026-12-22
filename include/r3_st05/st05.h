#ifndef ST05_H
#define ST05_H

#include "common.h"
#include "stage_common/stage.h"

// A falling speed that grows by half a unit every five frames (st05_em07_07_rise), and a
// scratchpad value that eases in and out (st05_em07_07_tilt, st05_em07_07_untilt).
typedef struct
{
    sint16 count_0;      // 0
    uint8 reserved2[2];  // 2
    STAGE_FIXED speed_4; // 4: 16.16
    sint16 tilt_8;       // 8
    sint16 step_A;       // A
    uint16 count_C;      // C
    uint8 reservedE[2];  // E
} ST05_FALL;

// A hit record of r3_st05's large actor (ST05_OBJ +0x450): Set_Atari's result first.
typedef struct
{
    sint32 hit_0;       // 0
    sint32 value_4;     // 4
    uint8 reserved8[8]; // 8
} ST05_HIT;

// A talking object's state at +0x500 (st05_w5a4_09_06_init's family): flags (bit 2: the mouth
// moves), the script's frame count, and the eye and mouth shapes with the last ones drawn.
typedef struct
{
    uint16 flags_0;       // 00
    uint16 prev_2;        // 02: flags_0 last frame
    sint16 timer_4;       // 04
    sint16 value_6;       // 06
    sint16 value_8;       // 08
    sint16 count_A;       // 0A: the mouth table's step
    sint16 eyes_C;        // 0C
    sint16 eyes_prev_E;   // 0E
    sint16 mouth_10;      // 10
    sint16 mouth_prev_12; // 12
    uint16 random_14;     // 14
} ST05_TALK;

// A view of STAGE_OBJ with the fields r3_st05's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    sint16 value_6;  // 06
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    uint16 acc_z_50;                        // 50
    sint16 value_52;                        // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[0x6];                  // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    sint32 box_78;                          // 78
    sint16 value_7C;                        // 7C
    uint8 reserved7E[0x2];                  // 7E
    sint32 dist_80;                         // 80
    uint8 reserved84[0x4];                  // 84
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98
    uint8 reserved9C[8];                    // 9C
    uint8 frame_A4;                         // A4: the animation frame
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    sint16 value_AE;                        // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    sint32 value_B4;                        // B4
    union
    {
        sint8 *flag;               // a flag byte to wait on (st05_shl22_end_4)
        STAGE_OBJ *part;           // a linked part (st05_shl22_end_2)
        STCOM_EFFECT *fx;          // the effect it spawned (st05_shl22_end_3)
    } u_B8;                        // B8
    sint32 hit_BC;                 // BC
    sint32 value_C0;               // C0
    STCOM_SVECTOR view_pos_C4;     // C4
    sint32 value_CC;               // CC
    uint8 reservedD0[0x2B];        // D0
    uint8 value_FB;                // FB
    uint8 reservedFC[0x4];         // FC
    STAGE_PART part_100[12];       // 100
    uint8 reserved130[0x18];       // 130
    sint8 value_148[4];            // 148
    uint8 reserved14C[0xC];        // 14C
    STCOM_SVECTOR_W scale;         // 158
    uint8 reserved160[0x8];        // 160
    uint8 value_168;               // 168
    uint8 value_169;               // 169
    uint8 reserved16A[0x16];       // 16A
    STCOM_SVECTOR joint_180[0x18]; // 180: pad is the joint's color
    uint8 reserved240[6];          // 240
    uint8 reserved246[0x2];        // 246
    STAGE_MATRIX matrix_248;       // 248
    uint8 reserved268[0x20];       // 268
    STAGE_MATRIX matrix_288;       // 288
    uint8 reserved2A8[0x60];       // 2A8
    uint16 value_308;              // 308
    uint16 value_30A;              // 30A
    sint16 value_30C;              // 30C
    uint8 reserved30E[0x2];        // 30E
    sint16 value_310;              // 310
    uint8 reserved312[0xA];        // 312
    sint32 value_31C;              // 31C
    uint8 reserved320[0x8];        // 320
    uint16 value_328;              // 328
    sint16 value_32A;              // 32A
    uint16 value_32C;              // 32C
    sint16 value_32E;              // 32E
    sint16 value_330;              // 330
    uint8 reserved332[0xA];        // 332
    sint32 value_33C;              // 33C
    sint32 value_340;              // 340
    sint32 value_344;              // 344
    ST05_FALL fall_348;            // 348
    uint16 value_358;              // 358
    uint8 reserved35A[0x2];        // 35A
    sint32 value_35C;              // 35C
    sint32 value_360;              // 360
    sint32 value_364;              // 364
    uint16 value_368;              // 368
    uint16 value_36A;              // 36A
    sint32 value_36C;              // 36C
    uint8 reserved370[0x2];        // 370
    uint16 value_372;              // 372
    uint8 reserved374[0x4];        // 374
    sint32 value_378;              // 378
    sint32 value_37C;              // 37C
    STAGE_OBJ *value_380;          // 380
    uint8 reserved384[0xBC];       // 384
    uint16 value_440;              // 440
    uint16 value_442;              // 442
    sint16 value_444;              // 444
    uint8 reserved446[0x2];        // 446
    sint16 value_448;              // 448
    sint16 value_44A;              // 44A
    uint8 reserved44C[0x94];       // 44C
    STAGE_FACE face;               // 4E0
    uint8 reserved4F4[0xC];        // 4F4
    ST05_TALK talk_500;            // 500
} ST05_OBJ;

typedef void (*ST05_OBJ_FUNC)(ST05_OBJ *wp);

// A view of STAGE_10C with the fields r3_st05's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    sint16 value_4;                    // 04
    sint16 value_6;                    // 06
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    sint32 value_C;                    // 0C
    sint32 value_10;                   // 10
    STCOM_SVECTOR position;            // 14
    STAGE_FIXED_VECTOR position_fixed; // 1C
    sint32 value_2C;                   // 2C
    sint32 value_30;                   // 30
    sint32 value_34;                   // 34
    sint32 value_38;                   // 38
    sint32 value_3C;                   // 3C
    sint32 value_40;                   // 40
    sint32 vel_xy_44;                  // 44
    sint32 vel_z_48;                   // 48
    sint32 acc_xy_4C;                  // 4C
    uint16 acc_z_50;                   // 50
    sint16 value_52;                   // 52
    uint8 reserved54[0x2];             // 54
    sint16 value_56;                   // 56
    sint32 value_58;                   // 58
    sint16 value_5C;                   // 5C
    sint16 value_5E;                   // 5E
    sint16 value_60;                   // 60
    uint8 reserved62[0x2];             // 62
    sint32 value_64;                   // 64
    uint8 reserved68[0x6];             // 68
    sint16 value_6E;                   // 6E
    sint32 value_70;                   // 70
    sint32 air_word_74;                // 74
    sint32 box_78;                     // 78
    sint16 value_7C;                   // 7C
    uint8 reserved7E[0x2];             // 7E
    sint32 dist_80;                    // 80
    uint8 reserved84[0x4];             // 84
    sint32 value_88;                   // 88
    STAGE_MATRIX matrix_8C;            // 8C
    STCOM_SVECTOR position_AC;         // AC
    sint32 color_B4;                   // B4
    sint32 value_B8;                   // B8
    sint32 value_BC;                   // BC
    sint32 value_C0;                   // C0
    sint32 value_C4;                   // C4
    sint32 value_C8;                   // C8
    sint32 x_CC;                       // CC
    sint32 y_D0;                       // D0
    sint32 z_D4;                       // D4
    uint8 reservedD8[0x4];             // D8
    sint16 radius_DC;                  // DC
    sint16 angle_DE;                   // DE
    sint16 speed_E0;                   // E0
    uint8 reservedE2[0x19];            // E2
    uint8 value_FB;                    // FB
    uint8 reservedFC[0x7];             // FC
    uint8 value_103;                   // 103
    uint8 reserved104[0x3];            // 104
    uint8 value_107;                   // 107
    uint8 value_108;                   // 108
    uint8 reserved109[0x2];            // 109
    uint8 value_10B;                   // 10B
} ST05_10C;

typedef void (*ST05_10C_FUNC)(ST05_10C *wp);

// A view of STAGE_FX with the fields r3_st05's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    uint8 flags_6;   // 06
    uint8 value_7;   // 07
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    sint8 value_C;   // 0C
    sint8 timer_D;   // 0D
    sint8 frame_E;   // 0E
    sint8 type_F;    // 0F
    sint32 value_10; // 10
    uint32 mode_14;  // 14
    uint32 color_18; // 18
    sint16 x_1C;     // 1C
    sint16 y_1E;     // 1E
    sint16 z_20;     // 20
    uint8 u_22;      // 22
    uint8 v_23;      // 23
    uint16 w_24;     // 24
    uint16 h_26;     // 26
    union
    {
        STAGE_FX *parent;  // the spawner
        STAGE_OBJ *object; // the object it follows
    } u_28;
    STAGE_FIXED x_2C;     // 2C
    STAGE_FIXED y_30;     // 30
    STAGE_FIXED z_34;     // 34
    STAGE_FIXED value_38; // 38
    STAGE_FIXED value_3C; // 3C
    sint32 value_40;      // 40
    sint32 value_44;      // 44
} ST05_FX;

typedef void (*ST05_FX_FUNC)(ST05_FX *wp);

// A draw block (at +0x88 of ST05_PROP): the model, its matrix and the position it is drawn at.
typedef struct
{
    void *data_0;          // 00
    STAGE_MATRIX matrix_4; // 04
    STCOM_SVECTOR pos_24;  // 24
} ST05_DRAW;

// A 0x10C-byte slot that keeps its rotation at +0x54 and its matrix at +0x8C
// (st05_shl1f_matrix_set): the props of r3_st05_24E28.c.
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
    sint8 value_C;                          // 0C: hits left (variant 0)
    uint8 value_D;                          // 0D
    sint8 value_E;                          // 0E: Obj_id_work's id
    sint8 value_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel_4C;                 // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 value_6E;                        // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    uint8 reserved7C[0xC];                  // 7C
    ST05_DRAW draw_88;                      // 88
    sint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    sint32 hit_BC;                          // BC
    uint8 reservedC0[0xC];                  // C0
    uint32 spin_CC;                         // CC: spin
    uint8 reservedD0[0x3C];                 // D0
} ST05_PROP;

typedef void (*ST05_PROP_FUNC)(ST05_PROP *wp);

void st05_bomber_hidden(uint8 *arg0);

void st05_pickup_action_1(uint8 *arg0);

void st05_pickup_action_5(uint8 *arg0);

void st05_shl22_action_0(STAGE_OBJ *wp);

void st05_shl1f_kind_1_0(STAGE_OBJ *wp);

void st05_em00_05_close(STAGE_OBJ *wp);

void st05_em00_06_close(STAGE_OBJ *wp);

void st05_em05_03_close(STAGE_OBJ *wp);

void st05_em05_03_action_0(STAGE_OBJ *wp);

void st05_em1a_action_0(STAGE_OBJ *wp);

void st05_em0c_06_close(STAGE_OBJ *wp);

void st05_em28_01_close(STAGE_OBJ *wp);

void st05_em28_01_action_0(STAGE_OBJ *wp);

void st05_plane_close(STAGE_OBJ *wp);

void st05_boss_close(STAGE_OBJ *wp);

void st05_w5a4_09_06_close(STAGE_OBJ *wp);

void st05_pickup_close(STAGE_OBJ *wp);

void st05_shl1f_kind_0_close(STAGE_OBJ *wp);

void st05_event_task_stop(uint8 index);

void st05_event_07_child_next(STAGE_ROOM *wp);

sint32 st05_room1_first_script(STAGE_ROOM *wp);

void st05_w50_0e_main(STAGE_OBJ *wp);

void Sce_script_next(void);
void st05_event_58_script_step_2(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st05_event_07_tbl[];
void st05_event_07_run(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st05_em00_05_tbl[];
void st05_em00_05_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_em24_02_tbl[];
void st05_em24_02_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_em05_03_tbl[];
void st05_em05_03_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_em28_01_tbl[];
void st05_em28_01_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl1f_kind_0_action_tbl[];
void st05_shl1f_kind_0_action(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl1f_kind_0_tbl[];
void st05_shl1f_kind_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl1f_kind_1_tbl[];
void st05_shl1f_kind_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl1f_kind_tbl[];
void st05_shl1f_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl22_end_tbl[];
void st05_shl22_end_run(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl22_demo_tbl[];
void st05_shl22_demo_run(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_eve_kind_0_tbl[];
void st05_eve_kind_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_w50_0e_tbl[];
void st05_w50_0e_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_w50_0f_tbl[];
void st05_w50_0f_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_w50_23_tbl[];
void st05_w50_23_move(STAGE_OBJ *wp);

// The obstacle course (st05_w50_32_move), in a 0x50-byte slot: the course picked at the menu, the
// gate passed so far, the player's position last frame and the frame count.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 index_1;          // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 reserved04[4];    // 04
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 gate_C;           // 0C: the next gate to pass
    sint8 stop_timer_D;     // 0D: frames the clock stays stopped (st05_shl1f_kind_0_main)
    sint8 menu_no_E;        // 0E: the menu to show: 0, or the last course + 1
    sint8 course_no_F;      // 0F: the course (st05_w50_32_course_tbl)
    uint8 reserved10[4];    // 10
    STCOM_SVECTOR pos_14;   // 14: the player's position last frame
    uint8 reserved1C[0x2C]; // 1C
    sint32 time_48;         // 48: frames run
    sint32 value_4C;        // 4C
} ST05_RACE;

typedef void (*ST05_RACE_FUNC)(ST05_RACE *wp);

extern ST05_RACE_FUNC st05_w50_32_main_2_tbl[];
void st05_w50_32_main_2(ST05_RACE *wp);

void st05_room_objs_open_7(STAGE_ROOM *wp);

void st05_room_objs_open_b_7198(STAGE_ROOM *wp);

void st05_room_objs_open_b_7258(STAGE_ROOM *wp);

void st05_room_objs_open_c(STAGE_ROOM *wp);

void st05_room_objs_open_10(STAGE_ROOM *wp);

void st05_room_objs_open_e(STAGE_ROOM *wp);

void st05_room_objs_open_1a_76a4(STAGE_ROOM *wp);

void st05_room_objs_open_1a_77d8(STAGE_ROOM *wp);

void st05_room_objs_open_12(STAGE_ROOM *wp);

void st05_room_objs_open_1b(STAGE_ROOM *wp);

void st05_room_objs_open_14(STAGE_ROOM *wp);

void st05_em2a_scene_5(STAGE_OBJ *wp);

void st05_room_objs_open_7_and_18(STAGE_ROOM *wp);

void st05_room_objs_open_c_and_19(STAGE_ROOM *wp);

void st05_room_objs_open_e_and_19(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st05_em2a_scene_tbl[];
void st05_em2a_scene(STAGE_OBJ *wp);

void st05_w5a4_09_05_state_4(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st05_w50_1e_tbl[];
void st05_w50_1e_move(STAGE_OBJ *wp);

void st05_w50_32_main_2_next(ST05_RACE *wp);

extern ST05_OBJ_FUNC st05_w5a4_09_06_tbl[];
extern ST05_OBJ_FUNC st05_w5a4_09_06_action_tbl[];
void st05_w5a4_09_06_mouth_update(ST05_OBJ *wp);
void st05_w5a4_09_06_main(ST05_OBJ *wp);

extern STAGE_OBJ_FUNC st05_shl2e_tbl[];
void st05_shl2e_move(STAGE_OBJ *wp);

void st05_event_05_script_1_step_0(STAGE_ROOM *wp);

void st05_em00_05_action_3(ST05_OBJ *wp);

void st05_pickup_collect(STAGE_OBJ *wp);

extern ST05_RACE_FUNC st05_w50_32_main_tbl[];
void Moji_time_set(sint32);
void st05_w50_32_main(ST05_RACE *wp);

void st05_em2a_state_9(STAGE_OBJ *wp);

void st05_event_58_script_step_4(STAGE_ROOM *wp);

void st05_event_06_script_1_step_22(STAGE_ROOM *wp);

void st05_event_58_script_step_0(STAGE_ROOM *wp);

void st05_em2a_scene_3(STAGE_OBJ *wp);

void st05_event_58_script_step_3(STAGE_ROOM *wp);

void st05_entry_set(uint8 arg0);

void st05_event_05_script_0_step_0(STAGE_ROOM *wp);

void st05_shl22_end_1(STAGE_OBJ *wp);

void st05_w50_32_main_2_0(ST05_RACE *wp);

void st05_w50_32_main_2_1(ST05_RACE *wp);

// The face cells of event 05 in (eyes, mouth) pairs: the eyes every second byte from
// st05_event_05_eyes, the mouth from st05_event_05_mouth (pairs 1 and 5 have their own
// symbols too).
extern sint8 st05_event_05_eyes[];
extern sint8 st05_event_05_mouth[];
void st05_event_05_script_0_step_2(STAGE_ROOM *wp);

extern STAGE_SLOT_FUNC *st05_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st05_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st05_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st05_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st05_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st05_w50_kind_tbl[];

// Used by functions still in assembly (types from their accesses).
extern uint8 Message_event_mes;
extern sint32 Room_work_1;
extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots
extern sint16 Sin_tbl[];
extern STAGE_50 Work_50_tbl[];
extern uint32 Work_50_used;
extern uint16 Pl_demo_pad[];
extern sint16 Pl_demo_pressed;
extern uint8 D_80100384[];
extern sint32 st05_room_shade_idx[];
extern sint8 st05_event_05_eyes_1;
extern sint8 st05_event_05_mouth_1;
extern sint8 st05_event_05_eyes_5;
extern sint8 st05_event_05_mouth_5;
extern sint16 st05_event_05_mouth_script[];
extern uint8 st05_event_05_camera_0[];
extern uint8 st05_event_05_camera_1[];
extern STAGE_ROOM2_FUNC st05_event_05_script_0[];
extern STAGE_ROOM2_FUNC st05_event_05_script_1[];
extern uint8 st05_event_06_slots_0[];
extern STAGE_SCRIPT_ENTRY st05_event_06_slots_1[];
extern uint8 st05_event_06_camera_0[];
extern uint8 st05_event_06_camera_1[];
extern uint8 st05_event_06_camera_2[];
extern STAGE_ROOM2_FUNC st05_event_06_script_0[];
extern STAGE_ROOM2_FUNC st05_event_06_script_1[];
extern sint16 st05_event_06_shake_tbl[];
extern uint8 st05_event_07_child_slots[];
extern uint8 st05_event_07_slots_0[];
extern uint8 st05_event_07_slots_1[];
extern uint8 st05_event_07_camera_0[];
extern STAGE_ROOM2_FUNC st05_event_07_script_0[];
extern uint8 st05_event_07_camera_1[];
extern STAGE_ROOM2_FUNC st05_event_07_script_1[];
extern STAGE_ROOM_FUNC st05_event_0e_script_0[]; // [0] is also read as a byte (0xFF: no script)
extern uint8 st05_event_0e_camera_0[];
extern STAGE_ROOM_FUNC st05_event_0e_script_1[]; // [0] is also read as a byte (0xFF: no script)
extern uint8 st05_event_0e_camera_1[];
extern uint8 st05_event_58_slots[];
extern uint8 st05_event_58_camera[];
extern uint8 st05_room0_cell_pos[];
extern STAGE_SCRIPT_ENTRY st05_room0_slots_0[];
extern uint8 st05_exit_lock_ids[];
extern uint8 st05_exit_lock_tbl[][8];
extern uint8 st05_room0_exit_locks[];
extern uint8 st05_room1_exit_locks_0[];
extern uint8 st05_room1_exit_locks_1[];
extern STCOM_SVECTOR st05_room1_cell_pos; // st05_room1_script_0's map cell
extern uint8 st05_bomber_stay_odds_tbl[];
extern uint8 st05_bomber_walk_odds_tbl[];
extern uint8 st05_em00_05_box[];
// Where each variant of st05_em00_05_action_2's actor walks to (x, z) and its turn speed (pad).
extern STCOM_SVECTOR st05_em00_05_target_tbl[];
extern uint8 st05_em00_06_spark_time[];
// Joints that spark, by the step in st05_em00_06_spark_time (st05_em00_06_action_3).
extern uint8 st05_em00_06_spark_joints[][4];
extern uint8 st05_em00_06_damage_joints[];
extern uint8 st05_em1a_box[];
extern sint32 st05_em1a_action_6_range_tbl[];
extern uint8 st05_em1a_action_3_timer_tbl[];
extern uint8 st05_em1a_action_6_timer_tbl[];
extern uint8 em1c_adjust_size[];
extern sint16 spd_tbl[];
extern uint16 dir_tbl[];
// em1c_move_init's tbl: start node, direction and previous node, per mixer (Capcom's tcrf).
extern uint8 em1c_init_tbl[3][3];
extern uint8 touch_tbl[3][2]; // the pairs of walkers that can meet
extern uint8 em1c_stop_tbl[];
extern uint8 em1c_gauge_y_tbl[];
extern sint32 em1c_gauge_color_tbl[];
extern uint8 st05_em24_02_box[];
extern uint8 st05_em26_03_box[];
extern uint8 st05_em28_01_box[];
// points st05_em28_01_action_2 and st05_em28_01_action_3 turn to
extern STCOM_SVECTOR st05_em28_01_target_tbl[];
extern sint16 D_80131864;
extern sint32 D_80131898;
extern sint32 D_801318A0;
extern uint16 st05_em2a_bounce_speed_tbl[];
extern uint8 st05_em2a_box[];
extern uint8 st05_em2a_box2[];
extern STCOM_SVECTOR st05_plane_start_tbl[]; // the planes' start points (pad: heading), by index_C
extern sint16 st05_plane_box[];                  // the plane's box (its box_78; Scr_height_calc)
extern sint16 st05_plane_bank_roll_tbl[];    // 36 roll angles
extern uint8 st05_boss_box[];
extern sint8 st05_boss_zone_tbl[][4]; // the boss's areas: x0, z0, x1, z1 in units of 0x200
extern sint8 D_801319D5[];
extern sint8 D_801319D6[];
extern sint8 D_801319D7[];
extern STCOM_SVECTOR st05_boss_spot_tbl[]; // the boss's four spots (ST05_BOSS_CTL target_C0)
extern uint8 D_80131A17[];
extern sint16 D_80131A18[];
extern uint16 D_80131A1A[];
extern uint8 D_80131A1B[];
extern sint16 D_80131A20;
extern uint8 st05_boss_attack_tbl[][4]; // the boss's next attack: by distance, then at random
extern uint8 st05_boss_die_joint_tbl[]; // the joints that blow up as it dies
// The holder's animation steps (st05_w5a4_09_05_init): anim, frames, anim, frames, ... from
// D_80131A70, read from the first frame count: step i's frames at [i * 2], its animation at
// [i * 2 - 1].
extern sint32 st05_w5a4_09_05_anim_tbl[];
// Their own labels for st05_w5a4_09_05_anim_tbl[5] and [19]: the animations of steps 3 and 10.
extern sint32 st05_w5a4_09_05_anim_3;
extern sint32 st05_w5a4_09_05_anim_10;
extern sint8 st05_w5a4_09_05_face_cell_tbl[];
extern sint8 st05_w5a4_09_05_face_cell_tbl_1[];
extern uint8 st05_w5a4_09_05_box[];
extern sint16 *st05_w5a4_09_06_mouth_script_tbl;
// The five mouth scripts st05_w5a4_09_06_mouth_script_tbl..D_80131B94 read as one table
// (st05_w5a4_09_06_action_0):
// an array element may alias the talk-block stores, so GCC 2.7 keeps the loads in source order.
#ifdef PORT
// native: overlay data keeps the retail layout
#define st05_w5a4_09_06_mouth_script_tbl_T (&st05_w5a4_09_06_mouth_script_tbl)
#else
extern sint16 *st05_w5a4_09_06_mouth_script_tbl_T[] __asm__("st05_w5a4_09_06_mouth_script_tbl");
#endif
extern sint16 *D_80131B88;
extern sint16 *D_80131B8C;
extern sint16 *D_80131B90;
extern sint16 *D_80131B94;
extern uint8 st05_w5a4_09_07_anim_tbl[];
extern uint8 st05_w48_0b_open_20268_dx_tbl[];
extern uint8 st05_w48_0b_open_20268_dz_tbl[];
extern uint8 st05_w48_0b_open_20348_dx_tbl[];
extern uint8 st05_w48_0b_open_20348_dy_tbl[];
extern uint8 st05_w48_0b_open_20348_dz_tbl[];
extern uint8 st05_pickup_box[];
extern uint8 st05_shl22_point_tbl[][2]; // points (x, z) in 256-unit steps
extern uint8 D_801322CD[];
extern uint8 st05_shl22_route_tbl[][4]; // [0]: a point of st05_shl22_point_tbl
// Where each variant of st05_shl22_init's prop starts.
extern STCOM_SVECTOR st05_shl22_start_pos_tbl[];
extern STAGE_SCRIPT_ENTRY st05_room0_slots_1[];
extern STAGE_SCRIPT_ENTRY st05_shl22_slots[];
extern uint16 st05_shl22_turn_tbl[];
extern uint8 st05_shl22_msg_tbl_0[];
extern uint8 st05_shl22_msg_tbl_1[];
extern uint8 st05_shl02_box[];
extern uint8 st05_w50_1e_model[];
extern STAGE_SCRIPT_ENTRY st05_room0_slots_2[];
extern STAGE_SCRIPT_ENTRY st05_room0_slots_3[]; // by STAGE_FRAME & 3
extern STAGE_SCRIPT_ENTRY st05_room0_slots_4[]; // by (STAGE_FRAME & 0x30) >> 4
extern STCOM_SVECTOR st05_w50_1e_cell_pos_tbl[];    // by value_E (st05_w50_1e_close)
// Camera angles by variant and value_E (st05_w50_1e_close).
extern STCOM_SVECTOR st05_w50_1e_cam_rot_tbl[][4];
extern uint8 st05_w50_23_model[];
extern uint8 st05_w50_32_msg_tbl[];
extern uint8 st05_w50_32_choice_tbl[];
// The shop counters' time limits by kind: st05_w50_32_prize_tbl's 0x34-byte records seen from
// 0xC bytes earlier.
typedef struct
{
    uint32 limit_0[3];      // 00: by kind
    uint8 reserved0C[0x28]; // 0C
} ST05_LIMIT;

extern ST05_LIMIT st05_w50_32_limit_tbl[];
extern STAGE_PL_VIEW *st05_event_05_pl;
extern sint16 st05_event_06_pl_vy;
extern sint16 st05_event_06_pl_talk_count;
extern uint8 st05_event_06_pl_talk;
extern uint16 st05_event_06_pl_eyes;
extern uint16 st05_event_06_pl_mouth;
extern uint8 st05_event_06_dark_on;
extern uint8 st05_event_06_dark_r_0;
extern uint8 st05_event_06_dark_g_0;
extern uint8 st05_event_06_dark_b_0;
extern uint8 D_80137DC7;
extern sint16 D_80137DC8;
extern sint16 D_80137DCA;
extern sint16 D_80137DCC;
extern sint16 D_80137DCE;
extern uint8 st05_event_06_dark_r_1;
extern uint8 st05_event_06_dark_g_1;
extern uint8 st05_event_06_dark_b_1;
extern uint8 D_80137DD7;
extern sint16 D_80137DD8;
extern sint16 D_80137DDA;
extern sint16 D_80137DDC;
extern sint16 D_80137DDE;
extern uint8 st05_event_06_shake_on;
// Fields of st05_pl_face (STAGE_FACE16) that st05_pl_face_update reaches as their own symbols.
extern sint16 st05_pl_face_prev_2;
extern sint16 st05_pl_face_index_4;
extern sint16 D_80137E06;
extern sint16 D_80137E08;
extern sint16 D_80137E0A;
extern sint16 *st05_pl_face_eyes_C;
extern sint32 D_80137E10;
extern uint8 D_80137E78;
extern STCOM_MATRIX st05_em1a_base_mat;
extern STCOM_MATRIX st05_em1a_base_inv_mat;
extern STCOM_MATRIX st05_em1a_joint_mat;
extern STCOM_MATRIX st05_em1a_world_mat;
extern STCOM_MATRIX st05_em1a_local_mat;
extern STCOM_SVECTOR
    st05_em1a_target[]; // one vector; an array keeps its address in a register (st05_em1a_action_1)
extern STCOM_FIXED_VECTOR st05_em1a_origin;
extern STCOM_FIXED_VECTOR st05_em24_02_origin;
extern sint32 D_80137F6C;
extern sint32 D_80137F70;
extern sint32 st05_w5a4_09_06_eyes_script;
extern sint32 st05_w5a4_09_06_eyes_script_prev;
extern sint16 *st05_w5a4_09_06_mouth_script;
extern sint16 *st05_w5a4_09_06_mouth_script_prev;
extern sint32 st05_eve_kind_0_part_0;
extern sint32 st05_eve_kind_0_part_1;
// A scale vector whose y and z st05_w50_0f_init writes as their own symbols (st05_w50_0f_scale_y,
// st05_w50_0f_scale_z).
extern STCOM_FIXED_VECTOR st05_w50_0f_scale;
extern sint32 st05_w50_0f_scale_y;
extern sint32 st05_w50_0f_scale_z;
extern sint16 st05_w50_0f_angle;
extern uint8 st05_w50_32_rank;
extern sint32 st05_em1a_turn;
extern uint8 D_80138034;
extern sint32 D_8013803C;
extern sint32 D_80138040;
extern sint32 D_80138044;
extern sint32 D_80138048;
extern sint32 D_8013804C;
extern sint16 st05_w5a4_09_05_face;
extern uint8 D_80138084;
extern STAGE_OBJ *st05_event_05_actors[2]; // [1] is st05_em2a_obj (st05_em2a_init)
extern sint32 st05_em2a_push_x;
extern sint32 D_801380A8;
extern sint32 st05_em2a_push_z;
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern sint32 D_80164008[];

void st05_em1a_close(ST05_OBJ *wp);

extern ST05_OBJ_FUNC st05_em00_06_tbl[];
void st05_em00_06_move(ST05_OBJ *wp);

void st05_stcom37_talk(ST05_OBJ *wp);

extern STAGE_OBJ_FUNC st05_em00_03_tbl[];

void Close_WORK_50(void *wp);

void Ride_clear(void *wp);

extern STAGE_REC st05_event_task_tbl[];

void Work_stage_close(void *wp);

extern sint16 *st05_face_eyes_tbl[];
extern sint16 *st05_face_mouth_tbl[];

extern void *st05_event_task_func_tbl[];

extern STAGE_ROOM2_FUNC st05_event_58_script[];

void Sce_flag_off(sint32 flag);

extern STAGE_FACE16 st05_pl_face;
extern sint16 *st05_pl_eyes_tbl[];
extern sint16 *st05_pl_mouth_tbl[];
extern STAGE_FX Effect_work_tbl[];
sint32 Scr_cell_attr(void *arg);
void st05_obj_end(sint8 index);
uint8 st05_w50_32_open(void);

extern void *st05_room_layer_tbl[];
extern void *st05_room_spawn_tbl[];
extern void *st05_room_exit_tbl[];
extern uint8 st05_room_fog_tbl[][0x28];
extern uint8 st05_room_shade_tbl[][8];
extern STCOM_SVECTOR st05_room_swap_cells[];
uint32 Map_obj_model_swap(sint32 idx, uint32 key);
sint32 Scr_cell_get(STCOM_SVECTOR *pos);

void Sound_call(sint32 id, sint32 a1, sint32 a2);
void Close_WORK_5A4(void *wp);
sint32 Sound_seq_end_check(sint32 arg);
void stcom36_objs_open(sint8 room);
void st05_shl22_end_fx_open(STAGE_OBJ *wp, uint8 kind);
void st05_room_reset(void);

// A 0x20-byte control block of ST05_ACTOR (at +0x348 and +0x368).
typedef struct
{
    uint16 flags_0;         // 00
    uint16 random_2;        // 02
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
} ST05_ACTOR_CTL;

// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the blocks at +0x348
// and +0x368 named.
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
    sint8 timer_C;                          // 0C
    sint8 value_D;                          // 0D
    sint8 value_E;                          // 0E
    sint8 value_F;                          // 0F: a timer or flags
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel_4C;                 // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    sint16 spin_66;                         // 66
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    uint8 *box_78;                          // 78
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
    sint16 turn_B4;                         // B4
    uint8 reservedB6[0xE];                  // B6
    STCOM_SVECTOR view_pos_C4;              // C4
    uint8 reservedCC[0x44];                 // CC
    uint8 frame_110;                        // 110: the face frame
    uint8 reserved111[0x47];                // 111
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST05_ACTOR_CTL ctl;                     // 348
    ST05_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST05_ACTOR;

extern ST05_ACTOR *st05_em2a_obj; // the animal st05_em2a_init sets up (st05_event_05_actors[1])

typedef void (*ST05_ACTOR_FUNC)(ST05_ACTOR *wp);

// ST05_ACTOR_CTL as st05_em00_06_init's family uses it: the point it backs away from at +0x1C.
typedef struct
{
    uint16 flags_0;         // 00
    uint16 random_2;        // 02
    sint16 timer_4;         // 04
    sint16 value_6;         // 06
    sint16 value_8;         // 08
    sint16 timer_A;         // 0A: damage taken while guarding
    STCOM_SVECTOR target_C; // 0C
    uint32 hit_14;          // 14: damage in the low 24 bits, kind bits above
    uint16 value_18;        // 18
    uint16 value_1A;        // 1A
    STCOM_SVECTOR from_1C;  // 1C
    uint8 track_24[0x10];   // 24: Search_Player_Init's record
    sint16 sparks_34;       // 34: spark bursts so far (st05_em00_06_action_3)
} ST05_GUARD_CTL;

// A 0x3C0-byte slot of st05_em00_06_init's family: ST05_ACTOR's fields, its block at +0x348, then a
// tracking record at +0x36C.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[2];                    // 04
    uint8 flags_6;                          // 06: 0x80 keeps it when far away
    uint8 reserved07;                       // 07
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 timer_C;                          // 0C
    sint8 value_D;                          // 0D
    sint8 value_E;                          // 0E
    sint8 value_F;                          // 0F: a timer or flags
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel_4C;                 // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    sint16 spin_66;                         // 66
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    uint8 *box_78;                          // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80: distance to the player, squared
    uint8 reserved84[0x20];                 // 84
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
    sint16 turn_B4;                         // B4
    uint8 reservedB6[0xE];                  // B6
    STCOM_SVECTOR view_pos_C4;              // C4
    uint8 reservedCC[0x44];                 // CC
    uint8 frame_110;                        // 110: the face frame
    uint8 reserved111[0x47];                // 111
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180[0x18];          // 180: pad is the joint's color
    uint8 reserved240[0x108];               // 240
    ST05_GUARD_CTL ctl;                     // 348
    uint8 reserved37E[0x42];                // 37E
} ST05_GUARD;

typedef void (*ST05_GUARD_FUNC)(ST05_GUARD *wp);

extern uint8 st05_em00_06_box[];
void st05_em00_06_main(ST05_GUARD *wp);

extern ST05_ACTOR_FUNC st05_em26_03_variant_tbl[];
void st05_em26_03_move(ST05_ACTOR *wp);

void st05_shl02_main(STAGE_SHOT *wp);
void st05_shl02_atari_set(STAGE_SHOT *wp);
void st05_shl02_hit_effect_set(STAGE_SHOT *wp, sint32 arg);

sint32 SquareRoot0(sint32 v);
sint32 st05_calc_distance(STCOM_SVECTOR *a, STCOM_SVECTOR *b);

sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
extern STCOM_FIXED_VECTOR st05_stcom04_cam_target;
sint32 st05_stcom04_talk_check(ST05_ACTOR *wp);

extern uint32 stcom36_obj_bits;
extern STAGE_SPAWNED *stcom36_E2_0000[];

void st05_obj_end_5f2c(sint8 index);

void st05_room0_script_3(STAGE_ROOM *wp);
void st05_room0_script_7(STAGE_ROOM *wp);

void st05_room0_script_5(STAGE_ROOM *wp);

// A copy of the special-weapon shot from r3_shl02 (its SHL_WORK) at 0x80112874: an object slot
// with ROCK_NEO's generic layout up to 0x88, then a model's draw data.
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 type_3;    // 03: 0x40 set for a shot fired by another object
    uint8 reserved04[2];
    uint8 flags_6; // 06
    uint8 reserved07;
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 mode_a;    // 0A
    uint8 timer_b;   // 0B
    sint8 index_c;   // 0C
    sint8 bit_d;     // 0D
    uint8 reserved0e[6];
    STCOM_SVECTOR pos;           // 14
    STAGE_FIXED_VECTOR fpos;     // 1C
    STCOM_SVECTOR old_pos;       // 2C
    STAGE_FIXED_VECTOR old_fpos; // 34
    STCOM_SVECTOR vel;           // 44
    sint16 ax, ay, az;           // 4C
    uint8 reserved52[0x12];
    sint16 rot_y; // 64
    sint16 rot_x; // 66
    uint8 reserved68[0x10];
    sint16 *box_78; // 78
    sint16 hit_7c;  // 7C
    uint8 reserved7e[0xE];
    STCOM_MATRIX mtx_8c; // 8C
    STCOM_SVECTOR mpos;  // AC: the model's position
    uint32 color_b4;     // B4
    uint8 reservedb8[0xC];
    uint32 col_c4; // C4: hit accumulator (Set_Atari2)
    uint32 col_c8; // C8
} ST05_SHL;

// Player_work's signed bytes past STCOM_PL_WORK's fields.
#define ST05_PL_SBYTE(offset) (*((sint8 *)&Player_work + (offset)))

void Homing_target_clear(sint32 bit);
sint16 Camera_pitch_get(void);
sint32 Player_weapon_dist_calc(void *player, sint32 arg);
void st05_shl02_init(ST05_SHL *wp);

extern ST05_ACTOR_FUNC st05_em05_01_tbl[];

extern STAGE_ROOM_FUNC st05_event_0e_tbl[];

void st05_event_0c_run(STAGE_ROOM_WORK *wp);

// A node of the course the r3_st05 walker follows (em1c_change): its id, a position and the
// neighbouring node in each of four directions (-1: none).
typedef struct
{
    uint16 id_0;         // 0
    uint8 reserved2[2];  // 2
    sint16 x_4;          // 4: centre
    sint16 z_6;          // 6
    sint16 w_8;          // 8: extent
    sint16 d_A;          // A
    sint8 link_C[4];     // C
    uint8 reserved10[4]; // 10
} ST05_NODE;

extern ST05_NODE *em1c_move_tbl[]; // each variant's course
extern sint16 add_tbl[];

// A flag per direction (the walker's open ways); em1c_dirs_none holds all zeros.
typedef struct
{
    uint8 dir[4];
} ST05_DIRS;

extern const ST05_DIRS em1c_dirs_none;

// The walker's control block at +0x308 of its 0x3C0-byte slot.
typedef struct
{
    uint16 flags_0;          // 308
    uint16 random_2;         // 30A
    sint16 timer_4;          // 30C
    uint8 reserved06[2];     // 30E
    uint16 power_8;          // 310: or'ed into the hit attributes
    sint16 timer_A;          // 312
    STCOM_SVECTOR hit_pos_C; // 314
    sint32 hit_14;           // 31C
    uint8 reserved18[0xC];   // 320
    uint8 track_24[0x10];    // 32C: Search_Player
    STAGE_OBJ *part_34;      // 33C
    ST05_NODE *node_38;      // 340: the node it walks from
    ST05_NODE *node_3C;      // 344: the node it walks to
    STCOM_SVECTOR target_40; // 348: where it walks
    sint8 value_48;          // 350
    sint8 node_id_49;        // 351
    sint8 dir_4A;            // 352
    sint8 value_4B;          // 353
    uint16 value_4C;         // 354
    uint16 angle_4E;         // 356: a wheel angle (scratchpad 0x1F800138)
    uint16 mask_50;          // 358
    sint16 timer_52;         // 35A
    sint32 life_54;          // 35C
    uint8 reserved58[0x60];  // 360
} ST05_WALKER_CTL;

// A 0x3C0-byte slot that walks a course of nodes (ST05_OBJ's fields, then its control block).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    sint16 value_6;  // 06
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    sint16 speed_44;                        // 44
    uint8 reserved46[2];                    // 46
    STAGE_FIXED vel_z_48;                   // 48
    sint16 accel_4C;                        // 4C
    uint8 reserved4E[2];                    // 4E
    uint16 acc_z_50;                        // 50
    sint16 value_52;                        // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 value_64;                        // 64
    sint16 turn_66;                         // 66
    uint8 reserved68[0x6];                  // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    sint16 value_7C;                        // 7C
    uint8 reserved7E[0x2];                  // 7E
    uint32 dist_80;                         // 80
    uint8 reserved84[0x4];                  // 84
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98
    uint8 reserved9C[8];                    // 9C
    uint8 frame_A4;                         // A4: the animation frame
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    sint16 value_AE;                        // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    sint32 value_B4;                        // B4
    sint32 value_B8;                        // B8
    sint32 value_BC;                        // BC
    sint32 value_C0;                        // C0
    sint32 value_C4;                        // C4
    sint32 value_C8;                        // C8
    sint32 value_CC;                        // CC
    uint8 reservedD0[0x2B];                 // D0
    uint8 value_FB;                         // FB
    uint8 reservedFC[0x4];                  // FC
    STAGE_PART part_100[12];                // 100
    uint8 reserved130[0x18];                // 130
    sint8 value_148[4];                     // 148
    uint8 reserved14C[0xC];                 // 14C
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x8];                 // 160
    uint8 value_168;                        // 168
    uint8 value_169;                        // 169
    uint8 reserved16A[0x16];                // 16A
    STCOM_SVECTOR pos_180;                  // 180
    uint8 reserved188[0xC0];                // 188
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x60];                // 2A8
    ST05_WALKER_CTL ctl;                    // 308
} ST05_WALKER;

// The record Obj_id_work returns (by id): a kind, a counter, a timer and flags.
typedef struct
{
    uint8 reserved00[2];   // 00
    uint8 kind_2;          // 02
    uint8 reserved03[0xC]; // 03
    uint8 flags_F;         // 0F
} ST05_LINK;

ST05_LINK *Obj_id_work(sint32 id);

// Player_work with its vectors at +0xC4 and +0x3A8 (r3_st14's ST14_PL_VIEW).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01[7];               // 01
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 reserved0A[2];               // 0A
    sint8 step_C;                      // 0C: a lesson's step (st05_shl22_demo_1)
    sint8 count_D;                     // 0D
    uint8 reserved0E[6];               // 0E
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x28];            // 2C
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x61];            // 5C
    uint8 flags_bd;                    // BD
    uint8 reservedBE[6];               // BE
    STCOM_SVECTOR view_pos;            // C4
    uint8 reservedCC[0x58];            // CC
    uint16 value_124;                  // 124: STAGE_PL_VIEW value_124
    uint8 reserved126[2];              // 126
    uint16 pad_128;                    // 128: buttons
    uint16 pad_12A;                    // 12A
    uint8 reserved12C[0xC];            // 12C
    uint16 pad_138;                    // 138
    uint8 reserved13A[0x26E];          // 13A
    STCOM_SVECTOR joint_3A8[15];       // 3A8: ROCK_NEO's pos_3a8
    uint8 reserved420[8];              // 420
    STCOM_FIXED_VECTOR push_428;       // 428: a 16.16 position it is pushed to
    STCOM_SVECTOR push_438;            // 438
    sint16 demo_rot_x;                 // 440
    sint16 angle_442;                  // 442
    sint16 demo_rot_z;                 // 444
    uint8 reserved446[2];              // 446
    uint8 demo_seq_no;                 // 448: its routine request
    uint8 reserved449[0x33B];          // 449
} ST05_PL_VIEW;

// The control block at +0x328 of a wheeled cart's slot (st05_em1a_init's family).
typedef struct
{
    uint16 flags_0;             // 328: bit 0 ends the routine, bit 8 the player is near
    uint16 random_2;            // 32A
    sint16 timer_4;             // 32C
    sint16 timer_6;             // 32E
    uint16 power_8;             // 330: or'ed into the hit attributes
    sint16 timer_A;             // 332
    STCOM_SVECTOR hit_pos_C;    // 334
    sint32 hit_14;              // 33C: Set_Atari's result
    sint32 value_18;            // 340
    uint8 reserved1C[8];        // 344
    uint8 track_24[0x10];       // 34C: Search_Player_Ang
    ST05_LINK *link_34;         // 35C: Obj_id_work's record
    sint16 timer_38;            // 360
    sint16 side_3A;             // 362: joint_180's index (3 or 5)
    sint16 *pitch_ptr_3C;       // 364: points at value_40
    sint16 pitch_40[2];         // 368
    STAGE_OBJ *part_44;         // 36C
    sint32 joint_48;            // 370: the joint st05_em1a_move turns
    STCOM_EFFECT *fx_4C;        // 374
    struct ST05_PROP_B *obj_50; // 378: a Open_SHL_WORK slot
    ST05_PL_VIEW *pl_54;        // 37C: the player (st05_em1a_action_4)
    sint32 value_58[2];         // 380
} ST05_WAGON_CTL;

// A 0x3C0-byte slot of a wheeled cart (ST05_WALKER's fields, then its control block at +0x328).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    sint16 value_6;  // 06
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    sint16 speed_44;                        // 44
    uint8 reserved46[2];                    // 46
    STAGE_FIXED vel_z_48;                   // 48
    sint16 accel_4C;                        // 4C
    uint8 reserved4E[2];                    // 4E
    uint16 acc_z_50;                        // 50
    sint16 value_52;                        // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 value_64;                        // 64
    sint16 turn_66;                         // 66
    uint8 reserved68[0x6];                  // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    sint16 value_7C;                        // 7C
    uint8 reserved7E[0x2];                  // 7E
    uint32 dist_80;                         // 80
    uint8 reserved84[0x4];                  // 84
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98
    uint8 reserved9C[8];                    // 9C
    uint8 frame_A4;                         // A4: the animation frame
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    sint16 value_AE;                        // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    sint32 value_B4;                        // B4
    sint32 value_B8;                        // B8
    sint32 value_BC;                        // BC
    sint32 value_C0;                        // C0
    sint32 value_C4;                        // C4
    sint16 value_C8;                        // C8
    sint16 timer_CA;                        // CA
    sint32 value_CC;                        // CC
    uint8 reservedD0[0x2B];                 // D0
    uint8 value_FB;                         // FB
    uint8 reservedFC[0x4];                  // FC
    STAGE_PART part_100[12];                // 100
    uint8 reserved130[0x18];                // 130
    sint8 value_148[4];                     // 148
    uint8 reserved14C[0xC];                 // 14C
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x8];                 // 160
    uint8 value_168;                        // 168
    uint8 value_169;                        // 169
    uint8 reserved16A[0x16];                // 16A
    STCOM_SVECTOR joint_180[6];             // 180: 0 the centre, 1 the hitch, 3 and 5 the sides
    uint8 reserved1B0[0x38];                // 1B0
    STAGE_MATRIX matrix_1E8[6];             // 1E8: by joint_180's index
    uint8 reserved2A8[0x60];                // 2A8
    uint8 reserved308[0x20];                // 308
    ST05_WAGON_CTL ctl;                     // 328
    uint8 reserved388[0x38];                // 388
} ST05_WAGON;

typedef void (*ST05_WAGON_FUNC)(ST05_WAGON *wp);

extern ST05_WAGON_FUNC st05_em1a_tbl[];
extern ST05_WAGON_FUNC st05_em1a_action_tbl[];
sint32 Search_Player_Ang(void *track, void *wp, sint32 angle);

typedef void (*ST05_WALKER_FUNC)(ST05_WALKER *wp);

extern ST05_WALKER_FUNC em1c_move00_tbl[];
extern ST05_WALKER_FUNC em1c_move01_tbl[];
extern ST05_WALKER_FUNC em1c_walk_tbl[];
extern ST05_WALKER_FUNC em1c_attack_tbl[];
void em1c_move_walk(ST05_WALKER *wp);
void em1c_move_attack(ST05_WALKER *wp);
sint32 em1c_ck_atari(ST05_WALKER *wp);
sint32 em1c_ck_atari2(ST05_WALKER *wp);
void em1c_change(ST05_WALKER *wp);
void Search_Player_Reset(void *track);
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
sint32 Scr_height_check(void *wp);

// A ROCK_NEO record per kind (Em_param_tbl), as the walker reads it.
typedef struct
{
    uint8 reserved00[8]; // 00
    uint8 life_8;        // 08
    uint8 limit_9;       // 09: damage that knocks it back (ST05_VILLAGER_CTL timer_A)
    uint8 life_A[5];     // 0A: by variant, in units of 32
    uint8 track_F;       // 0F
    uint8 reserved10[8]; // 10
    uint8 life_18;       // 18: st05_em00_06_init's guard
    uint8 limit_19;      // 19: the damage it guards before it backs away
} ST05_KIND;

extern ST05_KIND **Em_param_tbl;
extern ST05_KIND **Work_5A4_param_tbl; // the boss's kinds (st05_boss_atari_set reads life_A[0])

// The walkers' shared state outside the module.
extern STAGE_10C *Mixer_key;
extern STAGE_OBJ *Mixer_ptr[];  // each variant's part

// Mixer_ptr as st05_bomber_pop_pass reads it: the parts are villagers.
#define ST05_VILLAGERS ((ST05_VILLAGER **)Mixer_ptr)
extern ST05_WALKER *Mixer_ptr2[];

// The walker passes only two arguments (retail leaves a2 as the call before left it).
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos);
sint32 em1c_walk_dir_pick(ST05_WALKER *wp); // callers copy v0 unextended: an int result
sint16 em1c_turn_dir_pick(ST05_WALKER *wp);

// Fixed data area words outside the module (scene state).
extern sint32 Mixer_flag;
extern sint32 Mixer_touch_flag;
extern sint32 Mixer_touch_timer;

// The pair of walkers em1c_move_main checks, with their parts, and the distances of all pairs.
extern STAGE_OBJ *em1c_mp;
extern STAGE_OBJ *em1c_mp2;
extern ST05_WALKER *em1c_mp3;
extern ST05_WALKER *em1c_mp4;
extern uint32 Mixer_dist[3];

void Gauge_open(void *wp, sint32 a1, sint32 a2, sint32 a3, sint32 a4);

extern ST05_RACE_FUNC st05_w50_32_tbl[];

extern STAGE_SLOT_FUNC st05_pickup_action_tbl[];
void st05_pickup_main(STAGE_PROP *wp);

// A 0x5A4-byte slot with a word at +0x524 that enables its shadow (st05_w5a4_09_05_move).
typedef struct
{
    sint8 flags_0;    // 00
    uint8 work_id_1;  // 01
    uint8 kind_2;     // 02
    uint8 variant_3;  // 03
    uint8 value_4;    // 04
    uint8 reserved05; // 05
    uint8 flags_6;    // 06
    uint8 reserved07; // 07
    uint8 routine_0;  // 08
    uint8 routine_1;  // 09
    uint8 routine_2;  // 0A
    uint8 routine_3;  // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    uint8 *data_10;                         // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    sint16 acc_z_50;                        // 50: with acc_xy_4C, the acceleration
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0xA];                  // 64
    sint16 life_6E;                         // 6E
    uint8 reserved70[0x8];                  // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0xC];                  // 7C
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98: current animation frame
    uint8 reserved9C[0x8];                  // 9C
    uint8 frame_A4;                         // A4
    uint8 reservedA5[0x2];                  // A5
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2: life_6E before this frame's hits
    uint8 reservedB4[0x4C];                 // B4
    uint8 value_100;                        // 100
    uint8 reserved101[0xF];                 // 101
    uint8 value_110;                        // 110
    uint8 reserved111[0x37];                // 111
    sint8 value_148[4];                     // 148
    uint8 reserved14C[0xC];                 // 14C
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x26];                // 160
    STAGE_PAL pal[24];                      // 186
    uint8 reserved246[2];                   // 246
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x60];                // 2A8
    void *owner_308;                        // 308: the object that spawned it
    uint8 reserved30C[0xB4];                // 30C
    uint8 ext_3C0[0x160];                   // 3C0
    STAGE_ACTOR *target_520;                // 520: the slot of kind 0x2A it holds
    sint32 value_524;                       // 524
} ST05_HOLDER;

typedef void (*ST05_HOLDER_FUNC)(ST05_HOLDER *wp);

extern ST05_HOLDER_FUNC st05_w5a4_09_05_tbl[];

// A 0x24-byte event slot that cycles two four-color records (st05_eve_kind_0_main).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 reserved09[0x13]; // 09
    uint32 *colors_1C[2];   // 1C: each four pairs of words
} ST05_GLOW_EV;

void st05_face_set(STAGE_FACE16 *face, sint32 index);

// Scene_work's byte at +7 through its literal address (st05_w5a4_09_07_pose_3 reads and bumps it; a
// symbol address would be kept in a register).
#define ST05_SCENE_STEP (STAGE_SCENE_PTR->reserved00[7])

// Per variant: an animation and a value (st05_em2a_pose_tbl; st05_em2a_scene_6, st05_em2a_place).
typedef struct
{
    sint32 anim_0;  // 0
    sint32 value_4; // 4
} ST05_VARIANT_ANIM;

extern ST05_VARIANT_ANIM st05_em2a_pose_tbl[];
// The same table read from the first value, as st05_em2a_main reads it: variant i's value at
// [i * 2], its animation at [i * 2 - 1] (as st05_w5a4_09_05_anim_tbl).
extern sint32 st05_em2a_anim_tbl[];

extern ST05_ACTOR_FUNC st05_em0c_06_tbl[];

typedef void (*ST05_FALL_FUNC)(ST05_OBJ *wp, STAGE_SCENE_WORK *scene, ST05_FALL *fall);

extern ST05_FALL_FUNC st05_em07_07_tbl[];

extern ST05_ACTOR_FUNC st05_em05_03_action_tbl[];

extern ST05_ACTOR_FUNC st05_em28_01_action_tbl[];

extern ST05_ACTOR_FUNC st05_em2a_tbl[];

void st05_em28_01_main(ST05_ACTOR *wp);
void st05_em05_03_main(ST05_ACTOR *wp);

extern ST05_OBJ_FUNC st05_shl22_tbl[];


void st05_em00_05_main(ST05_ACTOR *wp);
void st05_em00_05_init(ST05_ACTOR *wp);
extern ST05_ACTOR_FUNC st05_em00_05_action_tbl[];

extern STAGE_ROOM_FUNC st05_first_script_tbl[];
extern STAGE_ROOM_FUNC *st05_room_script_tbl[];

void Sce_exit_lock_list(void *a, void *b);

sint32 Scr_height_calc(STCOM_SVECTOR *pos, void *a1, sint32 a2, sint32 a3);
void st05_w50_23_matrix_set(STAGE_OBJ50 *wp);

void Sce_flag_select(sint32 id);

// A course's 0x34-byte record (by course_no_F): where st05_w50_32_pl_set puts the player, and
// st05_prize_set's numbers.
typedef struct
{
    sint32 limit_0;         // 00: the time limit of kind 3
    sint32 prize_4[3];      // 04: by kind
    sint32 prize_10;        // 10: kind 3: plus the time left, squared
    uint8 item_14[4];       // 14: [0] the item for the first win at kind 3
    sint16 x_18;            // 18
    sint16 z_1A;            // 1A
    sint16 angle_1C;        // 1C
    uint8 reserved1E[0x16]; // 1E
} ST05_SPOT;

extern ST05_SPOT st05_w50_32_prize_tbl[];

// A shop counter's item to put out (st05_w50_32_props_open): position, variant and a flag; x == 0
// ends the list.
typedef struct
{
    sint16 x_0;      // 0
    sint16 z_2;      // 2
    uint8 variant_4; // 4
    uint8 flag_5;    // 5
} ST05_ITEM;

// A position in a list that ends with x == 0.
typedef struct
{
    sint16 x_0; // 0
    sint16 z_2; // 2
} ST05_SPOT_POS;

// The shop counters' 0x34-byte records start here; ST05_SPOT views the same records from +0x14.
typedef struct
{
    ST05_ITEM *items_0;     // 00
    ST05_SPOT_POS *spots_4; // 04
    uint8 reserved08[0x2C]; // 08
} ST05_COUNTER;

extern ST05_COUNTER st05_w50_32_course_tbl[];

// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the blocks at +0x348
// and +0x368 named.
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
    sint8 timer_C;                          // 0C
    sint8 value_D;                          // 0D
    sint8 value_E;                          // 0E
    uint8 reserved0F;                       // 0F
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
    ST05_ACTOR_CTL ctl;                     // 348
    ST05_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST05_ACTOR_B;

void stcom01_move(ST05_ACTOR_B *wp);
extern STAGE_STCOM15_FUNC_348 st05_bomber_tbl[];
void st05_bomber_move(STAGE_STCOM15_WORK_348 *wp);

// The block at +0xBC of ST05_PROP_B (STCOM31_CTL's layout).
typedef struct
{
    uint16 flags_0;        // BC: 1 ends the state, 2 once it has landed
    uint16 random_2;       // BE: rand() each frame
    sint16 timer_4;        // C0
    uint16 reserved6;      // C2
    sint32 hit_8;          // C4: Set_Atari's result
    uint8 reservedC[0x44]; // C8
} ST05_PROP_CTL;

// A 0x10C-byte slot (Open_SHL_WORK) of a prop drawn as a model, laid out as stcom31's vehicle
// (STCOM31_WORK); STAGE_PROP describes the same slot with the velocity as words.
typedef struct ST05_PROP_B ST05_PROP_B;

struct ST05_PROP_B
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
    uint8 param_C;                          // 0C: heading / 0x200
    uint8 reserved0D[3];                    // 0D
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR_W rotation;               // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    union
    {
        sint16 h[2];
        sint32 w;
    } spin_64;              // 64: [1] a turn speed
    uint8 reserved68[6];    // 68
    sint16 value_6E;        // 6E
    sint32 value_70;        // 70
    sint32 air_word_74;     // 74
    void *box_78;           // 78
    uint8 reserved7C[0x10]; // 7C
    STCOM_MATRIX matrix;    // 8C
    STCOM_SVECTOR pos_AC;   // AC
    uint32 color_B4;        // B4
    uint8 reservedB8[4];    // B8
    ST05_PROP_CTL ctl;      // BC
};

typedef void (*ST05_PROP_FUNC_B)(ST05_PROP_B *wp);

extern ST05_PROP_FUNC_B st05_pickup_tbl[];
void st05_pickup_move(ST05_PROP_B *wp);

void st05_pickup_init(ST05_PROP_B *wp);

void st05_pickup_bounce(ST05_PROP_B *wp);

void st05_pickup_drop(ST05_PROP_B *wp);

typedef struct
{
    uint8 flags_0;       // 00
    uint8 reserved01[3]; // 01
    uint8 value_4;       // 04
    uint8 delay_5[3];    // 05: per lift
    union
    {
        sint8 state[4];  // 08: per lift: 0 rising, 1 sinking
        uint8 routine_0; // 08
        uint32 word;
    } u_8;
    uint16 cell_C[3];    // 0C: per lift, its map object (Scr_cell_get)
    uint8 reserved12[2]; // 12
    sint16 value_14[3];  // 14
    uint8 reserved1A[2]; // 1A
    uint32 *color_1C[2]; // 1C
} ST05_EVENT;

// A model part as st05_eve_kind_0_init reads it from a Stage_hed_model_get record: its colors
// at +0x24.
typedef struct
{
    uint8 reserved00[0x24]; // 00
    uint32 *color_24;       // 24: four words of two colors each
} ST05_MODEL_PART;

// The model record Stage_hed_model_get returns (key & 0xFFFFFF).
typedef struct
{
    uint8 reserved00[0x18];      // 00
    ST05_MODEL_PART *part_18[2]; // 18
} ST05_MODEL;

void st05_eve_kind_0_init(ST05_EVENT *wp);

// The bomb (SHL kind 6, a 0x10C-byte Open_SHL_WORK slot) a bomber carries above its head and
// then throws.
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 reserved04[4];               // 04
    uint8 routine_0;                   // 08
    uint8 reserved09[0xB];             // 09
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x38];            // 2C
    sint16 turn_64;                    // 64: direction it is thrown in
    uint8 reserved66[0x36];            // 66
    sint32 value_9C;                   // 9C: throw speed
    sint32 value_A0;                   // A0: throw height
    uint8 reservedA4[0x68];            // A4
} ST05_HELD;

// The control block at +0x348 of ST05_VILLAGER.
typedef struct
{
    uint16 flags_0;         // 00
    uint16 random_2;        // 02
    sint16 timer_4;         // 04
    sint16 blink_6;         // 06
    sint16 power_8;         // 08
    sint16 timer_A;         // 0A
    STCOM_SVECTOR target_C; // 0C: where the actor turns or walks to
    uint32 hit_14;          // 14: damage in the low 24 bits, kind bits above
    uint32 value_18;        // 18
    STCOM_SVECTOR from_1C;  // 1C: where the hit came from (pad bit 0: use it)
    uint8 track_24[0x10];   // 24: Search_Player_Init's record
    uint32 range_34;        // 34
    ST05_HELD *other_38;    // 38: the slot it carries
    uint8 reserved3C[4];    // 3C
} ST05_VILLAGER_CTL;

typedef struct ST05_VILLAGER ST05_VILLAGER;

// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the block at +0x348
// named.
struct ST05_VILLAGER
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 value_4;                          // 04
    uint8 reserved05;                       // 05
    uint8 flags_6;                          // 06
    uint8 reserved07;                       // 07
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
    STCOM_SVECTOR accel_4C;                 // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    sint16 spin_66;                         // 66
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80
    uint8 reserved84[0x18];                 // 84
    sint32 value_9C;                        // 9C
    sint32 value_A0;                        // A0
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
    uint8 reservedCC[0x2F];                 // CC
    sint8 value_FB;                         // FB
    uint8 reservedFC[7];                    // FC
    sint8 value_103;                        // 103
    uint8 reserved104[3];                   // 104
    sint8 value_107;                        // 107
    uint8 reserved108[3];                   // 108
    sint8 hide_10B;                        // 10B
    uint8 reserved10C[3];                   // 10C
    sint8 hide_10F;                        // 10F
    uint8 mesh_110;                        // 110
    uint8 reserved111[0x47];                // 111
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180[6];             // 180: [0] the talk camera's point; the body's points
    uint8 reserved1B0[0x198];               // 1B0
    ST05_VILLAGER_CTL ctl;                  // 348
    uint8 reserved388[0x38];                // 388
};

// ends when its emitter's routine does.
typedef struct ST05_SPARK ST05_SPARK;

struct ST05_SPARK
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 reserved04[2];    // 04
    uint8 flags_6;          // 06
    uint8 reserved07;       // 07
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B: emitter: frames to the next spark
    sint8 value_C;          // 0C
    sint8 timer_D;          // 0D
    sint8 width_E;          // 0E: emitter: the sparks' width
    sint8 type_F;           // 0F: growth per frame
    uint8 reserved10[4];    // 10
    uint32 mode_14;         // 14
    uint32 color_18;        // 18
    sint16 x_1C;            // 1C
    uint16 y_1E;            // 1E
    sint16 z_20;            // 20
    uint8 u_22;             // 22
    uint8 v_23;             // 23
    uint16 w_24;            // 24
    uint16 count_26;        // 26: emitter: sparks to run ahead
    sint32 rise_28;         // 28
    ST05_SPARK *owner_2C;   // 2C
    uint8 reserved30[0x18]; // 30
};

void st05_bomber_dying(ST05_VILLAGER *wp);

void st05_bomber_walk(ST05_VILLAGER *wp);

void st05_bomber_dash(ST05_VILLAGER *wp);

sint32 Angle_range_check(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range,
                         STCOM_FIXED_VECTOR *target, sint32 target_rot, sint32 target_range);
void st05_bomber_approach(ST05_VILLAGER *wp);

void st05_bomber_chase(ST05_VILLAGER *wp);

void st05_bomber_throw(ST05_VILLAGER *wp);

void st05_bomber_knock_fwd(ST05_VILLAGER *wp);

void st05_bomber_idle(ST05_VILLAGER *wp);

void st05_bomber_pop_throw(ST05_VILLAGER *wp);

void st05_bomber_pop(ST05_VILLAGER *wp);

sint32 st05_bomber_walk_choose(ST05_VILLAGER *wp);

sint32 st05_bomber_damage(ST05_VILLAGER *wp);

void st05_bomber_fall(ST05_VILLAGER *wp);

void st05_bomber_main(ST05_VILLAGER *wp);

void st05_bomber_init(ST05_VILLAGER *wp);

extern STAGE_SLOT_FUNC st05_bomber_action_tbl[];

void st05_bomber_pop_pass(ST05_VILLAGER *wp);

// A face routine of st05_w5a4_09_07_tbl: the object and its face block at +0x4E0.
typedef void (*ST05_FACE16_FUNC)(STAGE_OBJ *wp, STAGE_FACE16 *face);

extern ST05_FACE16_FUNC st05_w5a4_09_07_tbl[];
void st05_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face);

// The control block at +0x328 of ST05_PLANE.
typedef struct
{
    uint16 flags_0;       // 00
    uint16 random_2;      // 02: rand() each frame
    sint16 timer_4;       // 04
    sint16 timer_6;       // 06
    uint16 count_8;       // 08
    sint16 count_A;       // 0A: frames in st05_plane_crash's step
    sint16 roll_C;        // 0C: index into st05_plane_bank_roll_tbl; -1 none
    uint8 reserved0E[2];  // 0E
    uint16 power_10;      // 10: the kind's life_A[0]
    sint16 sink_12;       // 12
    sint16 rise_14;       // 14
    sint16 rise_16;       // 16: how fast it sinks (st05_plane_crash)
    sint32 hit_18;        // 18: Scr_collision_check's result
    sint32 ground_1C;     // 1C: 1 on the ground
    sint32 hit_20;        // 20: Set_Atari's record
    sint32 value_24;      // 24
    uint8 track_28[0x10]; // 28: Search_Player_Init/Search_Player
} ST05_PLANE_CTL;

// A plane, a 0x3C0-byte EM slot (st05_plane_move): flies at the player, pitches up to fire and
// crashes when destroyed.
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
    sint8 index_C;                          // 0C: into st05_plane_start_tbl
    uint8 reserved0D[7];                    // 0D
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    union
    {
        sint16 h[2];
        sint32 w;
    } turn_64;                // 64
    uint8 reserved68[6];      // 68
    sint16 life_6E;           // 6E
    uint8 reserved70[8];      // 70
    sint16 *box_78;           // 78
    uint8 reserved7C[4];      // 7C
    uint32 dist_80;           // 80: squared distance to the player
    uint8 reserved84[0x23];   // 84
    sint8 step_ctl_A7;        // A7: -1 at the end of the animation
    uint8 reservedA8[4];      // A8
    uint8 anim_AC;            // AC
    uint8 anim_prev_AD;       // AD
    uint8 reservedAE[2];      // AE
    sint16 life_max_B0;       // B0
    sint16 life_prev_B2;      // B2
    uint8 reservedB4[0xA4];   // B4
    STCOM_SVECTOR_W scale;    // 158
    uint8 reserved160[0x20];  // 160
    STCOM_SVECTOR joint_180;  // 180
    uint8 reserved188[0x1A0]; // 188
    ST05_PLANE_CTL ctl;       // 328
    uint8 reserved360[0x60];  // 360
} ST05_PLANE;

typedef void (*ST05_PLANE_FUNC)(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);

void st05_plane_init(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_main(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_damage(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_bounds(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
sint32 st05_plane_out_of_area(sint16 x, sint16 z, sint16 side);
void st05_plane_wait(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_turn(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
sint32 st05_plane_facing_player(ST05_PLANE *wp);

extern ST05_PLANE_FUNC st05_plane_action_tbl[];
void st05_plane_attack(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_bank(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);
void st05_plane_height(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);

// A 0x10C-byte slot (Open_SHL_WORK) of kind 1: a plane's shots (type 0x24, st05_plane_shot) and the boss's
// shots (types 0 and 1, st05_boss_shot).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 reserved03;                  // 03
    uint8 value_4;                     // 04
    uint8 reserved05[0xA];             // 05
    sint8 type_F;                      // 0F
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    STCOM_SVECTOR velocity;            // 44
    STCOM_SVECTOR accel;               // 4C
    uint8 reserved54[0xB8];            // 54
} ST05_SHOT;

void st05_plane_shot(ST05_PLANE *wp, ST05_PLANE_CTL *ctl);

// The scratchpad angles EM_World_Pos_Calc tilts a model by: x and z.
#define ST05_SP_TILT ((STCOM_SVECTOR *)0x1F800128)

// The same scratchpad angles as an array by joint (st05_em1a_move): its model's draw reads them.
#define ST05_SP_JOINT ((STCOM_SVECTOR *)0x1F800120)

extern ST05_PLANE_FUNC st05_plane_tbl[];

// The talking face at +0x4E0 of the st05_w5a4_09_07_tbl objects, with their own counters after it.
typedef struct
{
    STAGE_FACE16 face; // 00
    uint8 loops_14;    // 14
    uint8 count_15;    // 15
    uint8 timer_16;    // 16
} ST05_FACE;

void st05_w48_0b_open_20268(ST05_OBJ *wp);
void st05_w48_0b_open_20348(ST05_OBJ *wp);
void st05_w48_0b_open_20434(ST05_OBJ *wp);

#define ST05_PL (*(ST05_PL_VIEW *)&Player_work)

// An absolute value written out (the argument is evaluated twice).
#define ST05_ABS(x) ((x) < 0 ? -(x) : (x))

// Called without its argument (retail passes whatever a0 holds).
void st05_boss_step_fx();

// STAGE_PART with its second byte named: -1 once the boss's joint is blown off (st05_boss_die).
typedef struct
{
    uint8 value_0;
    sint8 value_1;
    uint8 reserved2;
    uint8 value_3;
} ST05_PART;

// The control block at +0x440 of ST05_BOSS.
typedef struct
{
    uint16 flags_0;            // 440
    uint16 random_2;           // 442
    sint16 timer_4;            // 444
    uint8 reserved6[2];        // 446
    uint16 power_8;            // 448: or'ed into the hit attributes
    sint16 timer_A;            // 44A
    uint8 reservedC[4];        // 44C
    ST05_HIT hit_10[9];        // 450: cleared each frame
    uint8 track_A0[0x10];      // 4E0: Search_Player_Init
    STCOM_SVECTOR hit_pos_B0;  // 4F0: Set_Atari's point
    STCOM_SVECTOR home_B8;     // 4F8: pad is the heading
    STCOM_SVECTOR target_C0;   // 500: pad is the angle from it to the player
    STCOM_SVECTOR size_C8;     // 508: View_check_center's box
    STCOM_FIXED_VECTOR out_D0; // 510: View_check_center's push
    uint32 dist_E0;            // 520: squared distance to the player
    uint8 reservedE4[2];       // 524
    sint16 lob_angle_E6;       // 526: the lobbed bomb's angle, in 0x200s
    uint8 attack_E8;           // 528: bit 0: lob a bomb, not a shot; bit 1: the strong version
    uint8 shot_num_E9;         // 529: shots in this volley
    uint8 volley_no_EA;        // 52A: volleys fired, modulo 4: the fourth is strong
    uint8 lob_no_EB;           // 52B: the same for the bombs
    uint8 pl_zone_EC;          // 52C: the player's zone in st05_boss_zone_tbl
    uint8 spot_next_ED;        // 52D
    uint8 spot_no_EE;          // 52E
    sint8 turn_sign_EF;        // 52F
} ST05_BOSS_CTL;

// The four-legged boss (st05_boss_move): ST05_OBJ's layout with its control block at +0x440.
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    sint16 value_6;  // 06
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    uint16 acc_z_50;                        // 50
    sint16 turn_52;                         // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[0x6];                  // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint8 jump_74;                          // 74: nonzero while it jumps (st05_boss_jump)
    uint8 reserved75[3];                    // 75
    sint32 box_78;                          // 78
    sint16 value_7C;                        // 7C
    uint8 reserved7E[0x2];                  // 7E
    sint32 dist_80;                         // 80
    uint8 reserved84[0x4];                  // 84
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98
    uint8 reserved9C[8];                    // 9C
    uint8 frame_A4;                         // A4: the animation frame
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    sint16 value_AE;                        // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    sint32 value_B4;                        // B4
    union
    {
        sint8 *flag;               // a flag byte to wait on (st05_shl22_end_4)
        STAGE_OBJ *part;           // a linked part (st05_shl22_end_2)
    } u_B8;                        // B8
    sint32 value_BC;               // BC
    sint32 value_C0;               // C0
    STCOM_SVECTOR view_pos_C4;     // C4
    sint32 value_CC;               // CC
    uint8 reservedD0[0x28];        // D0
    ST05_PART part_F8[14];         // F8: by joint
    uint8 reserved130[0x18];       // 130
    sint8 value_148[4];            // 148
    uint8 reserved14C[0xC];        // 14C
    STCOM_SVECTOR_W scale;         // 158
    uint8 reserved160[0x8];        // 160
    uint8 value_168;               // 168
    uint8 value_169;               // 169
    uint8 reserved16A[0x16];       // 16A
    STCOM_SVECTOR joint_180[0x18]; // 180: pad is the joint's color
    uint8 reserved240[6];          // 240
    uint8 reserved246[0x2];        // 246
    STAGE_MATRIX matrix_248;       // 248
    uint8 reserved268[0x20];       // 268
    STAGE_MATRIX matrix_288;       // 288
    uint8 reserved2A8[0x60];       // 2A8
    uint16 value_308;              // 308
    uint16 value_30A;              // 30A
    sint16 value_30C;              // 30C
    uint8 reserved30E[0x2];        // 30E
    sint16 value_310;              // 310
    uint8 reserved312[0xA];        // 312
    sint32 value_31C;              // 31C
    uint8 reserved320[0x8];        // 320
    uint16 value_328;              // 328
    sint16 value_32A;              // 32A
    uint16 value_32C;              // 32C
    sint16 value_32E;              // 32E
    sint16 value_330;              // 330
    uint8 reserved332[0xA];        // 332
    sint32 value_33C;              // 33C
    sint32 value_340;              // 340
    sint32 value_344;              // 344
    ST05_FALL fall_348;            // 348
    uint16 value_358;              // 358
    uint8 reserved35A[0x2];        // 35A
    sint32 value_35C;              // 35C
    sint32 value_360;              // 360
    sint32 value_364;              // 364
    uint16 value_368;              // 368
    uint16 value_36A;              // 36A
    sint32 value_36C;              // 36C
    uint8 reserved370[0x2];        // 370
    uint16 value_372;              // 372
    uint8 reserved374[0x4];        // 374
    sint32 value_378;              // 378
    sint32 value_37C;              // 37C
    STAGE_OBJ *value_380;          // 380
    uint8 reserved384[0xBC];       // 384
    ST05_BOSS_CTL ctl;             // 440
} ST05_BOSS;

typedef void (*ST05_BOSS_FUNC)(ST05_BOSS *wp);

void st05_boss_init(ST05_BOSS *wp);
void st05_boss_main(ST05_BOSS *wp);
void st05_boss_scene(ST05_BOSS *wp);
void st05_boss_wait(ST05_BOSS *wp);
void st05_boss_watch(ST05_BOSS *wp);
void st05_boss_dash(ST05_BOSS *wp);
void st05_boss_jump(ST05_BOSS *wp);
void st05_boss_volley(ST05_BOSS *wp);
void st05_boss_sweep(ST05_BOSS *wp);
void st05_boss_lob(ST05_BOSS *wp);
void st05_boss_spin(ST05_BOSS *wp);
void st05_boss_recoil(ST05_BOSS *wp);
void st05_boss_die(ST05_BOSS *wp);
void st05_boss_shot(ST05_BOSS *wp);
void st05_boss_sweep_step(ST05_BOSS *wp);
void st05_boss_lob_shot(ST05_BOSS *wp);
void st05_boss_action_next(ST05_BOSS *wp);
void st05_boss_attack_pick(ST05_BOSS *wp);
sint32 st05_boss_spot_pick(ST05_BOSS *wp);
sint32 st05_boss_atari_set(ST05_BOSS *wp);
sint32 st05_boss_damage(ST05_BOSS *wp);

extern ST05_BOSS_FUNC st05_boss_tbl[];
extern ST05_BOSS_FUNC st05_boss_action_tbl[];
void st05_boss_muzzle_fx(ST05_SHOT *wp, uint8 big);
sint32 st05_boss_turn_to_player(ST05_BOSS *wp, sint16 width, sint32 turn);

void st05_em24_02_init(ST05_VILLAGER *wp);

typedef void (*ST05_VILLAGER_FUNC)(ST05_VILLAGER *wp);

extern ST05_VILLAGER_FUNC st05_em24_02_action_tbl[];
void st05_em24_02_main(ST05_VILLAGER *wp);

void st05_em26_03_model_init(ST05_ACTOR *wp);
sint32 st05_em26_03_msg_get(void);

// Game_work's 0x30-byte records from +0x90 (the shop counters' states, by work slot value_F).
typedef struct
{
    uint32 kind_0;          // 00
    uint8 reserved04[0x2C]; // 04
} ST05_GAME_REC;

extern ST05_GAME_REC Game_work_90[] __asm__("Game_work+0x90");

void Moji_amount_set(sint32 price);

STAGE_OBJ *Open_WORK_5A4(void);

void st05_pl_face_update(STAGE_PL_VIEW *pl);

// The display buffer index (0 or 1) in the scratchpad (ROCK_NEO's SCRATCH_BUFFER_INDEX).
#define ST05_BUFFER_INDEX (*(uint8 *)0x1F800000)

// PsyQ's TILE (a flat rectangle).
typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} ST05_TILE;

void SetTile(ST05_TILE *p);

// A full-screen tile and its draw mode per display buffer (st05_event_06_step_4 sets them up,
// st05_event_06_dark_draw draws them; the tiles' fields are also reached as their own symbols,
// st05_event_06_dark_r_0..D_80137DDE).
extern ST05_TILE st05_event_06_dark_tiles[2];
extern DR_MODE st05_event_06_dark_modes[2];

// Game_work's 0x10-byte records from +0x84: three best results per shop counter (value_F).
typedef struct
{
    uint32 score_0;      // 00
    uint16 name_4[4];    // 04
    uint8 reserved0C[4]; // 0C
} ST05_RANK;

extern ST05_RANK Game_work_84[] __asm__("Game_work+0x84");

void st05_w50_32_rides_close(void);

STCOM_MATRIX *RotMatrixX(sint32 r, STCOM_MATRIX *m);

sint16 Scr_point_height(STCOM_SVECTOR *pos);

void Obj_arc_vel_set_std(void *a0, void *a1, sint16 a2,
                         sint32 a3); // a3 passed without narrowing (st05_boss_shot)

void Moji_item_set(sint32 arg);

void Moji_weapon_set(sint32 arg);

void Sce_light_add(sint32 arg);

sint32 Search_Player(void *track, void *wp);

extern ST05_GUARD_FUNC st05_em00_06_action_tbl[];

sint32 Calc_hit_side(STCOM_SVECTOR *pos, STCOM_SVECTOR *from, sint32 rot, sint32 arg3);

sint32 st05_em00_06_damage(ST05_GUARD *wp);

sint32 Muku_elevation(STCOM_SVECTOR *a, STCOM_SVECTOR *b, sint32 c, sint32 d);

void st05_prize_set(ST05_RACE *wp);

// Player_work as the stage's player routines take it (r3_st03's ST03_PL): +0x428/+0x438 a second
// position in 16.16 and in halfwords, +0x440 a rotation.
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01[7];               // 01
    uint8 routine_8;                   // 08
    uint8 routine_9;                   // 09
    uint8 reserved0A[2];               // 0A
    sint8 step_C;                      // 0C: a lesson's step (st05_shl22_demo_1)
    sint8 count_D;                     // 0D
    uint8 reserved0E[6];               // 0E
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x28];            // 2C
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x61];            // 5C
    uint8 flags_BD;                    // BD
    uint8 reservedBE[0x36A];           // BE
    STCOM_FIXED_VECTOR fixed_428;      // 428
    STCOM_SVECTOR pos_438;             // 438
    STCOM_SVECTOR rot_440;             // 440
    uint8 anim_448;                    // 448
} ST05_PL_SAVE;

void st05_em1a_action_1(STAGE_OBJ *wp);

sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);

STCOM_MATRIX *MulMatrix0(STCOM_MATRIX *m0, STCOM_MATRIX *m1, STCOM_MATRIX *out);
STCOM_MATRIX *TransposeMatrix(STCOM_MATRIX *m0, STCOM_MATRIX *m1);

void st05_w5a4_09_05_talk(ST05_OBJ *wp);

// Returns a value here (as an implicit int): the allocation of st05_boss_jump needs it.
sint32 Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);

void Draw_dist_far(void);

void Sce_script_timer_clear(void);
void Gauge_clear(void);

void st05_em32_open(void);

sint32 View_check(void *a, void *b, STCOM_SVECTOR *size, STCOM_FIXED_VECTOR *out);

void Moji_task_kill(sint32 arg);

void Camera_blend_from_set(STCOM_FIXED_VECTOR *vec, sint32 dist, sint32 angle,
                           sint32 height); // ROCK_NEO.EXE: start of a camera blend

void *Sce_slot_open_keep(STAGE_SCRIPT_ENTRY *entry); // ROCK_NEO.EXE: runs a room script command

void st05_event_05_step_0(STAGE_ROOM *wp);
void st05_event_step_call_13e0(STAGE_ROOM_WORK *wp);
void st05_event_06_step_0(STAGE_ROOM *wp);
void st05_event_06_step_4(STAGE_ROOM *wp);
void st05_event_step_call_1be4(STAGE_ROOM_WORK *wp);
void st05_event_06_step_6(STAGE_ROOM *wp);
void st05_event_06_dark_draw(void);
void st05_event_task_set(uint8 index, uint8 kind);
void st05_event_task_clear(void);

// A 0x50-byte slot (STAGE_OBJ50) as st05_w50_1e_close runs it: a prize the player opens, with the
// effect it spawned at +0x44.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 index_1;          // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03: 1 and 2 set flags 0x671 and 0x672
    uint8 reserved04[4];    // 04
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 timer_C;          // 0C
    sint8 value_D;          // 0D
    sint8 value_E;          // 0E: the camera spot, by variant
    sint8 value_F;          // 0F
    void *model_10;         // 10
    uint8 reserved14[0x24]; // 14
    STCOM_SVECTOR pos_38;   // 38
    uint32 color_40;        // 40
    STCOM_EFFECT *fx_44;    // 44
    sint32 value_48;        // 48
    sint32 value_4C;        // 4C
} ST05_PRIZE;

sint32 st05_w50_1e_clear_check(void);

extern ST05_PROP_FUNC st05_shl22_action_tbl[]; // routine_1 handlers (st05_shl22_main)

#endif
