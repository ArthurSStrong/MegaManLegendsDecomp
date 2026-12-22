#ifndef SUP_H
#define SUP_H

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

// The SUPPORT module (r3_sup.bin in SUPPORT.BIN and SUPPORT2.BIN), loaded at 0x801D8000.

// Work areas loaded with the module, outside the code chunk, by their fixed addresses.
typedef struct
{
    uint32 value_0;  // 00
    uint32 value_4;  // 04
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 routine_2; // 0A
    uint8 routine_3; // 0B
    uint8 reserved0c[8];
    SVECTOR pos;     // 14
    VECTOR fpos;     // 1C
    SVECTOR old_pos; // 2C
    VECTOR old_fpos; // 34
    uint8 reserved44[0x10];
    SVECTOR rot; // 54
    uint8 reserved5c[0xFC];
    uint32 value_158; // 158
    uint32 value_15c; // 15C
} SUP_OBJ;

// Sprite effects, 40 of them from 0x801EF000 (stride 0x50).
typedef struct
{
    uint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 value_2;   // 02
    uint8 value_3;   // 03
    uint8 reserved04[4];
    union
    {
        uint8 b[4];
        uint32 w;
    } routine; // 08
    uint8 reserved0c[8];
    uint8 *model_14; // 14: start of the object Obj_model_draw draws
    union
    {
        MATRIX m;
        sint32 w[8];
    } mtx;           // 18
    SVECTOR pos;     // 38
    uint32 color_40; // 40
    uint8 reserved44[0xC];
} SUP_SPR;

#define SUP_SPR_TBL ((SUP_SPR *)0x801EF000)

#define SUP_OBJ_0 ((SUP_OBJ *)0x801EE000)
#define SUP_OBJ_1 ((SUP_OBJ *)0x801EE800)

typedef void (*SUP_FUNC)(void);
typedef void (*SUP_OBJ_FUNC)(SUP_OBJ *op);

// The module's state (0xA4 bytes at 0x801DC208; sup_init clears the first 0xA0).
typedef struct
{
    uint8 routine_0; // 00
    uint8 routine_1; // 01
    uint8 routine_2; // 02
    uint8 routine_3; // 03
    uint8 reserved04[4];
    sint16 result_08;     // 08
    sint16 timer_0a;      // 0A
    VECTOR cam_pos_0c;    // 0C
    sint32 cam_dist_1c;   // 1C
    sint32 cam_rot_20;    // 20
    sint32 cam_pitch_24;  // 24
    VECTOR from_pos_28;   // 28
    sint32 from_dist_38;  // 38
    sint32 from_rot_3c;   // 3C
    sint32 from_pitch_40; // 40
    sint32 goal_x_44;     // 44
    sint32 goal_y_48;     // 48
    sint32 goal_z_4c;     // 4C
    uint8 reserved50[4];
    sint32 goal_dist_54;  // 54
    sint32 goal_rot_58;   // 58
    sint32 goal_pitch_5c; // 5C
    sint32 weapon_60;     // 60
    sint16 panel_x_64;    // 64
    uint16 panel_y_66;    // 66
    VECTOR scale_68;      // 68: scale of every sprite's matrix
    VECTOR scale_78;      // 78: scale of the selected part's model
    SVECTOR rot_88;       // 88: rotation of the selected part's model
    sint16 menu_state_90; // 90
    sint16 scroll_dir_92; // 92
    sint16 anim_94;       // 94
    sint16 stat_no_96;    // 96
    sint32 price_98;      // 98
    sint16 redraw_9c;     // 9C
    uint8 reserved9e[2];
    uint8 result_next_a0; // A0: not cleared by sup_init
    sint8 count_a1;       // A1: countdown in sup_develop_run
    sint8 found_a2;       // A2: sup_develop_check's result
    uint8 reserveda3;
} SUP_WORK;

// sup_work.value_60 as a scalar of its own: sup_weapon_equip_select reaches it by symbol each
// time.
extern sint32 sup_weapon_cursor;
// sup_work.anim_94 as a scalar of its own: sup_develop_run's case 5 stores it by symbol, which
// lets the following routine_3 increment keep its address register.
#ifdef PORT
#define D_801DC29C (sup_work.anim_94)
#else
extern sint16 D_801DC29C;
#endif

// The module's own globals (its .data).
extern SUP_FUNC sup_tbl[];        // sup_work.routine_0 handlers
extern SUP_OBJ_FUNC sup_obj0_tbl[]; // SUP_OBJ_0 routine_0 handlers
extern SUP_OBJ_FUNC sup_obj1_tbl[]; // SUP_OBJ_1 routine_0 handlers
extern SUP_WORK sup_work;

// ROCK_NEO.EXE.
// The current drawing buffer, as far as its ordering-table link.
typedef struct
{
    uint8 reserved00[0x78];
    u_long ot_78; // 78
    uint8 reserved7c[4];
    u_long tag; // 80
} SUP_LINK;

#define SUP_DISPLAY_INDEX (*(uint8 *)0x1F800000)
#define SUP_SCRATCH_02    (*(uint16 *)0x1F800002)
#define SUP_OT            (*(u_long **)0x1F80003C)
#define SUP_PACKET_PTR    ((POLY_FT4 **)0x1F800070)

// Game_work, as this module reads it.
typedef struct
{
    uint8 reserved00[0x50];
    union
    {
        struct
        {
            sint8 stage;
            sint8 room;
        } b;
        uint16 h;
    } area_50; // 50
    uint8 reserved52[0x27];
    uint8 stage_79; // 79
    uint8 room_7a;  // 7A
} SUP_GAME;

// Player_work, as this module sets it.
typedef struct
{
    uint8 reserved00[0x14];
    SVECTOR pos;     // 14
    VECTOR fpos;     // 1C
    SVECTOR old_pos; // 2C
    VECTOR old_fpos; // 34
    uint8 reserved44[0x10];
    SVECTOR rot;     // 54
    SVECTOR old_rot; // 5C
    uint8 reserved64[0x10];
    uint8 air_flag;     // 74
    uint8 air_flag_old; // 75
    uint8 value_76;     // 76
    uint8 value_77;     // 77
    uint8 reserved78[0xF8];
    sint8 weapon_right_no;   // 170
    uint8 weapon_left_no;    // 171
    sint8 part_index;        // 172
    uint8 weapon_left_equip; // 173
    uint8 reserved174[0x2DA];
    sint8 weapon_mode;     // 44E
    uint8 weapon_right_on; // 44F
    uint8 reserved450[0xA4];
    uint8 level_4f4[32][8]; // 4F4: part levels, eight per part kind
} SUP_PLAYER;

extern SUP_PLAYER Player_work;

extern SUP_GAME Game_work;
extern sint32 Moji_flag;
extern uint8 Sound_fade_flags;
extern sint16 Fade_busy;
// Joy1, as this module reads it.
typedef struct
{
    uint8 reserved00[0x26];
    uint16 held;     // 26
    uint16 previous; // 28
    uint16 pressed;  // 2A
} SUP_PAD;

extern SUP_PAD Joy1;
extern uint16 Weapon_price_tbl[]; // prices: [(kind * 5 + part) * 4 + level]
extern uint32 Sound_flags;
extern uint8 Room_entry_stage;
extern uint8 Room_entry_room;
extern uint32 Ot_buf[][0x1000];
extern SUP_LINK *Disp_env_ptr;
extern uint32 sup_menu_tbl[]; // routine word by Moji_flag
// Scenario flag combinations (flags 0x500 + n) and the flag (0x2F4 + n) they set.
typedef struct
{
    uint8 b[4];
} SUP_KEY;

typedef struct
{
    SUP_KEY key;
    sint32 flag;
} SUP_COMBO;

extern SUP_COMBO sup_develop_tbl[];

extern sint16 Sin_tbl[];         // sine table
extern uint8 Weapon_bar_tbl[][5][4]; // part values: [kind][part][level]
extern uint8 sup_weapon_uv_tbl[][2]; // texture u, v by slot

// Camera offsets for sup_cam_set.
typedef struct
{
    sint16 x_0, y_2, z_4, dist_6, rot_8, pitch_a;
} SUP_CAM;

extern SUP_CAM sup_cam_tbl[];
extern SVECTOR sup_pl_pos_tbl[];
extern SVECTOR sup_sprite_pos_tbl[];         // sprite positions; pad holds value_3
extern uint16 sup_weapon_slot_tbl[];          // the slot of the equipped weapon (part_index)
extern uint16 sup_weapon_tbl[];               // weapon of each slot (flag 0x4C0 + id: available)
extern uint8 sup_weapon_msg_tbl[][2];         // message by slot
extern uint8 sup_weapon_stat_1_msg_tbl[];     // message of upgrade row 1, by slot
extern uint8 sup_weapon_stat_4_msg_tbl[];     // message of upgrade row 4, by slot
extern sint8 sup_pl_pos_index_tbl[];          // sup_pl_pos_tbl entry by Game_work.stage_no

sint32 MojiTaskExec(sint32 arg0, uint8 *script, sint32 arg2);
void MojiTaskKill(void);
uint32 Sce_flag_test(uint32 flag);
void Sce_flag_off(uint32 flag);
void Sce_flag_on(uint32 flag);
sint32 Card_screen_exec(sint32 arg);
void Sound_call(sint32 sound, ...);
void Sound_se_stop_all(void);
void Sound_seq_stop_all(void);
void Sound_fade_wait(void);
void Fade_start(sint32 arg);
void Sound_fade_start(sint32 arg);
void Sound_bgm_change_check(void);
void Sce_stage_load(void);
void Sce_room_load(void);
void Sce_pl_parts_load(void);
void Model_work_init3(void *obj, void *arg);
void Player_weapon_refill(void);
void Model_work_init(void *obj, void *arg);

void Mem_clear(void *start, void *end);
void Map_draw_near_cam(void *vec, sint32 arg1, sint32 arg2, sint32 arg3);
void Obj_parts_draw2(void *rec);
void EM_Char_Set(void *obj, sint32 anim, sint32 arg);
void EM_Char_Move(void *obj);
void Money_add(sint32 arg0, sint32 arg1, sint32 arg2);
void Obj_model_draw(void *obj, uint32 flags);

// Moji scripts loaded with the module.
#define SUP_SCRIPT ((uint8 *)0x801E4000)

// This module.
void sup_map_draw(void);
void sup_pl_pos_set(sint32 arg);
void sup_develop_run(void);
void sup_weapon_list_open(void);
void sup_weapon_equip_draw(void);
void sup_weapon_equip_select(void);
sint32 Cd_read_sync2(void);
void sup_talk_chat(void);
void sup_weapon(void);
void sup_develop(void);
void sup_move(void);
void sup_cam_move(void);
void sup_save_card(void);
void sup_move_load(void);
void Map_obj_state_save(void);
void Moji_task_kill(sint32 arg);
void Moji_amount_set(sint32 price);
void Moji_weapon_set(sint32 kind);
void Obj_work_flag_change(sint32 a0, sint32 a1);
sint32 Money_check(sint32 amount);
void sup_weapon_equip(void);
void sup_weapon_upgrade(void);
sint32 sup_develop_check(void);
void sup_objs_draw(void);
void sup_obj0_run(void);
void sup_obj1_run(void);
void sup_draw(void);
void sup_weapon_list_draw(void);
void sup_weapon_upgrade_select(void);
void sup_weapon_upgrade_stat(void);
void sup_weapon_upgrade_draw(void);
void sup_weapon_bar_draw(sint32 w, sint32 y, sint32 v);

#endif // SUP_H
