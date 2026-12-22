#ifndef CODE_8003AC24_H
#define CODE_8003AC24_H

#include "common.h"

// Entry of the 12-byte slot table whose first word is D_8015C008
typedef struct
{
    uint32 v;
    uint32 reserved04;
    uint16 reserved08;
    sint16 h0A;
} C8003AC24_SLOT;

#define C8003AC24_SLOTS ((C8003AC24_SLOT *)0x8015C008)
extern uint32 D_8013A004;
extern C8003AC24_SLOT D_8015C008[];
// Same table viewed two bytes earlier: the halfword before each slot
typedef struct
{
    uint16 h;
    uint16 reserved02[5];
} C8003AC24_PREV;
extern C8003AC24_PREV D_8015C006[];
#define C8003AC24_PREV_SLOTS ((C8003AC24_PREV *)0x8015C006)
// The same table as whole 12-byte records from 0x8015C000 (D_8015C006 is the first record's
// halfword, D_8015C008 its word). With nonzero field offsets the literal-address loads expand
// as lui at / addu at,reg,at, as retail does.
typedef struct
{
    uint32 reserved00;
    uint16 reserved04;
    uint16 h06;
    uint32 v08;
} C8003AC24_ENTRY;
#define C8003AC24_ENTRIES ((C8003AC24_ENTRY *)0x8015C000)
extern sint8 Map_obj_state_row_tbl[];
extern uint32 Map_obj_state[][0x80];

extern uint8 Game_work[];
#define C8003AC24_GAME_ROW (*(sint8 *)(Game_work + 0x50))

sint32 Map_obj_state_get(sint32 row, sint32 bit);
sint32 Map_obj_state_alive(sint32 bit);
sint32 map_obj_state_cur(sint32 bit);
sint32 map_obj_state_inc(sint32 row, sint32 bit);
void map_obj_key_alive_clear(uint32 *out, uint32 key);
extern uint32 Map_obj_st05_alive_key;
extern uint32 Map_obj_st05_count_key;
extern uint32 Map_obj_st06_alive_key_0;
extern uint32 Map_obj_st06_alive_key_1;
extern uint32 Map_obj_st06_alive_key_2;
extern uint32 Map_obj_st06_count_key;

void map_obj_repair_save(void);
void Sce_flag_on(sint32 flag);
void Sce_flag_off(sint32 flag);
void map_obj_group_state_set(uint32 *remain, uint32 amount, uint32 key, sint32 row, sint32 flag);
extern uint8 Map_obj_st06_state_tbl[][7];
void map_obj_group7_state_set(uint32 *remain, uint32 amount, uint32 key, sint32 unused);
extern uint32 Map_obj_st05_group_key;
extern uint32 Map_obj_st05_all_key;
extern uint32 Map_obj_st06_group_key_0;
extern uint32 Map_obj_st06_group_key_1;
extern uint32 Map_obj_st06_group_key_2;
extern uint32 Map_obj_st06_all_key;
#define C8003AC24_GAME32(off) (*(uint32 *)(Game_work + (off)))
#define C8003AC24_GAME_FLAG64 (*(uint16 *)(Game_work + 0x64))
extern uint32 Map_obj_key_tbl[2][2][4];
extern sint16 D_8015D554;
extern sint16 D_8015D556;
extern sint16 D_8015D558;
extern sint16 D_8015D7A0;
extern sint16 D_8015D7A2;
extern sint16 D_8015D7A4;
extern uint32 Save_map_obj_state[]; // the save image's copy of Map_obj_state
void Mem_copy_blocks(void *src, void *dst, sint32 count);
void map_obj_repair_load(void);
uint32 Stage_hed_model_get(uint32 key);
uint32 Map_obj_model_swap(sint32 idx, uint32 key);
void map_obj_model_put(sint32 idx, uint32 val);
sint32 map_obj_state_set(sint32 a0, sint32 bit, uint32 val);
void map_obj_key_count(uint8 *count, uint32 a1, uint32 a2);
void map_obj_nop_be38(void);

#endif // CODE_8003AC24_H
