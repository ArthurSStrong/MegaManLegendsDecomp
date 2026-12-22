#ifndef ROCK_NEO_CODE_800456D8_H
#define ROCK_NEO_CODE_800456D8_H

#include "sound.h"
#include "code_800133d8.h"
#include "game.h"

typedef struct
{
    sint16 vx, vy, vz, pad;
} CODE456_SVECTOR;

typedef struct
{
    sint32 vx, vy, vz, pad;
} CODE456_VECTOR;

// 3x3 rotation matrix; the translation area is reused for scalar fields.
typedef struct
{
    sint16 m[3][3];
    sint16 pad12;
    union
    {
        sint32 t[3];
        struct
        {
            sint16 tx_lo;
            sint16 vy_2e;
            sint16 ty_lo;
            sint16 ty_hi;
            sint16 acc_y_34;
            sint16 tz_hi;
        } h;
    } tr;
} CODE456_MTX;

typedef union
{
    SOUND_ARGS args;
    PL_SHORT_VECTOR pos;
    uint16 half[4];
    uint32 word[2];
} CODE456_SND;

typedef struct CODE456_WORK
{
    uint8 routine_0;
    uint8 id_1;
    uint8 index_2;
    uint8 variant_3;
    uint8 routine_4;
    uint8 reserved05[3];
    uint8 routine_8;
    uint8 routine_9;
    uint8 size_a;
    uint8 timer_b;
    sint16 rot_c;
    sint16 rot_e;
    uint8 reserved10[8];
    CODE456_MTX mtx_18;
    CODE456_SND snd_38;
    uint32 color_40;
    void *model_44;
} CODE456_WORK;

// Alternate view used by the animation-step routines.
typedef struct
{
    uint8 routine_0;
    uint8 reserved01[2];
    uint8 variant_3;
    uint8 reserved04[4];
    uint8 routine_8;
    uint8 step_9;
    uint8 timer_a;
    uint8 timer_b;
    sint8 value_c;
    sint8 index_d;
    sint8 timer_e;
    uint8 reserved0f[5];
    uint32 word_14;
    uint32 word_18;
    uint8 reserved1c[6];
    uint8 u_22;
    uint8 v_23;
    uint16 value_24;
} CODE456_ANIM;

typedef struct
{
    uint16 angle[8];
    sint16 index[8];
} CODE456_SPARK_DATA;

// View used by the spark spawner: two parallel arrays of eight halfwords.
typedef struct
{
    uint8 routine_0;
    uint8 reserved01[2];
    uint8 variant_3;
    uint8 reserved04[2];
    uint8 flags_6;
    uint8 reserved07;
    uint8 routine_8;
    uint8 reserved09[0x13];
    sint16 x, y, z;
    uint8 reserved22[6];
    CODE456_SPARK_DATA data;
} CODE456_SPARK;

// View used by the item-box routines: the matrix area is cleared as words.
typedef struct
{
    uint8 routine_0;
    uint8 id_1;
    uint8 index_2;
    uint8 variant_3;
    uint8 reserved04[4];
    uint8 routine_8;
    uint8 reserved09;
    uint8 step_a;
    uint8 timer_b;
    sint8 sound_c;
    uint8 reserved0d[0xB];
    union
    {
        uint32 w[8];
        sint16 h[16];
        CODE456_MTX mtx;
    } m18;
    CODE456_SND snd_38;
    uint32 color_40;
    sint16 size_44[2];
} CODE456_BOX;

typedef struct
{
    uint32 word;
    uint8 value_4;
    uint8 timer_5;
    uint8 u_6;
    uint8 v_7;
} CODE456_ANIM_STEP;

typedef struct
{
    uint32 word;
    uint8 reserved04[12];
} CODE456_ENTRY;

// Six-byte table records read through separate symbols.
typedef struct
{
    uint16 v;
    uint8 pad[4];
} CODE456_H6;

typedef struct
{
    uint8 v;
    uint8 pad[5];
} CODE456_B6;

typedef struct
{
    sint16 h[6];
} CODE456_REC12;

typedef void (*CODE456_FUNC)(CODE456_WORK *wp);

#define CODE456_FRAME (*(uint16 *)0x1F800002)

extern CODE456_FUNC Effect_explosion2_tbl[];
extern CODE456_FUNC Effect_dash_spark_tbl[];
extern CODE456_FUNC Effect_wall_spark_tbl[];
extern CODE456_FUNC Entry_walk_tbl[];
extern uint16 Debris_scale_tbl[];
extern uint16 Item_drop_scale_tbl[];
extern uint16 Debris_touch_tbl[];
extern uint16 Item_drop_touch_tbl[][4];
extern uint16 Item_zenny_tbl[][8];
extern uint16 Item_life_tbl[][8];
extern CODE456_ANIM_STEP Explosion2_burst_tbl[];
extern CODE456_ENTRY **Em_param_tbl;
extern CODE456_ENTRY **Work_5A4_param_tbl;
extern CODE456_ENTRY **Shl_param_tbl;
extern CODE456_ENTRY **Work_50_param_tbl;
extern PL_WORK Player_work2;
extern CODE456_FUNC Effect_explosion2_size_tbl[];
extern uint8 effect_explosion2_hit[]; // the hit slot it passes to Set_Atari
extern CODE456_B6 Wall_spark_time_tbl[];
extern CODE456_B6 Wall_spark_big_time_tbl[];
extern CODE456_H6 Wall_spark_u_tbl[];
extern CODE456_H6 Wall_spark_v_tbl[];
extern CODE456_H6 Wall_spark_big_u_tbl[];
extern CODE456_H6 Wall_spark_big_v_tbl[];
extern CODE456_REC12 Item_drop_hit_box_tbl[][4];
extern CODE456_REC12 Debris_hit_box_tbl[];
extern uint16 Debris_angle_step_tbl[];
extern uint16 Item_drop_angle_step_tbl[];
extern sint16 Item_drop_speed_tbl[];
extern uint16 Item_drop_rise_tbl[];
extern uint8 Item_size_tbl[][16];
extern uint32 Item_drop_color[][5];
extern uint32 Item_drop_energy_color[][4];
extern uint32 Item_drop_color_tbl[][32];
extern uint32 Item_drop_energy_color_tbl[];
extern sint16 Debris_speed_tbl[];
extern uint16 Debris_rise_tbl[];
extern uint8 Debris_size_tbl[][16];
// The debris pieces' five models, picked at random.
extern uint8 Debris_model_0[];
extern uint8 Debris_model_1[];
extern uint8 Debris_model_2[];
extern uint8 Debris_model_3[];
extern uint8 Debris_model_4[];
extern sint32 item_drop_color_frame;
extern CODE456_FUNC Item_drop_tbl[];
extern uint16 Item_drop_glint_uv_tbl[][4];
extern uint8 Item_drop_glint_size_tbl[]; // by value_a

void Close_EFFECT_WORK(void *wp);
uint32 Obj_id_class(uint8 id);
void Model_work_init(void *wp, uint8 *arg);
void Money_add(uint32 id, sint32 arg1, sint32 arg2);
void Pl_life_add(uint32 id, sint32 arg1);
sint32 Scr_height_calc(void *snd, CODE456_REC12 *rec, sint32 arg2, sint32 arg3);
sint32 Scr_move_check(void *snd, PL_SHORT_VECTOR *old, sint32 arg2, CODE456_REC12 *rec);
void item_drop_set(PL_SHORT_VECTOR *pos, uint32 arg);
#ifdef __wasm32__
sint32 Scr_vec_reflect(void *tr, sint32 flags);
#else
void Scr_vec_reflect(void *tr, sint32 flags);
#endif
void debris_tumble(CODE456_WORK *wp);
void debris_touch_check(CODE456_WORK *wp);
void item_drop_tumble(CODE456_WORK *wp);
void item_drop_spin(CODE456_WORK *wp);
void item_drop_get(CODE456_WORK *wp);
void explosion2_burst_step(CODE456_ANIM *wp);
void explosion2_burst_start(CODE456_ANIM *wp);
sint32 calc_distance(CODE456_SVECTOR *a, CODE456_SVECTOR *b);
void Swing_Camera(sint32 arg);
uint32 *Line_alloc(void);
sint32 Scr_point_height(void *pos);
uint8 dash_spark_check(void *wp);
void Effect_dash_spark_init(CODE456_SPARK *wp);
sint32 Set_Atari(void *pos, sint32 half, sint32 arg2, sint32 arg3, sint32 id, void *tbl,
                 uint32 flags, sint32 arg7, sint32 arg8);
sint32 rand(void);
sint32 rcos(sint32 angle);
sint32 rsin(sint32 angle);
CODE456_WORK *Open_EFFECT_WORK(void);
void RotMatrixY(sint32 angle, CODE456_MTX *m);
void RotMatrix(CODE456_SVECTOR *r, CODE456_MTX *m);
void ScaleMatrix(CODE456_MTX *m, CODE456_VECTOR *v);
sint32 SquareRoot0(sint32 a);
void item_drop_color_set(void);
uint32 *Billboard_alloc(void);

#endif
