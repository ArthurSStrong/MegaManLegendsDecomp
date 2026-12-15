#ifndef ST1E_H
#define ST1E_H

#include "common.h"
#include "stage_common/stage.h"

extern STAGE_SLOT_FUNC *st1e_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st1e_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st1e_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st1e_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st1e_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st1e_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC *st1e_room_script_tbl[];
extern STAGE_OBJ_FUNC st1e_em0a_pose_tbl[];
void st1e_em0a_init(STAGE_OBJ *wp);
void st1e_em0a_main(STAGE_OBJ *wp);
extern STAGE_MOUTH *st1e_w5a4_05_eyes[];
extern STAGE_MOUTH *st1e_w5a4_05_eyes_S __asm__("st1e_w5a4_05_eyes");
extern sint16 st1e_w5a4_05_eyes_timer[];
extern STAGE_MOUTH *st1e_w5a4_05_mouth[];
extern STAGE_MOUTH *st1e_w5a4_05_mouth_S __asm__("st1e_w5a4_05_mouth");
extern sint16 st1e_w5a4_05_mouth_timer[];
extern STAGE_OBJ_FUNC st1e_w5a4_05_pose_tbl[];
void st1e_w5a4_05_lips_update(STAGE_OBJ *wp);
void st1e_w5a4_05_lips_cue(STAGE_OBJ *wp);
extern STAGE_MOUTH *st1e_w5a4_06_eyes[];
// The lip-sync script pointers also read and written as scalars (the same symbols): retail
// reaches them by lui/%lo there, and through their address only for the jump back (+=).
extern STAGE_MOUTH *st1e_w5a4_06_eyes_S __asm__("st1e_w5a4_06_eyes");
extern sint16 st1e_w5a4_06_eyes_timer[];
extern STAGE_MOUTH *st1e_w5a4_06_mouth[];
extern STAGE_MOUTH *st1e_w5a4_06_mouth_S __asm__("st1e_w5a4_06_mouth");
extern sint16 st1e_w5a4_06_mouth_timer[];
extern STAGE_OBJ_FUNC st1e_w5a4_06_pose_tbl[];
void st1e_w5a4_06_lips_update(STAGE_OBJ *wp);
void st1e_w5a4_06_lips_cue(STAGE_OBJ *wp);
extern STAGE_OBJ_FUNC st1e_text_scroll_tbl[];

// A sign panel: a matrix and a sprite position (st1e_panel_move).
typedef struct
{
    uint8 flags_0;         // 00
    uint8 reserved01[2];   // 01
    uint8 variant_3;       // 03
    uint8 reserved04[4];   // 04
    uint8 routine_0;       // 08
    uint8 reserved09[0xF]; // 09
    STAGE_MATRIX matrix;   // 18
    STCOM_SVECTOR pos_38;  // 38
    sint32 color_40;       // 40
} ST1E_PANEL;

// The scrolling text's position: frames, the top line and frames that line has held.
typedef struct
{
    sint32 frame; // 0
    sint16 line;  // 4
    sint16 count; // 6
} ST1E_SCROLL_POS;

// The scrolling text (st1e_text_scroll_draw).
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    sint8 value_C;          // 0C
    sint8 value_D;          // 0D
    sint8 value_E;          // 0E
    sint8 value_F;          // 0F
    uint8 reserved10[0x18]; // 10
    ST1E_SCROLL_POS pos;    // 28
} ST1E_SCROLL;

// A line of the scrolling text: three glyphs (one per column), then the frames of 18 lines it
// holds before the next line comes in (st1e_text_lines).
typedef struct
{
    uint8 ch[3]; // 0
    uint8 hold;  // 3
} ST1E_LINE;

extern ST1E_LINE st1e_text_lines[];

extern STAGE_LIP_CUES st1e_w5a4_05_lip_cues;
extern STAGE_LIP_CUES st1e_w5a4_06_lip_cues;
extern STAGE_MOUTH *st1e_w5a4_05_eyes_tbl[];
extern STAGE_MOUTH *st1e_w5a4_05_mouth_tbl[];
extern STAGE_MOUTH *st1e_w5a4_06_eyes_tbl[];
extern STAGE_MOUTH *st1e_w5a4_06_mouth_tbl[];
extern STAGE_MOUTH_CUE st1e_w5a4_05_eyes_cues[];
extern STAGE_MOUTH_CUE st1e_w5a4_05_mouth_cues[];
extern STAGE_MOUTH_CUE st1e_w5a4_06_eyes_cues[];
extern STAGE_MOUTH_CUE st1e_w5a4_06_mouth_cues[];
extern STAGE_OBJ_FUNC st1e_em27_pose_tbl[]; // routine_1 handlers (st1e_em27_main)
extern STAGE_OBJ_FUNC st1e_em27_tbl[]; // routine_0 handlers (st1e_em27_move)
extern uint8 st1e_event_camera[];
extern STAGE_SCRIPT_ENTRY st1e_event_slot_tbl[];
extern uint8 st1e_event_script[];
extern STAGE_XYZ st1e_panel_pos_tbl[];

// A texture animation step: frame `frame` held `count` frames.
typedef struct
{
    uint8 frame;
    uint8 count;
} ST1E_ANIM;

typedef void (*ST1E_EV_FUNC)(STAGE_EV *wp);

// A font glyph: its texture rectangle (st1e_text_glyph_draw).
typedef struct
{
    uint8 u0;
    uint8 v0;
    uint8 u1;
    uint8 tpage;
} ST1E_GLYPH;

extern ST1E_GLYPH st1e_glyph_tbl[];

extern uint32 st1e_uv_anim_model_tbl[]; // texture keys (st1e_uv_anim_open)
extern ST1E_ANIM st1e_uv_anim_1_frames_tbl[];
extern ST1E_ANIM st1e_uv_anim_2_frames_tbl[];
extern ST1E_ANIM st1e_uv_anim_3_frames_tbl[];
extern ST1E_ANIM st1e_uv_anim_4_frames_tbl[];
extern ST1E_EV_FUNC st1e_uv_anim_tbl[]; // by variant_3 (st1e_uv_anim_move)

void st1e_entry_set(uint8 mode);
void st1e_event_init(STAGE_ROOM *wp);
void st1e_event_step_call(STAGE_ROOM *wp);
void st1e_em27_main(STAGE_OBJ *wp);
void st1e_w5a4_05_init(STAGE_OBJ *wp);
void st1e_w5a4_05_main(STAGE_OBJ *wp);
void st1e_w5a4_06_init(STAGE_OBJ *wp);
void st1e_w5a4_06_main(STAGE_OBJ *wp);
void st1e_panel_init(ST1E_PANEL *wp);

extern void *st1e_room_layer_tbl[];       // model table by room
extern void *st1e_room_spawn_tbl[];       // spawn list by room
extern void *st1e_room_exit_tbl[];       // exit list by room
extern uint8 st1e_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st1e_room_shade_tbl[][8];    // by st1e_room_shade_idx[room]
extern sint32 st1e_room_shade_idx[];
void st1e_room_reset(void);

#endif // ST1E_H
