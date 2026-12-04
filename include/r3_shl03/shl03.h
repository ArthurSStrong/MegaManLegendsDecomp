#ifndef SHL03_H
#define SHL03_H

#include "common.h"
#include "shl/shl.h"

extern SHL_BOX shl03_box;
extern uint8 shl03_size_tbl[];        // sprite size by Player_work.value_50c
extern uint8 shl03_explosion_size_tbl[];        // effect value by Player_work.value_50c
extern SHL_FUNC shl03_move_tbl[]; // routine_0 handlers

void shl03_explosion_set(SHL_WORK *wp);
void shl03_smoke_set(SHL_WORK *wp);
void shl03_atari_set(SHL_WORK *wp);

#endif // SHL03_H
