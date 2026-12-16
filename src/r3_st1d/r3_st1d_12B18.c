#include "common.h"
#include "st1d.h"

void st1d_eve1a_move(STAGE_OBJ *wp)
{
    st1d_eve1a_tbl[wp->routine_0](wp);
}

void st1d_eve1a_init(STAGE_OBJ *wp)
{
    st1d_eve1a_init_tbl[wp->variant_3](wp);
}

void st1d_eve1a_main(STAGE_OBJ *wp)
{
    Close_EVE_WORK(wp);
}

void st1d_eve1a_init_0(STAGE_OBJ *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (Sce_flag_test(0x64) == 0)
            {
                wp->routine_1 = 1;
            }
            else if (Sce_flag_test(st1d_eve1a_flag_tbl[Game_work.value_51]) != 0)
            {
                wp->routine_0 = 1;
            }
            else
            {
                wp->routine_1 = 3;
            }
            break;
        case 1:
            if (STAGE_PL.position.z < st1d_eve1a_z_tbl[Game_work.value_51])
            {
                MojiTaskExec2(4, 1);
                Sce_flag_on(0x64);
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x800000))
            {
                wp->routine_1++;
            }
            break;
        case 3:
            if (Sce_flag_test(st1d_eve1a_flag_tbl[Game_work.value_51]) != 0)
            {
                wp->routine_1++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x800000))
            {
                MojiTaskExec2(4, 3);
                wp->routine_1++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x800000))
            {
                wp->routine_0 = 1;
            }
            break;
    }
}

void st1d_eve1a_init_1(STAGE_OBJ *wp)
{
    sint8 i;
    sint32 count;
    switch (wp->routine_1)
    {
        case 0:
            if (Sce_flag_test(st1d_eve1a_flag_tbl[Game_work.value_51]) == 0)
            {
                wp->routine_1++;
            }
            else
            {
                wp->routine_0 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(st1d_eve1a_flag_tbl[Game_work.value_51]) != 0)
            {
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_1++;
            }
            break;
        case 3:
            for (i = 0, count = 0; i < 3; i++)
            {
                if (Sce_flag_test(st1d_eve1a_count_flag_tbl[i]) != 0)
                {
                    count++;
                }
            }
            MojiTaskExec2(4, count + 3);
            if (count == 3)
            {
                Sce_flag_on(0x2B);
                Sce_no_advance();
            }
            wp->routine_1++;
            break;
        case 4:
            if (!(Moji_flag & 0x800000))
            {
                wp->routine_0 = 1;
            }
            break;
    }
}

void st1d_eve1a_init_2(ST1D_VIEW *wp)
{
    if (wp->routine_1 == 0)
    {
        if (Sce_flag_test(st1d_eve1a_fade_flag_tbl[Game_work.value_51]))
        {
            Sound_fade_start(0x10);
            wp->routine_1++;
        }
    }
    else if (Sound_fade_flags == 0)
    {
        wp->routine_0 = 1;
    }
}

void st1d_eve21_move(STAGE_EV *wp)
{
    STAGE_EV *ev;
    sint32 i;

    for (i = 0x1F; i >= 0; i--)
    {
        ev = Open_WORK_50_index(i);
        if (ev != NULL)
        {
            ev->flags_0 = 1;
            ev->kind_2  = 0;
            break;
        }
    }
    Close_EVE_WORK(wp);
}
