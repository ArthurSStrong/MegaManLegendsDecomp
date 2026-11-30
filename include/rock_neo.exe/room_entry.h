#ifndef ROCK_NEO_ROOM_ENTRY_H
#define ROCK_NEO_ROOM_ENTRY_H

#include "common.h"
#include "player.h"

// A spot in a room: copied as 8 bytes, or read as x/y/z.
typedef union
{
    PL_BYTES8 b8;
    PL_SHORT_VECTOR v;
} ROOM_ENTRY_POS;

// The room-entry request: where the player left and where to arrive. An exit (code_80048620.c)
// or a stage's stNN_entry_set fills it; Game_room_load copies stage/room to Game_work, and the
// entry handlers place the player at `dest` facing `rot`. Its own struct here because game.c,
// code_80048620.c and code_8006430C.c see different views of Game_work and can't share a header.
typedef struct
{
    ROOM_ENTRY_POS from;   // 00: where the player left
    ROOM_ENTRY_POS dest;   // 08: where to arrive
    sint16 rot_from;       // 10
    sint16 rot;            // 12: facing on arrival
    sint8 mode;            // 14: 0 none; -1 walk into the next room (no fade, positions
                           // shifted); otherwise fade out first (a door sets 2; the
                           // room reloads once it reaches 3)
    sint8 flags15;         // 15
    uint8 stage;           // 16
    uint8 room;            // 17
    uint8 fade_in;         // 18
    uint8 fade_out;        // 19
    uint8 reserved1a[0xE]; // 1A
} ROOM_ENTRY;

// Its size (over 32 bytes) keeps it out of $gp in the -G32 files.
extern ROOM_ENTRY Room_entry;

#endif
