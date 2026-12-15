#ifndef ST18_H
#define ST18_H

#include "common.h"
#include "stage_common/stage.h"

extern STAGE_SLOT_FUNC *st18_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st18_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st18_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st18_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st18_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st18_w50_kind_tbl[];
extern void *st18_room_layer_tbl[];       // model table by room
extern void *st18_room_spawn_tbl[];       // spawn list by room
extern void *st18_room_exit_tbl[];       // exit list by room
extern uint8 st18_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st18_room_shade_tbl[][8];    // by st18_room_shade_idx[room]
extern sint32 st18_room_shade_idx[];
extern STAGE_ROOM_FUNC *st18_room_script_tbl[];  // room scripts by script set, then room
extern STAGE_EFFECT_FUNC st18_smoke_puff_action_tbl[]; // routine_1 handlers (st18_smoke_puff_main)
extern uint16 D_8010214C[];
extern uint8 *st18_smoke_puff_uv_tbl[];            // (u, v) frames by type_F
extern uint8 st18_smoke_puff_frames_tbl[];             // frame counts by type_F
extern STAGE_EFFECT_FUNC st18_smoke_emitter_tbl[]; // routine_0 (st18_smoke_move, value_C 0)
extern STAGE_EFFECT_FUNC st18_smoke_puff_tbl[]; // routine_0 handlers (st18_smoke_move, value_C 1)
extern uint16 D_8010219E[];
extern uint16 D_801021C8[];
extern STAGE_MOUTH *st18_w5a4_05_eyes_tbl[];
extern STAGE_MOUTH *st18_w5a4_05_mouth_tbl[];
extern STAGE_MOUTH_CUE st18_w5a4_05_eyes_cues[];
extern STAGE_MOUTH_CUE st18_w5a4_05_mouth_cues[];
extern STAGE_FUNC st18_w5a4_05_pose_tbl[]; // routine_1 handlers (st18_w5a4_05_main)
extern STAGE_MOUTH *st18_w5a4_06_eyes_tbl[];
extern STAGE_MOUTH *st18_w5a4_06_mouth_tbl[];
extern STAGE_MOUTH_CUE st18_w5a4_06_eyes_cues[];
extern STAGE_MOUTH_CUE st18_w5a4_06_mouth_cues[];
extern STAGE_FUNC st18_w5a4_06_pose_tbl[]; // routine_1 handlers (st18_w5a4_06_main)
extern STAGE_FUNC st18_em0a_pose_tbl[]; // routine_1 handlers (st18_em0a_main)
extern sint32 st18_eve0b_uv_tbl[][2];
// Lip-sync state: arrays, as GCC keeps their addresses in registers for a read-modify-write.
extern STAGE_MOUTH *st18_w5a4_05_eyes[];
// The lip-sync script pointers also read and written as scalars (the same symbols): retail
// reaches them by lui/%lo there, and through their address only for the jump back (+=).
extern STAGE_MOUTH *st18_w5a4_05_eyes_S __asm__("st18_w5a4_05_eyes");
extern sint16 st18_w5a4_05_eyes_timer[];
extern STAGE_MOUTH *st18_w5a4_05_mouth[];
extern STAGE_MOUTH *st18_w5a4_05_mouth_S __asm__("st18_w5a4_05_mouth");
extern sint16 st18_w5a4_05_mouth_timer[];
extern STAGE_LIP_CUES st18_w5a4_05_lip_cues;
extern STAGE_MOUTH *st18_w5a4_06_eyes[];
extern STAGE_MOUTH *st18_w5a4_06_eyes_S __asm__("st18_w5a4_06_eyes");
extern sint16 st18_w5a4_06_eyes_timer[];
extern STAGE_MOUTH *st18_w5a4_06_mouth[];
extern STAGE_MOUTH *st18_w5a4_06_mouth_S __asm__("st18_w5a4_06_mouth");
extern sint16 st18_w5a4_06_mouth_timer[];
extern STAGE_LIP_CUES st18_w5a4_06_lip_cues;

void st18_room_reset(void);
void st18_smoke_puff_main(STAGE_EFFECT *wp);
STAGE_EFFECT *st18_smoke_open(STCOM_SVECTOR *pos, sint16 value, uint8 variant);
void st18_w5a4_05_lips_part0_show(STAGE_WORK *wp);
void st18_w5a4_05_lips_part1_show(STAGE_WORK *wp);
void st18_w5a4_05_lips_update(STAGE_WORK *wp);
void st18_w5a4_05_lips_cue(STAGE_WORK *wp);
void st18_w5a4_05_init(STAGE_WORK *wp);
void st18_w5a4_05_main(STAGE_WORK *wp);
void st18_w5a4_06_lips_part0_show(STAGE_WORK *wp);
void st18_w5a4_06_lips_part1_show(STAGE_WORK *wp);
void st18_w5a4_06_lips_update(STAGE_WORK *wp);
void st18_w5a4_06_lips_cue(STAGE_WORK *wp);
void st18_w5a4_06_init(STAGE_WORK *wp);
void st18_w5a4_06_main(STAGE_WORK *wp);
void st18_em0a_init(STAGE_WORK *wp);
void st18_em0a_main(STAGE_WORK *wp);

#endif // ST18_H
