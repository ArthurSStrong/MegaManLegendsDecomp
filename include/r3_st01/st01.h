#ifndef ST01_H
#define ST01_H

#include "common.h"
#include "stage_common/stage.h"

extern STAGE_SLOT_FUNC *st01_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st01_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st01_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st01_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st01_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st01_w50_kind_tbl[];
extern void *st01_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st01_room_spawn_tbl[];       // spawn list by room
extern void *st01_room_exit_tbl[];       // exit list by room
extern uint8 st01_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st01_room_shade_tbl[][8];    // by st01_room_shade_idx[room]
extern sint32 st01_room_shade_idx[];
extern STAGE_ROOM_FUNC st01_room_script_tbl[]; // room scripts by room
extern uint8 st01_event_slot_tbl[];
extern uint8 st01_event_camera[];
extern STAGE_ROOM_FUNC st01_event_script[];
extern STAGE_FUNC st01_em0a_47_pose_tbl[];      // routine_1 handlers (st01_em0a_47_move)
extern STAGE_FUNC st01_scroll_tbl[]; // routine_0 handlers (st01_scroll_move)

// Room model 0's x (STAGE_MODEL_TBL[0]), reached through its own symbol.
extern sint16 Map_layer_0_x[];

void st01_event_init(STAGE_ROOM_WORK *wp);
void st01_event_step_call(STAGE_ROOM_WORK *wp);
void st01_scroll_line_draw(void *wp, sint32 a1, sint32 y, uint32 color);

#endif // ST01_H
