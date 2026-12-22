#ifndef ST11_H
#define ST11_H

#include "common.h"
#include "stage_common/stage.h"

extern STAGE_OBJ_FUNC st11_shl02_move_tbl[];
extern STAGE_SLOT_FUNC *st11_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st11_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st11_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st11_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st11_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st11_w50_kind_tbl[];
void st11_shl02_move(STAGE_OBJ *wp);
void st11_slot_tbl_set(void);

extern uint8 st11_room0_script_1_list[];
extern uint8 st11_room0_list[];
extern uint8 st11_room0_script_8_list[];
extern uint8 st11_room0_script_9_list[];
extern uint8 st11_room0_script_10_list[];
extern uint8 st11_exit_lock_ids[];
extern uint8 st11_shl02_box[];
extern uint8 st11_first_script_slots_0[];

void Sce_slot_open_list(uint8 *);
void st11_room0_script_1(STAGE_ROOM *wp);

void st11_room0_script_6(STAGE_ROOM *wp);

void st11_room0_script_8(STAGE_ROOM *wp);

void st11_room0_script_9(STAGE_ROOM *wp);

void st11_room0_script_10(STAGE_ROOM *wp);

void st11_room0_script_2(STAGE_ROOM *wp);

void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);
extern uint8 st11_exit_lock_tbl[][8];
extern STAGE_ROOM_FUNC st11_first_script_tbl[];
extern STAGE_ROOM_FUNC *st11_room_script_tbl[];
void Sce_slot_open_keep(void *entry);
extern uint8 st11_first_script_slots_1[];
void st11_room_reset(void);
void st11_room_script(void);
sint32 st11_first_script(void);

extern void *st11_room_layer_tbl[];       // model table by room
extern void *st11_room_exit_tbl[];       // exit list by room
extern void *st11_room_spawn_tbl[];       // spawn list by room
extern uint8 st11_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st11_room_shade_tbl[][8];    // by st11_room_shade_idx[room]
extern sint32 st11_room_shade_idx[];
void st11_shl02_main(STAGE_SHOT *wp);
void st11_shl02_atari_set(STAGE_SHOT *wp);
void st11_shl02_hit_effect_set(STAGE_SHOT *wp, sint32 arg);

// A copy of the special-weapon shot from r3_shl02 (its SHL_WORK) at 0x80112874: an object slot
// with ROCK_NEO's generic layout up to 0x88, then a model's draw data.
typedef struct
{
    sint8 flags_0;   // 00
    uint8 work_id_1; // 01
    uint8 kind_2;    // 02
    uint8 type_3;    // 03: 0x40 set for a shot fired by another object
    uint8 reserved04[2];
    uint8 flags_6; // 06
    uint8 reserved07;
    uint8 routine_0; // 08
    uint8 routine_1; // 09
    uint8 mode_a;    // 0A
    uint8 timer_b;   // 0B
    sint8 index_c;   // 0C
    sint8 bit_d;     // 0D
    uint8 reserved0e[6];
    STCOM_SVECTOR pos;           // 14
    STAGE_FIXED_VECTOR fpos;     // 1C
    STCOM_SVECTOR old_pos;       // 2C
    STAGE_FIXED_VECTOR old_fpos; // 34
    STCOM_SVECTOR vel;           // 44
    sint16 ax, ay, az;           // 4C
    uint8 reserved52[0x12];
    sint16 rot_y; // 64
    sint16 rot_x; // 66
    uint8 reserved68[0x10];
    sint16 *box_78; // 78
    sint16 hit_7c;  // 7C
    uint8 reserved7e[0xE];
    STCOM_MATRIX mtx_8c; // 8C
    STCOM_SVECTOR mpos;  // AC: the model's position
    uint32 color_b4;     // B4
    uint8 reservedb8[0xC];
    uint32 col_c4; // C4: hit accumulator (Set_Atari2)
    uint32 col_c8; // C8
} ST11_SHL;

// Player_work's signed bytes past STCOM_PL_WORK's fields.
#define ST11_PL_SBYTE(offset) (*((sint8 *)&Player_work + (offset)))

void Homing_target_clear(sint32 bit);
sint16 Camera_pitch_get(void);
sint32 Player_weapon_dist_calc(void *player, sint32 arg);
void st11_shl02_init(ST11_SHL *wp);

#endif // ST11_H
