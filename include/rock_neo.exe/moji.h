#ifndef MOJI_H
#define MOJI_H

#include "common.h"
#include "camera.h"
#include "player.h"
#include "psyq/libgpu.h"
#include "display.h"

// Text/message task: only the fields these helpers touch.
typedef struct MOJI_WORK
{
    uint32 flags_0;
    sint16 timer_4;
    sint16 index_6;
    uint16 win_x_8;
    sint16 win_y_A;
    sint16 val_C;
    sint16 val_E;
    uint16 pos_10;
    uint16 pos_12;
    uint8 *pos_14;
    uint32 jump_tbl_18[1];
    uint8 unk_1C[0x1C];
    uint16 scroll_38;
    sint8 scroll_speed_3A;
    uint8 count_3B;
    uint8 color_start_3C;
    uint8 ot_3D;
    uint8 color_3E;
    uint8 speed_3F;
    uint32 money_40;
    uint8 *base_44;
    uint8 *pos_48;
    uint32 jump_tbl_4C[1];
    uint8 unk_50[0x1C];
    uint8 *pos_6C;
    uint8 color_line_70;
    uint8 choice_71;
    union
    {
        sint8 skip;
        uint8 count;
    } num_72;
    uint8 draw_no_73;
    uint8 *pos_74;
    uint8 bright_78;
    uint8 choice_prev_79;
    uint8 choice_saved_7A[2]; // choice_71 kept by two boxes (bits 0x20 and 0x10 of their size byte)
    uint8 win_type_7C;
    uint8 win_step_7D;
    uint8 win_w_7E;
    uint8 win_h_7F;
    uint32 flag_saved_80;
    uint8 unk_84;
    uint8 open_speed_85;
    uint8 unk_86[2];
    sint16 x0_88;
    sint16 y0_8A;
    sint16 x1_8C;
    sint16 y1_8E;
    sint16 x2_90;
    sint16 y2_92;
    sint16 x3_94;
    sint16 y3_96;
    POLY_F4 *prim_98;
    POLY_F4 *prim_9C;
    POLY_G4 *prim_A0[4];
    uint8 r_B0;
    uint8 g_B1;
    uint8 b_B2;
    uint8 unk_B3;
    uint16 margin_x_B4;
    uint16 margin_y_B6;
    uint16 pad_held_B8;
    uint16 pad_pressed_BA;
    uint16 repeat_BC;
    uint16 depth_BE;
    uint16 depth_C0;
    uint16 mes_no_C2;
} MOJI_WORK;

// Local view of Game_work: only the fields the moji commands read.
typedef struct
{
    uint8 reserved00[0x1C];
    uint32 money;
    uint8 reserved20[8];
    uint32 repair_paid_28; // zenny paid per city repair (as in STAGE_GAME_VIEW)
    uint32 repair_paid_2C, repair_paid_30, repair_paid_34, repair_paid_38, repair_paid_3C;
    uint8 reserved40[0x20];
    sint16 light;
    uint8 reserved62[4];
    uint8 repair_num_66;
    uint8 repair_num_67;
    uint8 reserved68[0x14];
    uint8 life_refill;
    uint8 life_refill_max;
    uint8 reserved7E[6];
    struct
    {
        uint32 score;   // points or a time
        uint16 name[6]; // the holder's letters
    } ranking[1];       // 15 records (MEM_RECORD)
} MOJI_WORK_G;

#define MOJI_GAME ((MOJI_WORK_G *)Game_work)

typedef struct
{
    sint16 x, y, z, pad;
} MOJI_POS;

typedef void (*MOJI_FUNC)(MOJI_WORK *);

typedef MOJI_WORK MOJI_WORK2;

#define MOJI_FLAG_08000000 0x08000000
#define MOJI_FLAG_20000000 0x20000000

extern uint32 Moji_num2;
extern uint16 Card_work_save;
extern MOJI_FUNC Moji_text_window_tbl[];
extern uint8 *Moji_var_tbl[];
extern uint8 *Moji_item_name_tbl[]; // [54] on: parts and key items, by Moji_item
extern uint8 *Moji_repair_name_tbl[]; // [228] on: the buildings to repair
extern uint8 Moji_list[];
extern sint32 Moji_repair_cost_tbl[];
extern uint8 Sce_flag_318[];
extern uint8 *Moji_area_name_tbl[]; // [209] on: the town's areas
// The resident messages, used when a task has no message file. The other Moji_*_name_tbl and
// Moji_mes_* labels are entries of this same table.
extern uint8 *Moji_mes_tbl[];
extern uint8 Moji_digit_tbl[];
extern MOJI_FUNC Moji_window_type_tbl[];
extern MOJI_WORK Moji_work[];
extern uint8 *D_8008BAA4[];
extern uint8 *Moji_mes_empty; // [227]: no text
extern uint8 *D_8008CAC8[];
extern uint32 Game_work[];

uint16 get_le16(uint8 *p);
void num_to_text(sint32 mode, uint32 value, uint8 *out);
sint32 Pl_life_refill(sint32 arg0);
sint32 Pl_energy_refill(sint32 arg0);
sint32 Gauge_hold_end(sint32 arg0);
sint32 Sce_flag_test(sint32 flag);
// Sce_flag_on, Camera_return_resume and Money_add are void, but Capcom's moji code called them
// without prototypes (implicitly int): its calls keep the unused v0 result (call_value).
#ifdef __wasm32__
void Sce_flag_on(sint32 flag);
#else
sint32 Sce_flag_on(sint32 flag);
#endif
void Sce_flag_off(sint32 flag);
#ifdef __wasm32__
// WebAssembly calls require the callee's fixed parameter signature.
void Sound_call(sint16 id, uint32 arg1, uint32 arg2);
#else
void Sound_call(sint32 sound, ...);
#endif
void Moji_window_draw(MOJI_WORK *wp);
sint32 rand(void);
#ifdef __wasm32__
void Camera_return_resume(void);
#else
sint32 Camera_return_resume(void);
#endif
extern uint8 Moji_window_rgb_tbl[][6];
extern uint8 Moji_window_shade_1[];
extern uint8 Moji_window_shade_2[];
extern uint8 Moji_window_shade_3[];
sint32 Calc_degree2(MOJI_POS *pos, PL_SHORT_VECTOR *target);
void Camera_move_set_pause(sint32 *vec, sint32 arg1, sint32 arg2, sint32 arg3);
void Camera_move_set(sint32 *vec, sint32 arg1, sint32 arg2, sint32 arg3);
sint32 Camera_moving(void);
extern MOJI_POS *Message_event_pos;
extern uint8 Message_event[];
extern uint8 Scene_work;
void Cd_subcmd(sint32 arg0, sint32 arg1, sint32 arg2);
sint32 Money_check(sint32 arg0);
#ifdef __wasm32__
void Money_add(sint32 arg0, sint32 arg1, sint32 arg2);
#else
sint32 Money_add(sint32 arg0, sint32 arg1, sint32 arg2);
#endif
void Game_logo_kill(sint32 index);
void Game_logo_set(uint32 arg0, uint32 arg1);

sint32 MojiTaskExec(sint32 arg0, uint8 *script, sint32 arg2);

// Small data ($gp) these functions use.
extern uint8 Moji_item;
extern sint32 Moji_amount;
extern uint32 Moji_time;
extern uint8 Moji_weapon;
extern uint8 Moji_list_top;
extern uint8 *Moji_list_name_tbl[]; // [118] on: what a Moji_list holds, from 1
extern uint32 Moji_flag;
extern uint32 Moji_flag3;
extern uint8 Moji_swap_item;
extern uint32 Draw_stop; // 1: the map, the works and the debug text are not drawn
extern uint8 Moji_list_top_save;
extern uint16 Moji_shop_flag_tbl[];
extern uint8 Moji_shop_count_tbl[];
extern uint16 Shop_stock_price_tbl[];
extern uint16 Shop_life_price_max;
extern uint16 Shop_stock_price_max;
extern uint8 Sce_flag[];
extern uint8 Moji_cursor_1;
extern uint8 Print_page; // only this page of Print text is shown, 0 = all
extern char Moji_next_mark[];
void Print(uint32 flags, const char *fmt, ...);
void Sub_screen_rb_parts_set(void);
void time_to_text(uint32 frames, uint8 *out);
void num2_to_text(uint32 value, uint8 *out);
extern uint16 Shop_item_price_tbl[];
extern uint8 Clear_time_label[];
extern uint16 Weapon_price_tbl[][5][4];
extern uint8 Moji_level_none[];
extern uint8 Moji_level_max[];
extern uint8 Moji_level_label[];
extern uint8 *D_8008CBA0[];
extern uint16 Moji_param_mes_tbl[];
extern uint8 *D_8008CAD0[];
extern uint8 *D_8008CAD4[];
extern sint32 Moji_list_count;
extern uint8 Sce_flag_540[];
uint32 get_le32(uint8 *p);
uint32 Sce_cd_reading(void);
extern sint32 num_started;
extern uint8 Moji_shop_item;
extern uint8 Moji_shop_can_buy;
extern uint32 Moji_num_place_tbl[];
extern uint8 Moji_num_pad_tbl[];
extern uint16 Shop_parts_price_tbl[];
extern uint8 Moji_shop_kind;
extern uint8 D_800987F8;
extern sint32 Moji_cursor;
extern uint32 Moji_timer;

extern uint8 Moji_level_digit; // byte 6 of the Moji_level_label script, written as its own symbol

extern DISP_ENV *Disp_env_ptr;
extern uint8 Moji_window_color_tbl[];
void moji_window_fill_set(MOJI_WORK *wp, sint32 index);
sint32 Moji_cmd_select(MOJI_WORK *wp);
void Moji_text_list_choice(MOJI_WORK *wp);
sint32 Moji_cmd_name_entry(MOJI_WORK *wp);
sint32 Moji_cmd_amount_entry(MOJI_WORK *wp);
void Sub_screen_sort_attack(void);
void Sub_screen_sort_energy(void);
void Sub_screen_sort_range(void);
void Sub_screen_sort_rapid(void);
extern uint8 Moji_list_task;
extern uint8 Moji_list_mes;
extern uint8 Moji_name_char_tbl[];
extern uint8 name_blink;
extern uint8 name_blink_step;
extern uint8 Moji_weapon;
extern uint8 amount_blink;
extern uint8 amount_blink_step;
extern uint32 Moji_amount_input;
typedef sint32 (*MOJI_CMD_FUNC)(MOJI_WORK *);
extern MOJI_CMD_FUNC D_8008A91C[];
// Text opcode table (0x8008ACD4) minus 0x84 entries: indexed by the opcode byte (>= 0x84)
extern MOJI_FUNC D_8008AAC4[];
extern MOJI_FUNC Moji_window_draw_tbl[];
extern RECT Moji_screen_rect[];
extern uint16 Moji_clut_tbl[];
extern uint8 Moji_font_width_tbl[];

#endif
