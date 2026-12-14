#include "common.h"
#include "st1b.h"

// The stage's EVE table: kind 0x1C.
void st1b_eve1c_move(STAGE_EV *wp)
{
    switch (wp->routine_0)
    {
        case 0:
            if (Sce_flag_test(st1b_eve1c_flag_tbl[wp->variant_3]))
            {
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_0++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                Fade_start(0xA);
                Sound_fade_start(0x10);
                wp->routine_0++;
            }
            break;
        case 2:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x16;
                Room_entry_room     = (wp->variant_3 == 0) * 2;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                Close_EVE_WORK(wp);
            }
            break;
    }
}
