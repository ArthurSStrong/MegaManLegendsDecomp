#include "common.h"
#include "st0a.h"

void st0a_eve0d_move(STAGE_OBJ *wp)
{
    st0a_eve0d_variant_tbl[wp->variant_3](wp);
}

void st0a_eve0d_variant_0(ST0A_EV *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_0)
    {
        case 0:
            wp->frame_1C = 0;
            wp->routine_0++;
            break;
        case 1:
            if (pl->position.x < -0x900)
            {
                if (Player_atari_off())
                {
                    pl->flags_bd |= 0x40;
                    Sound_fade_start(0x10);
                    Sce_flag_on(0x26);
                    wp->routine_0++;
                }
                else
                {
                    Close_EVE_WORK(wp);
                }
            }
            break;
        case 2:
            if (Sce_flag_test(0x604))
            {
                pl->flags_bd |= 0x40;
                MojiTaskKill();
                wp->routine_0++;
            }
            break;
        case 3:
            Fade_start(0xE);
            Sound_fade_start(0x10);
            wp->routine_0++;
            // fall through
        case 4:
            if (wp->frame_1C % 5 == 0)
            {
                Sound_call(0xA1, 0, 0);
            }
            if (++wp->frame_1C == 0x2E)
            {
                wp->routine_0++;
            }
            break;
        case 5:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Sce_flag_on(0x10);
                Close_EVE_WORK(wp);
            }
            break;
    }
}

void st0a_eve0d_variant_1(ST0A_EV *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_0)
    {
        case 0:
            if (pl->position.x >= -0x7CF)
            {
                if (Player_atari_off())
                {
                    pl->flags_bd |= 0x40;
                    wp->routine_0++;
                }
                else
                {
                    Close_EVE_WORK(wp);
                }
            }
            break;
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 2:
            MojiTaskExec2(0, 0xB);
            wp->routine_0++;
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Fade_start(0xA);
                wp->routine_0++;
            }
            break;
        case 4:
            if (Fade_busy == 0)
            {
                wp->routine_0++;
            }
            break;
        case 5:
            Player_control_on(pl);
            Room_entry_mode     = 2;
            Room_entry_stage    = 7;
            Room_entry_room     = 5;
            Room_entry_dest_x   = 0;
            Room_entry_dest_y   = 0;
            Room_entry_dest_z   = 0;
            Room_entry_rot      = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 0xFF;
            Close_EVE_WORK(wp);
            break;
    }
}
