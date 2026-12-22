#include "common.h"
#include "st09.h"

// The puncher of ST00 (st00_puncher_move) in this stage: a large enemy with two arms
// (st09_puncher_arm_move) that charges, slams the ground and launches its fists.
void st09_puncher_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st09_puncher_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->ctl.flags_0 & 0x10)
    {
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move(wp);
        }
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x100, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 8))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0xD0, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                      ctl->power_8 | 0x4880008, 0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st09_puncher_init(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 life;

    ctl = &wp->ctl;
    if ((((ST09_PAIR_CTL *)&wp->ctl)->part_34 = Open_SHL_WORK()) != NULL)
    {
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->flags_0      = 0x25;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->kind_2       = 0xA;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->variant_3    = 0;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->u_C.b.byte_C = wp->work_id_1;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->u_C.b.byte_D = 2;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->u_E.b.byte_E = 0x40;
        ((ST09_PAIR_CTL *)&wp->ctl)->part_34->u_E.b.byte_F = 1;
    }
    else
    {
        Close_WORK_5A4(wp);
    }
    if ((((ST09_PAIR_CTL *)ctl)->part_38 = Open_SHL_WORK()) != NULL)
    {
        ((ST09_PAIR_CTL *)ctl)->part_38->flags_0      = 0x25;
        ((ST09_PAIR_CTL *)ctl)->part_38->kind_2       = 0xA;
        ((ST09_PAIR_CTL *)ctl)->part_38->variant_3    = 1;
        ((ST09_PAIR_CTL *)ctl)->part_38->u_C.b.byte_C = wp->work_id_1;
        ((ST09_PAIR_CTL *)ctl)->part_38->u_C.b.byte_D = 4;
        if (wp->variant_3 != 0)
        {
            ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E = 1;
        }
        else
        {
            ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E = 0;
        }
    }
    else
    {
        Close_WORK_5A4(wp);
        Close_SHL_WORK(((ST09_PAIR_CTL *)ctl)->part_34);
    }
    wp->rotation.x          = 0;
    wp->rotation.z          = 0;
    *(uint32 *)&wp->turn_64 = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    ctl->flags_0             = 0x1E;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->power_8 = 0;
    ctl->hit_14              = 0;
    ctl->value_18            = 0;
    Search_Player_Init(ctl->track_24, Work_5A4_param_tbl[wp->kind_2][wp->variant_3].track_F, -0x60);
    life                 = Work_5A4_param_tbl[wp->kind_2][wp->variant_3].life_8 << 5;
    wp->box_78           = st09_puncher_box;
    wp->data_10          = NULL;
    wp->life_6E          = life;
    wp->life_max_B0      = life;
    wp->life_prev_B2     = life;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    if (wp->variant_3 != 0)
    {
        ST09_OBJ_PART(wp)[1].hide_3 = -1;
        wp->routine_0               = 1;
        wp->routine_1               = 0;
        *(uint16 *)&wp->routine_2   = 0;
        EM_Char_Set(wp, 0, 0);
        Gauge_open(wp, 0, 0, 0x51, 0x203050);
    }
    else
    {
        wp->routine_0             = 4;
        wp->routine_1             = 0xE;
        *(uint16 *)&wp->routine_2 = 0;
        EM_Char_Set(wp, 1, 0);
    }
    wp->scale.v.pad = 0x4210;
}

void st09_puncher_main(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    if (Search_Player(ctl->track_24, wp) != 0)
    {
        wp->ctl.flags_0 |= 0x20;
    }
    else
    {
        wp->ctl.flags_0 &= ~0x20;
    }
    if (ctl->flags_0 & 2)
    {
        st09_puncher_damage(wp);
    }
    st09_puncher_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        if (wp->life_6E <= 0)
        {
            wp->routine_1 = 0;
            if (Game_work.stage_no == 0 && !(ctl->flags_0 & 0x40))
            {
                ctl->flags_0 |= 0x40;
                Sce_flag_on(0x606);
                Gauge_close(wp);
            }
        }
        else
        {
            switch (wp->routine_1)
            {
                case 3:
                    wp->routine_1 = wp->param_D;
                    break;
                case 0:
                case 4:
                    wp->routine_1 = 3;
                    wp->param_D   = 1;
                    break;
                case 2:
                    wp->routine_1 = 1;
                    break;
                default:
                    if (ctl->flags_0 & 0x20)
                    {
                        wp->routine_1 = 1;
                    }
                    else
                    {
                        wp->routine_1 = 0;
                    }
                    break;
            }
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
}

void st09_puncher_route_main(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    if (Search_Player(ctl->track_24, wp) != 0)
    {
        wp->ctl.flags_0 |= 0x20;
    }
    else
    {
        wp->ctl.flags_0 &= ~0x20;
    }
    if (ctl->flags_0 & 2)
    {
        st09_puncher_damage(wp);
    }
    st09_puncher_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 3:
            case 10:
                wp->routine_1 = wp->param_D;
                break;
            case 4:
                if (wp->life_6E <= 0)
                {
                    wp->routine_1 = 5;
                    break;
                }
                // fall through
            default:
                wp->routine_1 = 8;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (*(sint16 *)&ctl->u_3C != 0) // a signed timer here
    {
        (*(sint16 *)&ctl->u_3C)--;
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x100, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 8))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0xD0, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                      ctl->power_8 | 0x4880000, 0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st09_puncher_close(ST09_PAIR_OBJ *wp)
{
    Close_WORK_5A4(wp);
    Close_SHL_WORK(wp->child_514);
    Close_SHL_WORK(wp->child_518);
}

void st09_puncher_wait(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if ((ctl->flags_0 & 0x20) || (ctl->hit_14 & 0xFFFFFF))
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st09_puncher_walk(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.timer_4 = 0x50;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (wp->dist_80 < 0xC8000)
            {
                wp->anim_AC = wp->anim_prev_AD;
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x80, &pl->position_fixed,
                                  pl->rotation.y, 0x800) != 0)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 3;
                    wp->param_D   = 6;
                }
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (--ctl->timer_4 < 0)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x80, &pl->position_fixed,
                                  pl->rotation.y, 0x800) != 0)
                {
                    wp->routine_1 = 2;
                }
                else
                {
                    wp->routine_1 = 3;
                    wp->param_D   = 2;
                }
                *(uint16 *)&wp->routine_2 = 0;
                ctl->level_6              = 0x3C;
            }
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &pl->position, wp->rotation.y, 0x20)) &
                             0xFFF;
            Obj_pos_set(wp, 0x100, 0, 0);
            hit = Scr_collision_check(wp);
            if (!(((STAGE_OBJ *)wp)->frame_A4 & 3))
            {
                Sound_call2(0xC8, &wp->position);
            }
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 3;
                wp->param_D               = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->routine_1             = 3;
                wp->param_D               = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
            }
            break;
    }
}

// Walks while the player stays in the room's area; runs at the player when close.
void st09_puncher_patrol(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    sint32 dz;
    sint32 dx;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            dx = pl->position.x - st09_puncher_route_area.x;
            dz = pl->position.z - st09_puncher_route_area.z;
            if ((uint32)dx < (uint32)st09_puncher_route_area.w &&
                (uint32)dz < (uint32)st09_puncher_route_area.d)
            {
                wp->routine_1             = 0xA;
                wp->param_D               = 9;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            dx = STAGE_PL.position.x - st09_puncher_room_area.x;
            dz = STAGE_PL.position.z - st09_puncher_room_area.z;
            if ((uint32)st09_puncher_room_area.w < (uint32)dx ||
                (uint32)st09_puncher_room_area.d < (uint32)dz)
            {
                wp->routine_1             = 0;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            if (wp->dist_80 < 0xC8000)
            {
                wp->anim_AC = wp->anim_prev_AD;
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x80, &pl->position_fixed,
                                  pl->rotation.y, 0x800) != 0)
                {
                    wp->routine_1 = 0xD;
                }
                else
                {
                    wp->routine_1 = 3;
                    wp->param_D   = 0xD;
                }
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (*(sint16 *)&ctl->u_3C == 0 && wp->dist_80 > 0x200000)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                                  pl->rotation.y, 0x800) != 0)
                {
                    wp->routine_1 = 0xC;
                }
                else
                {
                    wp->routine_1 = 3;
                    wp->param_D   = 0xC;
                }
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            Obj_pos_set(wp, 0x100, 0, 0);
            Scr_collision_check(wp);
            if (!(((STAGE_OBJ *)wp)->frame_A4 & 3))
            {
                Sound_call2(0xC8, &wp->position);
            }
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            dx                   = wp->position.x - st09_puncher_walk_area.x;
            dz                   = wp->position.z - st09_puncher_walk_area.z;
            if ((uint32)st09_puncher_walk_area.w < (uint32)dx ||
                (uint32)st09_puncher_walk_area.d < (uint32)dz)
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 0xB;
                *(uint16 *)&wp->routine_2 = 0;
            }
            break;
    }
}

void st09_puncher_charge(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 hit;
    sint32 i;
    STAGE_PL_VIEW *pl;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 2;
            wp->ctl.power_8 = 0;
            wp->ctl.timer_4 = wp->ctl.level_6;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0 || (ctl->hit_14 & 0x2000000) || wp->dist_80 < 0x48000)
            {
                ctl->flags_0 |= 1;
                break;
            }
            Obj_pos_set(wp, 0x200, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 3;
                wp->param_D               = 2;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                ctl->level_6              = ctl->timer_4;
            }
            else if (hit & 0xF00)
            {
                wp->routine_1             = 3;
                wp->param_D               = 2;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                ctl->level_6              = ctl->timer_4;
            }
            else if (Angle_range_check(&pl->position_fixed, pl->rotation.y, 0x800,
                                       &wp->position_fixed, wp->rotation.y, 0x400) != 0)
            {
                wp->routine_1             = 3;
                wp->param_D               = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                ctl->level_6              = ctl->timer_4;
            }
            else if (wp->step_flag_A6 == 1)
            {
                for (i = 0; i < 3; i++)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0   = 5;
                        fx->kind_2    = 0x80;
                        fx->variant_3 = 0x42;
                        Obj_pos_set(wp, st09_puncher_charge_dust_offset_tbl[i], 0, 0);
                        fx->sprite.position   = wp->position;
                        fx->sprite.position.y = Scr_height_check(wp);
                        wp->position          = wp->position_prev;
                        wp->position_fixed    = wp->position_fixed_prev;
                    }
                }
                Swing_Camera2(0x1E, 0x7D0, 0x1388, &wp->position);
                Sound_call2(0xC2, &wp->position);
            }
            break;
    }
}

void st09_puncher_route_charge(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    ST09_ROUTE *rec;
    sint32 dx;
    sint32 dz;
    sint32 i;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2                         = 1;
            wp->anim_AC                           = 2;
            wp->ctl.timer_4                       = 0x20;
            wp->ctl.power_8                       = 0;
            ((ST09_ROUTE_CTL *)&wp->ctl)->step_3E = 0;
            wp->ctl.flags_0 &= ~4;
            if (wp->rotation.y > 0x800)
            {
                ((ST09_ROUTE_CTL *)&wp->ctl)->route_40 = st09_puncher_route_0;
            }
            else
            {
                ((ST09_ROUTE_CTL *)&wp->ctl)->route_40 = st09_puncher_route_1;
            }
            // fall through
        case 1:
            rec = (ST09_ROUTE *)(((ST09_ROUTE_CTL *)ctl)->step_3E * sizeof(ST09_ROUTE) +
                                 (uint32)((ST09_ROUTE_CTL *)ctl)
                                     ->route_40); // offset first, as retail adds
            dx  = wp->position.x - rec->x_4;
            dz  = wp->position.z - rec->z_6;
            if ((uint32)dx < (uint32)rec->w_8 && (uint32)dz < (uint32)rec->d_A)
            {
                if (--ctl->timer_4 < 0)
                {
                    ctl->timer_4 = 0x20;
                    if (++((ST09_ROUTE_CTL *)ctl)->step_3E < 4)
                    {
                        goto puff;
                    }
                    wp->routine_2 = 2;
                    wp->anim_AC   = 2;
                    ctl->timer_4  = 0x20;
                    goto walk;
                }
                wp->anim_AC = 3;
                wp->rotation.y =
                    (wp->rotation.y +
                     ((ST09_ROUTE_CTL *)ctl)->route_40[((ST09_ROUTE_CTL *)ctl)->step_3E].turn_0) &
                    0xFFF;
                break;
            }
            wp->anim_AC = 2;
            Obj_pos_set(wp, 0x200, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
        puff:
            if (wp->step_flag_A6 & 1)
            {
                for (i = 0; i < 3; i++)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0   = 5;
                        fx->kind_2    = 0x80;
                        fx->variant_3 = 0x42;
                        fx->value_D   = 2;
                        Obj_pos_set(wp, st09_puncher_route_charge_dust_offset_tbl[i], 0, 0);
                        fx->sprite.position   = wp->position;
                        fx->sprite.position.y = Scr_height_check(wp);
                        wp->position          = wp->position_prev;
                        wp->position_fixed    = wp->position_fixed_prev;
                    }
                }
                Swing_Camera2(0x1E, 0x7D0, 0x1388, &wp->position);
                Sound_call2(0xC2, &wp->position);
            }
            break;
        case 2:
        walk:
            Obj_pos_set(wp, 0x200, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->step_flag_A6 & 1)
            {
                for (i = 0; i < 3; i++)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0   = 5;
                        fx->kind_2    = 0x80;
                        fx->variant_3 = 0x42;
                        fx->value_D   = 2;
                        Obj_pos_set(wp, st09_puncher_route_charge_dust_offset_tbl[i], 0, 0);
                        fx->sprite.position = wp->position;
                        wp->position        = wp->position_prev;
                        wp->position_fixed  = wp->position_fixed_prev;
                    }
                }
                Swing_Camera2(0x1E, 0x7D0, 0x1388, &wp->position);
                Sound_call2(0xC2, &wp->position);
            }
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 5;
            }
            break;
    }
}

void st09_puncher_turn(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    sint16 turn;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            turn          = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) / 12;
            ctl->timer_4  = 0xC;
            ctl->power_8  = 0;
            wp->turn_66   = STCOM_ABS(turn);
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                             wp->rotation.y, wp->turn_66)) &
                             0xFFF;
            if (((STAGE_OBJ *)wp)->frame_A4 & 1)
            {
                Sound_call2(0xC8, &wp->position);
            }
            break;
    }
}

void st09_puncher_route_turn(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    STCOM_SVECTOR target;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            if (wp->rotation.y > 0x800)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                             STAGE_PL.rotation.y, 0x800) == 0)
                {
                    target.x = st09_puncher_route_0_area_3 +
                               ((sint16)st09_puncher_route_0_area_3_w >> 1);
                    target.y = 0;
                    target.z = st09_puncher_route_0_area_3_z +
                               ((sint16)st09_puncher_route_0_area_3_d >> 1);
                }
                else
                {
                    target.x = st09_puncher_route_0_area_0 +
                               ((sint16)st09_puncher_route_0_area_0_w >> 1);
                    target.y = 0;
                    target.z = st09_puncher_route_0_area_0_z +
                               ((sint16)st09_puncher_route_0_area_0_d >> 1);
                }
            }
            else
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                             STAGE_PL.rotation.y, 0x800) != 0)
                {
                    target.x = st09_puncher_route_0_area_3 +
                               ((sint16)st09_puncher_route_0_area_3_w >> 1);
                    target.y = 0;
                    target.z = st09_puncher_route_0_area_3_z +
                               ((sint16)st09_puncher_route_0_area_3_d >> 1);
                }
                else
                {
                    target.x = st09_puncher_route_0_area_0 +
                               ((sint16)st09_puncher_route_0_area_0_w >> 1);
                    target.y = 0;
                    target.z = st09_puncher_route_0_area_0_z +
                               ((sint16)st09_puncher_route_0_area_0_d >> 1);
                }
            }
            wp->turn_66  = Muku(&wp->position, &target, wp->rotation.y, 0x800) / 12;
            ctl->timer_4 = 0xC;
            ctl->power_8 = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            if (((STAGE_OBJ *)wp)->frame_A4 & 1)
            {
                Sound_call2(0xC8, &wp->position);
            }
            if (--ctl->timer_4 <= 0)
            {
                if (wp->rotation.y > 0x800)
                {
                    wp->rotation.y = 0xC00;
                }
                else
                {
                    wp->rotation.y = 0x400;
                }
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st09_puncher_turn_around(STAGE_OBJ *wp)
{
    STAGE_OBJ_HW *hw;

    hw = &wp->u_4E0.hw;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            hw->timer_4   = 0x10;
            hw->vec_8.x   = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + 0x80) & 0xFFF;
            if (wp->frame_A4 & 1)
            {
                Sound_call2(0xC8, &wp->position);
            }
            if (--hw->timer_4 <= 0)
            {
                hw->value_0 |= 1;
            }
            break;
    }
}

void st09_puncher_recoil(STAGE_OBJ *wp)
{
    STAGE_OBJ_HW *hw;

    hw = &wp->u_4E0.hw;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2         = 1;
            wp->anim_AC           = 4;
            wp->vel_xy_44.half[0] = 0;
            wp->u_4E0.hw.timer_4  = 0x1C;
            wp->u_4E0.hw.vec_8.x  = 0;
            wp->u_4E0.hw.value_0 &= ~4;
            // fall through
        case 1:
            if (--hw->timer_4 <= 0)
            {
                hw->value_0 |= 5;
            }
            Obj_pos_set(wp, wp->vel_xy_44.half[0] << 3, 0, 0);
            Scr_collision_check(wp);
            wp->position.y         = Scr_height_check(wp);
            wp->position_fixed.v.y = wp->position.y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->position         = wp->position_prev;
                wp->position_fixed.v = wp->position_fixed_prev;
            }
            break;
    }
}

void st09_puncher_die(STAGE_STCOM15_WORK_4E0 *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    STCOM_SVECTOR pos;
    STCOM_FIXED_VECTOR fixed;
    sint16 i;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->routine_3 = 0;
            ctl->timer_4  = 0x12;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2    = 2;
                wp->anim_AC      = 4;
                wp->anim_prev_AD = 0xFF;
                ctl->timer_4     = 4;
            }
            else
            {
                if ((ctl->timer_4 & 3) == 0)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0    = 5;
                        fx->kind_2     = 0x80;
                        fx->variant_3  = 0x40;
                        pos            = wp->position;
                        fixed          = wp->position_fixed;
                        wp->rotation.y = (wp->rotation.y + D_8011E25C[wp->routine_3]) & 0xFFF;
                        wp->position   = wp->joints_180[wp->routine_3];
                        Obj_pos_set(wp, 0xB40, 0, 0);
                        fx->sprite.position = wp->position;
                        wp->position        = pos;
                        wp->position_fixed  = fixed;
                        wp->rotation.y      = (wp->rotation.y - D_8011E25C[wp->routine_3]) & 0xFFF;
                    }
                    wp->routine_3++;
                }
                break;
            }
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2    = 3;
            wp->velocity.v.y = 0;
            wp->accel.y      = 4;
            for (i = 6; i < 12; i++)
            {
                ST09_PART_FLAGS_F8(wp)[i].hide_3 = -1;
            }
            // fall through
        case 3:
            Obj_pos_set(wp, 0, wp->velocity.v.y << 4, 0);
            wp->velocity.v.y += wp->accel.y;
            wp->position.y -= 0x46;
            wp->position_fixed.y = wp->position.y << 16;
            if (Scr_collision_check(wp) & 0x1000)
            {
                wp->flags_0 &= ~2;
                i = Angle_range_check(&pl->position_fixed, pl->rotation.y, 0x800,
                                      &wp->position_fixed, wp->rotation.y, 0x400);
                if (!(((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                {
                    if ((((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 0x10) || i != 0)
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_34->routine_1 = 2;
                    }
                    else
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_34->routine_1 = 1;
                    }
                }
                if (!(((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                {
                    if ((((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 0x10) || i != 0)
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_38->routine_1 = 2;
                    }
                    else
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_38->routine_1 = 1;
                    }
                }
                *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
                for (i = 0; i < 6; i++)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx == NULL)
                    {
                        break;
                    }
                    fx->flags_0                      = 5;
                    fx->kind_2                       = 0x80;
                    fx->variant_3                    = 0x40;
                    fx->sprite.position              = wp->joints_180[i];
                    ST09_PART_FLAGS_F8(wp)[i].hide_3 = -1;
                }
                wp->routine_2 = 4;
            }
            wp->position.y += 0x46;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 4:
            if ((((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1) &&
                (((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
            {
                Gauge_close(wp);
                Close_WORK_5A4(wp);
                Close_SHL_WORK(((ST09_PAIR_CTL *)ctl)->part_34);
                Close_SHL_WORK(((ST09_PAIR_CTL *)ctl)->part_38);
                Obj_item_drop_n(wp, &wp->joints_180[0], wp->variant_3);
            }
            break;
    }
}

void st09_puncher_slam(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 i;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0xB;
            ctl->timer_4  = 0xD;
            ctl->power_8  = 0;
            Sound_call2(0xBF, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2                                          = 2;
            ctl->timer_4                                           = 0xA;
            ((ST09_PAIR_CTL *)ctl)->part_34->routine_1             = 3;
            ((ST09_PAIR_CTL *)ctl)->part_38->routine_1             = 3;
            *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
            *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC++;
            ctl->timer_4 = 0x14;
            Sound_call2(0xC0, &wp->position);
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 4;
                ctl->timer_4  = 0xA;
            }
            else
            {
                if (ctl->timer_4 == 3)
                {
                    for (i = 0; i < 3; i++)
                    {
                        fx = Open_EFFECT_WORK();
                        if (fx != NULL)
                        {
                            fx->flags_0   = 5;
                            fx->kind_2    = 0x80;
                            fx->variant_3 = 0x42;
                            Obj_pos_set(wp, st09_puncher_slam_dust_offset_tbl[i], 0, 0);
                            fx->sprite.position = wp->position;
                            wp->position        = wp->position_prev;
                            wp->position_fixed  = wp->position_fixed_prev;
                        }
                    }
                    Swing_Camera2(0x1E, 0x7D0, 0x1388, &wp->position);
                    Sound_call2(0xC1, &wp->position);
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 5;
            wp->anim_AC++;
            ctl->timer_4 = 0xF;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st09_puncher_route_slam(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 i;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0xB;
            ctl->timer_4  = 0xD;
            ctl->power_8  = 0;
            Sound_call2(0xBF, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2                                          = 2;
            ctl->timer_4                                           = 0xA;
            ((ST09_PAIR_CTL *)ctl)->part_34->routine_1             = 3;
            ((ST09_PAIR_CTL *)ctl)->part_38->routine_1             = 3;
            *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
            *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC++;
            ctl->timer_4 = 0x14;
            Sound_call2(0xC0, &wp->position);
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 4;
                ctl->timer_4  = 0xA;
            }
            else
            {
                if (ctl->timer_4 == 3)
                {
                    for (i = 0; i < 3; i++)
                    {
                        fx = Open_EFFECT_WORK();
                        if (fx != NULL)
                        {
                            fx->flags_0   = 5;
                            fx->kind_2    = 0x80;
                            fx->variant_3 = 0x42;
                            fx->value_D   = 2;
                            Obj_pos_set(wp, st09_puncher_route_slam_dust_offset_tbl[i], 0, 0);
                            fx->sprite.position = wp->position;
                            wp->position        = wp->position_prev;
                            wp->position_fixed  = wp->position_fixed_prev;
                        }
                    }
                    Swing_Camera2(0x1E, 0x7D0, 0x1388, &wp->position);
                    Sound_call2(0xC1, &wp->position);
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 5;
            wp->anim_AC++;
            ctl->timer_4 = 0xF;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                if (wp->dist_80 < 0xC8000)
                {
                    wp->routine_1             = 3;
                    wp->param_D               = 0xD;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->anim_AC               = wp->anim_prev_AD;
                }
                else
                {
                    wp->routine_1             = 0xA;
                    wp->param_D               = 8;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->anim_AC               = wp->anim_prev_AD;
                }
            }
            break;
    }
}

void st09_puncher_punch(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 6;
            ctl->timer_4  = 0x32;
            ctl->power_8  = 0;
            ctl->flags_0 &= ~4;
            Sound_call2(0xC3, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC++;
                ctl->timer_4 = 0x14;
            }
            else
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x100, &pl->position_fixed,
                                  pl->rotation.y, 0x800) == 0)
                {
                    wp->routine_2 = 4;
                    wp->anim_AC   = 9;
                    ctl->timer_4  = 0xB;
                }
                else if (ctl->timer_4 == 8)
                {
                    if (!(((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_34->routine_1 = 4;
                    }
                    if (!(((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_38->routine_1 = 4;
                    }
                    *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                    *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
                    Sound_call2(0xC4, &wp->position);
                }
                break;
            }
            // fall through
        case 2:
            if (ctl->timer_4 == 0 && (((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 5) &&
                (((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 5))
            {
                wp->routine_2 = 3;
                wp->anim_AC++;
                ctl->timer_4 = 0xA;
                ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= ~4;
                ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= ~4;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                break;
            }
            // fall through
        case 3:
            if (ctl->timer_4 == 0 && (((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 3) &&
                (((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 3))
            {
                wp->routine_2 = 4;
                wp->anim_AC++;
                ctl->timer_4 = 0xB;
                ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= ~2;
                ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= ~2;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                else
                {
                    ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 8;
                    ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 8;
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x80, &pl->position_fixed,
                                  pl->rotation.y, 0x800) != 0)
                {
                    wp->routine_1 = 2;
                }
                else
                {
                    wp->routine_1 = 3;
                    wp->param_D   = 2;
                }
                *(uint16 *)&wp->routine_2 = 0;
                ctl->level_6              = 0x3C;
                ctl->flags_0 |= 4;
            }
            break;
    }
}

void st09_puncher_route_punch(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 6;
            ctl->timer_4  = 0x32;
            ctl->power_8  = 0;
            ctl->flags_0 &= ~4;
            Sound_call2(0xC3, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC++;
                ctl->timer_4 = 0x14;
            }
            else
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x100, &pl->position_fixed,
                                  pl->rotation.y, 0x800) == 0)
                {
                    wp->routine_2 = 4;
                    wp->anim_AC   = 9;
                    ctl->timer_4  = 0xB;
                }
                else if (ctl->timer_4 == 8)
                {
                    if (!(((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_34->routine_1 = 4;
                    }
                    if (!(((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                    {
                        ((ST09_PAIR_CTL *)ctl)->part_38->routine_1 = 4;
                    }
                    *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                    *(uint16 *)&((ST09_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
                    Sound_call2(0xC4, &wp->position);
                }
                break;
            }
            // fall through
        case 2:
            if (ctl->timer_4 == 0 && (((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 5) &&
                (((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 5))
            {
                wp->routine_2 = 3;
                wp->anim_AC++;
                ctl->timer_4 = 0xA;
                ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= ~4;
                ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= ~4;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                break;
            }
            // fall through
        case 3:
            if (ctl->timer_4 == 0 && (((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 3) &&
                (((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 3))
            {
                wp->routine_2 = 4;
                wp->anim_AC++;
                ctl->timer_4 = 0xB;
                ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= ~2;
                ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= ~2;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                else
                {
                    ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 8;
                    ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 8;
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_1             = 0xA;
                wp->param_D               = 8;
                *(uint16 *)&wp->routine_2 = 0;
                ctl->level_6              = 0x3C;
                *(sint16 *)&ctl->u_3C     = 0x78;
                ctl->flags_0 |= 4;
            }
            break;
    }
}

// Starts a patrol route when the player enters one of its two areas.
// The state is read into r first; the one-pass loop around pl doubles its weighted references so
// it takes t0 ahead of the area pointer.
void st09_puncher_lurk(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    sint32 dx;
    sint32 dz;
    sint16 *area;
    sint32 r;

    ctl = &wp->ctl;
    r   = wp->routine_2;
    do
    {
        pl = &STAGE_PL;
    } while (0);
    switch (r)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            area = ST09_PATROL_DATA.area_70;
            dx   = pl->position.x - area[0];
            dz   = pl->position.z - area[1];
            if ((uint32)dx < (uint32)area[2] && (uint32)dz < (uint32)area[3])
            {
                wp->routine_1 = 9;
                wp->routine_2 = 1;
                wp->anim_AC   = 2;
                ctl->timer_4  = 0x20;
                ctl->flags_0 &= ~4;
                wp->rotation.y                    = 0;
                ((ST09_ROUTE_CTL *)ctl)->step_3E  = 3;
                ((ST09_ROUTE_CTL *)ctl)->route_40 = ST09_PATROL_DATA.route_0;
                break;
            }
            area = ST09_PATROL_DATA.area_7C;
            dx   = pl->position.x - area[0];
            dz   = pl->position.z - area[1];
            if ((uint32)dx < (uint32)area[2] && (uint32)dz < (uint32)area[3])
            {
                wp->routine_1 = 9;
                wp->routine_2 = 1;
                wp->anim_AC   = 2;
                wp->position.z += 0x200;
                wp->position_fixed.z = wp->position.z << 16;
                ctl->timer_4         = 0x20;
                ctl->flags_0 &= ~4;
                wp->rotation.y                    = 0x800;
                ((ST09_ROUTE_CTL *)ctl)->step_3E  = 1;
                ((ST09_ROUTE_CTL *)ctl)->route_40 = ST09_PATROL_DATA.route_30;
            }
            break;
    }
}

sint32 st09_puncher_damage(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 damage;
    sint32 limit;

    ctl    = &wp->ctl;
    damage = wp->ctl.hit_14 & 0xFFFFFF;
    if (damage != 0)
    {
        if (wp->ctl.hit_14 & 0x18000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                if (Game_work.stage_no != 0)
                {
                    wp->life_6E               = 0;
                    wp->ctl.flags_0           = (wp->ctl.flags_0 & ~2) | 4;
                    damage                    =
                        Work_5A4_param_tbl[wp->kind_2][wp->variant_3].limit_9;
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                }
                else if (Player_atari_off() != 0)
                {
                    wp->life_6E = 0;
                    wp->ctl.flags_0 &= ~2;
                }
                else
                {
                    wp->life_6E = 1;
                }
            }
            if (ctl->flags_0 & 4)
            {
                ctl->timer_A += (damage < 10) ? 10 : damage;
                limit = Work_5A4_param_tbl[wp->kind_2][wp->variant_3].limit_9 * 4;
                if (damage < limit && ctl->timer_A < limit)
                {
                    Sound_call2(0xA0, &wp->position);
                }
                else
                {
                    Sound_call2(0xA2, &wp->position);
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                    ctl->timer_A              = 0;
                }
            }
            else
            {
                limit = Work_5A4_param_tbl[wp->kind_2][wp->variant_3].limit_9 * 4;
                Sound_call2((damage >= limit || ctl->timer_A >= limit) ? 0xA2 : 0xA0,
                            &wp->position);
            }
            wp->scale.v.pad = 0x7FFF;
            ((ST09_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 0x20;
            ((ST09_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 0x20;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}
