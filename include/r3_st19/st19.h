#ifndef ST19_H
#define ST19_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom23.h"
#include "stage_common/stcom18.h"

// Byte offset of the guns' life array in ST19_WHEEL_CTL.
#define ST19_WHEEL_LIFE_OFFSET 0x62

// A view of STAGE_OBJ with the fields r3_st19's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    uint16 value_4;  // 04
    uint8 value_6;   // 06
    uint8 value_7;   // 07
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
    uint8 reserved52[0x2];                  // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_64;                // 64
    uint8 reserved68[0x6]; // 68
    sint16 life_6E;        // 6E
    union
    {
        sint8 b[4]; // 73: the hit kind
        sint32 w[1];
    } u_70;                  // 70
    sint32 air_word_74;      // 74
    void *box_78;            // 78
    uint8 reserved7C[0x4];   // 7C
    sint32 dist_80;          // 80
    uint8 reserved84[0x4];   // 84
    void *model_88;          // 88
    sint32 value_8C;         // 8C
    sint16 value_90;         // 90
    sint16 value_92;         // 92
    sint16 value_94;         // 94
    uint8 value_96;          // 96
    uint8 value_97;          // 97
    uint8 *anim_98;          // 98
    sint32 value_9C;         // 9C
    uint8 reservedA0[0x6];   // A0
    uint8 step_flag_A6;      // A6
    sint8 step_ctl_A7;       // A7
    uint8 reservedA8[0x4];   // A8
    uint8 anim_AC;           // AC
    uint8 anim_prev_AD;      // AD
    uint8 reservedAE[0x2];   // AE
    sint16 life_max_B0;      // B0
    sint16 life_prev_B2;     // B2
    uint8 reservedB4[0x8];   // B4
    sint32 value_BC;         // BC
    uint8 reservedC0[0xC];   // C0
    sint32 value_CC;         // CC
    uint8 reservedD0[0x30];  // D0
    STAGE_PART part_100[12]; // 100
    uint8 reserved130[0x18]; // 130
    sint8 value_148[4];      // 148
    uint8 reserved14C[0xC];  // 14C
    STCOM_SVECTOR_W scale;   // 158
    uint8 reserved160[0x8];  // 160
    uint8 value_168;         // 168
    uint8 value_169;         // 169
    uint8 reserved16A[0x16]; // 16A
    uint16 value_180;        // 180
    uint16 value_182;        // 182
    uint16 value_184;        // 184
    STAGE_PAL pal[24];       // 186
    uint8 reserved246[0x2];  // 246
    STAGE_MATRIX matrix_248; // 248
    uint8 reserved268[0x20]; // 268
    STAGE_MATRIX matrix_288; // 288
    uint8 reserved2A8[0x20]; // 2A8
    sint32 value_2C8;        // 2C8
    sint32 value_2CC;        // 2CC
    sint16 value_2D0;        // 2D0
    sint16 value_2D2;        // 2D2
    sint16 value_2D4;        // 2D4
    uint8 reserved2D6[0x2];  // 2D6
    sint16 value_2D8;        // 2D8
    sint16 value_2DA;        // 2DA
    sint16 value_2DC;        // 2DC
    uint8 reserved2DE[0x2];  // 2DE
    sint16 value_2E0;        // 2E0
    sint16 value_2E2;        // 2E2
    sint16 value_2E4;        // 2E4
    uint8 reserved2E6[0xE];  // 2E6
    sint32 value_2F4;        // 2F4
    sint32 value_2F8;        // 2F8
    sint32 value_2FC;        // 2FC
    uint8 track_300[0xC];    // 300: Search_Player_Init
    uint16 value_30C;        // 30C
    uint16 value_30E;        // 30E
    sint32 value_310;        // 310
    sint32 value_314;        // 314
    sint32 value_318;        // 318
    sint32 value_31C;        // 31C
    sint32 value_320;        // 320
    sint32 value_324;        // 324
    sint32 value_328;        // 328
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_32C;                  // 32C: [0], [1] life and its maximum
    sint16 gun_rot_330;       // 330
    sint16 gun_rot_332;       // 332
    sint16 value_334;         // 334
    uint8 reserved336[0x6];   // 336
    sint16 value_33C;         // 33C
    sint16 value_33E;         // 33E
    uint8 reserved340[0x4];   // 340
    uint16 timer_344;         // 344
    sint16 random_346;        // 346
    uint8 reserved348;        // 348
    uint8 aim_349;            // 349
    uint8 value_34A;          // 34A
    uint8 spray_34B;          // 34B
    uint8 value_34C;          // 34C
    uint8 flags_34D;          // 34D
    uint8 reserved34E;        // 34E
    uint8 shell_no_34F;       // 34F
    uint8 reserved350[0x4];   // 350
    uint8 *script_354;        // 354: a 0x38-byte record by variant (st19_em63_init)
    uint8 *script_358;        // 358
    uint8 value_35C;          // 35C
    uint8 timer_35D;          // 35D
    uint16 timer_35E;         // 35E
    sint32 value_360;         // 360
    sint16 value_364;         // 364
    sint16 value_366;         // 366
    uint16 value_368;         // 368
    uint8 value_36A;          // 36A
    uint8 reserved36B[0x9];   // 36B
    uint16 *sound_ptr_374;    // 374: a sound script (id, frames)
    uint16 timer_378;         // 378
    uint8 reserved37A[0x2];   // 37A
    sint32 value_37C;         // 37C
    uint8 reserved380[0x8];   // 380
    sint32 hit_388;           // 388
    sint32 value_38C;         // 38C
    uint8 reserved390[0x150]; // 390
    STAGE_FACE face;          // 4E0
} ST19_OBJ;

typedef void (*ST19_OBJ_FUNC)(ST19_OBJ *wp);

// A view of STAGE_10C with the fields r3_st19's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint16 value_4;                    // 04
    uint8 value_6;                     // 06
    uint8 value_7;                     // 07
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    uint8 reservedC;                   // 0C
    sint8 value_D;                     // 0D
    sint8 value_E;                     // 0E
    sint8 value_F;                     // 0F
    sint32 value_10;                   // 10
    STCOM_SVECTOR position;            // 14
    STAGE_FIXED_VECTOR position_fixed; // 1C
    sint32 value_2C;                   // 2C
    sint32 value_30;                   // 30
    sint32 value_34;                   // 34
    sint32 value_38;                   // 38
    sint32 value_3C;                   // 3C
    sint32 value_40;                   // 40
    sint16 vel_x_44;                   // 44
    sint16 vel_y_46;                   // 46
    sint16 vel_z_48;                   // 48
    uint8 reserved4A[0x2];             // 4A
    uint16 acc_x_4C;                   // 4C
    uint16 acc_y_4E;                   // 4E
    uint16 acc_z_50;                   // 50
    uint8 reserved52[0x2];             // 52
    sint16 value_54;                   // 54
    sint16 value_56;                   // 56
    sint16 value_58;                   // 58
    uint8 reserved5A[0xA];             // 5A
    sint32 value_64;                   // 64
    uint8 reserved68[0x6];             // 68
    sint16 value_6E;                   // 6E
    uint8 reserved70[0x3];             // 70
    sint8 value_73;                    // 73
    sint32 air_word_74;                // 74
    sint32 box_78;                     // 78
    uint8 reserved7C[0x4];             // 7C
    sint32 dist_80;                    // 80
    uint8 reserved84[0x4];             // 84
    sint32 value_88;                   // 88
    STAGE_MATRIX matrix_8C;            // 8C
    STCOM_SVECTOR position_AC;         // AC
    sint32 color_B4;                   // B4
    sint16 *target_B8;                 // B8: what it flies at
    sint32 value_BC;                   // BC
    uint8 reservedC0[0xC];             // C0
    sint32 x_CC;                       // CC
    sint32 y_D0;                       // D0
    sint32 z_D4;                       // D4
    uint8 reservedD8[0x4];             // D8
    sint16 radius_DC;                  // DC
    sint16 angle_DE;                   // DE
    sint16 speed_E0;                   // E0
    uint8 reservedE2[0x26];            // E2
    uint8 value_108;                   // 108
    uint8 reserved109[0x3];            // 109
} ST19_10C;

typedef void (*ST19_10C_FUNC)(ST19_10C *wp);

// A view of STAGE_FX with the fields r3_st19's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    uint16 value_4;  // 04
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
    sint16 value_44;      // 44
    sint16 value_46;      // 46
} ST19_FX;

typedef void (*ST19_FX_FUNC)(ST19_FX *wp);

// An effect slot with sixteen two-byte trail entries at +0x28 (st19_w48_1b_variant_0_0).
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 routine_1;       // 09
    uint8 routine_2;       // 0A
    uint8 routine_3;       // 0B
    sint8 trail_no_C;      // 0C
    sint8 timer_D;         // 0D
    sint8 frame_E;         // 0E
    sint8 type_F;          // 0F
    uint8 reserved10[0xC]; // 10
    sint16 x_1C;           // 1C
    sint16 y_1E;           // 1E
    sint16 z_20;           // 20
    uint8 reserved22[2];   // 22
    uint16 w_24;           // 24
    uint8 reserved26[2];   // 26
    uint8 trail_28[16][2]; // 28
} ST19_TRAIL;

void st19_em63_action_0(STAGE_OBJ *wp);

void st19_twin_gun_close(STAGE_OBJ *wp);

void st19_boss_close(STAGE_OBJ *wp);

void st19_em63_close(STAGE_OBJ *wp);

void st19_smoke_column_puff_close(STCOM_EFFECT *arg0);

void st19_w48_1f_emitter_close(STCOM_EFFECT *arg0);

void st19_w48_1f_particle_close(STCOM_EFFECT *arg0);

void st19_em40_01_pose_3(STAGE_OBJ *wp);

void st19_em41_01_pose_3(STAGE_OBJ *wp);

void st19_event_script_step_4(STAGE_ROOM *wp);

void st19_event_script_step_12(STAGE_ROOM *wp);

void st19_event_script_step_13(STAGE_ROOM *wp);

void st19_event_script_step_14(STAGE_ROOM *wp);

void st19_event_script_step_16(STAGE_ROOM *wp);

void st19_w5a4_09_0c_pose_9(STAGE_OBJ *wp);

void st19_event_41_script_1_step_18(STAGE_ROOM *wp);

void st19_w5a4_0b_42_action_16(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_em63_tbl[];
void st19_em63_move(STAGE_OBJ *wp);

void st19_smoke_column_puff_main(STAGE_SPARK *wp);
void st19_smoke_column_puff_init(STAGE_SPARK *wp);

extern STAGE_OBJ_FUNC st19_smoke_column_puff_tbl[];
void st19_smoke_column_puff_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_homing_shot_tbl[];
void st19_homing_shot_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_w48_1b_variant_0_tbl[];
void st19_w48_1b_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_w48_1b_variant_tbl[];
void st19_w48_1b_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_w48_1b_variant_1_tbl[];
void st19_w48_1b_variant_1(STAGE_OBJ *wp);

extern STAGE_ROOM2_FUNC st19_event_41_tbl[];
void st19_event_41_run(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st19_w5a4_0a_42_action_tbl[];
void st19_w5a4_0a_42_main(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_w5a4_09_42_action_tbl[];
void st19_w5a4_09_42_main(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st19_w5a4_0b_42_action_tbl[];
void st19_w5a4_0b_42_main(STAGE_OBJ *wp);

void st19_event_script_step_8(STAGE_ROOM *wp);

void st19_event_script_step_11(STAGE_ROOM *wp);

extern uint8 st19_room_list_a38[];
void st19_room_list_open_a38(STAGE_ROOM *wp);

extern uint8 st19_room_list_a84[];
void st19_room_list_open_a84(STAGE_ROOM *wp);

extern uint8 st19_room_list_ddc[];
void st19_room_list_open_ddc(STAGE_ROOM *wp);

extern uint8 st19_room_list_e28[];
void st19_room_list_open_e28(STAGE_ROOM *wp);

void st19_boss_map_hit(STCOM_PL_WORK *arg0);

void st19_boss_wreck_start(STAGE_OBJ *wp);

void st19_em40_01_pose_1(STAGE_OBJ *wp);

void st19_em40_01_pose_2(STAGE_OBJ *wp);

void st19_em41_01_pose_1(STAGE_OBJ *wp);

void st19_em41_01_pose_2(STAGE_OBJ *wp);

void st19_event_script_step_15(STAGE_ROOM *wp);

void st19_w5a4_09_42_action_1(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_1(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_2(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_4(STAGE_OBJ *wp);

void st19_room1_script_0(STAGE_ROOM *wp);

void st19_event_41_script_1_step_16(STAGE_ROOM *wp);

extern uint8 st19_room3_list[];
void st19_room3_script_8(STAGE_ROOM *wp);

void st19_w5a4_0b_42_action_3(STAGE_OBJ *wp);

void st19_smoke_column_move(STAGE_OBJ *wp);

void st19_room1_script_9(STAGE_ROOM *wp);

void st19_entry_set_11fe4(uint8 arg0);

void st19_w5a4_09_42_action_0(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_0(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_0(STAGE_OBJ *wp);

void st19_pl_face2_update(void);
void st19_event_script_step_2(STAGE_ROOM *wp);

void st19_event_script_step_7(STAGE_ROOM *wp);

void st19_w5a4_09_42_action_8(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_9(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_10(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_17(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_13(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_7(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_3(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_15(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_14(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_3(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_4(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_5(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_6(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_2(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_11(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_10(STAGE_OBJ *wp);

void st19_w5a4_0b_42_action_12(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_4(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_5(STAGE_OBJ *wp);

void st19_w5a4_09_42_action_2(STAGE_OBJ *wp);

void st19_w5a4_0a_42_action_1(STAGE_OBJ *wp);

void st19_event_script_step_17(STAGE_ROOM *wp);

void st19_w5a4_09_42_action_11(STAGE_OBJ *wp);

void st19_event_script_step_0(STAGE_ROOM *wp);

extern STAGE_SLOT_FUNC *st19_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st19_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st19_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st19_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st19_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st19_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st19_room_script_tbl[];

extern sint8 *st19_face_eyes_tbl_14668[];
extern sint8 *st19_face_mouth_tbl_14690[];
// One script table for both the eyes and the mouth (st19_face_set_14fc4).
extern sint16 *st19_face_14fc4_tbl[];
extern sint8 *st19_face_mouth_tbl_16038[];
extern sint8 *st19_face_eyes_tbl_16060[];

extern STAGE_FACE8 st19_pl_face;
extern sint8 *st19_pl_eyes_tbl[];
extern sint8 *st19_pl_mouth_tbl[];
void st19_pl_face_set(sint32 index);
// A talking face kept in the stage data, not in a work slot.
extern STAGE_FACE st19_pl_face2;
extern sint8 *st19_pl_face2_eyes_tbl[];
extern sint8 *st19_pl_face2_mouth_tbl[];
void st19_pl_face2_eyes_set(sint32 index);
void st19_pl_face2_mouth_set(sint32 index);

void st19_boss_walk_end(ST19_OBJ *wp);

void st19_em63_action_1(ST19_OBJ *wp);

void st19_boss_wreck_wait(ST19_OBJ *wp);

void st19_twin_gun_wreck_wait(ST19_OBJ *wp);

void st19_em63_sound_step(ST19_OBJ *wp);
void st19_em63_action_2(ST19_OBJ *wp);

void st19_twin_gun_wreck_start(ST19_OBJ *wp);

void st19_boss_walk_stop(ST19_OBJ *wp);

void Gauge_close(ST19_OBJ *);
void st19_boss_wreck_slide(ST19_OBJ *wp);

void st19_twin_gun_wreck_fall(ST19_OBJ *wp);

extern sint16 *st19_face_139e4_eyes_tbl[];
extern sint16 *st19_face_139e4_mouth_tbl[];
void st19_face_set_139e4(void *wp, STAGE_FACE16 *face, sint32 index);
void st19_face_set_14fc4(STAGE_OBJ *wp, STAGE_FACE16 *face, sint32 index);

extern uint8 st19_w48_1b_prop_line_tbl[][2];

void st19_pl_face_update(STAGE_PL_VIEW *pl);

extern uint8 st19_exit_lock_ids[];
extern uint8 st19_exit_lock_tbl[][8];
void Sce_slot_list_clear(void);
void Sce_exit_lock_list(uint8 *ids, uint8 *flags);

sint32 Scr_height_check(void *wp);
uint8 st19_em63_in_rect(STCOM_SVECTOR a, STCOM_SVECTOR b, sint16 w, sint16 d);
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);

// The scene lines at which each trail starts and ends (value_C).
extern uint8 st19_w48_1b_trail_line_tbl[][2];

void Sce_slot_open_list(uint8 *list);
extern uint8 st19_room2_script_9_list[];

extern STAGE_FX_FUNC st19_w48_1f_emitter_tbl[];
extern STAGE_FX_FUNC st19_w48_1f_particle_tbl[];

extern uint8 st19_event_41_slots_1[];
void Close_WORK_5A4(void *wp);

// ROCK_NEO scalar declared as an array: GCC then keeps later struct loads after the stores.
extern sint16 st19_event_41_shake_tbl[];
STAGE_OBJ *Open_EM_WORK(void);

void st19_w48_1f_emitters_open(sint32 variant);
extern STAGE_FX *st19_w48_1f_emitters[];

extern uint8 st19_event_41_slots_0[];

void Sce_slot_close(sint32 flag);

extern STAGE_OBJ_FUNC st19_em40_01_pose_tbl[];

extern uint8 st19_event_camera[];
extern STAGE_ROOM2_FUNC st19_event_script[];
extern STAGE_SCRIPT_ENTRY st19_event_slot_tbl[];

extern STAGE_OBJ_FUNC st19_w5a4_09_0c_pose_tbl[];
void st19_face_update_13a2c(STAGE_OBJ *wp, STAGE_FACE16 *face);
extern STAGE_OBJ_FUNC st19_w5a4_0b_07_pose_tbl[];
void st19_face_update_15008(STAGE_OBJ *wp, STAGE_FACE16 *face);

void Sound_call(sint32 id, sint32 a1, sint32 a2);

extern STAGE_XYZ st19_w48_1b_trail_pos_tbl[];

extern STAGE_OBJ_FUNC st19_em41_01_pose_tbl[];

extern void *st19_room_layer_tbl[];
extern void *st19_room_spawn_tbl[];
extern void *st19_room_exit_tbl[];
extern uint8 st19_room_fog_tbl[][0x28];
extern uint8 st19_room_shade_tbl[][8];
extern sint32 st19_room_shade_idx[];

void st19_room_reset(void);

void Obj_pos_move(STCOM_SVECTOR *pos, STCOM_FIXED_VECTOR *fixed, sint32 angle, sint32 x, sint32 y,
                  sint32 z);

// STCOM_SPRITE's layout, with the direction the 0x10C-byte objects keep at +0x1C.
typedef struct
{
    uint32 mode_0;          // 00
    STCOM_COLOR color_4;    // 04
    sint16 pos_8[3];        // 08: x, y, z
    uint8 u_E;              // 0E
    uint8 v_F;              // 0F
    uint16 size_10;         // 10
    sint16 value_12;        // 12
    uint32 hit_14;          // 14
    sint32 value_18;        // 18
    STCOM_SVECTOR dir_1C;   // 1C
    STCOM_SVECTOR position; // 24
    uint8 reserved2C[8];    // 2C
} ST19_SPRITE;

typedef struct
{
    uint8 flags_0;          // 00: bit 0: done
    uint8 value_1;          // 01
    sint16 random_2;        // 02
    sint16 value_4;         // 04
    sint16 value_6;         // 06
    uint8 reserved08[2];    // 08
    sint16 value_A;         // 0A
    sint16 value_C;         // 0C
    sint8 value_E;          // 0E
    uint8 reserved0F[0x2D]; // 0F
} ST19_PART_D0;

// A 0x10C-byte work slot with a sprite at +0x88 (STCOM06_WORK's layout) and its state at +0xD0.
typedef struct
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
    sint8 byte_C;                           // 0C
    sint8 byte_D;                           // 0D
    sint8 byte_E;                           // 0E
    sint8 byte_F;                           // 0F
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    sint16 acc_z_50;                        // 50
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x24];                 // 64
    ST19_SPRITE sprite;                     // 88
    sint32 value_BC;                        // BC
    sint32 value_C0;                        // C0
    sint32 value_C4;                        // C4
    sint32 value_C8;                        // C8
    uint32 count_CC;                        // CC
    uint8 reservedD0[4];                    // D0
    STCOM_SVECTOR trail_D4[6];              // D4: the trail's points
    uint8 reserved104[8];                   // 104
} ST19_10C_B;

// ends when its emitter's routine does.
typedef struct ST19_SPARK ST19_SPARK;

struct ST19_SPARK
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
    ST19_SPARK *owner_2C;   // 2C
    uint8 reserved30[0x18]; // 30
};

STCOM_SVECTOR st19_homing_shot_aim(ST19_10C_B *wp);
void st19_homing_shot_charge(ST19_10C_B *wp);
void st19_smoke_column_emit(ST19_SPARK *wp);

ST19_SPARK *st19_smoke_column_open(STCOM_SVECTOR *pos, sint32 width, sint32 type, sint32 count,
                                   sint32 rise, uint8 hide);

// st19_smoke_column_open as the turret's caller saw it: retail passes no sixth argument there
// (st19_boss_damage), so that file's declaration had no prototype.
typedef ST19_SPARK *(*ST19_SPARK_NEW_FUNC)();
#define ST19_SPARK_NEW ((ST19_SPARK_NEW_FUNC)st19_smoke_column_open)

// Game_work's bytes at +0x78 as st19_em63_init reads them (through a pointer, so the address is
// built once; the word member lets GCC merge the two byte tests into one masked word load).
typedef struct
{
    sint8 value_0;    // 78
    uint8 value_1;    // 79: 0x19 here
    uint8 value_2;    // 7A
    uint8 reserved3;  // 7B
    sint32 reserved4; // 7C
} ST19_GAME_78;

// Sound_call2 as st19_em63_sound_step's file saw it: without a prototype, so the id goes
// unextended.
typedef void (*ST19_SOUND_CALL2_FUNC)();
#define ST19_SOUND_CALL2 ((ST19_SOUND_CALL2_FUNC)Sound_call2)

void st19_homing_shot_burst(ST19_10C_B *wp);

void st19_homing_shot_trail_draw(ST19_10C_B *wp);

void st19_homing_shot_init(ST19_10C_B *wp);

// An absolute value; the subtraction is written out again for the negative case.
#define ST19_ABS(x) ((x) >= 0 ? (x) : -(x))

// The block at +0x348 of an ST19_OBJ that keeps its home position (st19_em63_init).
typedef struct
{
    STCOM_SVECTOR pos_0;     // 348
    sint16 rot_8;            // 350
    uint8 reserved0A[2];     // 352
    uint8 *data_C;           // 354: ST19_OBJ's data_354
    uint8 *script_10;        // 358: ST19_OBJ's data_358
    uint8 flags_14;          // 35C
    uint8 hit_15;            // 35D: nonzero while its hit box is live (st19_em63_alert_check)
    uint16 timer_16;         // 35E: frames left in the script step
    sint32 value_18;         // 360: nonzero to stop
    sint16 x_1C;             // 364: the point it walks to
    sint16 z_1E;             // 366
    sint16 value_20;         // 368
    uint8 reserved22[0xA];   // 36A
    uint16 *sound_2C;        // 374: a sound script (id, frames)
    uint16 frames_30;        // 378
    uint8 reserved32[2];     // 37A
    uint32 hit_kind_34;      // 37C
    STCOM_SVECTOR hitpos_38; // 380
    sint32 hit_40;           // 388
} ST19_HOME;

// The homing shot (SHL kind 2, st19_homing_shot_move) the twin gun (st19_twin_gun_move) charges in
// front of a barrel and releases by setting value_C negative (st19_twin_gun_fire_homing).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 handler_4;                   // 04
    uint8 reserved05[7];               // 05
    sint8 value_C;                     // 0C
    uint8 value_D;                     // 0D
    uint8 reserved0E[6];               // 0E
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x38];            // 2C
    sint16 angle_64;                   // 64
    uint8 reserved66[0xA6];            // 66
} ST19_HELD;

// The block at +0x2C8 of an ST19_OBJ (st19_twin_gun_gun_reset reaches it through a pointer).
typedef struct
{
    uint8 reserved0[8];         // 2C8
    STCOM_SVECTOR pos_8;        // 2D0: a hit sphere's center (st19_twin_gun_main)
    STCOM_SVECTOR wheel_10[2];  // 2D8: the wheels' hit points
    sint32 hit_20[3][2];        // 2E8: [0] is cleared on setup (st19_twin_gun_init)
    uint8 reserved38[0x10];     // 300
    ST19_HELD *held_48;         // 310: the homing shot it charges (st19_twin_gun_fire_homing)
    STCOM_FIXED_VECTOR step_4C; // 314: a shell's step (st19_twin_gun_spray)
    STCOM_SVECTOR step_5C;      // 324: the same in halfwords
    sint16 life_64[2];          // 32C: by gun
    sint16 angle_68[2];         // 330
    sint16 timer_6C;            // 334
    sint16 value_6E;            // 336
    sint16 value_70;            // 338
    sint16 value_72;            // 33A
    uint8 reserved74[8];        // 33C
    uint16 timer_7C;            // 344
    uint8 reserved7E[3];        // 346
    uint8 state_81;             // 349
    uint8 flags_82;             // 34A
    uint8 value_83;             // 34B
    uint8 reserved84;           // 34C
    uint8 flags_85;             // 34D
    uint8 timer_86;             // 34E
    uint8 count_87;             // 34F: volleys fired
} ST19_SPIN;

// A STAGE_MATRIX_OBJ with its state bytes named (st19_w48_1b_variant_1_0).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 reserved03[5];    // 03
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 index_C;          // 0C
    uint8 value_D;          // 0D
    uint8 value_E;          // 0E
    uint8 value_F;          // 0F
    uint8 reserved10[8];    // 10
    STAGE_MATRIX matrix_18; // 18
    STCOM_SVECTOR pos_38;   // 38
    uint32 color_40;        // 40
} ST19_PROP;

// A 16-byte prop placement record (st19_w48_1b_prop_tbl, st19_w48_1b_variant_1_0).
typedef struct
{
    sint16 x, y, z;             // 0
    sint16 scale_6;             // 6
    sint16 rot_x, rot_y, rot_z; // 8
    uint8 variant_E[2];         // E
} ST19_PROP_REC;

extern ST19_PROP_REC st19_w48_1b_prop_tbl[];

// The block at +0x2E8 of an ST19_OBJ (st19_boss_move reaches it through a pointer).
// A hit record: damage in the low 24 bits (ST19_WHEEL_CTL, ST19_CTL).
typedef struct
{
    uint32 hit;   // damage (low 24 bits) and kind bits
    uint32 value; //
} ST19_WHEEL_HIT;

typedef struct
{
    ST19_SPARK *spark_0[2];     // 2E8: by gun
    ST19_SPARK *spark_8;        // 2F0: the body's
    STCOM_FIXED_VECTOR fixed_C; // 2F4: gun position (st19_boss_gun_aim); scale (st19_boss_missile)
    STCOM_SVECTOR pos_1C;       // 304: a hit sphere's center (st19_boss_main)
    STCOM_SVECTOR rot_24;       // 30C: a shell's rotation (st19_boss_missile)
    ST19_WHEEL_HIT hit_2C;      // 314: the body's
    ST19_WHEEL_HIT hit_34[3];   // 31C: [0] and [1] the guns'
    uint8 track_4C[0x10];       // 334: Search_Player_Init
    uint8 reserved5C[0xC];      // 344
    sint16 turn_68[4];          // 350: by gun
    sint16 life_70[4];          // 358: by gun
    sint16 random_78;           // 360: a new random number every frame
    uint8 reserved7A;           // 362
    uint8 flags_7B;             // 363: 4 when it should move on (st19_boss_choose_cell)
    sint8 timer_7C;             // 364
    uint8 count_7D;             // 365
    sint8 gun_7E;               // 366: which gun aims
    uint8 cell_7F;              // 367: where it stands (a row of st19_boss_cell_tbl)
    uint8 turn_80;              // 368
    uint8 turn_frac_81;         // 369
    uint8 sound_on_82;          // 36A: the turret's sound has played (st19_boss_wreck_spark)
} ST19_CTL;

extern ST19_OBJ_FUNC st19_boss_tbl[];

// The twin gun as it rides its owner (st19_twin_gun_realign): its target and the target's fixed
// position.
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
    sint32 value_10;                        // 10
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
    uint8 reserved2A8[0x20];                // 2A8
    uint8 trail_2C8[0x40];                  // 2C8: ST19_FOLLOW_CTL's start (st19_twin_gun_follow)
    void *owner_308;                        // 308: the object that spawned it
    uint8 reserved30C[8];                   // 30C
    STCOM_FIXED_VECTOR fixed_314;           // 314
    STCOM_SVECTOR target_324;               // 324
    uint8 reserved32C[0x1D];                // 32C
    uint8 value_349;                        // 349
    uint8 reserved34A[3];                   // 34A
    uint8 flags_34D;                        // 34D
    uint8 reserved34E[0x72];                // 34E
} ST19_FOLLOWER;

STAGE_OBJ *Obj_id_work(sint32 id);
sint32 Scr_height_check(void *wp);
uint8 st19_em63_in_rect(STCOM_SVECTOR a, STCOM_SVECTOR b, sint16 w, sint16 d);
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);

void st19_entry_set(sint32 index, uint8 arg1);

// ROCK_NEO's room-entry request Room_entry from +8 (0x800C3560; the same fields as ROOM_ENTRY's)
// through its literal address: GCC then keeps the stores in order with the loads from the stack
// table.
typedef struct
{
    sint16 dest_x;      // 0
    sint16 dest_y;      // 2
    sint16 dest_z;      // 4
    uint8 reserved6[4]; // 6
    sint16 rot;         // A
    sint8 mode;         // C
    sint8 flags15;      // D
    uint8 stage;        // E
    uint8 room;         // F
    uint8 fade_in;      // 10
    uint8 fade_out;     // 11
} ST19_ENTRY_REQ;

#define ST19_ENTRY_REQ_PTR ((ST19_ENTRY_REQ *)0x800C3560)

extern ST19_OBJ_FUNC st19_twin_gun_tbl[];

// An object that walks to the points of st19_boss_cell_pos_tbl (st19_boss_walk).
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
    sint32 value_10;                        // 10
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
    uint8 reservedA5;                       // A5
    uint8 step_flag_A6;                     // A6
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
    uint8 reserved2A8[0x40];                // 2A8
    uint8 ctl_2E8[0x20];                    // 2E8: ST19_CTL's start (st19_boss_turn)
    void *owner_308;                        // 308: the object that spawned it
    STCOM_SVECTOR target_30C;               // 30C
    uint8 reserved314[0x30];                // 314
    sint32 dist_344;                        // 344
    sint32 dist_prev_348;                   // 348
    uint8 reserved34C[0x17];                // 34C
    uint8 flags_363;                        // 363
    uint8 reserved364[3];                   // 364
    uint8 point_367;                        // 367
    uint8 reserved368[0x58];                // 368
} ST19_MOVER;

extern sint16 st19_boss_cell_pos_tbl[][2]; // points on the floor (x, z)

// A 16-byte spawn point of the falling-debris effect (st19_w48_1f_spawns, st19_w48_1f_emitter).
typedef struct
{
    sint16 x, y, z;     // 0
    uint8 reserved6[2]; // 6
    sint8 w_8;          // 8
    sint8 dx_9;         // 9: per-frame step
    sint8 dy_A;         // A
    sint8 dz_B;         // B
    sint8 dw_C;         // C
    sint8 mask_x_D;     // D: random part of the step
    sint8 mask_y_E;     // E
    sint8 mask_z_F;     // F
} ST19_DEBRIS_REC;

extern ST19_DEBRIS_REC st19_w48_1f_spawns[];

// The block at +0x2C8 of ST19_WHEELS: the twin gun's two guns' sparks, hit points, hit records and
// life (the fields' "wheel" is the gun: shells fire from it, and it breaks off on its own).
typedef struct
{
    ST19_SPARK *spark_0[2];      // 2C8: by wheel
    uint8 reserved08[8];         // 2D0
    STCOM_SVECTOR wheel_10[2];   // 2D8
    ST19_WHEEL_HIT hit_20[4];    // 2E8: [1] and [2] the wheels'
    void *owner_40;              // 308: the object that spawned it
    uint8 reserved44[0x8];       // 30C
    STCOM_FIXED_VECTOR fixed_4C; // 314
    uint8 reserved5C[6];         // 324
    sint16 life_62[3];           // 32A: [1] and [2] the wheels'
    sint16 wheel_68;             // 330
    sint16 wheel_6A;             // 332
} ST19_WHEEL_CTL;

// The twin gun (st19_twin_gun_wreck_main): its two guns' hit points at +0x2D8 and +0x2E0.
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
    sint32 value_10;                        // 10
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
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180[24];            // 180: joint positions
    uint8 reserved240[8];                   // 240
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x20];                // 2A8
    ST19_WHEEL_CTL ctl;                     // 2C8
    uint8 reserved334[0x8C];                // 334
} ST19_WHEELS;

typedef void (*ST19_WHEELS_FUNC)(ST19_WHEELS *wp);

extern ST19_WHEELS_FUNC st19_twin_gun_wreck_tbl[];
void st19_twin_gun_damage(ST19_WHEELS *wp);

// The center of the box em63 may not enter (st19_em63_box_block).
extern STCOM_SVECTOR st19_em63_block_pos[];

// st19_em63_block_pos as st19_em63_box_block passes it: a plain object (not an array element)
// whose type was still incomplete when it was declared, so GCC does not take the 8-byte struct
// for small data. Each word of the by-value argument then gets its own address register, and CSE
// keeps them relative to one saved register (halves at 0 and 4 through s3, 2 and 6 absolute). The
// calls go through a view of st19_em63_in_rect that takes this type.
typedef struct ST19_BOX ST19_BOX;
#ifdef PORT
#define st19_em63_block_pos_S (*(ST19_BOX *)st19_em63_block_pos) // native: the same object
#else
extern ST19_BOX st19_em63_block_pos_S __asm__("st19_em63_block_pos");
#endif
struct ST19_BOX
{
    sint16 x, y, z, pad;
};
uint8 st19_em63_in_rect_box(ST19_BOX a, STCOM_SVECTOR b, sint16 w, sint16 d)
    __asm__("st19_em63_in_rect");

// The twin gun once wrecked, throwing sparks from its joints (st19_twin_gun_wreck_spark).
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
    sint32 value_10;                        // 10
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
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180[24];            // 180: joint positions
    uint8 reserved240[8];                   // 240
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x60];                // 2A8
    void *owner_308;                        // 308: the object that spawned it
    uint8 reserved30C[0x18];                // 30C
    STCOM_SVECTOR spark_324;                // 324: the last spark's offset from its joint
    uint8 reserved32C[8];                   // 32C
    sint16 timer_334;                       // 334
    uint8 reserved336[0x10];                // 336
    uint8 random_346;                       // 346: a new random number every frame
    uint8 reserved347[0x79];                // 347
} ST19_SPARKER;

// Where a spark appears: a joint and an offset from it (st19_twin_gun_spark_tbl).
typedef struct
{
    uint8 joint_0;       // 0
    uint8 reserved1;     // 1
    STCOM_SVECTOR ofs_2; // 2
} ST19_SPARK_REC;

extern ST19_SPARK_REC st19_twin_gun_spark_tbl[];

typedef struct
{
    uint8 flags_0;          // 00: bit 0: done
    uint8 value_1;          // 01
    uint16 random_2;        // 02
    sint16 value_4;         // 04
    sint16 value_6;         // 06
    sint16 value_8;         // 08
    sint16 value_A;         // 0A
    sint16 value_C;         // 0C
    uint8 value_E;          // 0E
    uint8 reserved0F;       // 0F
    sint16 dx_10;           // 10
    sint16 dy_12;           // 12
    sint16 dz_14;           // 14
    uint8 reserved16[0x26]; // 16
} ST19_PART_D0_B;

// A 0x10C-byte work slot with a sprite at +0x88 (STCOM06_WORK's layout) and its state at +0xD0.
typedef struct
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
    sint8 byte_C;                           // 0C
    sint8 byte_D;                           // 0D
    sint8 byte_E;                           // 0E
    sint8 byte_F;                           // 0F
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    sint16 acc_z_50;                        // 50
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x24];                 // 64
    ST19_SPRITE sprite;                     // 88
    sint32 value_BC;                        // BC
    sint32 value_C0;                        // C0
    sint32 value_C4;                        // C4
    sint32 value_C8;                        // C8
    uint32 count_CC;                        // CC
    ST19_PART_D0_B part_D0;                 // D0
} ST19_10C_C;

// A 0x10C-byte slot's six screen points at +0xD4 (st19_homing_shot_fly projects them, st19_homing_shot_trail_draw
// draws them).
typedef struct
{
    uint32 xy_0; // 0
    uint32 z_4;  // 4
} ST19_SXYZ;

typedef struct
{
    uint8 reserved00[0xD4]; // 00
    ST19_SXYZ point_D4[6];  // D4
    uint8 reserved104[0x8]; // 104
} ST19_TRAIL_B;

// st19_homing_shot_charge_draw's 24 spiral sparks: each one flies for 16 frames from its start, spiraling out.
typedef struct
{
    sint16 start_0;  // 0: count_CC when it appears
    sint16 radius_2; // 2
    uint16 angle_4;  // 4
    sint16 height_6; // 6
} ST19_SPIRAL;

extern uint32 st19_homing_shot_damage_tbl[];
extern uint32 st19_homing_shot_atari_tbl[];
void st19_homing_shot_fly(ST19_10C_B *wp);
extern ST19_SPIRAL st19_homing_shot_spark_tbl[24];
void st19_homing_shot_charge_draw(ST19_10C_C *wp);
void st19_homing_shot_burst_draw(ST19_10C_C *wp);

// A ROCK_NEO record per kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8; // 08: life, in 64ths
    uint8 reserved09;
    uint8 power_A; // 0A: the hit kind
    uint8 life_B;  // 0B: a gun's life, in sixteenths
    uint8 life_C;  // 0C: life, in sixteenths
} ST19_KIND;

extern ST19_KIND **Em_param_tbl;
extern uint8 st19_twin_gun_box[];
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);

extern uint8 st19_em63_start_script[];
// em63's record per variant: three groups of four action scripts (data_C picks one at random;
// calm at 0, alert at 0x10, after value_388 bit 27 at 0x20), then st19_em63_range_tbl.
extern uint8 st19_em63_script_tbl[][0x38];
extern uint8 st19_em63_box[];
// Set by em63 opened in stage 0x19 room 3: it then also collides with the box at
// st19_em63_block_pos.
extern uint8 st19_em63_block_check;
void st19_em63_main(ST19_OBJ *wp);

// The smoke a broken gun gives off (st19_twin_gun_damage): st19_smoke_column_open's width,
// type, count and rise.
typedef struct
{
    uint8 width;  // 0
    uint8 type;   // 1
    sint16 count; // 2
    sint32 rise;  // 4
} ST19_SPARK_ARGS;

extern ST19_SPARK_ARGS st19_twin_gun_smoke_args;
extern ST19_SPARK_ARGS st19_boss_spark_args; // a turret's (st19_boss_damage)

// Four bytes per joint of a turret, from +0xF8 (st19_boss_damage).
typedef struct
{
    uint8 value_0;      // 0
    uint8 reserved1[2]; // 1
    sint8 hide_3;      // 3: -1 once the joint's gun is destroyed
} ST19_TURRET_PART;

// The 0x3C0-byte slot of the boss (st19_boss_move, EM kind 0x42), a walking gun turret: its two
// guns sit at joints 4 and 7, its missile launchers at 2 and 5.
typedef struct
{
    sint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 reserved02[6];               // 02
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    sint8 owner_C;                     // 0C: the object it is mounted on
    uint8 reserved0D[7];               // 0D
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    STAGE_FIXED vel_xy_44;             // 44
    uint8 reserved48[0xC];             // 48
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x12];            // 5C
    sint16 life_6E;                    // 6E
    uint8 reserved70[3];               // 70
    sint8 hit_kind_73;                 // 73: the kind it deals on contact
    uint8 reserved74[0xC];             // 74
    uint32 dist_80;                    // 80: squared distance to the player
    uint8 reserved84[0x22];            // 84
    uint8 step_flag_A6;                // A6
    sint8 step_ctl_A7;                 // A7
    uint8 reservedA8[4];               // A8
    uint8 anim_AC;                     // AC
    uint8 anim_prev_AD;                // AD
    uint8 reservedAE[0x16];            // AE
    STCOM_SVECTOR view_pos_C4;         // C4: a copy of its position (View_check_ang)
    uint8 reservedCC[0x2C];            // CC
    ST19_TURRET_PART part_F8[14];      // F8: by joint
    uint8 reserved130[0x50];           // 130
    STCOM_SVECTOR joint_180[8];        // 180
    uint8 reserved1C0[0x128];          // 1C0
    ST19_CTL ctl;                      // 2E8
    uint8 reserved36C[0x54];           // 36C
} ST19_TURRET;

// The 0x10C-byte slot (Open_SHL_WORK) of a turret's shell (st19_boss_gun_fire).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 reserved03;                  // 03
    uint8 handler_4;                   // 04
    uint8 reserved05[0xA];             // 05
    uint8 value_F;                     // 0F
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    sint16 speed_44;                   // 44
    sint16 speed_46;                   // 46
    sint16 speed_48;                   // 48
    uint8 reserved4A[0x1A];            // 4A
    sint16 angle_64;                   // 64
    uint8 reserved66[0xA6];            // 66
} ST19_SHELL;

void Obj_target_vel_set(void *wp, STCOM_SVECTOR *target, sint32 speed);

extern STAGE_SCRIPT_ENTRY st19_event_41_slots_2[];
extern uint8 st19_event_41_camera_0[];
extern STAGE_ROOM2_FUNC st19_event_41_script_0[];
extern uint8 st19_event_41_camera[];
extern STAGE_ROOM2_FUNC st19_event_41_script_1[];
void Sound_se_stop_all(void);
void Sce_script_timer_clear(void);


// The twin gun's block at +0x2C8 while it turns with its owner (st19_twin_gun_follow).
typedef struct
{
    uint8 reserved0[0x4C];       // 2C8
    STCOM_FIXED_VECTOR fixed_4C; // 314
    STCOM_SVECTOR target_5C;     // 324: the point behind the owner
    sint16 reserved64[4];        // 32C
    sint16 count_6C;             // 334: frames since it started following
    uint8 reserved6E[6];         // 336
    sint16 speed_74;             // 33C: turn speed
    sint16 value_76;             // 33E
    uint8 reserved78[8];         // 340
    uint8 stage_80;              // 348: the next entry of st19_twin_gun_turn_frame_tbl
} ST19_FOLLOW_CTL;

extern sint16 st19_twin_gun_turn_speed_tbl[]; // the turn speed from each stage
extern sint16 st19_twin_gun_turn_frame_tbl[]; // the frame each stage starts

uint32 View_check_ang(void *wp, void *other, STCOM_SVECTOR *range, STCOM_FIXED_VECTOR *out,
                      sint32 angle);

// The cells the boss can move to (st19_boss_choose_cell): four neighbours by direction, 0xFF for
// none.
extern uint8 st19_boss_cell_tbl[][4];

extern uint8 st19_em63_return_script[];
// In st19_em63_script_tbl's records: the range st19_em63_in_rect checks.
extern sint16 st19_em63_range_tbl[][0x1C];

extern ST19_OBJ_FUNC st19_em63_action_tbl[];

void st19_em63_alert_check(ST19_OBJ *wp);

uint8 st19_em63_box_block(ST19_OBJ *wp);

void Solid_set(void *wp, sint32 a1, sint32 a2, sint32 a3);

extern uint8 st19_em63_alert_script[]; // the script it runs on spotting the player
extern uint8 st19_em63_hit_script[];

// Where the boss's smoke comes from: a joint and an offset (st19_boss_spark_tbl, by random number).
typedef struct
{
    uint8 joint_0;          // 0
    uint8 reserved1;        // 1
    STCOM_SVECTOR offset_2; // 2
} ST19_SMOKE;

extern ST19_SMOKE st19_boss_spark_tbl[];

void Sce_script_next(void);

void Map_obj_remove(sint32 id);

extern uint8 st19_boss_box[];

// An ST19_OBJ's block at +0x2E8.
#define ST19_OBJ_CTL(wp) ((ST19_CTL *)&(wp)->reserved2E6[2])

// Where the twin gun's shells start and their heading (st19_twin_gun_volley_tbl, by volley).
typedef struct
{
    sint16 x;     // 0
    sint16 y;     // 2
    sint16 z;     // 4
    uint16 angle; // 6
} ST19_GUN;

extern ST19_GUN st19_twin_gun_volley_tbl[];

// An ST19_OBJ's joint points from +0x180.
#define ST19_OBJ_JOINT(wp) ((STCOM_SVECTOR *)&(wp)->value_180)

void st19_w48_1b_trail_draw(ST19_TRAIL *wp);

void st19_boss_damage(ST19_TURRET *wp);

extern uint8 st19_event_weapon_save; // weapon_right_no while the scene runs (st19_event_run)

extern uint8 st19_event_weapon_left_save; // and weapon_left_no

void Sce_file_read(sint32 arg0, sint32 arg1, sint32 arg2);

// An ST19_OBJ's joint matrices from +0x1E8 (st19_twin_gun_fire_homing).
#define ST19_OBJ_MATRIX(wp) ((STAGE_MATRIX *)((uint8 *)(wp) + 0x1E8))

sint32 Muku_elevation(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);

sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);

void st19_face_eyes_set_14668(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);

void st19_face_mouth_set_14690(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);

void st19_face_update_146b8(STAGE_OBJ *wp, STAGE_FACE *face);

extern ST19_OBJ_FUNC st19_twin_gun_aim_tbl[]; // by value_349

extern ST19_OBJ_FUNC st19_twin_gun_turn_tbl[]; // by routine_1

extern ST19_OBJ_FUNC st19_twin_gun_spray_tbl[]; // by value_34B

// Joint rotations in the scratchpad that the model code reads (st19_twin_gun_main: the guns at
// joints 1 and 3; st19_boss_main: the guns at joints 3 and 6).
#define ST19_SP_ROT ((STCOM_SVECTOR *)0x1F800130)

typedef void (*ST19_TURRET_FUNC)(ST19_TURRET *wp);

extern ST19_TURRET_FUNC st19_boss_action_tbl[]; // by routine_1

extern ST19_TURRET_FUNC st19_boss_wreck_tbl[]; // by routine_1 (st19_boss_wreck_main)

extern ST19_TURRET_FUNC st19_boss_gun_tbl[]; // by ctl.count_7D


extern uint16 st19_em63_sound_tbl[][2]; // sound scripts: (id, frames) pairs

void st19_face_mouth_set_16038(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);

void st19_face_eyes_set_16060(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);

void st19_face_update_16088(STAGE_OBJ *wp, STAGE_FACE *face);

#endif
