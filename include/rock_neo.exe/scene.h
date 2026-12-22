#ifndef ROCK_NEO_SCENE_H
#define ROCK_NEO_SCENE_H

#include "common.h"
#include "pad.h"
#include "camera.h"
#include "sce_camera.h"

// Two bytes written one at a time and read back as one halfword
typedef union
{
    sint16 half;
    uint8 byte[2];
} SCENE_HALF_BYTES;

// Script command record (0x14 bytes).
typedef struct
{
    uint8 slot_0;
    uint8 kind_1;
    uint8 value_2;
    uint8 type_3;
    uint8 value_4;
    uint8 reserved05[3];
    uint32 word_8;
    uint32 word_C;
    uint8 reserved10[4];
} SCENE_CMD;

// Slot record returned by slot_alloc.
typedef struct
{
    uint8 flags_0;
    uint8 id_1;
    uint8 kind_2;
    uint8 value_3;
    uint8 handler_4;
    uint8 reserved05;
    uint8 flags_6;
    uint8 reserved07;
    uint8 routine_8;
    uint8 reserved09[3];
    uint32 word_C;
    uint8 reserved10[4];
    uint32 word_14;
    uint16 half_18;
    uint8 reserved1A[2];
    sint32 pos_1C;
    sint32 pos_20;
    sint32 pos_24;
    uint8 reserved28[0x10];
    uint32 word_38;
    uint32 word_3C;
    uint8 reserved40[0x14];
    uint16 half_54;
    uint16 half_56;
    uint16 half_58;
} SCENE_SLOT;

// Position record passed to slot_alloc
typedef struct
{
    sint16 x_0;
    sint16 y_2;
    sint16 z_4;
    sint16 w_6;
} SCENE_POS;

// Script command list: count, then the records.
typedef struct
{
    uint32 count;
    SCENE_CMD *cmds_4;
} SCENE_CMD_LIST;

// Local views: only the fields the scene helpers touch.
typedef struct
{
    uint8 event_on_0; // 1 while an event runs (Sce_event_start)
    uint8 event_no_1; // the event; its scene flag is 0x380 + this (Sce_skip_check)
    uint8 routine_2;
    uint8 routine_3;
    SCENE_CMD *cmds_4;
    uint8 cut_no_8; // script[0] of the line playing
    uint8 sub_no_9; // script[1]: part of the cut
    uint8 work_A;   // the event's own; often 1 = end now, 0x80 = no skipping
    uint8 work_B;   // the event's own
    uint32 work_C;
    uint32 frame_10;       // frames since the script line began (Sce_script_update)
    uint32 frame_total_14; // frames since the scene began
    uint32 cut_frame_18;   // frames since cut_no_8 changed
    uint32 sub_frame_1C;   // frames since cut_no_8 or sub_no_9 changed
    uint8 reserved20[4];
    SCENE_SLOT *slot_24[32];
    uint8 *script_A4;
} SCENE_WORK;

typedef struct
{
    uint8 reserved00[0x50];
    sint8 stage_no;
    sint8 area_no;
    uint8 reserved52;
    uint8 flags_53;
    uint8 reserved54[6];
    sint8 option_5A;
    uint8 reserved5b[5];
    sint16 light;
    uint16 room_loads;
    uint8 flag_64;
    uint8 flag_65;
    uint8 reserved66[2];
    sint16 stage_file;
    sint16 room_file;
    uint8 reserved6c[4];
    sint16 helmet_file;
    sint16 foot_file;
    sint16 weapon_file;
    uint8 reserved76[0xC];
    uint8 flags_82;
} SCENE_GAME_VIEW;

typedef struct
{
    sint32 count;
    uint16 *src;
    uint16 *dst;
} SCENE_COPY;

typedef struct
{
    uint8 reserved00[0x6E];
    sint16 life;
    uint8 reserved70[0x16A - 0x70];
    sint8 helmet;
    uint8 foot_flags;
    uint8 reserved16c[6];
    sint8 part_index;
    uint8 reserved173[0x450 - 0x173];
    uint8 slots_450[3];
    uint8 reserved453;
    uint8 slots_454[0x20];
} SCENE_PLAYER_VIEW;

typedef void (*SCENE_FUNC)(void);
typedef void (*SCENE_WORK_FUNC)(SCENE_WORK *work);

extern SCENE_WORK Scene_work;
extern SCENE_GAME_VIEW Game_work;
extern SCENE_PLAYER_VIEW Player_work;
extern uint8 Sce_flag[];
extern SCENE_FUNC Sce_stage_init_tbl[];
extern uint8 Sound_fade_flags;
extern uint8 Cd_drive_status;
extern uint32 Sce_slot_flag;
extern uint32 Sce_slot_ptr_31[];
extern uint32 Sce_flag_600[];
extern uint32 Room_work;
extern uint32 Room_work_1;
extern uint32 Room_work_2;

extern uint16 Sce_light_tbl[];
void Sce_flag_on(uint32 flag);
void Sce_flag_off(uint32 flag);
#ifdef __wasm32__
void Clut_light_apply(void);
#else
void Clut_light_apply(sint32 arg, sint16 *value);
#endif
void Work_stage_close(void);
void Cd_read_comb(sint32 arg);
extern SCENE_SLOT *Sce_slot_ptr_tbl[];
extern SCENE_FUNC Sce_stage_script_tbl[];
extern SCENE_WORK_FUNC Event_scene_tbl[]; // by scene number: the overlays' stNN_event_SS_run
extern sint8 Room_entry_mode;
extern uint8 Room_entry_stage;
extern uint8 Room_entry_room;
extern sint16 *Sce_stage_file_tbl[];
extern SCENE_COPY Sce_stage_file_def_tbl[];
void Swing_Camera(sint32 arg);
void Cd_seek_file(sint32 index);
extern sint32 Quad_angle_tbl[];
sint32 catan(sint32 x);
extern sint16 Sce_helmet_file_tbl[];
extern sint16 Sce_foot_file_tbl[];
extern sint16 Sce_weapon_file_tbl[];
SCENE_SLOT *Sce_slot_open(SCENE_CMD *cmd);
uint32 Sce_flag_test(uint32 flag);
void sce_stage_file_reset(sint32 arg);

SCENE_SLOT *Open_EM_WORK(void);
SCENE_SLOT *Open_WORK_5A4(void);
SCENE_SLOT *Open_SHL_WORK(void);
SCENE_SLOT *Open_WORK_50(void);
void Camera_pos_set(sint32 *pos, sint16 a, sint16 b, sint16 c);
#ifdef __wasm32__
void Camera_look_at2(sint32 *pos, sint32 *target);
#else
void Camera_look_at2(sint32 *pos, sint32 *pos2, sint32 w, SCENE_CAM *cam);
#endif

typedef void (*SCENE_SLOT_FUNC)(SCENE_SLOT *slot);
// Dispatch tables kept in scratchpad RAM: pointer to an array of pointers to function arrays
#define SCENE_TBL_58 (*(SCENE_SLOT_FUNC ***)0x1F800058)
#define SCENE_TBL_5C (*(SCENE_SLOT_FUNC ***)0x1F80005C)
#define SCENE_TBL_60 (*(SCENE_SLOT_FUNC **)0x1F800060)
#define SCENE_TBL_6C (*(SCENE_SLOT_FUNC **)0x1F80006C)
uint32 Obj_id_class(uint8 id);
void Close_EM_WORK(SCENE_SLOT *slot);

extern uint16 Sce_stage_reverb_tbl[];
extern SCENE_FUNC Sce_slot_tbl_set_tbl[];
extern SCENE_FUNC Sce_room_init_tbl[];
void sce_stage_init(void);
void Sound_reverb_set(uint16 arg);
void Mem_clear(void *a, void *b);
void sce_work_reset(sint32 arg);
void Light_stage_init(void);
void Map_obj_state_load(void);
void Clut_buf_stp_set(void);
extern uint8 *Half_ptr;
extern uint8 Save_sce_flag[];
void Sce_flag_580_init(void);
void Sce_flag_4C0_on(void);
// Hand-written block copy entry inside func_80017618 (not yet in the registry).
void Mem_copy_blocks(void *src, void *dst, sint32 count);
void Draw_dist_far(void);
void Draw_dist_mid(void);
void Draw_dist_near(void);
#define GAME_WORK_CLEAR_174 ((uint32 *)((uint8 *)&Game_work + 0x174))
// Scene_work through its fixed address: GCC gives each access its own lui
// (no shared base register), as the script-step helpers need.
#define SCENE_WORK_FIXED (*(SCENE_WORK *)0x800C4C48)

// Camera_look_at2 as Sce_camera_apply calls it: retail passes only the two vectors.
typedef void (*SCENE_CAM_FUNC)(sint32 *pos, sint32 *target);

// Game_work through its fixed address (same view type). The stage-load helpers read
// stage_no/area_no and value_6A this way, so GCC keeps each access on its own lui and does
// not fold them into the &Game_work register the rest of the function uses.
#define SCENE_GAME_FIXED (*(SCENE_GAME_VIEW *)0x800C1B10)

void Sce_pl_parts_load(void);

#endif
