#ifndef ST08_H
#define ST08_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom05.h"

// Game_work's words past STCOM_GAME_WORK's named fields.
#define ST08_GAME_WORD(offset) (*(sint32 *)((uint8 *)&Game_work + (offset)))

// An effect routine that also takes a value.
typedef void (*ST08_FX_ARG_FUNC)(STAGE_FX *wp, sint32 arg);

typedef struct
{
    sint32 prize_0;
    sint32 score_4;
} ST08_PAIR;

// A 0x24-byte event slot (freed through Close_EVE_WORK) with a key at +0x20.
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 reserved09[0xB]; // 09
    uint8 step_14;         // 14
    uint8 step_15;         // 15
    uint8 step_16;         // 16
    uint8 step_17;         // 17
    uint8 step_18;         // 18
    uint8 timer_19;        // 19
    uint8 timer_1A;        // 1A
    uint8 timer_1B;        // 1B
    uint8 timer_1C;        // 1C
    uint8 timer_1D;        // 1D
    uint8 reserved1E[2];   // 1E
    uint32 key_20;         // 20
} ST08_EV;

// Scale choices copied to the stack by st08_shl26_matrix_set.
typedef struct
{
    sint16 value[3];
} ST08_SCALE_SIZES;

extern ST08_SCALE_SIZES D_801001D8;

extern STAGE_FUNC st08_eve0f_tbl[];
extern STAGE_FUNC st08_eve12_tbl[];
extern STAGE_OBJ_FUNC st08_em08_init_tbl[];
extern STAGE_OBJ_FUNC st08_em08_action_tbl[];
extern STAGE_OBJ_FUNC st08_em08_close_tbl[];
extern STAGE_OBJ_FUNC st08_em4a_01_action_tbl[];
extern STAGE_OBJ_FUNC st08_em4a_01_tbl[];
extern STAGE_SLOT_FUNC *st08_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st08_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st08_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st08_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st08_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st08_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC st08_event_55_tbl[];
extern STAGE_ROOM2_FUNC st08_event_57_tbl[];
extern STAGE_FX_FUNC st08_w50_1f_variant_tbl[];
extern STAGE_FUNC st08_w50_33_tbl[];
void st08_eve0f_move(STAGE_WORK *wp);
void st08_eve12_move(STAGE_WORK *wp);
void st08_em08_init(STAGE_OBJ *wp);
void st08_em08_main(STAGE_OBJ *wp);
void st08_em08_close(STAGE_OBJ *wp);
void st08_em4a_01_main(STAGE_OBJ *wp);
void st08_em4a_01_close(STAGE_FX *wp);
void st08_em4a_01_move(STAGE_OBJ *wp);
void st08_shl2f_close(STAGE_FX *wp);
void st08_slot_tbl_set(void);
void st08_event_51_run(STAGE_ROOM *wp);
void st08_event_55_run(STAGE_ROOM *wp);
void st08_event_57_run(STAGE_ROOM *wp);
void st08_w50_1f_move(STAGE_FX *wp);
void st08_w50_33_move(STAGE_WORK *wp);

sint32 st08_room2_first_script(void);

void st08_room1_script_1(STAGE_ROOM *wp);

extern STAGE_OBJ_FUNC st08_w50_39_tbl[];
void st08_w50_39_move(STAGE_OBJ *wp);

sint32 st08_room0_first_script(STAGE_ROOM *wp);

void st08_entry_set_0724(uint8 arg0, uint8 arg1, sint16 arg2, sint16 arg3, uint16 arg4);

void st08_entry_set_159c(sint16 arg0, sint16 arg1, sint16 arg2, sint16 arg3);

void Sce_script_next(void);
void st08_event_55_script_step_2(STAGE_ROOM *wp);

void st08_em13_02_model_init(STAGE_ACTOR *wp);
void st08_em13_02_init(STAGE_ACTOR *wp);

void st08_w50_33_init(STAGE_OBJ *wp);

extern uint8 st08_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st08_room_list[];
extern uint8 st08_room0_list[];
extern uint8 st08_room0_script_6_list[];
extern uint8 st08_room_list_a48[];
extern uint8 st08_room0_script_8_list[];
extern uint8 st08_room0_script_9_list[];
extern uint8 st08_room0_script_10_list[];
extern uint8 st08_exit_lock_ids[];
extern uint8 st08_room1_slots_0[];
extern uint8 st08_room5_slots_0[];
extern uint8 st08_event_55_script[];
extern uint8 st08_em4a_01_box[];
extern uint8 st08_shl2f_box[];
extern uint8 st08_shl26_box_tbl[][0xC];
extern uint8 st08_w50_39_model[];

void Sce_slot_open_list(uint8 *);
void st08_room_list_open_b48(STAGE_ROOM *wp);

void st08_room_list_open_a48(STAGE_ROOM *wp);

void st08_room_list_open_c48(STAGE_ROOM *wp);

void st08_room_list_open_d48(STAGE_ROOM *wp);

void st08_room_list_open_e48(STAGE_ROOM *wp);

extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots
sint32 Obj_id_work(sint32 arg);
extern STAGE_OBJ_FUNC st08_em08_tbl[];
extern STAGE_SLOT_FUNC st08_shl21_tbl[];
extern uint8 st08_exit_lock_tbl[][8];
void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);
void Sce_exit_lock(sint32 a0, sint32 a1, sint32 a2);
void Sce_flag_off(sint32 flag);
void Moji_amount_set(sint32 arg);
extern sint32 st08_event_51_prize_base;
extern uint8 st08_event_51_prize_ofs;
extern ST08_PAIR st08_event_51_prize_tbl[];
void st08_em08_move(STAGE_OBJ *wp);

void Sce_flag_off(sint32 flag);
void st08_shl21_move(STAGE_10C *wp);

void Sce_flag_off(sint32 flag);
void st08_room_reset(void);

void Sce_camera_script_exec(void);
void Sce_script_update(void);
sint16 Scr_height_check(void *wp);
void st08_event_55_step_2(STAGE_ROOM_WORK *wp);

void st08_room0_script_1(STAGE_ROOM_WORK *wp);

void st08_em4a_01_action_2(STAGE_ACTOR *wp);

void st08_room0_script_2(STAGE_ROOM_WORK *wp);
void st08_room0_script_3(STAGE_ROOM_WORK *wp);
void st08_room0_script_4(STAGE_ROOM_WORK *wp);
void st08_room0_script_5(STAGE_ROOM_WORK *wp);
void st08_room0_script_6(STAGE_ROOM_WORK *wp);
void st08_room0_script_7(STAGE_ROOM_WORK *wp);
void st08_room0_script_8(STAGE_ROOM_WORK *wp);

extern STAGE_ACTOR_FUNC st08_em13_02_tbl[];
extern STAGE_ACTOR_FUNC st08_em1b_01_tbl[];
void st08_em13_02_move(STAGE_ACTOR *wp);
void st08_em1b_01_move(STAGE_ACTOR *wp);

extern ST08_FX_ARG_FUNC st08_shl26_tbl[];
void Sce_flag_off(sint32 flag);
STAGE_ACTOR *st08_em50_find(void);

void Sce_flag_off(sint32 flag);
void st08_event_51_prize_set(STAGE_ROOM *wp);

void Sce_flag_off(sint32 flag);
void st08_shl26_move(STAGE_FX *wp);

extern uint8 st08_room_shade_tbl[][8]; // by st08_room_shade_idx[room]
extern uint8 st08_room2_script_list[];

void st08_em1b_01_model_init(STAGE_ACTOR *wp);

void Sce_slot_open_keep(void *entry);
void Sce_light_add(sint32 arg);
extern uint8 st08_room5_slots_1[];
extern STAGE_SCRIPT_ENTRY st08_room5_slots_2[];
sint32 st08_room5_first_script(STAGE_ROOM_WORK *wp);

void st08_w50_39_init(STAGE_OBJ50 *wp);

uint32 Stage_hed_model_get(uint32 key);
void Close_EVE_WORK(void *wp);
// The first frame count of each row of st08_eve0f_anim_tbl (st08_eve0f_init).
extern uint8 st08_eve0f_timer_0;
extern uint8 st08_eve0f_timer_1[];
extern uint8 st08_eve0f_timer_2[];
extern uint8 st08_eve0f_timer_3[];
extern uint8 st08_eve0f_timer_4[];
void st08_eve0f_init(ST08_EV *wp);

// A 0x24-byte event slot (freed through Close_EVE_WORK) with a key at +0x1C.
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 reserved09[0xB]; // 09
    uint8 value_14;        // 14
    uint8 value_15;        // 15
    uint8 value_16;        // 16
    uint8 value_17;        // 17
    uint8 value_18;        // 18
    uint8 value_19;        // 19
    uint8 value_1A;        // 1A
    uint8 reserved1B;      // 1B
    uint32 key_1C;         // 1C
    uint8 reserved20[4];   // 20
} ST08_EV1C;

extern STAGE_ROOM_FUNC st08_first_script_tbl[];
extern STAGE_ROOM_FUNC *st08_room_script_tbl[];
// The first frame count of each row of st08_eve12_anim_tbl. st08_eve12_init, a copy of
// st08_eve0f_init, reads five rows; the last three fall past the table.
extern uint8 st08_eve12_timer_0;
extern uint8 st08_eve12_timer_1[];
extern uint8 st08_eve12_timer_2[];
extern uint8 st08_eve12_timer_3[];
extern uint8 st08_eve12_timer_4[];

// An event picked by a scene flag (st08_room3_script, st08_room4_script): the first set flag
// starts its event; flag 0xFFFF ends the list.
typedef struct
{
    uint16 flag;
    uint8 id;
    uint8 reserved03;
} ST08_FLAG_EVENT;

// Player_work as the stage's scenes see it: where a scene puts the player (+0x428..+0x448).
typedef struct
{
    sint8 flags_0;                // 00
    uint8 reserved01[7];          // 01
    uint8 routine_0;              // 08
    uint8 routine_1;              // 09
    uint8 value_A;                // 0A
    uint8 reserved0B[9];          // 0B
    STCOM_SVECTOR position;       // 14
    uint8 reserved1C[0x38];       // 1C
    STCOM_SVECTOR rotation;       // 54
    uint8 reserved5C[0x61];       // 5C
    uint8 flags_bd;               // BD
    uint8 reservedBE[0x6E];       // BE
    uint16 key_run_l;             // 12C: pad bits of the player's controls
    uint16 key_run_r;             // 12E
    uint8 reserved130[4];         // 130
    uint16 key_dash;              // 134
    uint8 reserved136[4];         // 136
    uint16 key_shot_l;            // 13A
    uint16 key_shot_r;            // 13C
    uint8 reserved13E[0x2D];      // 13E
    uint8 flags_16B;              // 16B
    uint8 reserved16C[4];         // 16C
    uint8 weapon_right_no;        // 170
    uint8 weapon_left_no;         // 171
    uint8 reserved172[0x2B6];     // 172
    STCOM_FIXED_VECTOR fixed_428; // 428
    STCOM_SVECTOR pos_438;        // 438
    STCOM_SVECTOR rot_440;        // 440
    uint8 demo_seq_no;            // 448
    uint8 reserved449[2];         // 449
    uint8 super_dash_off;         // 44B
    uint8 reserved44C[2];         // 44C
    sint8 weapon_mode;            // 44E
} ST08_PL_WORK;

#define ST08_PL ((ST08_PL_WORK *)&Player_work)

extern ST08_FLAG_EVENT st08_flag_event_tbl[];
extern uint8 st08_room1_slots_1[];
void st08_room_map_obj_swap(void);
void st08_pl_pos_set(sint16 x, sint16 y, sint16 z, sint16 angle);
uint32 Map_obj_model_swap(sint32 idx, uint32 key);
sint32 Scr_cell_get(STCOM_SVECTOR *pos);

// A ranking entry: a score (time) and four values kept with it.
typedef struct
{
    uint32 score;
    uint16 value[4];
    uint8 reserved0C[4];
} ST08_RANK;

uint8 st08_rank_insert(ST08_RANK *tbl, uint32 score);

extern uint8 st08_event_55_slots[];
extern uint8 st08_event_55_camera[];
void Draw_dist_far(void);

extern uint8 st08_event_57_skip;

void Sce_flag_select(sint32 a0);

extern void *st08_room_layer_tbl[]; // room models by room
extern void *st08_room_spawn_tbl[]; // spawn list by room
extern void *st08_room_exit_tbl[]; // exit list by room
extern sint32 st08_room_shade_idx[];
extern STCOM_SVECTOR st08_room_swap_cell;

// A hit block whose word at +8 receives Set_Atari's result.
typedef struct
{
    uint16 flags_0;      // 0
    uint16 angle_2;      // 2
    sint16 timer_4;      // 4
    uint8 reserved06[2]; // 6
    sint32 hit_8;        // 8: hit result bits
} ST08_HIT;

// A 0x3C0-byte work slot as this stage's villagers use it (r3_st08_55A4.c): STAGE_ACTOR with the
// word-wide resets of +0x44..+0x74 named.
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
    sint8 value_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR_W rotation;               // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 turn_64;                         // 64
    uint8 reserved68[8];                    // 68
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    void *box_78;                           // 78
    uint8 reserved7C[0xDC];                 // 7C
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x1E8];               // 160
    ST08_HIT hit;                           // 348
    uint8 reserved354[4];                   // 354
    uint8 anim_358;                         // 358: animation playing
    uint8 hold_359;                         // 359: frames left
    uint8 index_35A;                        // 35A: step in its script
    uint8 reserved35B[0x65];                // 35B
} ST08_ACTOR;

typedef void (*ST08_ACTOR_FUNC)(ST08_ACTOR *wp);

// The scratchpad's copy of the rotation EM_World_Pos_Calc draws a model with.
#define ST08_SP_ROT_X (*(sint16 *)0x1F800128)
#define ST08_SP_ROT_Z (*(sint16 *)0x1F80012C)
void st08_em08_atari_set(ST08_ACTOR *wp, ST08_HIT *hit);

// A 0x10C-byte slot of ROCK_NEO's pool at Shl_work_tbl (32 of them), as st08_w50_33_end_check
// reads it.
typedef struct
{
    sint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 reserved03[9];    // 03
    sint8 value_C;          // 0C
    uint8 reserved0D[0xFF]; // 0D
} ST08_SLOT10C;

extern ST08_SLOT10C Shl_work_tbl[];
extern ST08_PAIR st08_w50_33_prize_tbl[]; // by Game_work +0x150
void st08_pl_pos_set_100c0(sint16 x, sint16 y, sint16 z, sint16 angle);
uint8 st08_rank_insert_low(ST08_RANK *tbl, uint32 score);
void st08_prize_set(STAGE_OBJ50 *wp);
uint8 st08_w50_33_end_check(STAGE_OBJ50 *wp);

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
    sint8 value_C;                          // 0C
    sint8 size_D;                           // 0D
    sint8 hop_E;                            // 0E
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
    uint8 reservedC0[4];                    // C0
    STCOM_SVECTOR push_pos_C4;              // C4: a point it is pushed away from
    sint32 speed_CC;                        // CC
    uint8 reservedD0[0x3C];                 // D0
} ST08_10C;

typedef void (*ST08_10C_FUNC)(ST08_10C *wp);

extern ST08_10C_FUNC st08_shl2f_tbl[];

void st08_shl21_matrix_set(ST08_10C *wp, sint16 scale);

void st08_shl26_matrix_set(ST08_10C *wp);
void st08_shl26_atari_set(ST08_10C *wp);

void st08_shl26_split_open(ST08_10C *wp, sint32 angle);

void st08_shl21_atari_set(ST08_10C *wp);

// An animation script: animation, then frames to hold it (anim 0xFF loops).
typedef struct
{
    uint8 anim;
    uint8 hold;
} ST08_ANIM;

extern ST08_ANIM st08_em4a_01_anim_tbl[];

// Scene_work's object slots from +0x24 (the actors a scene drives).
#define ST08_SCENE_OBJ(i) (*(void **)((uint8 *)&Scene_work + 0x24 + (i) * 4))

// ST08_EV as a five-layer texture animation: each layer's script step and frames left.
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 reserved09[0xB]; // 09
    uint8 step_14[5];      // 14
    uint8 timer_19[5];     // 19
    uint8 reserved1E[2];   // 1E
    uint32 key_20;         // 20
} ST08_ANIM_EV;

extern uint8 st08_eve0f_anim_tbl[5][29][2]; // per layer: frame, then frames to hold it (0xFF loops)
extern uint8 st08_eve0f_uv_tbl[5][4];     // per layer: the four corners' base u/v

// ST08_EV1C as a two-layer texture animation.
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 reserved09[0xB]; // 09
    uint8 step_14[2];      // 14
    uint8 timer_16[2];     // 16
    uint8 reserved18[4];   // 18
    uint32 key_1C;         // 1C
    uint8 reserved20[4];   // 20
} ST08_ANIM2_EV;

extern uint8 st08_eve12_anim_tbl[2][29][2]; // per layer: frame, then frames to hold it (0xFF loops)
extern uint8 st08_eve12_u_tbl[2][4];     // per layer: the four corners' base u
extern uint8 st08_eve12_v_tbl[2][4];     // per layer: the four corners' base v

// A falling rock's start: x and z, then its kind and a parameter (st08_w50_33_drops_open).
typedef struct
{
    sint16 x;      // 0
    sint16 z;      // 2
    sint8 kind_4;  // 4
    sint8 value_5; // 5
} ST08_DROP;

// A set of falling rocks per Game_work +0x150 (st08_w50_33_drop_set_tbl).
typedef struct
{
    ST08_DROP *drops; // 0
    uint8 count_4;    // 4
} ST08_DROP_SET;

extern ST08_DROP_SET st08_w50_33_drop_set_tbl[];

void st08_w50_33_drops_open(STAGE_OBJ *wp);

// Scene_work as the shooting game (st08_em08_close_1) reads it.
typedef struct
{
    uint8 reserved00[4]; // 00
    uint8 value_4;       // 04: 5 while the game runs
    uint8 reserved05[5]; // 05
    uint8 score_A;       // 0A: the score
    uint8 score_add_B;   // 0B: added to the score per hit
    uint32 flags_C;      // 0C
} ST08_SCENE_WORK;

#define ST08_SCENE (*(ST08_SCENE_WORK *)&Scene_work)


void st08_shl26_main(ST08_10C *wp, STAGE_OBJ50 *owner);

// The rock game's script (st08_w50_33_main): its place in the ranking (0xFF: none) and the score
// calls.
extern uint8 st08_w50_33_rank;
void Moji_item_set(sint32 arg);
void Moji_time_set(sint32 score);
void Moji_weapon_set(sint32 arg);
sint32 Sound_seq_end_check(sint32 arg);

void Camera_return_set(void);
void Camera_move_set(STCOM_FIXED_VECTOR *vec, sint32 arg1, sint32 arg2, sint32 arg3);

// The shooting game's script (st08_event_51_main): its place in the ranking (0xFF: none).
extern uint8 st08_event_51_rank;
void Moji_num2_set(sint32 hits);
void Pl_key_type_set(void *pl, sint32 arg);

#endif // ST08_H
