#ifndef ST0E_H
#define ST0E_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom16.h"
#include "stage_common/stcom23.h"
#include "stage_common/stcom18.h"

// An absolute value; GCC 2.7 reserves an 8-byte stack temporary for each use
// (st0e_shl1c_variant_3_action_2).
#define ST0E_ABS(x) ((x) >= 0 ? (x) : -(x))

// The hit block at +0x368 of ST0E_ACTOR (+0x20 of its control block; registered through
// Set_Atari) and three timers.
typedef struct
{
    uint32 flags_0;        // 00
    sint32 value_4;        // 04
    uint32 power_8;        // 08: ORed into the hit flags
    uint16 value_C;        // 0C
    uint16 timer_E;        // 0E
    uint16 timer_10;       // 10
    uint8 reserved12[0xE]; // 12
} ST0E_ACTOR_HIT;

// From r3_st04 (ST04_ACTOR_CTL).
// The control block of ST0E_ACTOR at +0x348 (its routines reach the hit block through it).
typedef struct
{
    uint16 flags_0;       // 00
    uint16 value_2;       // 02
    sint16 timer_4;       // 04
    sint16 value_6;       // 06
    sint16 value_8;       // 08
    sint16 timer_A;       // 0A
    uint16 value_C;       // 0C
    uint16 timer_E;       // 0E
    sint32 found_10;      // 10: nonzero when it was hit (st0e_em3e_action_3_start)
    uint32 hit_14;        // 14: damage in the low 24 bits, kind bits above
    STCOM_SVECTOR pos_18; // 18: a copy of the position for the hit test
    ST0E_ACTOR_HIT hit;   // 20
} ST0E_ACTOR_CTL;

// From r3_st04 (ST04_ACTOR).
// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the blocks at +0x348
// and +0x368 named.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[2];                    // 04
    uint8 flags_6;                          // 06
    uint8 reserved07;                       // 07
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
    sint16 acc_x_4C;                        // 4C
    sint16 acc_y_4E;                        // 4E
    sint16 acc_z_50;                        // 50
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[4];                    // 70
    sint8 air_flag_74;                      // 74
    uint8 reserved75[3];                    // 75
    void *box_78;                           // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80
    uint8 reserved84[0x20];                 // 84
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
    STCOM_SVECTOR value_188;                // 188: where its pieces fly from (st0e_em35_01_main)
    uint8 reserved190[0x1B8];               // 190
    ST0E_ACTOR_CTL ctl;                     // 348: and the hit block at 368
    uint8 reserved388[0x38];                // 388
} ST0E_ACTOR;

typedef void (*ST0E_ACTOR_FUNC)(ST0E_ACTOR *wp);
// Four bytes per model part from +0x100 (STAGE_PART), with the last byte signed.
typedef struct
{
    uint8 value_0;
    uint8 reserved1[2];
    sint8 hide_3;
} ST0E_PART;

// A 0x5A4-byte work slot of a villager who talks, with the face at +0x500 (STAGE_OBJ keeps it at
// +0x4E0).
typedef struct
{
    sint8 flags_0;            // 00
    uint8 work_id_1;          // 01
    uint8 kind_2;             // 02
    uint8 variant_3;          // 03
    uint8 reserved04[4];      // 04
    uint8 routine_0;          // 08
    uint8 routine_1;          // 09
    uint8 routine_2;          // 0A
    uint8 routine_3;          // 0B
    sint8 timer_C;            // 0C
    sint8 value_D;            // 0D
    uint8 reserved0E[0x46];   // 0E
    STCOM_SVECTOR rotation;   // 54
    uint8 reserved5C[0x2C];   // 5C
    void *model_88;           // 88
    uint8 reserved8C[0x74];   // 8C
    ST0E_PART part_100[20];   // 100: value_3 is -1 on hidden parts
    uint8 reserved150[8];     // 150
    STCOM_SVECTOR_W scale;    // 158
    uint8 reserved160[0x26];  // 160
    STAGE_PAL pal[24];        // 186
    uint8 reserved246[0x2BA]; // 246
    STAGE_FACE16 face_500;    // 500
    uint8 reserved514[0x90];  // 514
} ST0E_TALKER;

typedef void (*ST0E_TALKER_FUNC)(ST0E_TALKER *wp);
// A matrix whose translation holds a rotation at +0x14 (ST0E_LEVER).
typedef union
{
    STCOM_MATRIX m;
    sint32 words[8];
    struct
    {
        sint16 m[3][3];
        sint16 pad;
        STCOM_SVECTOR rot; // 14
        uint16 flag_1C;    // 1C: a scene flag (ST0E_LEVER)
    } f;
} ST0E_ROT_MATRIX;

// A 0x50-byte slot (Open_WORK_50) like stcom22's lever, with its rotation at +0x2C.
typedef struct ST0E_LEVER ST0E_LEVER;
typedef void (*ST0E_LEVER_FUNC)(ST0E_LEVER *wp);

struct ST0E_LEVER
{
    uint8 flags_0;          // 00
    uint8 reserved01[2];    // 01
    uint8 variant_3;        // 03
    uint8 reserved04;       // 04
    uint8 value_5;          // 05: picks the scene flag
    uint8 reserved06[2];    // 06
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    uint8 reserved0C[0xC];  // 0C
    ST0E_ROT_MATRIX matrix; // 18
    uint8 reserved38[8];    // 38
    uint32 color_40;        // 40
    uint8 reserved44[0xC];  // 44
};

// Eight bytes of texture coordinates of a model face (Model_face_get, Model_face_uv_set).
typedef struct
{
    uint8 b[8];
} ST0E_UV8;

// A model's part list record (8 bytes; +2 is saved by st0e_w50_08_variant_1_0).
typedef struct
{
    uint8 reserved0[2]; // 0
    uint16 value_2;     // 2
    uint8 reserved4[4]; // 4
} ST0E_PART_REC;

typedef struct
{
    uint8 reserved00[0x24];
    ST0E_PART_REC *recs_24; // 24
} ST0E_MODEL_PARTS;

// A model as st0e_w50_08_variant_1_0 reaches it.
typedef struct
{
    uint8 reserved00[0x70];
    ST0E_MODEL_PARTS *parts_70; // 70
} ST0E_MODEL;

// A 0x50-byte slot of a panel whose face colors are kept per variant (st0e_w50_08_variant_1_0).
typedef struct
{
    uint8 flags_0;        // 00
    uint8 reserved01[2];  // 01
    uint8 variant_3;      // 03
    uint8 reserved04[4];  // 04
    uint8 routine_0;      // 08
    uint8 routine_1;      // 09
    sint8 uv_frame_A;     // 0A
    uint8 routine_3;      // 0B
    uint32 cell_C;        // 0C: the cell's value word
    uint8 reserved10[4];  // 10
    ST0E_MODEL *model_14; // 14
    union
    {
        STCOM_MATRIX m;
        struct
        {
            uint8 reserved00[0x14];
            uint32 key_14;   // 2C: the model (Stage_hed_model_get)
            sint32 value_18; // 30
            sint32 lit_1C;   // 34: nonzero once all three flags lit the panel
        } f;
    } matrix_18;          // 18
    STCOM_SVECTOR pos_38; // 38
    uint32 color_40;      // 40
    sint32 cell_44;       // 44: index into the room's cell table
    uint8 reserved48[8];  // 48
} ST0E_PANEL;

// A map rectangle: a corner (cells) and its size.
typedef struct
{
    sint8 x; // 0
    sint8 z; // 1
    uint8 w; // 2
    uint8 h; // 3
} ST0E_BOX;

typedef sint32 (*ST0E_TEST_FUNC)(STAGE_OBJ *wp);

// A hit block registered through Set_Atari: where it is tested and the flags of what hit it.
typedef struct
{
    STCOM_SVECTOR pos_0; // 00
    uint32 flags_8;      // 08: the hit's damage and kind bits
    uint8 reserved0C[4]; // 0C
} ST0E_HIT;

// The block at +0xCC of ST0E_VIEW as st0e_shl1c_variant_3_main reaches it: its hit block first.
typedef struct
{
    ST0E_HIT hit;         // 00
    uint8 data_10[4];     // 10
    STCOM_SVECTOR vec_14; // 14
    sint32 value_1C;      // 1C
    sint32 value_20;      // 20
    uint16 value_24;      // 24
    uint8 reserved26[2];  // 26
    sint16 value_28;      // 28
    uint8 reserved2A[4];  // 2A
    uint8 swing_back_2E;  // 2E: which way it swings
    uint8 value_2F;       // 2F: nonzero while it can be hit
} ST0E_VIEW_CTL;

// The hit block at +0xCC of ST0E_ITEM (registered through Set_Atari).
typedef struct
{
    STCOM_SVECTOR pos_0; // 00
    uint32 flags_8;      // 08: set when it was hit
    uint8 reserved0C[4]; // 0C
    uint8 msg_10;        // 10: the message it shows
    uint8 reserved11[3]; // 11
} ST0E_ITEM_HIT;

// A 0x10C-byte slot drawn as a sprite that jumps out and waits to be hit (st0e_shl2a_init,
// st0e_shl2a_main).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 work_id_1;                   // 01
    uint8 kind_2;                      // 02
    uint8 variant_3;                   // 03
    uint8 reserved04[4];               // 04
    uint8 routine_0;                   // 08
    uint8 routine_1;                   // 09
    uint8 routine_2;                   // 0A
    uint8 routine_3;                   // 0B
    sint8 flag_C;                      // 0C: which scene flag the hit sets
    uint8 reserved0D[7];               // 0D
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x18];            // 2C
    union
    {
        sint16 h[2];
        sint32 w;
    } u_44; // 44: speed x and y
    union
    {
        sint16 h[2];
        sint32 w;
    } u_48; // 48: speed z
    union
    {
        sint16 h[2];
        sint32 w;
    } u_4C;                 // 4C: [1] gravity
    uint8 reserved50[4];    // 50
    STCOM_SVECTOR rotation; // 54
    uint8 reserved5C[8];    // 5C
    sint32 value_64;        // 64
    uint8 reserved68[6];    // 68
    sint16 value_6E;        // 6E
    sint32 value_70;        // 70
    sint32 air_word_74;     // 74
    sint32 box_78;          // 78
    uint8 reserved7C[0xC];  // 7C
    uint32 code_88;         // 88: the sprite (as the SHL modules' SHL_SPRITE)
    uint32 color_8C;        // 8C
    sint16 x_90;            // 90
    sint16 y_92;            // 92
    sint16 z_94;            // 94
    uint8 scale_96;         // 96
    uint8 scale_97;         // 97
    uint16 size_98;         // 98
    uint8 reserved9A[0x32]; // 9A
    ST0E_ITEM_HIT hit;      // CC
    uint8 reservedE0[0x2C]; // E0
} ST0E_ITEM;

// A 0x10C-byte work slot with a model matrix at +0x8C.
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
    sint8 byte_C;                           // 0C
    sint8 byte_D;                           // 0D
    sint8 byte_E;                           // 0E
    sint8 byte_F;                           // 0F
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    sint32 vel_xy_44;                       // 44
    sint32 vel_z_48;                        // 48
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[8];                    // 68
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 reserved78[0x14];                 // 78
    STAGE_MATRIX matrix_8C;                 // 8C
    STCOM_SVECTOR position_AC;              // AC: the model's position
    uint32 color_B4;                        // B4
    uint8 reservedB8[0x1C];                 // B8
    sint32 value_D4;                        // D4
    uint8 reservedD8[0x34];                 // D8
} ST0E_10C;

typedef void (*ST0E_10C_FUNC)(ST0E_10C *wp);

// The block at +0xBC of ST0E_PROP (STCOM31_CTL's layout).
typedef struct
{
    uint16 flags_0;        // BC: 1 ends the state, 2 once it has landed
    uint16 random_2;       // BE: rand() each frame
    sint16 timer_4;        // C0
    uint16 reserved6;      // C2
    sint32 hit_8;          // C4: Set_Atari's result
    uint8 reservedC[0x44]; // C8
} ST0E_PROP_CTL;

// A 0x10C-byte slot (Open_SHL_WORK) of a prop drawn as a model, laid out as stcom31's vehicle
// (STCOM31_WORK); STAGE_PROP describes the same slot with the velocity as words.
typedef struct ST0E_PROP ST0E_PROP;
typedef void (*ST0E_PROP_FUNC)(ST0E_PROP *wp);

struct ST0E_PROP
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
    uint8 param_C;                          // 0C: heading / 0x200
    uint8 reserved0D[3];                    // 0D
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR_W rotation;               // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    union
    {
        sint16 h[2];
        sint32 w;
    } spin_64;              // 64: [1] a turn speed
    uint8 reserved68[6];    // 68
    sint16 value_6E;        // 6E
    sint32 value_70;        // 70
    sint32 air_word_74;     // 74
    void *box_78;           // 78
    uint8 reserved7C[0x10]; // 7C
    STCOM_MATRIX matrix;    // 8C
    STCOM_SVECTOR pos_AC;   // AC
    uint32 color_B4;        // B4
    uint8 reservedB8[4];    // B8
    ST0E_PROP_CTL ctl;      // BC
};

// A 0x48-byte effect slot drawn as a sprite packet (st0e_drop_move): a glow that drifts and fades.
// The motion every spark record starts with (func_8010D9F8): speed, rise, gravity, size.
typedef struct
{
    sint16 speed_0; // 0
    sint16 vy_2;    // 2
    sint16 ay_4;    // 4
    uint16 size_6;  // 6
} ST0E_SPARK_HEAD;

// A textured spark record (st0e_drop_tex_tbl).
typedef struct
{
    ST0E_SPARK_HEAD head; // 00
    uint32 uv_8;          // 08
    uint32 uv_C;          // 0C
    uint32 uv_10;         // 10
} ST0E_SPARK_TEX;

// A flat spark record (st0e_drop_flat_tbl).
typedef struct
{
    ST0E_SPARK_HEAD head; // 0
    uint32 mode_8;        // 8
    uint8 u_C;            // C
    uint8 v_D;            // D
    uint8 reservedE[2];   // E
} ST0E_SPARK_FLAT;

// A spark record of either kind.
typedef union
{
    ST0E_SPARK_HEAD head;
    ST0E_SPARK_TEX tex;
    ST0E_SPARK_FLAT flat;
} ST0E_SPARK;

typedef struct ST0E_GLOW ST0E_GLOW;
typedef void (*ST0E_GLOW_FUNC)(ST0E_GLOW *wp);

struct ST0E_GLOW
{
    uint8 flags_0;       // 00
    uint8 reserved01;    // 01
    uint8 kind_2;        // 02
    uint8 variant_3;     // 03: nonzero to draw
    uint8 reserved04[4]; // 04
    uint8 routine_0;     // 08
    uint8 routine_1;     // 09
    uint8 routine_2;     // 0A
    uint8 routine_3;     // 0B
    sint8 value_C;       // 0C
    uint8 reserved0D[7]; // 0D
    uint32 mode_14;      // 14
    uint32 color_18;     // 18
    union
    {
        struct
        {
            sint16 x; // 1C
            sint16 y; // 1E
        } h;
        uint32 w;
    } xy_1C;
    union
    {
        sint16 z; // 20
        uint32 w;
        struct
        {
            sint16 z; // 20
            uint8 u;  // 22
            uint8 v;  // 23
        } b;
    } z_20;
    uint16 size_24;      // 24
    uint8 reserved26[2]; // 26
    sint16 vx_28;        // 28
    sint16 vy_2A;        // 2A
    sint16 vz_2C;        // 2C
    sint16 ay_2E;        // 2E
    sint16 timer_30;     // 30
    uint8 reserved32[2]; // 32
    uint32 uv_34;        // 34
    uint32 uv_38;        // 38
    uint32 uv_3C;        // 3C
    uint8 reserved40[8]; // 40
};
// A view of the work slots r3_st0e's remaining routines take, with the fields named by offset
// (generated from their accesses; the objects differ, so a field may mean different things).
typedef struct ST0E_VIEW ST0E_VIEW;

typedef void (*ST0E_VIEW_FUNC)(ST0E_VIEW *wp);
struct ST0E_VIEW
{
    sint8 flags_0;        // 0
    uint8 value_1;        // 1
    uint8 kind_2;         // 2
    uint8 variant_3;      // 3
    uint8 value_4;        // 4
    uint8 value_5;        // 5
    uint8 value_6;        // 6
    uint8 reserved7[0x1]; // 7
    uint8 routine_0;      // 8
    uint8 routine_1;      // 9
    uint8 routine_2;      // A
    uint8 routine_3;      // B
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_C;                                  // C
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_44; // 44
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_48; // 48
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_4C;                      // 4C
    uint16 acc_z_50;             // 50
    uint8 reserved52[0x2];       // 52
    STCOM_SVECTOR rotation;      // 54
    STCOM_SVECTOR rotation_prev; // 5C
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_64;                // 64
    uint8 reserved68[0x6]; // 68
    sint16 damage_6E;      // 6E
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
    sint32 box_78;          // 78
    uint8 reserved7C[0x4];  // 7C
    sint32 dist_80;         // 80
    uint8 reserved84[0x4];  // 84
    sint32 value_88;        // 88
    STCOM_MATRIX matrix_8C; // 8C
    STCOM_SVECTOR vec_AC;   // AC
    sint32 color_B4;        // B4
    uint8 reservedB8[0x4];  // B8
    uint16 value_BC;        // BC
    sint16 value_BE;        // BE
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_C0;                  // C0
    uint8 reservedC4[0x8];   // C4
    ST0E_HIT hit_CC;         // CC
    uint8 data_DC[0x4];      // DC: Calc_hit_side's second argument (st0e_shl1c_variant_3_main)
    STCOM_SVECTOR vec_E0;    // E0
    sint32 hit_E8;           // E8
    sint32 value_EC;         // EC
    uint16 timer_F0;         // F0
    uint8 reservedF2[0x2];   // F2
    sint16 swing_peak_F4;    // F4: the speed at the last swing
    uint8 reservedF6[0x4];   // F6
    uint8 value_FA;          // FA
    uint8 value_FB;          // FB
    uint8 reservedFC[0xF];   // FC
    uint8 value_10B;         // 10B
    uint8 reserved10C[0xB];  // 10C
    uint8 value_117;         // 117
    uint8 reserved118[0x2B]; // 118
    uint8 value_143;         // 143
    uint8 reserved144[0x3];  // 144
    uint8 value_147;         // 147
    uint8 reserved148[0x3];  // 148
    uint8 value_14B;         // 14B
    uint8 reserved14C[0x3];  // 14C
    uint8 value_14F;         // 14F
    uint8 reserved150[0x8];  // 150
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_158; // 158
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_15C;                  // 15C
    uint8 reserved160[0x26];  // 160
    sint16 value_186;         // 186
    STCOM_SVECTOR vec_188;    // 188
    uint8 reserved190[0x9E];  // 190
    uint16 value_22E;         // 22E
    uint8 reserved230[0x128]; // 230
    sint32 value_358;         // 358
    sint32 value_35C;         // 35C
    uint8 reserved360[0x8];   // 360
    sint32 value_368;         // 368
    sint32 value_36C;         // 36C
    sint32 value_370;         // 370
    uint8 reserved374[0x4C];  // 374
};

extern STAGE_SLOT_FUNC *st0e_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st0e_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st0e_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st0e_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st0e_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st0e_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st0e_room_script_tbl[];
extern STAGE_ROOM2_FUNC st0e_event_19_tbl[];
extern sint16 *st0e_face_eyes_tbl[];
extern sint16 *st0e_face_mouth_tbl[];
extern STAGE_OBJ_FUNC st0e_em3e_tbl[];
extern STAGE_OBJ_FUNC st0e_shl1c_variant_3_tbl[];
extern STAGE_OBJ_FUNC st0e_shl1e_tbl[];
extern STAGE_OBJ_FUNC st0e_spark_spinner_tbl[];
extern STAGE_OBJ_FUNC st0e_w50_08_variant_tbl[];
extern STAGE_OBJ_FUNC st0e_w50_08_variant_0_tbl[];
extern STAGE_OBJ_FUNC st0e_w50_08_variant_1_tbl[];
extern STAGE_OBJ_FUNC st0e_eve13_tbl[];
extern STAGE_OBJ_FUNC st0e_eve13_action_tbl[];
extern uint16 st0e_em3e_count;
extern STAGE_OBJ_FUNC st0e_shl1c_variant_4_action_tbl[];
extern ST0E_TALKER_FUNC st0e_w5a4_05_06_pose_tbl[];
extern STCOM_FIXED_VECTOR st0e_spark_spinner_scale;
extern STCOM_EFFECT *st0e_spark_spinner_sparks[];
extern uint16 st0e_em3e_speed_tbl[];
extern ST0E_10C_FUNC st0e_shl1c_variant_4_tbl[];
extern ST0E_10C_FUNC st0e_shl2a_tbl[];
extern sint32 st0e_room_automap_tbl[];
extern void *st0e_room_spawn_tbl[];
extern void *st0e_room_exit_tbl[];
extern uint8 st0e_room_fog_tbl[][0x28];
extern uint8 st0e_room_shade_tbl[][8];
extern sint32 st0e_room_shade_idx[];
extern STAGE_SCRIPT_ENTRY st0e_event_19_slots[];
extern uint8 st0e_event_19_camera_0[];
extern uint8 st0e_event_19_camera_1[];
extern STAGE_ROOM2_FUNC st0e_event_19_script_0[];
extern STAGE_ROOM2_FUNC st0e_event_19_script_1[];
extern uint8 st0e_em35_01_box[];
extern uint8 st0e_em35_01_box2[];
extern STAGE_SLOT_FUNC st0e_em35_01_tbl[];
extern uint8 st0e_em3e_box[];
extern STAGE_SLOT_FUNC st0e_em3e_action_tbl[];
extern ST0E_PROP_FUNC st0e_pickup_tbl[];
extern ST0E_PROP_FUNC st0e_pickup_action_tbl[];
extern sint16 st0e_pickup_box[];
extern STAGE_SLOT_FUNC st0e_shl1b_tbl[];
extern ST0E_10C_FUNC st0e_shl1c_variant_tbl[];
extern STAGE_SLOT_FUNC st0e_shl1c_variant_3_action_tbl[];
extern uint16 st0e_shl1e_spawn_wait_tbl[];
extern uint8 st0e_shl1e_spark_ofs_tbl[];
extern uint32 st0e_w50_08_key_tbl[]; // the panel model key (st0e_w50_08_variant_1_0)
extern ST0E_LEVER_FUNC st0e_w50_08_variant_0_1_action_tbl[];
extern ST0E_SPARK_FLAT st0e_drop_flat_tbl[];
extern ST0E_SPARK_TEX st0e_drop_tex_tbl[];
extern ST0E_GLOW_FUNC st0e_drop_tbl[];
extern ST0E_TEST_FUNC st0e_eve13_box_test_tbl[]; // whether each box may talk (st0e_eve13_action_0)
extern ST0E_BOX st0e_eve13_box_tbl[];
extern sint32 st0e_eve13_box_flag_tbl[];
extern uint8 st0e_eve13_msg_tbl[];
// Face coordinates by variant (st0e_w50_08_variant_1_0); st0e_w50_08_uv_tbl_1 is
// st0e_w50_08_uv_tbl[1], read by variant - 1 (st0e_w50_08_variant_1_1), and
// st0e_w50_08_uv_tbl_4 is st0e_w50_08_uv_tbl[4].
extern ST0E_UV8 st0e_w50_08_uv_tbl[][16];
extern ST0E_UV8 st0e_w50_08_uv_tbl_1[][16];
extern ST0E_UV8 st0e_w50_08_uv_tbl_4[16];
extern uint16 st0e_w50_08_heights[][25];
extern void *D_8015C008[];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern void *D_80164008[];

void st0e_room1_script_3(void);
void st0e_room2_script_3(void);
void st0e_room0_script_4(void);
void st0e_room1_script_4(void);
void st0e_room2_script_4(void);
void st0e_event_19_run(STAGE_ROOM *wp);
void st0e_face_set(void *wp, STAGE_FACE16 *face, sint32 index);
void st0e_em3e_move(STAGE_OBJ *wp);
void st0e_pickup_close(STAGE_OBJ *wp);
void st0e_pickup_action_1(uint8 *arg0);
void st0e_pickup_action_5(uint8 *arg0);
void st0e_pickup_collect(STAGE_OBJ *wp);
void st0e_shl1b_close(STAGE_OBJ *wp);
void st0e_shl1c_variant_3(STAGE_OBJ *wp);
void st0e_shl1c_variant_3_close(STAGE_OBJ *wp);
void st0e_shl1c_variant_4_close(STAGE_OBJ *wp);
void st0e_shl1c_variant_8(STAGE_OBJ *wp);
void st0e_shl1e_move(STAGE_OBJ *wp);
void st0e_shl1e_close(STAGE_OBJ *wp);
void st0e_shl2a_close(STAGE_OBJ *wp);
void st0e_spark_spinner_move(STAGE_OBJ *wp);
void st0e_w50_08_move(STAGE_OBJ *wp);
void st0e_w50_08_variant_0(STAGE_OBJ *wp);
void st0e_w50_08_variant_0_close(STAGE_OBJ *wp);
void st0e_w50_08_variant_1(STAGE_OBJ *wp);
void st0e_w50_08_variant_1_close(STAGE_OBJ *wp);
void st0e_drop_init(STAGE_OBJ *wp);
void st0e_drop_rise(STAGE_OBJ *wp);
void st0e_drop_end(STAGE_OBJ *wp);
void st0e_eve13_move(STAGE_OBJ *wp);
void st0e_eve13_main(STAGE_OBJ *wp);
void st0e_eve13_close(STAGE_OBJ *wp);
sint32 st0e_eve13_box_test_0(void);
void st0e_event_19_script_1_step_2(STAGE_ROOM *wp);
void st0e_em3e_top_limit(STAGE_OBJ *wp);
void st0e_em3e_bottom_limit(STAGE_OBJ *wp);
void st0e_em3e_close(STAGE_OBJ *wp);
void st0e_shl1c_variant_4_action_1(STAGE_OBJ *wp);
void st0e_w50_08_variant_0_1_action_1(STAGE_FX *wp);
void st0e_event_19_script_1_step_3(STAGE_ROOM *wp);
void st0e_em3e_action_0(STAGE_OBJ *wp);
void st0e_shl1c_variant_4_main(STAGE_OBJ *wp);
void st0e_em3e_fall_step(ST0E_ACTOR *wp);
void st0e_em3e_action_2_next(ST0E_ACTOR *wp);
void st0e_em3e_action_2(STAGE_OBJ *wp);
void st0e_w5a4_05_06_pose_1(STAGE_OBJ *wp);
void st0e_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face);
// Open_WORK_50_index is declared in stage_common/stage.h.
void st0e_em3e_action_1_start(ST0E_ACTOR *wp);
void Close_WORK_50(void *wp);
void st0e_em3e_action_3_start(ST0E_ACTOR *wp);
void st0e_em3e_action_0_start(ST0E_ACTOR *wp);
void st0e_em35_01_main(ST0E_ACTOR *wp);
void st0e_em3e_action_2_start(ST0E_ACTOR *wp);
void st0e_shl1e_init(ST0E_VIEW *wp);
void st0e_em35_01_move(ST0E_VIEW *wp);
void st0e_shl1b_move(ST0E_VIEW *wp);
void st0e_em3e_open(ST0E_VIEW *);
void st0e_shl1e_sparks_open(ST0E_VIEW *);
void st0e_shl1e_damage(ST0E_VIEW *wp);
void st0e_shl1e_spawn(ST0E_VIEW *wp);
#ifdef __wasm32__
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos);
#else
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos, STCOM_EFFECT *effect);
#endif

void st0e_pickup_main(ST0E_PROP *wp);

extern sint16 Sin_tbl[]; // ROCK_NEO.EXE: a sine table
sint32 Scr_map_cell_get(sint32 a0, STCOM_SVECTOR *pos);
uint32 Map_obj_model_swap(sint32 idx, uint32 key);
void st0e_w50_08_variant_0_1(ST0E_LEVER *wp);
sint32 Search_Player(void *track, void *wp);

void func_8010D9F8(sint32 textured, sint32 type, sint32 count, STCOM_SVECTOR *pos);
void st0e_drops_open_arc(sint32 textured, sint32 type, sint32 count, STCOM_SVECTOR *pos,
                         sint32 from, sint32 to);
void Scr_event_check(void *wp);
void Ride_clear(void *wp);

// A ROCK_NEO record per 0x10C-slot kind (Shl_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;     // 08: life, in sixteenths
    uint8 reserved09; // 09
    uint8 power_A;    // 0A: its hit kind
} ST0E_KIND10C;

extern ST0E_KIND10C **Shl_param_tbl;

void Sce_exit_lock(sint32 a0, sint32 a1, sint32 a2);

ST0E_UV8 *Model_face_get(void *model, sint32 id);
void Model_face_uv_set(void *model, sint32 id, ST0E_UV8 *uv);
sint32 Scr_cell_get(STCOM_SVECTOR *pos);

#endif
