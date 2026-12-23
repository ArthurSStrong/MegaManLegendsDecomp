#ifndef ST17_H
#define ST17_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom18.h"
#include "stage_common/stcom23.h"

extern void *st17_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st17_room_spawn_tbl[];       // spawn list by room
extern void *st17_room_exit_tbl[];       // exit list by room
extern uint8 st17_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st17_room_shade_tbl[][8];    // by st17_room_shade_idx[room]
extern sint32 st17_room_shade_idx[];
void st17_room_reset(void);
extern STAGE_SLOT_FUNC *st17_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st17_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st17_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st17_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st17_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st17_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st17_room_script_tbl[];
extern sint8 *st17_w5a4_06_01_face_eyes_tbl[];
extern sint8 *st17_w5a4_06_01_face_mouth_tbl[];
extern sint8 *st17_w5a4_06_02_face_eyes_tbl[];
extern sint8 *st17_w5a4_06_02_face_mouth_tbl[];
extern sint8 *st17_w5a4_09_01_face_eyes_tbl[];
extern sint8 *st17_w5a4_09_01_face_mouth_tbl[];
extern sint8 *st17_w5a4_09_02_face_eyes_tbl[];
extern sint8 *st17_w5a4_09_02_face_mouth_tbl[];
extern sint8 *st17_w5a4_0b_01_face_eyes_tbl[];
extern sint8 *st17_w5a4_0b_01_face_mouth_tbl[];
extern sint8 *st17_w5a4_0b_02_face_eyes_tbl[];
extern sint8 *st17_w5a4_0b_02_face_mouth_tbl[];
extern STAGE_OBJ_FUNC st17_w5a4_0f_00_tbl[];
extern STAGE_OBJ_FUNC st17_homing_shot_tbl[];
extern STAGE_OBJ_FUNC st17_burst_flash_tbl[];
extern STAGE_OBJ_FUNC st17_burst_ball_tbl[];
extern STAGE_OBJ_FUNC st17_eve0a_tbl[];
extern STAGE_OBJ_FUNC st17_eve0a_init_tbl[]; // by variant_3

// The room model records with their byte at +0x2F (STAGE_MODEL doesn't name it).
typedef struct
{
    uint8 reserved00[0x2F]; // 00
    sint8 value_2F;         // 2F
    uint8 reserved30[8];    // 30
} ST17_MODEL;

// One zero word of .rodata at this point of the file (INCLUDE_ASM's wrapper, so maspsx drops
// everything else). Retail starts a function's jump tables 8-aligned when it has more than one;
// tools/cc.sh's jt_align only pads between a function's own tables, so the pad before the
// first one comes from here.
#define ST17_RODATA_PAD(NAME)                                                                      \
    void __maspsx_include_asm_hack_##NAME()                                                        \
    {                                                                                              \
        __asm__(".section .rodata # maspsx-keep\n"                                                 \
                "    .word 0 # maspsx-keep\n"                                                      \
                ".text # maspsx-keep\n");                                                          \
    }

#define ST17_MODEL_TBL ((ST17_MODEL *)0x800BBA90)

extern uint8 Room_entry[]; // ROCK_NEO's room-entry request (ROOM_ENTRY)
extern STAGE_SCRIPT_ENTRY st17_event_34_slots_0[];
extern STAGE_SCRIPT_ENTRY st17_event_34_slots_1[];
extern STAGE_SCRIPT_ENTRY st17_event_34_slots_2[];
extern STAGE_SCRIPT_ENTRY st17_event_34_slots_3[];
extern STAGE_SCRIPT_ENTRY st17_event_35_slots_2[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slots_4[];
extern STAGE_SCRIPT_ENTRY st17_event_35_slot[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slot_9[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slot_8[];
void Close_WORK_5A4(void *wp); // frees a 0x5A4-byte work slot
void st17_event_34_entry_set(sint32 unused, uint8 mode);
void st17_layer_pos_set(sint8 index, sint8 model);
void st17_event_35_entry_set(void *camera, uint8 mode);
void st17_event_36_entry_set(void *camera, uint8 mode);

// Routines of this module (parameter types from their bodies and callers).
void st17_w5a4_0f_00_end(STAGE_OBJ *wp);
void st17_event_35_script_1_step_0(STAGE_ROOM *wp);
void st17_event_36_script_1_step_4(STAGE_ROOM *wp);
void st17_event_34_script_1_step_3(STAGE_ROOM *wp);
void st17_event_35_script_1_step_11(STAGE_ROOM *wp);
void st17_w5a4_0f_00_action_2_6(STAGE_OBJ *wp);
void st17_burst_flash_end(STAGE_FX *wp);
void st17_event_34_script_1_step_13(STAGE_ROOM *wp);
void st17_em0a_07_pose_5(STAGE_OBJ *wp);
void st17_w5a4_12_02_wait(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_start(STAGE_OBJ *wp);
void st17_event_34_script_1_step_5(STAGE_ROOM *wp);
void st17_event_36_script_1_step_7(STAGE_ROOM *wp);
void st17_event_34_script_1_step_6(STAGE_ROOM *wp);
void st17_event_34_script_1_step_15(STAGE_ROOM *wp);
void st17_em4f_move(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_4(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_2_0(STAGE_OBJ *wp);
void st17_event_34_script_1_step_10(STAGE_ROOM *wp);
void st17_w5a4_0f_00_action_2_5(STAGE_OBJ *wp);
void st17_w5a4_0f_00_circle_start(STAGE_OBJ *wp);
void st17_event_34_script_1_step_7(STAGE_ROOM *wp);
void st17_em27_05_pose_0(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_2_3(STAGE_OBJ *wp);
void st17_w5a4_06_05_move(STAGE_OBJ *wp);
void st17_w5a4_0b_04_move(STAGE_OBJ *wp);
void st17_event_34_script_1_step_16(STAGE_ROOM *wp);
void st17_event_34_script_1_step_4(STAGE_ROOM *wp);
void st17_w5a4_06_05_pose_0(STAGE_OBJ *wp);
void st17_event_34_script_1_step_17(STAGE_ROOM *wp);
void st17_em27_05_pose_1(STAGE_OBJ *wp);
void st17_uv_anim_0(STAGE_OBJ *wp);
void st17_w5a4_0a_01_move(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_2_1(STAGE_OBJ *wp);
void st17_event_34_step_1(STAGE_ROOM *wp);
void st17_event_34_script_1_step_9(STAGE_ROOM *wp);
void st17_event_34_script_1_step_11(STAGE_ROOM *wp);
void st17_event_35_script_1_step_7(STAGE_ROOM *wp);
void st17_burst_ball_fade(STAGE_FX *wp);
void st17_w5a4_0b_01_init(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face);
void st17_w5a4_0b_01_main(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face);
void st17_w5a4_0b_01_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_0b_01_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_0b_04_pose_2(STAGE_OBJ *wp);
void st17_event_36_script_1_step_3(STAGE_ROOM *wp);
void st17_w5a4_0f_00_action_2_start(STAGE_OBJ *wp);
void st17_w5a4_12_02_rise(STAGE_OBJ *wp);
void st17_event_34_script_1_step_12(STAGE_ROOM *wp);
void st17_em0a_07_move(STAGE_OBJ *wp);
void st17_w5a4_12_03_move(STAGE_OBJ *wp);
void st17_event_34_script_1_step_14(STAGE_ROOM *wp);
void st17_event_36_script_1_step_11(STAGE_ROOM *wp);
void st17_uv_anim_1(STAGE_OBJ *wp);
void st17_uv_anim_2(STAGE_OBJ *wp);
void st17_uv_anim_3(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_0(STAGE_OBJ *wp);
void st17_w5a4_0f_01_move(STAGE_OBJ *wp);
void st17_burst_ball_grow(STAGE_FX *wp);
void st17_eve0a_init(STAGE_OBJ *wp);
void st17_em0a_07_pose_0(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_2(STAGE_OBJ *wp);
void st17_w5a4_0b_01_move(STAGE_OBJ *wp);
void st17_em0a_01_move(STAGE_OBJ *wp);
void st17_em00_07_move(STAGE_OBJ *wp);
void st17_w5a4_0f_00_main(STAGE_OBJ *wp);
void st17_w5a4_0f_00_defeat_start(STAGE_OBJ *wp);
void st17_w5a4_0b_04_pose_4(STAGE_OBJ *wp);
void st17_w5a4_12_01_move(STAGE_OBJ *wp);
void st17_event_37_step_1(STAGE_ROOM *wp);
void st17_em4f_pose_0(STAGE_OBJ *wp);
void st17_w5a4_06_05_pose_1(STAGE_OBJ *wp);
void st17_w5a4_0a_00_move(STAGE_OBJ *wp);
void st17_w5a4_0b_04_pose_0(STAGE_OBJ *wp);
void st17_w5a4_06_01_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_06_02_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_09_01_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_09_02_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_0b_01_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_0b_02_face_update(STAGE_OBJ *wp, STAGE_FACE *face);
void st17_w5a4_06_05_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face);
void st17_w5a4_0b_04_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face);
void st17_event_37_step_0(STAGE_ROOM *wp);
void st17_em00_09_pose_0(STAGE_OBJ *wp);
void st17_em0a_06_move(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_0(STAGE_OBJ *wp);
void st17_boss_part_fx_0(STAGE_FX *wp);
void st17_event_37_script_1_step_4(STAGE_ROOM *wp);
void st17_w5a4_0f_00_spread_shot(STAGE_OBJ *wp, sint32 index);
void st17_w5a4_12_03_pose_0(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_3(STAGE_OBJ *wp);
void st17_w5a4_0f_00_init(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_1_1(STAGE_OBJ *wp);
void st17_em66_move(STAGE_OBJ *wp);
void st17_boss_scene(STAGE_OBJ *wp);
void st17_event_36_step_1(STAGE_ROOM *wp);
void st17_w5a4_0b_04_pose_6(STAGE_OBJ *wp);
void st17_w5a4_0f_00_side_shot(STAGE_OBJ *wp, sint32 side, sint32 level);
void st17_w5a4_0f_00_wreck_update(STAGE_OBJ *wp);
void st17_event_36_script_1_step_5(STAGE_ROOM *wp);
void st17_event_35_step_1(STAGE_ROOM *wp);
void st17_event_35_script_1_step_6(STAGE_ROOM *wp);
void st17_burst_flash_init(STAGE_FX *wp);
void st17_em0a_05_move(STAGE_OBJ *wp);
void st17_burst_ball_draw(STAGE_FX *wp);
void st17_event_36_step_0(STAGE_ROOM *wp);
void st17_w5a4_09_03_move(STAGE_OBJ *wp);
void st17_event_35_step_0(STAGE_ROOM *wp);
void st17_em27_01_move(STAGE_OBJ *wp);
void st17_em0a_03_move(STAGE_OBJ *wp);
void st17_w5a4_0b_03_move(STAGE_OBJ *wp);
void st17_w5a4_09_01_move(STAGE_OBJ *wp);
void st17_w5a4_06_03_move(STAGE_OBJ *wp);
void st17_eve0a_main_0(STAGE_OBJ *wp);
void st17_event_34_step_0(STAGE_ROOM *wp);

void st17_em27_02_move(STAGE_OBJ *wp);
void st17_eve0a_main_1(STAGE_OBJ *wp);
void st17_w5a4_06_02_move(STAGE_OBJ *wp);
void st17_em32_03_move(STAGE_OBJ *wp);
void st17_w5a4_09_02_move(STAGE_OBJ *wp);
void st17_w5a4_06_01_move(STAGE_OBJ *wp);
void st17_w5a4_0f_02_move(STAGE_OBJ *wp);
void st17_eve0a_intro_demo(STAGE_OBJ *wp);
void st17_w5a4_0b_02_move(STAGE_OBJ *wp);

void func_80105CF8(STAGE_10C *wp, sint32 angle);

void st17_burst_flash_wait(STAGE_OBJ *wp);

void st17_w5a4_12_02_idle(STAGE_OBJ *wp);

void st17_w5a4_12_03_pose_4(STAGE_OBJ *wp);

void st17_event_35_script_1_step_12(STAGE_ROOM *wp);

void st17_event_37_entry_set(uint8 value);

extern uint8 st17_boss_part_fx_0_uv_tbl[]; // sprite u, v pairs
extern uint8 st17_boss_part_fx_0_uv_tbl_v[];
extern uint8 st17_burst_flash_uv_tbl[];
extern uint8 st17_burst_flash_uv_tbl_v[];
void st17_burst_flash_anim(STAGE_FX *wp);

extern sint8 st17_w5a4_0f_00_bob_tbl[];
void st17_w5a4_0f_00_spread_fire(STAGE_OBJ *wp);
void st17_w5a4_0f_00_action_2_4(STAGE_OBJ *wp);

// A talking face's two lip-sync scripts (ST07_FACE's layout; st17_event_35_face).
typedef struct
{
    sint8 *eyes_0;  // 0: shape, then a byte 0x7E (hold) or 0x7F (loop)
    sint8 *mouth_4; // 4
    sint8 shape_8;  // 8
    sint8 prev_9;   // 9
    sint8 index_A;  // A
    sint8 shape_B;  // B
    sint8 prev_C;   // C
    sint8 index_D;  // D
} ST17_FACE;

// The same with the script positions first (st17_pl_face, st17_event_37_face).
typedef struct
{
    sint8 shape_0;       // 0
    sint8 prev_1;        // 1
    sint8 index_2;       // 2
    sint8 shape_3;       // 3
    sint8 prev_4;        // 4
    sint8 index_5;       // 5
    uint8 reserved06[2]; // 6
    sint8 *eyes_8;       // 8
    sint8 *mouth_C;      // C
} ST17_FACE2;

// Player_work's face shapes (eyes and mouth) at +0x168.
typedef struct
{
    uint8 reserved00[0x168]; // 000
    sint8 eyes_168;          // 168
    sint8 mouth_169;         // 169
} ST17_PL_FACE;

extern ST17_FACE2 st17_pl_face;
extern ST17_FACE st17_event_35_face;
extern ST17_FACE2 st17_event_37_face;
extern sint8 *st17_pl_face_eyes_tbl[];
extern sint8 *st17_pl_face_mouth_tbl[];
extern sint8 *st17_event_35_face_eyes_tbl[];
extern sint8 *st17_event_35_face_mouth_tbl[];
extern sint8 *st17_event_37_face_eyes_tbl[];
extern sint8 *st17_event_37_face_mouth_tbl[];

void st17_eve0a_close(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_em00_09_pose_tbl[];
void st17_em00_09_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_em27_05_pose_tbl[];
void st17_em27_05_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_w5a4_0f_00_action_1_tbl[];
void st17_w5a4_0f_00_action_1(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_w5a4_0f_00_action_2_tbl[];
void st17_w5a4_0f_00_action_2(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_boss_part_fx_tbl[];
void st17_boss_part_fx_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_burst_variant_tbl[];
void st17_burst_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_eve0a_main_tbl[];
void st17_eve0a_main(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_eve1b_variant_tbl[];
void st17_eve1b_move(STAGE_OBJ *wp);

extern STAGE_ROOM2_FUNC st17_event_34_tbl[];
void st17_event_34_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st17_event_35_tbl[];
void st17_event_35_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st17_event_36_tbl[];
void st17_event_36_run(STAGE_ROOM *wp);

extern STAGE_ROOM2_FUNC st17_event_37_tbl[];
void st17_event_37_run(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st17_shl2e_tbl[];
void st17_shl2e_move(STAGE_OBJ *wp);

extern STAGE_OBJ_FUNC st17_em4f_pose_tbl[];

extern STAGE_OBJ_FUNC st17_uv_anim_tbl[];
void st17_uv_anim_move(STAGE_OBJ *wp);

void st17_w5a4_06_03_lips_update(STAGE_OBJ *wp, STAGE_LIPS *lips);
void st17_w5a4_09_03_lips_update(STAGE_OBJ *wp, STAGE_LIPS *lips);
void st17_w5a4_0b_03_lips_update(STAGE_OBJ *wp, STAGE_LIPS *lips);

extern sint8 *st17_w5a4_06_03_lips_eyes_tbl[];
extern sint8 *st17_w5a4_06_03_lips_mouth_tbl[];
extern sint8 *st17_w5a4_09_03_lips_eyes_tbl[];
extern sint8 *st17_w5a4_09_03_lips_mouth_tbl[];
extern sint8 *st17_w5a4_0b_03_lips_eyes_tbl[];
extern sint8 *st17_w5a4_0b_03_lips_mouth_tbl[];

// Routines run on a work slot and its part at +0x88.
typedef void (*ST17_PART_FUNC)(STAGE_OBJ *wp, void *part);

extern ST17_PART_FUNC st17_smoke_variant_tbl[];
extern ST17_PART_FUNC st17_w5a4_03_variant_tbl[];

extern sint16 *st17_w5a4_0b_04_face_tbl[];
void st17_w5a4_0b_04_face_set(STAGE_OBJ *wp, STAGE_FACE16 *face, sint32 index);

extern STAGE_OBJ_FUNC st17_w5a4_06_05_pose_tbl[];

extern STAGE_OBJ_FUNC st17_w5a4_0b_04_pose_tbl[];

void Gauge_life_auto_hide(void);

// Talk routines: the work slot, the scene's script position and the slot's face.
typedef void (*ST17_TALK_FUNC)(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face);

extern ST17_TALK_FUNC st17_w5a4_0b_01_tbl[];

// A marker effect a 0x10C-byte slot leaves where it was (stcom18_move_hit).
typedef struct
{
    uint8 flags_0;            // 00
    uint8 reserved01;         // 01
    uint8 kind_2;             // 02
    uint8 variant_3;          // 03
    uint8 value_4;            // 4
    uint8 reserved5[0x8];     // 5
    sint8 value_D;            // D
    sint8 frame_E;            // E
    uint8 reservedF[0xD];     // F
    sint16 x_1C;              // 1C
    sint16 y_1E;              // 1E
    sint16 z_20;              // 20
    uint8 reserved22[0x16];   // 22
    STCOM_SVECTOR pos_38;     // 38
    uint8 reserved40[4];      // 40
    STCOM_SVECTOR *target_44; // 44: the position it follows
} ST17_MARK;

void st17_boss_part_fx_1(ST17_MARK *wp);
void st17_boss_part_fx_2(ST17_MARK *wp);
void st17_boss_part_fx_3(ST17_MARK *wp);
void st17_boss_part_fx_4(ST17_MARK *wp);

// A hit record: the damage in the low 24 bits, kind bits above.
typedef struct
{
    uint32 hit_0;
    uint32 value_4;
} ST17_HIT;

// The part at a work slot's +0x328 for st17_em0a_01_damage and st17_em0a_01_atari_set: three hit
// spheres.
typedef struct
{
    uint8 reserved00[4];     // 00
    uint16 flags_4;          // 04
    sint16 random_6;         // 06: rand() each frame
    uint8 reserved08[4];     // 08
    STCOM_SVECTOR vec_C[3];  // 0C
    STCOM_SVECTOR pos_24[3]; // 24
    ST17_HIT hit_3C[3];      // 3C
} ST17_PART88;

#define ST17_PART88_OF(wp) ((ST17_PART88 *)((uint8 *)(wp) + 0x328))

typedef void (*ST17_PART88_FUNC)(STAGE_OBJ *wp, ST17_PART88 *part);
extern ST17_PART88_FUNC st17_em0a_01_tbl[];

// Game_work's halfwords at +0x5C and +0x174 as struct fields (st17_em0a_01_damage).
typedef struct
{
    uint8 reserved000[0x5C];  // 000
    sint16 ship_life;         // 05C
    sint16 ship_life_max;     // 05E
    uint8 reserved060[0x114]; // 060
    uint16 value_174;         // 174
} ST17_GAME_WORK;

#define ST17_GAME (*(ST17_GAME_WORK *)&Game_work)

void Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);
void st17_em0a_01_init(STAGE_OBJ *wp, ST17_PART88 *part);
void st17_em0a_01_damage(STAGE_OBJ *wp, ST17_PART88 *part);
void st17_em0a_01_atari_set(STAGE_OBJ *wp, ST17_PART88 *part);
sint32 st17_eve0a_gauge_check(void);
// Routines run on a 0x5A4-byte work slot and its extension at +0x3C0.
typedef void (*ST17_EXT_FUNC)(STAGE_OBJ *wp, void *ext);
extern ST17_EXT_FUNC st17_boss_variant_tbl[];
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
} ST17_SPRITE;

// The state a 0x10C-byte slot keeps at +0xD0 (st17_boss_shot_move's objects).
typedef struct
{
    uint8 flags_0;          // 00: bit 0: done
    uint8 frame_1;          // 01
    uint16 random_2;        // 02
    sint16 timer_4;         // 04
    sint16 value_6;         // 06
    sint16 limit_x_8;       // 08
    sint16 end_x_A;         // 0A
    sint16 value_C;         // 0C
    uint8 value_E;          // 0E
    uint8 reserved0F;       // 0F
    sint16 dx_10;           // 10: the target's offset (st17_boss_shot_chase)
    sint16 dy_12;           // 12
    sint16 dz_14;           // 14
    uint8 reserved16[0x26]; // 16
} ST17_PART_D0;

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
    ST17_SPRITE sprite;                     // 88
    sint32 hit_BC;                          // BC
    sint32 value_C0;                        // C0
    sint32 hit_C4;                          // C4
    sint32 value_C8;                        // C8
    uint32 count_CC;                        // CC
    ST17_PART_D0 part_D0;                   // D0
} ST17_10C;

typedef void (*ST17_10C_FUNC)(ST17_10C *wp, ST17_PART_D0 *part);

extern ST17_10C_FUNC st17_boss_shot_tbl[];
extern ST17_10C_FUNC st17_boss_shot_variant_tbl[];

void st17_boss_shot_atari_set(ST17_10C *wp, ST17_PART_D0 *part);
// The position some 0x10C-byte objects home in on, kept in the slot's count_CC word.
#define ST17_TARGET_CC(wp) (*(STCOM_SVECTOR **)&(wp)->count_CC)
extern uint8 st17_boss_shot_u_tbl[]; // sprite u, v pairs
extern uint8 st17_boss_shot_v_tbl[];
extern uint8 st17_boss_shot_chase_u_tbl[]; // sprite u, v pairs
extern uint8 st17_boss_shot_chase_v_tbl[];
extern sint16 *st17_w5a4_06_05_face_eyes_tbl[];
extern sint16 *st17_w5a4_06_05_face_mouth_tbl[];
void st17_w5a4_06_05_face_set(STAGE_OBJ *wp, STAGE_FACE16 *face, sint32 index);
void st17_screen_glow_draw(uint8 level);
// The smoke column and its puffs (variant_3 0 and 1): the emitter (st17_smoke_column_open)
// sheds a grey puff every few frames (st17_smoke_column_emit); a puff grows and fades while it
// rises (st17_smoke_column_puff_main), and ends when its emitter's routine does.
typedef struct ST17_SPARK ST17_SPARK;

struct ST17_SPARK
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
    ST17_SPARK *owner_2C;   // 2C
    uint8 reserved30[0x18]; // 30
};

typedef void (*ST17_SPARK_FUNC)(ST17_SPARK *wp);

extern ST17_SPARK_FUNC st17_smoke_column_puff_tbl[];

void st17_smoke_column_puff_main(ST17_SPARK *wp);
void st17_smoke_column_puff_init(ST17_SPARK *wp);
void st17_smoke_column_puff_move(ST17_SPARK *wp);
void st17_smoke_column_emit(ST17_SPARK *wp);
void st17_smoke_column_move(ST17_SPARK *wp);
ST17_SPARK *st17_smoke_column_open(STCOM_SVECTOR *pos, sint32 width, sint32 growth, sint16 count,
                          sint32 rise, uint8 flag);

// Records of a table loaded at 0x8015C010; a zero value_4 ends it (st17_eve1b_restore).
typedef struct
{
    sint16 value_0;
    uint8 reserved02[2];
    sint32 value_4;
    uint8 reserved08[4];
} ST17_REC;

#define ST17_REC_TBL ((ST17_REC *)0x8015C010)

// A scratchpad frame counter (stcom08's STCOM08_FRAME).
#define ST17_FRAME (*(uint16 *)0x1F800002)
extern sint16 Sin_tbl[]; // ROCK_NEO's sine table (64 entries)
extern uint32 st17_uv_anim_model_tbl[];
extern STAGE_ANIM st17_uv_anim_1_frames_tbl[];
extern STAGE_ANIM st17_uv_anim_2_frames_tbl[];
extern STAGE_ANIM st17_uv_anim_3_frames_tbl[];
extern STAGE_ANIM st17_uv_anim_4_frames_tbl[];
void st17_uv_anim_open(STAGE_OBJ *wp);
// Copies of stcom23's and stcom18's routines (the files themselves are not linked here).
// A grid of 9 rows of 8 cells kept at a work slot's +0x88 (st17_w5a4_03_move's objects).
typedef struct
{
    STAGE_XYZ *origin_0; // 00
    uint8 state_4;       // 04
    uint8 shade_5;       // 05: subtracted from each color channel
    sint16 frame_6;      // 06: st17_smoke_u_tbl[frame_6 / 4] is the texture u
    uint16 size_8;       // 08
    sint16 x_A;          // 0A
    sint16 y_C;          // 0C
    sint16 z_E;          // 0E
} ST17_CELL;

typedef struct
{
    sint8 mode_0;            // 00: st17_w5a4_03_puff_tbl handler
    uint8 reserved01[2];     // 01
    uint8 count_3[9];        // 03: per row
    uint16 mask_C;           // 0C: rows that also run st17_w5a4_03_draw_tbl
    sint8 kind_E;            // 0E: st17_w5a4_03_draw_tbl handler
    uint8 reserved0F[3];     // 0F
    sint16 frame_12;         // 12
    sint32 value_14;         // 14
    ST17_CELL cell_18[9][8]; // 18
} ST17_GRID;

typedef void (*ST17_GRID_FUNC)(ST17_GRID *grid, ST17_CELL *cell);
typedef void (*ST17_CELL_FUNC)(ST17_CELL *cell, sint32 value);
extern ST17_GRID_FUNC st17_w5a4_03_puff_tbl[];
extern ST17_CELL_FUNC st17_w5a4_03_draw_tbl[];
void st17_w5a4_03_puff_update(ST17_GRID *grid, uint8 row, uint8 col);
extern uint8 st17_smoke_u_tbl[];
extern uint8 st17_w5a4_03_u_tbl[];
extern STAGE_OBJ_FUNC st17_em0a_07_pose_tbl[];
extern sint16 st17_em0a_07_roll_tbl[4]; // roll steps by frame (st17_em0a_07_pose_2)
void st17_burst_balls_open(STAGE_OBJ *wp);
void Ride_carry(STAGE_OBJ *target, STAGE_OBJ *wp);
extern STAGE_OBJ_FUNC st17_w5a4_12_03_pose_tbl[];
extern STAGE_OBJ *st17_eve0a_em0a;
void st17_eve0a_cast_open(STAGE_OBJ *wp);
extern STAGE_SCRIPT_ENTRY st17_event_35_slots_1[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slots_2[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slots_3[];
void st17_em32_03_muzzle_draw(STAGE_XYZ *pos);
// Smoke kept at a work slot's +0x88 (st17_smoke_move): up to 6 rows of 8 puffs, each row rising
// from one origin point.
typedef struct
{
    sint8 mode_0;            // 00: st17_smoke_puff_tbl handler
    uint8 mask_1;            // 01: rows that also run st17_smoke_draw_tbl
    uint8 reserved02;        // 02
    uint8 rows_3;            // 03: rows st17_smoke_rows runs
    uint8 count_4[6];        // 04: per row
    uint8 reserved0A;        // 0A
    sint8 kind_B;            // 0B: st17_smoke_draw_tbl handler
    sint32 frame_C;          // 0C
    sint32 value_10;         // 10
    ST17_CELL cell_14[6][8]; // 14
} ST17_GRID6;

typedef void (*ST17_GRID6_FUNC)(ST17_GRID6 *grid, ST17_CELL *cell);
extern ST17_GRID6_FUNC st17_smoke_puff_tbl[];
extern ST17_CELL_FUNC st17_smoke_draw_tbl[];
void st17_smoke_puff_update(ST17_GRID6 *grid, uint8 row, uint8 col);

extern ST17_HIT st17_w5a4_0f_00_atari_hit_tbl[];       // hits taken this frame (8 records)
extern STCOM_SVECTOR st17_w5a4_0f_00_atari_pos_tbl[8]; // their hit boxes' positions
extern sint8 st17_w5a4_0f_00_atari_joint_tbl[8];         // the joints they sit on
extern sint16 st17_w5a4_0f_00_atari_size_tbl[8];        // their sizes
extern STAGE_OBJ_FUNC st17_w5a4_0f_00_action_tbl[]; // by routine_1 (st17_w5a4_0f_00_main)
void st17_w5a4_0f_00_damage(STAGE_OBJ *wp);
void st17_w5a4_0f_00_atari_set(STAGE_OBJ *wp);
void st17_event_35_fade(STAGE_ROOM *wp);
void st17_event_35_face_eyes_set(sint32 index);
void st17_event_35_face_mouth_set(sint32 index);
void st17_event_35_face_update(ST17_PL_FACE *pl);
void st17_event_34_face_set(sint32 index);
void st17_pl_face_update(ST17_PL_FACE *pl);
void st17_homing_shot_charge_draw(ST17_10C *wp);
// st17_homing_shot_charge_draw's 24 spiral sparks: each one flies for 16 frames from its start,
// spiraling out.
typedef struct
{
    sint16 start_0;  // 0: count_CC when it appears
    sint16 radius_2; // 2
    uint16 angle_4;  // 4
    sint16 height_6; // 6
} ST17_SPIRAL;

extern ST17_SPIRAL st17_homing_shot_spark_tbl[24];
STCOM_SVECTOR st17_homing_shot_aim(ST17_10C *wp);
void st17_homing_shot_burst_draw(ST17_10C *wp);
extern STAGE_SCRIPT_ENTRY st17_event_37_slots_2[];
extern STCOM_SVECTOR st17_event_37_smoke_pos_2[];
void st17_event_37_flash(void);
extern STAGE_SCRIPT_ENTRY st17_event_37_slots_3[];
extern STCOM_SVECTOR st17_event_37_smoke_pos_3[];
extern STCOM_SVECTOR st17_layer_pos_tbl[];
extern uint16 st17_em27_02_roll_tbl[];
extern STAGE_EV *st17_eve0a_w5a4;
void Moji_task_kill(sint32 arg);
void Gauge_boss_clear(void);
void Gauge_close(void *wp);
void st17_eve0a_life_check(STAGE_OBJ *wp);
void Game_logo_kill(sint32 index);
sint32 st17_eve0a_flyers_check(STAGE_OBJ *wp);
extern STAGE_OBJ *st17_eve0a_em66;
extern sint16 Pl_demo_pad[]; // an array: its stores stay ordered against struct accesses

// Player_work's halfwords at +0x126, +0x13E and +0x140, read through a pointer
// (st17_eve0a_intro_demo).
typedef struct
{
    uint8 reserved000[0x126]; // 000
    uint16 value_126;         // 126
    uint8 reserved128[0x16];  // 128
    uint16 value_13E;         // 13E
    uint16 value_140;         // 140
} ST17_PL_KEYS;

// A work slot as st17_eve0a_cast_open sets it up (fields shared by the 0x3C0 and 0x5A4 pools).
typedef struct
{
    uint8 flags_0;                          // 000
    uint8 index_1;                          // 001
    uint8 kind_2;                           // 002
    uint8 variant_3;                        // 003
    uint8 value_4;                          // 004
    uint8 reserved005[3];                   // 005
    uint8 routine_0;                        // 008
    uint8 routine_1;                        // 009
    uint8 routine_2;                        // 00A
    uint8 routine_3;                        // 00B
    uint8 value_C;                          // 00C
    uint8 reserved00D[7];                   // 00D
    STCOM_SVECTOR position;                 // 014
    STCOM_FIXED_VECTOR position_fixed;      // 01C
    STCOM_SVECTOR position_prev;            // 02C
    STCOM_FIXED_VECTOR position_fixed_prev; // 034
    sint16 value_44;                        // 044
    sint16 value_46;                        // 046
    sint16 value_48;                        // 048
    uint8 reserved04A[0xA];                 // 04A
    STCOM_SVECTOR rotation;                 // 054
    STCOM_SVECTOR rotation_prev;            // 05C
    uint8 reserved064[0xA];                 // 064
    sint16 life_6E;                         // 06E
    uint8 reserved070[0x3C];                // 070
    uint8 anim_AC;                          // 0AC
    uint8 anim_prev_AD;                     // 0AD
    uint8 reserved0AE[2];                   // 0AE
    sint16 value_B0;                        // 0B0
    uint8 reserved0B2[0x276];               // 0B2
    STAGE_OBJ *owner_328;                   // 328
    uint8 reserved32C[0x94];                // 32C
    STAGE_OBJ *owner_3C0;                   // 3C0
} ST17_SLOT;

// ROCK_NEO's per-kind records (Em_param_tbl), only the bytes read here.
typedef struct
{
    uint8 reserved00[8]; // 00
    uint8 life_8;        // 08: in units of 32
    uint8 reserved09;    // 09
    uint8 value_A;       // 0A
    uint8 life_B;        // 0B: added per part, in units of 32
    uint8 life_C;        // 0C: in units of 16
} ST17_KIND;

extern ST17_KIND **Em_param_tbl;

// An effect slot (STAGE_FX's layout) with twelve (angle, speed) byte pairs from +0x28: a burst
// of sparks around a work slot (st17_burst_ball_wait, st17_burst_ball_draw).
typedef struct
{
    uint8 flags_0;        // 00
    uint8 reserved01;     // 01
    uint8 kind_2;         // 02
    uint8 variant_3;      // 03
    uint8 reserved04[4];  // 04
    uint8 routine_0;      // 08
    uint8 routine_1;      // 09
    uint8 routine_2;      // 0A
    uint8 routine_3;      // 0B
    sint8 value_C;        // 0C: the owner's id
    sint8 timer_D;        // 0D
    sint8 frame_E;        // 0E
    sint8 type_F;         // 0F
    uint8 reserved10[4];  // 10
    uint32 mode_14;       // 14
    uint32 color_18;      // 18
    sint16 x_1C;          // 1C
    sint16 y_1E;          // 1E
    sint16 z_20;          // 20
    uint8 u_22;           // 22
    uint8 v_23;           // 23
    uint16 w_24;          // 24
    uint16 h_26;          // 26
    uint8 pair_28[12][2]; // 28
} ST17_BURST;

void st17_burst_ball_wait(ST17_BURST *wp);
void Gauge_open(void *wp, sint32 a1, sint32 a2, sint32 a3, uint32 a4);
void Gauge_boss_set(sint32 a0, sint32 a1, uint8 a2);
extern STAGE_OBJ *st17_eve0a_flyer_tbl[];
// A jointed model's record at a work slot's +0x440: the model's 0x5A4-byte slot
// (st17_w5a4_03_open) and the nine joint rotations it draws with.
typedef struct
{
    void *slot_0;           // 00
    STCOM_SVECTOR rot_4[9]; // 04
} ST17_RIG;

void st17_w5a4_0f_01_smoke_pos_set(STAGE_OBJ *wp, ST17_RIG *rig);
// Routines of a jointed model: the work slot, the scene's script position and its rig.
typedef void (*ST17_RIG_FUNC)(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST17_RIG *rig);
extern ST17_RIG_FUNC st17_w5a4_0f_01_tbl[];
void st17_w5a4_0f_01_init(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST17_RIG *rig);
void st17_w5a4_0f_01_wait(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST17_RIG *rig);
void st17_w5a4_0f_01_run(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST17_RIG *rig);
// Creates the model for a jointed work slot (a 0x5A4-byte slot); NULL when none is free.
void *st17_w5a4_03_open(STAGE_OBJ *wp, sint8 kind, STCOM_SVECTOR *rot);

// Two jointed models side by side, at a work slot's +0x400: their 0x5A4-byte slots and
// eighteen joint positions (nine for each), placed from st17_w5a4_12_02_smoke_offset_tbl
// (st17_w5a4_12_02_smoke_pos_set).
typedef struct
{
    void *slot_0;            // 00
    void *slot_4;            // 04
    STCOM_SVECTOR pos_8[18]; // 08
} ST17_RIG2;

typedef void (*ST17_RIG2_FUNC)(STAGE_OBJ *wp, ST17_RIG2 *rig);
extern ST17_RIG2_FUNC st17_w5a4_12_02_tbl[];
extern STCOM_SVECTOR st17_w5a4_12_02_smoke_offset_tbl[];
void st17_w5a4_12_02_init(STAGE_OBJ *wp, ST17_RIG2 *rig);
void st17_w5a4_12_02_smoke_pos_set(STAGE_OBJ *wp, ST17_RIG2 *rig);
// A 0x10C-byte work slot the boss spawns: its homing shots (kind 2, st17_boss_homing_open) and its
// shots (kind 7, st17_boss_side_shot and st17_boss_center_shot).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01;                  // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 value_4;                     // 04
    uint8 reserved05[7];               // 05
    sint8 value_C;                     // 0C
    sint8 value_D;                     // 0D
    sint8 value_E;                     // 0E
    uint8 value_F;                     // 0F
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STAGE_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    STAGE_FIXED vel_xy_44;             // 44: with vel_z_48, the velocity
    STAGE_FIXED vel_z_48;              // 48
    STAGE_FIXED acc_xy_4C;             // 4C
    sint16 acc_z_50;                   // 50: with acc_xy_4C, the acceleration
    uint8 reserved52[0x3A];            // 52
    STAGE_MATRIX matrix_8C;            // 8C
    STCOM_SVECTOR position_AC;         // AC
    sint32 color_B4;                   // B4
    void *target_B8;                   // B8
    uint8 reservedBC[0x10];            // BC
    void *target_CC;                   // CC
    uint8 reservedD0[0x3C];            // D0
} ST17_SHOT;

// The boss's record at its 0x5A4-byte work slot's +0x3C0 (st17_boss_init sets it up): twelve
// parts, each with its life, its hits this frame and a timer that runs while it is broken.
typedef struct
{
    uint8 reserved00[4];      // 000
    ST17_SHOT *homing_4;      // 004: st17_boss_homing_open's two homing shots
    ST17_SHOT *homing_8;      // 008
    STAGE_OBJ *model_C;       // 00C: st17_w5a4_03_open's model
    STAGE_OBJ *model_10;      // 010: st17_smoke_open_variant's model
    uint16 flags_14;          // 014
    sint16 random_16;         // 016: rand() each frame
    sint16 timer_18;          // 018
    sint16 timer_1A;          // 01A
    sint16 y_1C;              // 01C: the height it bobs about
    uint8 shot_type_1E;       // 01E
    uint8 phase_1F;           // 01F: palette flash step (0..0x1F)
    STCOM_SVECTOR pos_20[16]; // 020: the parts' positions
    sint16 life_A0[12];       // 0A0
    sint16 life_max_B8[12];   // 0B8
    ST17_HIT hit_D0[12];      // 0D0
    uint8 timer_130[12];      // 130: 0xFF while the part is whole
    uint8 count_13C;          // 13C
    uint8 count_13D;          // 13D
    uint8 count_13E;          // 13E
    uint8 part_no_13F;        // 13F
    uint8 flags_140;          // 140
    uint8 flags_141;          // 141
    uint16 frame_142;         // 142
    sint32 count_144;         // 144
    uint8 track_148[0x10];    // 148: Search_Player_Init
    uint8 reserved158[0x8C];  // 158
} ST17_BOSS;

// The boss's hit boxes: four-byte records at its work slot's +0xF8, byte 3 set while one is off
// (record 0 is the body; part i is record i + 1).
typedef struct
{
    uint8 reserved0[3]; // 0
    sint8 off_3;        // 3
} ST17_HITBOX;

typedef struct
{
    uint8 reserved00[0xF8];    // 00
    ST17_HITBOX hitbox_F8[13]; // F8
} ST17_HITBOX_OBJ;

#define ST17_HITBOX_TBL(wp) (((ST17_HITBOX_OBJ *)(wp))->hitbox_F8)

// The boss's numbers in ROCK_NEO's per-kind table (Work_5A4_param_tbl).
typedef struct
{
    uint8 reserved0[8]; // 0
    uint8 life_8;       // 8: part 9's life / 16
    uint8 value_9;      // 9
    uint8 life_A;       // A: parts 0 and 10
    uint8 life_B;       // B: parts 1 and 11
    uint8 life_C;       // C: part 2
    uint8 life_D;       // D: the others
} ST17_BOSS_DATA;

extern ST17_BOSS_DATA **Work_5A4_param_tbl;
extern STCOM_SVECTOR st17_boss_part_pos_tbl[16];
extern STCOM_SVECTOR st17_boss_center_offset;
extern STCOM_SVECTOR st17_boss_homing_offset;
extern sint8 st17_boss_msg_tbl[]; // hint message ids, by event bit

typedef void (*ST17_BOSS_FUNC)(STAGE_OBJ *wp, ST17_BOSS *ext);
extern ST17_BOSS_FUNC st17_boss_tbl[];
extern ST17_BOSS_FUNC st17_boss_action_tbl[];

// Another view of the smoke a kind-0x12 work slot keeps at +0x88 (ST17_GRID6; st17_smoke_open,
// st17_smoke_open_variant): up to six rows (strands) of eight puffs, each rising from one position.
typedef struct
{
    STCOM_SVECTOR *pos_0; // 0
    uint8 value_4;        // 4
    uint8 value_5;        // 5
    sint16 value_6;       // 6
    uint8 reserved08[8];  // 8
} ST17_RIBBON_PT;

typedef struct
{
    ST17_RIBBON_PT pt[8];
} ST17_STRAND;

typedef struct
{
    uint8 type_0;             // 88
    uint8 value_1;            // 89
    uint8 value_2;            // 8A: the owner's work_id_1
    uint8 count_3;            // 8B: strands
    uint8 value_4[6];         // 8C: one per strand
    uint8 reserved0A;         // 92
    uint8 value_B;            // 93
    uint32 value_C;           // 94
    uint32 color_10;          // 98
    ST17_STRAND strand_14[6]; // 9C
} ST17_RIBBON;

#define ST17_RIBBON_OF(wp) ((ST17_RIBBON *)((uint8 *)(wp) + 0x88))

STAGE_OBJ *st17_smoke_open(STAGE_OBJ *owner, uint8 count, STCOM_SVECTOR *pos);
STAGE_OBJ *st17_smoke_open_variant(STAGE_OBJ *wp, sint8 kind, STCOM_SVECTOR *pos);
void st17_boss_main(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_init(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_fight(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_leave(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_enter(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_cross(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_shift(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_side_fire(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_center_fire(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_homing(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_damage(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_parts_update(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_atari_set(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_msg_update(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_shift_in(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_shift_out(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_homing_approach(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_color_set(STAGE_OBJ *wp, ST17_BOSS *ext, sint16 part, sint32 color);
void st17_boss_spot_next(STAGE_OBJ *wp, ST17_BOSS *ext);
void st17_boss_side_shot(STAGE_OBJ *wp, ST17_BOSS *ext, sint32 index);
void st17_boss_center_shot(STAGE_OBJ *wp, ST17_BOSS *ext, sint32 index);
void st17_boss_homing_open(STAGE_OBJ *wp, ST17_BOSS *ext);
// A 0x10C-byte slot's six screen points at +0xD4 (st17_homing_shot_fly projects them,
// st17_homing_shot_trail_draw draws them).
typedef struct
{
    uint32 xy_0; // 0
    uint32 z_4;  // 4
} ST17_SXYZ;

typedef struct
{
    uint8 reserved00[0xD4]; // 00
    ST17_SXYZ point_D4[6];  // D4
    uint8 reserved104[0x8]; // 104
} ST17_TRAIL;

void st17_homing_shot_trail_draw(ST17_TRAIL *wp);
// The part st17_em32_03_main runs on: its flags and its hit record.
typedef struct
{
    STAGE_OBJ *owner_0;   // 00
    uint16 flags_4;       // 04
    uint16 random_6;      // 06: rand() each frame
    uint16 power_8;       // 08
    uint16 timer_A;       // 0A
    sint16 sway_step_C;   // 0C
    sint16 timer_E;       // 0E
    sint16 timer_10;      // 10
    sint16 vx_12;         // 12
    sint16 vy_14;         // 14
    sint16 vz_16;         // 16
    sint16 radius_vel_18; // 18
    sint16 radius_1A;     // 1A: the circle it flies; action 3: which path
    sint16 angle_1C;      // 1C
    sint16 turn_1E;       // 1E: added to angle_1C
    sint16 x_20;          // 20
    sint16 y_22;          // 22
    sint16 z_24;          // 24
    uint8 reserved26[2];  // 26
    ST17_HIT hit_28;      // 28
    uint8 track_30[0x10]; // 30: Search_Player_Init/Search_Player
} ST17_PART28;

typedef void (*ST17_PART28_FUNC)(STAGE_OBJ *wp, ST17_PART28 *part);
extern ST17_PART28_FUNC st17_em32_03_mode_tbl[];
extern ST17_PART28_FUNC st17_em32_03_action_tbl[];
void st17_em32_03_action_0(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_action_1(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_action_2(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_action_3(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_fire(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_fight(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_down(STAGE_OBJ *wp, ST17_PART28 *part);
sint32 Search_Player(void *track, void *wp);

void st17_em32_03_damage(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_init(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_action_3_path_0(STAGE_OBJ *wp, ST17_PART28 *part);
void st17_em32_03_action_3_path_1(STAGE_OBJ *wp, ST17_PART28 *part);
extern ST17_PART28_FUNC st17_em32_03_tbl[];
extern sint16 st17_em32_03_box[]; // a hit box: -220..220, -220..220, -220..0
extern sint16 st17_em32_03_angle_tbl[]; // 36 angles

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
} ST17_SHL;

// The shot's effect slot from Open_EFFECT_WORK (r3_shl02's SHL_FX).
typedef struct
{
    sint8 routine_0; // 00
    uint8 reserved01;
    uint8 kind_2;    // 02
    uint8 variant_3; // 03
    uint8 reserved04[0x18];
    sint16 x_1c; // 1C
    sint16 y_1e; // 1E
    sint16 z_20; // 20
    uint8 reserved22[0xE];
    sint16 vx_30; // 30
    sint16 vy_32; // 32
    sint16 vz_34; // 34
    uint8 reserved36[0xA];
    uint32 rot_40; // 40
    uint8 reserved44[4];
} ST17_SHL_FX;

// Player_work's signed bytes past STCOM_PL_WORK's fields.
#define ST17_PL_SBYTE(offset) (*((sint8 *)&Player_work + (offset)))

extern sint16 st17_shl02_box[];
void st17_shl02_init(ST17_SHL *wp);
void st17_shl02_main(ST17_SHL *wp);
void st17_shl02_atari_set(ST17_SHL *wp);
void st17_shl02_hit_effect_set(ST17_SHL *wp, sint32 arg);
void Homing_target_clear(sint32 bit);
sint16 Camera_pitch_get(void);
sint32 Player_weapon_dist_calc(void *player, sint32 arg);
sint32 Player_weapon_attack_calc(void *player, sint32 arg);
// Set_Atari2 is declared in stage_common/stage.h.

// A work slot's fields STAGE_OBJ leaves unnamed: +0x80 is ROCK_NEO's distance to the player
// (squared), as stcom16's dist_80.
typedef struct
{
    uint8 reserved00[0x74]; // 00
    uint8 value_74;         // 74
    uint8 reserved75[0xB];  // 75
    uint32 dist_80;         // 80
} ST17_OBJ_FIELDS;

// A work slot's word at +offset as a plain (non-struct) memory reference: GCC 2.7 keeps it
// ordered against scalar global loads, where a struct field store moves past them.
#define ST17_OBJ_WORD(wp, offset) (*(uint32 *)((uint8 *)(wp) + (offset)))
#define ST17_VALUE_74(wp)         (((ST17_OBJ_FIELDS *)(wp))->value_74)
#define ST17_DIST(wp)             (((ST17_OBJ_FIELDS *)(wp))->dist_80)

// The joint vectors some objects keep at a work slot's +0x180 (positions;
// st17_w5a4_0f_01_smoke_pos_set copies entries 1 to 9 into a rig as its joint rotations).
typedef struct
{
    uint8 reserved000[0x180];    // 000
    STCOM_SVECTOR joint_180[16]; // 180
} ST17_JOINT_OBJ;

#define ST17_JOINT(wp) (((ST17_JOINT_OBJ *)(wp))->joint_180)

// A shot's start offset from its side's joint (st17_w5a4_0f_00_side_shot).
typedef struct
{
    sint16 x;
    sint16 z;
} ST17_XZ;

extern uint8 st17_w5a4_0f_00_side_joint_tbl[];   // joint by side
extern sint16 st17_w5a4_0f_00_side_angle_tbl[];  // angle spread by level
extern ST17_XZ st17_w5a4_0f_00_side_offset_tbl[]; // by side
extern ST17_XZ st17_w5a4_0f_00_spread_offset_tbl[]; // by index (st17_w5a4_0f_00_spread_shot)
extern sint16 st17_w5a4_0f_00_spread_height_tbl[4]; // height by index
extern sint16 st17_w5a4_0f_00_spread_angle_tbl[8]; // random angle
extern sint16 st17_w5a4_0f_00_spread_speed_tbl[8]; // random rise speed

// The jumping boss's state in its work slot's +0x4E0 area (STAGE_OBJ_HW's layout, extended): a
// saved landing point and heading, and its four spark emitters (st17_w5a4_0f_00_defeat_start).
typedef struct
{
    sint16 value_0;           // 00
    sint16 timer_2;           // 02
    sint16 value_4;           // 04
    sint16 value_6;           // 06
    STCOM_SVECTOR vec_8;      // 08
    STCOM_SVECTOR vec_10;     // 10: a saved position
    sint16 value_18;          // 18
    STCOM_SVECTOR vec_1A;     // 1A
    sint16 angle_22;          // 22
    ST17_SPARK *sparks_24[4]; // 24
} ST17_HW;

#define ST17_HW_OF(wp) ((ST17_HW *)&(wp)->u_4E0)

// A joint and how far below it (st17_w5a4_0f_00_defeat_start).
typedef struct
{
    uint8 joint;
    uint8 drop;
} ST17_JOINT_DROP;

extern ST17_JOINT_DROP st17_w5a4_0f_00_smoke_joint_tbl[4];
extern sint8 st17_w5a4_0f_00_burst_time_tbl[8];  // frames between bursts
extern uint8 st17_w5a4_0f_00_wreck_joint_tbl[16]; // joints a burst comes from

// st17_smoke_column_open as st17_w5a4_0f_00_defeat_start calls it: without the flag argument.
typedef ST17_SPARK *(*ST17_SPARK5_FUNC)(STCOM_SVECTOR *pos, sint32 width, sint32 growth,
                                        sint16 count, sint32 rise);
void Sound_key_off_voice(sint32 voice);
void Pl00_shot_enable_off(void *pl);
void Gauge_life_alert(void);

// Scene_work's work-slot pointers from +0x24 (past STAGE_SCENE_WORK's fields).
#define ST17_SCENE_OBJ(scene, i) (((STAGE_OBJ **)((uint8 *)(scene) + 0x24))[i])
// Scene_work's bytes past STAGE_SCENE_WORK's fields, through a pointer to it.
#define ST17_SCENE_BYTE(scene, offset) (*((uint8 *)(scene) + (offset)))

extern STCOM_SVECTOR st17_w5a4_0f_02_offset_tbl[7]; // joint offsets (st17_w5a4_0f_02_move)
extern STCOM_SVECTOR st17_w5a4_0f_02_pos_tbl[7]; // their positions

// A puff of a burst (st17_blast_smoke_move): its start and its per-frame step, in 1/16 units.
typedef struct
{
    STCOM_SVECTOR pos_0;  // 00: x, y, z and the size
    STCOM_SVECTOR step_8; // 08
    uint16 shade_10;      // 10
    sint16 fade_12;       // 12
    uint8 tile_14;        // 14
    uint8 reserved15[3];  // 15
} ST17_PUFF;

extern ST17_PUFF st17_blast_smoke_tbl[32];

// A tumbling piece of a burst (st17_blast_debris_move), in a 0x50-byte slot (STAGE_OBJ50's layout,
// with a halfword frame counter at +0xE).
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[2];   // 01
    uint8 variant_3;       // 03
    uint8 reserved04[4];   // 04
    uint8 routine_0;       // 08
    uint8 routine_1;       // 09
    uint8 routine_2;       // 0A
    uint8 routine_3;       // 0B
    sint8 index_C;         // 0C: its st17_blast_debris_tbl record
    sint8 value_D;         // 0D
    uint16 frame_E;        // 0E
    uint8 reserved10[8];   // 10
    STAGE_MATRIX_W matrix; // 18
    STCOM_SVECTOR pos_38;  // 38
    uint32 color_40;       // 40
    uint8 reserved44[0xC]; // 44
} ST17_PIECE;

// A piece's start and its per-frame steps (position in 1/16 units, rotation in 1/128).
typedef struct
{
    STCOM_SVECTOR pos_0;   // 00: x, y, z and the scale
    STCOM_SVECTOR step_8;  // 08
    STCOM_SVECTOR rot_10;  // 10
    STCOM_SVECTOR spin_18; // 18
    uint8 variant_20;      // 20
    uint8 reserved21[3];   // 21
} ST17_PIECE_DATA;

extern ST17_PIECE_DATA st17_blast_debris_tbl[];

// One joint's animation key in a jointed model's record.
typedef struct
{
    STCOM_SVECTOR *rot_0; // 00: the rotation it reads
    uint8 value_4;        // 04
    uint8 value_5;        // 05
    sint16 value_6;       // 06
    uint8 reserved08[8];  // 08
} ST17_JOINT_KEY;

// A jointed model's record, at its 0x5A4-byte slot's +0x88 (st17_w5a4_03_open).
typedef struct
{
    uint8 id_0;                  // 00
    uint8 value_1;               // 01
    uint8 count_2;               // 02: joints
    uint8 mode_3[9];             // 03: per joint
    sint16 value_C;              // 0C
    uint8 value_E;               // 0E
    uint8 reserved0F[3];         // 0F
    sint16 value_12;             // 12
    uint32 color_14;             // 14
    ST17_JOINT_KEY key_18[9][8]; // 18
} ST17_MODEL_REC;

// A 0x5A4-byte work slot holding a jointed model (st17_w5a4_03_open).
typedef struct
{
    uint8 flags_0;           // 000
    uint8 reserved001;       // 001
    uint8 kind_2;            // 002
    uint8 variant_3;         // 003
    uint8 value_4;           // 004
    uint8 reserved005;       // 005
    uint8 flags_6;           // 006
    uint8 reserved007[5];    // 007
    uint32 value_C;          // 00C
    uint32 value_10;         // 010
    uint8 reserved014[0x74]; // 014
    ST17_MODEL_REC model_88; // 088
    uint8 reserved520[0x84]; // 520
} ST17_MODEL_SLOT;

ST17_MODEL_SLOT *Open_WORK_5A4(void);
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
    ST17_SPRITE sprite;                     // 88
    sint32 value_BC;                        // BC
    sint32 value_C0;                        // C0
    sint32 value_C4;                        // C4
    sint32 value_C8;                        // C8
    uint32 count_CC;                        // CC
    uint8 reservedD0[4];                    // D0
    STCOM_SVECTOR trail_D4[6];              // D4: the trail's points
    uint8 reserved104[8];                   // 104
} ST17_10C_B;

extern uint32 st17_homing_shot_atari_tbl[];  // hit kinds, by byte_D
extern uint32 st17_homing_shot_damage_tbl[]; // Map_obj_hit_damage's amounts, by byte_D

void st17_homing_shot_fly(ST17_10C_B *wp);

void st17_homing_shot_init(ST17_10C_B *wp);

// Called before their definitions.
void st17_w5a4_06_01_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_06_01_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_06_02_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_06_02_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_09_01_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_09_01_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_09_02_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_09_02_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_0b_02_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_0b_02_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st17_w5a4_0f_00_side_fire(STAGE_OBJ *wp);
void st17_w5a4_0f_00_shell_fire(STAGE_OBJ *wp);
extern uint8 st17_event_37_camera_1[];
extern STAGE_ROOM2_FUNC st17_event_37_script_1[];
extern sint32 st17_event_37_skip;
void Sce_script_timer_clear(void);
extern STAGE_SCRIPT_ENTRY st17_event_34_slots_4[];
extern sint16 st17_event_34_shake_tbl[]; // shake offsets
extern STAGE_SCRIPT_ENTRY st17_event_37_slots_0[];
extern uint8 st17_event_37_camera_0[];
extern STAGE_ROOM2_FUNC st17_event_37_script_0[];
extern uint8 st17_event_37_weapon_save;
extern STAGE_SCRIPT_ENTRY st17_event_37_slots_1[];
extern STCOM_SVECTOR st17_event_37_smoke_pos_1[];
extern STAGE_SCRIPT_ENTRY st17_event_37_slots_4[];
void Sce_script_next(void);
extern uint8 st17_event_36_camera_1[];
extern STAGE_ROOM2_FUNC st17_event_36_script_1[];
void Draw_dist_far(void);
void Sce_no_advance(void);
extern STAGE_SCRIPT_ENTRY st17_event_36_slots_0[];
extern STAGE_SCRIPT_ENTRY st17_event_36_slots_1[];
extern uint8 st17_event_36_camera_0[];
extern STAGE_ROOM2_FUNC st17_event_36_script_0[];
extern STAGE_SCRIPT_ENTRY st17_event_35_slots_0[];
extern uint8 st17_event_35_camera_0[];
extern STAGE_ROOM2_FUNC st17_event_35_script_0[];
extern uint8 st17_event_35_camera_1[];
extern STAGE_ROOM2_FUNC st17_event_35_script_1[];
extern uint8 st17_event_34_camera_0[];
extern STAGE_ROOM2_FUNC st17_event_34_script_0[];
extern uint8 st17_event_34_camera_1[];
extern STAGE_ROOM2_FUNC st17_event_34_script_1[];

// PsyQ's TILE (a flat rectangle), as st17_event_37_flash fills it (ST02_TILE's layout).
typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} ST17_TILE;

// A work slot's joint positions and matrices (stcom16's layout; st17_burst_flash_init reads them
// through Obj_id_work).
typedef struct
{
    uint8 reserved000[0x14];     // 000
    STCOM_SVECTOR position;      // 014
    uint8 reserved01C[0x164];    // 01C
    STCOM_SVECTOR joint_180[13]; // 180
    STCOM_MATRIX matrix_1E8[8];  // 1E8
} ST17_JOINT_OWNER;

extern ST17_XZ st17_burst_flash_offset_tbl[]; // offsets from the joints, by index - 1
ST17_JOINT_OWNER *Obj_id_work(sint32 id);

#endif // ST17_H
