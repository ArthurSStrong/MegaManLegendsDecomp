#ifndef ST16_H
#define ST16_H

#include "common.h"
#include "stage_common/stage.h"

extern void *st16_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st16_room_spawn_tbl[];       // spawn list by room
extern void *st16_room_exit_tbl[];       // exit list by room
extern uint8 st16_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st16_room_shade_tbl[][8];    // by st16_room_shade_idx[room]
extern sint32 st16_room_shade_idx[];
void st16_room_reset(void);
extern STAGE_SLOT_FUNC *st16_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st16_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st16_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st16_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st16_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st16_w50_kind_tbl[];
extern STAGE_ROOM_FUNC *st16_room_script_tbl[];
extern STAGE_SCRIPT_ENTRY st16_event_31_slots[];
extern uint8 st16_event_31_camera[];
extern STAGE_ROOM_FUNC st16_event_31_script[];
extern STAGE_SCRIPT_ENTRY st16_event_32_slots[];
extern uint8 st16_event_32_camera[];
extern STAGE_ROOM_FUNC st16_event_32_script[];
extern STAGE_FUNC st16_em0a_31_pose_tbl[];
extern STAGE_OBJ_FUNC st16_w5a4_06_31_pose_tbl[];
extern STAGE_FUNC st16_em27_31_tbl[];
extern sint16 st16_event_31_voice;
extern sint8 *st16_face_eyes_tbl_14a4[]; // eye scripts (st16_face_eyes_set_14a4)
extern sint8 *st16_face_mouth_tbl_14cc[]; // mouth scripts (st16_face_mouth_set_14cc)
extern sint8 *st16_face_eyes_tbl_1f34[];
extern sint8 *st16_face_eyes_tbl_1f84[];
extern sint8 *st16_face_mouth_tbl_1f5c[];
extern sint8 *st16_face_mouth_tbl_1fac[];
extern STAGE_OBJ_FUNC st16_w5a4_06_32_pose_tbl[];
extern STAGE_FUNC st16_em27_32_tbl[];
extern STAGE_FX_FUNC st16_jet_flame_tbl[];
extern STAGE_OBJ_FUNC st16_em0a_32_pose_tbl[]; // routine_1 handlers (st16_em0a_32_move)
extern STAGE_UVW st16_jet_flame_charge_uv_tbl[];
extern STAGE_UVW st16_jet_flame_burn_uv_tbl[];
extern uint32 st16_jet_flame_puff_color_tbl[]; // colors by frame (st16_jet_flame_puff_main)
extern STAGE_FX *st16_em0a_32_flame_0;
extern STAGE_FX *st16_em0a_32_flame_1;

void st16_entry_set_0374(uint8 mode);
void st16_event_31_step_5(STAGE_ROOM_WORK *wp);
void st16_event_step_call_668(STAGE_ROOM_WORK *wp);
void st16_entry_set_0970(uint8 mode);
void st16_event_32_step_5(STAGE_ROOM_WORK *wp);
void st16_event_step_call_c44(STAGE_ROOM_WORK *wp);
void st16_w5a4_06_31_main(STAGE_OBJ *wp);
void st16_face_eyes_set_14a4(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_mouth_set_14cc(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_update_14f4(STAGE_OBJ *wp, STAGE_FACE *face);
void st16_em27_31_main(STAGE_OBJ *wp);
void st16_w5a4_06_32_main(STAGE_OBJ *wp);
void st16_face_eyes_set_1f34(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_mouth_set_1f5c(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_eyes_set_1f84(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_mouth_set_1fac(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index);
void st16_face_update_1fd4(STAGE_OBJ *wp, STAGE_FACE *face);
void st16_em27_32_main(STAGE_OBJ *wp);
void st16_jet_flame_spark_main(STAGE_FX *wp);
void st16_jet_flame_charge_init(STAGE_FX *wp);
void st16_jet_flame_charge_main(STAGE_FX *wp);
void st16_jet_flame_burn_init(STAGE_FX *wp);
void st16_jet_flame_burn_main(STAGE_FX *wp);
void st16_jet_flame_puff_main(STAGE_FX *wp);
void st16_jet_flame_blast_main(STAGE_FX *wp);
STAGE_FX *st16_jet_flame_open(STAGE_OBJ *parent, sint16 angle, sint16 radius, sint16 height,
                        uint8 variant);

#endif // ST16_H
