#ifndef ST0D_H
#define ST0D_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/stcom18.h"
#include "stage_common/stcom23.h"

// From r3_st0a (ST0A_CELL).
// From r3_st17 (ST17_CELL).
// A grid of 9 rows of 8 cells kept at a work slot's +0x88 (st17_w5a4_03_move's objects).
typedef struct
{
    STAGE_XYZ *origin_0; // 00
    uint8 state_4;       // 04
    uint8 shade_5;       // 05: subtracted from each color channel
    sint16 frame_6;      // 06: st0d_smoke_u_tbl[frame_6 / 4] is the texture u
    uint16 size_8;       // 08
    sint16 x_A;          // 0A
    sint16 y_C;          // 0C
    sint16 z_E;          // 0E
} ST0D_CELL;

// From r3_st0a (ST0A_GRID6).
// From r3_st17 (ST17_GRID6).
// Smoke kept at a work slot's +0x88 (st0d_smoke_move): up to 6 rows of 8 puffs, each row rising
// from one origin point.
typedef struct
{
    sint8 mode_0;            // 00: st0d_smoke_puff_tbl handler
    uint8 mask_1;            // 01: rows that also run st0d_smoke_draw_tbl
    uint8 reserved02;        // 02
    uint8 rows_3;            // 03: rows st0d_smoke_rows runs
    uint8 count_4[6];        // 04: per row
    uint8 reserved0A;        // 0A
    sint8 kind_B;            // 0B: st0d_smoke_draw_tbl handler
    sint32 frame_C;          // 0C
    sint32 color_10;         // 10
    ST0D_CELL cell_14[6][8]; // 14
} ST0D_GRID6;

// From r3_st17 (ST17_TALK_FUNC).
// Talk routines: the work slot, the scene's script position and the slot's face.
typedef void (*ST0D_TALK_FUNC)(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face);

// The circle a ST0D_ORBITER runs round (+0xCC).
typedef struct
{
    sint16 x_0;         // CC: center
    sint16 y_2;         // CE
    sint16 z_4;         // D0
    sint16 speed_6;     // D2: added to the angle every frame
    sint16 angle_8;     // D4
    uint8 reservedA[2]; // D6
    sint32 radius_C;    // D8
} ST0D_ORBIT;

// A 0x10C-byte slot (Open_SHL_WORK) whose model runs round a circle (st0d_orbit_move).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 reserved01[7];                    // 01
    uint8 routine_0;                        // 08
    uint8 reserved09[3];                    // 09
    sint8 value_C;                          // 0C: nonzero: Model_work_init2 sets it up
    sint8 radius_D;                         // 0D: radius / 10
    sint8 speed_E;                          // 0E
    sint8 reverse_F;                        // 0F: runs the other way round
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x28];                 // 64
    STCOM_MATRIX matrix;                    // 8C
    STCOM_SVECTOR position_AC;              // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[0x14];                 // B8
    ST0D_ORBIT orbit;                       // CC
    uint8 reservedDC[0x30];                 // DC
} ST0D_ORBITER;

// Scene_work's halfword at +4, read on its own by the talk routines (st0d_w5a4_05_05_main).
#define ST0D_SCENE_HALF_4(scene) (*(uint16 *)((uint8 *)(scene) + 4))

// A signed byte of a STAGE_OBJ that STAGE_OBJ leaves reserved (+0x143 and +0x147:
// st0d_w5a4_06_variant_0_main).
#define ST0D_OBJ_SBYTE(wp, offset) (*((sint8 *)(wp) + (offset)))

// The routines of st0d_scene_boat_tbl and st0d_moored_boat_tbl: a 0x10C-byte prop and the bobbing state its caller
// passes through (st0d_moored_boat_main).
typedef void (*ST0D_BOB_FUNC)(STAGE_PROP *wp, uint16 *bob);

// A flame of ST0D_FLAMES: bit 0 of flags_0 lit, frame_1 its animation frame.
typedef struct
{
    uint8 flags_0; // 0
    sint8 frame_1; // 1
} ST0D_FLAME;

// A boat's wake (effect kind 0x15, st0d_wake_move): up to six waves (flame_28) that follow the boat
// whose slot id is in value_C.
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
    sint8 value_C;          // 0C: the followed slot's id
    sint8 timer_D;          // 0D
    sint8 frame_E;          // 0E
    sint8 count_F;          // 0F: twice the flames to light
    uint8 reserved10[0xC];  // 10
    sint16 x_1C;            // 1C
    sint16 y_1E;            // 1E
    sint16 z_20;            // 20
    uint8 reserved22[6];    // 22
    ST0D_FLAME flame_28[6]; // 28: four or six
    uint8 reserved34[0x14]; // 34
} ST0D_FLAMES;

// From r3_st0a (ST0A_GRID_OBJ).
// A work slot (Open_EM_WORK) that carries a ST0D_GRID6 at +0x88 (st0d_smoke_open, st0d_smoke_open_variant).
typedef struct
{
    uint8 flags_0;       // 00
    uint8 work_id_1;     // 01
    uint8 kind_2;        // 02
    uint8 variant_3;     // 03
    uint8 value_4;       // 04
    uint8 reserved05;    // 05
    uint8 flags_6;       // 06
    uint8 reserved07[5]; // 07
    union
    {
        sint32 word;
        uint8 flags;         // bit 0: set by the ferry (st0d_ferry_main)
    } u_C;                   // 0C
    sint32 value_10;         // 10
    uint8 reserved14[0x74];  // 14
    ST0D_GRID6 grid;         // 88
    uint8 reserved39C[0x24]; // 39C
} ST0D_GRID_OBJ;

// From r3_st0a (ST0A_CELL_FUNC).
// From r3_st17 (ST17_CELL_FUNC).
typedef void (*ST0D_CELL_FUNC)(ST0D_CELL *cell, sint32 value);

// From r3_st0a (ST0A_GRID6_FUNC).
// From r3_st17 (ST17_GRID6_FUNC).
typedef void (*ST0D_GRID6_FUNC)(ST0D_GRID6 *grid, ST0D_CELL *cell);

// A boat's wake (st0d_wake_init) seen with its waves as sixteen byte pairs at +0x28 (cleared
// together).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    uint8 reserved0C[3];    // 0C
    uint8 value_F;          // 0F
    uint8 reserved10[0x18]; // 10
    uint8 pair_28[16][2];   // 28
} ST0D_PAIRS;

typedef void (*ST0D_10C_FUNC)(STAGE_10C *wp, sint32 *part);
// From r3_st04 (ST04_ACTOR_CTL).
// A 0x20-byte control block of ST0D_ACTOR (at +0x348 and +0x368).
typedef struct
{
    uint16 flags_0;         // 00
    uint16 value_2;         // 02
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
} ST0D_ACTOR_CTL;

// From r3_st04 (ST04_ACTOR).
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
    uint8 reserved4C[8];                    // 4C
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
    sint32 color_B4;                        // B4
    uint8 reservedB8[0xC];                  // B8
    STCOM_SVECTOR view_pos_C4;              // C4
    uint8 reservedCC[0x8C];                 // CC
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST0D_ACTOR_CTL ctl;                     // 348
    ST0D_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST0D_ACTOR;

typedef void (*ST0D_ACTOR_FUNC)(ST0D_ACTOR *wp);
// The room-entry request Room_entry (Room_entry_mode..Room_entry_fade_out are reached through
// their own symbols).
typedef struct
{
    uint8 reserved00[8]; // 00
    sint16 dest_x;       // 08
    sint16 dest_y;       // 0A
    sint16 dest_z;       // 0C
    uint8 reserved0E[4]; // 0E
    sint16 rot;          // 12
    sint8 mode;          // 14
    uint8 flags15;       // 15
    uint8 stage;         // 16
    uint8 room;          // 17
} ST0D_ENTRY;

// The bobbing motion of a ST0D_BOBBER (+0x348): moves forward and turns every frame, and
// rides a sine wave in y (st0d_em1d_01_bob_move).
typedef struct
{
    sint16 speed_0;  // 0
    sint16 height_2; // 2: wave height
    sint16 period_4; // 4: frames per wave
    sint16 turn_6;   // 6
    sint16 phase_8;  // 8
    sint16 base_A;   // A: y at the wave's middle
} ST0D_BOB;

// A 0x3C0-byte work slot that bobs along (st0d_em1d_01_move).
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 reserved01[7];                    // 01
    uint8 routine_0;                        // 08
    uint8 reserved09[3];                    // 09
    sint8 speed_C;                          // 0C
    sint8 height_D;                         // 0D
    sint8 period_E;                         // 0E
    uint8 turn_F;                           // 0F
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x14];                 // 64
    sint32 box_78;                          // 78
    uint8 reserved7C[0xDC];                 // 7C
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x1E8];               // 160
    ST0D_BOB bob;                           // 348
    uint8 reserved354[0x6C];                // 354
} ST0D_BOBBER;

// A 0x5A4-byte work slot moved with the second controller's buttons (st0d_em55_main): a debug
// marker.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 reserved01[7];                    // 01
    uint8 routine_0;                        // 08
    uint8 reserved09[0xB];                  // 09
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    sint32 vel_xy_44;                       // 44
    sint32 vel_z_48;                        // 48
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR_W rotation;               // 54
    uint8 reserved5C[8];                    // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[8];                    // 68
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 reserved78[0xE0];                 // 78
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x1F0];               // 160
    sint32 value_350;                       // 350
    uint8 reserved354[0xC];                 // 354
    uint8 anim_360;                         // 360
    uint8 reserved361[0x243];               // 361
} ST0D_MARKER;

// A step of a ST0D_FERRY's path (0xC bytes, st0d_ferry_path1, st0d_ferry_path0, st0d_ferry_steps).
typedef struct
{
    sint16 flag_0;   // 0: nonzero: jump to (x_2, z_4) first, carrying the player
    sint16 x_2;      // 2: speeds to reach, forward and sideways
    sint16 z_4;      // 4
    sint16 rot_6;    // 6: heading to reach
    sint16 frames_8; // 8
    sint16 next_A;   // A: -1 stay, 0x80 | n go to st0d_ferry_steps[n], else go on
} ST0D_PATH_STEP;

// A ST0D_FERRY's path state (+0xCC).
typedef struct
{
    uint8 reserved00[4];     // 00
    sint16 timer_4;          // 04: frames left in the step
    sint16 x_6;              // 06: the step's goal
    sint16 z_8;              // 08
    sint16 rot_A;            // 0A
    sint16 next_C;           // 0C
    uint8 reserved0E[2];     // 0E
    sint32 x_10;             // 10: 16.16 values and their steps
    sint32 z_14;             // 14
    sint32 dx_18;            // 18
    sint32 dz_1C;            // 1C
    sint32 rot_20;           // 20
    sint32 drot_24;          // 24
    ST0D_GRID_OBJ *grid_28;  // 28
    ST0D_PATH_STEP *step_2C; // 2C
    STCOM_SVECTOR box_30;    // 30: hit boxes
    STCOM_SVECTOR box_38;    // 38
} ST0D_PATH;

// A boat, a 0x10C-byte slot (Open_SHL_WORK) that follows a path on the water carrying the player
// (st0d_ferry_move), with a wake (st0d_wake_move).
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
    uint8 reserved0C[4];                    // 0C
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x28];                 // 64
    STAGE_MATRIX matrix_8C;                 // 8C
    STCOM_SVECTOR position_AC;              // AC
    sint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    sint32 hit_BC;                          // BC
    sint32 value_C0;                        // C0
    sint32 hit_C4;                          // C4
    sint32 value_C8;                        // C8
    ST0D_PATH path;                         // CC
} ST0D_FERRY;

typedef void (*ST0D_FERRY_FUNC)(ST0D_FERRY *wp, ST0D_PATH *path);

// Where a sign or villager sends the player afterwards (st0d_sign_dest_tbl,
// st0d_villager_dest_tbl): a room-entry request.
typedef struct
{
    sint16 x_0;    // 0
    sint16 y_2;    // 2
    sint16 z_4;    // 4
    sint16 rot_6;  // 6
    sint8 mode_8;  // 8
    uint8 stage_9; // 9
    uint8 room_A;  // A
} ST0D_ENTRY_DEST;

// What a ST0D_VILLAGER says and does (+0x348), from tables by its value_D.
typedef struct
{
    sint32 msg_0;             // 00: message (0x7FFFFFFF: none)
    sint32 flag_on_4;         // 04: scene flag set afterwards
    sint32 sce_flag_8;        // 08: scene flag tested
    sint32 first_C;           // 0C: 1 until the flag test fails
    ST0D_ENTRY_DEST *dest_10; // 10: room to go to afterwards (0x7FFFFFFF: none)
} ST0D_TALK;

// A 0x3C0-byte villager who turns to the player and talks (st0d_villager_move).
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
    sint8 value_C;                          // 0C: nonzero: Model_work_init2 sets it up
    sint8 value_D;                          // 0D: talk table index
    sint8 value_E;                          // 0E
    sint8 value_F;                          // 0F
    uint8 *data_10;                         // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0x30];                 // 7C
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST0D_TALK talk;                         // 348
    uint8 reserved35C[0x64];                // 35C
} ST0D_VILLAGER;

// A view of the work slots r3_st0d's remaining routines take, with the fields named by offset
// (generated from their accesses; the objects differ, so a field may mean different things).
typedef struct ST0D_VIEW ST0D_VIEW;

typedef void (*ST0D_VIEW_FUNC)(ST0D_VIEW *wp);
struct ST0D_VIEW
{
    sint8 flags_0;   // 0
    uint8 value_1;   // 1
    uint8 kind_2;    // 2
    uint8 variant_3; // 3
    uint8 value_4;   // 4
    uint8 value_5;   // 5
    uint8 value_6;   // 6
    uint8 value_7;   // 7
    uint8 routine_0; // 8
    uint8 routine_1; // 9
    uint8 routine_2; // A
    uint8 routine_3; // B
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
    } u_48;                      // 48
    uint8 reserved4C[0x8];       // 4C
    STCOM_SVECTOR rotation;      // 54
    STCOM_SVECTOR rotation_prev; // 5C
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_64;                 // 64
    uint8 reserved68[0x6];  // 68
    sint16 life_6E;         // 6E
    sint32 value_70;        // 70
    sint32 air_word_74;     // 74
    sint32 box_78;          // 78
    uint8 reserved7C[0x28]; // 7C
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_A4;                  // A4
    uint8 reservedA8[0x4];   // A8
    STCOM_SVECTOR vec_AC;    // AC
    sint32 value_B4;         // B4
    uint8 reservedB8[0x4];   // B8
    sint32 value_BC;         // BC
    sint32 value_C0;         // C0
    sint32 value_C4;         // C4
    sint32 value_C8;         // C8
    uint16 value_CC;         // CC
    sint16 value_CE;         // CE
    uint16 value_D0;         // D0
    uint16 value_D2;         // D2
    sint16 value_D4;         // D4
    uint8 reservedD6[0x2];   // D6
    sint32 value_D8;         // D8
    uint8 reservedDC[0x67];  // DC
    uint8 value_143;         // 143
    uint8 reserved144[0x3];  // 144
    uint8 value_147;         // 147
    uint8 reserved148[0x10]; // 148
    sint32 value_158;        // 158
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_15C;                  // 15C
    uint8 reserved160[0x20];  // 160
    sint16 value_180;         // 180
    sint16 value_182;         // 182
    sint16 value_184;         // 184
    uint8 reserved186[0x90];  // 186
    sint16 value_216;         // 216
    uint8 reserved218[0x6];   // 218
    sint16 value_21E;         // 21E
    uint8 reserved220[0x130]; // 220
    sint32 value_350;         // 350
    uint8 reserved354[0xC];   // 354
    uint8 value_360;          // 360
    uint8 reserved361[0x181]; // 361
    sint16 value_4E2;         // 4E2
    uint8 reserved4E4[0xC0];  // 4E4
};

extern STAGE_SLOT_FUNC *st0d_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st0d_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st0d_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st0d_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st0d_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st0d_w50_kind_tbl[];
extern uint8 st0d_exit_lock_ids[];
extern uint8 st0d_exit_lock_tbl[][8];
extern STAGE_ROOM2_FUNC *st0d_room_script_tbl[];
extern STAGE_ROOM2_FUNC st0d_event_20_tbl[];
extern STAGE_ROOM2_FUNC st0d_event_22_tbl[];
extern sint8 *st0d_face_eyes_tbl_283c[]; // eye scripts (st0d_face_eyes_set_283c)
extern sint8 *st0d_face_mouth_tbl_2864[]; // mouth scripts (st0d_face_mouth_set_2864)
extern sint8 *st0d_face_eyes_tbl_3690[]; // eye scripts (st0d_face_eyes_set_3690)
extern sint8 *st0d_face_mouth_tbl_36b8[]; // mouth scripts (st0d_face_mouth_set_36b8)
extern sint8 *st0d_face_eyes_tbl_3c90[]; // eye scripts (st0d_face_eyes_set_3c90)
extern STAGE_PART_FUNC st0d_smoke_variant_tbl[];
extern uint8 st0d_smoke_u_tbl[];
extern STAGE_OBJ_FUNC st0d_em55_tbl[];
extern STAGE_OBJ_FUNC st0d_wake_stern_tbl[];
extern STAGE_OBJ_FUNC st0d_wake_bow_tbl[];
extern STAGE_OBJ_FUNC st0d_wake_spray_tbl[];
extern ST0D_TALK_FUNC st0d_w5a4_05_05_tbl[];
extern ST0D_GRID6_FUNC st0d_smoke_puff_tbl[];
extern ST0D_CELL_FUNC st0d_smoke_draw_tbl[];
extern uint8 st0d_room1_list_6;
extern uint8 st0d_room1_script_8_list;
extern uint8 st0d_room1_script_9_list;
extern uint8 st0d_room1_script_10_list;
extern uint8 st0d_room0_list_2;
extern uint8 st0d_room0_list_6;
extern uint8 st0d_room0_script_8_list;
extern uint8 st0d_room0_script_10_list;
extern uint8 st0d_room0_script_9_list;
extern uint8 st0d_room1_list_2;
extern uint8 st0d_room1_script_5_list;
extern ST0D_10C_FUNC st0d_float_variant_tbl[];
extern ST0D_TALK_FUNC st0d_w5a4_06_variant_0_tbl[];
extern STAGE_OBJ_FUNC st0d_wake_variant_tbl[];
extern uint8 st0d_event_20_slots_2[];
extern uint8 st0d_event_22_slots_1[];
extern uint8 st0d_room0_script_5_list[];
extern sint16 Sin_tbl[];
// Player_work declared as a work slot (not a cast view): GCC relates its field addresses through one
// base register (st0d_ferry_main).
extern STAGE_OBJ Player_work_obj __asm__("Player_work");
extern uint8 st0d_event_20_slots_1[];
extern uint8 st0d_event_20_slots_3[];
extern ST0D_ENTRY Room_entry;
extern uint8 st0d_room0_script_4_list[];
extern uint8 st0d_sign_box[];
extern uint8 D_80100004[];
extern const STCOM_FIXED_VECTOR st0d_unit_scale; // a model scale
extern const STCOM_FIXED_VECTOR st0d_orbit_unit_scale; // st0d_orbit_move's scale
extern void *st0d_room_layer_tbl[];
extern void *st0d_room_spawn_tbl[];
extern void *st0d_room_exit_tbl[];
extern uint8 st0d_room_fog_tbl[][0x28];
extern uint8 st0d_room_shade_tbl[][8];
extern sint32 st0d_room_shade_idx[];
extern uint8 st0d_event_20_slots_0[];
extern uint8 st0d_event_20_camera_0[];
extern STAGE_ROOM2_FUNC st0d_event_20_script_0[];
extern uint8 st0d_event_20_camera_1[];
extern STAGE_ROOM2_FUNC st0d_event_20_script_1[];
extern uint8 st0d_event_22_slots_0[];
extern uint8 st0d_event_22_slots_2[];
extern STAGE_SCRIPT_ENTRY st0d_event_22_slots_3[];
extern STAGE_SCRIPT_ENTRY st0d_event_22_slots_4[];
extern uint8 st0d_event_22_camera_0[];
extern STAGE_ROOM2_FUNC st0d_event_22_script_0[];
extern uint8 st0d_event_22_camera_1[];
extern STAGE_ROOM2_FUNC st0d_event_22_script_1[];
extern uint8 st0d_event_22_camera_2[];
extern uint8 st0d_event_22_camera_3[];
extern STAGE_ROOM2_FUNC st0d_event_22_script_2[];
extern ST0D_TALK_FUNC st0d_w5a4_06_variant_tbl[];
extern ST0D_PATH_STEP st0d_ferry_steps[];
extern ST0D_PATH_STEP st0d_ferry_path1[];
extern ST0D_PATH_STEP st0d_ferry_path0[];
extern STCOM_SVECTOR st0d_ferry_switch_pos;
extern uint16 st0d_ferry_steps_frames;
extern ST0D_BOB_FUNC st0d_scene_boat_tbl[];
extern ST0D_FERRY_FUNC st0d_ferry_tbl[];
extern ST0D_BOB_FUNC st0d_sign_tbl[];
extern ST0D_BOB_FUNC st0d_moored_boat_tbl[];
extern sint32 st0d_sign_msg_tbl[];            // messages (0x7FFFFFFF: none)
extern sint32 st0d_sign_flag_on_tbl[];        // scene flags to set
extern ST0D_ENTRY_DEST *st0d_sign_dest_tbl[]; // (0x7FFFFFFF: none)
extern sint32 st0d_sign_flag_tbl[];           // scene flags to test
extern uint8 st0d_villager_box[];
extern sint32 st0d_villager_msg_tbl[];
extern sint32 st0d_villager_flag_on_tbl[];
extern ST0D_ENTRY_DEST *st0d_villager_dest_tbl[];
extern sint32 st0d_villager_flag_tbl[];
extern uint32 st0d_wake_dist_tbl[]; // flame distances and heights by timer_D (st0d_wake_stern)
extern uint32 st0d_wake_size_tbl[];
extern uint32 st0d_wake_height_tbl[];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern void *D_80164008[];

void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);
void st0d_room_reset(void);
void st0d_event_20_run(STAGE_ROOM *wp);
void st0d_event_22_run(STAGE_ROOM *wp);
void st0d_face_eyes_set_283c(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st0d_face_mouth_set_2864(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st0d_face_eyes_set_3690(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st0d_face_mouth_set_36b8(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st0d_face_eyes_set_3c90(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st0d_em55_move(STAGE_OBJ *wp);
void Close_WORK_50(void *wp);
void st0d_wake_stern_move(STAGE_OBJ *wp);
void st0d_wake_end(STAGE_OBJ *wp);
void st0d_wake_bow_move(STAGE_OBJ *wp);
void st0d_wake_spray_move(STAGE_OBJ *wp);
void st0d_w5a4_05_05_move(STAGE_OBJ *wp);
void st0d_smoke_puff_update(ST0D_GRID6 *grid, uint8 row, uint8 col);
void st0d_event_20_script_1_step_5(STAGE_ROOM *wp);
void st0d_event_20_script_1_step_9(STAGE_ROOM *wp);
void st0d_room4_script_4(void);
void st0d_event_20_script_1_step_6(STAGE_ROOM *wp);
void st0d_event_20_script_1_step_10(STAGE_ROOM *wp);
void st0d_room1_script_6(STAGE_ROOM *wp);
void st0d_room1_script_7(STAGE_ROOM *wp);
void st0d_room1_script_8(STAGE_ROOM *wp);
void st0d_room1_script_9(STAGE_ROOM *wp);
void st0d_room1_script_10(STAGE_ROOM *wp);
void st0d_event_20_script_1_step_11(STAGE_ROOM *wp);
void st0d_room0_script_2(STAGE_ROOM_WORK *wp);
void st0d_room0_script_6(STAGE_ROOM_WORK *wp);
void st0d_room0_script_3(STAGE_ROOM_WORK *wp);
void st0d_room0_script_7(STAGE_ROOM_WORK *wp);
void st0d_room0_script_8(STAGE_ROOM_WORK *wp);
void st0d_room0_script_10(STAGE_ROOM_WORK *wp);
void st0d_room0_script_9(STAGE_ROOM_WORK *wp);
void st0d_entry_set_0d54(uint8 arg0, uint8 arg1);
void st0d_entry_set(uint8 arg0);
void st0d_room1_script_2(STAGE_ROOM *wp);
void st0d_room1_script_3(STAGE_ROOM *wp);
void st0d_room1_script_4(STAGE_ROOM *wp);
void st0d_room1_script_5(STAGE_ROOM *wp);
void st0d_event_20_script_1_step_1(STAGE_ROOM *wp);
void st0d_event_20_script_1_step_8(STAGE_ROOM *wp);
STAGE_OBJ *Obj_id_work(sint32 id);
void st0d_room0_state_set(sint32 arg);
void Sce_slot_open_list(uint8 *script);
void st0d_entry_mode_set(sint32 mode, uint8 arg);
void st0d_sign_init(ST0D_ACTOR *wp, uint16 *bob);
void st0d_em1d_01_bob_init(ST0D_BOBBER *wp, ST0D_BOB *bob);
void st0d_em1d_01_bob_move(ST0D_BOBBER *wp, ST0D_BOB *bob);
sint32 Scr_height_check(void *wp);
void st0d_wake_stern_draw(ST0D_FLAMES *wp, sint16 angle, sint8 frame);
void st0d_wake_bow_draw(ST0D_FLAMES *wp, sint32 angle, sint8 frame);
void st0d_wake_spray_draw(ST0D_FLAMES *wp, sint16 angle, sint8 frame);
void st0d_ferry_step_start(ST0D_FERRY *wp, ST0D_PATH *path);
void st0d_ferry_atari_set(ST0D_FERRY *wp, ST0D_PATH *path);
ST0D_GRID_OBJ *st0d_smoke_open(STAGE_OBJ *owner, uint8 rows, STCOM_SVECTOR *origin);
sint32 Calc_distance_xz(sint16 *a, sint16 *b);
void Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);
void Sce_script_timer_clear(void);
void st0d_villager_init(ST0D_VILLAGER *wp, ST0D_TALK *talk);
void st0d_villager_talk(ST0D_VILLAGER *wp, ST0D_TALK *talk);
sint16 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
void st0d_w5a4_0e_run(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face);
void st0d_face_update_3cb8(STAGE_OBJ *wp, STAGE_FACE *face);
void st0d_face_update_288c(STAGE_OBJ *wp, STAGE_FACE *face);
void st0d_face_update_36e0(STAGE_OBJ *wp, STAGE_FACE *face);

sint32 Scr_cell_get(STCOM_SVECTOR *pos);
uint32 Map_obj_model_swap(sint32 idx, uint32 key);

#endif
