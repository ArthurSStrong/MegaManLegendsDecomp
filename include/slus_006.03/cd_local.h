#ifndef CD_LOCAL_H
#define CD_LOCAL_H

// slus_006.03-specific: the CD module's own variables. Included at the end of cd.h.
// The rock_neo.exe counterparts are in include/rock_neo.exe/cd_local.h.

#include "common.h"

extern uint8 Cd_play_mode;
extern uint8 Cd_muted;
extern sint32 Cd_ring_write;
extern uint8 D_80059C48;
extern uint8 Cd_xa_state;
extern sint32 Cd_head_state; // cleared with Cd_cmd_routine, not otherwise referenced in the shim

#endif // CD_LOCAL_H
