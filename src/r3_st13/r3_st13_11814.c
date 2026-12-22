#include "common.h"
#include "st13.h"

// The bomb thrower (also in ST00, st00_bomb_thrower_move): looks around and wanders; chasing,
// it throws bombs (SHL kind 6, stcom06) in random directions. It works between two heights,
// the ground (Scr_ground_check) and the floor below it (Scr_height_check): it sinks to the floor
// when the player comes close or hits it, waits there hidden (routine 0), and rises or hops
// back out. Outside its zone (st13_bomb_thrower_zone) it walks back (st13_bomb_thrower_return).
void st13_bomb_thrower_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st13_bomb_thrower_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    ST13_SP_13C = ctl->timer_38;
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x80, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 8))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0x50, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                  ctl->power_8 | 0x5880000,
                  0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st13_bomb_thrower_init(STAGE_STCOM15_WORK_4E0 *wp)
{
    sint16 ground;
    sint16 floor;

    wp->rotation.x          = 0;
    wp->rotation.z          = 0;
    *(uint32 *)&wp->turn_64 = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x200;
    wp->ctl.flags_0             = 0x2E;
    *(uint32 *)&wp->ctl.timer_4 = 0;
    *(uint32 *)&wp->ctl.power_8 = 0;
    wp->ctl.hit_14              = 0;
    wp->ctl.value_18            = 0;
    Search_Player_Init(wp->ctl.track_24, Work_5A4_param_tbl[wp->kind_2][wp->param_D].track_F,
                       -0x60);
    *(uint32 *)&wp->ctl.timer_34 = 0;
    *(uint32 *)&wp->ctl.timer_38 = 0;
    wp->ctl.u_3C.flag            = wp->position.pad;
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E =
        Work_5A4_param_tbl[wp->kind_2][wp->param_D].life_8 << 4;
    wp->box_78  = st13_bomb_thrower_box;
    wp->data_10 = NULL;
    if (!(wp->variant_3 & 0x7F))
    {
        ground                    = Scr_ground_check(wp);
        (&wp->ctl.u_3C.flag)[1]   = ground; // the union's second halfword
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
        (&wp->ctl.u_3C.flag)[1]   = floor; // the union's second halfword
        wp->position.y            = floor;
        wp->position_fixed.y      = floor << 16;
        wp->routine_0             = 1;
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        EM_Char_Set(wp, 0, 0);
    }
    wp->scale.v.pad = 0x4210;
}

void st13_bomb_thrower_main(STAGE_STCOM15_WORK_4E0 *wp)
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
        st13_bomb_thrower_damage(wp);
    }
    if (Game_work.stage_no == 0)
    {
        dx = wp->position.x - st13_bomb_thrower_zone;
        dz = wp->position.z - st13_bomb_thrower_zone_z;
        if (!(ctl->flags_0 & 0x40) && wp->life_6E > 0 &&
            (dx >= st13_bomb_thrower_zone_w || dz >= st13_bomb_thrower_zone_d))
        {
            wp->routine_1             = 0xB;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->flags_0 |= 0x40;
        }
    }
    st13_bomb_thrower_action_tbl[wp->routine_1](wp);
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
                    st13_bomb_thrower_pick_move(wp);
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

void st13_bomb_thrower_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st13_bomb_thrower_hide(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.power_8 = 0;
            wp->ctl.timer_4 = 0xF;
            // fall through
        case 1:
            if ((wp->variant_3 & 0x80) || Sce_flag_test(ctl->u_3C.flag))
            {
                if ((ctl->hit_14 & 0xFFFFFF) || (ctl->timer_4 < 0 && wp->dist_80 <= 0x3BD07))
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

void st13_bomb_thrower_look(STAGE_STCOM15_WORK_4E0 *wp)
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
            wp->ctl.flag_3A = ((wp->ctl.rand_2 & 2) ? 0x200 : -0x200) << shift;
            ctl->power_8    = 0;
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
        (wp->dist_80 <= 0x1FFFF || (ctl->hit_14 & 0xFFFFFF)))
    {
        wp->routine_1             = 4;
        *(uint16 *)&wp->routine_2 = 0;
        wp->anim_AC               = wp->anim_prev_AD;
        ctl->flags_0 &= ~1;
    }
}

void st13_bomb_thrower_wander(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 3;
            ctl->timer_4  = 0x5A;
            ctl->power_8  = 0;
            // fall through
        case 1:
            if (wp->dist_80 <= 0x1FFFF || (ctl->hit_14 & 0xFFFFFF))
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
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            break;
    }
}

void st13_bomb_thrower_chase(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;
    ST13_SHOT *shot;
    uint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->routine_3 = 0;
            wp->anim_AC   = 4;
            ctl->power_8  = 0;
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                wp->anim_AC = wp->anim_prev_AD;
                ctl->flags_0 |= 1;
                break;
            }
            if (ctl->timer_34 == 0 && wp->dist_80 <= 0x1FFFFF)
            {
                shot = (ST13_SHOT *)Open_SHL_WORK();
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
                if (wp->routine_3 < Work_5A4_param_tbl[wp->kind_2][wp->param_D].shot_num_B)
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
            else if (ctl->timer_36 == 0 && wp->dist_80 <= 0x1FFFF)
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
            if (wp->step_flag_A6 != 0)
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

void st13_bomb_thrower_sink(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->power_8         = Work_5A4_param_tbl[wp->kind_2][wp->param_D].power_A;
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

void st13_bomb_thrower_rise(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->power_8         = 0;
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
            if (wp->step_flag_A6 != 0)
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

void st13_bomb_thrower_hit(STAGE_STCOM15_WORK_4E0 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0xE;
            wp->ctl.timer_4 = 3;
            wp->ctl.power_8 = 0;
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

void st13_bomb_thrower_hit_sink(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->power_8     = 0;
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

void st13_bomb_thrower_hit_bounce(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->power_8  = 0;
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

void st13_bomb_thrower_turn(STAGE_STCOM15_WORK_4E0 *wp)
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
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            break;
    }
}

void st13_bomb_thrower_hop(STAGE_STCOM15_WORK_4E0 *wp)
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
            ctl->power_8     = 0;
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

void st13_bomb_thrower_return(STAGE_STCOM15_WORK_4E0 *wp)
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
            st13_bomb_thrower_goal.y = 0;
            st13_bomb_thrower_goal.x =
                st13_bomb_thrower_home.x + (st13_bomb_thrower_home_wh.x >> 1);
            st13_bomb_thrower_goal.z =
                st13_bomb_thrower_home.z + (st13_bomb_thrower_home_wh.z >> 1);
            wp->ctl.timer_4 = 0x10;
            wp->ctl.power_8 = 0;
            wp->ctl.flags_0 &= ~4;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y =
                    (wp->rotation.y +
                     Muku(&wp->position, &st13_bomb_thrower_goal, wp->rotation.y, 0x80)) &
                    0xFFF;
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 3;
            ctl->power_8  = 0;
            ctl->timer_4  = 300;
            // fall through
        case 2:
            wp->rotation.y =
                (wp->rotation.y +
                 Muku(&wp->position, &st13_bomb_thrower_goal, wp->rotation.y, 0x20)) &
                0xFFF;
            Obj_pos_set(wp, 0x70, 0, 0);
            Scr_collision_check(wp);
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0xD5, &wp->position);
            }
            dx = wp->position.x - st13_bomb_thrower_home.x;
            dz = wp->position.z - st13_bomb_thrower_home.z;
            if (--ctl->timer_4 < 0 || ((uint32)dx < st13_bomb_thrower_home_wh.x &&
                                       (uint32)dz < st13_bomb_thrower_home_wh.z))
            {
                ctl->flags_0 = (ctl->flags_0 | 5) & ~0x40;
            }
            break;
    }
}

sint32 st13_bomb_thrower_pick_move(STAGE_STCOM15_WORK_4E0 *wp)
{
    sint16 sum;
    sint16 i;
    uint8 *chance;
    chance = st13_bomb_thrower_move_rate_tbl;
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

sint32 st13_bomb_thrower_damage(STAGE_STCOM15_WORK_4E0 *wp)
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

void st13_pl_eyes_set(sint32 index)
{
    st13_pl_face.index_E = 0;
    st13_pl_face.shape_C = 0;
    st13_pl_face.prev_D  = -1;
    st13_pl_face.eyes_4  = st13_pl_eyes_tbl[index];
}

void st13_pl_mouth_set(sint32 index)
{
    st13_pl_face.index_11 = 0;
    st13_pl_face.shape_F  = 0;
    st13_pl_face.prev_10  = -1;
    st13_pl_face.mouth_8  = st13_pl_mouth_tbl[index];
}

void st13_pl_face_update(void)
{
    STAGE_PL_VIEW *pl;
    STAGE_FACE *face;

    pl   = &STAGE_PL;
    face = &st13_pl_face;
    switch (face->eyes_4[face->index_E + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_E = 0;
            break;
        default:
            face->index_E++;
            break;
    }
    face->prev_D = face->shape_C = face->eyes_4[face->index_E];
    switch (face->mouth_8[face->index_11 + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_11 = 0;
            break;
        default:
            face->index_11++;
            break;
    }
    face->prev_10 = face->shape_F = face->mouth_8[face->index_11];
    pl->eyes_168  = face->shape_C;
    pl->mouth_169 = face->shape_F;
}

void st13_nop(void)
{
}

void st13_event_script_step_0(STAGE_ROOM *wp)
{
    uint8 a;
    uint8 b;

    if (wp->frame_10 == 1)
    {
        a                           = STAGE_PL.weapon_right_no;
        b                           = STAGE_PL.weapon_left_no;
        STAGE_PL.demo_seq_no        = 0x81;
        STAGE_PL.weapon_left_no     = 0;
        STAGE_PL.weapon_right_no    = 0;
        st13_event_weapon_save      = a;
        st13_event_weapon_left_save = b;
    }
}

void st13_event_script_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        STAGE_PL.demo_seq_no = 0x82;
        st13_pl_eyes_set(0);
        st13_pl_mouth_set(0);
    }
    st13_pl_face_update();
}

void st13_event_init(STAGE_ROOM *wp)
{
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st13_event_camera;
    wp->script_A4          = st13_event_script;
}

void st13_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st13_event_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                pl->routine_0   = 3;
                pl->routine_1   = 1;
                pl->fixed_428.x = 0x1040000;
                pl->fixed_428.y = 0xFF9F0000;
                pl->fixed_428.z = 0xF00000;
                pl->flags_bd |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_saved_x             = 0;
                pl->rot_saved_z             = 0;
                *(sint16 *)&pl->rot_saved_y = -0x800; // a signed store (addiu)
                wp->routine_4++;
            }
            break;
        case 1:
            wp->routine_4++;
            Cd_xa_play_id(0x20010020);
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 5;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 4:
            Fade_start(3);
            st13_event_init(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                Sce_flag_on(0x21);
                wp->routine_4 = 10;
            }
            // fall through
        case 10:
            st13_event_step_call((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x12;
                Room_entry_room     = 0;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                wp->flags_0         = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                pl->weapon_right_no = st13_event_weapon_save;
                pl->weapon_left_no  = st13_event_weapon_left_save;
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
                wp->routine_4 = 0;
            }
            break;
    }
}
