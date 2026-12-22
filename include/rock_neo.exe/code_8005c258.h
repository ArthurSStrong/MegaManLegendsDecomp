#ifndef ROCK_NEO_CODE_8005C258_H
#define ROCK_NEO_CODE_8005C258_H

#include "common.h"
#include "player.h"
#include "psyq/libgpu.h"

// Repeat counter record: byte at +0xF counts frames.
typedef struct
{
    uint8 reserved00[0xF];
    uint8 count_0F;
} CODE5C_REPEAT;

// Idle watcher record.
typedef struct
{
    uint8 reserved00[0xA];
    uint8 idle_0A;
    uint8 still_0B;
    uint8 active_0C;
    uint8 mode_0D;
    uint8 reserved0E;
    uint8 done_0F;
    uint8 reserved10[8];
    uint16 count_18;
} CODE5C_WATCH;

typedef struct
{
    uint16 x, y, w, h;
} CODE5C_RECT;

// Gradient band: four corner colour words.
typedef struct
{
    uint32 color[4];
} CODE5C_COLOR;

// Sprite definition used by the quad drawers.
typedef struct
{
    uint32 color;
    sint16 x_off, y_off;
    sint16 width, height;
    uint8 u, v;
    uint16 clut;
    uint8 reserved10[2];
    uint16 tpage;
} CODE5C_SPRITE;

// Effect slot (0x24 bytes). Gauge_work holds five of them; the banked helpers above
// still reach slot 0's bytes through separate symbols (Gauge_life_timer, Gauge_life_show, ...).
typedef struct
{
    sint8 active_00;
    uint8 reserved01[7];
    sint8 anim_08;
    sint8 timer_09;
    uint8 reserved0A[2];
    uint8 byte_0C;
    uint8 state_0D;
    uint8 slide_0E;
    uint8 reserved0F;
    sint32 word_10;
    sint16 x_14;
    sint16 y_16;
    sint16 x_18;
    sint16 y_1A;
    uint8 reserved1C[4];
    PL_WORK *owner_20;
} CODE5C_SLOT;

// Stage/room map record (12 bytes, 0xFF-terminated): map size in cells, the
// visited-cell bitmap, and the room origin.
typedef struct
{
    uint8 stage;
    uint8 room;
    uint8 width;
    uint8 height;
    sint32 value;
    sint16 x;
    sint16 z;
} CODE5C_ROOM;

typedef struct
{
    sint16 x, y;
} CODE5C_POINT;

// Neighbour-cell offsets (3x3), copied to the stack as one 9-byte block.
typedef struct
{
    sint8 v[9];
} CODE5C_OFS9;

// Dispatch record: only the routine byte at +4 is used here.
typedef struct
{
    uint8 reserved00[4];
    uint8 routine_4;
} CODE5C_WORK;

typedef void (*CODE5C_FUNC)(CODE5C_WORK *wp);

// Words that are also touched through a narrower access.
typedef union
{
    uint32 word;
    uint8 byte;
} CODE5C_WORD_BYTE;

typedef union
{
    uint32 word;
    uint16 half;
} CODE5C_WORD_HALF;

extern CODE5C_COLOR Automap_back_color_tbl[2];

extern CODE5C_FUNC Gauge_life_routine_tbl[];
extern CODE5C_FUNC Gauge_weapon_routine_tbl[];
extern CODE5C_FUNC Gauge_enemy_routine_tbl[];

extern uint32 Sub_screen_work;
extern uint8 D_800A38F8;
extern uint8 D_800A38F9;
extern uint8 D_800A38FA;
extern uint8 Sub_screen_weapon_save;
extern uint8 Gauge_life_timer;
extern uint8 Gauge_life_idle;
extern uint8 Gauge_life_still;
extern uint8 Gauge_life_show[]; // [0] alert sprite, [1] mode, [3] hold on
extern uint8 Gauge_life_mode;
extern uint16 Gauge_life_count;
extern sint16 Pl_invincible_timer;
extern sint16 Pl_invisible_timer;
extern uint8 Gauge_buster_count;
extern CODE5C_WORD_BYTE Gauge_boss_active;
extern uint32 D_800BBE30;
extern uint32 D_800BBE34;
extern CODE5C_WORD_BYTE Gauge_boss_shift;
extern uint8 Gauge_boss_offset_on;
extern uint32 D_800BBE3C;
extern uint32 D_800BBE40;
extern CODE5C_WORD_HALF Gauge_boss_x;
extern sint16 Gauge_boss_y;
extern uint32 D_800BBE48;

extern uint8 Save_automap; // the save image's copy of Automap_visited
extern CODE5C_ROOM Automap_room_tbl[];
// Map view clip rectangles, one per display buffer.
extern RECT Automap_draw_area[];
extern sint32 gauge_scene_prev;
extern sint32 automap_x;
extern sint32 automap_y;
extern sint32 automap_cell_size; // pixels per cell
extern sint32 gauge_slide_step; // 0/1 slide out, 2 out, 3/4 slide in, 5 in place
extern sint32 gauge_slide_on; // 1 while the gauges are moved off
extern sint16 Automap_scroll_x;
extern sint16 Automap_scroll_y;
extern sint32 automap_cell_tbl; // the room's cell type map
extern sint32 automap_room_no; // entry of Automap_room_tbl
extern sint32 automap_visited_ptr; // the room's visited bits (0 = visited)
extern sint32 Gauge_count;
extern sint32 Gauge_drawn; // gauges drawn this frame: 1 life, 2 weapon, 4 enemy or boss
extern CODE5C_SPRITE Hud_sprite_tbl[5];
extern CODE5C_SPRITE Gauge_enemy_sprite_tbl[][5];
extern CODE5C_SPRITE Gauge_life_sprite_tbl[][5];
extern CODE5C_SPRITE Gauge_life_alert_sprite_tbl[];
extern CODE5C_SPRITE Gauge_life_cell_sprite;
extern CODE5C_SPRITE Gauge_life_rest_sprite;
extern uint8 Gauge_life_open_anim[];
extern uint8 Gauge_life_alert_anim[];
extern uint8 Gauge_life_close_anim[];
extern CODE5C_SPRITE Gauge_weapon_base_sprite;
extern CODE5C_SPRITE Gauge_weapon_top_sprite;
extern CODE5C_SPRITE Gauge_weapon_fill_sprite[2];
extern CODE5C_SPRITE Gauge_weapon_frame_sprite;
extern CODE5C_SPRITE Gauge_weapon_inf_sprite;
// Per-weapon gauge record (12 bytes); only the shift byte is read here.
typedef struct
{
    uint8 shift;
    uint8 reserved01[11];
} CODE5C_GAUGE;
extern CODE5C_GAUGE Weapon_gauge_shift[]; // Weapon_anim_tbl + 8: gauge units per bullet, as a shift
extern CODE5C_SLOT Gauge_work[5];
// The boss gauge slot (top of the screen; Gauge_boss_set) after the five 0x24-byte slots
// (0x20 bytes; the banked helpers reach its words as Gauge_boss_active...D_800BBE48).
#define CODE5C_GAUGE_SLOT (*(CODE5C_SLOT *)&Gauge_boss_active)
// Word views of POLY_G4 and POLY_FT4 (colour, position and texture words written whole).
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
} CODE5C_G4_WORDS;

typedef struct
{
    u_long tag;
    u_long rgb0;
    u_long xy0;
    u_long uv0;
    u_long xy1;
    u_long uv1;
    u_long xy2;
    u_long uv2;
    u_long xy3;
    u_long uv3;
} CODE5C_FT4_WORDS;

// Next free primitive, in the scratchpad.
#define CODE5C_PRIM(type) (*(type **)0x1F800070)
extern sint32 gauge_slide_timer;
extern CODE5C_OFS9 Automap_near_x_tbl; // {-1, 0, 1, -1, 0, 1, -1, 0, 1}
extern CODE5C_OFS9 Automap_near_z_tbl; // {-1, -1, -1, 0, 0, 0, 1, 1, 1}
extern uint8 Gauge_weapon_active;
extern sint32 Automap_visited[0x280];

sint32 Player_weapon_bullet_calc(PL_WORK *wp, sint32 index);
// Hand-written 32-byte block copy in asm_fastmem.s.
void Mem_copy_blocks(void *src, void *dst, sint32 blocks);
void Mem_clear(void *start, void *end);
void hud_sprite_draw(CODE5C_SPRITE *spr, sint16 x, sint16 y, uint16 size);
void hud_sprite_draw_color(CODE5C_SPRITE *spr, sint16 x, sint16 y, uint16 size, sint32 color);
void gauge_life_exec(CODE5C_WORK *wp);
void gauge_weapon_exec(CODE5C_WORK *wp);
void gauge_enemy_exec(CODE5C_WORK *wp);
void gauge_life_draw(CODE5C_SLOT *wp);
void gauge_weapon_draw(CODE5C_SLOT *wp);
void gauge_enemy_draw(CODE5C_SLOT *wp);
void gauge_boss_draw(CODE5C_SLOT *wp);
void gauge_show(void);
void Gauge_hide(void);
void Gauge_show_release(void);
void automap_visit(void);
void automap_draw(void);
void automap_map_draw(CODE5C_POINT *pos, CODE5C_POINT *size, CODE5C_POINT *cell, CODE5C_RECT *rect);
void automap_window_draw(CODE5C_RECT *rect);
void automap_screen_back_draw(CODE5C_RECT *rect);

#endif
