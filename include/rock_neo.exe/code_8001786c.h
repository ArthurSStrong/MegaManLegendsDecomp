#ifndef ROCK_NEO_CODE_8001786C_H
#define ROCK_NEO_CODE_8001786C_H

#include "code_800133d8.h"

typedef void (*CODE178_FUNC)(void);

typedef struct
{
    uint16 value;
    uint16 reserved02;
} CODE178_HALF;

typedef struct
{
    sint16 value;
    sint16 reserved02;
} CODE178_SIGNED_HALF;

typedef struct
{
    sint8 routine_0, routine_1, routine_2, routine_3;
    sint8 flags04;
    uint8 reserved05[3];
    sint16 enabled;
    sint16 terminate;
    sint16 step;
    sint16 value;
} CODE178_FADE;

// The fade work at Fade_work, as one struct (its fields are also declared singly).
#define CODE178_FADE_WORK (*(CODE178_FADE *)&Fade_work)

typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    sint16 x, y, w, h;
} CODE178_TILE;

// Word view of a POLY_G4 (colour words written whole).
typedef struct
{
    u_long tag;
    u_long rgb0;
    u_long xy0;
    u_long rgb1;
    u_long xy1;
    u_long rgb2;
    u_long xy2;
    u_long rgb3;
    u_long xy3;
} CODE178_G4_WORDS;

extern CODE178_FUNC Fade_task_tbl[];
extern CODE178_FUNC Fade_effect_step_tbl[];
extern uint8 Fade_effect_seq_tbl[][4];
extern sint8 Fade_work;
extern sint8 Fade_routine_1;
extern sint8 Fade_routine_2;
extern sint8 Fade_routine_3;
extern RECT Clut_buf_rect_0;
extern RECT Clut_buf_rect_1;
extern uint16 Clut_buf_work[];
extern uint16 Clut_buf[];
extern uint32 Clut_buf_dirty;
extern uint8 Clut_rows_save_buf[];
extern sint32 Draw_stop; // 1: the map, the works and the debug text are not drawn
extern POLY_FT4 Screen_tile_prim[2][10];
extern uint16 Fade_level;
extern CODE178_TILE Fade_tile[2];
extern DR_MODE Fade_tile_mode[];
extern CODE178_HALF Clut_light_x_tbl[];
extern CODE178_HALF Clut_light_row_tbl[];
extern uint16 D_8008F168[];
extern CODE178_SIGNED_HALF Screen_grid_src_x[];
extern CODE178_SIGNED_HALF Screen_grid_src_y[];
extern CODE178_HALF Screen_grid_x[];
extern CODE178_HALF Screen_grid_y[];
extern sint16 Fade_busy_tbl[];
extern uint16 Fade_step_tbl[];
extern sint8 Fade_timer;
extern uint16 Fade_step;
extern DR_MODE Fade_shade_mode[2];
extern CODE178_TILE Fade_dark_tile[2];
extern POLY_G4 Fade_shade_prim[2][32];
extern uint32 Fade_spin_rgb_tbl[][2];
extern CODE178_SIGNED_HALF Fade_circle_x[];
extern CODE178_SIGNED_HALF Fade_circle_y[];
extern uint32 Fade_spin_tpage_tbl[];
// Corner indices of the ten iris quads, four bytes each (table at 0x80082194).
// The registry only names the first record's last byte, so the table is reached
// from there.
extern uint8 D_80082197[][4];
#define CODE178_QUAD_CORNER(i, k) (D_80082197[i][(k) - 3])

void screen_tile_uv_set(void);
sint32 rcos(sint32 angle);
sint32 rsin(sint32 angle);
void Thread_exit(void);
void fade_thread(void);
void screen_grid_rotate(sint16 x, sint16 y, sint16 angle, sint16 scale);

void Mem_copy_blocks16(void *src, void *dst, sint32 count);
void Mem_copy_blocks(void *src, void *dst, sint32 count);

#endif
