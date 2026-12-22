#ifndef STCOM05_H
#define STCOM05_H

#include "common.h"
#include "stage_common/rock_neo.h"

// The first bytes of another work slot (stcom05_guard_check reads its kind).
typedef struct
{
    uint8 flags_0;
    uint8 reserved01;
    uint8 kind_2;
} STCOM05_HEAD;

// The block at +0xCC of the work slot.
typedef struct
{
    STCOM05_HEAD *link[4]; // CC
    sint32 dist_10;        // DC
    sint32 dist_14;        // E0
    sint16 rot_goal_18;    // E4: heading to the next waypoint
    sint16 rot_diff_1A;    // E6: |rotation.y - rot_goal_18|, folded to 0..0x800
    sint16 rot_half_1C;    // E8: rot_diff_1A / 2
    sint16 speed_1E;       // EA
    uint8 index_20;        // EC: current waypoint in stcom05_waypoint_tbl
    sint8 timer_21;        // ED
    uint8 flags_22;        // EE: one bit per link still not kind 0x33
    uint8 stop_sound_23;   // EF
    uint8 warned_24;       // F0: 1 once it has said the player is low on life
    uint8 hint_shown_25;   // F1: 1 while the hint for a blow from behind is out
    uint8 hint_no_26;      // F2
} STCOM05_CTL;

// The 0x10C-byte work slot stcom05 runs on (freed through ROCK_NEO's Close_SHL_WORK).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 reserved01[2];                    // 01
    uint8 index_3;                          // 03: stcom05_type_tbl handler
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 reserved0B;                       // 0B
    sint8 param_C;                          // 0C
    sint8 param_D;                          // 0D
    uint8 reserved0E[2];                    // 0E
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    sint16 accel_4C;                        // 4C
    uint8 reserved4E[6];                    // 4E
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint32 value_64;                        // 64
    uint8 reserved68[6];                    // 68
    sint16 value_6E;                        // 6E
    uint32 value_70;                        // 70
    uint32 value_74;                        // 74
    void *box_78;                           // 78
    uint8 reserved7C[0x10];                 // 7C
    STCOM_MATRIX matrix;                    // 8C
    STCOM_SVECTOR pos_saved;                // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[0x14];                 // B8
    STCOM05_CTL ctl;                        // CC
    uint8 reservedF3[0x19];                 // F3
} STCOM05_WORK;

typedef void (*STCOM05_FUNC)(STCOM05_WORK *wp);

extern STCOM05_FUNC stcom05_type_tbl[];      // handlers by index_3 (stcom05_move)
extern STCOM05_FUNC stcom05_walker_tbl[];    // routine_0 handlers (stcom05_walker)
extern STCOM05_FUNC stcom05_route_tbl[];     // routine_1 handlers (stcom05_walker_main)
extern STCOM05_FUNC stcom05_talker_tbl[];    // routine_0 handlers (stcom05_talker), 4 entries
extern STCOM_SVECTOR stcom05_waypoint_tbl[]; // waypoints (index_20 - 1 is the one behind)
extern STCOM_SVECTOR stcom05_D_0044[];       // the same waypoints, one ahead
extern uint8 stcom05_hint_tbl[];             // message numbers by ctl.value_26
extern uint8 stcom05_box2[];                 // box_78
extern uint8 stcom05_box[];                  // data_10

void stcom05_walker_main(STCOM05_WORK *wp);
void stcom05_crash_check(STCOM05_WORK *wp);
void stcom05_guard_check(STCOM05_WORK *wp);
void stcom05_route_stop(STCOM05_WORK *wp);
void stcom05_route_start(STCOM05_WORK *wp);

#endif // STCOM05_H
