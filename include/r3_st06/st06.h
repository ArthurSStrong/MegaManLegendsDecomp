#ifndef ST06_H
#define ST06_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom05.h"

// The block at +0x2C8 of the object whose parts (0x10C slots, by variant) it shows: a bit per part
// still standing, and the part that is lit (variant * 2, plus 1 while lit).
typedef struct
{
    STCOM_SVECTOR origin_0; // 00: where the shot started (st06_em2e_init)
    uint32 hit_8;           // 08: filled by Set_Atari
    sint32 value_C;         // 0C
    uint32 mask_10;         // 10
    uint32 lit_14;          // 14
} ST06_PARTS;

// Scene_work (ROCK_NEO's SCENE_WORK) as the villagers' script handlers read it: routine_0 is zero
// once the scene has ended, sub_no_9 counts its cuts, sub_frame_1C is compared signed.
typedef struct
{
    uint8 routine_0;     // 00
    uint8 reserved01[8]; // 01
    uint8 sub_no_9;      // 09
    uint8 reserved0A[0x12];
    sint32 sub_frame_1C; // 1C
} ST06_SCENE;

// Player_work's joint positions (ROCK_NEO's SVECTOR pos_3a8[15]).
#define ST06_PL_JOINT ((STCOM_SVECTOR *)&STAGE_PL_BYTE(0x3A8))

// The 0x3C0-byte slot of st06_em2e_move's family: a shot that flies from parts_2C8.origin_0 along
// dir_44, leaving a part (st06_em2e_segment_open) at every step.
typedef struct
{
    sint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 reserved04[4];               // 04
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B: steps flown
    uint8 reserved0C[4];               // 0C
    sint32 value_10;                   // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    STCOM_SVECTOR position_prev;       // 2C
    uint8 reserved34[0x10];            // 34
    STCOM_SVECTOR dir_44;              // 44: a unit vector (4096)
    uint8 reserved4C[8];               // 4C
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x1C];            // 5C
    void *box_78;                      // 78
    uint8 reserved7C[0x2B];            // 7C
    sint8 step_ctl_A7;                 // A7
    uint8 reservedA8[0xB0];            // A8
    STCOM_SVECTOR_W scale;             // 158
    STCOM_MATRIX matrix_160;           // 160
    uint8 reserved180[0x20];           // 180
    STCOM_SVECTOR pos_1A0;             // 1A0: its hit box's center
    uint8 reserved1A8[0x120];          // 1A8
    ST06_PARTS parts_2C8;              // 2C8
    uint8 reserved2E0[0xE0];           // 2E0
} ST06_BEAM;

// A view of STAGE_OBJ with the fields r3_st06's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    uint8 value_4;   // 04
    uint8 value_5;   // 05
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
        struct
        {
            uint8 byte_C; // 0C
            uint8 byte_D; // 0D
        } ub;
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
    sint32 value_64;                        // 64
    uint8 reserved68[0x6];                  // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    uint8 reserved7C[0x4];                  // 7C
    sint32 dist_80;                         // 80
    uint8 reserved84[0x4];                  // 84
    void *model_88;                         // 88
    sint32 value_8C;                        // 8C
    sint32 value_90;                        // 90
    sint32 value_94;                        // 94
    uint8 *anim_98;                         // 98
    sint32 value_9C;                        // 9C
    sint32 value_A0;                        // A0
    uint8 frame_A4;                         // A4
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    sint32 value_A8;                        // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[0x2];                  // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    sint32 value_B4;                        // B4
    sint32 value_B8;                        // B8
    uint8 reservedBC[0x20];                 // BC
    sint32 value_DC;                        // DC
    uint8 reservedE0[0x1C];                 // E0
    uint8 value_FC;                         // FC
    uint8 reservedFD[0x3];                  // FD
    STAGE_PART part_100[12];                // 100
    uint8 reserved130[0x18];                // 130
    sint8 value_148[4];                     // 148
    uint8 reserved14C[0xC];                 // 14C
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x20];                // 160
    sint16 value_180;                       // 180
    sint16 value_182;                       // 182
    uint8 reserved184[0x2];                 // 184
    STAGE_PAL pal[24];                      // 186
    uint8 reserved246[0x2];                 // 246
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x20];                // 2A8
    ST06_PARTS parts_2C8;                   // 2C8
    uint8 reserved2E0[0x48];                // 2E0
    sint32 value_328;                       // 328
    uint16 value_32C;                       // 32C
    sint16 value_32E;                       // 32E
    sint32 value_330;                       // 330
    sint32 value_334;                       // 334
    uint8 reserved338[0x8];                 // 338
    sint32 value_340;                       // 340
    sint32 value_344;                       // 344
    uint16 value_348;                       // 348
    sint16 value_34A;                       // 34A
    sint32 value_34C;                       // 34C
    uint8 reserved350[0x2];                 // 350
    sint16 value_352;                       // 352
    sint32 value_354;                       // 354
    uint8 reserved358[0x8];                 // 358
    sint32 value_360;                       // 360
    sint32 value_364;                       // 364
    sint16 value_368;                       // 368
    sint16 value_36A;                       // 36A
    uint8 value_36C;                        // 36C
    uint8 reserved36D[0xBB];                // 36D
    sint32 value_428;                       // 428
    sint32 value_42C;                       // 42C
    sint32 value_430;                       // 430
    uint8 reserved434[0x4];                 // 434
    sint16 value_438;                       // 438
    sint16 value_43A;                       // 43A
    sint16 value_43C;                       // 43C
    uint8 reserved43E[0x2];                 // 43E
    uint16 value_440;                       // 440
    sint16 value_442;                       // 442
    sint32 value_444;                       // 444
    sint32 value_448;                       // 448
    sint16 value_44C;                       // 44C
    uint16 value_44E;                       // 44E
    uint8 reserved450[0x8];                 // 450
    sint32 value_458;                       // 458
    sint32 value_45C;                       // 45C
    uint8 reserved460[0x8];                 // 460
    uint8 track_468[0x10];                  // 468: Search_Player_Init
    uint8 reserved478[0x8];                 // 478
    sint32 value_480;                       // 480
    sint32 value_484;                       // 484
    sint32 value_488;                       // 488
    sint32 value_48C;                       // 48C
    uint8 reserved490[0x10];                // 490
    sint32 value_4A0;                       // 4A0
    sint32 value_4A4;                       // 4A4
    uint8 reserved4A8[0x8];                 // 4A8
    sint32 value_4B0;                       // 4B0
    sint32 value_4B4;                       // 4B4
    sint32 value_4B8;                       // 4B8
    sint32 value_4BC;                       // 4BC
    sint16 value_4C0;                       // 4C0
    uint16 value_4C2;                       // 4C2
    sint32 value_4C4;                       // 4C4
    uint16 value_4C8;                       // 4C8
    uint8 reserved4CA[0x2];                 // 4CA
    sint32 value_4CC;                       // 4CC
    uint8 reserved4D0[0x10];                // 4D0
    STAGE_FACE face;                        // 4E0
} ST06_OBJ;

typedef void (*ST06_OBJ_FUNC)(ST06_OBJ *wp);

// A view of STAGE_10C with the fields r3_st06's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 value_4;                     // 04
    uint8 value_5;                     // 05
    uint8 value_6;                     // 06
    uint8 value_7;                     // 07
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    uint8 value_C;                     // 0C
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
    sint32 vel_xy_44;                  // 44
    sint32 vel_z_48;                   // 48
    sint16 acc_x_4C;                   // 4C
    sint16 acc_y_4E;                   // 4E
    uint16 acc_z_50;                   // 50
    uint8 reserved52[0x2];             // 52
    STCOM_SVECTOR rotation;            // 54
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
    uint8 reserved7C[0x4];             // 7C
    sint32 dist_80;                    // 80
    uint8 reserved84[0x4];             // 84
    sint32 value_88;                   // 88
    STAGE_MATRIX matrix_8C;            // 8C
    STCOM_SVECTOR position_AC;         // AC
    sint32 color_B4;                   // B4
    ST06_BEAM *owner_B8;               // B8
    uint8 reservedBC[0x10];            // BC
    sint32 x_CC;                       // CC
    sint32 y_D0;                       // D0
    sint32 z_D4;                       // D4
    uint8 reservedD8[0x4];             // D8
    sint16 radius_DC;                  // DC
    sint16 angle_DE;                   // DE
    sint16 speed_E0;                   // E0
    uint8 reservedE2[0x1A];            // E2
    uint8 value_FC;                    // FC
    uint8 reservedFD[0xF];             // FD
} ST06_10C;

typedef void (*ST06_10C_FUNC)(ST06_10C *wp);

// A view of STAGE_FX with the fields r3_st06's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    uint8 value_4;   // 04
    uint8 value_5;   // 05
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
} ST06_FX;

typedef void (*ST06_FX_FUNC)(ST06_FX *wp);

void st06_em2e_state_1(STAGE_OBJ *wp);

void st06_room1_script_2(STAGE_ROOM *wp);

sint32 st06_room2_first_script(void);

void st06_event_0f_script_1_step_0(void);

void st06_event_0f_script_1_step_1(void);

void Sce_script_next(void);
void st06_script_next(void);

void st06_em28_02_close(STAGE_OBJ *wp);

void st06_em2a_01_close(STAGE_OBJ *wp);

void st06_em2f_idle(STAGE_OBJ *wp);

void st06_em32_01_idle(STAGE_OBJ *wp);

void st06_w5a4_0d_01_close(STAGE_OBJ *wp);

extern STAGE_REC st06_event_task_tbl[];
void st06_event_task_stop(uint8 index);

void st06_stcom36_script_run_1a38(void);

void st06_shl16_close(STAGE_OBJ *wp);

void st06_stcom36_script_run_2124(void);

void st06_script_38a4_step_1(STAGE_ROOM *wp);

void st06_event_12_script_1_step_9(STAGE_ROOM *wp);

void st06_event_12_script_1_step_10(STAGE_ROOM *wp);

void st06_event_12_script_1_step_12(STAGE_ROOM *wp);

void st06_em2e_close(STAGE_OBJ *wp);

void st06_event_59_script_step_2(STAGE_ROOM *wp);

// The two objects st06_em_pair_open spawns ([1] is also reached as st06_em_pair_1).
extern STAGE_OBJ *st06_em_pair[];
extern sint32 st06_em_pair_1;
void st06_em_pair_close(void);

void st06_em2e_state_2(STAGE_OBJ *wp);

extern STAGE_ROOM2_FUNC st06_event_0f_tbl[];
void st06_event_0f_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st06_event_10_tbl[];
void st06_event_10_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st06_event_12_tbl[];
void st06_event_12_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st06_event_1b_tbl[];
void st06_event_1b_run(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st06_em05_05_variant_0_tbl[];
void st06_em05_05_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em05_05_variant_1_tbl[];
void st06_em05_05_variant_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em0b_variant_tbl[];
void st06_em0b_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em14_01_variant_1_tbl[];
void st06_em14_01_variant_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em14_01_variant_0_tbl[];
void st06_em14_01_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em14_02_variant_0_tbl[];
void st06_em14_02_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em24_03_tbl[];
void st06_em24_03_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em25_04_variant_0_tbl[];
void st06_em25_04_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em25_04_variant_1_tbl[];
void st06_em25_04_variant_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em26_04_variant_1_tbl[];
void st06_em26_04_variant_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em26_04_variant_0_tbl[];
void st06_em26_04_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em2e_tbl[];
void st06_em2e_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em2d_variant_tbl[];
void st06_em2d_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_w50_0a_tbl[];
void st06_w50_0a_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_em3f_variant_tbl[];
void st06_em3f_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_crab_mgr_tbl[];
void st06_crab_mgr_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_eve07_tbl[];
void st06_eve07_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_eve08_tbl[];
void st06_stcom34_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_shl10_tbl[];
void st06_shl10_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st06_shl16_tbl[];
void st06_shl16_move(STAGE_OBJ *wp);

void st06_event_0b_init(STAGE_ROOM *wp);
void st06_event_0b_main(STAGE_ROOM *wp);
void st06_event_0b_run(STAGE_ROOM *wp);

void st06_event_11_script_step_1(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st06_em32_01_tbl[];
void st06_em32_01_move(STAGE_OBJ *wp);

void st06_event_12_script_1_step_3(STAGE_ROOM *wp);

extern sint32 st06_eve07_frame;
void st06_eve07_init(STAGE_OBJ *wp);

void st06_event_59_script_step_4(STAGE_ROOM *wp);

void st06_em14_0b_variant_0(STAGE_OBJ *wp);

void st06_em25_0b_variant_0(STAGE_OBJ *wp);

void st06_actor_anim_d(STAGE_OBJ *wp);

void st06_actor_anim_f(STAGE_OBJ *wp);

extern uint32 st06_obj_bits;
void st06_objs_end(void);

void st06_event_12_script_1_step_5(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st06_em2d_variant_0_tbl[];
void st06_em2d_variant_0(STAGE_OBJ *wp);

void st06_room5_script_0(STAGE_ROOM *wp);

void st06_entry_set(uint8 arg0);

void st06_em05_05_talk(STAGE_OBJ *wp);

void st06_em14_01_talk(STAGE_OBJ *wp);

void st06_em25_04_talk(STAGE_OBJ *wp);

void st06_em26_04_talk(STAGE_OBJ *wp);

void st06_entry_set_6a44(sint16 arg0, sint16 arg1, sint16 arg2, sint16 arg3);

void st06_event_10_step_3(STAGE_ROOM *wp);

void st06_em2f_walk_in(STAGE_OBJ *wp);

void st06_event_11_script_step_3(STAGE_ROOM *wp);

void st06_event_11_script_step_2(STAGE_ROOM *wp);

void st06_event_59_flag_mask(STAGE_ROOM *wp);
sint32 st06_event_59_flag_index(void);

void st06_event_13_script_0_step_11(STAGE_ROOM *wp);

void st06_event_13_script_0_step_14(STAGE_ROOM *wp);

void st06_event_13_script_0_step_15(STAGE_ROOM *wp);

void st06_event_13_script_0_step_18(STAGE_ROOM *wp);

void st06_event_13_script_0_step_20(STAGE_ROOM *wp);

void st06_event_13_script_1_step_5(STAGE_ROOM *wp);

void st06_event_13_script_0_step_11_5548(STAGE_ROOM *wp);

void st06_event_13_script_0_step_14_5730(STAGE_ROOM *wp);

void st06_event_13_script_0_step_15_57b8(STAGE_ROOM *wp);

void st06_event_13_script_0_step_18_5a68(STAGE_ROOM *wp);

void st06_event_13_script_0_step_20_5b8c(STAGE_ROOM *wp);

void st06_event_12_script_1_step_2(STAGE_ROOM *wp);

// The lights st06_event_59_step_4 adds, one for each of flags 0x243, 0x244 and 0x245.
extern sint16 st06_event_59_light_0;
extern sint16 st06_event_59_light_1;
extern sint16 st06_event_59_light_2;
void st06_event_59_step_4(STAGE_ROOM *wp);

void st06_event_13_script_0_step_12(STAGE_ROOM *wp);

void st06_event_13_script_0_step_12_55d0(STAGE_ROOM *wp);

void st06_event_13_script_0_step_17(STAGE_ROOM *wp);

void st06_event_13_script_0_step_17_59a0(STAGE_ROOM *wp);

void st06_event_12_script_1_step_7(STAGE_ROOM *wp);

extern STAGE_FX_FUNC st06_smoke_plume_init_tbl[];
extern STAGE_FX_FUNC st06_smoke_plume_main_tbl[];
extern STAGE_SLOT_FUNC *st06_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st06_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st06_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st06_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st06_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st06_w50_kind_tbl[];

// Used by functions still in assembly (types from their accesses).
extern sint32 Moji_amount_input;
extern uint8 Room_work_1;
extern uint8 D_800989FD;
extern sint16 Sin_tbl[];
extern sint16 Pl_demo_pad[];
extern uint8 D_80100474[];
extern sint32 st06_room_shade_idx[];
// Map cells the room-0 scripts test with Scr_cell_attr (0x4B) to pick which objects to end.
extern uint8 st06_room0_cell_pos_0[];
extern uint8 st06_room0_cell_pos_1[];
extern uint8 st06_room0_cell_pos_2[];
extern uint8 st06_exit_lock_ids[];
extern uint8 st06_exit_lock_tbl[][8];
// A record st06_em_open spawns an object from: kind, handler, variant, a word for +0xC, and the
// position with the angle in pad.
typedef struct
{
    uint8 reserved0;     // 00
    uint8 kind_1;        // 01
    uint8 handler_2;     // 02
    uint8 reserved3;     // 03
    uint8 variant_4;     // 04
    uint8 reserved5[3];  // 05
    sint32 value_8;      // 08
    STCOM_SVECTOR pos_C; // 0C
} ST06_SPAWN;

// em25 and em14, the pair st06_em_pair_open spawns (handlers 0x0B; after flag 0x2C, the
// _2c set).
extern ST06_SPAWN st06_em_pair_spawn[];
extern STAGE_ROOM2_FUNC st06_event_0b_script_0[];
extern STAGE_ROOM2_FUNC st06_event_0b_script_1[];
extern STAGE_ROOM2_FUNC st06_event_0d_script[];
extern uint8 st06_event_0d_camera[];
// A group of objects st06_objs_open spawns: how many, then their 0x14-byte spawn records (the first
// byte is the scene slot).
typedef struct
{
    uint32 count_0;
    uint8 (*list_4)[0x14];
} ST06_SPAWN_GROUP;

extern ST06_SPAWN_GROUP st06_obj_group_tbl[];
extern ST06_SPAWN st06_event_0f_slots[];
extern uint8 st06_event_0f_camera_0[];
extern STAGE_ROOM2_FUNC st06_event_0f_script_0[];
extern uint8 st06_event_0f_camera_1[];
extern STAGE_ROOM2_FUNC st06_event_0f_script_1[];
extern uint8 st06_event_10_slots[];
// Per room variant (st06_event_10_step_1): the room data, its script table and the file to load.
extern uint8 *st06_event_10_camera[];
extern STAGE_ROOM2_FUNC *st06_event_10_script[];
extern uint32 st06_event_10_xa_tbl[];
extern ST06_SPAWN st06_event_11_slots_0[];
extern ST06_SPAWN st06_event_11_slots_1[];
extern uint8 st06_event_11_camera[];
extern STAGE_ROOM2_FUNC st06_event_11_script[];
extern ST06_SPAWN st06_event_12_slots_0[];
extern STAGE_SCRIPT_ENTRY st06_event_12_slots_1[];
extern uint8 st06_event_12_slots_2[];
extern uint8 st06_event_12_camera_0[];
extern uint8 st06_event_12_camera_1[];
extern STAGE_ROOM2_FUNC st06_event_12_script_0[];
extern STAGE_ROOM2_FUNC st06_event_12_script_1[];
extern uint8 st06_event_12_layer_0;
extern uint16 st06_event_12_layer_0_20;
extern uint16 st06_event_12_layer_0_22;
// A room model's flags and two values, as st06_event_12_script_1_step_6 copies them into models 1
// to 4.
typedef struct
{
    uint8 flags_0;   // 0
    uint8 reserved1; // 1
    sint16 value_2;  // 2
    sint16 value_4;  // 4
} ST06_MODEL_INIT;

extern ST06_MODEL_INIT st06_event_12_layer_1[];
extern ST06_SPAWN st06_event_13_slots[];
extern ST06_SPAWN st06_em_pair_spawn_2c[];
extern uint8 st06_event_13_camera_0[];
extern uint8 st06_event_13_camera_1[];
extern STAGE_ROOM2_FUNC st06_event_13_script_0[];
extern STAGE_ROOM2_FUNC st06_event_13_script_1[];
extern uint8 st06_event_1a_slots[][0x14];
extern uint8 st06_event_1a_camera[];
extern STAGE_ROOM2_FUNC st06_event_1a_script[];
// Where st06_event_59_script_step_1 puts the player, by the event's routine_6.
typedef struct
{
    sint32 x, y, z;
    sint32 angle;
} ST06_PL_START;

extern ST06_PL_START st06_event_59_pl_starts[];
extern ST06_SPAWN st06_event_59_slots[];
extern uint8 *st06_event_59_camera_tbl[];
extern STAGE_ROOM2_FUNC st06_event_59_script[];
extern STAGE_ROOM2_FUNC st06_event_59_script_loop[];
extern uint8 st06_event_62_camera[];
extern STAGE_SCRIPT_ENTRY st06_event_62_slots[];
extern STAGE_ROOM2_FUNC st06_event_62_script[];
extern uint8 st06_em05_05_box[];
extern uint8 st06_em14_00_box[];
extern uint8 st06_em14_01_box[];
extern uint8 st06_em14_02_box[];
extern uint8 st06_em14_0b_box[];
extern uint8 st06_em20_box[];
extern uint8 st06_em23_box[];
extern STCOM_SVECTOR st06_em23_path_tbl[][10]; // each variant's path points (ST06_CRAB_CTL's rec_0)
extern uint8 st06_em24_03_box2[];
extern uint8 st06_em24_03_box[];
// Walk targets by value_D, the turn speed in pad (st06_em24_03_action_3).
extern STCOM_SVECTOR st06_em24_03_target_tbl[];
extern STCOM_SVECTOR st06_em24_03_look_pos;
extern uint32 st06_em24_03_range_tbl[]; // squared arrival distances by value_D
extern uint8 st06_em25_02_box[];
extern uint8 st06_em25_04_box[];
extern uint8 st06_em25_0b_box[];
extern uint8 st06_em26_04_box[];
extern uint8 st06_em28_02_box[];
extern uint8 st06_em2a_01_box[];
// An animation and its argument for EM_Char_Set, by routine (st06_em2d_variant_0_state_8).
typedef struct
{
    uint8 anim_0;    // 0
    uint8 arg_1;     // 1
    uint8 loops_2;   // 2: how often to play it (st06_em2d_variant_0_state_1)
    uint8 reserved3; // 3
} ST06_ANIM;

extern ST06_ANIM st06_em2d_anim_tbl[];
// When st06_em2d_cue_update's object starts and stops blinking: a scene (0xFF ends the list)
// and its frame.
typedef struct
{
    uint8 scene_0;   // 0
    uint8 reserved1; // 1
    sint16 frame_2;  // 2
} ST06_CUE;

extern ST06_CUE st06_em2d_cue_tbl[];
extern uint8 st06_w5a4_0d_01_box[];
// the point the crab family heads for (st06_w5a4_0d_01_action_6)
extern STCOM_SVECTOR st06_w5a4_0d_01_target_pos;
extern sint16 st06_w5a4_0d_01_area;
extern sint16 st06_w5a4_0d_01_area_z;
extern sint16 st06_w5a4_0d_01_area_w;
extern sint16 st06_w5a4_0d_01_area_d;
extern uint16 st06_w5a4_0d_01_pitch_tbl[];
extern uint8 st06_w5a4_0d_01_homing_fire_joint_tbl[];
// Where each of the seven crabs starts (st06_crab_mgr_reset): a word for +0xC and the position,
// with the angle in pad.
typedef struct
{
    uint8 flags_0;       // 00
    uint8 kind_1;        // 01: for +2
    uint8 value_2;       // 02: for +4
    uint8 variant_3;     // 03
    sint32 value_4;      // 04
    STCOM_SVECTOR pos_8; // 08
} ST06_CRAB_START;

extern ST06_CRAB_START st06_crab_open_tbl[]; // the crabs' first spawn (st06_crab_mgr_open)
extern ST06_CRAB_START st06_crab_start_tbl[];
extern STCOM_SVECTOR st06_eve08_pos_tbl[];
extern uint8 st06_boat_box[];
extern uint16 st06_boat_sway_tbl[];
extern STCOM_FIXED_VECTOR st06_shl10_scale; // the scale
// A leg of st06_shl29_move's route: where it ends along the heading, then the turn per frame
// (0 ends).
typedef struct
{
    sint16 limit_0; // 0
    sint16 turn_2;  // 2
} ST06_LEG;

extern ST06_LEG st06_shl29_path_tbl[];
// Where each of st06_smoke_plume_init's particle columns starts.
extern STCOM_SVECTOR st06_smoke_plume_src_tbl[];
extern uint16 st06_smoke_plume_alt_y_tbl[];
extern uint8 st06_event_1b_cam_moved;
extern sint16 st06_em05_05_talk_angle;
extern sint32 D_8012BA24;
extern sint32 D_8012BA28;
extern sint16 st06_em14_01_talk_angle;
extern sint16 st06_em14_02_talk_angle;
extern sint32 D_8012BA44;
extern sint32 D_8012BA48;
extern STCOM_FIXED_VECTOR st06_em24_03_origin;
extern sint32 D_8012BA64;
extern sint32 D_8012BA68;
extern sint16 st06_em25_04_talk_angle;
extern sint32 D_8012BA7C;
extern sint32 D_8012BA80;
extern sint16 st06_em26_04_talk_angle;
extern sint16 st06_w5a4_0b_circle_angle;
extern uint16 st06_crab_alive;
extern uint8 st06_crab_kills;
extern uint8 st06_crab_shot_count; // crabs killed by the player's shots
extern STCOM_EFFECT *st06_eve08_effects[]; // six effect slots
extern sint32 st06_eve08_life[];
// Sixteen particle positions per column (st06_smoke_plume_init).
extern STCOM_SVECTOR st06_smoke_plume_puffs[][16];
// st06_objs[3] and [4] at their own labels.
extern STAGE_OBJ *st06_objs_3;
extern STAGE_OBJ *st06_objs_4;
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern sint32 D_80164008[];

void st06_em2e_segment_close(ST06_BEAM *wp, sint32 arg1);

void st06_w5a4_0d_01_action_0(ST06_OBJ *wp);

void st06_em32_01_return_start(ST06_10C *wp);

void st06_w5a4_0b_pose_10(ST06_OBJ *wp);

extern ST06_OBJ_FUNC st06_w5a4_0d_01_tbl[];
void st06_w5a4_0d_01_move(ST06_OBJ *wp);

void st06_event_59_script_step_0(STAGE_ROOM *wp);

void st06_em_pair_open(ST06_SPAWN *rec);
void st06_room1_script_0(STAGE_ROOM_WORK *wp);

void st06_event_10_step_2(STAGE_ROOM *wp);

extern ST06_OBJ_FUNC st06_em2f_tbl[];
void st06_em2f_move(ST06_OBJ *wp);

void st06_event_12_step_2(STAGE_ROOM *wp);

extern sint16 *st06_face_eyes_tbl[];
extern sint16 *st06_face_mouth_tbl[];

void st06_face_set(void *wp, STAGE_FACE16 *face, sint32 index);

void Close_WORK_50(void *wp);

void st06_em_open(ST06_SPAWN *rec);
extern ST06_SPAWN st06_em14_02_spawn[];
extern void *st06_event_task_func_tbl[];

extern void *st06_room_layer_tbl[];
extern void *st06_room_spawn_tbl[];
extern void *st06_room_exit_tbl[];
extern uint8 st06_room_fog_tbl[][0x28];
extern uint8 st06_room_shade_tbl[][8];

void Sound_key_off_voice(sint32 voice);
void Close_WORK_5A4(void *wp);
void Sce_flag_off(sint32 flag);
void Sce_light_add(sint32 arg);
void Draw_dist_far(void);
void st06_room_reset(void);

// A 0x20-byte control block of ST06_ACTOR (at +0x348 and +0x368).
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
} ST06_ACTOR_CTL;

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
    STCOM_SVECTOR accel_4C;                 // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    void *box_78;                           // 78: a motion table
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
    uint8 reservedCC[0x30];                 // CC
    uint8 mesh_FC;                          // FC
    uint8 reservedFD[0x5B];                 // FD
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x18];                // 188
    STCOM_SVECTOR pos_1A0;                  // 1A0: a hit box's center
    uint8 reserved1A8[0x128];               // 1A8
    uint32 hit_2D0;                         // 2D0: kind bits in the top byte
    uint8 reserved2D4[0x60];                // 2D4
    uint16 kind_334;                        // 334: or'd into the hit's kind bits
    uint8 reserved336[2];                   // 336
    STCOM_SVECTOR hit_pos_338;              // 338
    uint32 hit_340;                         // 340: filled by Set_Atari
    uint8 reserved344[4];                   // 344
    ST06_ACTOR_CTL ctl;                     // 348
    ST06_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST06_ACTOR;

typedef void (*ST06_ACTOR_FUNC)(ST06_ACTOR *wp);

// A 0x10C-byte work slot as this stage's own objects use it (STCOM05_WORK's layout, with the hit
// record at +0xBC).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 path_no_C;                        // 0C
    sint8 turn_left_D;                      // 0D
    sint8 value_E;                          // 0E
    sint8 value_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    sint16 acc_x_4C;                        // 4C
    sint16 acc_y_4E;                        // 4E
    sint16 acc_z_50;                        // 50
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR_W rotation;               // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 turn_64;                         // 64
    uint8 reserved68[6];                    // 68
    sint16 value_6E;                        // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    void *box_78;                           // 78
    uint8 reserved7C[0x10];                 // 7C
    STCOM_MATRIX matrix;                    // 8C
    STCOM_SVECTOR pos_AC;                   // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    sint32 hit_BC;                          // BC: hit result bits
    uint8 reservedC0[0xC];                  // C0
    sint32 speed_CC;                        // CC
    uint8 reservedD0[0x3C];                 // D0
} ST06_10C_B;

extern STAGE_ROOM_FUNC st06_first_script_tbl[];
extern STAGE_ROOM_FUNC *st06_room_script_tbl[];
void st06_room_script(void);
extern ST06_ACTOR_FUNC st06_em25_02_variant_tbl[];
void st06_em25_02_move(ST06_ACTOR *wp);
void st06_em25_04_walk(STAGE_OBJ *wp);
void st06_em26_04_walk(STAGE_OBJ *wp);
extern STAGE_ACTOR_FUNC st06_em28_02_tbl[];
void st06_em28_02_move(STAGE_ACTOR *wp);
extern STAGE_ACTOR_FUNC st06_em2a_01_tbl[];
void st06_em2a_01_move(STAGE_ACTOR *wp);
void st06_em42_01_main(STAGE_OBJ *wp);
extern STAGE_OBJ_FUNC st06_w5a4_0b_pose_tbl[];
void st06_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face);
void st06_w5a4_0b_move(STAGE_OBJ *wp);
void st06_shl29_matrix_set(ST06_10C_B *wp, sint16 scale);
void st06_em05_05_walk(STAGE_OBJ *wp);
void st06_em0b_variant_0(STAGE_OBJ *wp);
extern ST06_ACTOR_FUNC st06_em14_00_variant_tbl[];
void st06_em14_00_move(ST06_ACTOR *wp);
void st06_em14_01_walk(STAGE_OBJ *wp);

sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
extern STCOM_FIXED_VECTOR st06_stcom04_cam_target_12a60;
sint32 st06_stcom04_talk_check_12a60(ST06_ACTOR *wp);

extern STCOM_FIXED_VECTOR st06_stcom04_cam_target_d8a4;
sint32 st06_stcom04_talk_check_d8a4(ST06_ACTOR *wp);

void st06_em26_04_talk_check(ST06_ACTOR *wp);
void st06_em05_05_talk_check(ST06_ACTOR *wp);
void st06_em14_01_talk_check(ST06_ACTOR *wp);
void st06_em14_02_talk_check(ST06_ACTOR *wp);

extern ST06_ACTOR_FUNC st06_em25_04_variant_tbl[];

extern ST06_ACTOR_FUNC st06_em26_04_variant_tbl[];
void st06_em26_04_move(ST06_ACTOR *wp);
void st06_em26_04_turn_back(ST06_ACTOR *wp);
extern ST06_ACTOR_FUNC st06_em05_05_variant_tbl[];
void st06_em05_05_move(ST06_ACTOR *wp);
void st06_em05_05_turn_back(ST06_ACTOR *wp);
extern ST06_ACTOR_FUNC st06_em14_01_variant_tbl[];
void st06_em14_01_move(ST06_ACTOR *wp);
void st06_em14_01_turn_back(ST06_ACTOR *wp);

void st06_em05_05_variant_1_init(ST06_ACTOR *wp);
void st06_em05_05_face_player(ST06_ACTOR *wp);
void st06_em14_01_variant_1_init(ST06_ACTOR *wp);
void st06_em14_01_face_player(ST06_ACTOR *wp);
void st06_em14_02_variant_0_init(ST06_ACTOR *wp);

extern STAGE_PL_SCRIPT_FUNC st06_event_1a_pl_pose_tbl[];

extern STAGE_PL_SCRIPT_FUNC st06_event_62_pl_pose_tbl[];
void st06_event_62_pl_update(STAGE_PL_SCRIPT *wp);

extern STAGE_SPAWNED *st06_objs[];
void st06_obj_end(sint8 index);

void st06_em23_explosion_open(STCOM_SVECTOR *pos);

extern STCOM_FIXED_VECTOR st06_em25_0b_cam_target;
sint32 st06_em25_0b_talk_start(ST06_ACTOR *wp);

void st06_em26_04_face_player(ST06_ACTOR *wp);

extern STCOM_FIXED_VECTOR st06_em14_0b_cam_target;
sint32 st06_em14_0b_talk_start(ST06_ACTOR *wp);

sint32 Scr_height_check(void *wp);

void st06_em25_0b_model_init(ST06_ACTOR *wp);

extern ST06_ACTOR_FUNC st06_em42_01_tbl[];
void st06_em42_01_move(ST06_ACTOR *wp);
void st06_em14_0b_model_init(ST06_ACTOR *wp);

// A ROCK_NEO record per object kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;   // 08: in units of 8 or 16
    uint8 limit_9;  // 09: a damage threshold (st06_w5a4_0d_01_damage)
    uint8 power_A;  // 0A
    uint8 damage_B; // 0B: Map_obj_hit_damage's amount (st06_w5a4_0d_01_action_5)
} ST06_KIND;

extern ST06_KIND **Em_param_tbl;

void st06_event_13_script_0_step_19_5af0(STAGE_ROOM *wp);

void st06_room4_script_1(STAGE_ROOM *wp);
void st06_event_13_script_0_step_10_54a8(STAGE_ROOM *wp);

void st06_em2a_01_init(ST06_ACTOR *wp);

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
    STCOM_SVECTOR accel_4C;                 // 4C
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
    ST06_ACTOR_CTL ctl;                     // 348
    ST06_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST06_ACTOR_B;

void st06_em42_01_init(ST06_ACTOR_B *wp);

// The control block at +0x328 of this stage's own 0x3C0-byte enemies (st06_em20_init and
// st06_em23_init set them up); its tail differs by kind.
typedef struct
{
    STAGE_OBJ *owner_0;       // 328
    uint16 flags_4;           // 32C
    uint16 random_6;          // 32E: a new random number every frame
    sint16 timer_8;           // 330
    sint16 timer_A;           // 332
    uint16 kind_C;            // 334: or'd into the hit's kind bits
    uint8 reservedE[2];       // 336
    STCOM_SVECTOR hit_pos_10; // 338
    sint32 hit_18;            // 340: damage in the low 24 bits, kind bits above
    sint32 value_1C;          // 344
    uint8 reserved20[0xC];    // 348
    sint32 value_2C;          // 354
    uint8 reserved30[8];      // 358
    union
    {
        uint32 dist;
        struct
        {
            sint16 lo;
            sint16 hi;
        } h;
    } u_38; // 360
    union
    {
        struct
        {
            sint8 reserved0;
            sint8 turn_1;           // 365
            STCOM_SVECTOR target_2; // 366
        } a;
        struct
        {
            STCOM_SVECTOR *rec_0; // 364: st06_em23_path_tbl[variant]
            uint8 reserved4[2];   // 368
            uint8 go_left_6;      // 36A
            uint8 spot_no_7;      // 36B
            uint8 spot_prev_8;    // 36C
        } b;
    } u_3C;                 // 364
    uint8 reserved48[0x50]; // 370
} ST06_CRAB_CTL;

// The block at +0x440 of st06_w5a4_0d_01_main's family: its flags, timers and three hit spheres
// (the body and joints 5 and 10).
typedef struct
{
    uint16 flags_0;  // 440
    sint16 random_2; // 442: a new random number every frame
    union
    {
        sint32 word;
        struct
        {
            sint16 timer_4; // 444
            sint16 hi;
        } h;
    } u_4; // 444
    union
    {
        sint32 word;
        struct
        {
            sint16 lo;
            sint16 timer_A; // 44A
        } h;
    } u_8;                             // 448
    uint16 timer_C;                    // 44C
    uint16 timer_E;                    // 44E
    STCOM_SVECTOR hit_pos_10;          // 450
    uint32 hit_18;                     // 458: filled by Set_Atari
    sint32 value_1C;                   // 45C
    uint8 reserved20[8];               // 460
    uint8 track_28[0x10];              // 468: Search_Player_Init
    STCOM_SVECTOR_W probe_38;          // 478: a point ahead (_obj_ahead_check), or a rotation
    STCOM_FIXED_VECTOR probe_fixed_40; // 480: or a scale (st06_w5a4_0d_01_homing_fire)
    STCOM_SVECTOR target_50;           // 490: the point it turns to
    STCOM_SVECTOR hit_pos_58;          // 498: joint 5
    uint32 hit_60;                     // 4A0
    sint32 value_64;                   // 4A4
    STCOM_SVECTOR hit_pos_68;          // 4A8: joint 10
    uint32 hit_70;                     // 4B0
    sint32 value_74;                   // 4B4
    sint32 ground_78;                  // 4B8: Scr_collision_check's result
    sint32 hit_7C;                     // 4BC: Scr_line_calc's result
    uint16 timer_80;                   // 4C0
    uint16 timer_82;                   // 4C2
    STAGE_OBJ *child_84;               // 4C4: st06_w5a4_0d_01_action_2
    uint16 count_88;                   // 4C8: times it has done the anim 4 move
    uint8 reserved8A[2];               // 4CA
    sint32 area_8C;                    // 4CC: Scr_cell_get's result
} ST06_CRAB_BODY;

// A 0x3C0-byte enemy slot of this stage (STAGE_OBJ's fields, then ST06_CRAB_CTL at +0x328).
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
        struct
        {
            uint8 byte_C; // 0C
            uint8 byte_D; // 0D
        } ub;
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
    sint32 value_64;                        // 64
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[0x8];                  // 70
    uint8 *box_78;                          // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80: squared distance to the player
    uint8 reserved84[4];                    // 84
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98: current animation frame
    uint8 reserved9C[0x8];                  // 9C
    uint8 frame_A4;                         // A4
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2: life_6E before this frame's hits
    uint8 reservedB4[0x10];                 // B4
    STCOM_SVECTOR view_pos_C4;              // C4
    uint8 reservedCC[0x34];                 // CC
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
    uint8 reserved308[0x20];                // 308
    ST06_CRAB_CTL ctl;                      // 328
    uint8 reserved3C0[0x80];                // 3C0
    ST06_CRAB_BODY body;                    // 440: st06_w5a4_0d_01_main's family
} ST06_CRAB;

extern ST06_CRAB *st06_crab_tbl[]; // the seven crabs

typedef void (*ST06_CRAB_FUNC)(ST06_CRAB *wp);

extern ST06_CRAB_FUNC st06_em20_action_tbl[];
extern ST06_CRAB_FUNC st06_em20_carry_tbl[];
extern ST06_CRAB_FUNC st06_em23_action_tbl[];
void st06_em20_carry(ST06_CRAB *wp);
void st06_em20_explosion_open(STCOM_SVECTOR *pos);
void st06_em20_action_set(ST06_CRAB *wp);
sint32 st06_em20_damage(ST06_CRAB *wp);
void st06_em23_action_0(ST06_CRAB *wp);
void st06_em23_height_follow(ST06_CRAB *wp);
void st06_em23_height_hold(ST06_CRAB *wp);
void st06_em23_action_set(ST06_CRAB *wp);
sint32 st06_em23_damage(ST06_CRAB *wp);
void Ride_clear(void *wp);
sint32 st06_em20_atari_set(ST06_CRAB *wp);
sint32 st06_em23_atari_set(ST06_CRAB *wp);
void st06_em20_carry_follow(ST06_CRAB *wp);
void st06_em23_shot_open(ST06_CRAB *wp);
sint32 View_check_center(void *a, void *b, STCOM_SVECTOR *size, STCOM_FIXED_VECTOR *out);
extern ST06_CRAB_FUNC st06_em20_tbl[];

// The scratchpad as the crab writes it: two angles its model's draw reads.
typedef struct
{
    uint8 reserved000[0x150]; // 000
    uint16 angle_150;         // 150
    uint8 reserved152[6];     // 152
    uint16 angle_158;         // 158
} ST06_SCRATCH;

#define ST06_SP ((ST06_SCRATCH *)0x1F800000)
extern ST06_CRAB_FUNC st06_em23_tbl[];
void Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);
sint32 SquareRoot0(sint32 v);
// The crabs pass only two arguments (retail leaves a2 as the call before left it).
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos);

// The 0x10C-byte slot st06_em23_shot_open spawns at the crab (kind 6: stcom06's emitter, like
// stcom15's STCOM15_SHOT).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 reserved04[4];               // 04
    uint32 routine_8;                  // 08: routine_0..3
    uint32 value_C;                    // 0C
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x38];            // 2C
    sint16 angle_64;                   // 64
    uint8 reserved66[0x36];            // 66
    sint32 speed_9C;                   // 9C
    sint32 rise_A0;                    // A0
} ST06_SHOT;

sint32 Scr_cell_attr(void *arg);

void st06_event_13_script_1_step_3(STAGE_ROOM *wp);

// A 0x3C0-byte slot with a halfword face at +0x4E0 and a byte at +0x10C (st06_w5a4_0b_pose_1).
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
    uint8 reserved101[0xB];                 // 101
    uint8 mesh_10C;                        // 10C
    uint8 reserved10D[3];                   // 10D
    uint8 value_110;                        // 110
    uint8 reserved111[7];                   // 111
    uint8 mesh_118;                        // 118
    uint8 reserved119[0x2F];                // 119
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
    uint8 ext_3C0[0x120];                   // 3C0
    STAGE_FACE16 face16_4E0;                // 4E0
} ST06_TALKER;

// STAGE_MATRIX_OBJ with its index bytes named (st06_w50_0a_init).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 index_C;          // 0C
    sint8 value_D;          // 0D
    uint8 reserved0E[6];    // 0E
    void *model_14;         // 14
    STAGE_MATRIX matrix_18; // 18
    STCOM_SVECTOR pos_38;   // 38
    uint32 color_40;        // 40
} ST06_MATRIX_OBJ;

STCOM_MATRIX *MulMatrix2(STCOM_MATRIX *m0, STCOM_MATRIX *m1);

// A slot that waits a number of frames before setting a scene flag (st06_crab_mgr_end).
typedef struct
{
    uint8 flags_0;       // 00
    uint8 reserved01[7]; // 01
    uint8 routine_0;     // 08
    uint8 routine_1;     // 09
    uint8 routine_2;     // 0A
    uint8 routine_3;     // 0B
    uint8 reserved0C[8]; // 0C
    sint32 timer_14;     // 14
} ST06_WAIT;

// The boat's state at +0xCC (st06_boat_move's object).
typedef struct
{
    uint16 flags_0;     // 00: bit 0 while it can be hit
    sint16 angle_2;     // 02
    sint16 wave_4;      // 04: index into Sin_tbl, 0 to 63
    uint8 reserved6[2]; // 06
    sint32 life_8;      // 08
    sint32 life_prev_C; // 0C
    sint32 hit_10;      // 10: from Set_Atari
} ST06_BOAT_CTL;

// A 0x10C-byte slot: the boat that bobs on the waves (st06_boat_move).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 timer_C;                          // 0C
    uint8 sway_D;                           // 0D
    uint8 reserved0E[2];                    // 0E
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x14];                 // 64
    uint8 *box_78;                          // 78
    uint8 reserved7C[0x10];                 // 7C
    STAGE_MATRIX matrix_8C;                 // 8C
    STCOM_SVECTOR position_AC;              // AC
    sint32 color_B4;                        // B4
    uint8 reservedB8[0x14];                 // B8
    ST06_BOAT_CTL ctl_CC;                   // CC
    uint8 reservedE0[0x2C];                 // E0
} ST06_BOAT;

typedef void (*ST06_BOAT_FUNC)(ST06_BOAT *wp, ST06_BOAT_CTL *ctl);

extern ST06_BOAT_FUNC st06_boat_tbl[];

extern STAGE_OBJ_FUNC st06_em14_02_variant_tbl[];

extern STAGE_ROOM_FUNC st06_event_0d_tbl[];

void st06_em26_04_variant_1_init(ST06_ACTOR *wp);

void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);

void st06_event_1a_step_0(STAGE_ROOM *wp);

// The block at +0x440 of a floating prop driven by the scene (st06_w5a4_0d_00_tbl's routines).
typedef struct
{
    sint16 count_0; // 0
    sint16 base_2;  // 2: its resting height
} ST06_FLOAT;

typedef void (*ST06_FLOAT_FUNC)(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST06_FLOAT *fl);

extern ST06_FLOAT_FUNC st06_w5a4_0d_00_tbl[];

extern STAGE_OBJ_FUNC st06_em14_0b_variant_tbl[];

extern STAGE_OBJ_FUNC st06_em25_0b_variant_tbl[];

extern ST06_ACTOR_FUNC st06_em24_03_action_tbl[];
sint32 st06_em24_03_talk_check(ST06_ACTOR *wp);

void st06_em24_03_main(ST06_ACTOR *wp);

void Sce_flag_select(sint32 id);

sint32 Scr_cell_get(STCOM_SVECTOR *pos);

sint32 Map_obj_life(sint32 cell);

void st06_em2d_cue_update(ST06_ACTOR *wp);

STAGE_OBJ *Open_WORK_5A4(void);

void Gauge_open(void *wp, sint32 a1, sint32 a2, sint32 a3, sint32 color);

sint32 Scr_line_calc(STCOM_SVECTOR *pos, STCOM_SVECTOR *prev, void *info, sint32 mask);

void Camera_return_set(void);

void st06_objs_open(sint8 index);

extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots

void Camera_return_set2(void);

void Sce_exit_lock(sint32 a0, sint32 a1, sint32 a2);

uint8 *Model_face_get(void *model, sint32 id);

// The same record layout as Em_param_tbl (st06_w5a4_0d_01_init).
extern ST06_KIND **Work_5A4_param_tbl;

extern ST06_CRAB_FUNC st06_w5a4_0d_01_action_tbl[];

void st06_w5a4_0d_01_main(ST06_CRAB *wp);

sint32 st06_w5a4_0d_01_area_check(ST06_CRAB *wp);

void Gauge_life_keep(void);

void Gauge_close(void *wp);

sint32 Map_obj_state_alive(sint32 area);

sint32 Player_atari_off(void);

sint32 st06_w5a4_0d_01_damage(ST06_CRAB *wp);

sint32 st06_w5a4_0d_01_homing_fire(ST06_CRAB *wp);

// A 0x10C-byte slot that st06_w5a4_0d_01_homing_fire throws: it homes on target_B8.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 work_id_1;        // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 reserved04[0x10]; // 04
    STCOM_SVECTOR position; // 14
    uint8 reserved1C[0x70]; // 1C
    STAGE_MATRIX matrix_8C; // 8C
    uint8 reservedAC[0xC];  // AC
    uint8 *target_B8;       // B8
    uint8 reservedBC[0x50]; // BC
} ST06_HOMER;

sint32 st06_w5a4_0d_01_obj_ahead_check(ST06_CRAB *wp);

sint32 st06_w5a4_0d_01_explosion_set(ST06_CRAB *wp);

sint32 Calc_distance_xz(sint16 *a, sint16 *b);

sint16 Muku_elevation(STCOM_SVECTOR *a, STCOM_SVECTOR *b, sint32 c, sint32 d);

void ApplyMatrix(STCOM_MATRIX *m, STCOM_SVECTOR *v, STCOM_FIXED_VECTOR *out);

void VectorNormalS(STCOM_FIXED_VECTOR *v0, STCOM_SVECTOR *v1);

sint32 st06_em2e_wall_check(ST06_BEAM *wp);
void st06_em2e_atari_set(ST06_BEAM *wp);
void st06_em2e_segment_open(ST06_BEAM *wp, uint8 index);

sint32 Map_obj_state_get(sint32 row, sint32 bit);

sint16 st06_em14_02_changes_check(void);

sint32 Money_check(sint32 a0);

void Money_add(sint32 a0, sint32 a1, sint32 a2);

void Moji_amount_set(sint32 price);

sint32 Scr_height_calc(STCOM_SVECTOR *pos, void *arg1, sint32 arg2, sint32 arg3);

// A 0x50-byte slot (Open_WORK_50) as st06_eve08_init starts it.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 value_4;          // 04
    uint8 reserved05[7];    // 05
    uint32 value_C;         // 0C
    uint8 reserved10[0x40]; // 10
} ST06_SLOT50;

// The 0x24-byte event slot of st06_stcom34_move's family (STAGE_EVENT with its fields named).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 reserved0A[0x12]; // 0A
    ST06_SLOT50 *slot_1C;   // 1C
    uint8 reserved20[4];    // 20
} ST06_EVENT;

sint32 st06_eve08_life_min(void);

void st06_eve08_effects_set(sint32 level);

void Gauge_life_alert(void);

void Gauge_life_auto_hide(void);

void st06_crab_part_open(ST06_CRAB *wp, sint16 slot, uint8 variant);

extern uint8 *st06_event_0b_camera_0;
extern uint8 *st06_event_0b_camera_1;
extern uint8 *st06_event_0b_camera_2;
extern uint8 *st06_event_0b_camera_3;

// STAGE_PL_SCRIPT with the talk target at +0x184 named (st06_event_62_pl_pose_0).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01[0xB];             // 01
    sint8 routine_C;                   // 0C
    sint8 routine_D;                   // 0D
    sint8 timer_E;                     // 0E
    uint8 reserved0F[0x5];             // 0F
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x158];           // 2C
    void *target_184;                  // 184
    uint8 reserved188[0x2A0];          // 188
    STCOM_FIXED_VECTOR fixed_428;      // 428
    STCOM_SVECTOR pos_438;             // 438
    sint16 demo_rot_x;                 // 440
    uint16 demo_rot_y;                 // 442
    sint16 demo_rot_z;                 // 444
    uint8 reserved446[0x2];            // 446
    uint8 demo_seq_no;                 // 448
} ST06_PL_SCRIPT;

void Sce_script_timer_clear(void);

void st06_event_task_set(uint8 index, uint8 kind);

void st06_event_task_clear(void);

void Message_event_clear(void);

void Sound_se_stop_all(void);

void Gauge_clear(void);

// A smoke puff's sprite packet (Billboard_alloc; stcom23's STCOM23_PACKET).
typedef struct
{
    uint32 tag_0;   // 00
    uint32 code_4;  // 04
    uint32 xy_8;    // 08
    uint32 uv_C;    // 0C: and the palette
    uint32 z_10;    // 10
    uint32 uv_14;   // 14: and the texture page
    uint32 size_18; // 18
    uint32 uv_1C;   // 1C
    uint32 pad_20;  // 20
    uint32 uv_24;   // 24
} ST06_PUFF;

ST06_PUFF *Billboard_alloc(void); // ROCK_NEO.EXE: a smoke puff packet

// The room-entry request Room_entry (ROCK_NEO's ROOM_ENTRY, stcom22's STCOM22_ENTRY; only the
// fields used here).
typedef struct
{
    uint8 reserved00[0x15]; // 00
    sint8 flags15;          // 15
    uint8 reserved16[2];    // 16
    uint8 fade_in;          // 18
    uint8 fade_out;         // 19
} ST06_ENTRY;

extern ST06_ENTRY Room_entry; // ROCK_NEO.EXE

void Sce_no_advance(void); // ROCK_NEO.EXE

void Camera_move_set(STCOM_FIXED_VECTOR *vec, sint32 arg1, sint32 arg2,
                     sint32 arg3); // ROCK_NEO.EXE: moves the camera

#endif
