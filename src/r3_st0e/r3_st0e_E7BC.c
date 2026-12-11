#include "common.h"
#include "st0e.h"

void st0e_eve13_move(STAGE_OBJ *wp)
{
    st0e_eve13_tbl[wp->routine_0](wp);
}

void st0e_eve13_init(STAGE_OBJ *wp)
{
    if (STAGE_GAME_VALUE_52 != 3 || STAGE_GAME.value_174 == 0x3F)
    {
        wp->routine_0 = 2;
    }
    else
    {
        wp->routine_0 = 1;
        wp->routine_1 = 0;
        wp->routine_2 = 0;
        wp->routine_3 = 0;
    }
}

void st0e_eve13_main(STAGE_OBJ *wp)
{
    st0e_eve13_action_tbl[wp->routine_1](wp);
}

void st0e_eve13_close(STAGE_OBJ *wp)
{
    Close_EVE_WORK(wp);
}

void st0e_eve13_action_0(STAGE_OBJ *wp)
{
    sint8 i;

    i = 0;
    if (STAGE_GAME_VALUE_52 != 3 || STAGE_GAME.value_174 == 0x3F)
    {
        wp->routine_0 = 2;
        return;
    }
    wp->u_C.b.byte_C = -1;
    wp->position.x   = STAGE_PL.position.x >> 9;
    wp->position.z   = STAGE_PL.position.z >> 9;
    while (i < 6)
    {
        if (st0e_eve13_box_check(wp, &st0e_eve13_box_tbl[i]))
        {
            wp->u_C.b.byte_C = i;
            break;
        }
        i++;
    }
    if (wp->u_C.b.byte_C != -1 && !((STAGE_GAME.value_174 >> wp->u_C.b.byte_C) & 1) &&
        st0e_eve13_box_test_tbl[wp->u_C.b.byte_C](wp) &&
        !Sce_flag_test(st0e_eve13_box_flag_tbl[wp->u_C.b.byte_C]))
    {
        if ((3 >> wp->u_C.b.byte_C) & 1)
        {
            wp->routine_1 = 1;
        }
        else
        {
            wp->routine_1 = 2;
        }
        wp->routine_2 = 0;
    }
}

void st0e_eve13_action_1(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (!(Moji_flag & 0x8000000))
            {
                wp->position.x = STAGE_PL.position.x >> 9;
                wp->position.z = STAGE_PL.position.z >> 9;
                if (st0e_eve13_box_check(wp, &st0e_eve13_box_tbl[wp->u_C.b.byte_C]))
                {
                    wp->routine_2++;
                }
                else
                {
                    wp->routine_1 = 0;
                    wp->routine_2 = 0;
                }
            }
            break;
        case 1:
            MojiTaskExec2(0, st0e_eve13_msg_tbl[wp->u_C.b.byte_C]);
            STAGE_PL.flags_bd |= 0x40;
            STAGE_GAME_U16(0x174) |= 1 << wp->u_C.b.byte_C;
            wp->routine_2++;
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                STAGE_PL.flags_bd &= 0xBF;
                wp->routine_1 = 0;
                wp->routine_2 = 0;
            }
            break;
    }
}

void st0e_eve13_action_2(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (!(Moji_flag & 0x800000))
            {
                wp->position.x = STAGE_PL.position.x >> 9;
                wp->position.z = STAGE_PL.position.z >> 9;
                if (st0e_eve13_box_check(wp, &st0e_eve13_box_tbl[wp->u_C.b.byte_C]))
                {
                    wp->routine_2++;
                }
                else
                {
                    wp->routine_1 = 0;
                    wp->routine_2 = 0;
                }
            }
            break;
        case 1:
            MojiTaskExec2(4, st0e_eve13_msg_tbl[wp->u_C.b.byte_C]);
            STAGE_GAME_U16(0x174) |= 1 << wp->u_C.b.byte_C;
            wp->routine_2++;
            break;
        case 2:
            if (!(Moji_flag & 0x800000))
            {
                wp->routine_1 = 0;
                wp->routine_2 = 0;
            }
            break;
    }
}

sint32 st0e_eve13_box_check(STAGE_OBJ *wp, ST0E_BOX *box)
{
    if ((uint16)((sint8)wp->position.x - box->x) < box->w &&
        (uint16)((sint8)wp->position.z - box->z) < box->h)
    {
        return 1;
    }
    return 0;
}

sint32 st0e_eve13_box_test_5(void)
{
    if (Sce_flag_test(0x604) && Sce_flag_test(0x605) && Sce_flag_test(0x606))
    {
        return 0;
    }
    return 1;
}

sint32 st0e_eve13_box_test_0(void)
{
    return 1;
}

void st0e_eve21_move(STAGE_EV *wp)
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
