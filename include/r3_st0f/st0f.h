#ifndef ST0F_H
#define ST0F_H

#include "common.h"
#include "stage_common/stage.h"

// A 0x3C0-byte work slot as this stage's objects use it (STAGE_OBJ, with more fields named).
typedef struct ST0F_OBJ ST0F_OBJ;
typedef void (*ST0F_OBJ_FUNC)(ST0F_OBJ *wp);

// The block at +0x348 of ST0F_OBJ.
typedef struct
{
    sint16 angle_0;         // 348: the facing to turn back to
    uint8 reserved02[0x76]; // 34A
} ST0F_CTL;

// A scene slot as Sce_slot_open_keep returns it (ROCK_NEO's SCENE_SLOT).
typedef struct
{
    uint8 reserved00[3]; // 00
    uint8 value_3;       // 03
} ST0F_SCENE_SLOT;

struct ST0F_OBJ
{
    sint8 flags_0;                          // 00
    uint8 reserved01;                       // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    uint8 reserved0C[4];                    // 0C
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR velocity;                 // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0x34];                 // 7C
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0xA4];                 // B4
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180
    uint8 reserved188[0x1C0];               // 188
    ST0F_CTL ctl;                           // 348
};

extern STAGE_SLOT_FUNC *st0f_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st0f_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st0f_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st0f_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st0f_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st0f_w50_kind_tbl[];
void st0f_slot_tbl_set(void);

sint32 st0f_room2_first_script(void);

extern uint8 st0f_room_list_35c[];
extern uint8 st0f_room_list_460[];
extern uint8 st0f_room_list_534[];
extern uint8 st0f_room0_script_0_list[];
extern uint8 st0f_room3_script_0_list[];
extern uint8 st0f_room3_list_2[];
extern uint8 st0f_room3_list_4[];
extern uint8 st0f_room3_list_6[];
extern uint8 st0f_room0_script_1_list[];
extern uint8 st0f_room_list_73c[];
extern uint8 st0f_room_list_93c[];
extern uint8 st0f_room0_list_2[];
extern uint8 st0f_room0_list_6[];
extern uint8 st0f_room0_script_8_list[];
extern uint8 st0f_room0_script_9_list[];
extern uint8 st0f_room0_script_10_list[];
extern uint8 st0f_room_list_b34[];
extern uint8 st0f_room_list_c30[];
extern uint8 st0f_room_list_d2c[];
extern uint8 st0f_room3_script_8_list[];
extern uint8 st0f_room3_script_9_list[];
extern uint8 st0f_room3_script_10_list[];
extern uint8 st0f_exit_lock_ids[];
extern uint8 st0f_em13_03_box[];
extern uint8 st0f_room0_slots[];
extern uint8 st0f_room1_slots_0[];
extern uint8 st0f_em26_02_box[];

void Sce_slot_open_list(uint8 *);
void st0f_room_list_open_35c(STAGE_ROOM *wp);

void st0f_room_list_open_460(STAGE_ROOM *wp);

void st0f_room_list_open_534(STAGE_ROOM *wp);

void st0f_room_list_open_638(STAGE_ROOM *wp);

void st0f_room_list_open_73c(STAGE_ROOM *wp);

void st0f_room_list_open_840(STAGE_ROOM *wp);

void st0f_room_list_open_93c(STAGE_ROOM *wp);

void st0f_room_list_open_a38(STAGE_ROOM *wp);

void st0f_room_list_open_b34(STAGE_ROOM *wp);

void st0f_room_list_open_c30(STAGE_ROOM *wp);

void st0f_room_list_open_d2c(STAGE_ROOM *wp);

void st0f_room0_script_0(STAGE_ROOM_WORK *wp);
void st0f_room3_script_0(STAGE_ROOM_WORK *wp);
void st0f_room3_script_2(STAGE_ROOM_WORK *wp);
void st0f_room3_script_3(STAGE_ROOM_WORK *wp);
void st0f_room3_script_4(STAGE_ROOM_WORK *wp);
void st0f_room3_script_5(STAGE_ROOM_WORK *wp);
void st0f_room3_script_6(STAGE_ROOM_WORK *wp);
void st0f_room3_script_7(STAGE_ROOM_WORK *wp);
void st0f_room3_script_8(STAGE_ROOM_WORK *wp);
void st0f_room3_script_9(STAGE_ROOM_WORK *wp);
void st0f_room3_script_10(STAGE_ROOM_WORK *wp);

extern STAGE_ROOM_FUNC *st0f_room_script_tbl[];
extern STAGE_ROOM_FUNC st0f_first_script_tbl[];
ST0F_SCENE_SLOT *Sce_slot_open_keep(void *entry);
void st0f_room0_script_1(STAGE_ROOM_WORK *wp);
void st0f_room0_script_2(STAGE_ROOM_WORK *wp);
void st0f_room0_script_3(STAGE_ROOM_WORK *wp);
void st0f_room0_script_4(STAGE_ROOM_WORK *wp);
void st0f_room0_script_5(STAGE_ROOM_WORK *wp);
void st0f_room0_script_6(STAGE_ROOM_WORK *wp);
void st0f_room0_script_7(STAGE_ROOM_WORK *wp);
void st0f_room0_script_8(STAGE_ROOM_WORK *wp);
void st0f_room0_script_9(STAGE_ROOM_WORK *wp);
void st0f_room0_script_10(STAGE_ROOM_WORK *wp);
void st0f_room3_script_1(STAGE_ROOM_WORK *wp);
sint32 st0f_room0_first_script(void);
void st0f_room_script(void);

sint32 Map_obj_state_get(sint32 row, sint32 bit);
void Sce_slot_list_clear(void);
void Sce_exit_lock_list(void *a, void *b);
extern uint8 st0f_exit_lock_tbl[][8];
sint16 Scr_height_check(void *wp);
void Sce_flag_off(sint32 flag);
extern ST0F_OBJ_FUNC st0f_em13_03_tbl[];
extern ST0F_OBJ_FUNC st0f_em26_02_variant_tbl[];
uint8 st0f_st06_building_check(void);
uint8 st0f_st05_building_check(void);
void st0f_room_reset(void);
sint32 st0f_em13_03_msg_get(void);
sint32 st0f_stcom04_talk_check_4490(ST0F_OBJ *wp);
void st0f_em26_02_common_init(ST0F_OBJ *wp);
void st0f_em13_03_model_init(ST0F_OBJ *wp);
void st0f_em26_02_common_init(ST0F_OBJ *wp);
void st0f_em13_03_move(ST0F_OBJ *wp);
void st0f_em26_02_move(ST0F_OBJ *wp);

extern uint8 st0f_room1_slots_1[];
extern STCOM_FIXED_VECTOR st0f_stcom04_cam_target_3cd8; // position for Camera_move_set_pause
extern STCOM_FIXED_VECTOR st0f_stcom04_cam_target_4490; // position for Camera_move_set_pause
sint16 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);
sint32 st0f_stcom04_talk_check_3cd8(ST0F_OBJ *wp);

sint32 st0f_stcom04_talk_check_4490(ST0F_OBJ *wp);
sint32 st0f_em26_02_msg_get(void);
sint16 Muku_angle(sint32 goal, sint32 rot, sint32 speed);
sint32 st0f_stcom04_talk_check_3cd8(ST0F_OBJ *wp);
void st0f_em13_03_model_init(ST0F_OBJ *wp);
sint32 st0f_em13_03_msg_get(void);
sint32 st0f_stcom04_talk_check_4490(ST0F_OBJ *wp);
void st0f_em26_02_common_init(ST0F_OBJ *wp);
void Moji_amount_set(sint32 arg);
void Sce_flag_select(sint32 arg);

extern void *st0f_room_spawn_tbl[];       // spawn list by room
extern void *st0f_room_exit_tbl[];       // exit list by room
extern uint8 st0f_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st0f_room_shade_tbl[][8];    // by st0f_room_shade_idx[room]
extern sint32 st0f_room_shade_idx[];      // by room
#endif                           // ST0F_H
