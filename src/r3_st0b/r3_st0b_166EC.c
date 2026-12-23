#include "common.h"
#include "st0b.h"

void st0b_eve09_move(STAGE_OBJ *wp)
{
    st0b_eve09_tbl[wp->routine_0](wp);
}

#ifdef __wasm32__
void st0b_shl12_open(STAGE_OBJ *wp);
#endif

void st0b_eve09_init(ST0B_EVENT *wp)
{
    ST0B_PL *pl;

    if (Sce_flag_test(0x1D) != 0 || STAGE_GAME.sce_no != 5)
    {
        wp->routine_0 = 2;
        return;
    }
    if (STAGE_SCENE_BYTE(0) != 0)
    {
        return;
    }
    ST0B_GAME_174            = 0;
    STAGE_GAME.ship_life_max = Shl_param_tbl[0x12]->life_8 << 4;
    wp->flags_6 |= 0x20;
    if (Sce_flag_test(0x1B) == 0)
    {
        STAGE_GAME.ship_life = STAGE_GAME.ship_life_max;
        wp->variant_3        = 0;
    }
    else
    {
        if (Sce_flag_test(0x1C) == 0)
        {
            wp->variant_3 = 1;
            Sce_flag_on(0x1C);
            Fade_start(2);
        }
        else
        {
            wp->variant_3        = 2;
            STAGE_GAME.ship_life = STAGE_GAME.ship_life_max;
        }
        Sound_call(0x10, 0, 0);
    }
    Sound_call(0x100, 0, 0);
    Gauge_boss_set(0, 0, Shl_param_tbl[0x12]->gauge_shift_A);
    st0b_shl12_open((STAGE_OBJ *)wp);
    if (wp->variant_3 != 0)
    {
        st0b_w5a4_0c_open(wp);
    }
    pl                 = ST0B_PL_PTR;
    pl->atari_off_flag = -1;
    pl->flags_0 |= 3;
    if (wp->variant_3 == 0)
    {
        pl->position.x = 0x3200;
        pl->position.y = -0x262;
        pl->position.z = 0x400;
        pl->rotation.y = 0x400;
    }
    else
    {
        pl->position.x = 0xA00;
        pl->position.y = -0x262;
        pl->position.z = -0x2000;
        pl->rotation.y = 0x600;
    }
    pl->rotation.z            = 0;
    pl->rotation.x            = 0;
    pl->position_fixed.x      = pl->position.x << 16;
    pl->position_fixed.y      = pl->position.y << 16;
    pl->position_fixed.z      = pl->position.z << 16;
    pl->position_prev         = pl->position;
    pl->position_fixed_prev   = pl->position_fixed;
    pl->rotation_prev         = pl->rotation;
    pl->value_76              = 1;
    pl->air_flag              = 0;
    pl->held_C0               = st0b_shl12_obj;
    wp->timer_1C              = 0;
    Camera_work.behind_mode_6 = 1;
    STAGE_GAME.aim_lock       = 1;
    wp->routine_0             = 1;
    wp->zone_no_C             = 0;
    switch (wp->variant_3)
    {
        case 0:
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            break;
        case 1:
            wp->routine_1 = 2;
            wp->routine_2 = 0;
            break;
        case 2:
            wp->routine_1 = 4;
            wp->routine_2 = 0;
            break;
        default:
            wp->routine_2 = 0;
            break;
    }
    wp->routine_3 = 0;
}

void st0b_eve09_main(STAGE_OBJ *wp)
{
    st0b_eve09_action_tbl[wp->routine_1](wp);
}

void st0b_eve09_close(STAGE_OBJ *wp)
{
    Close_EVE_WORK(wp);
}

void st0b_eve09_action_0(ST0B_EVENT *wp)
{
    ST0B_PL *pl;
    sint32 trigger;
    sint32 i;
    STAGE_OBJ *obj;

    pl      = ST0B_PL_PTR;
    trigger = st0b_eve09_zone_check(wp, 0);
    switch (wp->routine_2)
    {
        case 0:
            if (wp->timer_1C < 0x14)
            {
                wp->timer_1C++;
            }
            else
            {
                MojiTaskExec2(4, 1);
                wp->timer_1C = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            if (trigger != 0)
            {
                st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, 0, &st0b_eve09_em2c_place_tbl[0]);
                wp->zone_no_C++;
                wp->timer_1C = 0;
                if (Moji_flag & 0x800000)
                {
                    Moji_task_kill(4);
                    Cd_subcmd(0, 1, 0);
                }
                MojiTaskExec2(4, 0);
                wp->routine_2++;
            }
            break;
        case 2:
            if (trigger != 0 && !(Moji_flag & 0x800000))
            {
                wp->timer_1C = 0;
                pl->flags_BD |= 0x40;
                wp->routine_2++;
            }
            break;
        case 3:
            if (Pl_shot_busy(pl) == 0)
            {
                Sound_call(0x101, 0, 0);
                MojiTaskExec2(0, 0x18);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                pl->flags_BD &= ~0x40;
                Sound_call(0x100, 0, 0);
                Sound_call(0xE, 0, 0);
                wp->routine_2++;
            }
            break;
        case 5:
            if (trigger != 0)
            {
                for (i = 1; i < 4; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 6:
            if (trigger != 0)
            {
                for (i = 4; i < 7; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                for (i = 0; i < 4; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x32, i, &st0b_eve09_em32_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x19);
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 7:
            if (trigger != 0)
            {
                for (i = 0; i < 4; i++)
                {
                    obj = st0b_eve09_em32_objs[i];
                    if (obj->flags_0 != 0 && obj->kind_2 == 0x32)
                    {
                        Close_EM_WORK(obj);
                    }
                }
                for (i = 7; i < 10; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x1A);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 8:
            if (wp->timer_1C < 0x258)
            {
                wp->timer_1C++;
            }
            else if (wp->timer_1C == 0x258 && STAGE_PL.position.z > 0)
            {
                MojiTaskExec2(4, 0xB);
                wp->timer_1C++;
            }
            if (trigger != 0)
            {
                for (i = 4; i < 8; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x32, i, &st0b_eve09_em32_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x1B);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 9:
            if (trigger != 0)
            {
                for (i = 10; i < 13; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x1A);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 10:
            if (trigger != 0)
            {
                for (i = 13; i < 17; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x19);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 11:
            if (wp->timer_1C < 0x352)
            {
                wp->timer_1C++;
            }
            else if (wp->timer_1C == 0x352)
            {
                if ((sint16)STAGE_GAME.ship_life_max / 2 < STAGE_GAME.ship_life)
                {
                    MojiTaskExec2(4, 0xC);
                }
                wp->timer_1C++;
            }
            if (trigger != 0)
            {
                for (i = 17; i < 20; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                MojiTaskExec2(4, 0x1A);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 12:
            if (trigger != 0)
            {
                for (i = 20; i < 24; i++)
                {
                    st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, i, &st0b_eve09_em2c_place_tbl[i]);
                }
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 13:
            if (trigger != 0)
            {
                st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, 24, &st0b_eve09_em2c_place_tbl[24]);
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 14:
            if (trigger != 0)
            {
                st0b_eve09_em_open((STAGE_OBJ *)wp, 0x2C, 25, &st0b_eve09_em2c_place_tbl[25]);
                for (i = 4; i < 8; i++)
                {
                    if (st0b_eve09_em32_objs[i]->flags_0 != 0 &&
                        st0b_eve09_em32_objs[i]->kind_2 == 0x32)
                    {
                        st0b_eve09_em32_objs[i]->u_E.b.byte_F = 1;
                    }
                }
                wp->timer_1C = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 15:
            if (trigger != 0)
            {
                wp->timer_1C  = 0;
                wp->routine_1 = 1;
                wp->routine_2 = 0;
                wp->zone_no_C++;
            }
            break;
    }
    st0b_eve09_gauge_empty_check(wp);
}

void st0b_eve09_action_1(ST0B_EVENT *wp)
{
    ST0B_PL *pl;

    pl = (ST0B_PL *)&Player_work;
    switch (wp->routine_2)
    {
        case 0:
            if (st0b_eve09_gauge_check() != 0)
            {
                pl->flags_BD |= 0x40;
                MojiTaskExec2(0, 2);
                wp->timer_1C = 0;
                wp->routine_2++;
            }
            else
            {
                wp->routine_1 = 5;
                wp->routine_2 = 0;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Sound_call(0x101, 0, 0);
                wp->routine_2++;
            }
            break;
        case 2:
            Sound_fade_start(0x10);
            Fade_start(0xA);
            wp->routine_2++;
            break;
        case 3:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Gauge_boss_clear();
                wp->routine_2++;
            }
            break;
        case 4:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_2++;
            }
            break;
        case 5:
            pl->value_76       = 0;
            pl->atari_off_flag = 0;
            pl->speed_44[0]    = 0;
            pl->speed_44[1]    = 0;
            pl->speed_44[2]    = 0;
            pl->flags_0 &= ~3;
            Sce_flag_on(0x1B);
            wp->routine_0 = 2;
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            break;
    }
}

void st0b_eve09_action_2(ST0B_EVENT *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (wp->timer_1C < 360)
            {
                wp->timer_1C++;
            }
            else
            {
                MojiTaskExec2(4, 3);
                wp->timer_1C = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            if (st0b_eve09_zone_check(wp, 1))
            {
                Player_work.flags_bd |= 0x40;
                wp->timer_1C  = 0;
                wp->routine_1 = 3;
                wp->routine_2 = 0;
                wp->zone_no_C++;
            }
            break;
    }
    if (wp->routine_2 < 2)
    {
        st0b_eve09_gauge_empty_check(wp);
    }
}

void st0b_eve09_action_3(ST0B_EVENT *wp)
{
    ST0B_PL *pl;

    pl = ST0B_PL_PTR;
    switch (wp->routine_2)
    {
        case 0:
            if (st0b_eve09_gauge_check() != 0)
            {
                pl->flags_BD |= 0x40;
                wp->routine_2++;
            }
            else
            {
                wp->routine_1 = 5;
                wp->routine_2 = 0;
            }
            break;
        case 1:
            if (Pl_shot_busy(pl) == 0)
            {
                Obj_work_flag_change(0x7F, 1);
                if (Moji_flag & 0x08000000)
                {
                    Moji_task_kill(0);
                    Cd_subcmd(0, 1, 0);
                }
                MojiTaskExec2(0, 4);
                Sound_call(0x101, 0, 0);
                wp->timer_1C = 0;
                wp->routine_2++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                Obj_work_flag_change(0x7F, 2);
                if (Sce_flag_test(0x604) != 0)
                {
                    MojiTaskExec2(4, 5);
                    wp->routine_2 = 4;
                }
                else
                {
                    MojiTaskExec2(4, 6);
                    Sound_call(0x100, 0, 0);
                    wp->routine_2 = 3;
                }
            }
            break;
        case 3:
            STAGE_GAME.value_174 = 0;
            pl->flags_BD &= ~0x40;
            wp->routine_1 = 4;
            wp->routine_2 = 0;
            break;
        case 4:
            if (!(Moji_flag & 0x800000))
            {
                Sound_fade_start(0x10);
                Fade_start(0xA);
                wp->routine_2++;
            }
            break;
        case 5:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Gauge_boss_clear();
                wp->routine_2++;
            }
            break;
        case 6:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_2++;
            }
            break;
        case 7:
            pl->value_76       = 0;
            pl->atari_off_flag = 0;
            pl->speed_44[0]    = 0;
            pl->speed_44[1]    = 0;
            pl->speed_44[2]    = 0;
            pl->flags_0 &= ~3;
            Sce_flag_on(0x1F);
            wp->routine_0 = 2;
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            break;
    }
}

void st0b_eve09_action_4(ST0B_EVENT *wp)
{
    ST0B_PL *pl;

    pl = ST0B_PL_PTR;
    switch (wp->routine_2)
    {
        case 0:
            if (Game_work.area_no == 3)
            {
                wp->zone_no_C = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            if (st0b_eve09_zone_check(wp, 2) != 0)
            {
                MojiTaskExec2(4, 7);
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 2:
            if (st0b_eve09_zone_check(wp, 2) != 0)
            {
                if (Moji_flag & 0x800000)
                {
                    Moji_task_kill(4);
                    Cd_subcmd(0, 1, 0);
                }
                MojiTaskExec2(4, 9);
                Gauge_open(st0b_w5a4_0c_obj, 0, 0, 0x50, 0x2C400040);
                st0b_w5a4_0c_obj->u_E.b.byte_E = 1;
                wp->timer_1C                   = 0;
                wp->routine_3                  = 0;
                wp->zone_no_C++;
                wp->routine_2++;
            }
            break;
        case 3:
            st0b_eve09_bgm_switch(wp);
            if (st0b_w5a4_0c_obj->life_6E <= 0)
            {
                if (st0b_eve09_gauge_check() != 0)
                {
                    if (Moji_flag & 0x800000)
                    {
                        Moji_task_kill(4);
                        Cd_subcmd(0, 1, 0);
                    }
                    wp->routine_3 = 0;
                    wp->routine_2++;
                }
                else
                {
                    wp->routine_1 = 5;
                    wp->routine_2 = 0;
                }
            }
            break;
        case 4:
            if (Player_control_off(pl) != 0)
            {
                MojiTaskExec2(0, 0x1F);
                wp->routine_2++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                Sound_fade_start(0x10);
                Sound_call(0x101, 0, 0);
                Fade_start(0xA);
                wp->routine_2++;
            }
            break;
        case 6:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                st0b_w5a4_0c_obj->routine_0 = 2;
                Gauge_boss_clear();
                Gauge_close(st0b_w5a4_0c_obj);
                wp->routine_2++;
            }
            break;
        case 7:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_2++;
            }
            break;
        case 8:
            Sce_flag_on(0x1D);
            wp->routine_0 = 2;
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            break;
    }
    if (wp->routine_2 < 4)
    {
        st0b_eve09_gauge_empty_check(wp);
    }
}

void st0b_eve09_action_5(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            Pl00_shot_enable_off(&Player_work);
            STAGE_PL.atari_off_flag   = 1;
            STAGE_PL.shot_enable_flag = 0;
            Sound_fade_start(0x10);
            if (Moji_flag & 0x08000000)
            {
                Moji_task_kill(0);
                Cd_subcmd(0, 1, 0);
            }
            MojiTaskExec2(0, 0x12);
            wp->routine_2++;
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Sound_call(0x101, 0, 0);
                Game_work.mode_0   = 0xA;
                STAGE_GAME.value_1 = 0;
                wp->routine_0      = 2;
                wp->routine_1      = 0;
                wp->routine_2      = 0;
            }
            break;
    }
}

void st0b_shl12_open(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)Open_SHL_WORK();
    if (obj != NULL)
    {
        obj->flags_0 = 1;
        obj->kind_2  = 0x12;
        if (wp->variant_3 == 0)
        {
            obj->position.x = 0x3200;
            obj->variant_3  = 1;
            obj->position.z = 0x400;
            obj->rotation.y = 0x400;
        }
        else
        {
            obj->variant_3  = 2;
            obj->position.x = 0xA00;
            obj->position.z = -0x2000;
            obj->rotation.y = 0x600;
            obj->flags_6 |= 0x20;
        }
        obj->position.y          = -1;
        obj->rotation.z          = 0;
        obj->rotation.x          = 0;
        obj->vel_xy_44.half[0]   = 0;
        obj->vel_xy_44.half[1]   = 0;
        obj->vel_z_48.half[0]    = 0;
        obj->position_fixed.v.x  = obj->position.x << 16;
        obj->position_fixed.v.y  = obj->position.y << 16;
        obj->position_fixed.v.z  = obj->position.z << 16;
        obj->position_prev       = obj->position;
        obj->position_fixed_prev = obj->position_fixed.v;
        obj->rotation_prev       = obj->rotation;
        st0b_shl12_obj           = obj;
    }
}

void st0b_w5a4_0c_open(ST0B_EVENT *wp)
{
    STAGE_OBJ *obj;

    obj = Open_WORK_5A4();
    if (obj != NULL)
    {
        obj->flags_0            = 1;
        obj->value_4            = 1;
        obj->kind_2             = 0xC;
        obj->variant_3          = 0;
        obj->position.x         = -0x200;
        obj->position.y         = -1;
        obj->position.z         = -0x1600;
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
        obj->rotation.y         = 0xC00;
        obj->u_C.b.byte_C       = st0b_shl12_obj->work_id_1;
        obj->u_E.b.byte_F       = 1;
        st0b_w5a4_0c_obj        = obj;
    }
}

sint32 st0b_eve09_zone_check(ST0B_EVENT *wp, sint32 arg)
{
    ST0B_ZONE *zone;
    STCOM_SVECTOR *pos;
    sint16 in;
    sint32 ret;

    ret = 0;
    switch (arg)
    {
        case 0:
            zone = &st0b_eve09_zone0_tbl[(sint8)wp->zone_no_C];
            break;
        case 1:
            zone = &st0b_eve09_zone1_tbl[(sint8)wp->zone_no_C];
            break;
        default:
            zone = &st0b_eve09_zone2_tbl[(sint8)wp->zone_no_C];
            break;
    }
    if (zone->kind_0 == 0xFF)
    {
        return 0;
    }
    pos = &Player_work.position;
    if (zone->kind_0 == 1)
    {
        if (zone->type_1 == 3)
        {
            if (Player_work.position.z > zone->z_4)
            {
                ret = 1;
            }
        }
        else if (Player_work.position.z < zone->z_4)
        {
            ret = 1;
        }
    }
    else
    {
        if (zone->kind_0 == 0)
        {
            in = pos->x > zone->x_2;
        }
        else
        {
            in = pos->x < zone->x_2;
        }
        if (in)
        {
            if (zone->type_1 == 3)
            {
                if (Player_work.position.z > zone->z_4)
                {
                    ret = 1;
                }
            }
            else if (zone->type_1 == 5)
            {
                if (Player_work.position.z < zone->z_4)
                {
                    ret = 1;
                }
            }
            else
            {
                ret = 1;
            }
        }
    }
    return ret;
}

void st0b_eve09_em_open(STAGE_OBJ *owner, sint32 kind, sint32 index, ST0B_PLACE *place)
{
    STAGE_OBJ *obj;
    ST0B_SETUP_2C *setup;

    obj = Open_EM_WORK();
    if (obj != NULL)
    {
        obj->flags_0            = 1;
        obj->position.x         = place->x;
        obj->position.y         = place->y;
        obj->position.z         = place->z;
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = place->angle;
        if (kind == 0x2C)
        {
            st0b_eve09_em_tbl[index] = obj;
            obj->kind_2              = 0x2C;
            setup                    = &st0b_eve09_em_setup_tbl[index];
            obj->value_4             = 0;
            obj->variant_3           = setup->variant_0;
            obj->u_C.b.byte_C        = setup->value_4[0];
            obj->u_C.b.byte_D        = setup->value_4[1];
            obj->u_E.b.byte_E        = setup->value_4[2];
            obj->u_E.b.byte_F        = setup->value_4[3];
        }
        else
        {
            st0b_eve09_em32_objs[index] = obj;
            obj->kind_2                 = 0x32;
            obj->variant_3              = 0;
            obj->value_4                = 2;
            obj->u_C.b.byte_C           = st0b_eve09_em32_setup_tbl[index].value_0[0];
            obj->u_C.b.byte_D           = st0b_eve09_em32_setup_tbl[index].value_0[1];
            obj->u_E.b.byte_E           = st0b_eve09_em32_setup_tbl[index].value_0[2];
        }
        obj->owner_308 = owner;
    }
}

void st0b_eve09_gauge_empty_check(ST0B_EVENT *wp)
{
    if (STAGE_GAME.ship_life == 0)
    {
        wp->routine_1 = 5;
        wp->routine_2 = 0;
    }
}

sint32 st0b_eve09_gauge_check(void)
{
    if (STAGE_GAME.ship_life > 0)
    {
        STAGE_GAME.value_174 = 0xFFFF;
        return 1;
    }
    return 0;
}

void st0b_eve09_bgm_switch(ST0B_EVENT *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (wp->timer_1C < 0x3C)
            {
                wp->timer_1C++;
                break;
            }
            Sound_fade_start(0x10);
            wp->timer_1C = 0;
            wp->routine_3++;
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Sound_call(0x2A, 0, 0);
                wp->routine_3++;
            }
            break;
        case 2: // an idle state: the switch needs it for retail's compare tree
            break;
    }
}

void st0b_eve0c_move(STAGE_OBJ *wp)
{
    st0b_eve0c_tbl[wp->routine_0](wp);
}

void st0b_eve0c_init(STAGE_OBJ *wp)
{
    wp->routine_1    = 0;
    wp->routine_2    = 0;
    wp->routine_3    = 0;
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->routine_0++;
}

// Scrolls four textures in VRAM: two 0x40-line strips by 2 lines a frame, two 0x20-line strips by
// 1.
void st0b_eve0c_main(STAGE_OBJ *wp)
{
    RECT rect;
    ST0B_DR_MOVE *p;
    sint32 ofs;

    ofs    = wp->routine_2;
    p      = ST0B_PACKET_PTR++;
    rect.x = 0x2D0;
    rect.y = 0x140 + ofs;
    rect.w = 0x10;
    rect.h = 0x40 - ofs;
    SetDrawMove(p, &rect, 0x2D0, 0x100);
    addPrim(&ST0B_LINK_PTR->ot_88, p);
    if (ofs != 0)
    {
        p      = ST0B_PACKET_PTR++;
        rect.y = 0x140;
        rect.h = ofs;
        SetDrawMove(p, &rect, 0x2D0, 0x140 - ofs);
        addPrim(&ST0B_LINK_PTR->ot_88, p);
    }
    if (ofs == 0)
    {
        wp->routine_2 = 0x3E;
    }
    else
    {
        wp->routine_2 -= 2;
    }
    ofs    = wp->routine_3;
    p      = ST0B_PACKET_PTR++;
    rect.x = 0x2C8;
    rect.y = 0x120 + ofs;
    rect.w = 8;
    rect.h = 0x20 - ofs;
    SetDrawMove(p, &rect, 0x2C8, 0x100);
    addPrim(&ST0B_LINK_PTR->ot_88, p);
    if (ofs != 0)
    {
        p      = ST0B_PACKET_PTR++;
        rect.y = 0x120;
        rect.h = ofs;
        SetDrawMove(p, &rect, 0x2C8, 0x120 - ofs);
        addPrim(&ST0B_LINK_PTR->ot_88, p);
    }
    if (ofs == 0)
    {
        wp->routine_3 = 0x1F;
    }
    else
    {
        wp->routine_3 -= 1;
    }
    ofs    = wp->u_C.b.byte_C;
    p      = ST0B_PACKET_PTR++;
    rect.x = 0x370;
    rect.y = 0x140 + ofs;
    rect.w = 0x10;
    rect.h = 0x40 - ofs;
    SetDrawMove(p, &rect, 0x370, 0x100);
    addPrim(&ST0B_LINK_PTR->ot_88, p);
    if (ofs != 0)
    {
        p      = ST0B_PACKET_PTR++;
        rect.y = 0x140;
        rect.h = ofs;
        SetDrawMove(p, &rect, 0x370, 0x140 - ofs);
        addPrim(&ST0B_LINK_PTR->ot_88, p);
    }
    if (ofs == 0)
    {
        wp->u_C.b.byte_C = 0x3E;
    }
    else
    {
        wp->u_C.b.byte_C -= 2;
    }
    ofs    = wp->u_C.b.byte_D;
    p      = ST0B_PACKET_PTR++;
    rect.x = 0x368;
    rect.y = 0x160 + ofs;
    rect.w = 8;
    rect.h = 0x20 - ofs;
    SetDrawMove(p, &rect, 0x368, 0x140);
    addPrim(&ST0B_LINK_PTR->ot_88, p);
    if (ofs != 0)
    {
        p      = ST0B_PACKET_PTR++;
        rect.y = 0x160;
        rect.h = ofs;
        SetDrawMove(p, &rect, 0x368, 0x160 - ofs);
        addPrim(&ST0B_LINK_PTR->ot_88, p);
    }
    if (ofs == 0)
    {
        wp->u_C.b.byte_D = 0x1F;
    }
    else
    {
        wp->u_C.b.byte_D -= 1;
    }
}

void st0b_obj_nop_183fc(void)
{
}

void st0b_w50_15_variant_0_1(STAGE_FX *wp)
{
    wp->value_38.words.fraction += 2;
    wp->value_38.words.integer--;
    if (wp->value_38.words.integer == -100)
    {
        wp->routine_1++;
    }
}

void st0b_obj_nop_18448(void)
{
}

void st0b_w50_15_variant_0_3(STAGE_FX *wp)
{
    wp->value_38.words.fraction -= 2;
    wp->value_38.words.integer++;
    if (wp->value_38.words.integer == 0)
    {
        wp->routine_1 = 0;
    }
}

void st0b_w50_15_variant_0(STAGE_OBJ *wp)
{
    st0b_w50_15_variant_0_tbl[wp->routine_1](wp);
}

void st0b_obj_nop_184b8(void)
{
}

void st0b_w50_15_variant_1_1(STAGE_FX *wp)
{
    wp->value_38.words.fraction -= 2;
    wp->value_38.words.integer++;
    if (wp->value_38.words.integer == 100)
    {
        wp->routine_1++;
    }
}

void st0b_obj_nop_18504(void)
{
}

void st0b_w50_15_variant_1_3(STAGE_FX *wp)
{
    wp->value_38.words.fraction += 2;
    wp->value_38.words.integer--;
    if ((sint16)wp->value_38.words.fraction == 0)
    {
        wp->routine_1 = 0;
    }
}

void st0b_w50_15_variant_1(STAGE_OBJ *wp)
{
    st0b_w50_15_variant_1_tbl[wp->routine_1](wp);
}

void st0b_w50_15_variant_2_0(void)
{
}

void st0b_w50_15_variant_2_1(STAGE_OBJ *wp)
{
    wp->u_C.timer += 0x11;
}

void st0b_w50_15_variant_2(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        st0b_w50_15_variant_2_0();
        return;
    }
    st0b_w50_15_variant_2_1(wp);
}

void st0b_w50_15_move(ST0B_WHEEL *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR unused_sv; // unused: retail's frame has room for it and the two matrices below
    STAGE_PANEL_MATRIX rot;
    STAGE_PANEL_MATRIX unused_m[2];
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 4;
        Model_work_init(wp, &wp->variant_3);
        wp->value_10 = 0;
        wp->color_40 = 0x808080;
        wp->routine_0++;
    }
    st0b_w50_15_variant_tbl[wp->variant_3](wp);
    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[3] = 0;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    scale.x = scale.y = scale.z = 0x1000;
    ScaleMatrix(&wp->matrix.m, &scale);
    rot.words[0] = 0x1000;
    rot.words[2] = 0x1000;
    rot.words[4] = 0x1000;
    rot.words[1] = 0;
    rot.words[3] = 0;
    rot.words[5] = 0;
    rot.words[6] = 0;
    rot.words[7] = 0;
    RotMatrixZ(wp->angle_C, &rot.m);
    MulMatrix(&wp->matrix.m, &rot.m);
}

void st0b_event_27_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_room     = arg0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    Room_entry_stage    = (uint8)Game_work.stage_no;
}

void st0b_event_27_pl_pose_0(ST0B_OBJ *wp)
{
    if (wp->u_C.b.byte_D == 0)
    {
        wp->demo_seq_no = 0;
        wp->u_C.b.byte_D++;
    }
}

void st0b_event_27_pl_pose_1(ST0B_OBJ *wp)
{
    sint8 temp_v1;

    temp_v1 = wp->u_C.b.byte_D;
    switch (temp_v1)
    {
        case 0:
            wp->demo_seq_no  = 0xD;
            wp->u_E.b.byte_E = 0;
            wp->u_C.b.byte_D++;
            return;
        case 1:
            wp->u_E.b.byte_E++;
            wp->value_430 += 0xFFFB0000;
            if (wp->u_E.b.byte_E == 0x1E)
            {
                wp->u_C.b.byte_C = 0;
                wp->u_C.b.byte_D = 0;
            }
            return;
    }
}

void st0b_event_27_pl_pose_2(ST0B_OBJ *wp)
{
    sint8 temp_v1;

    temp_v1 = wp->u_C.b.byte_D;
    switch (temp_v1)
    {
        case 0:
            wp->demo_seq_no = 0xC;
            wp->u_C.b.byte_D++;
            return;
        case 1:
            wp->value_430 += 0x50000;
            return;
    }
}

void st0b_event_27_pl_pose_3(ST0B_OBJ *wp)
{
    if (wp->u_C.b.byte_D == 0)
    {
        wp->demo_seq_no = 0x80;
        wp->eyes_168    = 0;
        wp->mouth_169   = 0;
        wp->u_C.b.byte_D++;
    }
}

void st0b_event_27_pl_update(STAGE_PL_SCRIPT *wp)
{
    st0b_event_27_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st0b_event_script_step_0(STAGE_ROOM *wp)
{
    ST0B_PL *pl;

    pl = (ST0B_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0b_event_27_entry_set(2);
            STAGE_PL.fixed_428.x = 0xFE000000;
            STAGE_PL.fixed_428.z = 0xFE000000;
            STAGE_PL.fixed_428.y = 0xFEFF0000;
        }
        else
        {
            st0b_event_27_entry_set(0);
            STAGE_PL.fixed_428.x = 0xC000000;
            STAGE_PL.fixed_428.z = 0x14000000;
            STAGE_PL.fixed_428.y = 0xFFFF0000;
        }
        pl->demo_rot_y = 0x800;
    }
    if (wp->frame_10 == 0xA)
    {
        pl->routine_C = 1;
        pl->value_D   = 0;
    }
}

void st0b_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_FX *fx;

    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0b_event_27_entry_set(6);
        }
        else
        {
            st0b_event_27_entry_set(1);
        }
        child          = wp->child_24;
        child->flags_0 = (uint8)child->flags_0 | 2;
    }
    if (wp->frame_10 == 5)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->x_1C    = 0x85;
            fx->y_1E    = -0x16E;
            fx->timer_D = 0;
            fx->z_20    = -0xC8;
        }
    }
    if (wp->frame_10 == 0x72)
    {
        child            = wp->child_24;
        child->routine_1 = 1;
    }
    if (wp->frame_10 == 0xAC)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
    }
}

void st0b_event_script_step_2(STAGE_ROOM *wp)
{
    ST0B_PL *pl;

    pl = (ST0B_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0b_event_27_entry_set(2);
        }
        else
        {
            st0b_event_27_entry_set(0);
        }
        wp->child_24->flags_0 &= ~2;
        pl->routine_C = 3;
        pl->value_D   = 0;
    }
    if (wp->frame_10 == 1)
    {
        pl->flags_0 &= ~1;
    }
    if (wp->frame_10 == 0x14)
    {
        pl->flags_0 |= 1;
    }
}

void st0b_event_script_step_3(STAGE_ROOM *wp)
{
    ST0B_PL *pl;

    pl = (ST0B_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        wp->child_28->flags_0 = (uint8)wp->child_28->flags_0 | 2;
        wp->child_2C->flags_0 = (uint8)wp->child_2C->flags_0 | 2;
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0b_event_27_entry_set(7);
        }
        else
        {
            st0b_event_27_entry_set(2);
        }
        pl->fixed_428.x = 0;
        pl->fixed_428.z = 0;
        pl->fixed_428.y = 0;
        pl->value_D     = 0;
        pl->routine_C   = 0;
    }
    if (wp->frame_10 == 0xF)
    {
        wp->child_28->routine_1++;
        wp->child_2C->routine_1++;
    }
    if (wp->frame_10 == 0x46)
    {
        pl->routine_C = 2;
        pl->value_D   = 0;
    }
}

void st0b_event_init(STAGE_ROOM *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Obj_work_flag_change(0x56, 0x80);
    if (STAGE_GAME.stage_no == 0xB)
    {
        Sce_camera_work.cmd_C0 = st0b_event_camera_1;
    }
    else
    {
        Sce_camera_work.cmd_C0 = st0b_event_camera_0;
    }
    wp->script_A4 = st0b_event_script;
    for (i = 0; i < 10; i++)
    {
        Sce_slot_open(&st0b_event_slot_tbl[i]);
    }
    STAGE_PL.routine_0 = 3;
    STAGE_PL.routine_1 = 1;
    STAGE_PL.value_C   = 0;
}

void st0b_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st0b_event_27_run(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Sound_fade_start(0x10);
                Sound_se_stop_all();
                if (STAGE_GAME.stage_no == 0xB)
                {
                    Cd_xa_play_id(0x20010013);
                }
                else
                {
                    Cd_xa_play_id(0x2000000E);
                }
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x17;
                wp->routine_4++;
            }
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 3:
            st0b_event_init((STAGE_ROOM *)wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            // fall through
        case 5:
            st0b_event_step_call(wp);
            st0b_event_27_pl_update((STAGE_PL_SCRIPT *)&Player_work);
            if (Room_entry_mode_A[0] == -1)
            {
                Room_entry_dest_x = STAGE_PL.fixed_428.x >> 16;
                Room_entry_dest_y = STAGE_PL.fixed_428.y >> 16;
                Room_entry_dest_z = STAGE_PL.fixed_428.z >> 16;
                Room_entry_rot    = STAGE_PL.rot_saved_y;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0 && Sound_fade_flags == 0)
            {
                if (STAGE_GAME.stage_no == 0xB)
                {
                    Room_entry_mode_A[0] = 2;
                    Room_entry_stage     = 0x14;
                    Room_entry_dest_x    = 0x100;
                    Room_entry_dest_y    = -1;
                    Room_entry_dest_z    = -0x7300;
                    Room_entry_room      = 0;
                    Room_entry_rot       = 0;
                    Room_entry_flags     = 0;
                    Room_entry_fade_out  = 0xFF;
                    Room_entry_fade_in   = 2;
                }
                else
                {
                    Room_entry_mode_A[0] = 2;
                    Room_entry_stage     = 0xE;
                    Room_entry_dest_x    = -0xC6B;
                    Room_entry_dest_y    = -0x181;
                    Room_entry_dest_z    = 0xB00;
                    Room_entry_rot       = 0x400;
                    Room_entry_room      = 0;
                    Room_entry_flags     = 0;
                    Room_entry_fade_out  = 0xFF;
                    Room_entry_fade_in   = 2;
                }
                wp->flags_0 = 0;
                Cd_subcmd(0, 1, 0);
                Player_work.flags_0 |= 1;
                Player_control_on(&Player_work);
            }
            break;
    }
}
