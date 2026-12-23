#ifndef ST07_H
#define ST07_H

#include "common.h"
#include "stage_common/stage.h"

extern void *st07_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st07_room_spawn_tbl[];       // spawn list by room
extern void *st07_room_exit_tbl[];       // exit list by room
extern uint8 st07_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st07_room_shade_tbl[][8];    // by st07_room_shade_idx[room]
extern sint32 st07_room_shade_idx[];
void st07_room_reset(void);
extern STAGE_SLOT_FUNC *st07_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st07_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st07_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st07_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st07_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st07_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st07_room_script_tbl[];
extern STAGE_OBJ_FUNC st07_em00_16_tbl[];
extern STAGE_OBJ_FUNC st07_em0b_16_tbl[];
extern STAGE_OBJ_FUNC st07_em2b_16_tbl[];
extern STAGE_MOUTH *st07_w5a4_09_16_eyes[];
// The lip-sync script pointers also read and written as scalars (the same symbols): retail
// reaches them by lui/%lo there, and through their address only for the jump back (+=).
#ifdef PORT
#define st07_w5a4_09_16_eyes_S (st07_w5a4_09_16_eyes[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *st07_w5a4_09_16_eyes_S __asm__("st07_w5a4_09_16_eyes");
#endif
extern sint16 st07_w5a4_09_16_eyes_timer[];
extern STAGE_MOUTH *st07_w5a4_09_16_mouth[];
#ifdef PORT
#define st07_w5a4_09_16_mouth_S (st07_w5a4_09_16_mouth[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *st07_w5a4_09_16_mouth_S __asm__("st07_w5a4_09_16_mouth");
#endif
extern sint16 st07_w5a4_09_16_mouth_timer[];
extern STAGE_OBJ_FUNC st07_w5a4_09_16_tbl[];
extern STAGE_MOUTH *st07_w5a4_0b_16_eyes[];
#ifdef PORT
#define st07_w5a4_0b_16_eyes_S (st07_w5a4_0b_16_eyes[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *st07_w5a4_0b_16_eyes_S __asm__("st07_w5a4_0b_16_eyes");
#endif
extern sint16 st07_w5a4_0b_16_eyes_timer[];
extern STAGE_MOUTH *st07_w5a4_0b_16_mouth[];
#ifdef PORT
#define st07_w5a4_0b_16_mouth_S (st07_w5a4_0b_16_mouth[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *st07_w5a4_0b_16_mouth_S __asm__("st07_w5a4_0b_16_mouth");
#endif
extern sint16 st07_w5a4_0b_16_mouth_timer[];
extern STAGE_OBJ_FUNC st07_w5a4_0b_16_tbl[];

// The floater (WORK_50 kind 0x14, st07_floater_move); child_48 of st07_event_16_script_step_6.
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[7];   // 01
    uint8 routine_0;       // 08
    uint8 routine_1;       // 09
    uint8 routine_2;       // 0A
    uint8 routine_3;       // 0B
    sint16 timer_C;        // 0C
    sint16 angle_E;        // 0E
    sint16 value_10;       // 10
    uint8 reserved12[6];   // 12
    STAGE_MATRIX_W matrix; // 18
    STCOM_SVECTOR pos_38;  // 38
    uint32 color_40;       // 40
    sint16 rot_z_44;       // 44
    sint16 value_46;       // 46
} ST07_MOVER;

typedef void (*ST07_MOVER_FUNC)(ST07_MOVER *wp);
extern ST07_MOVER_FUNC st07_floater_action_tbl[];

// A talking face (at a work slot's +0x4E0).
typedef struct
{
    sint8 *eyes_0;  // 0: shape, then a byte 0x7E (hold) or 0x7F (loop)
    sint8 *mouth_4; // 4
    sint8 shape_8;  // 8
    sint8 prev_9;   // 9
    sint8 index_A;  // A
    sint8 shape_B;  // B
    sint8 prev_C;   // C
    sint8 index_D;  // D
} ST07_FACE;

extern STAGE_ROOM2_FUNC st07_event_0a_tbl[]; // routine_4 handlers (st07_event_0a_run)
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots_3[];
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots_5[];
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots_6[];
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots_4[];
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots_7[];
extern STAGE_SCRIPT_ENTRY st07_event_16_slots[];
extern STAGE_SCRIPT_ENTRY st07_event_24_slots[];
extern uint8 st07_event_16_camera[];
extern uint8 st07_event_24_camera[];
extern STAGE_ROOM2_FUNC st07_event_16_script[];
extern STAGE_ROOM2_FUNC st07_event_24_script[];
extern STAGE_FX Effect_work_tbl[]; // ROCK_NEO's effect slots
extern STAGE_OBJ_FUNC st07_em00_04_action_tbl[];
extern STAGE_OBJ_FUNC st07_em00_16_pose_tbl[];
extern STAGE_OBJ_FUNC st07_em0b_0a_variant_tbl[];
extern STAGE_OBJ_FUNC st07_em0b_16_pose_tbl[];
extern STAGE_OBJ_FUNC st07_em2b_16_pose_tbl[];
extern STAGE_OBJ_FUNC st07_w5a4_09_16_pose_tbl[];
extern STAGE_OBJ_FUNC st07_w5a4_0b_16_pose_tbl[];
extern STAGE_FX_FUNC st07_puff_emitter_tbl[];
extern STAGE_FX_FUNC st07_puff_rise_tbl[];
extern STAGE_FX_FUNC st07_smoke_emitter_tbl[];
extern STAGE_FX_FUNC st07_smoke_puff_tbl[];
extern sint8 *st07_w5a4_0b_0a_eyes_tbl[]; // read by st07_w5a4_0b_0a_face_start
extern sint8 *st07_w5a4_0b_0a_mouth_tbl[];
void st07_event_0a_entry_set(uint8 mode);
void st07_event_16_entry_set(uint8 mode);
void st07_event_24_entry_set(uint8 mode);
void st07_w5a4_0b_0a_face_start(STAGE_OBJ *wp, ST07_FACE *face, sint32 index);
void st07_w5a4_0b_0a_face_update(STAGE_OBJ *wp, ST07_FACE *face);
STAGE_FX *st07_smoke_open(STCOM_SVECTOR *pos);
void Draw_dist_far(void);

extern STAGE_LIP_CUES st07_w5a4_09_16_lip_cues;
extern STAGE_LIP_CUES st07_w5a4_0b_16_lip_cues;
extern STAGE_MOUTH *st07_w5a4_09_16_eyes_tbl[];
extern STAGE_MOUTH *st07_w5a4_09_16_mouth_tbl[];
extern STAGE_MOUTH *st07_w5a4_0b_16_eyes_tbl[];
extern STAGE_MOUTH *st07_w5a4_0b_16_mouth_tbl[];
extern STAGE_MOUTH_CUE st07_w5a4_09_16_eyes_cues[];
extern STAGE_MOUTH_CUE st07_w5a4_09_16_mouth_cues[];
extern STAGE_MOUTH_CUE st07_w5a4_09_16_eyes_cues_6[];
extern STAGE_MOUTH_CUE st07_w5a4_09_16_mouth_cues_6[];
extern STAGE_MOUTH_CUE st07_w5a4_0b_16_eyes_cues[];
extern STAGE_MOUTH_CUE st07_w5a4_0b_16_mouth_cues[];
extern STAGE_MOUTH_CUE st07_w5a4_0b_16_cues_6[];
void st07_w5a4_09_16_lips_eyes_show(STAGE_OBJ *wp);
void st07_w5a4_09_16_lips_mouth_show(STAGE_OBJ *wp);
void st07_w5a4_0b_16_lips_eyes_show(STAGE_OBJ *wp);
void st07_w5a4_0b_16_lips_mouth_show(STAGE_OBJ *wp);

// Routines of this module (parameter types from their bodies and callers).
void st07_event_24_script_step_6(STAGE_ROOM *wp);
void st07_event_24_script_step_7(STAGE_ROOM *wp);
void st07_event_24_script_step_8(STAGE_ROOM *wp);
void st07_event_0a_script_1_step_1(STAGE_ROOM *wp);
void st07_event_0a_run(STAGE_ROOM *wp);
void st07_em0b_0a_move(STAGE_OBJ *wp);
void st07_event_24_script_step_3(STAGE_ROOM *wp);
void st07_event_16_script_step_3(STAGE_ROOM *wp);
void st07_event_16_script_step_5(STAGE_ROOM *wp);
void st07_em00_16_pose_3(STAGE_OBJ *wp);
void st07_room0_script_0(STAGE_ROOM *wp);
void st07_em00_04_action_6(STAGE_OBJ *wp);
void st07_em00_16_pose_2(STAGE_OBJ *wp);
void st07_em0b_16_main(STAGE_OBJ *wp);
void st07_em2b_16_main(STAGE_OBJ *wp);
void st07_room5_script_0(STAGE_ROOM *wp);
void st07_event_24_script_step_4(STAGE_ROOM *wp);
void st07_em00_16_init(STAGE_OBJ *wp);
void st07_em0b_16_init(STAGE_OBJ *wp);
void st07_em2b_16_init(STAGE_OBJ *wp);
void st07_em00_16_main(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_3(STAGE_ROOM *wp);
void st07_w5a4_09_16_main(STAGE_OBJ *wp);
void st07_w5a4_0b_16_main(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_7(STAGE_ROOM *wp);
void st07_em00_04_action_0(STAGE_OBJ *wp);
void st07_em00_04_action_2(STAGE_OBJ *wp);
void st07_em00_04_action_24(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_5(STAGE_ROOM *wp);
void st07_event_16_step_3(STAGE_ROOM *wp);
void st07_event_24_step_3(STAGE_ROOM *wp);
void st07_em00_04_action_5(STAGE_OBJ *wp);
void st07_event_16_script_step_4(STAGE_ROOM *wp);
void st07_em00_04_init(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_6(STAGE_ROOM *wp);
void st07_w5a4_0b_16_init(STAGE_OBJ *wp);
void st07_event_16_script_step_1(STAGE_ROOM *wp);
void st07_event_24_script_step_1(STAGE_ROOM *wp);
void st07_event_24_script_step_5(STAGE_ROOM *wp);
void st07_w5a4_09_16_init(STAGE_OBJ *wp);
void st07_smoke_emitter_main(STAGE_OBJ *wp);
void st07_puff_rise_1(STAGE_FX *wp);
void st07_event_16_script_step_6(STAGE_ROOM *wp);
void st07_em00_04_move(STAGE_OBJ *wp);
void st07_puff_emitter_0(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_2(STAGE_ROOM *wp);
void st07_em00_04_action_1(STAGE_OBJ *wp);
void st07_em00_04_action_4(STAGE_OBJ *wp);
void st07_em00_04_action_10(STAGE_OBJ *wp);
void st07_em0b_0a_run(STAGE_OBJ *wp);
void st07_puff_emitter_1(STAGE_OBJ *wp);
void st07_event_0a_step_2(STAGE_ROOM *wp);
void st07_em28_0a_move(STAGE_OBJ *wp);
void st07_em2b_0a_move(STAGE_OBJ *wp);
void st07_puff_rise_0(STAGE_FX *wp);
void st07_w5a4_09_16_lips_update(STAGE_OBJ *wp);
void st07_w5a4_0b_16_lips_update(STAGE_OBJ *wp);
void st07_event_24_script_step_9(STAGE_ROOM *wp);
void st07_event_16_script_step_0(STAGE_ROOM *wp);
void st07_event_24_script_step_0(STAGE_ROOM *wp);
void st07_event_0a_step_1(STAGE_ROOM *wp);
void st07_w5a4_09_16_lips_cue(STAGE_OBJ *wp);
void st07_w5a4_0b_16_lips_cue(STAGE_OBJ *wp);
void st07_event_0a_script_1_step_4(STAGE_ROOM *wp);
void st07_floater_move(ST07_MOVER *wp);
void st07_event_24_script_step_2(STAGE_ROOM *wp);
void st07_smoke_puff_main(STAGE_FX *wp);
void st07_w5a4_0b_0a_move(STAGE_OBJ *wp);
void st07_event_16_script_step_2(STAGE_ROOM *wp);
void st07_event_0a_step_0(STAGE_ROOM *wp);
void st07_event_24_run(STAGE_ROOM *wp);
void st07_event_16_run(STAGE_ROOM *wp);

extern sint32 st07_event_0a_timer;
// Room models' fields through their own symbols (every access repeats its lui; Map_layer_tbl
// would share one base register).
extern uint8 Map_layer_1_flags;
extern uint8 Map_layer_2_flags;
extern uint8 Map_layer_3_flags;
extern uint8 Map_layer_7_flags;
extern sint16 Map_layer_0_vel_x;
extern sint16 Map_layer_2_vel_x;
extern sint8 Map_layer_4_flags;
extern sint16 Map_layer_4_vel_x;
extern sint8 Map_layer_5_flags;
extern sint16 Map_layer_5_vel_x;
extern sint8 Map_layer_6_flags;
extern sint16 Map_layer_6_vel_x;

// A room model's starting flags and position (st07_event_0a_step_0 copies eight into
// Map_layer_tbl).
typedef struct
{
    uint8 flags_0;       // 0
    uint8 reserved01[3]; // 1
    sint16 value_4;      // 4: to the model's value_20
    sint16 value_6;      // 6: to the model's value_22
} ST07_MODEL_INIT;

extern ST07_MODEL_INIT st07_event_0a_layer_tbl[];
extern STAGE_SCRIPT_ENTRY st07_event_0a_slots;
extern uint8 st07_event_0a_camera_0[];
extern uint8 st07_event_0a_camera_1[];
extern STAGE_ROOM2_FUNC st07_event_0a_script_0[];
extern STAGE_ROOM2_FUNC st07_event_0a_script_1[];
void Sce_script_timer_clear(void);
sint32 Map_obj_state_get(sint32 row, sint32 bit);
#endif // ST07_H
