#ifndef ROCK_NEO_PLAYER_H
#define ROCK_NEO_PLAYER_H

#include "common.h"
#include "pad.h"

// Position/rotation snapshots used when entering a room.
typedef struct
{
    sint16 x, y, z, pad;
} PL_SHORT_VECTOR;

typedef struct
{
    sint32 x, y, z, pad;
} PL_FIXED_VECTOR;
typedef struct
{
    uint8 b[8];
} PL_BYTES8;

typedef struct
{
    uint8 value00;
    uint8 reserved01;
    uint8 kind_2, variant_3;
    uint8 reserved04[0x34];
    PL_BYTES8 pos_38;
} PL_CMD;

// One weapon's record in PL_WORK.weapon_data (Capcom's field names, from tcrf's sub_scrn.c): the
// level of each stat (an index into Weapon_param_tbl[weapon]) and the energy left.
typedef struct
{
    sint8 attack_level;
    sint8 bullet_level;
    sint8 dist_level;
    sint8 repeat_level;
    sint8 sp_perform;
    uint8 reserved05;
    sint16 bullet_left;
} PL_PART_STATE;

typedef struct
{
    sint16 value0, value2, value4, value6, value8;
    sint16 value0a;
} PL_HEIGHT_INFO;

typedef struct
{
    uint8 routine_0;
    uint8 reserved01;
    uint8 kind_2, variant_3;
    uint8 reserved04[0x18];
    PL_SHORT_VECTOR position;
} PL_EFFECT;

typedef struct
{
    uint16 mask_a, dir_a;
    uint16 mask_b, dir_b;
} PL_PAD_ENTRY;

typedef struct PL_WORK
{
    uint8 routine_0;
    uint8 work_id;
    uint8 reserved02[4];
    uint8 flags06;
    uint8 reserved07;
    uint8 kind;
    uint8 routine_1; // the state (Pl_r1_tbl); Capcom: PL_R1_*
    uint8 routine_2; // the state's step (Capcom: routine_2, e.g. super dash 4 = cruising)
    uint8 routine_3;
    uint8 reservedC[0x8];
    PL_SHORT_VECTOR position;
    PL_FIXED_VECTOR position_fixed;
    PL_SHORT_VECTOR position_prev;
    PL_FIXED_VECTOR position_fixed_prev;
    sint16 spd_x, spd_y, spd_z; // speed in the player's own axes (Pl_move)
    uint8 reserved4A[0x4];
    sint16 add_y;
    uint8 reserved50[0x4];
    PL_SHORT_VECTOR rotation;
    PL_SHORT_VECTOR rotation_prev;
    uint8 reserved64[0x8];
    sint16 value6c;
    sint16 life; // Capcom's name (ZAKO_WORK.life in tcrf)
    uint8 reserved70;
    uint8 damage_dir; // side the last hit came from, 1-4 (0: none)
    uint8 reserved72;
    uint8 damage_sum; // recent damage: past the limit the player is knocked down
    sint8 air_flag;   // 0 on the ground, 1 in the air, 2 climbing up onto a ledge
    sint8 air_flag_old;
    sint8 ride_flag; // standing on ride_obj
    uint8 ride_flag_old;
    PL_HEIGHT_INFO *info78;
    uint16 solid_hit;
    uint8 reserved7E[0x26];
    uint8 frame_no; // the current animation step's frame, flag and control bytes (STEP_WORK)
    uint8 reservedA5[0x1];
    sint8 step_flag;
    sint8 step_ctl;
    uint8 reserveda8[4];
    uint8 seq_no; // animation, and last frame's (0xFF: start it again)
    uint8 seq_old;
    uint8 reservedAE[0x2];
    sint16 life_max;
    uint16 life_old; // last frame's life
    sint16 turn_speed;
    sint16 turn_add;
    uint8 reservedb8[5];
    uint8 flags_bd;
    uint8 reservedbe[2];
    uint32 ride_obj;
    uint32 value_c4;
    uint8 reservedc8[0x38];
    uint8 upper_frame_no; // the same three for the upper body (Pl_Char_Set_Upper)
    uint8 reserved101[3];
    uint8 upper_seq_no;
    uint8 upper_seq_old;
    uint8 reserved106[0x2];
    sint16 aim_pitch; // aiming state: camera height, direction to the target, speed of the pitch
    uint16 aim_rot;
    sint16 pitch_speed;
    sint16 turn_step;
    sint8 invincible_flag; // above 0: no damage, blinking, for invincible_timer frames
    uint8 invincible_timer;
    uint8 move_dir, move_dir_old; // running: 0 forward, 1 left, 2 back, 3 right
    uint16 rot_ofs_x;             // turn of the model from the direction faced (rotation)
    uint16 rot_ofs_y;
    uint16 rot_ofs_z;
    uint8 reserved11A[0x2];
    uint16 pad_cur; // buttons held
    uint16 pad_trg; // buttons pressed this frame
    uint16 pad_rel; // buttons released this frame
    uint16 pad_rep; // buttons with auto-repeat this frame
    // Button masks per action, copied from the control layout Pl_key_type_tbl[Game_work.key_type]
    // by Pl_key_type_set (layout A: Up, Down, L1, R1, Left, Right, Left, Right, Circle, Circle,
    // Cross, Square, Triangle, L2, R2).
    uint16 key_forward;
    uint16 key_back;
    uint16 key_turn_l, key_turn_r;
    uint16 key_run_l, key_run_r;
    uint16 key_step_l, key_step_r;
    uint16 key_dash;
    uint16 key_check;
    uint16 key_jump;
    uint16 key_shot_l, key_shot_r;
    uint16 key_quick_turn, key_aim;
    uint8 reserved142[0x2];
    PL_PAD_ENTRY pad_tbl[4];
    sint16 quick_turn_key; // the direction button held through Pl_r1_quick_turn
    uint8 reserved166[0x2];
    sint8 eyes_168, mouth_169; // face cells: eyes, mouth (Pl_face_set)
    sint8 helmet;              // 1 on: the body file (Sce_helmet_file_tbl) and harder to knock over
    uint8 foot_flags;          // 1 jump springs (a higher jump), 2 jet skates (the dash)
    sint8 armor;               // damage taken loses armor / 4 of itself
    uint8 reserved16d[3];
    sint8 weapon_right_no, weapon_left_no;
    sint8 part_index;
    uint8 weapon_left_equip; // the weapon weapon_left_no goes back to when armed (scene.c)
    sint8 shot_status_flag;
    uint8 shot_enable_flag, shot_request;
    sint8 shot_pending; // a shot due when its button comes: 1 the left weapon, 2 the right
    uint16 value178;
    uint8 reserved17a[0x6];
    PL_SHORT_VECTOR table180[1];
    uint32 hit; // the last hit received: damage and attack flags (Set_Atari fills it)
    uint32 value18c, value190, value194;
    uint8 reserved198[0x210];
    PL_BYTES8 parts_posl[16];
    PL_FIXED_VECTOR position_saved_fixed;
    PL_SHORT_VECTOR position_saved;
    PL_SHORT_VECTOR rotation_saved;
    uint8 demo_seq_no;      // animation a scene asks for while kind is 3 (0xFF: none)
    sint8 atari_off_flag;   // nonzero: no hit check (-1 set by Player_control_off)
    uint8 super_dash_timer; // frames the dash button was held (starts at 9)
    uint8 super_dash_off;   // nonzero: the super dash can't start
    uint8 reserved44C[0x1];
    uint8 camera_run_flag; // 1: the camera may move back to 0x300 (Camera_update)
    sint8 weapon_mode;     // 1 armed, 0 unarmed, -1 as before
    uint8 weapon_right_on; // nonzero: the special weapon is on the arm (scene.c)
    uint8 reserved450[0xA4];
    PL_PART_STATE weapon_data[16];
    uint8 reserved574[0xE0];
} PL_WORK;

extern PL_WORK Player_work;
extern PL_WORK Player_work2;

#define PL_ABS(x) (((x) < 0) ? -(x) : (x))

// Position snapshots stored as 8-byte records in parts_posl.
#define PL_TABLE_VEC(pl, i) ((PL_SHORT_VECTOR *)&(pl)->parts_posl[i])
extern uint8 Weapon_anim_tbl[];
// Weapon records, 12 bytes each; only the first byte (reload) is read through this symbol.
typedef struct
{
    uint8 reload;
    uint8 reserved01[0xB];
} PL_RELOAD_TBL;
extern PL_RELOAD_TBL Weapon_reload_tbl[];
extern uint8 Weapon_shot_move_ok[]; // Weapon_anim_tbl + 5: 0 stops the player while firing
extern uint8 Weapon_shot_turn_ok[]; // Weapon_anim_tbl + 6: 0 stops turning while firing

// Local views of bytes inside Game_work.
#define PL_GAME_FLAG55 (*(sint8 *)((uint8 *)&Game_work + 0x55))
#define PL_GAME_FLAG56 (*(sint8 *)((uint8 *)&Game_work + 0x56))

void pl_init(PL_WORK *pl, sint32 arg);
sint32 pl_recover_jump_start(PL_WORK *pl);
sint32 rand(void);
void Pl_r1_talk(PL_WORK *pl);
void pl_pitch_pad(PL_WORK *pl, sint32 a1, sint32 a2);
void pl_anim_set(PL_WORK *pl, uint8 id, sint16 arg2, uint8 flag);
sint32 pl_turn_accel(PL_WORK *pl, sint32 a1, sint32 a2, sint32 mask);
void Pl00_shot_enable_on(PL_WORK *pl);
sint32 pl_shot_start(PL_WORK *pl, sint32 arg);
sint32 pl_walk_start(PL_WORK *pl);
sint32 pl_walk_back_start(PL_WORK *pl, sint32 arg);
void Camera_aim_end(void);
sint32 pl_jump_start(PL_WORK *pl);
void pl_damage_state_set(PL_WORK *pl, uint32 flags);
sint32 pl_hang_start(PL_WORK *pl);
sint32 pl_side_jump_start(PL_WORK *pl);
sint32 pl_run_back_start(PL_WORK *pl, sint32 arg);
sint32 pl_side_step_start(PL_WORK *pl, sint32 arg);
void Pl_face_set(PL_WORK *pl, sint32 eyes, sint32 mouth);
sint32 pl_super_dash_start(PL_WORK *pl);
sint32 pl_shot_no_move(PL_WORK *pl);
sint32 pl_shot_no_turn(PL_WORK *pl);
void Player_control_on(PL_WORK *pl);
sint32 pl_shot_button_held(PL_WORK *pl);
sint32 pl_run_left_start(PL_WORK *pl, sint32 arg);
sint32 pl_run_right_start(PL_WORK *pl, sint32 arg);
void pl_turn_to(PL_WORK *pl, sint32 dir, sint32 arg);
sint32 pl_shot_mode_set(PL_WORK *pl, sint32 a1, sint16 a2, sint16 a3);
void pl_shot_status_set(PL_WORK *pl, sint16 arg);
sint32 pl_shot_anim_done(PL_WORK *pl);
void Pl_r1_hang_check(PL_WORK *pl);
sint32 Scr_height_check(PL_WORK *pl);
typedef void (*PL_FUNC)(PL_WORK *pl);

extern PL_FUNC Pl_move_tbl[];
void Pl_Char_Set_Upper(PL_WORK *pl, sint32 a1, sint32 a2, sint32 a3);
void Pl_Char_Move_Upper(PL_WORK *pl, sint32 a1, sint32 a2);
void Pl_Char_Set(PL_WORK *pl, sint32 a1, sint32 a2);
void Pl_Char_Move(); // signature differs between callers; see code_8002e7a8.h
uint32 Pl_shot_busy(PL_WORK *pl);
sint32 Scr_collision_check(PL_WORK *pl);
sint32 pl_turn_l1r1(PL_WORK *pl, sint32 a1, sint32 a2);
sint32 Set_Atari(void *pos, sint32 half, sint32 arg2, sint32 arg3, sint32 id, void *tbl,
                 uint32 flags, sint32 arg7, sint32 arg8);
void pl_world_update(PL_WORK *pl);
sint32 pl_investigate_check();
sint32 pl_aim_start(PL_WORK *pl);
sint32 pl_turn_start(PL_WORK *pl);
sint32 pl_run_start(PL_WORK *pl);
void Camera_view_default(void);
void Pl00_shot_enable_off(PL_WORK *pl);
void Solid_mover_set(PL_WORK *pl);
extern uint16 Pl_demo_pad[];
extern uint16 Pl_demo_pressed, Pl_demo_released, Pl_demo_repeat;
extern uint16 Joy3_held, Joy3_pressed, Joy3_released, Joy3_repeat;
void pl_move_exec(PL_WORK *pl);
extern PL_FUNC Pl_r1_check_tbl[];
extern PL_FUNC Pl_r1_tbl[];
void pl_damage_check(PL_WORK *pl);
void Pl_shot_special(PL_WORK *pl);
void Pl_shot_buster(PL_WORK *pl);
sint32 Scr_pos_hit_check(PL_SHORT_VECTOR *pos, uint16 a1, uint8 a2, uint8 a3);
sint32 Pl_special_shot_check();
void Ride_carry(PL_WORK *pl, uint32 arg);
void Ride_carry_saved(PL_WORK *pl, uint32 arg);
sint32 Scr_event_check(PL_WORK *pl);
#ifdef __wasm32__
void Pl_key_unpack(void *arg, sint32 unused);
#else
void Pl_key_unpack(); // signature differs between callers; see code_8002e7a8.h
#endif
void Pl_World_Pos_Calc(); // signature differs between callers; see code_8002e7a8.h
void Pl_Shadow_Trans(PL_WORK *pl, sint32 a1, sint32 a2, sint32 a3);
extern uint8 D_80097D9C[];
void Camera_cmd_set(void *data);
sint32 Scr_wall_dist_check(PL_WORK *pl);
void Pl_move(PL_WORK *pl, sint32 x, sint32 y, sint32 z);
void pl_pitch_accel(PL_WORK *pl, sint32 a1, sint32 a2, uint16 mask);
sint32 Pl_anim_buster(PL_WORK *pl);
sint32 Pl_anim_special(PL_WORK *pl);
void Pl_key_type_set(); // signature differs between callers
void Player_weapon_init(PL_WORK *wp);
void Player_weapon_refill(void);
void Mem_clear(void *start, void *end);
extern uint32 Player_work_used;
extern PL_HEIGHT_INFO Pl_hit_box;
extern uint8 Cd_ring_buf[]; // same as cd_local.h
// Generic effect allocator; CODE456_WORK is its full layout (code_800456d8.h).
struct CODE456_WORK *Open_EFFECT_WORK(void);
void pl_air_move(PL_WORK *pl, sint32 index);
void Gauge_hide(void);
void pl_run_move(PL_WORK *pl, sint32 dir);
void pl_fall_start(PL_WORK *pl);
sint32 Scr_height_calc(); // signature differs between callers; see code_80048620.h
sint32 Gauge_life_hit_show(sint32 arg);
void Swing_Camera2(); // takes a CAM_DELTA pointer; see code_80037fb4.h
void pl_effect_pos_set(PL_WORK *pl, PL_EFFECT *fx, sint32 arg);
void Obj_pos_adj_round(); // signature differs between callers; see code_8002e7a8.h
// Hand-written copy entry in asm_fastmem.s; not in the symbol registry yet.
void Mem_copy_blocks(void *src, void *dst, sint32 count);

// Player_work by its fixed address: GCC 2.7 rebuilds a literal address with lui at
// each access instead of keeping the symbol's address in a register (Game_auto_map).
#define PLAYER_WORK_PTR ((PL_WORK *)0x800B51B0)

// 3x3 rotation plus translation, PsyQ MATRIX layout.
typedef struct
{
    sint16 m[3][3];
    sint16 pad;
    sint32 t[3];
} PL_MATRIX;

// Collision box extents: x0..x1, z0..z1, then y0..y1.
typedef struct
{
    sint16 x0, x1;
    sint16 z0, z1;
    sint16 y0, y1;
} PL_BOUNDS;

void RotMatrixYXZ();      // argument types differ between callers
void Calc_rotate_about(); // signature differs between callers; see code_8002e7a8.h
sint32 Calc_distance_xz(sint16 *a, sint16 *b);

extern sint32 Lockon_target; // same as code_8002e7a8.h
extern sint32 Gauge_drawn;    // same as code_8005c258.h

// Common head of the 0x3C0, 0x5A4 and 0x10C entity records as the lock-on search
// (pl_investigate_check) reads it: collision bounds, then position and rotation.
typedef struct
{
    sint8 flags;
    uint8 reserved01;
    uint8 kind;
    uint8 reserved03[0xD];
    PL_BOUNDS *bounds;
    PL_SHORT_VECTOR position;
    uint8 reserved1C[0x38];
    PL_SHORT_VECTOR rotation;
} PL_TARGET;

// The 0x50-byte records: bounds and two candidate positions.
typedef struct
{
    sint8 flags;
    uint8 reserved01[0xF];
    PL_BOUNDS *bounds;
    uint8 reserved14[0x8];
    sint16 x1c, y1e, z20;
    uint8 reserved22[0x16];
    sint16 x38, y3a, z3c;
    uint8 reserved3E[0x12];
} PL_TARGET50;

sint32 rsin(sint32 angle);
sint32 rcos(sint32 angle);
sint32 pl_front_box_check(PL_WORK *pl, PL_SHORT_VECTOR *pos, PL_SHORT_VECTOR *rot, PL_BOUNDS *box);

#endif
