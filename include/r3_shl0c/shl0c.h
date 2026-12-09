#ifndef SHL0C_H
#define SHL0C_H

#include "common.h"
#include "shl/shl.h"

// An entry of ROCK_NEO.EXE's 32-slot object table Shl_work_tbl (stride 0x10C).
typedef struct
{
    sint8 flag_0; // 00
    uint8 reserved01[0x13];
    SVECTOR pos; // 14
    uint8 reserved1c[0xF0];
} SHL0C_OBJ;

extern SHL0C_OBJ Shl_work_tbl[32];

extern SHL_BOX shl0c_box;
extern sint32 shl0c_scale_tbl[];       // scale by value_f
extern sint32 shl0c_atari_size_tbl[];       // hit size by value_f
extern uint32 shl0c_range_tbl[];       // aim range by value_f
extern SHL_FUNC shl0c_move_tbl[]; // routine_0 handlers

uint8 shl0c_fire_released(void);
void shl0c_atari_set(SHL_WORK *wp);
uint8 shl0c_enemy_shot_check(SHL_WORK *wp);

#endif // SHL0C_H
