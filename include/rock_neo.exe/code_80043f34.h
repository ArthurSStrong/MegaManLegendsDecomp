#ifndef ROCK_NEO_CODE_80043F34_H
#define ROCK_NEO_CODE_80043F34_H

#include "common.h"

// Local view of the effect work structure used by the code_80043F34 helpers.
typedef struct CODE43_INNER
{
    uint8 reserved00[0x10];
    uint32 value_10;
} CODE43_INNER;

typedef struct CODE43_PARENT
{
    uint8 reserved00[0x70];
    CODE43_INNER *inner_70;
} CODE43_PARENT;

// Position record at +0x38 (copied as eight unaligned bytes)
typedef struct
{
    sint16 x;
    sint16 y;
    sint16 z;
    sint16 w;
} CODE43_POS8;

typedef struct
{
    uint8 b[8];
} CODE43_B8;

typedef struct CODE43_WORK
{
    uint8 flags_0;
    uint8 byte_1;
    uint8 kind_2;
    uint8 variant_3;
    uint8 reserved04[4];
    uint8 routine_8;
    uint8 count_9;
    uint8 index_a;
    uint8 timer_b;
    sint8 sound_flag_c;
    sint8 sel_d;
    sint8 sel_e;
    sint8 sel_f;
    uint8 reserved10[4];
    union
    {
        uint32 word;
        CODE43_PARENT *parent;
    } u14;
    uint32 color_18;
    uint8 sound_1c[2];
    uint16 y_1e;
    uint16 z_20;
    uint8 u_22;
    uint8 v_23;
    uint16 hit_size_24;
    uint16 value_26;
    sint16 acc_x_28;
    sint16 acc_y_2a;
    sint16 acc_z_2c;
    sint16 reserved2e;
    sint16 vx_30;
    sint16 vy_32;
    sint16 vz_34;
    uint8 reserved36[2];
    CODE43_POS8 pos_38;
    uint32 word_40;
    uint32 word_44;
} CODE43_WORK;

// Halfword view of the packed field at +0x1C
#define CODE43_HALF_1C(wp) (*(uint16 *)(wp)->sound_1c)

// Word and halfword views of packed fields by byte offset
#define CODE43_W(wp, off) (*(uint32 *)((uint8 *)(wp) + (off)))
#define CODE43_H(wp, off) (*(uint16 *)((uint8 *)(wp) + (off)))

typedef void (*CODE43_FUNC)(CODE43_WORK *wp);

typedef struct
{
    uint16 a;
    uint16 b;
} CODE43_PAIR;

typedef struct
{
    uint32 word_14;
    uint32 word_18;
    uint8 value_22;
    uint8 value_23;
    uint8 value_24;
    uint8 routine_8;
} CODE43_ENTRY;

typedef struct
{
    sint32 vx;
    sint32 vy;
    sint32 vz;
} CODE43_VEC;

extern uint8 Player_work[];
#define CODE43_PLAYER_H(off) (*(sint16 *)(Player_work + (off)))
#define CODE43_PLAYER_B(off) (*(sint8 *)(Player_work + (off)))
#define CODE43_PLAYER_W(off) (*(uint32 *)(Player_work + (off)))
// Fade limits per selector (eight-byte records)
typedef struct
{
    sint16 limit;
    sint16 speed;
    sint16 high;
    uint8 step;
    uint8 reserved07;
} CODE43_FADE;

extern CODE43_FADE Effect_explosion_pulse_tbl[];
extern CODE43_FADE Effect_explosion_fade_tbl[];
// The fade-out table keeps its step in the byte after the limit.
typedef struct
{
    sint16 limit;
    uint8 step;
    uint8 reserved03[5];
} CODE43_FADE_STEP;
extern CODE43_FADE_STEP Effect_explosion_dim_tbl[];
extern CODE43_FUNC Effect_explosion_size_tbl[];
extern uint8 Effect_explosion_damage_tbl[]; // by sel_d
extern uint8 effect_explosion_hit[]; // the hit slot every explosion passes to Set_Atari
extern CODE43_FUNC Effect_explosion_tbl[];
extern CODE43_FUNC Effect_ghost_tbl[];
extern CODE43_FUNC Effect_buster_hit_tbl[];
extern CODE43_FUNC Effect_smoke_tbl[];
extern CODE43_FUNC Effect_arm_hit_tbl[];
extern CODE43_FUNC Effect_shot_hit_tbl[];
extern CODE43_FUNC Effect_debris_tbl[];
extern CODE43_PAIR Effect_shot_hit_flash_tbl[];
extern CODE43_ENTRY Effect_shot_hit_param_tbl[];
extern uint8 Effect_explosion_model_tbl[];
extern CODE43_PAIR Effect_explosion_speed_tbl[][4]; // [value_3 & 0xF][sel_d]
extern uint8 Effect_smoke_time_1[];
extern uint8 Effect_smoke_time_2[];
extern uint8 Effect_smoke_time_3[];
extern uint8 effect_smoke_time_small[4];
extern uint8 effect_smoke_time_mid[4];
extern uint8 effect_smoke_time_large[4];
extern uint8 Effect_buster_hit_u_tbl[];
extern uint8 Effect_buster_hit_v_tbl[];
extern uint8 Effect_buster_hit_time_tbl[];
extern uint8 Effect_buster_hit_size_tbl[];
extern uint8 Effect_arm_hit_u_tbl[];
extern uint8 Effect_arm_hit_v_tbl[];
extern uint8 Effect_arm_hit_time_tbl[];
extern uint8 Effect_arm_hit_size_tbl[];

void Close_EFFECT_WORK(CODE43_WORK *wp);
void RotMatrixY();
sint32 Set_Atari(void *pos, sint32 half, sint32 arg2, sint32 arg3, sint32 id, void *tbl,
                 uint32 flags, sint32 arg7, sint32 arg8);
sint32 Scr_line_calc(void *a, void *b, sint32 c, uint8 d);
void Model_work_init(CODE43_WORK *wp, void *arg);
CODE43_WORK *Open_EFFECT_WORK(void);
void Swing_Camera(sint32 arg);
sint32 Scr_point_height(void *pos);
void Sound_call2(sint16 id, void *args);
void ScaleMatrix(void *matrix, CODE43_VEC *scale);
sint32 rand(void);
sint32 rcos(sint32 angle);
sint32 rsin(sint32 angle);

#endif
