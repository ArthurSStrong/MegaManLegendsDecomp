#ifndef ROCK_CODE_8006430C_H
#define ROCK_CODE_8006430C_H

#include "common.h"
#include "pad.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "player.h"
#include "room_entry.h"

// Memory card event classes and specs (PsyQ values).
#define SW_CARD      0xF4000001
#define HW_CARD      0xF0000011
#define EV_SP_IOE    0x0004
#define EV_SP_ERROR  0x8000
#define EV_SP_TIMOUT 0x0100
#define EV_SP_NEW    0x2000
#define EV_MD_NOINTR 0x2000

// Memory card / file screen work. Only the fields these helpers touch.
typedef struct MEM_WORK
{
    uint16 value_0;
    uint16 arg_2;
    sint8 mode_4;
    sint8 sub_5;
    sint8 step_6;
    sint8 step_7;
    uint16 pad_8;
    uint16 pad_a;
    sint32 timer_0c;
    sint32 timer_10;
} MEM_WORK;

// Ranking record (16 bytes): the points or time and the holder's three letters (as uint16s).
typedef struct
{
    sint32 score;
    sint32 name_4;
    sint32 name_8;
    sint32 value_c;
} MEM_RECORD;

// The default names of the ranking records (name_4, name_8).
typedef struct
{
    sint32 name_4;
    sint32 name_8;
} MEM_RECORD_INIT;

// Word view of a record: the defaults are copied as words (retail walks a pointer per
// word), while score and value_c are written as fields.
#define MEM_WORDS(x) ((sint32 *)&(x))

// Local view of Game_work: only the fields this file touches.
typedef struct
{
    uint8 reserved00[0xC];
    uint32 play_time;
    uint8 reserved10[4];
    uint32 timer_14;
    uint8 reserved18[4];
    uint32 words_1c[9];
    uint16 halves_40[6];
    uint32 word_4c;
    uint16 value_50;
    uint8 reserved52[8];
    uint8 flag_5a;
    uint8 reserved5b[5];
    sint16 light;
    sint16 room_loads;
    uint32 repair_state;
    uint8 reserved68[0x10];
    uint8 warp_flag;
    sint8 warp_stage_no;
    sint8 warp_area_no;
    uint8 flags_7b;
    uint8 flags_7c;
    uint8 flags_7d;
    uint8 reserved7e[4];
    sint8 flags_82;
    uint8 reserved83;
    MEM_RECORD ranking[15];
} MEM_GAME_VIEW;

typedef sint32 (*MEM_FUNC)(MEM_WORK *wp);

// PsyQ directory entry (libapi); not yet in include/psyq/libapi.h.
struct DIRENTRY
{
    char name[20];
    long attr;
    long size;
    struct DIRENTRY *next;
    long head;
    char system[4];
};

// Status-screen icon (16 bytes). id's low byte is the grid slot (6 per row) and its
// high byte the icon kind; a negative id ends the list.
typedef struct
{
    uint16 id;
    sint16 flag;
    sint16 x;
    sint16 y;
    uint32 uv_clut;
    uint32 wh;
} CODE643_ICON;

typedef struct
{
    uint8 reserved00[5];
    sint8 layer;
    uint8 reserved06[2];
    CODE643_ICON *icons;
} CODE643_ICON_SET;

// Sprite packet in a 40-byte primitive slot.
typedef struct
{
    u_long tag;
    u_long code_rgb;
    u_long xy;
    u_long uv_clut;
    u_long wh;
    uint8 reserved14[0x14];
} CODE643_PRIM;

// Ordering-table head record; the per-layer tags start at +0x70.
typedef struct
{
    uint8 reserved00[0x70];
    u_long layer[8];
} CODE643_OT;

#define CODE643_PRIM_PTR (*(CODE643_PRIM **)0x1F800070)

extern CODE643_OT *Disp_env_ptr;
sint32 Sce_flag_test(sint32 flag);

extern MEM_GAME_VIEW Game_work;
extern uint8 Room_entry_fade_in;
// The memory card work (MEM_WORK, 0x14 bytes) starts here; retail reaches its first
// halfword through $gp, so this file owns it as a small object.
extern uint16 Card_work;        // nonzero while the screen runs
extern sint16 Card_work_save;   // arg_2: 0 to load, else to save
extern sint8 Card_work_mode;    // mode_4, the index into Card_screen_tbl
extern uint16 Card_work_pad[2]; // pad 1: held, pressed
extern MEM_FUNC Card_screen_tbl[];
extern MEM_FUNC Card_sub_tbl[];
extern char *Card_path_tbl[]; // "bu00:" and "bu10:", by port
// Words of Sce_flag (flags 0x580-0x5FF), set for a new game by Sce_flag_580_init.
extern sint32 Sce_flag_580;
extern sint32 Sce_flag_5A0;
extern sint32 Sce_flag_5C0;
extern sint32 Sce_flag_5E0;

// The sector card_new_clear writes over the card's block 0, and its second byte.
extern uint8 Card_clear_buf[];
extern uint8 Card_clear_buf_1;
// The save file's icon: 0x80 bytes of 4-bit pixels and its CLUT.
extern uint8 Card_icon_pixel[];
extern uint8 Card_icon_clut[];

// Memory card event descriptors (small data owned by this file in retail).
extern sint32 card_sw_ev_ioe;
extern sint32 card_sw_ev_error;
extern sint32 card_sw_ev_timeout;
extern sint32 card_sw_ev_new;
extern sint32 card_hw_ev_ioe;
extern sint32 card_hw_ev_error;
extern sint32 card_hw_ev_timeout;
extern sint32 card_hw_ev_new;

long TestEvent(long event);
void func_8007FC88(long val);
void func_8007FCE0(void);
void _bu_init(void);
void MojiTaskKill(void);
#ifdef __wasm32__
// WebAssembly calls require the callee's fixed parameter signature.
void Sound_call(sint16 id, uint32 arg1, uint32 arg2);
#else
void Sound_call(sint32 sound, ...);
#endif
void save_image_make(void);
sint32 rand(void);
void save_image_sum_set(void);
sint32 save_image_sum_check(void);
sint32 MojiTaskExec(sint32 arg0, uint8 *script, sint32 arg2);
extern uint32 Moji_flag;
// Message script pointers for the memory card screens.
extern uint8 *Card_mes_no_data;
extern uint8 *Card_mes_load_full;
extern uint8 *Card_mes_save_title;
extern uint8 *Card_mes_save_port;
extern uint8 *Card_mes_save_port_sel;
extern uint8 *Card_mes_port_tbl[];
extern uint8 *Card_mes_no_card;
extern uint8 *Card_mes_checking;
extern uint8 *Card_mes_save_full;
extern uint8 *Card_mes_file_list;
extern uint8 *Card_mes_file;
extern uint8 *Card_mes_save_ask;
extern uint8 *Card_mes_saving;
extern uint8 *Card_mes_save_ok;
extern uint8 *Card_mes_save_error;
extern uint8 *Card_mes_bad_data;
extern uint8 *Card_mes_load_ask;
extern uint8 *Card_mes_loading;
extern uint8 *Card_mes_load_ok;
extern uint8 *Card_mes_load_error;
extern uint8 *Card_mes_format_ask;
extern uint8 *Card_mes_formatting;
extern uint8 *Card_mes_format_ok;
extern uint8 *Card_mes_format_error;
extern uint8 *Card_mes_unformatted;
extern uint8 *Card_mes_load_title;
extern uint8 *Card_mes_load_port;
extern uint8 *Card_mes_load_port_sel;
extern uint8 Card_port;             // the port picked (0 or 1)
extern uint8 Card_label_no_data[];  // place name shown for a missing file
extern uint8 Card_label_bad_data[]; // place name shown for an unreadable file
extern char *Card_file_name_tbl[];  // the five save files' names
extern sint16 card_format_choice;   // the answer to Card_mes_format_ask (0: yes)
extern uint8 Card_file_no;          // the save file picked (0-4)
// Shift-JIS digits, and the end of Card_title they fill: the file number, then the play time.
extern uint16 Sjis_digit_tbl[];
extern uint16 Card_title_no[];
struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
struct DIRENTRY *nextfile(struct DIRENTRY *dir);
sint32 _card_info(sint32 chan);
sint32 format(char *path);
sint32 _new_card(void);
sint32 _card_write(sint32 chan, sint32 block, uint8 *buf);
void card_hw_event_clear(void);
void card_sw_event_clear(void);
sint32 _card_clear(sint32 chan);
sint32 _card_load(sint32 chan);
uint32 card_free_blocks(sint32 port);
sint32 VSync(sint32 mode);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
sint32 open(char *name, sint32 flags);
sint32 read(sint32 fd, void *buf, uint32 size);
sint32 close(sint32 fd);
sint32 write(sint32 fd, void *buf, uint32 size);
sint32 card_hw_event_wait(void);
void card_slots_init(void);
sint32 Card_screen_load(MEM_WORK *wp);
sint32 Card_screen_save(MEM_WORK *wp);
void Sce_flag_on(sint32 flag);
// Save slot buffer (0x180 bytes)
typedef struct
{
    uint8 reserved00[0x100];
    uint8 index_100;
    uint8 time_text_101[8];
    uint8 status_109;
    uint8 reserved10A[0x76];
} MEM_SLOT;

extern MEM_SLOT Card_slot_tbl[5]; // the start of each save file
// Save image buffer (0x1F00 bytes): the CD sector buffer, declared as bytes as in
// cd_local.h and viewed here as a slot header and as words.
extern uint8 Cd_ring_buf[];
#define MEM_SAVE       (*(MEM_SLOT *)Cd_ring_buf)
#define MEM_SAVE_WORDS ((uint32 *)Cd_ring_buf)

// Save-image checksum over words [first, seed): a rotated sum and two keyed sums,
// alternating by word index; save[seed] holds the key.
#define MEM_SUM_BLOCK(first, seed)                                                                 \
    for (i = 0; i < 3; i++)                                                                        \
    {                                                                                              \
        sum[i] = 0;                                                                                \
    }                                                                                              \
    for (i = (first); i < (seed); i++)                                                             \
    {                                                                                              \
        w = save[i];                                                                               \
        sum[0] += (w << 16) | (w >> 16);                                                           \
        if (i & 1)                                                                                 \
        {                                                                                          \
            sum[1] += w ^ (save[(seed)] + i);                                                      \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            sum[2] += w ^ (save[(seed)] + i);                                                      \
        }                                                                                          \
    }
// Where the file messages hold each file's place name and play time ([5]: Card_mes_file).
extern uint8 *Card_label_place_tbl[];
extern uint8 *Card_label_time_tbl[];
extern uint8 Stage_name_tbl[][13];  // place names in the message font, by stage
extern uint8 Card_file_no_tbl[];    // font digits from 1 on (Moji_digit_tbl + 1)
extern uint8 Card_label_no_time[];  // the play time shown for a missing file
extern uint8 Card_title[];          // the save file's Shift-JIS title
extern uint8 Moji_digit_tbl[];      // the message font's digits
// The texts "hh:mm:ss" (each starts at its label), and the play time's digits as numbers.
extern uint8 Clear_time_label;
extern uint8 Clear_time_hour_1;
extern uint8 Clear_time_min_10;
extern uint8 Clear_time_min_1;
extern uint8 Clear_time_sec_10;
extern uint8 Clear_time_sec_1;
extern uint8 Play_time_label;
extern uint8 Play_time_hour_1;
extern uint8 Play_time_min_10;
extern uint8 Play_time_min_1;
extern uint8 Play_time_sec_10;
extern uint8 Play_time_sec_1;
extern sint8 Play_time_num_hour_10;
extern sint8 Play_time_num_hour_1;
extern sint8 Play_time_num_min_10;
extern sint8 Play_time_num_min_1;
extern sint8 Play_time_num_sec_10;
extern sint8 Play_time_num_sec_1;
typedef struct
{
    uint8 b[8];
} MEM_BYTES8;
// Save image layout (0x1F00 bytes at Cd_ring_buf), as save_image_make fills it.
typedef struct
{
    uint8 reserved000[0x101];
    uint8 time_text_101[8];
    uint8 reserved109[0x1F];
    uint32 gw_10;
    uint32 gw_14;
    uint16 gw_18;
    uint16 gw_1a;
    uint8 reserved134[0x4C];
    uint32 gw_0c;
    uint32 gw_1c[3];
    uint32 gw_4c;
    uint8 gw_50[4];
    uint8 gw_54[3];
    uint8 reserved19b;
    uint8 gw_58[4];
    uint8 reserved1a0[0x20];
    MEM_BYTES8 pl_position;
    uint16 pl_56;
    uint8 reserved1ca[2];
    uint16 pl_6e;
    uint16 pl_b0;
    uint16 gw_60;
    uint16 gw_62;
    uint8 pl_16a[3];
    uint8 reserved1d7;
    uint8 pl_170[4];
    uint8 pl_44c;
    uint8 reserved1dd;
    uint8 pl_44e[2];
    uint32 gw_64;
    uint8 reserved1e4[0x1C];
    uint8 gw_7c[2];
    uint8 reserved202[2];
    uint8 gw_78[4];
    uint32 pl_450;
    uint8 pl_454[0x20];
    uint8 pl_4f4[0x100];
    uint8 reserved32c[0x54];
    uint8 sce_flag[0x100];
    uint8 block_480[0xE00];
    uint8 block_1280[0xA00];
    uint8 pl_474[0x80];
    uint32 gw_28[6];
    uint16 gw_40[6];
    uint8 reserved1d24[0x1C];
    MEM_RECORD records[15];
    uint8 reserved1e30[0xD0];
} MEM_IMAGE;

// Byte, halfword and word access at an offset from a work pointer (fields the local
// views don't name).
#define MEM_B(p, off) (((uint8 *)(p))[off])
#define MEM_H(p, off) (*(uint16 *)((uint8 *)(p) + (off)))
#define MEM_W(p, off) (*(uint32 *)((uint8 *)(p) + (off)))

// Save_*: fields of the save image (MEM_IMAGE in Cd_ring_buf), read back by Game_work_load.
extern uint8 Save_label_stage; // the stage whose name the file list shows
extern uint8 Sce_flag[];
extern uint32 Map_obj_state[][0x80];
extern sint32 Automap_visited[0x280];
void card_header_set(uint8 *buf, uint8 *src);
void save_title_set(void);
void Map_obj_state_save(void);
extern uint32 D_800B5ED8;
extern uint32 Save_clear_time; // play time when the game was last cleared
extern uint16 Save_clear_count; // times cleared
extern uint16 Save_fast_clear; // 1 once cleared within 3 hours or on hard
extern uint32 Save_play_time;
extern uint32 Save_money;
extern uint32 D_800B5F38;
extern uint32 D_800B5F3C;
extern uint32 D_800B5F40;
extern uint32 Save_repair_paid_0;
extern uint32 Save_repair_paid_1;
extern uint32 Save_repair_paid_2;
extern uint32 Save_repair_paid_3;
extern uint32 Save_repair_paid_4;
extern uint32 Save_repair_paid_5;
extern uint16 D_800B7AC8;
extern uint16 D_800B7ACA;
extern uint16 D_800B7ACC;
extern uint16 D_800B7ACE;
extern uint16 D_800B7AD0;
extern uint16 D_800B7AD2;
extern uint16 Save_light; // value_60 (Sce_light_add)
extern uint16 Save_room_loads; // counts Sce_stage_load calls
extern uint16 Save_pl_rot;
extern uint32 Save_repair_state; // repair_state: repair flags and counters
extern uint8 Save_stage_no;
extern uint8 Save_area_no;
extern uint8 Save_sce_no;
extern uint8 Save_sce_next; // flags_53: the scenario number for the next room
extern uint8 Save_key_type;
extern uint8 Save_view_type;
extern uint8 Save_lock_off;
extern uint8 Save_sound_mono;
extern uint8 Save_automap_off;
extern uint8 Save_skip_on; // flag_5a: scenes can be skipped
extern uint8 Save_difficulty;
extern uint8 Save_life_stock; // flags_7c: energy stored in key item 0
extern uint8 Save_life_stock_max;
extern uint8 Save_support_on; // the support car is parked in Save_support_stage/_room
extern uint8 Save_support_stage;
extern uint8 Save_support_room;
extern uint8 D_800B5FB7;
extern MEM_BYTES8 Save_pl_position;
extern MEM_BYTES8 Room_entry_dest_x;
extern uint8 Room_entry_stage;
extern uint8 Room_entry_room;
extern uint8 Room_entry_flags;
extern sint16 Room_entry_rot;
#define MEM_GWB(off) (*((uint8 *)&Game_work + (off)))
sint32 card_sw_event_wait(void);
// Default rankings, three entries each: ST05's three races (times), ST08's shooting game
// (scores) and rock game (times), and the names kept with them.
extern sint32 Ranking_race_time_tbl[9];
extern MEM_RECORD_INIT Ranking_race_name_tbl[9];
extern sint32 Ranking_shooting_score_tbl[3];
extern sint32 Ranking_rock_time_tbl[3];
extern MEM_RECORD_INIT Ranking_game_name_tbl[6];
extern MEM_RECORD Save_ranking_tbl[15];
// Hand-written 16-byte block copy in asm_fastmem.s.
void Mem_copy_blocks16(void *src, void *dst, sint32 count);
// Entry tables chosen by difficulty (CODE456_ENTRY * in code_800456d8.h, which this file
// can't include: its Game_work type differs).
extern void **Em_param_tbl;
extern void **Work_5A4_param_tbl;
extern void **Shl_param_tbl;
extern void **Work_50_param_tbl;
extern void *Em_param_normal_tbl[];
extern void *Work_5A4_param_normal_tbl[];
extern void *Shl_param_normal_tbl[];
extern void *Work_50_param_normal_tbl[];
extern void *Em_param_hard_tbl[];
extern void *Work_5A4_param_hard_tbl[];
extern void *Shl_param_hard_tbl[];
extern void *Work_50_param_hard_tbl[];
sint32 card_check(sint32 port);
sint32 card_info_get(sint32 port);
sint32 card_format(sint32 port);

#endif // ROCK_CODE_8006430C_H
