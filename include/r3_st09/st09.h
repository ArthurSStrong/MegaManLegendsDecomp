#ifndef ST09_H
#define ST09_H

#include "common.h"
#include "stage_common/stage.h"
#include "stage_common/gte.h"

// From stcom13 (STCOM13_CTL, STCOM13_WORK, STCOM13_FUNC): st09_em13_01_move is its copy.
// The block at +0x348 of the work slot.
// A room area in world units: corner x, z and its width and depth, tested with unsigned
// differences (st09_puncher_patrol). As a struct its loads keep source order.
typedef struct
{
    sint16 x;
    sint16 z;
    sint16 w;
    sint16 d;
} ST09_AREA;

typedef struct
{
    uint16 flags_0;        // 348
    uint16 rand_2;         // 34A: a new random number every frame
    sint16 timer_4;        // 34C
    uint8 reserved06[2];   // 34E
    sint16 power_8;        // 350
    sint16 damage_A;       // 352: damage taken while stunned
    STCOM_SVECTOR pos_C;   // 354: the hit box's center
    uint32 hit_14;         // 35C: damage in the low 24 bits, kind bits above
    uint32 value_18;       // 360
    STCOM_SVECTOR from_1C; // 364: where the hit came from
    uint8 track_24[0x10];  // 36C
    sint16 count_34;       // 37C: drops so far (stcom13_down)
    uint16 timer_36;       // 37E: frames before it may vanish off screen
} ST09_STCOM13_CTL;

// The 0x3C0-byte work slot stcom13 runs on (freed through ROCK_NEO's Close_EM_WORK): an enemy
// that can be stunned and knocked about, dropping effects from its joints.
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02: index into Em_param_tbl
    uint8 variant_3;                        // 03
    uint8 reserved04[2];                    // 04
    uint8 flags_6;                          // 06
    uint8 reserved07;                       // 07
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    uint8 reserved0C[4];                    // 0C
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C: position as 16.16
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    uint8 reserved4C[2];                    // 4C
    sint16 gravity_4E;                      // 4E
    uint8 reserved50[4];                    // 50
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    sint16 turn_66;                         // 66: turn speed (stcom13_flee)
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    void *box_78;                           // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80: distance to the player, squared
    uint8 reserved84[0x20];                 // 84
    uint8 frame_A4;                         // A4
    uint8 reservedA5[7];                    // A5
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0x5C];                 // B4
    uint8 value_110;                        // 110
    uint8 reserved111[0x47];                // 111
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joints_180[0x39];         // 180: joint positions
    ST09_STCOM13_CTL ctl;                   // 348
    uint8 reserved380[0x40];                // 380
} ST09_STCOM13_WORK;

typedef void (*ST09_STCOM13_FUNC)(ST09_STCOM13_WORK *wp);

// From r3_st00 (ST00_PAIR_OBJ).
// A 0x5A4-byte slot holding two other slots at +0x514 and +0x518 (st09_puncher_close).
typedef struct
{
    uint8 reserved000[0x514]; // 000
    void *child_514;          // 514
    void *child_518;          // 518
} ST09_PAIR_OBJ;

// The puncher an arm follows (Obj_id_work of the arm's parent_C): its joints' positions and
// matrices.
typedef struct
{
    uint8 reserved00[0x54];      // 00
    STCOM_SVECTOR rotation;      // 54
    uint8 reserved5C[0x124];     // 5C
    STCOM_SVECTOR joint_180[24]; // 180
    STAGE_MATRIX joint_240[1];   // 240: by joint
} ST09_BOSS;

// The block a puncher arm keeps at +0xBC.
typedef struct
{
    uint16 flags_0; // BC: 1 resets the routine, 2 hittable, 8 registers its hit box,
                                 // 0x10 follows its joint, 0x40 keeps it on the ground
    uint16 random_2;             // BE: rand()
    uint16 timer_4;              // C0
    uint16 count_6;              // C2: frames, for every other one (st09_puncher_arm_punch)
    uint8 power_8;               // C4: hit flags
    uint8 reserved9;             // C5
    sint16 timer_A;              // C6
    STCOM_SVECTOR pos_C;         // C8: its hit box
    uint32 hit_14;               // D0: damage (low 24 bits) and kind bits
    uint8 reserved18[0xC];       // D4
    uint8 track_24[0x10];        // E0 (Search_Player_Reset)
    ST09_BOSS *parent_34;        // F0
    STCOM_FIXED_VECTOR scale_38; // F4
    uint8 reserved48[8];         // 104
} ST09_PART_CTL;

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
    ST09_PART_CTL ctl;                      // BC
} ST09_PART;

typedef void (*ST09_PART_FUNC)(ST09_PART *wp);

// From r3_st03 (STCOM36_OBJ).
// A work slot as stcom36 sees it.
typedef struct ST09_STCOM36_OBJ ST09_STCOM36_OBJ;

// From r3_st03 (STCOM36_OBJ_FUNC).
typedef void (*ST09_STCOM36_OBJ_FUNC)(ST09_STCOM36_OBJ *wp);

// From r3_st03 (STCOM36_OBJ).
struct ST09_STCOM36_OBJ
{
    uint8 flags_0;          // 00
    uint8 index_1;          // 01: pool id and slot
    uint8 kind_2;           // 02: first index into the pool's handler table
    uint8 value_3;          // 03
    uint8 handler_4;        // 04: second index (two-level tables)
    uint8 value_5;          // 05
    uint8 flags_6;          // 06: 0x20 cleared once the room's script has it
    uint8 reserved07;       // 07
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    uint8 reserved0C[8];    // 0C
    STCOM_SVECTOR position; // 14
};

// From r3_st03 (STCOM36_TABLE_3C0).
// The pools' handler tables (scratchpad).
#define ST09_STCOM36_TABLE_3C0 (*(ST09_STCOM36_OBJ_FUNC ***)0x1F800058)

// From r3_st03 (STCOM36_TABLE_10C).
#define ST09_STCOM36_TABLE_10C (*(ST09_STCOM36_OBJ_FUNC **)0x1F800060)

// A view of the work slots r3_st09's remaining routines take, with the fields named by offset
// (generated from their accesses; the objects differ, so a field may mean different things).
typedef struct ST09_VIEW ST09_VIEW;

typedef void (*ST09_VIEW_FUNC)(ST09_VIEW *wp);
struct ST09_VIEW
{
    sint8 flags_0;        // 0
    uint8 value_1;        // 1
    uint8 kind_2;         // 2
    uint8 variant_3;      // 3
    uint8 value_4;        // 4
    uint8 reserved5[0x1]; // 5
    uint8 value_6;        // 6
    uint8 reserved7[0x1]; // 7
    uint8 routine_0;      // 8
    uint8 routine_1;      // 9
    uint8 routine_2;      // A
    uint8 routine_3;      // B
    union
    {
        sint8 b[4];
        uint16 h[2];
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
    uint16 acc_x_4C;             // 4C
    uint16 acc_y_4E;             // 4E
    uint8 reserved50[0x4];       // 50
    STCOM_SVECTOR rotation;      // 54
    STCOM_SVECTOR rotation_prev; // 5C
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_64;                // 64
    uint8 reserved68[0x6]; // 68
    sint16 life_6E;        // 6E
    sint32 value_70;       // 70
    sint32 air_word_74;    // 74
    uint8 *box_78;         // 78
    uint8 reserved7C[0x4]; // 7C
    sint32 dist_80;        // 80
    uint8 reserved84[0x4]; // 84
    sint32 value_88;       // 88
    sint32 value_8C;       // 8C
    sint32 value_90;       // 90
    sint32 value_94;       // 94
    sint32 value_98;       // 98
    sint32 value_9C;       // 9C
    sint32 value_A0;       // A0
    union
    {
        sint8 b[4];
        sint32 w[1];
    } u_A4;                // A4
    sint32 value_A8;       // A8
    uint8 anim_AC;         // AC
    uint8 anim_prev_AD;    // AD
    uint8 reservedAE[0x2]; // AE
    sint16 life_max_B0;    // B0
    sint16 life_prev_B2;   // B2
    sint32 value_B4;       // B4
    uint8 reservedB8[0x4]; // B8
    union
    {
        uint16 h[2];
        sint32 w[1];
    } u_BC; // BC
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_C0; // C0
    union
    {
        uint8 b[4];
        sint32 w[1];
    } u_C4;                // C4
    uint8 reservedC8[0x4]; // C8
    sint16 value_CC;       // CC
    sint16 value_CE;       // CE
    union
    {
        uint16 h[2];
        sint32 w[1];
    } u_D0;                 // D0
    sint16 value_D4;        // D4
    sint16 value_D6;        // D6
    sint16 value_D8;        // D8
    uint16 value_DA;        // DA
    uint8 reservedDC[0x14]; // DC
    sint32 value_F0;        // F0
    sint32 value_F4;        // F4
    union
    {
        uint8 b[4];
        sint8 s[4];
        sint32 w[1];
    } u_F8;                  // F8
    sint32 value_FC;         // FC
    uint8 reserved100[0x7];  // 100
    uint8 value_107;         // 107
    uint8 value_108;         // 108
    uint8 reserved109[0x4F]; // 109
    sint32 value_158;        // 158
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_15C;                  // 15C
    uint8 reserved160[0x20];  // 160
    STCOM_SVECTOR vec_180;    // 180
    STCOM_SVECTOR vec_188;    // 188
    STCOM_SVECTOR vec_190;    // 190
    uint8 reserved198[0x190]; // 198
    STAGE_ACTOR_EXT ext;      // 328
    uint8 reserved3C0[0x120]; // 3C0
    uint16 value_4E0;         // 4E0
    sint16 value_4E2;         // 4E2
    sint16 value_4E4;         // 4E4
    uint16 value_4E6;         // 4E6
    sint16 value_4E8;         // 4E8
    uint8 reserved4EA[0xA];   // 4EA
    sint32 value_4F4;         // 4F4
    uint8 reserved4F8[0x1C];  // 4F8
    sint32 value_514;         // 514
    uint8 reserved518[0x6];   // 518
    sint16 value_51E;         // 51E
    sint32 value_520;         // 520
    uint8 reserved524[0x80];  // 524
};

// A leg of a walking route (st09_puncher_route_charge): the turn while it waits, then the area
// that ends it.
typedef struct
{
    sint16 turn_0;
    uint8 reserved2[2];
    sint16 x_4;
    sint16 z_6;
    sint16 w_8;
    sint16 d_A;
} ST09_ROUTE;

// stcom15's control block as the walking object uses it (st09_puncher_route_charge): its route
// at +0x3E.
typedef struct
{
    uint8 reserved00[0x3E];
    sint16 step_3E;
    ST09_ROUTE *route_40;
} ST09_ROUTE_CTL;

// From r3_st1d (ST1D_VIEW).
typedef struct ST09_VIEW_B ST09_VIEW_B;

typedef void (*ST09_VIEW_B_FUNC)(ST09_VIEW_B *wp);
struct ST09_VIEW_B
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
    sint8 value_C;                          // C
    sint8 value_D;                          // D
    sint8 value_E;                          // E
    sint8 flags_F;                          // F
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
    uint16 value_1B8;         // 1B8
    uint16 value_1BA;         // 1BA
    uint16 value_1BC;         // 1BC
    uint8 reserved1BE[0x1A];  // 1BE
    sint16 value_1D8;         // 1D8
    uint8 reserved1DA[0x2];   // 1DA
    sint8 value_1DC;          // 1DC
    uint8 value_1DD;          // 1DD
    uint8 value_1DE;          // 1DE
    uint8 reserved1DF[0x1];   // 1DF
    uint16 value_1E0;         // 1E0
    uint16 value_1E2;         // 1E2
    uint16 value_1E4;         // 1E4
    uint8 reserved1E6[0x13A]; // 1E6
    sint32 value_320;         // 320
    uint8 reserved324[0x4];   // 324
    STAGE_ACTOR_EXT ext;      // 328
    uint8 reserved3C0[0x38];  // 3C0
    sint32 value_3F8;         // 3F8
    uint8 reserved3FC[0x4];   // 3FC
    union
    {
        sint16 h[2];
        sint32 w[1];
    } u_400;                  // 400
    uint8 reserved404[0x4];   // 404
    sint32 value_408;         // 408
    uint8 reserved40C[0x4];   // 40C
    sint32 value_410;         // 410
    uint8 reserved414[0xC];   // 414
    uint16 value_420;         // 420
    sint16 value_422;         // 422
    uint16 value_424;         // 424
    uint16 value_426;         // 426
    sint16 value_428;         // 428
    sint16 value_42A;         // 42A
    sint16 value_42C;         // 42C
    sint16 value_42E;         // 42E
    sint16 value_430;         // 430
    sint16 value_432;         // 432
    uint16 value_434;         // 434
    uint8 reserved436[0x2];   // 436
    uint8 value_438;          // 438
    uint8 value_439;          // 439
    uint8 value_43A;          // 43A
    uint8 value_43B;          // 43B
    uint8 value_43C;          // 43C
    uint8 reserved43D[0x167]; // 43D
};

// The gunner st09_gunner_base_init spawns: copied into a new 0x3C0 slot
// (st09_gunner_base_spawn_tbl, by the base's value_C).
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
} ST09_SPAWN_REC;

extern STAGE_SLOT_FUNC *st09_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st09_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st09_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st09_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st09_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st09_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st09_room_script_tbl[];
extern STAGE_ROOM2_FUNC st09_event_17_tbl[];
extern STAGE_OBJ_FUNC st09_eve_kind_0_tbl[];
extern STAGE_OBJ_FUNC st09_eve02_tbl[];
extern STAGE_FX_FUNC st09_crate_tbl[];
extern ST09_PART_FUNC st09_puncher_arm_tbl[];
extern ST09_PART_FUNC st09_puncher_arm_action_tbl[];
extern ST09_STCOM13_FUNC st09_em13_01_tbl[]; // routine_0 handlers (st09_em13_01_move)
extern uint32 st09_obj_bits;              // the objects still to be ended, one bit per slot
extern ST09_STCOM36_OBJ *st09_objs[]; // the spawned objects, by slot
extern sint32 st09_room_automap_tbl[];
extern ST09_SPAWN_REC st09_gunner_base_spawn_tbl[];
extern void *st09_room_spawn_tbl[];
// Exit records' stage (3, or 0x1B later on) and room, set by the story.
extern uint8 st09_room0_exit0_stage;
extern uint8 st09_room1_exit0_stage;
extern uint8 st09_room2_exit0_room;
extern void *st09_room_exit_tbl[];
extern uint8 st09_room_fog_tbl[][0x28];
extern uint8 st09_room_shade_tbl[][8];
extern sint32 st09_room_shade_idx[];
extern STAGE_ROOM_FUNC st09_event_17_script[];
extern uint8 st09_event_17_camera[];
extern STAGE_SLOT_FUNC st09_gunner_tbl[];
extern STAGE_SLOT_FUNC st09_gunner_action_tbl[];
extern uint8 st09_gunner_box[];
extern sint16 st09_gunner_fx_ofs_tbl[];
extern uint8 st09_gunner_attack_rate_tbl[];
extern STCOM_SVECTOR st09_gunner_damage_origin;
extern STAGE_SLOT_FUNC st09_em04_tbl[];
extern STAGE_SLOT_FUNC st09_em04_action_tbl[];
extern uint8 st09_em04_box[];
// em04's bob before it sinks (st09_em04_action_0) and after it rises (st09_em04_action_1),
// by timer_4: y scale and height step.
extern sint16 st09_em04_sink_scale_tbl[];
extern sint8 st09_em04_sink_bob_tbl[];
extern sint16 st09_em04_rise_scale_tbl[];
extern sint8 st09_em04_rise_bob_tbl[];
extern uint8 st09_em04_move_weight_tbl[4];
extern ST09_VIEW_B_FUNC st09_gunner_base_tbl[];
extern STAGE_SLOT_FUNC st09_gunner_base_action_tbl[];
extern uint8 st09_gunner_base_box[];
extern sint16 st09_gunner_base_fx_ofs_tbl[];
// Where st09_em13_01_action_2 drops effect 0x83 behind it, by value_2 & 3: records of four
// halfwords, x at 0 and z at 4 (the _z label).
extern sint16 st09_em13_01_fx_ofs_tbl[];
extern sint16 st09_em13_01_fx_ofs_tbl_z[];
extern STAGE_STCOM15_FUNC_348 st09_pouncer_tbl[];
extern uint8 st09_pouncer_box[];
extern uint8 st09_pouncer_move_rate_tbl[4];
extern STAGE_STCOM15_FUNC_4E0 st09_puncher_tbl[];
extern STAGE_STCOM15_FUNC_4E0 st09_puncher_action_tbl[];
extern uint8 st09_puncher_box[];
extern ST09_AREA st09_puncher_route_area;
extern ST09_AREA st09_puncher_walk_area;
extern ST09_ROUTE st09_puncher_route_0[];
extern uint16 st09_puncher_route_0_area_0;
extern uint16 st09_puncher_route_0_area_0_z;
extern uint16 st09_puncher_route_0_area_0_w;
extern uint16 st09_puncher_route_0_area_0_d;
extern uint16 st09_puncher_route_0_area_3;
extern uint16 st09_puncher_route_0_area_3_z;
extern uint16 st09_puncher_route_0_area_3_w;
extern uint16 st09_puncher_route_0_area_3_d;
extern ST09_ROUTE st09_puncher_route_1[];
extern ST09_AREA st09_puncher_room_area;
extern uint8 D_8011E238[];
extern sint16 D_8011E23A;
extern sint16 D_8011E23C;
extern sint16 D_8011E23E;
extern uint8 D_8011E244[];
extern sint16 D_8011E246;
extern sint16 D_8011E248;
extern sint16 D_8011E24A;
// The three dust puffs' offsets (st09_puncher_charge).
extern sint16 st09_puncher_charge_dust_offset_tbl[];
// The three dust puffs' offsets (st09_puncher_route_charge).
extern sint16 st09_puncher_route_charge_dust_offset_tbl[];
extern uint16 D_8011E25C[];
// The three dust puffs' offsets (st09_puncher_slam).
extern sint16 st09_puncher_slam_dust_offset_tbl[];
// The three dust puffs' offsets (st09_puncher_route_slam).
extern sint16 st09_puncher_route_slam_dust_offset_tbl[];
extern STCOM_SVECTOR st09_puncher_arm_box[];
extern STCOM_SVECTOR st09_eve02_pos_tbl[3];
extern uint8 st09_stcom19_blink_color_tbl[];
extern STAGE_SLOT_FUNC st09_stcom19_move_tbl_1e4c0[];
extern STAGE_SLOT_FUNC st09_crate_action_tbl[];
// The crate's Set_Atari arguments by variant_3 >> 4: the hit flags and the hit group (<< 13).
extern sint32 st09_crate_atari_flags_tbl[];
extern sint32 st09_crate_atari_group_tbl[];
extern STCOM_FIXED_VECTOR st09_crate_scale[];
extern sint32 st09_crate_scale_y;
extern sint32 st09_crate_scale_z;
extern STAGE_PANEL_ROOM st09_stcom19_spawn_tbl[];
extern STAGE_PANEL_OFFSET st09_stcom19_spawn_offset_tbl[][2]; // by direction and variant
extern STAGE_SLOT_FUNC st09_stcom19_move_tbl[];
extern STCOM_SVECTOR st09_gunner_save_pos[1];
extern STCOM_FIXED_VECTOR st09_gunner_save_fixed;
extern uint8 st09_em04_wait_frame[];
extern uint8 st09_em04_wait[];
extern STCOM_SVECTOR st09_gunner_base_save_pos[1];
extern STCOM_FIXED_VECTOR st09_gunner_base_save_fixed[1];
extern STCOM_SVECTOR st09_em13_01_fx_pos[];
extern STCOM_FIXED_VECTOR st09_em13_01_fx_fixed[];
extern STCOM_SVECTOR st09_puncher_arm_rot_tmp[];
extern STCOM_FIXED_VECTOR st09_puncher_arm_scale_tmp[];
extern STCOM_SVECTOR st09_puncher_arm_pl_pos;
extern STCOM_FIXED_VECTOR st09_puncher_arm_pl_fixed;
extern STCOM_FIXED_VECTOR st09_shl0b_scale[];
extern sint32 st09_shl0b_scale_y;
extern sint32 st09_shl0b_scale_z;
extern uint16 D_8015C004[];
extern uint8 D_80164004[];
extern uint8 D_80164005[];
extern uint8 D_80164006[];
extern uint8 D_80164007[];
extern void *D_80164008[];

void st09_room0_script_1(void);
void st09_event_17_run(STAGE_ROOM *wp);
void st09_stcom36_script_run(void);
void st09_puncher_arm_close(STAGE_OBJ *wp);
void st09_shl0b_close(STAGE_OBJ *wp);
void st09_eve_kind_0(STAGE_OBJ *wp);
void st09_eve02_move(STAGE_OBJ *wp);
void st09_crate_move(STAGE_FX *wp);
void st09_crate_close(STAGE_OBJ *wp);
void st09_em04_close(STAGE_OBJ *wp);
void st09_em13_01_close(STAGE_OBJ *wp);
void st09_pouncer_close(STAGE_OBJ *wp);
void Close_WORK_5A4(void *wp);
void st09_puncher_arm_move(ST09_PART *wp);
void st09_puncher_arm_init(ST09_PART *wp);
void st09_puncher_arm_main(ST09_PART *wp);
void st09_puncher_arm_fly_off(ST09_PART *wp);
void st09_puncher_arm_drop_off(ST09_PART *wp);
void st09_puncher_arm_stretch(ST09_PART *wp);
void st09_puncher_arm_punch(ST09_PART *wp);
sint32 st09_puncher_arm_damage(ST09_PART *wp);
void Search_Player_Reset(void *track);
void st09_gunner_close(ST09_VIEW *wp);
void st09_gunner_base_spin(ST09_VIEW *wp);
void st09_gunner_base_close(ST09_VIEW *wp);
sint32 st09_gunner_base_damage(ST09_VIEW *wp);
void st09_gunner_base_main(ST09_VIEW *wp);
// Open_WORK_50_index is declared in stage_common/stage.h.
void st09_eve21_move(STAGE_EV *wp);
void st09_gunner_stand(ST09_VIEW *wp);

sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);

// A ROCK_NEO record per object kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;        // 08: times 16
    uint8 limit_9;       // 09
    uint8 power_A;       // 0A
    uint8 reserved0B[4]; // 0B
    uint8 track_F;       // 0F
} ST09_KIND;

extern ST09_KIND **Em_param_tbl;
void *Obj_id_work(sint32 id); // the spawned slot with this id; callers use their own view
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
// The scale vector r3_st09's stcom15 enemies keep in their block's +0x34 (ScaleMatrix).
#define ST09_STCOM15_SCALE(ctl) (*(STCOM_FIXED_VECTOR *)&(ctl)->timer_34)
sint16 Scr_height_check(void *wp);

sint32 st09_gunner_damage(ST09_VIEW *wp);
void Obj_item_drop_n(void *wp, STCOM_SVECTOR *pos, sint32 arg2);

sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);
sint32 st09_gunner_pick_attack(ST09_VIEW *wp);

sint32 Angle_range_check(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range,
                         STCOM_FIXED_VECTOR *target, sint32 target_rot, sint32 target_range);

sint32 Search_Player_Ang(void *track, void *wp, sint32 angle);

// A model part as st09_eve_kind_0_init reads it from a Stage_hed_model_get record: its colors
// at +0x24.
typedef struct
{
    uint8 reserved00[0x24]; // 00
    uint32 *color_24;       // 24: four words of two colors each
} ST09_MODEL_PART;

// The model record Stage_hed_model_get returns (key & 0xFFFFFF).
typedef struct
{
    uint8 reserved00[0x18];      // 00
    ST09_MODEL_PART *part_18[2]; // 18
} ST09_MODEL;

// A map-object record (ROCK_NEO's D_8015C000, 12 bytes).
typedef struct
{
    sint16 x;     // 0
    sint16 y;     // 2
    sint16 z;     // 4
    uint16 flags; // 6
    sint32 *data; // 8
} ST09_MAP_OBJ;

// A literal address: with the field at +2, retail's loads expand as lui at / addu at,reg,at.
#define ST09_MAP_OBJS ((ST09_MAP_OBJ *)0x8015C000)

// A 0x24-byte event slot of r3_st09_170B0.c: the glowing panels (st09_eve_kind_0) and the three
// lifts (st09_eve02_move).
typedef struct
{
    uint8 flags_0;       // 00
    uint8 reserved01[3]; // 01
    uint8 value_4;       // 04
    uint8 delay_5[3];    // 05: per lift
    union
    {
        sint8 state[4];  // 08: per lift: 0 rising, 1 sinking
        uint8 routine_0; // 08
        uint32 word;
    } u_8;
    uint16 cell_C[3];    // 0C: per lift, its map object (Scr_cell_get)
    uint8 reserved12[2]; // 12
    sint16 value_14[3];  // 14
    uint8 reserved1A[2]; // 1A
    uint32 *color_1C[2]; // 1C
} ST09_EVENT;

extern ST09_MODEL_PART *st09_eve_kind_0_part_0;
extern ST09_MODEL_PART *st09_eve_kind_0_part_1;

void st09_eve_kind_0_init(ST09_EVENT *wp);
void st09_eve_kind_0_main(ST09_EVENT *wp);
void st09_eve02_init(ST09_EVENT *wp);
void st09_eve02_main(ST09_EVENT *wp);
void st09_eve02_close(ST09_EVENT *wp);

// What the box keeps in its matrix's translation (as STCOM22_CTL): flags, a random value and
// its hit bits (Set_Atari).
typedef struct
{
    uint16 flags_0;  // 2C: 2 hittable, 4 registers its hit box, 8 resets the color
    uint16 random_2; // 2E: rand(); bit 0 picks Obj_item_drop_n's drop
    uint32 hit_4;    // 30: damage (low 24 bits) and kind bits
    uint32 value_8;  // 34
} ST09_BOX_CTL;

typedef union
{
    STCOM_MATRIX m;
    sint32 words[8];
    struct
    {
        sint16 m[3][3];
        sint16 pad;
        ST09_BOX_CTL ctl; // 2C
    } f;
} ST09_BOX_MATRIX;

// A breakable box (a 0x50-byte slot, st09_crate_move; as stcom22's crate).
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
    ST09_BOX_MATRIX matrix; // 18
    STCOM_SVECTOR pos_38;   // 38: pad holds the scenario flag it sets
    uint32 color_40;        // 40
    sint16 life_44;         // 44
    sint16 sce_flag_46;     // 46
    uint8 reserved48[8];    // 48
} ST09_BOX;

void st09_crate_init(ST09_BOX *wp);
void st09_crate_main(ST09_BOX *wp);
void st09_crate_break(ST09_BOX *wp);
sint32 st09_crate_damage(ST09_BOX *wp);

// An object a room's script spawns (a 0x14-byte record, Sce_slot_open; stcom36's STCOM36_SPAWN).
typedef struct
{
    uint8 index_0; // 00: its slot in Scene_work's object table
    uint8 reserved01[0x13];
} ST09_SPAWN;

extern ST09_SPAWN st09_room0_obj_list[];

void st09_room0_script_0(STAGE_ROOM *wp);
void st09_room0_objs_open(sint8 skip);
void st09_event_17_step_0(STAGE_ROOM_WORK *wp);
void st09_room_reset(void);
void st09_objs_end(void);
void Sce_script_timer_clear(void);
void Message_event_clear(void);
void Sound_se_stop_all(void);

// The block a sliding platform keeps at +0xCC.
typedef struct
{
    uint16 value_0;  // CC
    uint16 random_2; // CE: rand()
    sint16 delay_4;  // D0: frames before it starts (param_C)
    sint16 count_6;  // D2: frames per sweep (param_D)
    sint16 wait_8;   // D4: frames it rests at each end (param_E)
    sint16 speed_A;  // D6: param_F; its sign is the direction
    uint16 angle_C;  // D8: its spin
    sint16 rot_E;    // DA: its starting rotation.y
} ST09_SLIDER_CTL;

// A platform that slides back and forth (a 0x10C-byte slot, st09_shl0b_move).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 index_1;                          // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03: low 7 bits: spin speed
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 param_C;                          // 0C
    sint8 param_D;                          // 0D
    sint8 param_E;                          // 0E
    sint8 param_F;                          // 0F
    sint32 value_10;                        // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    sint32 value_70;                        // 70
    sint32 air_word_74;                     // 74
    uint8 *box_78;                          // 78
    uint8 reserved7C[0x10];                 // 7C
    STAGE_MATRIX matrix_8C;                 // 8C
    STCOM_SVECTOR pos_AC;                   // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    uint32 hit_BC;                          // BC
    uint8 reservedC0[0xC];                  // C0
    ST09_SLIDER_CTL ctl;                    // CC
    uint8 reservedDC[0x30];                 // DC
} ST09_SLIDER;

typedef void (*ST09_SLIDER_FUNC)(ST09_SLIDER *wp);

extern ST09_SLIDER_FUNC st09_shl0b_tbl[];
extern ST09_SLIDER_FUNC st09_shl0b_action_tbl[];

void st09_shl0b_move(ST09_SLIDER *wp);
void st09_shl0b_init(ST09_SLIDER *wp);
void st09_shl0b_main(ST09_SLIDER *wp);
void st09_shl0b_action_0(ST09_SLIDER *wp);

// A talk area in map cells (position >> 9): corner x, z and its width and depth
// (st09_em13_01_action_0).
typedef struct
{
    sint8 x;
    sint8 z;
    uint8 w;
    uint8 d;
} ST09_TALK_AREA;

// The block at +0x348 of ST09_ACTOR (STAGE_ACTOR_CTL with more fields named).
typedef struct
{
    uint16 flags_0;          // 348
    uint16 random_2;         // 34A: low nibble picks the turn (st09_em04_pick_move)
    uint16 timer_4;          // 34C
    uint8 reserved06[2];     // 34E
    sint16 power_8;          // 350
    sint16 timer_A;          // 352
    STCOM_SVECTOR pos_C;     // 354: the hit box
    uint32 hit_14;           // 35C: damage in the low 24 bits, kind bits above
    sint32 value_18;         // 360
    STCOM_SVECTOR target_1C; // 364: the attacker's position (pad bit 0: from the player?)
    uint8 track_24[0x10];    // 36C (Search_Player_Init)
    union
    {
        STCOM_SVECTOR target; // an NPC's walk target (st09_em13_01_init)
        sint16 timer[4];      // [1]: an enemy's frames before it bursts
    } u_34;                   // 37C
    uint8 reserved3C[0x3C];   // 384
} ST09_ACTOR_CTL;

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
    uint8 reserved188[0x1C0];               // 188
    ST09_ACTOR_CTL ctl;                     // 348
} ST09_ACTOR;

typedef void (*ST09_ACTOR_FUNC)(ST09_ACTOR *wp);

void st09_em04_action_8(ST09_ACTOR *wp);
void st09_em04_action_9(ST09_ACTOR *wp);
sint32 st09_em04_pick_move(ST09_ACTOR *wp);
void st09_em04_action_6(ST09_ACTOR *wp);
void st09_em04_action_4(ST09_ACTOR *wp);
void st09_em13_01_init(ST09_ACTOR *wp);
void st09_em13_01_main(ST09_ACTOR *wp);
void st09_pouncer_main(ST09_ACTOR *wp);
sint32 Search_Player(void *track, void *wp);
sint32 st09_pouncer_damage(ST09_ACTOR *wp);
extern ST09_ACTOR_FUNC st09_pouncer_action_tbl[];
extern ST09_ACTOR_FUNC st09_em13_01_action_tbl[];
extern uint8 st09_em13_01_box2[];
extern uint8 st09_em13_01_box[];
void st09_em13_01_action_1(ST09_ACTOR *wp);
sint32 st09_pouncer_pick_move(ST09_ACTOR *wp);

void st09_puncher_turn_around(STAGE_OBJ *wp);

void st09_puncher_recoil(STAGE_OBJ *wp);

sint32 st09_puncher_damage(STAGE_STCOM15_WORK_4E0 *wp);
sint32 Player_atari_off(void);

// A ROCK_NEO record per kind and variant (Work_5A4_param_tbl): 16 bytes each.
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;  // life / 32
    uint8 limit_9; // damage that stuns it (times 4)
    uint8 reserved0A[5];
    uint8 track_F; // Search_Player_Init's second argument
} ST09_KIND_REC;

extern ST09_KIND_REC **Work_5A4_param_tbl;

// stcom15's control block as the puncher uses it (st09_puncher_damage): its two arms at +0x34.
typedef struct
{
    uint8 reserved00[0x34];
    STAGE_OBJ *part_34;
    STAGE_OBJ *part_38;
} ST09_PAIR_CTL;

void Gauge_close(void *wp);

void Swing_Camera2(sint32 a0, sint32 a1, sint32 a2, STCOM_SVECTOR *pos);

// The patrol data at st09_puncher_route_0 (st09_puncher_lurk): two routes, then the areas
// that start them.
typedef struct
{
    ST09_ROUTE route_0[4];  // 00: st09_puncher_route_0
    ST09_ROUTE route_30[4]; // 30: st09_puncher_route_1
    uint8 reserved60[0x10]; // 60
    sint16 area_70[4];      // 70: D_8011E238 (x, z, w, d)
    uint8 reserved78[4];    // 78
    sint16 area_7C[4];      // 7C: D_8011E244
} ST09_PATROL;

#define ST09_PATROL_DATA (*(ST09_PATROL *)st09_puncher_route_0)

// ROCK_NEO's sprite list (Billboard_alloc fills it the same way).
extern uint32 Billboard_count;
extern uint32 *Billboard_queue[];
#define ST09_PACKET_PTR ((uint32 **)0x1F800070)

// A slot's part records from +0x100 (hide_3 -1 hides a part).
#define ST09_OBJ_PART(wp) ((STAGE_PART_S *)((uint8 *)(wp) + 0x100))

extern ST09_TALK_AREA st09_em13_01_area;
extern STAGE_ACTOR Em_work_tbl[]; // ROCK_NEO's 0x3C0-byte slots
extern uint32 Em_work_used;       // ROCK_NEO: allocation mask of the 0x3C0 slots

void st09_em13_01_action_0(ST09_ACTOR *wp);

// A 0x3C0-byte slot seen through its part flags from +0xF8; value_3 is -1 while the part is
// hidden (st09_puncher_die; r3_st00's ST00_PARTS_VIEW).
typedef struct
{
    uint8 reserved00[0xF8];     // 00
    STAGE_PART_S part_F8[0x18]; // F8
} ST09_PARTS_VIEW;

#define ST09_PART_FLAGS_F8(wp) (((ST09_PARTS_VIEW *)(wp))->part_F8)

#endif
