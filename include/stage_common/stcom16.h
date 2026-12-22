#ifndef STCOM16_H
#define STCOM16_H

#include "common.h"
#include "stage_common/rock_neo.h"

// The fading color of variant 2 (5 bits a channel, written into scale.v.pad).
typedef struct
{
    sint8 r_0;  // 64
    sint8 g_1;  // 65
    sint8 b_2;  // 66
    sint8 on_3; // 67: set while it is visible (the fade sounds play on the change)
} STCOM16_FADE;

// The ground block at +0xC4 of the work slot.
typedef struct
{
    uint32 hit_0;   // C4: ground hit flags (Scr_collision_check)
    uint16 power_4; // C8: the claws' hit kind bits, from the kind's record (power_B, power_C)
    uint8 flags_6;  // CA
    uint8 count_7;  // CB: frames chasing the player
} STCOM16_GROUND;

// The stun block at +0x1D8.
typedef struct
{
    uint16 damage_0; // 1D8: damage taken lately (drains by one a frame)
    uint16 rand_2;   // 1DA: a new random number every frame
    uint8 hits_4;    // 1DC
    uint8 timer_5;   // 1DD
    uint8 timer_6;   // 1DE
    uint8 reserved7; // 1DF
} STCOM16_STUN;

// The hit block at +0x348 of the work slot (registered through Set_Atari).
typedef struct
{
    STCOM_SVECTOR pos_0;       // 348: the hit box's center
    uint32 hit_8;              // 350: damage in the low 24 bits, kind bits above
    uint8 reserved0C[4];       // 354
    STCOM_SVECTOR target_10;   // 358: where the hit came from
    uint32 hit_18[2];          // 360: the claws' hit results
    uint8 track_20[0x10];      // 368
    STCOM_SVECTOR position_30; // 378: saved position
    sint16 angle_38;           // 380: the rotation.y it turns to
    sint16 turn_3A;            // 382: turn speed toward the player
    uint8 count_3C;            // 384
    sint8 timer_3D;            // 385
    sint8 timer_3E;            // 386
    sint8 timer_3F;            // 387
    uint8 reserved40[0xD];     // 388
    uint8 claw_ofs_4D;         // 395
    uint8 reserved4E[0x2A];    // 396
} STCOM16_CTL;

// The 0x3C0-byte work slot stcom16 runs on (freed through ROCK_NEO's Close_EM_WORK).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02: index into Em_param_tbl
    uint8 variant_3;                        // 03: 2 fades in and out
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    uint8 param_C;                          // 0C
    sint8 param_D;                          // 0D
    sint8 param_E;                          // 0E: turning left (1) or right (0)
    sint8 param_F;                          // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C: position as 16.16
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    STCOM16_FADE fade;                      // 64
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 value_70[3];                      // 70: cleared with power_73 as one word
    sint8 power_73;                         // 73: the hit block's kind bits
    uint8 jump_74;                          // 74: set while it jumps (cleared as a word)
    uint8 reserved75[3];                    // 75
    void *box_78;                           // 78
    uint8 reserved7C[4];                    // 7C
    uint32 dist_80;                         // 80: distance to the player, squared
    uint8 reserved84[0x22];                 // 84
    sint8 step_flag_A6;                     // A6: animation frame
    sint8 step_ctl_A7;                      // A7: -1 when the animation ends
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0x10];                 // B4
    STCOM16_GROUND ground;                  // C4
    uint8 reservedCC[0x8C];                 // CC
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joints_180[0xB];          // 180: joint positions
    STCOM16_STUN stun;                      // 1D8
    uint8 reserved1E0[8];                   // 1E0
    STCOM_MATRIX mats_1E8[0xB];             // 1E8: joint matrices
    STCOM16_CTL ctl;                        // 348
} STCOM16_WORK;

// A ROCK_NEO record per kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8;  // times 16
    uint8 limit_9; // damage that stuns it (stun.damage_0)
    uint8 power_A; // power_73
    uint8 power_B; // ground.power_4
    uint8 power_C; // ground.power_4 while it bites
} STCOM16_KIND;

typedef void (*STCOM16_FUNC)(STCOM16_WORK *wp);

extern uint8 stcom16_box[];               // box_78
extern STCOM16_FUNC stcom16_move_tbl[];   // routine_0 handlers (stcom16_move)
extern STCOM16_FUNC stcom16_state_tbl[];  // routine_1 handlers (stcom16_move_main)
extern STCOM16_FUNC stcom16_patrol_tbl[]; // routine_2 handlers (stcom16_patrol)
extern STCOM16_FUNC stcom16_charge_tbl[]; // routine_2 handlers (stcom16_charge)
extern STCOM16_FUNC stcom16_claw_tbl[];   // routine_2 handlers (stcom16_claw)
extern STCOM16_FUNC stcom16_jump_tbl[];   // routine_2 handlers (stcom16_jump)
extern STCOM16_FUNC stcom16_vanish_tbl[]; // routine_2 handlers (stcom16_vanish)

// ROCK_NEO.EXE.
extern STCOM16_KIND **Em_param_tbl;
void Em_work_color_dim(void *wp);
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
sint32 Search_Player(void *track, void *wp);
sint32 Calc_hit_side(STCOM_SVECTOR *pos, STCOM_SVECTOR *from, sint32 rot, sint32 arg3);
sint32 Angle_ck(STCOM_FIXED_VECTOR *pos, sint32 rot, sint32 range, STCOM_FIXED_VECTOR *target,
                sint32 target_rot, sint32 target_range);
#ifdef __wasm32__
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos);
#else
void Obj_item_drop(void *wp, STCOM_SVECTOR *pos, STCOM_EFFECT *effect);
#endif
// PsyQ libgte.
void ApplyMatrix(STCOM_MATRIX *m, STCOM_SVECTOR *v, STCOM_FIXED_VECTOR *out);

void stcom16_move_main(STCOM16_WORK *wp);
void stcom16_look_turn(STCOM16_WORK *wp);
void stcom16_turn_back(STCOM16_WORK *wp);
void stcom16_chase(STCOM16_WORK *wp);
void stcom16_charge_stop(STCOM16_WORK *wp);
void stcom16_bite(STCOM16_WORK *wp);
void stcom16_ground_check(STCOM16_WORK *wp);

// ROCK_NEO.EXE (see rock_neo.h).
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
sint32 Scr_height_check(void *wp);

#endif // STCOM16_H
