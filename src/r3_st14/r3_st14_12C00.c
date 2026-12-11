#include "common.h"
#include "st14.h"

void st14_eve17_move(STAGE_OBJ *wp)
{
    st14_eve17_tbl[wp->routine_0](wp);
}

void st14_eve17_init(STAGE_OBJ *wp)
{
    if (!Sce_flag_test(0x5E))
    {
        if (Sce_flag_test(0x531) || Sce_flag_test(0x532) || Sce_flag_test(0x533))
        {
            STAGE_GAME_U16(0x174) |= 3;
        }
        if (Sce_flag_test(0x5D))
        {
            STAGE_GAME_U16(0x174) |= 0x18;
        }
        if (Sce_flag_test(0x6E))
        {
            STAGE_GAME_U16(0x174) |= 4;
        }
        if (Sce_flag_test(0x41))
        {
            STAGE_GAME_U16(0x174) |= 0x40;
        }
    }
    else
    {
        STAGE_GAME.value_174 = 0x6F;
    }
    if (STAGE_GAME.value_174 == 0x6F)
    {
        wp->routine_0 = 2;
    }
    else
    {
        wp->u_C.b.byte_D = 0;
        wp->routine_0    = 1;
        wp->routine_1    = 0;
        wp->routine_2    = 0;
        wp->routine_3    = 0;
    }
}

void st14_eve17_main(STAGE_OBJ *wp)
{
    st14_eve17_action_tbl[wp->routine_1](wp);
}

void st14_eve17_close(STAGE_OBJ *wp)
{
    Close_EVE_WORK(wp);
}

void st14_eve17_action_0(STAGE_OBJ *wp)
{
    sint8 i;

    i = 0; // set before the early return in retail
    if (STAGE_GAME.value_174 == 0x6F)
    {
        wp->routine_0 = 2;
        return;
    }
    wp->u_C.b.byte_C = -1;
    wp->position.x   = Player_work.position.x >> 9;
    wp->position.z   = Player_work.position.z >> 9;
    for (; i < 7; i++)
    {
        wp->u_C.b.byte_C = i;
        if (st14_eve17_box_test_tbl[i](wp) && !((STAGE_GAME.value_174 >> wp->u_C.b.byte_C) & 1))
        {
            wp->routine_1 = 1;
            wp->routine_2 = 0;
            return;
        }
    }
}

void st14_eve17_action_1(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (!(Moji_flag & 0x8000000))
            {
                wp->position.x = Player_work.position.x >> 9;
                wp->position.z = Player_work.position.z >> 9;
                if (wp->u_C.b.byte_D == 1)
                {
                    wp->u_C.b.byte_D = 0;
                    wp->routine_2++;
                }
                else if (st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]))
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
            MojiTaskExec2(4, st14_eve17_msg_tbl[wp->u_C.b.byte_C]);
            if ((0x48 >> wp->u_C.b.byte_C) & 1)
            {
                STAGE_PL.flags_bd |= 0x40;
            }
            STAGE_GAME_U16(0x174) |= 1 << wp->u_C.b.byte_C;
            wp->routine_2++;
            break;
        case 2:
            if (!(Moji_flag & 0x800000))
            {
                if ((0x48 >> wp->u_C.b.byte_C) & 1)
                {
                    STAGE_PL.flags_bd &= ~0x40;
                }
                wp->routine_1 = 0;
                wp->routine_2 = 0;
            }
            break;
    }
}

sint32 st14_eve17_box_check(STAGE_OBJ *wp, ST14_BOX *box)
{
    if ((uint16)((sint8)wp->position.x - box->x) < box->w &&
        (uint16)((sint8)wp->position.z - box->z) < box->h &&
        (box->room == Game_work.value_51 || box->room == -1))
    {
        return 1;
    }
    return 0;
}

sint32 st14_eve17_box_test_0(STAGE_OBJ *wp)
{
    return st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]) != 0;
}

sint32 st14_eve17_box_test_5(STAGE_OBJ *wp)
{
    if (st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]) && Sce_flag_test(0x41))
    {
        Sce_flag_on(0x5E);
        return 1;
    }
    return 0;
}

sint32 st14_eve17_box_test_3(STAGE_OBJ *wp)
{
    if (st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]))
    {
        Sce_flag_on(0x5D);
        return 1;
    }
    return 0;
}

sint32 st14_eve17_box_test_2(STAGE_OBJ *wp)
{
    if (st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]))
    {
        Sce_flag_on(0x6E);
        return 1;
    }
    return 0;
}

sint32 st14_eve17_box_test_4(STAGE_OBJ *wp)
{
    if (!st14_eve17_box_check(wp, &st14_eve17_box_tbl[wp->u_C.b.byte_C]) || Sce_flag_test(0x521))
    {
        return 0;
    }
    return 1;
}

sint32 st14_eve17_box_test_1(STAGE_OBJ *wp)
{
    if ((Sce_flag_test(0x531) != 0) || (Sce_flag_test(0x532) != 0) || (Sce_flag_test(0x533) != 0))
    {
        wp->u_C.b.byte_D = 1;
        return 1;
    }
    return 0;
}

sint32 st14_eve17_box_test_6(void)
{
    if (Sce_flag_test(0x529) && ST14_SCENE_BYTE_0 == 0)
    {
        return 1;
    }
    return 0;
}

// Not referenced.
sint32 st14_always_true(void)
{
    return 1;
}

void st14_eve21_move(STAGE_EV *wp)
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
