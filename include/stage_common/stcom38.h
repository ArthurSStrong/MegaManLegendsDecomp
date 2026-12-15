#ifndef STCOM38_H
#define STCOM38_H

#include "common.h"

// The room script work (Room_work, ROCK_NEO's CODE68_WORK): only the field used here.
typedef struct
{
    uint8 flags_0;       // 00
    uint8 reserved01[3]; // 01
    uint8 started_4;     // 04: 0xFF once the room's script has been started
} STCOM38_ROOM_WORK;

// The script lists rooms 1-3 open once (a count, then a pointer to the commands).
extern uint8 stcom38_room1_list[];
extern uint8 stcom38_room2_list[];
extern uint8 stcom38_room3_list[];

// ROCK_NEO.EXE.
void Sce_slot_open_list(uint8 *script);

#endif // STCOM38_H
