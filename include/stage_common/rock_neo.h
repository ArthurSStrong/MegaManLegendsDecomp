#ifndef STAGE_COMMON_ROCK_NEO_H
#define STAGE_COMMON_ROCK_NEO_H

#include "common.h"

// ROCK_NEO.EXE declarations used by the shared stage code. Overlays don't see ROCK_NEO.EXE's
// headers when compiling, so these are the stage code's own views: only the fields it uses.

// Evaluates `x` twice, like Capcom's own.
#define STCOM_ABS(x) ((x) < 0 ? -(x) : (x))
// GCC's builtin abs: it keeps a stack temporary per use, where the macro reserves none.
int abs(int x);

// Game_work's stage (stage_no) and room (area_no) read as one halfword: stage | room << 8.
#define STCOM_STAGE_ROOM (*(uint16 *)&Game_work.stage_no)

// Player_work at its fixed address: GCC rebuilds a literal address at each access instead of
// keeping it in a register.
#define STCOM_PLAYER_WORK_PTR ((STCOM_PL_WORK *)0x800B51B0)

typedef struct
{
    sint16 x, y, z, pad;
} STCOM_SVECTOR;

// A 16.16 fixed-point value whose integer half is read on its own.
typedef union
{
    sint32 value;
    struct
    {
        uint16 fraction;
        sint16 integer;
    } words;
} STCOM_FIXED;

typedef struct
{
    sint32 x, y, z, pad;
} STCOM_FIXED_VECTOR;

// ROCK_NEO's camera work at 0x800A3958 (its CAM_WORK, camera.h).
typedef struct
{
    uint8 routine_0;                // 00
    uint8 mode_1;                   // 01
    uint8 cur_weight_2;             // 02
    uint8 weight_cut_3;             // 03
    uint8 mode_4;                   // 04: 1 follows the player, 3 the scene camera
    uint8 follow_mode_5;            // 05
    uint8 behind_mode_6;            // 06
    uint8 swing_7;                  // 07: the shake Swing_Camera sets
    uint8 aim_mode_8;               // 08
    sint8 blend_step_9;             // 09
    sint8 blend_timer_A;            // 0A
    uint8 reserved0B;               // 0B
    sint32 dist_0C;                 // 0C
    sint32 rot_10;                  // 10
    sint32 height_14;               // 14
    sint32 ofs_dist_18;             // 18
    sint32 ofs_rot_1C;              // 1C
    sint32 ofs_height_20;           // 20
    sint32 dist_24;                 // 24
    sint32 rot_28;                  // 28
    sint32 height_2C;               // 2C
    sint32 alt_dist_30;             // 30
    sint32 alt_rot_34;              // 34
    sint32 alt_height_38;           // 38
    sint32 dist_3C;                 // 3C
    sint32 rot_40;                  // 40
    sint32 height_44;               // 44
    STCOM_FIXED_VECTOR pos_48;      // 48
    STCOM_FIXED_VECTOR ofs_pos_58;  // 58
    STCOM_FIXED_VECTOR pos_68;      // 68
    STCOM_FIXED_VECTOR alt_pos_78;  // 78
    STCOM_FIXED_VECTOR pos_88;      // 88
    STCOM_FIXED_VECTOR pos_98;      // 98: the camera position
    STCOM_FIXED_VECTOR pos_prev_A8; // A8
    uint8 reservedB8[0x2C];         // B8
} STCOM_CAM_WORK;

extern STCOM_CAM_WORK Camera_work;

// ROCK_NEO's first pad (its PAD_WORK, pad.h): the button words the stages read.
typedef struct
{
    uint8 reserved00[0x26];
    uint16 held;     // 26
    uint16 previous; // 28
    uint16 pressed;  // 2A
} STCOM_PAD;

extern STCOM_PAD Joy1;

// A short vector also written as two words.
typedef union
{
    STCOM_SVECTOR v;
    uint32 words[2];
} STCOM_SVECTOR_W;

// Game_work (ROCK_NEO's GAME_WORK)
typedef struct
{
    sint8 mode_0;           // 00
    uint8 reserved01[0x4F]; // 01
    sint8 stage_no;         // 50: stage
    sint8 area_no;          // 51: room
    sint8 sce_no;           // 52: the room's script set
    uint8 reserved53[0x25]; // 53
    uint8 warp_flag;        // 78
    uint8 warp_stage_no;    // 79
    uint8 warp_area_no;     // 7A
    uint8 reserved7B[6];    // 7B
    uint8 mode_request;     // 81
} STCOM_GAME_WORK;

// PsyQ's MATRIX.
typedef struct
{
    sint16 m[3][3];
    sint32 t[3];
} STCOM_MATRIX;

// A primitive's color word (code in the top byte), whose red byte is also read on its own.
typedef union
{
    uint32 word;
    uint8 rgb[4];
} STCOM_COLOR;

// A 0x34-byte sprite record: in stcom06's work slot at +0x88, copied whole into an effect.
typedef struct
{
    uint32 mode_0;          // 00
    STCOM_COLOR color_4;    // 04
    sint16 pos_8[3];        // 08: x, y, z
    uint8 u_E;              // 0E
    uint8 v_F;              // 0F
    uint16 size_10;         // 10
    sint16 rot_12;          // 12
    uint32 hit_14;          // 14: collision result bits (spawn speed until the first frame)
    sint32 value_18;        // 18
    uint8 reserved1C[8];    // 1C
    STCOM_SVECTOR position; // 24
    uint8 reserved2C[8];    // 2C
} STCOM_SPRITE;

// A 0x48-byte effect slot from Open_EFFECT_WORK (only the fields used so far).
typedef struct
{
    uint8 flags_0;       // 00
    uint8 reserved01;    // 01
    uint8 kind_2;        // 02
    uint8 variant_3;     // 03
    uint8 reserved04[4]; // 04
    uint8 routine_0;     // 08
    uint8 routine_1;     // 09: also a frame counter (stcom14)
    uint8 routine_2;     // 0A
    uint8 timer_B;       // 0B: frames (stcom35)
    uint8 value_C;       // 0C
    sint8 value_D;       // 0D
    sint8 timer_E;       // 0E: frames left
    sint8 value_F;       // 0F
    uint8 reserved10[4]; // 10
    STCOM_SPRITE sprite; // 14 (position at 38)
} STCOM_EFFECT;

// Player_work (ROCK_NEO's PL_WORK)
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01[7];               // 01
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 reserved0B;                  // 0B
    sint32 value_C;                    // 0C
    uint8 reserved10[4];               // 10
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x28];            // 2C
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x12];            // 5C
    sint16 life;                       // 6E
    uint8 reserved70;                  // 70
    sint8 damage_dir;                  // 71: sign bit tested
    uint8 reserved72[4];               // 72
    sint8 ride_flag;                   // 76: nonzero while holding something
    uint8 reserved77[0x30];            // 77
    sint8 step_ctl;                    // A7: sign bit tested
    uint8 reservedA8[8];               // A8
    sint16 life_max;                   // B0
    uint8 reservedB2[0xB];             // B2
    uint8 flags_bd;                    // BD
    uint8 reservedBE[2];               // BE
    void *ride_obj;                    // C0: the work slot it holds
    STCOM_SVECTOR view_pos;            // C4
    uint8 reservedCC[0xB8];            // CC
    void *target_184;                  // 184: the work slot the player is talking to
    uint8 reserved188[0x262];          // 188
    sint16 parts_posl_8_y;             // 3EA: a height (stcom11 aims at it)
    uint8 reserved3EC[0x5C];           // 3EC
    uint8 demo_seq_no;                 // 448
    uint8 reserved449[0x33B];          // 449
} STCOM_PL_WORK;

extern STCOM_PL_WORK Player_work;
extern STCOM_GAME_WORK Game_work;
extern sint16 Room_entry_dest_x;
extern sint16 Room_entry_dest_y;
extern sint16 Room_entry_dest_z;
extern sint16 Room_entry_rot;
extern sint8 Room_entry_mode;
extern sint8 Room_entry_flags;
extern uint8 Room_entry_stage;
extern uint8 Room_entry_room;
extern uint8 Room_entry_fade_in;
extern uint8 Room_entry_fade_out;
extern sint16 Fade_busy;
extern sint8 Message_event[]; // [0]: nonzero while the screen is fading
extern uint32 Moji_flag;
extern uint16 Clut_buf[]; // CLUT rows the CD loads; the palettes overlays fade

sint32 rand(void);
void MojiTaskKill(void);
// ROCK_NEO's prototype takes uint8s, but the stage code passes signed bytes without
// narrowing them (stcom12_examine), so it was compiled against an int prototype.
void MojiTaskExec2(sint32 a, sint32 b);
sint32 Camera_moving(void);
sint32 Camera_return_resume(void);
sint32 Calc_degree2(STCOM_SVECTOR *pos, STCOM_SVECTOR *target);
void Camera_move_set_pause(STCOM_FIXED_VECTOR *pos, sint32 a1, sint32 angle, sint32 a3);
// Muku (turns the angle `rot` at `pos` toward `target` by at most `speed`, returns the
// step) is declared by each file's header: stcom15 uses its result without narrowing (int), the
// others as a sint16.
// Scr_height_check (the ground height under a work slot) is declared by each file's header: ROCK_NEO
// returns an int, and stcom15 compares the result unextended, but stcom04 and stcom12 narrow it
// to sint16 at the call.
// Muku_angle (steps an angle toward a goal by at most a speed, returns the step) is declared
// by each file's header: its callers disagree on the return type (sint16 in stcom01, int in
// stcom04, which retail evidently called without a sint16 prototype).
// Rotates (x, y, z) by `angle` into `out`.
STCOM_FIXED_VECTOR *Calc_local_vec(STCOM_FIXED_VECTOR *out, sint32 angle, sint16 x, sint16 y,
                                   sint16 z);
void Model_work_init(void *wp, uint8 *variant);
void EM_Char_Set(void *wp, sint32 anim, sint32 arg);
void EM_Char_Move(void *wp);
void Model_Shadow_Trans(void *wp, sint32 a1, sint32 a2, sint32 a3);
void Solid_set(void *wp, sint32 a1, sint32 a2, sint32 a3);
// Moves a work slot by (x, y, z) along its rotation. ROCK_NEO declares sint16 parameters, but
// stcom13 passes velocity * 16 without narrowing, so the stage code saw int ones.
void Obj_pos_set(void *wp, sint32 x, sint32 y, sint32 z);
void Message_event_set(void *pos, sint32 a1, sint32 a2, sint32 a3);
// Frees a 0x24-byte event work slot.
void Close_EVE_WORK(void *wp);
void Sound_call2(sint16 id, void *args);
void Sce_flag_on(sint32 flag);
void Obj_work_flag_change(sint32 mask, sint32 flags);
void Moji_param_exec(sint32 index, sint32 mode, sint32 value, sint32 id);
void Fade_start(sint32 arg);
sint32 Set_Atari(void *pos, sint32 half, sint32 arg2, sint32 arg3, sint32 id, void *tbl,
                     sint32 arg6, sint32 arg7, sint32 arg8);
void Solid_mover_set(void *wp);
// Allocates an effect record; NULL when none is free.
STCOM_EFFECT *Open_EFFECT_WORK(void);
// Sets a 16.16 position from a short one.
void Obj_pos_adj_round(STCOM_FIXED_VECTOR *fixed, STCOM_SVECTOR *pos);
void Close_PL_SHL_WORK(void *wp);
void Scr_vec_reflect(STCOM_SVECTOR *velocity, sint32 hit);
// PsyQ libgte.
sint32 rsin(sint32 a);
sint32 rcos(sint32 a);
void Player_control_on(void *pl);
// Nonzero when the player is free to be taken over by a script.
sint32 Player_control_off(void *pl);
void Cd_xa_seek_id(sint32 arg);
// Moves `pos` (and its 16.16 copy) by (x, y, z) turned by `angle`. ROCK_NEO declares sint16
// offsets, but stcom17 passes 0xFF710 unnarrowed, so the stage code saw int ones.
void Obj_pos_move(STCOM_SVECTOR *pos, STCOM_FIXED_VECTOR *fixed, sint32 angle, sint32 x, sint32 y,
                  sint32 z);
sint32 Scr_line_check(void *wp);
sint32 Map_obj_hit_life(void *wp);
void Map_obj_hit_damage(sint32 value, uint32 amount);
// Distance between two positions.
sint32 Calc_distance(STCOM_SVECTOR *a, STCOM_SVECTOR *b);
// Frees a 0x10C-byte work slot.
void Close_SHL_WORK(void *wp);
// PsyQ libgte.
STCOM_MATRIX *RotMatrixYXZ(STCOM_SVECTOR *r, STCOM_MATRIX *m);
STCOM_MATRIX *ScaleMatrix(STCOM_MATRIX *m, STCOM_FIXED_VECTOR *v);
// Distance between two work slots' positions.
uint32 Obj_distance(void *a, void *b);
void EM_Char_Move2(void *wp);
void EM_World_Pos_Calc_YXZ(void *wp);
sint32 Scr_area_check(STCOM_SVECTOR *pos);
sint32 Scr_collision_check(void *wp);
// Frees a 0x3C0-byte work slot.
void Close_EM_WORK(void *wp);
// Hand-written: copies `count` 32-byte blocks.
void Mem_copy_blocks(void *src, void *dst, sint32 count);

// Room_entry_mode read as an array (the same symbol): GCC keeps an array's address in a register
// across calls, where the scalar gets a lui/%lo pair at each access.
extern sint8 Room_entry_mode_A[] __asm__("Room_entry_mode");
// Game_work's halfword at +0x5C (a life counter in st17) as an array, for the same reason.
extern sint16 Game_work_5C[] __asm__("Game_work+0x5C");

#endif // STAGE_COMMON_ROCK_NEO_H
