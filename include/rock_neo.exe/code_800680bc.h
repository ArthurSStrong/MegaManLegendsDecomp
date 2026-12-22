#ifndef ROCK_NEO_CODE_800680BC_H
#define ROCK_NEO_CODE_800680BC_H

#include "common.h"
#include "psyq/libgpu.h"
#include "player.h"
#include "sce_camera.h"

// Local views: only the fields these routines touch.
typedef struct
{
    sint8 flags_0;
    uint8 reserved01[8];
    uint8 routine_9;
    uint8 routine_a;
    uint8 reserved0b[2];
    sint8 value_d;
    sint8 value_e;
    uint8 reserved0f[0xD];
    sint32 x_1c;
    sint32 y_20;
    sint32 z_24;
    uint8 reserved28[0x2E];
    sint16 angle_56;
    uint8 reserved58[0x10B - 0x58];
    sint8 hide_10b;
    uint8 reserved10c[0x117 - 0x10C];
    sint8 hide_117;
    uint8 reserved118[0x143 - 0x118];
    sint8 hide_143;
    uint8 reserved144[3];
    sint8 hide_147;
    uint8 reserved148[3];
    sint8 value_14b;
    uint8 reserved14c[3];
    sint8 value_14f;
    uint8 reserved150[0x18E - 0x150];
    sint16 color_18e;
    uint8 reserved190[0x19E - 0x190];
    sint16 color_19e;
    uint8 reserved1a0[6];
    sint16 color_1a6;
    uint8 reserved1a8[0x1B6 - 0x1A8];
    sint16 color_1b6;
    uint8 reserved1b8[6];
    sint16 color_1be;
    uint8 reserved1c0[0x1FE - 0x1C0];
    sint16 color_1fe;
    uint8 reserved200[6];
    sint16 color_206;
    uint8 reserved208[6];
    sint16 color_20e;
    uint8 reserved210[6];
    sint16 color_216;
    uint8 reserved218[6];
    sint16 color_21e;
    uint8 reserved220[8];
} CODE68_CHILD;

// Flat rectangle primitive (TILE).
typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} CODE68_TILE;

// Ordering-table heads kept in the display link record.
typedef struct
{
    uint8 reserved00[0x74];
    uint32 tag74;
} CODE68_LINK;

#define CODE68_PACKET_PTR ((POLY_FT4 **)0x1F800070)

extern CODE68_LINK *Disp_env_ptr;

typedef struct CODE68_WORK CODE68_WORK;
typedef void (*CODE68_FUNC)(CODE68_WORK *wp);

struct CODE68_WORK
{
    uint8 flags_0;
    uint8 reserved01[3];
    uint8 routine_4;
    uint8 reserved05[3];
    uint8 cut_no_8;
    uint8 sub_no_9;
    uint8 work_a;
    uint8 work_b;
    sint32 timer_c;
    sint32 frame_10;
    sint32 frame_total_14;
    uint8 reserved18[0xC];
    CODE68_CHILD *child_24;
    CODE68_CHILD *child_28;
    CODE68_CHILD *child_2c;
    CODE68_CHILD *child_30;
    uint8 reserved34[0x30];
    uint32 fade_on_64;
    uint32 fade_r_68;
    uint32 fade_g_6c;
    uint32 fade_b_70;
    uint32 fade_abr_74;
    uint8 reserved78[0x2C];
    CODE68_FUNC *script_a4;
};

// Palette-fade slots: eight bytes apart, the color halfword at +0x186.
typedef struct
{
    uint8 reserved00[0x186];
    sint16 color_186;
} CODE68_PAL;

typedef struct
{
    uint8 reserved00[0x14];
} CODE68_ENTRY;

extern CODE68_ENTRY Event_scene_slots[];
extern uint32 Event_scene_camera[];
extern CODE68_FUNC Event_scene_script[];

extern sint8 Room_entry_mode;
extern sint8 Room_entry_flags;
extern uint8 Room_entry_stage;
extern uint8 Room_entry_room;
extern uint8 Room_entry_fade_in;
extern uint8 Room_entry_fade_out;
extern sint16 Room_entry_dest_x;
extern sint16 Room_entry_dest_y;
extern sint16 Room_entry_dest_z;
extern sint16 Room_entry_rot;
extern sint16 Fade_busy;

void event_room_set(sint32 arg);
void part_col_step(CODE68_CHILD *child, sint32 index);
void screen_tile_draw(sint32 r, sint32 g, sint32 b, uint16 tpage);
void func_80101D94(void);
void Sce_camera_start(sint32 a0, sint32 a1, sint32 a2);
#ifdef __wasm32__
void *Sce_slot_open(CODE68_ENTRY *entry);
#else
void Sce_slot_open(CODE68_ENTRY *entry);
#endif
void event_scene_init(CODE68_WORK *wp);
void event_step_call(CODE68_WORK *wp);
void event_scene_nop(void);
void Fade_start(sint32 arg);
void Cd_subcmd(sint32 arg0, sint32 arg1, sint32 arg2);
void Cd_xa_play_id(uint32 arg);
uint32 Sce_cd_reading(void);
void Sce_no_advance(void);
uint32 Sce_skip_check(void);
void Sce_flag_select(sint32 arg);
void Sce_camera_script_exec(void);
void Sce_script_update(void);
sint32 Player_control_off(PL_WORK *pl);
void Player_control_on(PL_WORK *pl);
void Sce_flag_on(sint32 flag);

#endif
