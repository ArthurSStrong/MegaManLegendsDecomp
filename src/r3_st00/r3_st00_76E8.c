#include "common.h"
#include "st00.h"

#ifdef __wasm32__
void Obj_item_drop_n(void *wp, void *obj, sint32 n);
#endif

// A large enemy (EM slot, 0x5A4 bytes) with two arms (st00_puncher_arm_move): it walks at the
// player, charges with stomps that shake the camera, slams the ground with both arms and launches
// its fists, which fly back to its joints. Variant 0 waits in an area and charges along a route
// (st00_puncher_route_main); the others have a life gauge. Its arms fall off when it dies.
void st00_puncher_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st00_puncher_tbl[wp->routine_0](wp);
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
        Set_Atari(&ctl->pos_C, 0xD0, 0, 0x8000, wp->value_1, &ctl->hit_14, ctl->value_8 | 0x4880008,
                  0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st00_puncher_init(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 life;

    ctl = &wp->ctl;
    if ((((ST00_PAIR_CTL *)&wp->ctl)->part_34 = Open_SHL_WORK()) != NULL)
    {
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->flags_0      = 0x25;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->kind_2       = 0xA;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->variant_3    = 0;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->u_C.b.byte_C = wp->value_1;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->u_C.b.byte_D = 2;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->u_E.b.byte_E = 0x40;
        ((ST00_PAIR_CTL *)&wp->ctl)->part_34->u_E.b.byte_F = 1;
    }
    else
    {
        Close_WORK_5A4(wp);
    }
    if ((((ST00_PAIR_CTL *)ctl)->part_38 = Open_SHL_WORK()) != NULL)
    {
        ((ST00_PAIR_CTL *)ctl)->part_38->flags_0      = 0x25;
        ((ST00_PAIR_CTL *)ctl)->part_38->kind_2       = 0xA;
        ((ST00_PAIR_CTL *)ctl)->part_38->variant_3    = 1;
        ((ST00_PAIR_CTL *)ctl)->part_38->u_C.b.byte_C = wp->value_1;
        ((ST00_PAIR_CTL *)ctl)->part_38->u_C.b.byte_D = 4;
        if (wp->variant_3 != 0)
        {
            ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E = 1;
        }
        else
        {
            ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E = 0;
        }
    }
    else
    {
        Close_WORK_5A4(wp);
        Close_SHL_WORK(((ST00_PAIR_CTL *)ctl)->part_34);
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
    *(uint32 *)&ctl->value_8 = 0;
    ctl->hit_14              = 0;
    ctl->value_18            = 0;
    Search_Player_Init(ctl->track_24, Work_5A4_param_tbl[wp->kind_2][wp->variant_3].value_F, -0x60);
    life                 = Work_5A4_param_tbl[wp->kind_2][wp->variant_3].life_8 << 5;
    wp->data_78          = st00_puncher_box;
    wp->data_10          = NULL;
    wp->life_6E          = life;
    wp->life_max_B0      = life;
    wp->life_prev_B2     = life;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    if (wp->variant_3 != 0)
    {
        ((ST00_10C *)wp)->value_107 = -1;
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

void st00_puncher_main(STAGE_STCOM15_WORK_4E0 *wp)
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
        st00_puncher_damage(wp);
    }
    st00_puncher_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        if (wp->life_6E <= 0)
        {
            wp->routine_1 = 0;
            if (Game_work.value_50 == 0 && !(ctl->flags_0 & 0x40))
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

void st00_puncher_route_main(STAGE_STCOM15_WORK_4E0 *wp)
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
        st00_puncher_damage(wp);
    }
    st00_puncher_action_tbl[wp->routine_1](wp);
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
        Set_Atari(&ctl->pos_C, 0xD0, 0, 0x8000, wp->value_1, &ctl->hit_14, ctl->value_8 | 0x4880000,
                  0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st00_puncher_close(ST00_PAIR_OBJ *wp)
{
    Close_WORK_5A4(wp);
    Close_SHL_WORK(wp->child_514);
    Close_SHL_WORK(wp->child_518);
}

void st00_puncher_wait(ST00_GLOW_OBJ *wp)
{
    ST00_GLOW *glow;

    glow = &wp->glow_4E0;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2        = 1;
            wp->anim_AC          = 0;
            wp->glow_4E0.value_8 = 0;
            // fall through
        case 1:
            if ((glow->flags_0 & 0x20) || (glow->color_14 & 0xFFFFFF))
            {
                glow->flags_0 |= 1;
            }
            break;
    }
}

void st00_puncher_walk(STAGE_STCOM15_WORK_4E0 *wp)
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
            wp->ctl.value_8 = 0;
            // fall through
        case 1:
            if (wp->value_80 < 0xC8000)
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
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x20)) & 0xFFF;
            Obj_pos_set(wp, 0x100, 0, 0);
            hit = Scr_collision_check(wp);
            if (!(((STAGE_OBJ *)wp)->value_A4 & 3))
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

void st00_puncher_patrol(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    uint32 dx;
    uint32 dz;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 1;
            ctl->value_8  = 0;
            // fall through
        case 1:
            dx = pl->position.x - ST00_AREA_TBL[0].x;
            dz = pl->position.z - ST00_AREA_TBL[0].z;
            if (dx < ST00_AREA_TBL[0].w && dz < ST00_AREA_TBL[0].d)
            {
                wp->routine_1 = 10;
                wp->param_D   = 9;
            }
            else
            {
                dx = Player_work.position.x - ST00_AREA_TBL[10].x;
                dz = Player_work.position.z - ST00_AREA_TBL[10].z;
                if (dx > ST00_AREA_TBL[10].w || dz > ST00_AREA_TBL[10].d)
                {
                    wp->anim_AC               = wp->anim_prev_AD;
                    wp->routine_1             = 0;
                    *(uint16 *)&wp->routine_2 = 0;
                    break;
                }
                if (wp->value_80 <= 0xC7FFF)
                {
                    wp->anim_AC = wp->anim_prev_AD;
                    if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x80, &pl->position_fixed,
                                 pl->rotation.y, 0x800) == 0)
                    {
                        wp->routine_1 = 3;
                        wp->param_D   = 0xD;
                    }
                    else
                    {
                        wp->routine_1 = 0xD;
                    }
                }
                else if ((sint16)ctl->u_3C.flag == 0 && wp->value_80 > 0x200000)
                {
                    if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                                 pl->rotation.y, 0x800) == 0)
                    {
                        wp->routine_1 = 3;
                        wp->param_D   = 0xC;
                    }
                    else
                    {
                        wp->routine_1 = 0xC;
                    }
                }
                else
                {
                    Obj_pos_set(wp, 0x100, 0, 0);
                    Scr_collision_check(wp);
                    if (!(((STAGE_OBJ *)wp)->value_A4 & 3))
                    {
                        Sound_call2(0xC8, &wp->position);
                    }
                    wp->position.y       = Scr_height_check(wp);
                    wp->position_fixed.y = wp->position.y << 16;
                    dx                   = wp->position.x - ST00_AREA_TBL[1].x;
                    dz                   = wp->position.z - ST00_AREA_TBL[1].z;
                    if (dx <= ST00_AREA_TBL[1].w && dz <= ST00_AREA_TBL[1].d)
                    {
                        break;
                    }
                    wp->position       = wp->position_prev;
                    wp->position_fixed = wp->position_fixed_prev;
                    wp->routine_1      = 0xB;
                }
            }
            *(uint16 *)&wp->routine_2 = 0;
            break;
    }
}

void st00_puncher_charge(STAGE_STCOM15_WORK_4E0 *wp)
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
            wp->ctl.value_8 = 0;
            wp->ctl.timer_4 = wp->ctl.level_6;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0 || (ctl->hit_14 & 0x2000000) || wp->value_80 < 0x48000)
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
            else if (wp->value_A6 == 1)
            {
                for (i = 0; i < 3; i++)
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0   = 5;
                        fx->kind_2    = 0x80;
                        fx->variant_3 = 0x42;
                        Obj_pos_set(wp, st00_puncher_charge_dust_offset_tbl[i], 0, 0);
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

void st00_puncher_route_charge(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    ST00_ROUTE *rec;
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
            wp->ctl.value_8                       = 0;
            ((ST00_ROUTE_CTL *)&wp->ctl)->step_3E = 0;
            wp->ctl.flags_0 &= ~4;
            if (wp->rotation.y > 0x800)
            {
                ((ST00_ROUTE_CTL *)&wp->ctl)->route_40 = st00_puncher_route_0;
            }
            else
            {
                ((ST00_ROUTE_CTL *)&wp->ctl)->route_40 = st00_puncher_route_1;
            }
            // fall through
        case 1:
            rec = (ST00_ROUTE *)(((ST00_ROUTE_CTL *)ctl)->step_3E * sizeof(ST00_ROUTE) +
                                 (uint32)((ST00_ROUTE_CTL *)ctl)
                                     ->route_40); // offset first, as retail adds
            dx  = wp->position.x - rec->x_4;
            dz  = wp->position.z - rec->z_6;
            if ((uint32)dx < (uint32)rec->w_8 && (uint32)dz < (uint32)rec->d_A)
            {
                if (--ctl->timer_4 < 0)
                {
                    ctl->timer_4 = 0x20;
                    if (++((ST00_ROUTE_CTL *)ctl)->step_3E < 4)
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
                     ((ST00_ROUTE_CTL *)ctl)->route_40[((ST00_ROUTE_CTL *)ctl)->step_3E].turn_0) &
                    0xFFF;
                break;
            }
            wp->anim_AC = 2;
            Obj_pos_set(wp, 0x200, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
        puff:
            if (wp->value_A6 & 1)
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
                        Obj_pos_set(wp, st00_puncher_route_charge_dust_offset_tbl[i], 0, 0);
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
            if (wp->value_A6 & 1)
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
                        Obj_pos_set(wp, st00_puncher_route_charge_dust_offset_tbl[i], 0, 0);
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

void st00_puncher_turn(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->value_8  = 0;
            wp->turn_66   = STCOM_ABS(turn);
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_66)) &
                0xFFF;
            if (((STAGE_OBJ *)wp)->value_A4 & 1)
            {
                Sound_call2(0xC8, &wp->position);
            }
            break;
    }
}

void st00_puncher_route_turn(STAGE_STCOM15_WORK_4E0 *wp)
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
                    target.x = st00_puncher_route_0_area_3 +
                               ((sint16)st00_puncher_route_0_area_3_w >> 1);
                    target.y = 0;
                    target.z = st00_puncher_route_0_area_3_z +
                               ((sint16)st00_puncher_route_0_area_3_d >> 1);
                }
                else
                {
                    target.x = st00_puncher_route_0_area_0 +
                               ((sint16)st00_puncher_route_0_area_0_w >> 1);
                    target.y = 0;
                    target.z = st00_puncher_route_0_area_0_z +
                               ((sint16)st00_puncher_route_0_area_0_d >> 1);
                }
            }
            else
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                             STAGE_PL.rotation.y, 0x800) != 0)
                {
                    target.x = st00_puncher_route_0_area_3 +
                               ((sint16)st00_puncher_route_0_area_3_w >> 1);
                    target.y = 0;
                    target.z = st00_puncher_route_0_area_3_z +
                               ((sint16)st00_puncher_route_0_area_3_d >> 1);
                }
                else
                {
                    target.x = st00_puncher_route_0_area_0 +
                               ((sint16)st00_puncher_route_0_area_0_w >> 1);
                    target.y = 0;
                    target.z = st00_puncher_route_0_area_0_z +
                               ((sint16)st00_puncher_route_0_area_0_d >> 1);
                }
            }
            wp->turn_66  = Muku(&wp->position, &target, wp->rotation.y, 0x800) / 12;
            ctl->timer_4 = 0xC;
            ctl->value_8 = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            if (((STAGE_OBJ *)wp)->value_A4 & 1)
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

void st00_puncher_turn_around(STAGE_OBJ *wp)
{
    STAGE_OBJ_HW *hw;

    hw = &wp->u_4E0.hw;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            hw->value_4   = 0x10;
            hw->vec_8.x   = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + 0x80) & 0xFFF;
            if (wp->value_A4 & 1)
            {
                Sound_call2(0xC8, &wp->position);
            }
            if (--hw->value_4 <= 0)
            {
                hw->value_0 |= 1;
            }
            break;
    }
}

void st00_puncher_recoil(STAGE_OBJ *wp)
{
    STAGE_OBJ_HW *hw;

    hw = &wp->u_4E0.hw;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2        = 1;
            wp->anim_AC          = 4;
            wp->value_44.half[0] = 0;
            wp->u_4E0.hw.value_4 = 0x1C;
            wp->u_4E0.hw.vec_8.x = 0;
            wp->u_4E0.hw.value_0 &= ~4;
            // fall through
        case 1:
            if (--hw->value_4 <= 0)
            {
                hw->value_0 |= 5;
            }
            Obj_pos_set(wp, wp->value_44.half[0] << 3, 0, 0);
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

void st00_puncher_die(STAGE_STCOM15_WORK_4E0 *wp)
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
                        wp->rotation.y = (wp->rotation.y + D_8011C15C[wp->routine_3]) & 0xFFF;
                        wp->position   = wp->joints_180[wp->routine_3];
                        Obj_pos_set(wp, 0xB40, 0, 0);
                        fx->sprite.position = wp->position;
                        wp->position        = pos;
                        wp->position_fixed  = fixed;
                        wp->rotation.y      = (wp->rotation.y - D_8011C15C[wp->routine_3]) & 0xFFF;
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
                ST00_PART_FLAGS_F8(wp)[i].hide_3 = -1;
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
                if (!(((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                {
                    if ((((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 0x10) || i != 0)
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_34->routine_1 = 2;
                    }
                    else
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_34->routine_1 = 1;
                    }
                }
                if (!(((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                {
                    if ((((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 0x10) || i != 0)
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_38->routine_1 = 2;
                    }
                    else
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_38->routine_1 = 1;
                    }
                }
                *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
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
                    ST00_PART_FLAGS_F8(wp)[i].hide_3 = -1;
                }
                wp->routine_2 = 4;
            }
            wp->position.y += 0x46;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 4:
            if ((((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1) &&
                (((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
            {
                Gauge_close(wp);
                Close_WORK_5A4(wp);
                Close_SHL_WORK(((ST00_PAIR_CTL *)ctl)->part_34);
                Close_SHL_WORK(((ST00_PAIR_CTL *)ctl)->part_38);
                Obj_item_drop_n(wp, &wp->joints_180[0], wp->variant_3);
            }
            break;
    }
}

void st00_puncher_slam(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->value_8  = 0;
            Sound_call2(0xBF, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2                                          = 2;
            ctl->timer_4                                           = 10;
            ((ST00_PAIR_CTL *)ctl)->part_34->routine_1             = 3;
            ((ST00_PAIR_CTL *)ctl)->part_38->routine_1             = 3;
            *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
            *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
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
                ctl->timer_4  = 10;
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
                            Obj_pos_set(wp, st00_puncher_slam_dust_offset_tbl[i], 0, 0);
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

void st00_puncher_route_slam(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->value_8  = 0;
            Sound_call2(0xBF, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2                                          = 2;
            ctl->timer_4                                           = 10;
            ((ST00_PAIR_CTL *)ctl)->part_34->routine_1             = 3;
            ((ST00_PAIR_CTL *)ctl)->part_38->routine_1             = 3;
            *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
            *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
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
                ctl->timer_4  = 10;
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
                            Obj_pos_set(wp, st00_puncher_route_slam_dust_offset_tbl[i], 0, 0);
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
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            if (wp->value_80 <= 0xC7FFF)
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
            break;
    }
}

void st00_puncher_punch(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    sint32 mask;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 6;
            ctl->timer_4  = 0x32;
            ctl->value_8  = 0;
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
                    if (!(((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_34->routine_1 = 4;
                    }
                    if (!(((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_38->routine_1 = 4;
                    }
                    *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                    *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
                    Sound_call2(0xC4, &wp->position);
                }
                break;
            }
            // fall through
        case 2:
            if (ctl->timer_4 == 0 && (((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 5) &&
                (((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 5))
            {
                wp->routine_2 = 3;
                wp->anim_AC++;
                ctl->timer_4 = 10;
                mask         = ~4;
                ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= mask;
                ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= mask;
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
            if (ctl->timer_4 == 0 && (((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 3) &&
                (((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 3))
            {
                wp->routine_2 = 4;
                wp->anim_AC++;
                ctl->timer_4 = 0xB;
                mask         = ~2;
                ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= mask;
                ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= mask;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                else
                {
                    ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 8;
                    ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 8;
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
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
            break;
    }
}

void st00_puncher_route_punch(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    sint32 mask;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 6;
            ctl->timer_4  = 0x32;
            ctl->value_8  = 0;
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
                    if (!(((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 1))
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_34->routine_1 = 4;
                    }
                    if (!(((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 1))
                    {
                        ((ST00_PAIR_CTL *)ctl)->part_38->routine_1 = 4;
                    }
                    *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_34->routine_2 = 0;
                    *(uint16 *)&((ST00_PAIR_CTL *)ctl)->part_38->routine_2 = 0;
                    Sound_call2(0xC4, &wp->position);
                }
                break;
            }
            // fall through
        case 2:
            if (ctl->timer_4 == 0 && (((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 5) &&
                (((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 5))
            {
                wp->routine_2 = 3;
                wp->anim_AC++;
                ctl->timer_4 = 10;
                mask         = ~4;
                ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= mask;
                ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= mask;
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
            if (ctl->timer_4 == 0 && (((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E & 3) &&
                (((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E & 3))
            {
                wp->routine_2 = 4;
                wp->anim_AC++;
                ctl->timer_4 = 0xB;
                mask         = ~2;
                ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E &= mask;
                ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E &= mask;
            }
            else
            {
                if (ctl->timer_4 != 0)
                {
                    ctl->timer_4--;
                }
                else
                {
                    ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 8;
                    ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 8;
                }
                break;
            }
            // fall through
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_1             = 0xA;
            wp->param_D               = 8;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->level_6              = 0x3C;
            ctl->u_3C.flag            = 0x78;
            ctl->flags_0 |= 4;
            break;
    }
}

// One pass of do { } while (0) around the player pointer doubles its weighted references so it
// outranks area for t0, as in retail; reading the state first keeps its load ahead of that block.
void st00_puncher_lurk(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    ST00_AREA *area;
    uint32 dx;
    uint32 dz;
    sint32 r;

    ctl = &wp->ctl;
    r   = wp->routine_2;
    do
    {
        pl = &Player_work;
    } while (0);
    switch (r)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0;
            ctl->value_8  = 0;
            // fall through
        case 1:
            area = &ST00_AREA_TBL[11];
            dx   = pl->position.x - area->x;
            dz   = pl->position.z - area->z;
            if (dx < area->w && dz < area->d)
            {
                wp->routine_1 = 9;
                wp->routine_2 = 1;
                wp->anim_AC   = 2;
                ctl->timer_4  = 0x20;
                ctl->flags_0 &= ~4;
                wp->rotation.y       = 0;
                (&ctl->u_3C.flag)[1] = 3;
                ctl->effect_40       = (STCOM_EFFECT *)&ST00_AREA_TBL[1].a;
                break;
            }
            area = &ST00_AREA_TBL[12];
            dx   = pl->position.x - area->x;
            dz   = pl->position.z - area->z;
            if (dx < area->w && dz < area->d)
            {
                wp->routine_1 = 9;
                wp->routine_2 = 1;
                wp->anim_AC   = 2;
                wp->position.z += 0x200;
                wp->position_fixed.z = wp->position.z << 16;
                ctl->timer_4         = 0x20;
                ctl->flags_0 &= ~4;
                wp->rotation.y       = 0x800;
                (&ctl->u_3C.flag)[1] = 1;
                ctl->effect_40       = (STCOM_EFFECT *)&ST00_AREA_TBL[5].a;
            }
            break;
    }
}

sint32 st00_puncher_damage(STAGE_STCOM15_WORK_4E0 *wp)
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
                if (Game_work.value_50 != 0)
                {
                    wp->life_6E     = 0;
                    wp->ctl.flags_0 = (wp->ctl.flags_0 & ~2) | 4;
                    damage          = Work_5A4_param_tbl[wp->kind_2][wp->variant_3].limit_9;
                    wp->routine_1   = 4;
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
            ((ST00_PAIR_CTL *)ctl)->part_34->u_E.b.byte_E |= 0x20;
            ((ST00_PAIR_CTL *)ctl)->part_38->u_E.b.byte_E |= 0x20;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

// The bomb thrower, as ST13's st13_bomb_thrower_move.
void st00_bomb_thrower_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st00_bomb_thrower_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    ST00_SP_13C = ctl->timer_38;
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x80, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 8))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0x50, 0, 0x8000, wp->value_1, &ctl->hit_14, ctl->value_8 | 0x5880000,
                  0x800000, 0);
    }
    ctl->hit_14 = 0;
}

// NON_MATCHING: only the copy of the ground height (move v1,v0) is scheduled before the call arguments here; retail puts it after them.
void st00_bomb_thrower_init(STAGE_STCOM15_WORK_4E0 *wp)
{
    sint32 life;
    sint16 ground;
    sint16 floor;

    wp->rotation.x          = 0;
    wp->rotation.z          = 0;
    *(uint32 *)&wp->turn_64 = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x02000200;
    wp->scale.words[1]          = 0x200;
    wp->ctl.flags_0             = 0x2E;
    *(uint32 *)&wp->ctl.timer_4 = 0;
    *(uint32 *)&wp->ctl.value_8 = 0;
    wp->ctl.hit_14              = 0;
    wp->ctl.value_18            = 0;
    Search_Player_Init(wp->ctl.track_24, Work_5A4_param_tbl[wp->kind_2][wp->param_D].value_F,
                       -0x60);
    *(uint32 *)&wp->ctl.timer_34 = 0;
    *(uint32 *)&wp->ctl.timer_38 = 0;
    wp->ctl.u_3C.flag            = wp->position.pad;
    life                         = Work_5A4_param_tbl[wp->kind_2][wp->param_D].life_8 << 4;
    wp->data_78                  = st00_bomb_thrower_box;
    wp->data_10                  = NULL;
    wp->life_6E                  = life;
    wp->life_max_B0              = life;
    wp->life_prev_B2             = life;
    if ((wp->variant_3 & 0x7F) == 0)
    {
        ground                    = Scr_ground_check(wp);
        (&wp->ctl.u_3C.flag)[1]   = ground;
        wp->position.y            = ground;
        wp->position_fixed.y      = ground << 16;
        wp->routine_0             = 1;
        wp->routine_1             = 1;
        *(uint16 *)&wp->routine_2 = 0;
        EM_Char_Set(wp, 1, 0);
    }
    else
    {
        floor                     = Scr_height_check(wp);
        (&wp->ctl.u_3C.flag)[1]   = floor;
        wp->position.y            = floor;
        wp->position_fixed.y      = floor << 16;
        wp->routine_0             = 1;
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        EM_Char_Set(wp, 0, 0);
    }
    wp->scale.v.pad = 0x4210;
}

void st00_bomb_thrower_main(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    uint32 dx;
    uint32 dz;

    ctl = &wp->ctl;
    if ((wp->ctl.flags_0 & 0x20) && Search_Player(wp->ctl.track_24, wp) != 0)
    {
        wp->ctl.flags_0 |= 0x10;
    }
    else
    {
        ctl->flags_0 &= ~0x10;
    }
    if ((ctl->flags_0 & 2) && ((wp->variant_3 & 0x80) || Sce_flag_test(ctl->u_3C.flag)))
    {
        st00_bomb_thrower_damage(wp);
    }
    if (Game_work.value_50 == 0)
    {
        dx = wp->position.x - st00_bomb_thrower_zone;
        dz = wp->position.z - st00_bomb_thrower_zone_z;
        if (!(ctl->flags_0 & 0x40) && wp->life_6E > 0 &&
            (dx >= st00_bomb_thrower_zone_w || dz >= st00_bomb_thrower_zone_d))
        {
            wp->routine_1             = 0xB;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->flags_0 |= 0x40;
        }
    }
    st00_bomb_thrower_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 5:
                wp->routine_1 = 3;
                break;
            case 4:
                if (ctl->flags_0 & 0x10)
                {
                    wp->routine_1 = 5;
                }
                else
                {
                    wp->routine_1 = 0xA;
                }
                break;
            case 11:
                wp->routine_1 = 1;
                break;
            case 0:
            case 10:
                if (ctl->flags_0 & 0x10)
                {
                    wp->routine_1 = 5;
                }
                else
                {
                    wp->routine_1 = 0;
                }
                break;
            case 6:
            case 7:
            case 8:
                if (wp->life_6E > 0)
                {
                    wp->routine_1 = 5;
                }
                else
                {
                    fx = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0         = 5;
                        fx->kind_2          = 0x80;
                        fx->variant_3       = 0x40;
                        fx->sprite.position = wp->position;
                    }
                    Close_WORK_5A4(wp);
                    Obj_item_drop_n(wp, &wp->position, wp->param_D);
                    Sound_call2(0xA1, &wp->position);
                }
                break;
            default:
                if (ctl->flags_0 & 0x10)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    st00_bomb_thrower_pick_move(wp);
                }
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (ctl->timer_34 != 0)
    {
        ctl->timer_34--;
    }
    if (ctl->timer_36 != 0)
    {
        ctl->timer_36--;
    }
}

void st00_bomb_thrower_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st00_bomb_thrower_hide(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.value_8 = 0;
            wp->ctl.timer_4 = 0xF;
            // fall through
        case 1:
            if ((wp->variant_3 & 0x80) || Sce_flag_test(ctl->u_3C.flag))
            {
                if ((ctl->hit_14 & 0xFFFFFF) || (ctl->timer_4 < 0 && wp->value_80 <= 0x3BD07))
                {
                    wp->routine_1             = 0xA;
                    *(uint16 *)&wp->routine_2 = 0;
                    break;
                }
                if (ctl->timer_4 >= 0)
                {
                    ctl->timer_4--;
                }
                if (ctl->flags_0 & 0x10)
                {
                    ctl->flags_0 |= 1;
                }
            }
            break;
    }
}

void st00_bomb_thrower_look(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 shift;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            shift           = wp->ctl.rand_2 & 1;
            wp->ctl.timer_4 = wp->ctl.level_6 = (8 >> shift) + (2 >> shift);
            wp->ctl.flag_3A                   = ((wp->ctl.rand_2 & 2) ? 0x200 : -0x200) << shift;
            ctl->value_8                      = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                wp->routine_2 = 2;
                wp->routine_3++;
                ctl->timer_4 = 8;
            }
            ctl->timer_38 = (ctl->timer_38 + ctl->flag_3A) & 0xFFF;
            break;
        case 2:
            if (--wp->ctl.timer_4 < 0)
            {
                if (wp->routine_3 >= 4 &&
                    ((wp->variant_3 & 0x80) || Sce_flag_test(wp->ctl.u_3C.flag)))
                {
                    wp->ctl.flags_0 |= 1;
                }
                wp->routine_2 = 1;
                ctl->timer_4  = ctl->level_6;
            }
            break;
    }
    if (((wp->variant_3 & 0x80) || Sce_flag_test(ctl->u_3C.flag)) &&
        (wp->value_80 <= 0x1FFFF || (ctl->hit_14 & 0xFFFFFF)))
    {
        wp->routine_1             = 4;
        *(uint16 *)&wp->routine_2 = 0;
        wp->anim_AC               = wp->anim_prev_AD;
        ctl->flags_0 &= ~1;
    }
}

void st00_bomb_thrower_wander(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            ctl->timer_4  = 0x5A;
            ctl->value_8  = 0;
            // fall through
        case 1:
            if (wp->value_80 <= 0x1FFFF || (ctl->hit_14 & 0xFFFFFF))
            {
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            Obj_pos_set(wp, 0x70, 0, 0);
            if (Scr_collision_check(wp) & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
            }
            if (wp->value_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            break;
    }
}

void st00_bomb_thrower_chase(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    ST00_SHOT *shot;
    uint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->routine_3 = 0;
            wp->anim_AC   = 4;
            ctl->value_8  = 0;
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                wp->anim_AC = wp->anim_prev_AD;
                ctl->flags_0 |= 1;
                break;
            }
            if (ctl->timer_34 == 0 && wp->value_80 <= 0x1FFFFF)
            {
                shot = (ST00_SHOT *)Open_SHL_WORK();
                if (shot != NULL)
                {
                    shot->flags_0  = 1;
                    shot->kind_2   = 6;
                    shot->position = wp->joints_180[0];
                    shot->position.y += 0x60;
                    shot->position_fixed.x = shot->position.x << 16;
                    shot->position_fixed.z = shot->position.z << 16;
                    shot->position_fixed.y = shot->position.y << 16;
                    shot->angle_64         = ctl->rand_2 & 0xFFF;
                    shot->value_9C         = 0;
                    shot->value_A0         = 0;
                    Sound_call2(0xB2, &wp->position);
                }
                if (wp->routine_3 < Work_5A4_param_tbl[wp->kind_2][wp->param_D].count_B)
                {
                    wp->routine_3++;
                    ctl->timer_34 = 0x1E;
                }
                else
                {
                    wp->routine_3 = 0;
                    ctl->timer_34 = 0x78;
                }
            }
            else if (ctl->timer_36 == 0 && wp->value_80 <= 0x1FFFF)
            {
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            wp->turn_66    = Muku(&wp->position, &pl->position, wp->rotation.y, 0x20);
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            Obj_pos_set(wp, 0x100, 0, 0);
            hit = Scr_collision_check(wp);
            if (wp->value_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            if (hit & 0xF00)
            {
                wp->routine_1             = 9;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            break;
    }
}

void st00_bomb_thrower_sink(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 prev;
    uint16 ground;
    uint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2        = 1;
            wp->anim_AC          = 6;
            wp->velocity.v.y     = 0x100;
            wp->accel.y          = 0x100;
            ctl->timer_4         = 0x14;
            ctl->value_8         = Work_5A4_param_tbl[wp->kind_2][wp->param_D].value_A;
            (&ctl->u_3C.flag)[1] = Scr_height_check(wp);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 7;
            wp->position.y += 0xC8;
            wp->joints_180[0].y += 0xC8;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 2:
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            prev                 = wp->position.y;
            wp->position.y       = wp->joints_180[0].y + (wp->velocity.v.y >> 4);
            wp->position_fixed.y = wp->position.y << 16;
            hit                  = Scr_collision_check(wp);
            wp->velocity.v.y += wp->accel.y;
            if ((hit & 0x1000) || prev >= (sint16)(&ctl->u_3C.flag)[1])
            {
                ground               = (&ctl->u_3C.flag)[1];
                wp->routine_2        = 3;
                wp->anim_AC          = 8;
                wp->position.y       = ground;
                wp->position_fixed.y = ground << 16;
                ctl->timer_4         = 3;
                Sound_call2(0xD3, &wp->position);
            }
            else
            {
                wp->position.y       = prev;
                wp->position_fixed.y = prev << 16;
                break;
            }
            // fall through
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            ctl->timer_4  = 0x19;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->timer_36 = 0x78;
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_bomb_thrower_rise(STAGE_STCOM15_WORK_4E0 *wp)
{
    sint32 y;
    STAGE_STCOM15_CTL *ctl;
    uint16 ground;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2        = 1;
            wp->anim_AC          = 0xA;
            wp->velocity.v.y     = -0x100;
            wp->accel.y          = -0x100;
            ctl->timer_4         = 0xA;
            ctl->value_8         = 0;
            (&ctl->u_3C.flag)[1] = Scr_ground_check(wp); // the union's second halfword: the ground
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = 0xB;
                wp->position.y -= 0x15E;
                wp->joints_180[0].y -= 0x15E;
                wp->position_fixed.y = wp->position.y << 16;
                Sound_call2(0xD1, &wp->position);
            }
            break;
        case 2:
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            y                    = wp->position.y;
            wp->position.y       = wp->joints_180[0].y - (wp->velocity.v.y >> 4);
            wp->position_fixed.y = wp->position.y << 16;
            hit                  = Scr_collision_check(wp);
            wp->velocity.v.y += wp->accel.y;
            if ((hit & 0x2000) || (sint16)(&wp->ctl.u_3C.flag)[1] >= y)
            {
                wp->routine_2        = 3;
                wp->anim_AC          = 0xC;
                ground               = (&wp->ctl.u_3C.flag)[1];
                wp->ctl.timer_4      = 0x2D;
                wp->position.y       = ground;
                wp->position_fixed.y = ground << 16;
                Sound_call2(0xD2, &wp->position);
            }
            else
            {
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                break;
            }
            // fall through
        case 3:
            if (wp->value_A6 != 0)
            {
                Sound_call2(0xD4, &wp->position);
            }
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_bomb_thrower_hit(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0xE;
            wp->ctl.timer_4 = 3;
            wp->ctl.value_8 = 0;
            wp->ctl.flags_0 &= ~4;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 0x10;
            ctl->timer_4  = 0x11;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            if (wp->life_6E > 0)
            {
                wp->routine_2 = 3;
                wp->anim_AC   = 0x13;
                ctl->timer_4  = 0x13;
            }
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 5;
            }
            break;
    }
}

void st00_bomb_thrower_hit_sink(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 prev;
    uint16 ground;
    uint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0xF;
            wp->velocity.v.y = 0x100;
            wp->accel.y      = 0x100;
            ctl->timer_4     = 3;
            ctl->value_8     = 0;
            ctl->flags_0 &= ~4;
            (&ctl->u_3C.flag)[1] = Scr_height_check(wp);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            wp->position.y += 0xC8;
            wp->joints_180[0].y += 0xC8;
            wp->position_fixed.y = wp->position.y << 16;
            // fall through
        case 2:
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            prev                 = wp->position.y;
            wp->position.y       = wp->joints_180[0].y + (wp->velocity.v.y >> 4);
            wp->position_fixed.y = wp->position.y << 16;
            hit                  = Scr_collision_check(wp);
            wp->velocity.v.y += wp->accel.y;
            if ((hit & 0x1000) || prev >= (sint16)(&ctl->u_3C.flag)[1])
            {
                ground               = (&ctl->u_3C.flag)[1];
                wp->position.y       = ground;
                wp->position_fixed.y = ground << 16;
                if (wp->life_6E <= 0)
                {
                    ctl->flags_0 |= 5;
                    Sound_call2(0xD3, &wp->position);
                    break;
                }
                wp->routine_2 = 3;
                wp->anim_AC   = 0x10;
                ctl->timer_4  = 0x11;
            }
            else
            {
                wp->position.y       = prev;
                wp->position_fixed.y = prev << 16;
                break;
            }
            // fall through
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            wp->anim_AC   = 0x13;
            ctl->timer_4  = 0x13;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 5;
            }
            break;
    }
}

void st00_bomb_thrower_hit_bounce(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    uint16 ground;
    uint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x12;
            ctl->timer_4  = 9;
            ctl->value_8  = 0;
            ctl->flags_0 &= ~4;
            (&ctl->u_3C.flag)[1] = Scr_height_check(wp);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->velocity.v.y = 4 - ctl->timer_4;
                Obj_pos_set(wp, 0, wp->velocity.v.y << 7, 0);
                if (!(Scr_collision_check(wp) & 0x2000))
                {
                    break;
                }
            }
            wp->routine_2    = 2;
            wp->anim_AC      = 0x11;
            wp->velocity.v.y = 0x100;
            wp->accel.y      = 0x100;
            // fall through
        case 2:
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            hit = Scr_collision_check(wp);
            wp->velocity.v.y += wp->accel.y;
            if (!(hit & 0x1000) && wp->position.y < (sint16)(&ctl->u_3C.flag)[1])
            {
                break;
            }
            ground               = (&ctl->u_3C.flag)[1];
            wp->position.y       = ground;
            wp->position_fixed.y = ground << 16;
            if (wp->life_6E <= 0)
            {
                wp->joints_180[0].y = wp->position.y;
                ctl->flags_0 |= 5;
                Sound_call2(0xD3, &wp->position);
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x10;
            ctl->timer_4  = 0x11;
            // fall through
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            wp->anim_AC   = 0x13;
            ctl->timer_4  = 0x13;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 5;
            }
            break;
    }
}

void st00_bomb_thrower_turn(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STAGE_PL_VIEW *pl;
    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 4;
            wp->turn_66     = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 4;
            wp->ctl.timer_4 = 0x10;
            wp->ctl.value_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            if (wp->value_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            break;
    }
}

void st00_bomb_thrower_hop(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    uint16 ground;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 7;
            wp->turn_66      = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 4;
            wp->velocity.v.y = -0x200;
            wp->accel.y      = 0x40;
            ctl->timer_4     = 0x10;
            ctl->value_8     = 0;
            Sound_call2(0xD1, &wp->position);
            (&ctl->u_3C.flag)[1] = Scr_height_check(wp); // the union's second halfword: the ground
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            wp->velocity.v.y += wp->accel.y;
            if (!(Scr_collision_check(wp) & 0x1000) &&
                wp->position.y < (sint16)(&ctl->u_3C.flag)[1])
            {
                break;
            }
            ground               = (&ctl->u_3C.flag)[1];
            wp->routine_2        = 2;
            wp->anim_AC          = 8;
            wp->position.y       = ground;
            wp->position_fixed.y = ground << 16;
            ctl->timer_4         = 13;
            Sound_call2(0xD3, &wp->position);
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_bomb_thrower_return(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 dx;
    sint32 dz;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2            = 1;
            wp->anim_AC              = 4;
            st00_bomb_thrower_goal.y = 0;
            st00_bomb_thrower_goal.x =
                st00_bomb_thrower_home.x + (st00_bomb_thrower_home_wh.x >> 1);
            st00_bomb_thrower_goal.z =
                st00_bomb_thrower_home.z + (st00_bomb_thrower_home_wh.z >> 1);
            wp->ctl.timer_4          = 0x10;
            wp->ctl.value_8          = 0;
            wp->ctl.flags_0 &= ~4;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y =
                    (wp->rotation.y +
                     Muku(&wp->position, &st00_bomb_thrower_goal, wp->rotation.y, 0x80)) &
                    0xFFF;
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 3;
            ctl->value_8  = 0;
            ctl->timer_4  = 300;
            // fall through
        case 2:
            wp->rotation.y =
                (wp->rotation.y +
                 Muku(&wp->position, &st00_bomb_thrower_goal, wp->rotation.y, 0x20)) &
                0xFFF;
            Obj_pos_set(wp, 0x70, 0, 0);
            Scr_collision_check(wp);
            if (wp->value_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            dx = wp->position.x - st00_bomb_thrower_home.x;
            dz = wp->position.z - st00_bomb_thrower_home.z;
            if (--ctl->timer_4 < 0 || ((uint32)dx < st00_bomb_thrower_home_wh.x &&
                                       (uint32)dz < st00_bomb_thrower_home_wh.z))
            {
                ctl->flags_0 = (ctl->flags_0 | 5) & ~0x40;
            }
            break;
    }
}

sint32 st00_bomb_thrower_pick_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    sint16 sum;
    sint16 i;
    uint8 *chance;
    chance = st00_bomb_thrower_move_rate_tbl;
    sum    = 0;
    for (i = 0; i < 4; i++, chance++)
    {
        sum += *chance;
        if ((wp->ctl.rand_2 & 0xF) < sum)
        {
            break;
        }
    }
    wp->routine_1 = 2;
    switch (i)
    {
        case 0:
            wp->turn_66 = 0;
            break;
        case 1:
            wp->turn_66 = 6;
            break;
        case 2:
            wp->turn_66 = -6;
            break;
        default:
            wp->routine_1 = 1;
            break;
    }
    return 1;
}

sint32 st00_bomb_thrower_damage(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 damage;

    ctl    = &wp->ctl;
    damage = wp->ctl.hit_14 & 0xFFFFFF;
    if (damage != 0)
    {
        if (wp->ctl.hit_14 & 0x38000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                wp->ctl.flags_0 = (wp->ctl.flags_0 & ~2) | 4;
                damage          = Work_5A4_param_tbl[wp->kind_2][wp->param_D].limit_9 << 4;
            }
            if (wp->ctl.flags_0 & 4)
            {
                wp->ctl.timer_A += damage;
                if (wp->ctl.timer_A < Work_5A4_param_tbl[wp->kind_2][wp->param_D].limit_9 << 4)
                {
                    Sound_call2(0xA0, &wp->position);
                }
                else
                {
                    Sound_call2(0xA2, &wp->position);
                    switch (wp->routine_1)
                    {
                        case 0:
                            wp->routine_1 = 6;
                            break;
                        case 1:
                        case 2:
                        case 3:
                        case 9:
                        case 11:
                            wp->routine_1 = 7;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            if (wp->position.y == Scr_height_check(wp))
                            {
                                wp->routine_1 = 6;
                                break;
                            }
                            if (wp->position.y == Scr_ground_check(wp))
                            {
                                wp->routine_1 = 7;
                                break;
                            }
                            fx = Open_EFFECT_WORK();
                            if (fx != NULL)
                            {
                                fx->flags_0         = 5;
                                fx->kind_2          = 0x80;
                                fx->variant_3       = 0x40;
                                fx->sprite.position = wp->position;
                            }
                            Close_WORK_5A4(wp);
                            Obj_item_drop_n(wp, &wp->position, wp->param_D);
                            Sound_call2(0xA1, &wp->position);
                            break;
                    }
                    *(uint16 *)&wp->routine_2 = 0;
                    ctl->timer_A              = 0;
                }
            }
            else
            {
                Sound_call2(
                    (wp->ctl.timer_A >= Work_5A4_param_tbl[wp->kind_2][wp->param_D].limit_9 << 4)
                        ? 0xA2
                        : 0xA0,
                    &wp->position);
            }
            wp->scale.v.pad = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

void st00_w5a4_05_01_lips_part0_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_01_eyes[0]       = st00_w5a4_05_01_eyes_tbl[index];
    st00_w5a4_05_01_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st00_w5a4_05_01_eyes[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_01_lips_part1_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_01_mouth[0]       = st00_w5a4_05_01_mouth_tbl[index];
    st00_w5a4_05_01_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st00_w5a4_05_01_mouth[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_01_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;
    sint16 *cnt;

    count = st00_w5a4_05_01_eyes_S->count;
    if (count <= 0)
    {
        st00_w5a4_05_01_eyes_timer[0] = 0;
        st00_w5a4_05_01_eyes[0] += count;
    }
    cnt = st00_w5a4_05_01_eyes_timer;
    (*cnt)++;
    p = st00_w5a4_05_01_eyes[0];
    if (*cnt == p->count)
    {
        st00_w5a4_05_01_eyes_S = p + 1;
        *cnt                   = 0;
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(p[1].id, 0x2A, 0x33, 6));
    }
    count = st00_w5a4_05_01_mouth_S->count;
    if (count <= 0)
    {
        st00_w5a4_05_01_mouth_timer[0] = 0;
        st00_w5a4_05_01_mouth[0] += count;
    }
    cnt = st00_w5a4_05_01_mouth_timer;
    (*cnt)++;
    p = st00_w5a4_05_01_mouth[0];
    if (*cnt == p->count)
    {
        st00_w5a4_05_01_mouth_S = p + 1;
        *cnt                    = 0;
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(p[1].id, 0x2A, 0x33, 6));
    }
}

void st00_w5a4_05_01_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st00_w5a4_05_01_lip_cues.cue_0->u.end != 0xFF &&
        st00_w5a4_05_01_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_01_lip_cues.cue_0->line == scene->value_1C)
    {
        st00_w5a4_05_01_lips_part0_show(wp, st00_w5a4_05_01_lip_cues.cue_0->index);
        st00_w5a4_05_01_lip_cues.cue_0++;
    }
    if (st00_w5a4_05_01_lip_cues.cue_4->u.end != 0xFF &&
        st00_w5a4_05_01_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_01_lip_cues.cue_4->line == scene->value_1C)
    {
        st00_w5a4_05_01_lips_part1_show(wp, st00_w5a4_05_01_lip_cues.cue_4->index);
        st00_w5a4_05_01_lip_cues.cue_4++;
    }
    st00_w5a4_05_01_lips_update(wp);
}

void st00_w5a4_05_01_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.v.z  = 0x200;
    wp->scale.v.y  = 0x200;
    wp->scale.v.x  = 0x200;
    wp->anim_AC    = 0;
    wp->value_78   = 0;
    wp->rotation.y = 0x8A5;
    EM_Char_Set(wp, wp->anim_AC, 0);
    st00_w5a4_05_01_lip_cues.cue_0 = st00_w5a4_05_01_eyes_cues;
    st00_w5a4_05_01_lip_cues.cue_4 = st00_w5a4_05_01_mouth_cues;
    wp->routine_0++;
}

void st00_w5a4_05_01_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0;
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_0(STAGE_OBJ *wp)
{
    wp->anim_AC      = 0x10;
    wp->u_E.b.byte_E = 0;
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_1_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x32)
    {
        STAGE_SCENE.slot_24[3]->routine_1 = 1;
        STAGE_SCENE.slot_24[3]->routine_2 = 0;
    }
    if (*wp->anim_98 == 0x3D)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_2(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x3D)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_3(STAGE_OBJ *wp)
{
    wp->anim_AC      = 0x11;
    wp->u_E.b.byte_E = 1;
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_1_4(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x17)
    {
        wp->u_C.b.byte_C = 0x1E;
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_5(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    temp_v0          = (uint8)wp->u_C.b.byte_C - 1;
    wp->u_C.b.byte_C = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_6(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x15D17;
    if (*wp->anim_98 == 0x2C)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_7(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x3D)
    {
        wp->anim_AC      = 0x12;
        wp->u_E.b.byte_E = 2;
        EM_Char_Set(wp, wp->anim_AC, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_8(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x20)
    {
        wp->u_C.b.byte_D = 0x1E;
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_9(STAGE_OBJ *wp)
{
    if (--wp->u_C.b.byte_D == 0)
    {
        STAGE_SCENE.slot_24[3]->routine_1 = 0;
        STAGE_SCENE.slot_24[3]->routine_2 = 0;
        wp->anim_AC                       = 0x13;
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_10(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x2D)
    {
        wp->anim_AC = 0x14;
        EM_Char_Set(wp, 0x14, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_1_11(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x30000;
    if (*wp->anim_98 == 0x3B)
    {
        wp->routine_2++;
    }
}

void st00_obj_nop(void)
{
}

void st00_w5a4_05_01_pose_1(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_1_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_pose_2_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x15;
    EM_Char_Set(wp, 0x15, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_2_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x50000;
}

void st00_w5a4_05_01_pose_2(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    st00_w5a4_05_01_pose_2_tbl[wp->routine_2](wp);
    temp_v1 = *wp->anim_98;
    if ((temp_v1 == 2) || (temp_v1 == 0x16))
    {
        Sound_call(0x90, 0, 0x64);
    }
}

void st00_w5a4_05_01_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x16;
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_4_start(ST00_OBJ *wp)
{
    wp->anim_AC = 0x17;
    EM_Char_Set(wp, 0x17, 0);
    wp->part_100[2].value_0 = 0x14;
    wp->part_100[5].value_0 = 0x15;
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_4_anim(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x78)
    {
        STAGE_SCENE.slot_24[1]->routine_1  = 1;
        STAGE_SCENE.slot_24[15]->routine_1 = 1;
        Close_EFFECT_WORK(STAGE_SCENE.slot_24[16]);
    }
    if (*wp->anim_98 == 0x7F)
    {
        wp->anim_AC = 0x18;
        EM_Char_Set(wp, 0x18, 0);
    }
}

void st00_w5a4_05_01_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        st00_w5a4_05_01_pose_4_start(wp);
        return;
    }
    st00_w5a4_05_01_pose_4_anim(wp);
}

void st00_w5a4_05_01_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x19;
        EM_Char_Set(wp, 0x19, 0);
        STAGE_SCENE.slot_24[1]->routine_1 = 2;
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_6_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x30;
    EM_Char_Set(wp, 0x30, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_6_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x26)
    {
        wp->anim_AC = 0x22;
        EM_Char_Set(wp, 0x22, 0);
        wp->u_C.b.byte_D = 0x2F;
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_6_2(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    temp_v0          = (uint8)wp->u_C.b.byte_D - 1;
    wp->u_C.b.byte_D = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        wp->routine_2++;
    }
    wp->position_fixed.v.x += 0xFFFE4C42;
}

void st00_obj_nop_d184(void)
{
}

void st00_w5a4_05_01_pose_6(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_6_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_pose_7_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1A;
    EM_Char_Set(wp, 0x1AU, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_7_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFF8DB6E;
    if (*wp->anim_98 == 0x15)
    {
        wp->routine_2++;
    }
}

void st00_obj_nop_d254(void)
{
}

void st00_w5a4_05_01_pose_7(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_7_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_pose_8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x1B;
        EM_Char_Set(wp, 0x1BU, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_9_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1C;
    EM_Char_Set(wp, 0x1CU, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_9_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 9)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_9_2(STAGE_OBJ *wp)
{
    sint32 temp_a1;

    temp_a1                = wp->position_fixed.v.x;
    wp->position_fixed.v.x = temp_a1 + 0xFFFD8000;
    if (*wp->anim_98 == 0x20)
    {
        wp->position_fixed.v.x = temp_a1;
        wp->routine_2++;
    }
}

void st00_obj_nop_d3a4(void)
{
}

void st00_w5a4_05_01_pose_9(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_9_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_pose_10_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1D;
    EM_Char_Set(wp, 0x1DU, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_10_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 8)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_10_2(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFF70000;
    if (*wp->anim_98 == 0xD)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_10_3(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFF70000;
    wp->position_fixed.v.y += 0x73333;
    if (*wp->anim_98 == 0x26)
    {
        wp->routine_2++;
    }
}

void st00_obj_nop_d4f4(void)
{
}

void st00_w5a4_05_01_pose_10(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_10_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_pose_11_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1E;
    EM_Char_Set(wp, 0x1E, 0);
    wp->routine_2++;
    STAGE_SCENE.slot_24[1]->routine_1 = 3;
}

void st00_w5a4_05_01_pose_11_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFE00000;
}

void st00_w5a4_05_01_pose_11(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    st00_w5a4_05_01_pose_11_tbl[wp->routine_2](wp);
    temp_v1 = *wp->anim_98;
    if ((temp_v1 == 3) || (temp_v1 == 0xB))
    {
        Sound_call(0x91, 0, 0x64);
    }
}

void st00_w5a4_05_01_pose_12_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1F;
    EM_Char_Set(wp, 0x1FU, 0);
    wp->routine_2++;
}

void st00_w5a4_05_01_pose_12_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFDF8000;
    if (*wp->anim_98 == 0x28)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_12_2(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFEC0000;
    if (*wp->anim_98 == 0x3C)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_12_3(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x3F)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_01_pose_12_4(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x20;
    EM_Char_Set(wp, 0x20, 0);
    wp->routine_2++;
}

void st00_obj_nop_d760(void)
{
}

void st00_w5a4_05_01_pose_12(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_12_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_01_main(STAGE_OBJ *wp)
{
    st00_w5a4_05_01_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if (wp->u_C.b.byte_C == 0)
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

void st00_w5a4_05_01_move(STAGE_OBJ *wp)
{
    STAGE_PL.value_2C = wp->position.x;
    STAGE_PL.value_2E = wp->position.y;
    STAGE_PL.value_30 = wp->position.z;
    if (wp->routine_0 != 0)
    {
        st00_w5a4_05_01_main(wp);
        st00_w5a4_05_01_lips_cue(wp);
    }
    else
    {
        st00_w5a4_05_01_init(wp);
    }
    STAGE_PL.position.x = wp->position.x;
    STAGE_PL.position.y = wp->position.y;
    STAGE_PL.position.z = wp->position.z;
}

void st00_w5a4_05_02_lips_part0_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_02_eyes[0]       = st00_w5a4_05_02_eyes_tbl[index];
    st00_w5a4_05_02_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st00_w5a4_05_02_eyes[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_02_lips_part1_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_02_mouth[0]       = st00_w5a4_05_02_mouth_tbl[index];
    st00_w5a4_05_02_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st00_w5a4_05_02_mouth[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_02_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    STAGE_MOUTH *step;
    sint16 *cnt;

    cnt = st00_w5a4_05_02_eyes_timer;
    (*cnt)++;
    p = st00_w5a4_05_02_eyes_S;
    if (*cnt == p->count)
    {
        st00_w5a4_05_02_eyes_S = p + 1;
        if (st00_w5a4_05_02_eyes_S->count <= 0)
        {
            st00_w5a4_05_02_eyes_S += st00_w5a4_05_02_eyes_S->count;
        }
        step = st00_w5a4_05_02_eyes_S;
        *cnt = 0;
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(step->id, 0x2A, 0x33, 6));
    }
    cnt = st00_w5a4_05_02_mouth_timer;
    (*cnt)++;
    p = st00_w5a4_05_02_mouth_S;
    if (*cnt == p->count)
    {
        st00_w5a4_05_02_mouth_S = p + 1;
        if (st00_w5a4_05_02_mouth_S->count <= 0)
        {
            st00_w5a4_05_02_mouth_S += st00_w5a4_05_02_mouth_S->count;
        }
        step = st00_w5a4_05_02_mouth_S;
        *cnt = 0;
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(step->id, 0x2A, 0x33, 6));
    }
}

void st00_w5a4_05_02_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st00_w5a4_05_02_lip_cues.cue_0->u.end != 0xFF &&
        st00_w5a4_05_02_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_02_lip_cues.cue_0->line == scene->value_1C)
    {
        st00_w5a4_05_02_lips_part0_show(wp, st00_w5a4_05_02_lip_cues.cue_0->index);
        st00_w5a4_05_02_lip_cues.cue_0++;
    }
    if (st00_w5a4_05_02_lip_cues.cue_4->u.end != 0xFF &&
        st00_w5a4_05_02_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_02_lip_cues.cue_4->line == scene->value_1C)
    {
        st00_w5a4_05_02_lips_part1_show(wp, st00_w5a4_05_02_lip_cues.cue_4->index);
        st00_w5a4_05_02_lip_cues.cue_4++;
    }
    st00_w5a4_05_02_lips_update(wp);
}

void st00_w5a4_05_02_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->anim_AC = 0;
    EM_Char_Set(wp, 0, 0);
    wp->scale.v.z                  = 0x200;
    wp->scale.v.y                  = 0x200;
    wp->scale.v.x                  = 0x200;
    st00_w5a4_05_02_lip_cues.cue_0 = st00_w5a4_05_02_eyes_cues;
    st00_w5a4_05_02_lip_cues.cue_4 = st00_w5a4_05_02_mouth_cues;
    wp->scale.v.pad                = 0x2108;
    wp->value_78                   = 0;
    wp->routine_0++;
}

void st00_w5a4_05_02_pose_0(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_w5a4_05_02_pose_1_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 2;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->routine_2++;
}

void st00_w5a4_05_02_pose_1_1(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x50, 0, 0);
}

void st00_w5a4_05_02_pose_1(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    st00_w5a4_05_02_pose_1_tbl[wp->routine_2](wp);
    temp_v1 = *wp->anim_98;
    if ((temp_v1 == 6) || (temp_v1 == 0x16))
    {
        Sound_call(0x90, 0, 0x64);
    }
}

void st00_w5a4_05_02_pose_2_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x12;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->routine_2++;
}

void st00_w5a4_05_02_pose_2_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 5)
    {
        wp->anim_AC = 0;
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_obj_nop_de60(void)
{
}

void st00_w5a4_05_02_pose_2(STAGE_OBJ *wp)
{
    st00_w5a4_05_02_pose_2_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_02_pose_3_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x13;
    EM_Char_Set(wp, 0x13, 0);
    wp->routine_2++;
}

void st00_w5a4_05_02_pose_3_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x59)
    {
        wp->anim_AC = 0x14;
        EM_Char_Set(wp, 0x14, 0);
        wp->u_E.b.byte_E = 9;
        wp->u_E.b.byte_F = 5;
        wp->routine_2++;
    }
}

void st00_obj_nop_df54(void)
{
}

void st00_w5a4_05_02_pose_3(STAGE_OBJ *wp)
{
    st00_w5a4_05_02_pose_3_tbl[wp->routine_2](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_w5a4_05_02_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x15;
        EM_Char_Set(wp, 0x15, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x16;
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x17;
        EM_Char_Set(wp, 0x17, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_7(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x18;
        EM_Char_Set(wp, 0x18, 0);
        wp->routine_2++;
    }
    Obj_pos_set(wp, -0x17, 0, 0);
    temp_v1 = *wp->anim_98;
    if ((temp_v1 == 2) || (temp_v1 == 0x25))
    {
        Sound_call(0x90, 0, 0x64);
    }
}

void st00_w5a4_05_02_pose_8_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x19;
    EM_Char_Set(wp, 0x19, 0);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    wp->routine_2++;
}

void st00_w5a4_05_02_pose_8_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x1A)
    {
        wp->routine_2++;
    }
    Obj_pos_set(wp, -0x17, 0, 0);
}

void st00_w5a4_05_02_pose_8_2(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_w5a4_05_02_pose_8(STAGE_OBJ *wp)
{
    st00_w5a4_05_02_pose_8_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_02_pose_9(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->anim_AC = 0x1C;
        EM_Char_Set(wp, 0x1CU, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_10_0(STAGE_OBJ *wp)
{
    wp->anim_AC = 0x1A;
    EM_Char_Set(wp, 0x1AU, 0);
    wp->u_C.b.byte_C = 0x2C;
    wp->routine_2++;
}

void st00_w5a4_05_02_pose_10_1(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    temp_v0          = (uint8)wp->u_C.b.byte_C - 1;
    wp->u_C.b.byte_C = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_10_2(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0xF)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_10_3(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0xFFEC0000;
    if (*wp->anim_98 == 0x1A)
    {
        wp->position_fixed.v.y += 0x300000;
        wp->routine_2++;
    }
}

void st00_w5a4_05_02_pose_10_4(STAGE_OBJ *wp)
{
    wp->position_fixed.v.y += 0x300000;
}

void st00_w5a4_05_02_pose_10(STAGE_OBJ *wp)
{
    st00_w5a4_05_02_pose_10_tbl[wp->routine_2](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_w5a4_05_02_pose_11(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->position_fixed.v.x = 0x01F40000;
        wp->position_fixed.v.y = 0xE5EA0000;
        wp->position_fixed.v.z = 0xFB2C0000;
        wp->anim_AC            = 0x1B;
        EM_Char_Set(wp, 0x1B, 0);
        wp->routine_2++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_w5a4_05_02_main(STAGE_OBJ *wp)
{
    st00_w5a4_05_02_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_C == 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

void st00_w5a4_05_02_move(STAGE_OBJ *wp)
{
    STAGE_PL.value_2C = wp->position.x;
    STAGE_PL.value_2E = wp->position.y;
    STAGE_PL.value_30 = wp->position.z;
    if (wp->routine_0 != 0)
    {
        st00_w5a4_05_02_main(wp);
        st00_w5a4_05_02_lips_cue(wp);
    }
    else
    {
        st00_w5a4_05_02_init(wp);
    }
    switch (wp->routine_3)
    {
        case 0:
            break;
        case 1:
            if (++wp->u_C.b.byte_D == 4)
            {
                wp->u_C.b.byte_D = 0;
                wp->scale.v.pad += 0x421;
                if (wp->scale.v.pad == 0x4210)
                {
                    wp->routine_3 = 0;
                }
            }
            break;
    }
    STAGE_PL.position.x = wp->position.x;
    STAGE_PL.position.y = wp->position.y;
    STAGE_PL.position.z = wp->position.z;
}

void st00_w5a4_05_03_lips_part0_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_03_eyes[0]       = st00_w5a4_05_03_eyes_tbl[index];
    st00_w5a4_05_03_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st00_w5a4_05_03_eyes[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_03_lips_part1_show(STAGE_OBJ *wp, sint32 index)
{
    st00_w5a4_05_03_mouth[0]       = st00_w5a4_05_03_mouth_tbl[index];
    st00_w5a4_05_03_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st00_w5a4_05_03_mouth[0]->id, 0x2A, 0x33, 6));
}

void st00_w5a4_05_03_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    STAGE_MOUTH *step;
    sint16 *cnt;

    cnt = st00_w5a4_05_03_eyes_timer;
    (*cnt)++;
    p = st00_w5a4_05_03_eyes_S;
    if (*cnt == p->count)
    {
        st00_w5a4_05_03_eyes_S = p + 1;
        if (st00_w5a4_05_03_eyes_S->count <= 0)
        {
            st00_w5a4_05_03_eyes_S += st00_w5a4_05_03_eyes_S->count;
        }
        step = st00_w5a4_05_03_eyes_S;
        *cnt = 0;
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(step->id, 0x2A, 0x33, 6));
    }
    cnt = st00_w5a4_05_03_mouth_timer;
    (*cnt)++;
    p = st00_w5a4_05_03_mouth_S;
    if (*cnt == p->count)
    {
        st00_w5a4_05_03_mouth_S = p + 1;
        if (st00_w5a4_05_03_mouth_S->count <= 0)
        {
            st00_w5a4_05_03_mouth_S += st00_w5a4_05_03_mouth_S->count;
        }
        step = st00_w5a4_05_03_mouth_S;
        *cnt = 0;
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(step->id, 0x2A, 0x33, 6));
    }
}

void st00_w5a4_05_03_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st00_w5a4_05_03_lip_cues.cue_0->u.end != 0xFF &&
        st00_w5a4_05_03_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_03_lip_cues.cue_0->line == scene->value_1C)
    {
        st00_w5a4_05_03_lips_part0_show(wp, st00_w5a4_05_03_lip_cues.cue_0->index);
        st00_w5a4_05_03_lip_cues.cue_0++;
    }
    if (st00_w5a4_05_03_lip_cues.cue_4->u.end != 0xFF &&
        st00_w5a4_05_03_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st00_w5a4_05_03_lip_cues.cue_4->line == scene->value_1C)
    {
        st00_w5a4_05_03_lips_part1_show(wp, st00_w5a4_05_03_lip_cues.cue_4->index);
        st00_w5a4_05_03_lip_cues.cue_4++;
    }
    st00_w5a4_05_03_lips_update(wp);
}

void st00_w5a4_05_03_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_78       = 0;
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    EM_Char_Set(wp, 0, 0);
    st00_w5a4_05_03_lip_cues.cue_0 = st00_w5a4_05_03_eyes_cues;
    st00_w5a4_05_03_lip_cues.cue_4 = st00_w5a4_05_03_mouth_cues;
    wp->routine_0++;
}

void st00_w5a4_05_03_pose_0(void)
{
}

void st00_w5a4_05_03_pose_1_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 0x10, 0);
    wp->routine_2++;
}

void st00_w5a4_05_03_pose_1_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x18)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_03_pose_1_2(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x50000;
    if (*wp->anim_98 == 0x36)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->rotation.y += 0x800;
        wp->routine_2++;
    }
}

void st00_w5a4_05_03_pose_1_3(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x50000;
    if (*wp->anim_98 == 0xE)
    {
        wp->routine_2++;
    }
}

void st00_w5a4_05_03_pose_1_4(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x200000;
    if (*wp->anim_98 == 0x1C)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_05_03_pose_1_5(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = *wp->anim_98;
    if ((temp_v1 == 4) || (temp_v1 == 0xC))
    {
        Sound_call(0x91, 0, 0x64);
    }
    wp->position_fixed.v.z += 0x200000;
}

void st00_w5a4_05_03_pose_1(STAGE_OBJ *wp)
{
    st00_w5a4_05_03_pose_1_tbl[wp->routine_2](wp);
}

void st00_w5a4_05_03_main(STAGE_OBJ *wp)
{
    st00_w5a4_05_03_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

void st00_w5a4_05_03_move(STAGE_OBJ *wp)
{
    STAGE_PL.value_2C = wp->position.x;
    STAGE_PL.value_2E = wp->position.y;
    STAGE_PL.value_30 = wp->position.z;
    if (wp->routine_0 != 0)
    {
        st00_w5a4_05_03_main(wp);
    }
    else
    {
        st00_w5a4_05_03_init(wp);
    }
    st00_w5a4_05_03_lips_cue(wp);
    STAGE_PL.position.x = wp->position.x;
    STAGE_PL.position.y = wp->position.y;
    STAGE_PL.position.z = wp->position.z;
}

void st00_w5a4_08_02_init(ST00_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->position_fixed.v.x = 0x02000000;
    wp->position_fixed.v.y = 0xE3FF0000;
    wp->anim_AC            = 0;
    wp->position_fixed.v.z = 0x03000000;
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->part_100[2].value_3  = -1;
    wp->part_100[1].value_3  = -1;
    wp->part_100[10].value_0 = 0xD;
    wp->scale.v.x = wp->scale.v.y = wp->scale.v.z = 0x200;
    wp->value_78                                  = 0;
    wp->part_100[0].value_3                       = 0;
    wp->scale.v.pad                               = 0x14A5;
    wp->routine_0++;
}

void st00_actor_anim_0_ed88(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_08_02_pose_1_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 0x10, 0);
    wp->routine_2++;
}

void st00_w5a4_08_02_pose_1_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x12)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->routine_2++;
    }
    Obj_pos_set(wp, 0x17, 0, 0);
}

void st00_w5a4_08_02_pose_1_2(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x17, 0, 0);
}

void st00_w5a4_08_02_pose_1(STAGE_OBJ *wp)
{
    st00_w5a4_08_02_pose_1_tbl[wp->routine_2](wp);
}

void st00_w5a4_08_02_pose_2_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 0x12, 0);
    wp->routine_2++;
}

void st00_w5a4_08_02_pose_2_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x77)
    {
        EM_Char_Set(wp, 0x14, 0);
        wp->routine_2++;
    }
}

void st00_obj_nop_ef74(void)
{
}

void st00_w5a4_08_02_pose_2(STAGE_OBJ *wp)
{
    st00_w5a4_08_02_pose_2_tbl[wp->routine_2](wp);
}

void st00_actor_anim_13(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_08_02_main(STAGE_OBJ *wp)
{
    st00_w5a4_08_02_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    Model_Shadow_Trans(wp, 0x190, 0x200, 0);
    EM_Char_Move(wp);
}

void st00_w5a4_08_02_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 != 0)
    {
        st00_w5a4_08_02_main(wp);
        return;
    }
    st00_w5a4_08_02_init((ST00_OBJ *)wp);
}

void st00_w5a4_08_03_init(ST00_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_78             = 0;
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x42100200;
    wp->part_100[2].value_3  = -1;
    wp->part_100[1].value_3  = -1;
    wp->part_100[0].value_3  = 0;
    wp->part_100[10].value_0 = 0xD;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st00_w5a4_08_03_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
        return;
    }
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st00_w5a4_08_03_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x15, 0);
        wp->routine_2++;
        return;
    }
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st00_w5a4_08_03_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
        return;
    }
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st00_actor_anim_0_f260(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st00_w5a4_08_03_main(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    st00_w5a4_08_03_pose_tbl[wp->routine_1](wp);
    Model_Shadow_Trans(wp, 0x190, 0x200, 0);
}

void st00_w5a4_08_03_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 != 0)
    {
        st00_w5a4_08_03_main(wp);
        return;
    }
    st00_w5a4_08_03_init(wp);
}
