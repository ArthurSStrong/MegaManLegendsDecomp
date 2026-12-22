#ifndef ROCK_NEO_CODE_800133D8_H
#define ROCK_NEO_CODE_800133D8_H

#include "common.h"
#include "pad.h"
#include "system.h"
#include "game.h"
#include "psyq/libgpu.h"

typedef struct
{
    uint8 routine_0;
    uint8 routine_1;
    uint8 routine_2;
    uint8 routine_3;
    sint16 timer;
    sint16 timer06;
    sint16 index08;
    uint16 routine_a;
    sint8 menu_index;
    uint8 reserved0d;
    uint16 flags_0e;
} CODE800133D8_STATE;

typedef void (*CODE800133D8_FUNC)(CODE800133D8_STATE *wp);

typedef struct
{
    uint8 reserved00[0x74];
    uint32 tag74;
    uint32 tag78;
    uint32 tag7c;
    uint32 tag;
    uint32 tag84;
    uint32 tag88;
    uint32 tag8c;
} CODE800133D8_LINK;

#define CODE800133D8_PACKET_PTR    ((POLY_FT4 **)0x1F800070)
#define CODE800133D8_SCRATCH_TABLE ((uint32 **)0x1F800058)
#define CODE800133D8_DISPLAY_INDEX (*(uint8 *)0x1F800000)

#define CODE800133D8_SCRATCH_MODE (*(uint8 *)0x1F800001)

extern CODE800133D8_STATE Code800133D8_work;
extern sint32 Disp_ot_skip; // 1: main skips this frame's DrawOTag
extern sint32 Prim_buf_mode; // row of Prim_buf_tbl: 0 in play, 1 on full-screen menus
extern uint32 D_800808A4[];
extern uint32 Title_fog_tbl[];
extern uint32 Title_shade_tbl[];
extern uint32 Title_camera_pos[];
extern uint32 Title_camera_target[];
extern uint32 Ot_buf[][0x1000];
extern uint32 D_800A4F50[][0x1000];
extern CODE800133D8_LINK *Disp_env_ptr;

extern CODE800133D8_FUNC Code800133D8_main_tbl[];
extern sint16 Fade_enable;
extern uint8 *Moji_mes_options[];
extern uint32 Moji_flag;

void Title_task(void);
void Game_task(void);
void Title_chr_control(CODE800133D8_STATE *wp);
void Fade_start(sint32 arg);
void Work_init_all(sint32 arg);
void Draw_dist_far(void);
void Draw_list_clear(void);
void Fog_room_set(uint32 *arg0, uint32 *arg1);
void MojiTaskKill(void);
void title_logo_draw(void);
void title_logo_text_draw(void);
void title_fade_wait_next(CODE800133D8_STATE *wp);
void title_fade_wait_routine(CODE800133D8_STATE *wp);
void Stack_scratch_set(void);
void Em_work_move(void);
void Camera_look_at(uint32 *arg0, uint32 *arg1);
void Stack_scratch_restore(void);
void Em_work_draw(void);

void Gauge_init(void);
void Cd_read_comb(sint32 arg);
void Sce_cd_read_wait(sint32 arg);
void Sound_bgm_tbl_set(void);
void Message_event_clear(void);
void Game_logo_init(void);
void Clut_rows_save(void);
void Work_close_apply(void);
// Some sound commands use only the ID; other commands consume two payload words.
#ifdef __wasm32__
// WebAssembly calls require the callee's fixed parameter signature.
void Sound_call(sint16 id, uint32 arg1, uint32 arg2);
#else
void Sound_call(sint32 sound, ...);
#endif
void title_menu_draw(sint32 index);
void title_obj_update(void);
void Sub_screen_back_ground_set(void);
sint32 MojiTaskExec(sint32 arg0, uint8 *script, sint32 arg2);

#endif
