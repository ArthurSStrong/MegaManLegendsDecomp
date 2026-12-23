#include "common.h"
#include "st0f.h"

void st0f_em26_02_variant_0(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st0f_em26_02_common_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st0f_em26_02_stcom04_talk_check(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0)
            {
                if (Camera_moving() == 0)
                {
                    Message_event_set(&wp->position, 3, 0, st0f_em26_02_msg_get());
                    EM_Char_Set(wp, 8, 0);
                    wp->routine_1 = 0;
                    wp->routine_0++;
                }
            }
            break;
        case 3:
            if (Message_event[0] == 0)
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x40;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st0f_em26_02_variant_1(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st0f_em26_02_common_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st0f_em26_02_stcom04_talk_check(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0)
            {
                if (Camera_moving() == 0)
                {
                    Message_event_set(&wp->position, 3, 0, 1);
                    EM_Char_Set(wp, 8, 0);
                    wp->routine_1 = 0;
                    wp->routine_0++;
                }
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x40;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
                wp->variant_3 = 0;
                Sce_flag_on(0x204);
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st0f_em26_02_variant_2(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st0f_em26_02_common_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                wp->routine_0++;
            }
            break;
        case 2:
            Moji_amount_set(0x7D0);
            Message_event_set(&wp->position, 2, 0, 0x21);
            EM_Char_Set(wp, 8, 0);
            wp->routine_1 = 0;
            wp->routine_0++;
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x40;
                pl->flags_0 |= 2;
                Sce_flag_on(0x223);
                Sce_flag_on(0x214);
                Sce_flag_on(0x24C);
                Sce_flag_select(0x2E3);
                STAGE_GAME_BYTE(0x78) = 1;
                Sce_light_add(0xA);
                wp->routine_0 = 1;
                wp->variant_3 = 0;
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st0f_em26_02_common_init(ST0F_OBJ *wp)
{
    wp->rotation.y = 0xC00;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->turn_64    = 0x80;
    wp->velocity.z = 0;
    wp->velocity.y = 0;
    wp->velocity.x = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x1D701D7;
    wp->scale.words[1]   = 0x1D7;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->data_10          = st0f_em26_02_box;
    Sce_flag_off(0x223);
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

sint32 st0f_em26_02_stcom04_talk_check(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (pl->target_184 == wp)
    {
        wp->turn_64 =
            STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >> 3;
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        st0f_em26_02_stcom04_cam_target.x = wp->joint_180.x;
        st0f_em26_02_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st0f_em26_02_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st0f_em26_02_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

// The scene for the next talk, from the story flags.
sint32 st0f_em26_02_msg_get(void)
{
    sint32 r;

    r = 0x23;
    if (!Sce_flag_test(0x222))
    {
        Sce_flag_on(0x222);
        return 0x22;
    }
    if (!st0f_st06_building_check())
    {
        return 0x23;
    }
    if (Sce_flag_test(0x207))
    {
        if (Sce_flag_test(0x223))
        {
            return 0x24;
        }
    }
    else
    {
        if (Sce_flag_test(0x206))
        {
            if (Sce_flag_test(0x205))
            {
                r = 4;
            }
            else
            {
                r = 3;
                Sce_flag_on(0x24B);
            }
            Sce_flag_on(0x207);
            Sce_flag_on(0x223);
            return r;
        }
        if (Sce_flag_test(0x204))
        {
            return 2;
        }
        Sce_flag_on(0x204);
        Sce_flag_on(0x236);
        STAGE_GAME_BYTE(0x78) = 0;
        return 1;
    }
    if (!st0f_st05_building_check())
    {
        return 0x23;
    }
    if (Sce_flag_test(0x211))
    {
        if (Sce_flag_test(0x223))
        {
            return 0xB;
        }
    }
    else
    {
        if (Sce_flag_test(0x545))
        {
            Sce_flag_off(0x20A);
            Sce_flag_off(0x20B);
            Sce_flag_off(0x20C);
            Sce_flag_off(0x20D);
            Sce_flag_off(0x20E);
            Sce_flag_off(0x545);
            Sce_flag_select(0x2E7);
            Sce_light_add(9);
            Sce_flag_on(0x211);
            Sce_flag_on(0x223);
            Sce_flag_on(0x568);
            return 9;
        }
        Sce_flag_on(0x209);
        return 6;
    }
    if (Sce_flag_test(0x214) && Sce_flag_test(0x223))
    {
        r = 0xB;
    }
    return r;
}

// 1 with scene flag 0x1E set and the building ST06 repairs for 250 (repair_paid_30) whole.
uint8 st0f_st06_building_check(void)
{
    if (Sce_flag_test(0x1E))
    {
        return Map_obj_state_get(6, 0x120) == 3;
    }
    return 0;
}

// The same with flag 0x27 and ST05's building (repair_paid_34).
uint8 st0f_st05_building_check(void)
{
    if (Sce_flag_test(0x27))
    {
        return Map_obj_state_get(5, 0x26) == 3;
    }
    return 0;
}
