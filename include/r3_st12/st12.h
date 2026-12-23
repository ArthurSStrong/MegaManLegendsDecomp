#ifndef ST12_H
#define ST12_H

#include "common.h"
#include "stage_common/stage.h"

// A matrix whose identity setup writes it as eight words.
typedef union
{
    STCOM_MATRIX m;
    sint32 words[8];
} ST12_MATRIX;

#define ST12_IDENTITY(mw)                                                                          \
    ((mw)->words[0] = 0x1000, (mw)->words[1] = 0, (mw)->words[2] = 0x1000, (mw)->words[3] = 0,     \
     (mw)->words[4] = 0x1000, (mw)->words[5] = 0, (mw)->words[6] = 0, (mw)->words[7] = 0)

// A 0x50-byte slot (Open_WORK_50) as this stage's objects use it (STCOM21_WORK's layout).
typedef struct ST12_OBJ50 ST12_OBJ50;
typedef void (*ST12_OBJ50_FUNC)(ST12_OBJ50 *wp);

struct ST12_OBJ50
{
    uint8 flags_0;         // 00
    uint8 reserved01;      // 01
    uint8 kind_2;          // 02
    uint8 variant_3;       // 03
    uint8 reserved04[4];   // 04
    uint8 routine_0;       // 08
    uint8 routine_1;       // 09
    uint8 routine_2;       // 0A
    uint8 reserved0B;      // 0B
    sint16 value_C;        // 0C
    uint8 reserved0E[2];   // 0E
    void *model_10;        // 10
    uint8 reserved14[4];   // 14
    ST12_MATRIX matrix;    // 18
    STCOM_SVECTOR pos_38;  // 38
    uint32 color_40;       // 40
    uint8 reserved44[0xC]; // 44
};

extern STAGE_SLOT_FUNC *st12_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st12_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st12_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st12_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st12_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st12_w50_kind_tbl[];
void st12_slot_tbl_set(void);
void st12_event_step_call(STAGE_ROOM_WORK *wp);

void st12_entry_set(uint8 arg0);

void st12_event_script_step_7(STAGE_ROOM *wp);

void st12_event_script_step_6(STAGE_ROOM *wp);

void st12_event_script_step_5(STAGE_ROOM *wp);

void st12_event_script_step_2(STAGE_ROOM *wp);

extern uint8 st12_room0_script_2_list[];
extern uint8 st12_room0_list[];
extern uint8 st12_room0_script_8_list[];
extern uint8 st12_room0_script_9_list[];
extern uint8 st12_room0_script_10_list[];
extern uint8 st12_first_script_slots[];

void Sce_slot_open_list(uint8 *);
void st12_room0_script_6(STAGE_ROOM *wp);

void st12_room0_script_2(STAGE_ROOM *wp);

extern STAGE_ROOM_FUNC st12_first_script_tbl[]; // room scripts by room (scene flag 0x1FF clear)
extern STAGE_ROOM_FUNC *st12_room_script_tbl[]; // room scripts by script set, then room
void Sce_slot_open_keep(void *entry);
extern STCOM_SVECTOR st12_event_script_unused_swap_cells[];
extern uint32 st12_event_script_unused_swap_models[];
sint32 Scr_map_cell_get(sint32 a0, STCOM_SVECTOR *pos);
uint32 Map_obj_model_swap(sint32 idx, uint32 key);
extern uint8 st12_event_camera[];
extern STAGE_ROOM2_FUNC st12_event_script[];
extern STAGE_SCRIPT_ENTRY st12_event_slot_tbl[];
void st12_room_reset(void);
void st12_room_script(void);
sint32 st12_first_script(void);
void st12_event_script_step_1(STAGE_ROOM *wp);
void st12_event_script_step_unused(STAGE_ROOM *wp);
void st12_event_init(STAGE_ROOM *wp);

extern STCOM_SVECTOR st12_room0_swap_cells[];
extern uint32 st12_room0_swap_models[];
sint32 Scr_cell_get(STCOM_SVECTOR *pos);
void Sce_slot_close(sint32 arg);
void st12_room0_script_8(STAGE_ROOM_WORK *wp);

void st12_room0_script_9(STAGE_ROOM_WORK *wp);

void st12_room0_script_10(STAGE_ROOM_WORK *wp);

void st12_room0_script_0(STAGE_ROOM_WORK *wp);
extern sint32 st12_w50_20_rot_y_tbl[];          // y rotation by variant_3 (st12_w50_20_move)
extern ST12_OBJ50_FUNC st12_w50_20_action_tbl[]; // routine_1 handlers (st12_w50_20_move)
STCOM_MATRIX *MulMatrix(STCOM_MATRIX *m0, STCOM_MATRIX *m1);
extern void *st12_room_layer_tbl[];       // model table by room
extern void *st12_room_exit_tbl[];       // exit list by room
extern void *st12_room_spawn_tbl[];       // spawn list by room
extern uint8 st12_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st12_room_shade_tbl[][8];    // by st12_room_shade_idx[room]
extern sint32 st12_room_shade_idx[];
// The circle a ST12_ORBITER runs round (+0xCC).
typedef struct
{
    sint16 x_0;         // CC: center
    sint16 y_2;         // CE
    sint16 z_4;         // D0
    sint16 speed_6;     // D2: added to the angle every frame
    sint16 angle_8;     // D4
    uint8 reservedA[2]; // D6
    sint32 radius_C;    // D8
} ST12_ORBIT;

// A 0x10C-byte slot (Open_SHL_WORK) whose model runs round a circle (st12_orbit_move).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 reserved01[7];                    // 01
    uint8 routine_0;                        // 08
    uint8 reserved09[3];                    // 09
    sint8 value_C;                          // 0C: nonzero: Model_work_init2 sets it up
    sint8 radius_D;                         // 0D: radius / 10
    sint8 speed_E;                          // 0E
    sint8 reverse_F;                        // 0F: runs the other way round
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    uint8 reserved44[0x10];                 // 44
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    uint8 reserved64[0x28];                 // 64
    STCOM_MATRIX matrix;                    // 8C
    STCOM_SVECTOR position_AC;              // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[0x14];                 // B8
    ST12_ORBIT orbit;                       // CC
    uint8 reservedDC[0x30];                 // DC
} ST12_ORBITER;

void st12_orbit_move(ST12_ORBITER *wp);

#endif // ST12_H
