#ifndef ST00_H
#define ST00_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom02.h"
#include "stage_common/gte.h"

// Palette slots in a work slot, eight bytes apart from +0x186 (STAGE_PAL with its +4 halfword).
typedef struct
{
    sint16 color;        // 0
    uint8 reserved02[2]; // 2
    uint16 value_4;      // 4
    uint8 reserved06[2]; // 6
} ST00_PAL;

// A view of STAGE_OBJ with the fields r3_st00's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    uint8 value_6;   // 06
    uint8 reserved7; // 07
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
    uint8 reserved50[0x4];                  // 50
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    union
    {
        sint32 word; // 64
        struct
        {
            sint16 value_64; // 64
            sint16 value_66; // 66
        } h;
    } u_64;
    uint8 reserved68[0x6];     // 68
    sint16 life_6E;            // 6E
    sint32 value_70;           // 70
    sint32 air_word_74;        // 74
    uint8 *box_78;             // 78
    uint8 reserved7C[0x4];     // 7C
    sint32 dist_80;            // 80
    uint8 reserved84[0x4];     // 84
    void *model_88;            // 88
    sint32 value_8C;           // 8C
    sint32 value_90;           // 90
    sint32 value_94;           // 94
    uint8 *anim_98;            // 98
    sint32 value_9C;           // 9C
    sint32 value_A0;           // A0
    sint32 value_A4;           // A4
    sint32 value_A8;           // A8
    uint8 anim_AC;             // AC
    uint8 anim_prev_AD;        // AD
    uint8 reservedAE[0x2];     // AE
    sint16 life_max_B0;        // B0
    sint16 life_prev_B2;       // B2
    sint32 value_B4;           // B4
    uint8 reservedB8[0x4];     // B8
    uint16 value_BC;           // BC
    uint8 reservedBE[0x2];     // BE
    sint32 value_C0;           // C0
    sint32 value_C4;           // C4
    uint8 reservedC8[0x8];     // C8
    sint32 value_D0;           // D0
    uint8 reservedD4[0x1C];    // D4
    sint32 value_F0;           // F0
    sint32 value_F4;           // F4
    sint32 value_F8;           // F8
    uint8 reservedFC[0x3];     // FC
    sint8 value_FF;            // FF
    STAGE_PART_S part_100[12]; // 100
    uint8 reserved130[0x18];   // 130
    sint8 value_148[4];        // 148
    uint8 reserved14C[0xC];    // 14C
    STCOM_SVECTOR_W scale;     // 158
    uint8 reserved160[0x20];   // 160
    sint16 value_180;          // 180
    uint16 value_182;          // 182
    sint16 value_184;          // 184
    ST00_PAL pal[24];          // 186
    uint8 reserved246[0x2];    // 246
    STAGE_MATRIX matrix_248;   // 248
    uint8 reserved268[0x20];   // 268
    STAGE_MATRIX matrix_288;   // 288
    uint8 reserved2A8[0xA0];   // 2A8
    uint16 value_348;          // 348
    uint16 value_34A;          // 34A
    sint32 value_34C;          // 34C
    sint32 value_350;          // 350
    uint8 reserved354[0x8];    // 354
    sint32 value_35C;          // 35C
    sint32 value_360;          // 360
    uint8 reserved364[0x6];    // 364
    uint16 value_36A;          // 36A
    uint8 track_36C[0x10];     // 36C: Search_Player_Init
    sint32 value_37C;          // 37C
    sint32 value_380;          // 380
    sint32 value_384;          // 384
    uint8 reserved388[0x158];  // 388
    STAGE_FACE face;           // 4E0
} ST00_OBJ;

typedef void (*ST00_OBJ_FUNC)(ST00_OBJ *wp);

// Scene_work's object slots from +0x24 as r3_st00's view.
typedef struct
{
    uint8 reserved00[0x24]; // 00
    ST00_OBJ *slot_24[32];  // 24
} ST00_SCENE_VIEW;

#define ST00_SCENE (*(ST00_SCENE_VIEW *)&Scene_work)

// A view of STAGE_10C with the fields r3_st00's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    sint16 value_4;                    // 04
    uint8 value_6;                     // 06
    uint8 reserved7;                   // 07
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
    sint32 slot_44;                    // 44
    sint32 vel_z_48;                   // 48
    uint16 acc_x_4C;                   // 4C
    uint16 acc_y_4E;                   // 4E
    uint8 reserved50[0x6];             // 50
    sint16 value_56;                   // 56
    sint32 value_58;                   // 58
    sint32 value_5C;                   // 5C
    sint32 value_60;                   // 60
    uint8 reserved64[0x2];             // 64
    sint16 value_66;                   // 66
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
    uint8 reservedB8[0x4];             // B8
    uint16 value_BC;                   // BC
    uint8 reservedBE[0x2];             // BE
    sint32 value_C0;                   // C0
    sint32 value_C4;                   // C4
    uint8 reservedC8[0x4];             // C8
    sint32 x_CC;                       // CC
    sint32 y_D0;                       // D0
    sint32 z_D4;                       // D4
    uint8 reservedD8[0x4];             // D8
    sint16 radius_DC;                  // DC
    sint16 angle_DE;                   // DE
    sint16 speed_E0;                   // E0
    uint8 reservedE2[0xE];             // E2
    sint32 value_F0;                   // F0
    sint32 value_F4;                   // F4
    sint32 value_F8;                   // F8
    uint8 reservedFC[0x3];             // FC
    uint8 value_FF;                    // FF
    uint8 reserved100[0x3];            // 100
    uint8 value_103;                   // 103
    uint8 reserved104[0x3];            // 104
    sint8 value_107;                   // 107
    uint8 value_108;                   // 108
    uint8 reserved109[0x2];            // 109
    uint8 value_10B;                   // 10B
} ST00_10C;

typedef void (*ST00_10C_FUNC)(ST00_10C *wp);

// A view of STAGE_FX with the fields r3_st00's own code uses named by offset (generated from the
// accesses; the objects differ, so a field may mean different things in different routines).
typedef struct
{
    uint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    sint16 value_4;  // 04
    uint8 flags_6;   // 06
    uint8 reserved7; // 07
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
} ST00_FX;

typedef void (*ST00_FX_FUNC)(ST00_FX *wp);

// The 12-byte slot table at 0x8015C008, loaded with the stage (ROCK_NEO's code_8003ac24 view).
typedef struct
{
    sint32 value_0;     // 0
    uint8 reserved4[8]; // 4
} ST00_SLOT;

#define ST00_SLOTS ((ST00_SLOT *)0x8015C008)

// A box: offsets and size in x and y (st00_trigger_inside_check). The room's boxes are lists of
// these (st00_trigger_room_tbl by room, ended by kind_0 -1); kind_0 picks the handler in
// st00_trigger_kind_tbl.
typedef struct
{
    sint8 kind_0;        // 0
    sint8 mes_no_1;       // 1: a message (st00_trigger_kind_3)
    sint8 x_2;           // 2
    sint8 y_3;           // 3
    uint16 w_4;          // 4
    uint16 h_6;          // 6
    sint8 state_8;       // 8: 1 once the player is inside (st00_trigger_kind_0)
    uint8 reserved09[3]; // 9
    sint16 timer_C;      // C: frames the player has stood inside (st00_trigger_kind_9)
    uint8 reserved0E[2]; // E
} ST00_BOX;

typedef void (*ST00_BOX_FUNC)(STAGE_MATRIX_OBJ *wp, ST00_BOX *box);

// A 0x5A4-byte slot holding two other slots at +0x514 and +0x518 (st00_puncher_close).
typedef struct
{
    uint8 reserved000[0x514]; // 000
    void *child_514;          // 514
    void *child_518;          // 518
} ST00_PAIR_OBJ;

void st00_w50_02_main_action_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_2_1(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_11_1(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_10_4(STAGE_OBJ *wp);

void st00_w50_03_variant_0_0_action_0(STAGE_OBJ *wp);

void st00_w50_07_state_7(STAGE_OBJ *wp);

void st00_w50_08_state_7(STAGE_OBJ *wp);

void st00_w50_08_state_8(STAGE_OBJ *wp);

void st00_jet_flame_blast_init(STAGE_OBJ *wp);

void st00_w50_03_variant_0_0_action_1(STAGE_OBJ *wp);

void st00_w50_03_variant_1_2_action_1(STAGE_OBJ *wp);

void st00_w50_03_variant_4_1_0(STAGE_OBJ *wp);

void st00_w50_03_variant_3_1_0(STAGE_OBJ *wp);

void st00_pouncer_close(STAGE_OBJ *wp);

void st00_em1f_close(STAGE_OBJ *wp);

void st00_bomb_thrower_close(STAGE_OBJ *wp);

void st00_puncher_arm_close(STAGE_OBJ *wp);

void st00_smoke_column_puff_close(STCOM_EFFECT *arg0);

void st00_w48_02_close(STCOM_EFFECT *arg0);

void st00_w48_03_close(STCOM_EFFECT *arg0);

void st00_w48_04_close(STCOM_EFFECT *arg0);

void st00_event_01_script_step_9(STAGE_ROOM *wp);

void st00_event_02_script_step_19(STAGE_ROOM *wp);

void st00_em0a_02_pose_1_4(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_0(STAGE_OBJ *wp);

void st00_event_02_script_step_16(STAGE_ROOM *wp);

void st00_w5a4_05_02_pose_8_2(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_1_1(STAGE_OBJ *wp);

void st00_w5a4_08_02_pose_1_2(STAGE_OBJ *wp);

void st00_event_01_script_step_2(STAGE_ROOM *wp);

void st00_event_01_script_step_4(STAGE_ROOM *wp);

void st00_script_step_0d04(STAGE_ROOM *wp);

void st00_event_01_script_step_15(STAGE_ROOM *wp);

void st00_event_01_script_step_16(STAGE_ROOM *wp);

void st00_event_02_script_step_2(STAGE_ROOM *wp);

void st00_event_02_script_step_3(STAGE_ROOM *wp);

void st00_event_02_script_step_6(STAGE_ROOM *wp);

void st00_event_02_script_step_20(STAGE_ROOM *wp);

void st00_event_02_script_step_13(STAGE_ROOM *wp);

void st00_event_03_script_step_0(STAGE_ROOM *wp);

void st00_event_03_script_step_4(STAGE_ROOM *wp);

void st00_event_03_script_step_9(STAGE_ROOM *wp);

void st00_w5a4_05_01_pose_1_2(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_4(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_8(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_9_1(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_10_1(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_12_3(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_1(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_10_2(STAGE_OBJ *wp);

void st00_event_01_script_step_8(STAGE_ROOM *wp);

void st00_em0a_02_pose_1_3(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_5(STAGE_OBJ *wp);

void st00_w50_02_main_action_1(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_10_1(STAGE_OBJ *wp);

void st00_w50_02_main_action_2(STAGE_OBJ *wp);

void st00_w50_08_state_3(STAGE_OBJ *wp);

void st00_smoke_column_puff_main(STAGE_SPARK *wp);
void st00_smoke_column_puff_init(STAGE_SPARK *wp);

void st00_event_01_script_step_13(STAGE_ROOM *wp);

void st00_w50_03_variant_1_1(STAGE_FX *wp);

void st00_event_02_script_step_4(STAGE_ROOM *wp);

void st00_event_02_script_step_14(STAGE_ROOM *wp);

void st00_event_02_script_step_22(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_1_tbl[];
void st00_w5a4_05_01_pose_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_6_tbl[];
void st00_w5a4_05_01_pose_6(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_7_tbl[];
void st00_w5a4_05_01_pose_7(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_9_tbl[];
void st00_w5a4_05_01_pose_9(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_10_tbl[];
void st00_w5a4_05_01_pose_10(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_12_tbl[];
void st00_w5a4_05_01_pose_12(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_2_tbl[];
void st00_w5a4_05_02_pose_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_8_tbl[];
void st00_w5a4_05_02_pose_8(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_03_pose_1_tbl[];
void st00_w5a4_05_03_pose_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_08_02_pose_1_tbl[];
void st00_w5a4_08_02_pose_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_08_02_pose_2_tbl[];
void st00_w5a4_08_02_pose_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_0_tbl[];
void st00_w50_03_variant_0(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_1_tbl[];
void st00_w50_03_variant_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_2_1_tbl[];
void st00_w50_03_variant_2_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_2_3_tbl[];
void st00_w50_03_variant_2_3(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_2_tbl[];
void st00_w50_03_variant_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_5_1_tbl[];
void st00_w50_03_variant_5_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_5_tbl[];
void st00_w50_03_variant_5(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_3_1_tbl[];
void st00_w50_03_variant_3_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_3_tbl[];
void st00_w50_03_variant_3(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_4_1_tbl[];
void st00_w50_03_variant_4_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_4_tbl[];
void st00_w50_03_variant_4(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_tbl[];
void st00_w50_03_main(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_trigger_tbl[];
void st00_trigger_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_07_tbl[];
void st00_w50_07_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w50_08_tbl[];
void st00_w50_08_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_smoke_column_puff_tbl[];
void st00_smoke_column_puff_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_eve01_tbl[];
void st00_eve01_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_eve03_tbl[];
void st00_eve03_move(STAGE_OBJ *wp);

void st00_event_02_script_step_9(STAGE_ROOM *wp);

void st00_em0a_02_init(STAGE_OBJ *wp);
void st00_em0a_02_move(STAGE_OBJ *wp);

void st00_em1d_02_move(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_11(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_6_2(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_4_start(ST00_OBJ *wp);
void st00_w5a4_05_01_pose_4_anim(STAGE_OBJ *wp);
void st00_w5a4_05_01_pose_4(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_9_2(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_10_2(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_12_2(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_0(STAGE_OBJ *wp);

void st00_w5a4_08_02_pose_1_0(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_3(STAGE_OBJ *wp);

void st00_w5a4_08_02_pose_2_0(STAGE_OBJ *wp);

void st00_w5a4_08_02_init(ST00_OBJ *wp);
void st00_w5a4_08_02_main(STAGE_OBJ *wp);
void st00_w5a4_08_02_move(STAGE_OBJ *wp);

void st00_w50_02_move(STAGE_OBJ *wp);

void st00_w5a4_08_03_main(STAGE_OBJ *wp);
void st00_w5a4_08_03_move(STAGE_OBJ *wp);

void st00_w50_07_state_6(STAGE_OBJ *wp);

void st00_jet_flame_puff(STAGE_OBJ *wp);
void st00_nop_18518(void);
void st00_jet_flame_3(STAGE_OBJ *wp);

typedef struct ST00_POINT_FX ST00_POINT_FX;
void st00_w48_09_puff(ST00_POINT_FX *wp);
void st00_w48_09_emitter(ST00_POINT_FX *wp);
void st00_w48_09_move(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_6(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_7_1(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_12_1(STAGE_OBJ *wp);

void st00_w50_03_variant_4_1_4(STAGE_FX *wp);

void st00_event_01_script_step_11(STAGE_ROOM *wp);

void st00_w5a4_05_01_pose_2_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_6_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_7_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_10_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_9_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_12_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_12_4(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_3_0(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_10_3(STAGE_OBJ *wp);

void st00_jet_flame_spark(STAGE_FX *wp);

void st00_event_01_script_step_5(STAGE_ROOM *wp);

void st00_w5a4_05_01_pose_1_0(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_8_1(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_10_0(STAGE_OBJ *wp);

void st00_actor_anim_0_ed88(STAGE_OBJ *wp);

void st00_actor_anim_13(STAGE_OBJ *wp);

void st00_actor_anim_0_f260(STAGE_OBJ *wp);

extern STAGE_FX_FUNC st00_crate_tbl[];
void st00_crate_move(STAGE_FX *wp);

void st00_event_02_script_step_7(STAGE_ROOM *wp);

void st00_w5a4_05_01_pose_0(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_3(STAGE_OBJ *wp);

void st00_event_02_script_step_18(STAGE_ROOM *wp);

void st00_w5a4_05_01_pose_3(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_8(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_10_3(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_4(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_5(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_6(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_9(STAGE_OBJ *wp);

void st00_w5a4_08_02_pose_2_1(STAGE_OBJ *wp);

void st00_jet_flame_burn_init(STAGE_FX *wp);
void st00_jet_flame_burn(STAGE_FX *wp);

void st00_w50_07_state_3(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_10(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_jet_flame_tbl[];
void st00_jet_flame_move(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_6_1(STAGE_OBJ *wp);

void st00_w5a4_08_03_pose_0(STAGE_OBJ *wp);

void st00_w5a4_08_03_pose_1(STAGE_OBJ *wp);

void st00_w5a4_08_03_pose_2(STAGE_OBJ *wp);

void st00_w5a4_05_01_pose_1_7(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_4(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_5(STAGE_OBJ *wp);

void st00_jet_flame_charge_init(STAGE_FX *wp);
void st00_jet_flame_charge(STAGE_FX *wp);

void st00_w5a4_05_02_pose_3_1(STAGE_OBJ *wp);

void st00_w5a4_08_02_pose_1_1(STAGE_OBJ *wp);

void st00_w5a4_05_03_pose_1_2(STAGE_OBJ *wp);

void st00_w50_07_state_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_2_tbl[];
void st00_w5a4_05_01_pose_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_11_tbl[];
void st00_w5a4_05_01_pose_11(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_1_tbl[];
void st00_w5a4_05_02_pose_1(STAGE_OBJ *wp);

void st00_w48_04_variant_0(STAGE_OBJ *wp);

// ROCK_NEO's EVE_WORK pool, seen as bytes: st00_event_01_script_step_7 sets byte 3 (type) of slot
// 0.
extern uint8 Eve_work_tbl[];
void st00_event_01_script_step_7(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_tbl[];
void st00_w5a4_05_02_main(STAGE_OBJ *wp);

void st00_w5a4_05_02_pose_7(STAGE_OBJ *wp);

extern uint8 st00_event_01_tint_on;
extern uint8 st00_event_01_tint_r;
extern uint8 st00_event_01_tint_g;
extern uint8 st00_event_01_tint_b;
extern uint8 st00_event_01_tint_abr;
void st00_event_01_script_step_0(STAGE_ROOM *wp);

void st00_event_01_script_step_12(STAGE_ROOM *wp);

extern STAGE_SLOT_FUNC *st00_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st00_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st00_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st00_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st00_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st00_w50_kind_tbl[];

// Used by functions still in assembly (types from their accesses).

extern sint32 Player_work_used;
extern sint32 Billboard_count;
extern uint32 *Billboard_queue[];
extern uint8 Work_5A4_0_routine; // Work_5A4_tbl[0].routine_0
extern uint8 D_801000CC[];
extern sint32 st00_room_automap_tbl[];      // by room (Automap_room_set)
extern void *st00_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st00_room_spawn_tbl[];       // spawn list by room
extern void *st00_room_exit_tbl[];       // exit list by room
extern uint8 st00_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st00_room_shade_tbl[][8];    // by st00_room_shade_idx[room]
extern sint32 st00_room_shade_idx[];
extern STAGE_SCRIPT_ENTRY st00_event_01_slots[];
extern uint8 st00_event_01_camera[];
extern STAGE_ROOM2_FUNC st00_event_01_script[];
// The model variant of st00_event_01_slots[i], read from [1] (st00_event_01_step_5).
extern uint8 st00_event_01_variant_tbl[];
extern STAGE_SCRIPT_ENTRY st00_event_02_slots[];
extern uint8 st00_event_02_camera[];
extern STAGE_ROOM2_FUNC st00_event_02_script[];
extern STAGE_SCRIPT_ENTRY st00_event_03_slots[];
extern uint8 st00_event_03_camera[];
extern STAGE_ROOM2_FUNC st00_event_03_script[];
extern uint8 st00_pouncer_box[];
extern uint8 st00_pouncer_move_rate_tbl[];
extern uint8 st00_em1f_box[];
extern uint8 st00_puncher_box[];
extern sint16 D_8011C0B6;
extern sint16 D_8011C0B8;
extern sint16 D_8011C0BA;
extern sint16 D_8011C0C0;
extern sint16 D_8011C0C2;
extern sint16 D_8011C0C4;
extern sint16 D_8011C0C6;
extern uint16 st00_puncher_route_0_area_0;
extern uint16 st00_puncher_route_0_area_0_z;
extern uint16 st00_puncher_route_0_area_0_w;
extern uint16 st00_puncher_route_0_area_0_d;
extern uint16 st00_puncher_route_0_area_3;
extern uint16 st00_puncher_route_0_area_3_z;
extern uint16 st00_puncher_route_0_area_3_w;
extern uint16 st00_puncher_route_0_area_3_d;
extern sint16 D_8011C12C;
extern sint16 D_8011C12E;
extern sint16 D_8011C130;
extern sint16 D_8011C132;
extern uint8 D_8011C138[];
extern sint16 D_8011C13A;
extern sint16 D_8011C13C;
extern sint16 D_8011C13E;
extern uint8 D_8011C144[];
extern sint16 D_8011C146;
extern sint16 D_8011C148;
extern sint16 D_8011C14A;
extern uint16 D_8011C15C[];
// The three dust puffs' offsets (st00_puncher_slam).
extern sint16 st00_puncher_slam_dust_offset_tbl[];
// The three dust puffs' offsets (st00_puncher_route_slam).
extern sint16 st00_puncher_route_slam_dust_offset_tbl[];
extern uint8 st00_bomb_thrower_box[];
// The bomb thrower's zone (x, z, width, depth): outside it, it walks back home.
extern sint16 st00_bomb_thrower_zone;
extern sint16 st00_bomb_thrower_zone_z;
extern sint16 st00_bomb_thrower_zone_w;
extern sint16 st00_bomb_thrower_zone_d;
extern uint8 st00_bomb_thrower_move_rate_tbl[];
extern STAGE_MOUTH_CUE st00_w5a4_05_01_eyes_cues[];
extern STAGE_MOUTH_CUE st00_w5a4_05_01_mouth_cues[];
extern STAGE_MOUTH_CUE st00_w5a4_05_02_eyes_cues[];
extern STAGE_MOUTH_CUE st00_w5a4_05_02_mouth_cues[];
extern STAGE_MOUTH_CUE st00_w5a4_05_03_eyes_cues[];
extern STAGE_MOUTH_CUE st00_w5a4_05_03_mouth_cues[];
extern uint8 st00_puncher_arm_box[];
extern uint8 st00_stcom19_blink_color_tbl[];
// Each model's position (value_3): x, y, z halfwords, each label one field.
extern uint16 st00_w50_02_pos_tbl[];
extern uint16 st00_w50_02_pos_tbl_y[];
extern uint16 st00_w50_02_pos_tbl_z[];
// By slot_24[0]'s byte_E, then its animation frame: how far below its top variant 2 stays.
extern uint8 *st00_w50_03_height_tbl[];
extern uint8 st00_w50_03_uv_tbl[][2]; // by frame: u, v (st00_w50_03_variant_4_1_1)
extern STCOM_FIXED_VECTOR st00_crate_scale[];
extern sint32 st00_crate_scale_y;
extern sint32 st00_crate_scale_z;
extern ST00_BOX_FUNC st00_trigger_kind_tbl[];
extern ST00_BOX *st00_trigger_room_tbl[];
extern sint32 st00_trigger_comb_tbl[];
extern uint32 st00_trigger_17_wait;
extern sint32 st00_w50_08_key_tbl[];
extern uint8 st00_w50_08_box[];
extern uint8 st00_w50_08_box_1[];
extern sint32 st00_w48_02_color_tbl[];
extern sint16 st00_w48_03_u_tbl[];
extern uint8 st00_w48_04_frame_tbl[];
// The other bytes of each frame: y step, the frame's length, width step.
extern uint8 st00_w48_04_frame_tbl_dy[];
extern uint8 st00_w48_04_frame_tbl_time[];
extern uint8 st00_w48_04_frame_tbl_dw[];
extern uint8 D_8011CE11[];
extern uint8 D_8011CE21[];
extern uint16 D_8011CE22[];
extern sint32 st00_jet_flame_puff_color_tbl[];
extern uint32 st00_eve01_set_key_tbl[];
extern STCOM02_STEP *st00_eve03_script_tbl[]; // palette fade scripts, by index_3 (st00_eve03_init)

extern uint8 st00_event_01_shake;
extern STAGE_FX *st00_em0a_02_jet_flame_0;
extern STAGE_FX *st00_em0a_02_jet_flame_1;
extern sint16 D_8012245A;
extern sint16 D_8012245C;
extern STAGE_LIP_CUES st00_w5a4_05_01_lip_cues;
extern STAGE_LIP_CUES st00_w5a4_05_02_lip_cues;
extern STAGE_LIP_CUES st00_w5a4_05_03_lip_cues;
// The player's position and its 16.16 copy, saved (st00_puncher_arm_fly_off).
extern STCOM_SVECTOR st00_puncher_arm_pl_pos;
extern STCOM_FIXED_VECTOR st00_puncher_arm_pl_fixed;

extern uint32 st00_eve01_clut_save[6][8];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern sint32 D_80164008[];

void st00_w50_03_variant_5_1_0(ST00_FX *wp);

void st00_w50_03_variant_1_2_action_0(ST00_FX *wp);

void st00_w50_03_variant_5_1_1(ST00_FX *wp);

void st00_w50_03_variant_2_3_0(ST00_FX *wp);

void st00_w50_03_move(STAGE_OBJ *wp);

extern ST00_OBJ_FUNC st00_puncher_arm_tbl[];
void st00_puncher_arm_move(ST00_OBJ *wp);

void st00_smoke_column_move(STAGE_OBJ *wp);

void st00_w5a4_05_02_init(STAGE_OBJ *wp);

void st00_w5a4_05_03_init(STAGE_OBJ *wp);

void st00_w5a4_05_01_init(STAGE_OBJ *wp);

void Close_WORK_50(void *wp);

extern STAGE_OBJ_FUNC st00_w50_03_variant_2_2_tbl[];
void Close_WORK_5A4(void *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_3_tbl[];

extern STAGE_OBJ_FUNC st00_w5a4_05_02_pose_10_tbl[];

void Sound_call(sint32 id, sint32 a1, sint32 a2);
void Swing_Camera(sint32 arg);

// PsyQ's TILE (a flat rectangle), as st00_screen_tile_draw fills it.
typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} ST00_TILE;

void st00_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr);

// ends when its emitter's routine does.
typedef struct ST00_SPARK ST00_SPARK;

struct ST00_SPARK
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
    ST00_SPARK *owner_2C;   // 2C
    uint8 reserved30[0x18]; // 30
};

void st00_smoke_column_emit(ST00_SPARK *wp);

void st00_jet_flame_spark_main(STAGE_FX *wp);

void st00_jet_flame_puff_main(STAGE_FX *wp);

void st00_jet_flame_blast(STAGE_FX *wp);

STAGE_FX *st00_jet_flame_open(STAGE_OBJ *owner, sint32 x, sint32 y, sint32 z, uint8 variant);

extern STAGE_OBJ_FUNC st00_em0a_02_pose_tbl[];
void st00_em0a_02_main(STAGE_OBJ *wp);

extern STAGE_MOUTH *st00_w5a4_05_01_eyes_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_01_eyes[];
// The lip-sync script pointers also read and written as scalars (the same symbols). The native
// port's compiler assumes two declarations never overlap, so there the views are the array element.
#ifdef PORT
#define st00_w5a4_05_01_eyes_S (st00_w5a4_05_01_eyes[0])
#else
extern STAGE_MOUTH *st00_w5a4_05_01_eyes_S __asm__("st00_w5a4_05_01_eyes");
#endif
extern sint16 st00_w5a4_05_01_eyes_timer[];
void st00_w5a4_05_01_lips_part0_show(STAGE_OBJ *wp, sint32 index);

extern STAGE_MOUTH *st00_w5a4_05_01_mouth_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_01_mouth[];
#ifdef PORT
#define st00_w5a4_05_01_mouth_S (st00_w5a4_05_01_mouth[0])
#else
extern STAGE_MOUTH *st00_w5a4_05_01_mouth_S __asm__("st00_w5a4_05_01_mouth");
#endif
extern sint16 st00_w5a4_05_01_mouth_timer[];
void st00_w5a4_05_01_lips_part1_show(STAGE_OBJ *wp, sint32 index);

// A one-field struct view of a lip-sync script pointer: its stores then stay ordered against the
// step loads that follow (a scalar store and a struct read do not alias for GCC 2.7).
typedef struct
{
    STAGE_MOUTH *step;
} ST00_MOUTH_STEP;

extern STAGE_MOUTH *st00_w5a4_05_02_eyes_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_02_eyes[];
#ifdef PORT
#define st00_w5a4_05_02_eyes_S (st00_w5a4_05_02_eyes[0])
#else
extern ST00_MOUTH_STEP st00_w5a4_05_02_eyes_V __asm__("st00_w5a4_05_02_eyes");
#define st00_w5a4_05_02_eyes_S (st00_w5a4_05_02_eyes_V.step)
#endif
extern sint16 st00_w5a4_05_02_eyes_timer[];
void st00_w5a4_05_02_lips_part0_show(STAGE_OBJ *wp, sint32 index);

extern STAGE_MOUTH *st00_w5a4_05_02_mouth_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_02_mouth[];
#ifdef PORT
#define st00_w5a4_05_02_mouth_S (st00_w5a4_05_02_mouth[0])
#else
extern ST00_MOUTH_STEP st00_w5a4_05_02_mouth_V __asm__("st00_w5a4_05_02_mouth");
#define st00_w5a4_05_02_mouth_S (st00_w5a4_05_02_mouth_V.step)
#endif
extern sint16 st00_w5a4_05_02_mouth_timer[];
void st00_w5a4_05_02_lips_part1_show(STAGE_OBJ *wp, sint32 index);

extern STAGE_MOUTH *st00_w5a4_05_03_eyes_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_03_eyes[];
#ifdef PORT
#define st00_w5a4_05_03_eyes_S (st00_w5a4_05_03_eyes[0])
#else
extern ST00_MOUTH_STEP st00_w5a4_05_03_eyes_V __asm__("st00_w5a4_05_03_eyes");
#define st00_w5a4_05_03_eyes_S (st00_w5a4_05_03_eyes_V.step)
#endif
extern sint16 st00_w5a4_05_03_eyes_timer[];
void st00_w5a4_05_03_lips_part0_show(STAGE_OBJ *wp, sint32 index);

extern STAGE_MOUTH *st00_w5a4_05_03_mouth_tbl[];
extern STAGE_MOUTH *st00_w5a4_05_03_mouth[];
#ifdef PORT
#define st00_w5a4_05_03_mouth_S (st00_w5a4_05_03_mouth[0])
#else
extern ST00_MOUTH_STEP st00_w5a4_05_03_mouth_V __asm__("st00_w5a4_05_03_mouth");
#define st00_w5a4_05_03_mouth_S (st00_w5a4_05_03_mouth_V.step)
#endif
extern sint16 st00_w5a4_05_03_mouth_timer[];
void st00_w5a4_05_03_lips_part1_show(STAGE_OBJ *wp, sint32 index);

// From r3_st09 (STCOM19_MATRIX).
// A matrix whose identity setup writes its halfwords two at a time.
typedef union
{
    STCOM_MATRIX m;
    sint32 words[8];
} ST00_STCOM19_MATRIX;

// From r3_st09 (STCOM19_WORK).
// The 0x50-byte work slot of a floor panel that turns over (Open_WORK_50).
typedef struct
{
    uint8 flags_0;              // 00
    uint8 reserved01;           // 01
    uint8 kind_2;               // 02
    uint8 value_3;              // 03: 0xFF for the spawner
    uint8 reserved04[4];        // 04
    uint8 routine_0;            // 08
    uint8 reserved09[2];        // 09
    uint8 timer_B;              // 0B
    sint8 dir_C;                // 0C: rotation.y / 0x400
    uint8 value_D;              // 0D
    uint8 reserved0E[0xA];      // 0E
    ST00_STCOM19_MATRIX matrix; // 18: words[5] and words[6] hold the cell values to restore
    STCOM_SVECTOR pos_38;       // 38
    uint32 color_40;            // 40
    sint32 cell_44;             // 44: index into the room's cell table
    uint8 reserved48[8];        // 48
} ST00_STCOM19_WORK;

void st00_stcom19_wait_close(ST00_STCOM19_WORK *wp);

extern STAGE_UVW st00_jet_flame_charge_uv_tbl[];
void st00_jet_flame_charge_main(STAGE_FX *wp);

extern STAGE_UVW st00_jet_flame_burn_uv_tbl[];
void st00_jet_flame_burn_main(STAGE_FX *wp);

void st00_w5a4_05_01_lips_update(STAGE_OBJ *wp);
void st00_w5a4_05_01_lips_cue(STAGE_OBJ *wp);
void st00_w5a4_05_02_lips_update(STAGE_OBJ *wp);
void st00_w5a4_05_02_lips_cue(STAGE_OBJ *wp);
void st00_w5a4_05_03_lips_update(STAGE_OBJ *wp);
void st00_w5a4_05_03_lips_cue(STAGE_OBJ *wp);

extern ST00_OBJ_FUNC st00_w48_02_tbl[];
extern ST00_OBJ_FUNC st00_w48_02_variant_tbl[];

extern ST00_OBJ_FUNC st00_w48_03_variant_tbl[];
extern ST00_OBJ_FUNC st00_w48_03_tbl[];
void st00_w48_03_move(ST00_OBJ *wp);
extern ST00_OBJ_FUNC st00_w48_04_variant_tbl[];
extern ST00_OBJ_FUNC st00_w48_04_tbl[];
void st00_w48_04_move(ST00_OBJ *wp);

// A slot that lowers a matrix-drawn model (STAGE_MATRIX_OBJ with a 16.16 height at +0xC).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint32 y_C;             // 0C: 16.16
    uint8 reserved10[8];    // 10
    STAGE_MATRIX matrix_18; // 18
    STCOM_SVECTOR pos_38;   // 38
    uint32 color_40;        // 40
    STAGE_FIXED value_44;   // 44
} ST00_LOWER;

typedef void (*ST00_LOWER_FUNC)(ST00_LOWER *wp);

// STAGE_ACTOR_CTL with the halfword at +0x34A named.
typedef struct
{
    uint16 flags_0;        // 348
    uint16 value_2;        // 34A: random bits (st00_pouncer_pick_move)
    sint16 timer_4;        // 34C
    uint8 reserved06[2];   // 34E
    sint16 value_8;        // 350
    uint8 reserved0A[0xA]; // 352
    uint32 hit_14;         // 35C: damage in the low 24 bits, kind bits above
} ST00_ACTOR_CTL;

// STAGE_ACTOR as r3_st00's own actors use it (with the player distance at +0x80).
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 reserved01;                       // 01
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
    sint16 value_66;                        // 66
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80: squared distance to the player
    uint8 reserved84[0x28];                 // 84
    uint8 anim_AC;                          // AC
    uint8 reservedAD[3];                    // AD
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST00_ACTOR_CTL ctl;                     // 348
    uint8 reserved360[0x60];                // 360
} ST00_ACTOR;

typedef void (*ST00_ACTOR_FUNC)(ST00_ACTOR *wp);

extern STAGE_OBJ_FUNC st00_w5a4_08_03_pose_tbl[];
sint32 st00_stcom02_step_next(STCOM02_WORK *wp);
void st00_eve03_clut_blend(STCOM02_WORK *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_03_pose_tbl[];
extern STAGE_OBJ_FUNC st00_w5a4_08_02_pose_tbl[];
extern ST00_LOWER_FUNC st00_w50_03_variant_1_2_action_tbl[];

// A matrix-drawn slot whose byte at +0xD scales the matrix (st00_w50_02_main).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 index_C;          // 0C
    sint8 scale_D;          // 0D: percent
    uint8 reserved0E[0xA];  // 0E
    STAGE_MATRIX matrix_18; // 18
} ST00_SCALER;

typedef void (*ST00_SCALER_FUNC)(ST00_SCALER *wp);

extern ST00_SCALER_FUNC st00_w50_02_main_action_tbl[];

void st00_w50_02_main(ST00_SCALER *wp);

// The block at +0x4E0 of the object st00_puncher_wait runs.
typedef struct
{
    uint16 flags_0;      // 0
    uint8 reserved2[6];  // 2
    sint16 value_8;      // 8
    uint8 reservedA[10]; // A
    uint32 color_14;     // 14: low 24 bits the color
} ST00_GLOW;

// A 0x3C0-byte slot with an ST00_GLOW at +0x4E0 (st00_puncher_wait).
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
    uint8 reserved2A8[0x60];                // 2A8
    void *owner_308;                        // 308: the object that spawned it
    uint8 reserved30C[0xB4];                // 30C
    uint8 ext_3C0[0x120];                   // 3C0
    ST00_GLOW glow_4E0;                     // 4E0
} ST00_GLOW_OBJ;

void st00_w48_09_open(STCOM_SVECTOR *pos, sint32 a1, sint32 a2);

extern ST00_LOWER_FUNC st00_w50_03_variant_0_0_action_tbl[];
STCOM_MATRIX *RotMatrixY(sint32 r, STCOM_MATRIX *m);

void st00_stcom19_close(STAGE_PANEL_WORK *wp);

// A scene flag and the event st00_flag_event_start starts while it is set; a flag of 0xFFFF ends
// the list (st00_flag_event_tbl).
typedef struct
{
    uint16 sce_flag_0; // 0
    uint8 id_2;    // 2
} ST00_FLAG_EVENT;

extern ST00_FLAG_EVENT st00_flag_event_tbl[];

// A 0x3C0-byte slot whose rotation is copied as two words (st00_em0a_02_pose_1).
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
    STCOM_SVECTOR_W rotation;               // 54
    STCOM_SVECTOR_W rotation_prev;          // 5C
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
} ST00_MOVER;

typedef void (*ST00_MOVER_FUNC)(ST00_MOVER *wp);

extern ST00_MOVER_FUNC st00_em0a_02_pose_1_tbl[];
void Ride_carry(STAGE_OBJ *target, void *wp);

extern STAGE_OBJ_FUNC st00_w5a4_05_01_pose_tbl[];

void st00_w5a4_08_03_init(ST00_OBJ *wp);

// STAGE_MATRIX_OBJ with its kind bytes named (st00_w50_03_init).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 reserved04[4];    // 04
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 index_C;          // 0C
    sint8 count_D;          // 0D
    sint8 frame_E;          // 0E
    uint8 reserved0F[5];    // 0F
    uint32 model_14;        // 14
    STAGE_MATRIX matrix_18; // 18
    STCOM_SVECTOR pos_38;   // 38
    uint32 color_40;        // 40
} ST00_MATRIX_OBJ;

void st00_w50_03_init(ST00_MATRIX_OBJ *wp);

// A scratchpad halfword st00_bomb_thrower_move sets before EM_World_Pos_Calc.
#define ST00_SP_13C (*(uint16 *)0x1F80013C)

void st00_jet_flame_blast_main(STAGE_FX *wp);
extern STAGE_STCOM15_FUNC_348 st00_pouncer_tbl[];
void st00_pouncer_move(STAGE_STCOM15_WORK_348 *wp);
extern STAGE_STCOM15_FUNC_4E0 st00_puncher_tbl[];
void st00_puncher_move(STAGE_STCOM15_WORK_4E0 *wp);
extern STAGE_STCOM15_FUNC_4E0 st00_bomb_thrower_tbl[];
void st00_bomb_thrower_move(STAGE_STCOM15_WORK_4E0 *wp);
void st00_bomb_thrower_hide(STAGE_STCOM15_WORK_4E0 *wp);
void st00_bomb_thrower_hit(STAGE_STCOM15_WORK_4E0 *wp);
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
void st00_bomb_thrower_turn(STAGE_STCOM15_WORK_4E0 *wp);
sint32 st00_bomb_thrower_pick_move(STAGE_STCOM15_WORK_4E0 *wp);

// A 0x48-byte effect slot (Open_EFFECT_WORK) of kind 9 placed at a point in 16.16
// (st00_w48_09_open): an emitter (st00_w48_09_emitter) and the puffs it spawns
// (st00_w48_09_puff_open, st00_w48_09_puff).
struct ST00_POINT_FX
{
    uint8 flags_0;           // 00
    uint8 reserved01;        // 01
    uint8 kind_2;            // 02
    uint8 variant_3;         // 03
    uint8 reserved04[4];     // 04
    uint8 routine_0;         // 08
    uint8 routine_1;         // 09
    uint8 routine_2;         // 0A
    uint8 routine_3;         // 0B
    sint8 value_C;           // 0C
    sint8 value_D;           // 0D
    sint8 value_E;           // 0E: frames
    uint8 reserved0F[9];     // 0F
    uint32 color_18;         // 18
    sint16 x_1C;             // 1C
    sint16 y_1E;             // 1E
    sint16 z_20;             // 20
    uint8 reserved22[2];     // 22
    uint16 w_24;             // 24
    uint8 reserved26[2];     // 26
    STAGE_FIXED x_28;        // 28
    STAGE_FIXED y_2C;        // 2C
    STAGE_FIXED z_30;        // 30
    STAGE_FIXED speed_34;    // 34: the emitter's, grown each frame
    sint16 rot_x_38;         // 38: the angles the puffs fly at
    sint16 rot_y_3A;         // 3A
    ST00_POINT_FX *owner_3C; // 3C: a puff's emitter
    uint8 reserved40[8];     // 40
};

void st00_w48_09_puff_open(STCOM_SVECTOR *pos, sint16 a1, sint16 a2, ST00_POINT_FX *owner,
                           uint8 variant);
STCOM_MATRIX *RotMatrixX(sint32 r, STCOM_MATRIX *m);

void st00_w48_03_open_3c98(STAGE_MATRIX_OBJ *wp);

void st00_w48_04_open(STAGE_MATRIX_OBJ *wp);

void st00_w48_03_open_3d64(STAGE_MATRIX_OBJ *wp);
void st00_w48_03_open(STAGE_MATRIX_OBJ *wp);

// The hit block at +0x2C of ST00_TARGET (over the matrix's translation).
typedef struct
{
    uint16 flags_0;      // 2C: bit 1: hit box on
    uint8 reserved02[2]; // 2E
    uint32 hit_4;        // 30: damage in the low 24 bits, kind bits above
    uint32 value_8;      // 34
} ST00_TARGET_HIT;

// A 0x50-byte slot (Open_WORK_50) that can be shot (st00_crate_init, st00_crate_damage).
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01;      // 01
    uint8 kind_2;          // 02
    uint8 variant_3;       // 03
    uint8 reserved04[4];   // 04
    uint8 routine_0;       // 08
    uint8 routine_1;       // 09
    uint8 routine_2;       // 0A
    uint8 routine_3;       // 0B
    uint8 reserved0C[0xC]; // 0C
    union
    {
        STAGE_MATRIX matrix;
        struct
        {
            uint8 reserved00[0x14];
            ST00_TARGET_HIT hit; // 2C
        } h;
    } u_18;               // 18
    STCOM_SVECTOR pos_38; // 38
    sint32 color_40;      // 40
    sint16 life_44;       // 44
    sint16 value_46;      // 46
    uint8 reserved48[8];  // 48
} ST00_TARGET;

// The block at +0x348 of ST00_SPINNER.
typedef struct
{
    uint16 flags_0;         // 348: bit 0: done
    uint8 reserved02[2];    // 34A
    sint16 timer_4;         // 34C
    uint8 reserved06[2];    // 34E
    sint16 value_8;         // 350
    uint8 reserved0A[0x32]; // 352
    sint32 angle_3C;        // 384
    uint8 reserved40[0x38]; // 388
} ST00_SPIN;

// A 0x3C0-byte work slot that spins up and rises (st00_em1f_action_1).
typedef struct
{
    sint8 flags_0;            // 00
    uint8 reserved01[7];      // 01
    uint8 routine_0;          // 08
    uint8 routine_1;          // 09
    uint8 routine_2;          // 0A
    uint8 routine_3;          // 0B
    uint8 reserved0C[0xA0];   // 0C
    uint8 anim_AC;            // AC
    uint8 reservedAD[0x52];   // AD
    uint8 value_FF;           // FF
    uint8 reserved100[0x248]; // 100
    ST00_SPIN spin;           // 348
} ST00_SPINNER;

// A 0x50-byte slot (Open_WORK_50) that leaves an effect beside itself, at its angle
// (st00_w50_08_state_4).
typedef struct
{
    uint8 flags_0;       // 00
    uint8 index_1;       // 01
    uint8 reserved02;    // 02
    uint8 variant_3;     // 03: 0x60 its quarter turn
    uint8 reserved04[4]; // 04
    uint8 routine_0;     // 08
    uint8 routine_1;     // 09
    uint8 routine_2;     // 0A
    uint8 routine_3;     // 0B: frames
    uint8 reserved0C[4]; // 0C
    sint32 value_10;     // 10
    uint8 reserved14[4]; // 14
    union
    {
        STCOM_MATRIX m;
        struct
        {
            sint32 rot[5];   // the rotation part, as words
            sint32 t_x;      // 2C
            sint32 angle_30; // 30: the matrix's t[1] holds its angle
            sint32 t_z;      // 34
        } f;
    } matrix_18;           // 18
    STCOM_SVECTOR pos_38;  // 38
    uint32 color_40;       // 40
    uint8 reserved44[0xC]; // 44
} ST00_ORBIT;

// A 0x3C0-byte work slot that turns and bobs on a sine (st00_em1d_02_main).
typedef struct
{
    sint8 flags_0;                     // 00
    uint8 reserved01[2];               // 01
    uint8 variant_3;                   // 03: row of st00_em1d_02_param_tbl
    uint8 reserved04[4];               // 04
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    uint8 reserved0C[8];               // 0C
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    STAGE_FIXED vel_xy_44;             // 44: [0] the speed forward
    sint16 vel_z_48;                   // 48
    uint8 reserved4A[0xA];             // 4A
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x50];            // 5C
    uint8 anim_AC;                     // AC
    uint8 reservedAD[0xAB];            // AD
    STCOM_SVECTOR_W scale;             // 158
    uint8 reserved160[0x78];           // 160
    sint16 spin_1D8;                   // 1D8: turn per frame
    sint16 base_1DA;                   // 1DA: the height bobbed about
    uint8 reserved1DC[4];              // 1DC
    sint16 count_1E0;                  // 1E0
    sint16 period_1E2;                 // 1E2
    sint16 step_1E4;                   // 1E4: angle per count
    sint16 height_1E6;                 // 1E6
    uint8 reserved1E8[0x1D8];          // 1E8
} ST00_SWAY;

void st00_em1d_02_main(ST00_SWAY *wp);

void st00_w50_02_init(ST00_STCOM19_WORK *wp);

// The player's work slot as st00_w50_03_variant_0_2 reads it: two hand points and the body matrix.
typedef struct
{
    uint8 reserved00[0x198];  // 000
    STCOM_SVECTOR pos_198;    // 198
    STCOM_SVECTOR hand_1A0;   // 1A0
    uint8 reserved1A8[0x10];  // 1A8
    STCOM_SVECTOR hand_1B8;   // 1B8
    uint8 reserved1C0[0xE0];  // 1C0
    STCOM_MATRIX matrix_2A0;  // 2A0
    uint8 reserved2C0[0x100]; // 2C0
} ST00_PL_HANDS;

STCOM_MATRIX *MulMatrix0(STCOM_MATRIX *m0, STCOM_MATRIX *m1, STCOM_MATRIX *out);

// A 0x10C-byte slot that follows the model of the object spawned with its id
// (st00_puncher_arm_init).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 id_C;             // 0C: the owner's id (index_1)
    sint8 value_D;          // 0D
    uint8 flags_E;          // 0E
    uint8 reserved0F[0x45]; // 0F
    sint32 value_54;        // 54
    sint32 value_58;        // 58
    uint8 reserved5C[0x8];  // 5C
    sint32 value_64;        // 64
    uint8 reserved68[0x6];  // 68
    sint16 value_6E;        // 6E
    sint32 value_70;        // 70
    sint32 air_word_74;     // 74
    uint8 *box_78;          // 78
    uint8 reserved7C[0xC];  // 7C
    void *model_88;         // 88
    uint8 reserved8C[0x26]; // 8C
    sint16 value_B2;        // B2
    sint32 color_B4;        // B4
    uint8 reservedB8[0x4];  // B8
    sint16 value_BC;        // BC
    uint8 reservedBE[0x2];  // BE
    sint32 value_C0;        // C0
    sint32 hit_C4;          // C4
    uint8 reservedC8[0x8];  // C8
    sint32 value_D0;        // D0
    uint8 reservedD4[0xC];  // D4
    uint8 track_E0[0x10];   // E0
    STAGE_OBJ *owner_F0;    // F0
    sint32 scale_F4;        // F4
    sint32 scale_F8;        // F8
    sint32 scale_FC;        // FC
    uint8 reserved100[0xC]; // 100
} ST00_FOLLOWER;

void Search_Player_Reset(void *track);

STAGE_OBJ *Obj_id_work(sint32 id);

void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);

// A ROCK_NEO record per object kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;        // 08: times 16
    uint8 limit_9;       // 09
    uint8 power_A;       // 0A
    uint8 count_B;       // 0B: shots in a burst (st00_bomb_thrower_chase)
    uint8 reserved0C[3]; // 0C
    uint8 track_F;       // 0F
} ST00_KIND;

extern ST00_KIND **Em_param_tbl;

// The puncher an arm follows (Obj_id_work of the arm's parent_C): its joints' positions and
// matrices.
typedef struct
{
    uint8 reserved00[0x54];      // 00
    STCOM_SVECTOR rotation;      // 54
    uint8 reserved5C[0x124];     // 5C
    STCOM_SVECTOR joint_180[24]; // 180
    STAGE_MATRIX joint_240[1];   // 240: by joint
} ST00_BOSS;

// The block a puncher arm keeps at +0xBC.
typedef struct
{
    uint16 flags_0; // BC: 1 resets the routine, 2 hittable, 8 registers its hit box,
                                 // 0x10 follows its joint, 0x40 keeps it on the ground
    uint16 random_2;             // BE: rand()
    uint16 timer_4;              // C0
    uint16 count_6;              // C2: frames, for every other one (st00_puncher_arm_punch)
    uint8 power_8;               // C4: hit flags
    uint8 reserved9;             // C5
    sint16 timer_A;              // C6
    STCOM_SVECTOR pos_C;         // C8: its hit box
    uint32 hit_14;               // D0: damage (low 24 bits) and kind bits
    uint8 reserved18[0xC];       // D4
    uint8 track_24[0x10];        // E0 (Search_Player_Reset)
    ST00_BOSS *parent_34;        // F0
    STCOM_FIXED_VECTOR scale_38; // F4
    uint8 reserved48[8];         // 104
} ST00_PART_CTL;

// An arm of the puncher (SHL kind 0xA, a 0x10C-byte slot): it follows one of the puncher's joints
// (index_D), takes hits, stretches for the slam, flies off as a punch and comes back, and
// falls off when the puncher dies.
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 index_1;                          // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 parent_C;                         // 0C: the puncher's id
    sint8 index_D;                          // 0D: its joint
    uint8 flags_E;                          // 0E: 1 broken, 0x20 flash, 0x40 falls to the left
    uint8 reserved0F;                       // 0F
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR velocity;                 // 44
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    uint8 reserved7C[0xC];                  // 7C
    void *model_88;                         // 88
    STAGE_MATRIX matrix_8C;                 // 8C
    STCOM_SVECTOR pos_AC;                   // AC: pad holds index_D
    uint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    ST00_PART_CTL ctl;                      // BC
} ST00_PART;

void st00_puncher_arm_stretch(ST00_PART *wp);

// What the box keeps in its matrix's translation (as STCOM22_CTL): flags, a random value and
// its hit bits (Set_Atari).
typedef struct
{
    uint16 flags_0;  // 2C: 2 hittable, 4 registers its hit box, 8 resets the color
    uint16 random_2; // 2E: rand(); bit 0 picks Obj_item_drop_n's drop
    uint32 hit_4;    // 30: damage (low 24 bits) and kind bits
    uint32 value_8;  // 34
} ST00_BOX_CTL;

typedef union
{
    STCOM_MATRIX m;
    sint32 words[8];
    struct
    {
        sint16 m[3][3];
        sint16 pad;
        ST00_BOX_CTL ctl; // 2C
    } f;
} ST00_BOX_MATRIX;

typedef struct
{
    uint8 flags_0;          // 00
    uint8 index_1;          // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03: low nibble: what breaking it does; high nibble: its size
    uint8 reserved04[4];    // 04
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 value_B;          // 0B
    sint8 timer_C;          // 0C
    uint8 reserved0D[3];    // 0D
    void *model_10;         // 10
    uint8 reserved14[4];    // 14
    ST00_BOX_MATRIX matrix; // 18
    STCOM_SVECTOR pos_38;   // 38: pad holds the scenario flag it sets
    uint32 color_40;        // 40
    sint16 life_44;         // 44
    sint16 sce_flag_46;         // 46
    uint8 reserved48[8];    // 48
} ST00_BOX_B;

extern STAGE_SLOT_FUNC st00_crate_action_tbl[];
// The crate's Set_Atari arguments by variant_3 >> 4: the hit flags and the hit group (<< 13).
extern sint32 st00_crate_atari_flags_tbl[];
extern sint32 st00_crate_atari_group_tbl[];
void st00_crate_main(ST00_BOX_B *wp);

// The block at +0x348 of ST00_ACTOR_B (STAGE_ACTOR_CTL with more fields named).
typedef struct
{
    uint16 flags_0;          // 348
    uint16 random_2;         // 34A
    uint16 timer_4;          // 34C
    uint8 reserved06[2];     // 34E
    uint16 power_8;          // 350: or'd into the hit box's kind bits
    sint16 timer_A;          // 352
    STCOM_SVECTOR pos_C;     // 354: the hit box
    uint32 hit_14;           // 35C: damage in the low 24 bits, kind bits above
    sint32 value_18;         // 360
    STCOM_SVECTOR target_1C; // 364: the attacker's position (pad bit 0: from the player?)
    uint8 track_24[0x10];    // 36C (Search_Player_Init)
    union
    {
        STCOM_SVECTOR target;
        sint16 timer[4];          // [1]: an enemy's frames before it bursts
        STCOM_FIXED_VECTOR scale; // the body's scale (flags_0 0x20)
    } u_34;                       // 37C
    uint8 reserved44[0x34];       // 38C
} ST00_ACTOR_CTL_B;

// STAGE_ACTOR as r3_st09's actors use it.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 index_1;                          // 01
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
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    sint16 spin_66;                         // 66
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    void *box_78;                           // 78
    uint8 reserved7C[0x28];                 // 7C
    uint8 frame_A4;                         // A4: the animation's frame
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6: animation frame
    uint8 reservedA7[5];                    // A7
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x80];                // 188
    STCOM_MATRIX matrix_208;                // 208: the body's matrix
    uint8 reserved228[0x120];               // 228
    ST00_ACTOR_CTL_B ctl;                   // 348
} ST00_ACTOR_B;

typedef void (*ST00_ACTOR_FUNC_B)(ST00_ACTOR_B *wp);

extern ST00_ACTOR_FUNC_B st00_em1f_action_tbl[];

sint32 Search_Player(void *track, void *wp);
sint32 st00_pouncer_damage(ST00_ACTOR_B *wp);
extern ST00_ACTOR_FUNC_B st00_pouncer_action_tbl[];
void st00_pouncer_main(ST00_ACTOR_B *wp);

sint32 Scr_height_check(void *wp);
void st00_pouncer_crawl(STAGE_STCOM15_WORK_348 *wp);

sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);
void st00_pouncer_chase(STAGE_STCOM15_WORK_348 *wp);

void st00_pouncer_tumble(STAGE_STCOM15_WORK_348 *wp);

void st00_bomb_thrower_look(STAGE_STCOM15_WORK_4E0 *wp);

void st00_bomb_thrower_wander(STAGE_STCOM15_WORK_4E0 *wp);

sint32 Scr_ground_check(void *wp);
void st00_bomb_thrower_rise(STAGE_STCOM15_WORK_4E0 *wp);

void st00_bomb_thrower_hop(STAGE_STCOM15_WORK_4E0 *wp);

// A map position (x, z).
typedef struct
{
    sint16 x, z;
} ST00_XZ;

// The area st00_bomb_thrower_return walks back into (corner and size), and its middle.
extern ST00_XZ st00_bomb_thrower_home_wh;
extern ST00_XZ st00_bomb_thrower_home;
extern STCOM_SVECTOR st00_bomb_thrower_goal;
void st00_bomb_thrower_return(STAGE_STCOM15_WORK_4E0 *wp);

void st00_pouncer_init(STAGE_STCOM15_WORK_348 *wp);

// The sparks st00_event_03_script_step_1 starts and st00_event_03_script_step_7 ends.
extern ST00_SPARK *st00_event_03_smoke_0;
extern ST00_SPARK *st00_event_03_smoke_1;
extern ST00_SPARK *st00_event_03_smoke_2;
extern ST00_SPARK *st00_event_03_smoke_3;
extern ST00_SPARK *st00_event_03_smoke_4;

ST00_SPARK *st00_smoke_column_open(STCOM_SVECTOR *pos, sint32 width, sint32 type, sint32 count,
                                   sint32 rise, uint8 hide);

// STAGE_ROOM with the effect st00_event_01_step_5 keeps at +0x64.
typedef struct
{
    uint8 reserved00[0x28];      // 00
    STAGE_OBJ *child_28;         // 28
    uint8 reserved2C[4];         // 2C
    STAGE_OBJ *child_30;         // 30
    uint8 reserved34[0x2C];      // 34
    STAGE_OBJ *child_60;         // 60
    STAGE_FX *fx_64;             // 64
    uint8 reserved68[0x3C];      // 68
    STAGE_ROOM2_FUNC *script_A4; // A4
} ST00_ROOM_FX;

// A 0x24-byte event slot (STAGE_EVENT) as st00_event_01_script_step_10 starts it.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 value_4;          // 04
    uint8 value_5;          // 05
    uint8 reserved06[0x1E]; // 06
} ST00_EVENT;

void Sce_flag_off(sint32 flag);

void Gauge_clear(void);
void Pl_life_full(void);

// Scr_height_check as st00_trigger_kind_11 calls it: the int result compared unnarrowed.
sint32 func_80048E6C_int(void *wp) __asm__("Scr_height_check");

sint32 st00_puncher_damage(STAGE_STCOM15_WORK_4E0 *wp);
extern STAGE_STCOM15_FUNC_4E0 st00_puncher_action_tbl[];
void Gauge_close(void *wp);
void st00_puncher_main(STAGE_STCOM15_WORK_4E0 *wp);

void st00_puncher_route_main(STAGE_STCOM15_WORK_4E0 *wp);

void st00_puncher_walk(STAGE_STCOM15_WORK_4E0 *wp);

sint32 Angle_range_check(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range,
                         STCOM_FIXED_VECTOR *target, sint32 target_rot, sint32 target_range);
// The three dust puffs' offsets (st00_puncher_charge).
extern sint16 st00_puncher_charge_dust_offset_tbl[];
void Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);
void st00_puncher_charge(STAGE_STCOM15_WORK_4E0 *wp);

// A leg of a walking route (st00_puncher_route_charge): the turn while it waits, then the area
// that ends it.
typedef struct
{
    sint16 turn_0;
    uint8 reserved2[2];
    sint16 x_4;
    sint16 z_6;
    sint16 w_8;
    sint16 d_A;
} ST00_ROUTE;

// stcom15's control block as the walking object uses it (st00_puncher_route_charge): its route
// at +0x3E.
typedef struct
{
    uint8 reserved00[0x3E];
    sint16 step_3E;
    ST00_ROUTE *route_40;
} ST00_ROUTE_CTL;

extern ST00_ROUTE st00_puncher_route_0[];
extern ST00_ROUTE st00_puncher_route_1[];
// The three dust puffs' offsets (st00_puncher_route_charge).
extern sint16 st00_puncher_route_charge_dust_offset_tbl[];
void st00_puncher_route_charge(STAGE_STCOM15_WORK_4E0 *wp);

void st00_puncher_turn(STAGE_STCOM15_WORK_4E0 *wp);

void st00_puncher_route_turn(STAGE_STCOM15_WORK_4E0 *wp);

// The area records from D_8011C0B4 on: a rectangle on the floor and two halfwords. Routines keep
// pointers to record fields, so the table is reached through one symbol.
typedef struct
{
    sint16 x; // 0
    sint16 z; // 2
    sint16 w; // 4
    sint16 d; // 6
    sint16 a; // 8
    sint16 b; // A
} ST00_AREA;

extern ST00_AREA D_8011C0B4[];
#define ST00_AREA_TBL D_8011C0B4

extern ST00_KIND **Work_5A4_param_tbl; // by kind, then by param_D

// A texture record of a loaded set: its CLUT at data_8 (with segment bits above 24).
typedef struct
{
    uint8 reserved00[8]; // 00
    uint32 data_8;       // 08
} ST00_TEX_REC;

// A loaded texture set (Stage_hed_model_get): the two CLUT records the scroller copies and
// animates.
typedef struct
{
    uint8 reserved00[0x18]; // 00
    ST00_TEX_REC *clut_18;  // 18
    ST00_TEX_REC *clut_1C;  // 1C
} ST00_TEX_SET;

// The 0x24-byte event slot that scrolls the colors of three texture sets (st00_eve01_tbl).
typedef struct
{
    uint8 flags_0;           // 00
    uint8 reserved01[7];     // 01
    uint8 routine_0;         // 08
    uint8 reserved09[2];     // 09
    uint8 timer_B;           // 0B
    sint32 scroll_C;         // 0C
    uint8 reserved10[4];     // 10
    sint32 value_14;         // 14
    ST00_TEX_SET *set_18[3]; // 18
} ST00_CLUT_SCROLL;

// A texture-coordinate animation (st00_eve01_main): the model key, Model_poly_group_get's two
// arguments and how many quads to shift.
typedef struct
{
    uint32 key;   // 0
    sint32 i;     // 4
    sint32 j;     // 8
    uint32 count; // C
} ST00_UV_SCROLL;

extern ST00_UV_SCROLL st00_eve01_uv_scroll_tbl[4];

extern ST00_ACTOR_FUNC_B st00_em1f_tbl[];

// A row of st00_em1d_02_param_tbl (by ST00_SWAY's variant_3): where it starts and how it turns
// and bobs.
typedef struct
{
    sint16 x;        // 0
    sint16 y;        // 2: also the height bobbed about
    sint16 z;        // 4
    uint16 rot_6;    // 6
    uint16 speed_8;  // 8
    uint16 spin_A;   // A
    uint16 height_C; // C
    uint16 period_E; // E
} ST00_SWAY_DATA;

extern ST00_SWAY_DATA st00_em1d_02_param_tbl[];

void st00_em1d_02_init(ST00_SWAY *wp);

sint32 SquareRoot0(sint32 v);
sint32 ratan2(sint32 y, sint32 x);

void Cd_read_sync(void);

void st00_w48_04_particles_open(STAGE_FX *wp);

// A palette range of r3_st00's blend (st00_eve03_clut_blend): Clut_buf[offset], 16 colors;
// blend 0 copies whole steps instead.
typedef struct
{
    uint16 offset;
    uint16 blend;
} ST00_PAL_RANGE;

extern ST00_PAL_RANGE st00_eve03_pal_range_tbl[];

extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots

// stcom15's control block as the puncher uses it (st00_puncher_damage): its two arms at +0x34.
typedef struct
{
    uint8 reserved00[0x34];
    STAGE_OBJ *part_34;
    STAGE_OBJ *part_38;
} ST00_PAIR_CTL;

sint32 Player_atari_off(void);

// ROCK_NEO: a model's UV block (stcom07's STCOM07_QUAD): u0, v0, u1, v1, u2, v2, u3, v3.
uint8 *Model_face_get(uint32 model, sint32 arg);

void Gauge_open(void *wp, sint32 a1, sint32 a2, sint32 a3, sint32 color);

// Eight bytes of texture coordinates of a model face (Model_face_get, Model_face_uv_set; r3_st0e's
// ST0E_UV8).
typedef struct
{
    uint8 b[8];
} ST00_UV8;

// A model's part list record (8 bytes; r3_st0e's ST0E_PART_REC).
typedef struct
{
    uint8 reserved0[2]; // 0
    uint16 value_2;     // 2
    uint8 reserved4[4]; // 4
} ST00_PART_REC;

typedef struct
{
    uint8 reserved00[0x24];
    ST00_PART_REC *recs_24; // 24
} ST00_MODEL_PARTS;

// A model as st00_w50_08_state_5 reaches it (r3_st0e's ST0E_MODEL).
typedef struct
{
    uint8 reserved00[0x70];
    ST00_MODEL_PARTS *parts_70; // 70
} ST00_MODEL;

// A 0x50-byte slot of a pool whose surface ripples (st00_w50_08_state_5; r3_st0e's ST0E_PANEL).
typedef struct
{
    uint8 flags_0;        // 00
    uint8 reserved01[2];  // 01
    uint8 variant_3;      // 03: 0xA0 animates the surface; 0x40 plays its sound
    uint8 reserved04[4];  // 04
    uint8 routine_0;      // 08
    uint8 routine_1;      // 09
    sint8 uv_frame_A;     // 0A: the texture scroll
    uint8 routine_3;      // 0B
    uint32 cell_C;        // 0C
    void *data_10;        // 10
    ST00_MODEL *model_14; // 14
    union
    {
        STCOM_MATRIX m;
        sint32 words[8];
        struct
        {
            uint8 reserved00[0x14];
            uint32 key_14;   // 2C: the cell value to restore
            sint32 value_18; // 30
            sint32 value_1C; // 34
        } f;
    } matrix_18;          // 18
    STCOM_SVECTOR pos_38; // 38
    uint32 color_40;      // 40
    sint32 cell_44;       // 44: index into the room's cell table
    uint32 count_48;      // 48: frames since the last sound
    uint8 reserved4C[4];  // 4C
} ST00_POOL;

extern ST00_UV8 st00_w50_08_uv_tbl[16]; // the surface's texture coordinates
extern uint16 st00_w50_08_heights[25];   // its vertices' heights

void Model_face_uv_set(void *model, sint32 id, ST00_UV8 *uv);

// A 0x10C-byte slot (Open_SHL_WORK) as st00_bomb_thrower_chase fires it (the bomb): STAGE_PIECE
// with two more words.
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 reserved04[0x10];            // 04
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x38];            // 2C
    sint16 angle_64;                   // 64
    uint8 reserved66[0x36];            // 66
    sint32 value_9C;                   // 9C
    sint32 value_A0;                   // A0
    uint8 reservedA4[0x68];            // A4
} ST00_SHOT;

// routine_1 handlers (st00_bomb_thrower_main)
extern STAGE_STCOM15_FUNC_4E0 st00_bomb_thrower_action_tbl[];

// The hit records of r3_st00's two targets (st00_w50_08_main, by variant_3 & 1): Set_Atari's
// hit bits and where the hit came from.
typedef union
{
    struct
    {
        uint32 hit_0;         // 0: damage (low 24 bits) and kind bits
        uint32 value_4;       // 4
        STCOM_SVECTOR from_8; // 8: pad 0 when the player hit it
    } f;
    uint32 words[4];
} ST00_HIT_REC;

extern ST00_HIT_REC st00_w50_08_hits[2];

typedef void (*ST00_STCOM19_FUNC)(ST00_STCOM19_WORK *wp);

extern ST00_STCOM19_FUNC st00_stcom19_move_tbl[]; // by routine_0 (st00_stcom19_move)

void ApplyMatrix(STCOM_MATRIX *m, STCOM_SVECTOR *v, STCOM_FIXED_VECTOR *out);

// Four bytes per model part from +0xF8 of a 0x3C0-byte slot; byte 3 is -1 while the part is hidden
// (st00_puncher_die).
typedef struct
{
    uint8 value_0;      // 0
    uint8 reserved1[2]; // 1
    sint8 hide_3;       // 3
} ST00_PART_FLAGS;

// A 0x3C0-byte slot seen through its part flags.
typedef struct
{
    uint8 reserved00[0xF8];        // 00
    ST00_PART_FLAGS part_F8[0x18]; // F8
} ST00_PARTS_VIEW;

#define ST00_PART_FLAGS_F8(wp) (((ST00_PARTS_VIEW *)(wp))->part_F8)

// A scratch rotation, or a saved position (st00_puncher_arm_main).
extern STCOM_SVECTOR st00_puncher_arm_rot_tmp[];
// A scratch scale, or a saved 16.16 position.
extern STCOM_FIXED_VECTOR st00_puncher_arm_scale_tmp[];

typedef void (*ST00_PART_FUNC)(ST00_PART *wp);

extern ST00_PART_FUNC st00_puncher_arm_action_tbl[]; // by routine_1

sint32 st00_puncher_arm_damage(ST00_OBJ *wp);

void st00_puncher_arm_main(ST00_PART *wp);

#endif
