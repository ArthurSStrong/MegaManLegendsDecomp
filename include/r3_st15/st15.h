#ifndef ST15_H
#define ST15_H

#include "common.h"
#include "stage_common/stage.h"

extern STAGE_SLOT_FUNC *st15_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st15_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st15_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st15_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st15_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st15_w50_kind_tbl[];
extern void *st15_room_layer_tbl[];       // model table by room
extern void *st15_room_spawn_tbl[];       // spawn list by room
extern void *st15_room_exit_tbl[];       // exit list by room
extern uint8 st15_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st15_room_shade_tbl[][8];    // by st15_room_shade_idx[room]
extern sint32 st15_room_shade_idx[];
extern STAGE_ROOM_FUNC *st15_room_script_tbl[];
extern STAGE_FUNC st15_w5a4_09_pose_tbl[];
void st15_w5a4_09_lips_cue(STAGE_WORK *wp);
void st15_w5a4_09_init(STAGE_WORK *wp);
void st15_w5a4_09_main(STAGE_WORK *wp);
extern STAGE_FUNC st15_w5a4_0b_pose_tbl[];
void st15_w5a4_0b_lips_cue(STAGE_WORK *wp);
void st15_w5a4_0b_init(STAGE_WORK *wp);
void st15_w5a4_0b_main(STAGE_WORK *wp);
void st15_em00_init(STAGE_WORK *wp);
void st15_em00_main(STAGE_WORK *wp);
void st15_em5f_init(STAGE_WORK *wp);
void st15_em5f_main(STAGE_WORK *wp);
extern uint8 st15_event_camera[];
extern STAGE_SCRIPT_ENTRY st15_event_slot_tbl[];
extern STAGE_ROOM_FUNC st15_event_script[];
extern STAGE_FUNC st15_em00_pose_tbl[];
extern STAGE_FUNC st15_em0a_pose_tbl[];
extern STAGE_FUNC st15_em5f_pose_tbl[];
extern STAGE_FUNC st15_em60_pose_tbl[];

// Lip-sync state.
extern STAGE_MOUTH *D_801084F4[];
// The lip-sync script pointers also read and written as scalars (the same symbols): retail
// reaches them by lui/%lo there, and through their address only for the jump back (+=).
extern STAGE_MOUTH *D_801084F4_S __asm__("D_801084F4");
extern sint16 D_801084F8[];
extern STAGE_MOUTH *D_801084FC[];
extern STAGE_MOUTH *D_801084FC_S __asm__("D_801084FC");
extern sint16 D_80108500[];
extern STAGE_MOUTH *D_8010850C[];
extern STAGE_MOUTH *D_8010850C_S __asm__("D_8010850C");
extern sint16 D_80108510[];
extern STAGE_MOUTH *D_80108514[];
extern STAGE_MOUTH *D_80108514_S __asm__("D_80108514");
extern sint16 D_80108518[];

extern STAGE_MOUTH_CUE D_80102C54[];
extern STAGE_MOUTH_CUE D_80102C8C[];
extern STAGE_LIP_CUES st15_w5a4_09_lip_cues;
extern STAGE_LIP_CUES st15_w5a4_0b_lip_cues;
extern STAGE_MOUTH *D_80102BFC[];
extern STAGE_MOUTH *D_80102C20[];
extern STAGE_MOUTH *D_80102DD0[];
extern STAGE_MOUTH_CUE D_80102E04[];

void st15_room_reset(void);
void st15_entry_set(uint8 mode);
void st15_event_init(STAGE_ROOM_WORK *wp);
void st15_event_step_call(STAGE_ROOM_WORK *wp);
void st15_em60_init(STAGE_WORK *wp);
void st15_em60_main(STAGE_WORK *wp);

#endif // ST15_H
