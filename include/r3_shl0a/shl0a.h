#ifndef SHL0A_H
#define SHL0A_H

#include "common.h"
#include "shl/shl.h"

// Sprite scales, cycled by timer_b.
typedef struct
{
    uint8 scale_96;
    uint8 scale_97;
} SHL0A_SCALE;

extern SHL_BOX shl0a_box;
extern uint16 shl0a_size_tbl[]; // sprite size by Player_work.value_544
extern uint32 shl0a_sprite_code_tbl[]; // sprite code by Player_work.value_544
extern SHL0A_SCALE shl0a_scale_tbl[8];
extern SHL_FUNC shl0a_move_tbl[]; // routine_0 handlers

void shl0a_explosion_ring_set(SHL_WORK *wp);
void shl0a_atari_set(SHL_WORK *wp);

#endif // SHL0A_H
