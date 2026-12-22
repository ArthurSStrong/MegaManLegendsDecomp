#ifndef ST1D_H
#define ST1D_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom18.h"
#include "stage_common/stcom23.h"
#include "stage_common/stcom16.h"

// A view of the work slots r3_st1d's remaining routines take, with the fields named by offset
// (generated from their accesses; the objects differ, so a field may mean different things).
// A spark point (st1d_w5a4_14_action_2): the joint it starts from and its offset.
typedef struct
{
    uint8 joint_0;          // 00
    uint8 reserved01;       // 01
    STCOM_SVECTOR offset_2; // 02
} ST1D_SPARK_POINT;

// A hit result of Set_Atari: damage in the low 24 bits, kind bits above.
typedef struct
{
    uint32 hit;
    uint32 value_4;
} ST1D_HIT;

// The block at +0x3E0 of the object that throws sparks (st1d_w5a4_14_action_2).
typedef struct
{
    STCOM_FIXED_VECTOR pos_0; // 00: pos_10 in 16.16
    STCOM_SVECTOR pos_10;     // 10: a hit box's center
    ST1D_HIT hit_18[4];       // 18
    STCOM_SVECTOR offset_38;  // 38
    uint8 reserved40[6];      // 40
    sint16 turn_46;           // 46: the view's value_426
    sint16 angle_48;          // 48: the view's value_428
    uint8 reserved4A[2];      // 4A
    sint16 timer_4C;          // 4C
    sint16 count_4E;          // 4E
    sint16 timer_50;          // 50: the view's value_430
    union
    {
        uint16 h;        // a new random number every frame (the view's value_432)
        uint8 b;         // the spark point, and the spark's look in the low two bits
    } rand_52;           // 52
    uint8 reserved54[4]; // 54
    uint8 node_58;       // 58: the view's value_438, an index into st1d_w5a4_14_node_tbl
    uint8 child_59;      // 59: the view's value_439
    uint8 partner_5A;    // 5A: the view's partner_id_43A
    uint8 routine_5B;    // 5B: the view's value_43B
    uint8 limit_5C;      // 5C
} ST1D_SPARK;

// The spark block at +0x308 of the second object that throws sparks (st1d_em48_action_2).
typedef struct
{
    uint8 reserved00[0x38];  // 00
    STCOM_SVECTOR offset_38; // 38
    uint8 reserved40[6];     // 40
    uint8 value_46;          // 46: the spark point, and the spark's look in the low two bits
    uint8 reserved47;        // 47
    sint8 timer_48;          // 48
} ST1D_SPARK2;

// A spark of a stunned object (st1d_shooter_die_tbl, by stun.timer_5): the joint and the look.
typedef struct
{
    uint8 joint_0;
    uint8 look_1;
} ST1D_STUN_SPARK;

// The control block at +0x348 of the turning enemy (st1d_shooter_init; the view's ext from +0x20).
typedef struct
{
    STCOM_SVECTOR pos_0;  // 348
    sint32 hit_8;         // 350
    sint32 value_C;       // 354
    uint8 reserved10[8];  // 358
    uint8 track_18[0x48]; // 360
    sint32 ground_60;     // 3A8: Scr_collision_check's result
    sint16 angle_64;      // 3AC: the rotation.y to turn back to
    uint16 stagger_66;    // 3AE: damage taken since the last stun
    uint8 reserved68[2];  // 3B0
    uint16 rand_6A;       // 3B2
    uint8 flags_6C;       // 3B4
} ST1D_CTL;

// The view's control block at +0x348.
#define ST1D_CTL_OF(wp) ((ST1D_CTL *)((uint8 *)&(wp)->ext + 0x20))

// A room-entry destination per room (st1d_w50_35_room_dest_tbl, st1d_w50_35_state_6): copied to
// Room_entry from +8.
typedef struct
{
    sint16 x_0;   // 0
    sint16 y_2;   // 2
    sint16 z_4;   // 4
    sint16 rot_6; // 6: to Room_entry.rot
    uint8 room_8; // 8: to Room_entry.room
    uint8 reserved9;
} ST1D_ENTRY_DEST;

// The panels st1d_w50_35_panels_open spawns on every cell whose attribute is key_0 or type_4:
// records 0 and 2 for the first pair, 1 and 3 for the second.
typedef struct
{
    uint32 key_0;  // 00
    uint32 type_4; // 04
    sint16 x_8;    // 08
    sint16 y_A;    // 0A
    sint16 z_C;    // 0C
    sint8 dir_E;   // 0E
    uint8 value_F; // 0F
} ST1D_PANEL_SPAWN;

// The rooms that have them: stage 0xFF ends the table.
typedef struct
{
    uint8 stage;
    uint8 room;
    uint8 reserved2[2];
    ST1D_PANEL_SPAWN *list;
} ST1D_PANEL_ROOM;

// The control block at +0x308 of an arm (st1d_em48_tbl's routines; ST1D_SPARK2 views it too).
typedef struct
{
    STCOM_FIXED_VECTOR pos_0; // 308: pos_10 in 16.16
    STCOM_SVECTOR pos_10;     // 318: a hit box's center
    ST1D_HIT hit_18[4];       // 320
    STCOM_SVECTOR offset_38;  // 340
    uint8 reserved40[2];      // 348
    uint16 stagger_42;        // 34A
    uint8 reserved44[2];      // 34C
    uint16 rand_46;           // 34E
    sint8 timer_48;           // 350
    uint8 reserved49[0x6F];   // 351
} ST1D_ARM_CTL;

// A 0x3C0-byte arm of an object (st1d_em48_tbl's routines): placed by its owner's bone matrices.
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03: the bone it hangs from
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 parent_C;                         // 0C: the object it belongs to
    sint8 owner_D;                          // 0D: the object whose bones place it
    uint8 flags_E;                          // 0E
    uint8 value_F;                          // 0F
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0xA];                  // 64
    sint16 life_6E;                         // 6E
    uint8 reserved70[3];                    // 70
    sint8 power_73;                         // 73
    uint8 reserved74[4];                    // 74
    sint32 box_78;                          // 78
    uint8 reserved7C[0x30];                 // 7C
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158
    STCOM_MATRIX matrix_160;                // 160
    STCOM_SVECTOR joints_180[0x11];         // 180
    uint8 reserved208[0x100];               // 208
    ST1D_ARM_CTL ctl;                       // 308
} ST1D_ARM;

typedef void (*ST1D_ARM_FUNC)(ST1D_ARM *wp);

// Starts an animation unless it is already running.
#define ST1D_ARM_ANIM(wp, n)                                                                       \
    do                                                                                             \
    {                                                                                              \
        (wp)->anim_AC = (n);                                                                       \
        if ((wp)->anim_prev_AD != (n))                                                             \
        {                                                                                          \
            (wp)->anim_prev_AD = (n);                                                              \
            EM_Char_Set2((wp), (wp)->anim_AC, 0);                                                  \
        }                                                                                          \
    } while (0)

// The objects an arm reaches through Obj_id_work: their bone matrices from +0x208.
typedef struct
{
    sint8 flags_0;              // 00
    uint8 reserved01[0xB];      // 01
    sint8 flags_C;              // 0C
    sint8 arm_D;                // 0D
    sint8 arm_E;                // 0E
    sint8 timer_F;              // 0F
    uint8 reserved10[0x5E];     // 10
    sint16 life_6E;             // 6E
    uint8 reserved70[0x42];     // 70
    sint16 life_prev_B2;        // B2
    uint8 reservedB4[0x154];    // B4
    STCOM_MATRIX matrix_208[8]; // 208
} ST1D_ARM_OWNER;

// An owner's bone matrix (retail adds the index to the base before the field offset).
#define ST1D_BONE_MATRIX(owner, i) ((STCOM_MATRIX *)((uint8 *)(owner) + ((i) << 5) + 0x208))

// The timers at +0x1D8 of the turning enemy (st1d_shooter_attack; STCOM16_STUN's place in stcom16).
typedef struct
{
    sint16 timer_0; // 1D8
    sint16 count_2; // 1DA: shots left
    sint8 delay_4;  // 1DC: frames to the next shot
    uint8 value_5;  // 1DD
    uint8 index_6;  // 1DE: the next shot's direction (0..15)
} ST1D_SHOT;

// The 0x10C-byte shot st1d_shooter_fire fires (Open_SHL_WORK).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 value_4;                     // 04
    uint8 reserved05[0xA];             // 05
    sint8 type_F;                      // 0F: 0x10 or 9
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0xE0];            // 2C
} ST1D_SHOT_OBJ;

// The gunner st1d_gunner_base_init spawns: copied into a new 0x3C0 slot
// (st1d_gunner_base_spawn_tbl, by the base's value_C).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 value_4;          // 04
    uint8 value_5;          // 05
    uint8 reserved06;       // 06
    uint8 rotation_7;       // 07: rotation.y / 16
    sint32 value_8;         // 08: to the slot's +0xC
    STCOM_SVECTOR position; // 0C
} ST1D_SPAWN_REC;

typedef struct ST1D_VIEW ST1D_VIEW;

typedef void (*ST1D_VIEW_FUNC)(ST1D_VIEW *wp);
struct ST1D_VIEW
{
    sint8 flags_0;                          // 0
    uint8 work_id_1;                        // 1
    uint8 kind_2;                           // 2
    uint8 variant_3;                        // 3
    uint8 value_4;                          // 4
    uint8 reserved5[0x3];                   // 5
    uint8 routine_0;                        // 8
    uint8 routine_1;                        // 9
    uint8 routine_2;                        // A
    uint8 routine_3;                        // B
    sint8 flags_C;                          // C
    sint8 value_D;                          // D
    sint8 value_E;                          // E
    sint8 value_F;                          // F
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    union
    {
        sint16 h[2];
        uint16 uh[2];
        sint32 w[1];
    } u_44; // 44
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_48;                      // 48
    uint8 reserved4C[0x2];       // 4C
    uint16 acc_y_4E;             // 4E
    uint8 reserved50[0x4];       // 50
    STCOM_SVECTOR rotation;      // 54
    STCOM_SVECTOR rotation_prev; // 5C
    union
    {
        sint8 b[4];
        sint16 h[2];
        sint32 w[1];
    } u_64;                // 64
    uint8 reserved68[0x6]; // 68
    sint16 life_6E;        // 6E
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_70; // 70
    union
    {
        uint8 b[4];
        sint32 w[1];
    } u_74;                 // 74
    uint8 *box_78;          // 78
    uint8 reserved7C[0x4];  // 7C
    sint32 dist_80;         // 80
    uint8 reserved84[0x20]; // 84
    uint8 frame_A4;         // A4
    uint8 reservedA5[0x1];  // A5
    sint8 step_flag_A6;     // A6
    sint8 step_ctl_A7;      // A7
    uint8 reservedA8[0x4];  // A8
    uint8 anim_AC;          // AC
    uint8 anim_prev_AD;     // AD
    uint8 reservedAE[0x2];  // AE
    sint16 life_max_B0;     // B0
    sint16 life_prev_B2;    // B2
    uint8 reservedB4[0x10]; // B4
    sint32 value_C4;        // C4
    sint16 value_C8;        // C8
    uint8 value_CA;         // CA
    uint8 value_CB;         // CB
    uint8 reservedCC[0x2F]; // CC
    sint8 value_FB;         // FB
    uint8 reservedFC[0x5C]; // FC
    sint32 value_158;       // 158
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_15C;                  // 15C
    sint32 value_160;         // 160
    sint32 value_164;         // 164
    sint32 value_168;         // 168
    sint32 value_16C;         // 16C
    sint32 value_170;         // 170
    sint32 value_174;         // 174
    sint32 value_178;         // 178
    sint32 value_17C;         // 17C
    STCOM_SVECTOR vec_180[3]; // 180: joint positions
    uint8 reserved198[0x8];   // 198
    uint16 value_1A0;         // 1A0
    uint16 value_1A2;         // 1A2
    uint16 value_1A4;         // 1A4
    uint8 reserved1A6[0x12];  // 1A6
    uint16 joint_x_1B8;       // 1B8
    uint16 joint_y_1BA;       // 1BA
    uint16 joint_z_1BC;       // 1BC
    uint8 reserved1BE[0x1A];  // 1BE
    sint16 timer_1D8;         // 1D8
    uint8 reserved1DA[0x2];   // 1DA
    sint8 timer_1DC;          // 1DC
    uint8 value_1DD;          // 1DD
    uint8 value_1DE;          // 1DE
    uint8 reserved1DF[0x1];   // 1DF
    uint16 joint_x_1E0;       // 1E0
    uint16 joint_y_1E2;       // 1E2
    uint16 joint_z_1E4;       // 1E4
    uint8 reserved1E6[0x13A]; // 1E6
    sint32 value_320;         // 320
    uint8 reserved324[0x4];   // 324
    STAGE_ACTOR_EXT ext;      // 328
    uint8 reserved3C0[0x38];  // 3C0
    sint32 hit_3F8;           // 3F8
    uint8 reserved3FC[0x4];   // 3FC
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_400;                  // 400
    uint8 reserved404[0x4];   // 404
    sint32 hit_408;           // 408
    uint8 reserved40C[0x4];   // 40C
    sint32 hit_410;           // 410
    uint8 reserved414[0xC];   // 414
    uint16 center_x_420;      // 420
    sint16 value_422;         // 422
    uint16 center_z_424;      // 424
    uint16 spin_426;          // 426
    sint16 orbit_rot_428;     // 428
    sint16 radius_42A;        // 42A
    sint16 timer_42C;         // 42C
    sint16 value_42E;         // 42E
    sint16 timer_430;         // 430
    sint16 random_432;        // 432
    uint16 stagger_434;       // 434
    uint8 reserved436[0x2];   // 436
    uint8 node_no_438;        // 438
    uint8 child_id_439;       // 439
    uint8 partner_id_43A;     // 43A
    uint8 value_43B;          // 43B
    uint8 value_43C;          // 43C
    uint8 reserved43D[0x167]; // 43D
};

// A 10-byte record of a position table (x, z, then three values).
typedef struct
{
    sint16 x;       // 0
    sint16 z;       // 2
    uint16 value_4; // 4
    uint16 value_6; // 6
    uint8 kind_8;   // 8
    uint8 value_9;  // 9
} ST1D_POS_REC;

extern STAGE_SLOT_FUNC *st1d_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st1d_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st1d_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st1d_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st1d_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st1d_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st1d_room_script_tbl[];
extern STAGE_OBJ_FUNC st1d_w5a4_14_action_1_tbl[];
extern STAGE_OBJ_FUNC st1d_eve1a_tbl[];
extern STAGE_OBJ_FUNC st1d_eve1a_init_tbl[];
extern STAGE_OBJ_FUNC st1d_em48_action_1_tbl[];
extern STAGE_OBJ_FUNC st1d_stcom16_claw_tbl[];
extern STCOM16_FUNC st1d_stcom16_move_tbl[]; // routine_0 handlers (st1d_stcom16_move)
extern STCOM16_FUNC st1d_stcom16_patrol_tbl[]; // routine_2 handlers (st1d_stcom16_patrol)
extern STCOM16_FUNC st1d_stcom16_charge_tbl[]; // routine_2 handlers (st1d_stcom16_charge)
extern STCOM16_KIND **Em_param_tbl;
extern STCOM16_FUNC st1d_stcom16_jump_tbl[]; // routine_2 handlers (st1d_stcom16_jump)
extern STCOM16_FUNC st1d_stcom16_vanish_tbl[]; // routine_2 handlers (st1d_stcom16_vanish)
extern ST1D_SPAWN_REC st1d_gunner_base_spawn_tbl[];
extern void *st1d_room_layer_tbl[];
extern void *st1d_room_spawn_tbl[];
extern void *st1d_room_exit_tbl[];
extern uint8 st1d_room_fog_tbl[][0x28];
extern uint8 st1d_room_shade_tbl[][8];
extern sint32 st1d_room_shade_idx[];
extern STAGE_SLOT_FUNC st1d_w5a4_14_tbl[];
extern STAGE_SLOT_FUNC st1d_w5a4_14_action_tbl[];
extern STAGE_SLOT_FUNC st1d_w5a4_14_spawn_tbl[];
extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots
extern STAGE_SLOT_FUNC st1d_w5a4_14_path_tbl[];
extern uint16 D_80114AB4[];
extern uint16 D_80114AB6[];
extern ST1D_SPARK_POINT st1d_w5a4_14_spark_joint_tbl[];
extern STAGE_SLOT_FUNC st1d_gunner_action_tbl[];
extern uint8 st1d_gunner_box[];
extern uint8 st1d_gunner_attack_rate_tbl[];
extern STCOM_SVECTOR st1d_gunner_damage_origin;
extern STAGE_SLOT_FUNC st1d_gunner_base_tbl[];
extern STAGE_SLOT_FUNC st1d_gunner_base_action_tbl[];
extern uint8 st1d_gunner_base_box[];
extern sint16 st1d_gunner_base_fx_ofs_tbl[];
extern ST1D_ARM_FUNC st1d_em48_tbl[];
extern ST1D_ARM_FUNC st1d_em48_action_tbl[];
extern ST1D_SPARK_POINT st1d_em48_spark_joint_tbl[];
extern STAGE_SLOT_FUNC st1d_shooter_tbl[];
extern STAGE_SLOT_FUNC st1d_shooter_action_tbl[];
extern STAGE_SLOT_FUNC st1d_shooter_pick_attack_tbl[];
extern ST1D_STUN_SPARK st1d_shooter_die_tbl[];
extern uint8 D_80114DF1[];
extern uint16 st1d_shooter_fire_angle_tbl[];
extern uint8 st1d_shooter_box[];
extern STAGE_SLOT_FUNC st1d_em59_tbl[];
extern uint8 st1d_stcom16_box[];
extern STAGE_SLOT_FUNC st1d_stcom16_state_tbl[];
extern STAGE_PANEL_ROOM st1d_stcom19_spawn_tbl[];
extern STAGE_PANEL_OFFSET st1d_stcom19_spawn_offset_tbl[];
extern STAGE_SLOT_FUNC st1d_w50_35_tbl[];
extern ST1D_PANEL_ROOM st1d_w50_35_room_tbl[];
extern ST1D_ENTRY_DEST st1d_w50_35_room_dest_tbl[];
extern uint8 st1d_w50_35_model[];
extern sint16 st1d_eve1a_z_tbl[];
extern sint32 st1d_eve1a_flag_tbl[]; // a scene flag per room
extern sint32 st1d_eve1a_count_flag_tbl[]; // three scene flags
extern sint32 st1d_eve1a_fade_flag_tbl[];
extern STCOM_SVECTOR st1d_gunner_base_save_pos[1];
extern STCOM_FIXED_VECTOR st1d_gunner_base_save_fixed[1];
// The attribute of the cell st1d_w50_35_panels_open spawns panels on.
extern uint32 st1d_w50_35_cell_attr;
extern uint16 D_8015C000[];
extern uint16 D_8015C002[];
extern uint16 D_8015C004[];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern void *D_80164008[];
extern ST1D_POS_REC st1d_w5a4_14_node_tbl[];

void st1d_slot_tbl_set(void);
void st1d_w5a4_14_close(STAGE_OBJ *wp);
void st1d_w5a4_14_action_1(STAGE_OBJ *wp);
void st1d_w50_35_state_2(STAGE_OBJ *wp);
void st1d_w50_35_state_7(STAGE_OBJ *wp);
void st1d_eve1a_move(STAGE_OBJ *wp);
void st1d_eve1a_init(STAGE_OBJ *wp);
void st1d_eve1a_main(STAGE_OBJ *wp);
void st1d_em48_close(STAGE_OBJ *wp);
void st1d_em48_action_1(STAGE_OBJ *wp);
void st1d_shooter_close(STAGE_OBJ *wp);
void st1d_em59_close(STAGE_OBJ *wp);
void st1d_stcom16_erase(STAGE_OBJ *wp);
void st1d_stcom16_claw(STAGE_OBJ *wp);
void st1d_stcom16_ground_check(STCOM16_WORK *wp);
sint32 Scr_height_check(void *wp);
void st1d_stcom16_look_turn(STCOM16_WORK *wp);
void st1d_stcom16_chase(STCOM16_WORK *wp);
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
sint32 Search_Player(void *track, void *wp);
#ifdef __wasm32__
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos);
#else
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos, STCOM_EFFECT *effect);
#endif
// Obj_item_drop as st1d_shooter_die calls it: with two arguments (retail leaves a2 unset).
void func_80047148_2(void *wp, STCOM_SVECTOR *pos) __asm__("Obj_item_drop");
void st1d_em48_action_1_1(STAGE_OBJ *wp);
void st1d_w50_35_state_4(STAGE_OBJ *wp);
void st1d_w5a4_14_action_1_4(STAGE_OBJ *wp);
void st1d_em48_action_1_0(STAGE_OBJ *wp);
void st1d_gunner_stand(ST1D_VIEW *wp);
void st1d_stcom16_charge_wait(ST1D_VIEW *wp);
void st1d_gunner_close(ST1D_VIEW *wp);
void st1d_gunner_base_spin(ST1D_VIEW *wp);
void st1d_stcom16_jump_start(ST1D_VIEW *wp);
void st1d_stcom16_look_end(ST1D_VIEW *wp);
void st1d_stcom16_vanish_run_start(ST1D_VIEW *wp);
void st1d_stcom16_jump_land(ST1D_VIEW *wp);
void st1d_em59_move(STAGE_OBJ *wp);
void st1d_w5a4_14_action_1_2(ST1D_VIEW *wp);
void st1d_shooter_recover(ST1D_VIEW *wp);
sint32 st1d_gunner_base_damage(ST1D_VIEW *wp);
void st1d_gunner_base_main(ST1D_VIEW *wp);
void st1d_w5a4_14_turn_step(ST1D_VIEW *wp);
void st1d_w5a4_14_node_snap(ST1D_VIEW *wp);
void st1d_w5a4_14_turn_start(ST1D_VIEW *wp);
void st1d_shooter_move(ST1D_VIEW *wp);
void st1d_stcom19_spawn(void);
// Open_WORK_50_index is declared in stage_common/stage.h.
void st1d_stcom16_turn_back(STCOM16_WORK *wp);
void st1d_stcom16_charge_stop(STCOM16_WORK *wp);
void st1d_stcom16_bite(STCOM16_WORK *wp);
void st1d_stcom16_drop_wait(STCOM16_WORK *wp);
void st1d_stcom16_vanish_run(STCOM16_WORK *wp);
void st1d_gunner_base_close(ST1D_VIEW *wp);

void st1d_gunner_wait(ST1D_VIEW *wp);
void st1d_gunner_turn_around(ST1D_VIEW *wp);
sint32 st1d_gunner_pick_attack(ST1D_VIEW *wp);

void Obj_item_drop_n(void *wp, STCOM_SVECTOR *pos, sint32 arg2);
void st1d_gunner_spin_main(ST1D_VIEW *wp);

void st1d_gunner_turn(ST1D_VIEW *wp);

void st1d_gunner_back_off(ST1D_VIEW *wp);

// A ROCK_NEO record per object kind (Em_param_tbl), past stcom16's fields.
typedef struct
{
    uint8 reserved00[0xF];
    uint8 track_F; // 0F
} ST1D_KIND;

STAGE_OBJ *Obj_id_work(sint32 id);

extern STAGE_SLOT_FUNC st1d_gunner_tbl[];
extern STCOM_SVECTOR st1d_gunner_save_pos[1];
extern STCOM_FIXED_VECTOR st1d_gunner_save_fixed;
extern sint16 st1d_gunner_fx_ofs_tbl[];
void st1d_gunner_move(ST1D_VIEW *wp);

sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);
void st1d_gunner_walk(ST1D_VIEW *wp);

sint32 Angle_range_check(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range,
                         STCOM_FIXED_VECTOR *target, sint32 target_rot, sint32 target_range);
void st1d_gunner_run(ST1D_VIEW *wp);

void st1d_gunner_dash(ST1D_VIEW *wp);

sint32 st1d_gunner_damage(ST1D_VIEW *wp);

void st1d_gunner_base_fire(ST1D_VIEW *wp);

void st1d_room1_script_0(STAGE_ROOM_WORK *wp);
void st1d_room2_script_0(STAGE_ROOM_WORK *wp);

sint32 Search_Player_Ang(void *track, void *wp, sint32 angle);

void Gauge_close(void *wp);

void Sound_key_off_voice(sint32 voice);
void st1d_w50_35_panels_open(void);
extern STCOM16_KIND **Work_5A4_param_tbl; // a second record per kind
void Gauge_open(void *wp, sint32 a1, sint32 a2, sint32 a3, sint32 a4);
void Mem_copy_words(void *src, void *dst, sint32 count);
void st1d_shooter_fire(ST1D_VIEW *wp, uint8 kind);
void Obj_target_vel_set(void *wp, STCOM_SVECTOR *target, sint32 speed);
void Obj_arc_vel_set(void *shot, void *target, sint32 speed, sint32 arg3, sint32 arg4);
void Sce_no_advance(void);
void EM_World_Pos_Calc_Mtx(void *wp, STCOM_MATRIX *m);

extern uint32 Em_work_used;  // allocation masks: 0x3C0 slots
extern uint32 Work_5A4_used; // 0x5A4

#endif
