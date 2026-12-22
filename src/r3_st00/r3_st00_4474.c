#include "common.h"
#include "st00.h"

#ifdef __wasm32__
void Obj_item_drop(void *wp, void *obj);
#endif

void st00_em0a_02_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 != 0)
    {
        st00_em0a_02_main(wp);
        return;
    }
    st00_em0a_02_init(wp);
}

void st00_em0a_02_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.v.x = wp->scale.v.y = wp->scale.v.z = 0x200;
    wp->scale.v.pad                               = 0x4210;
    wp->anim_AC                                   = 0;
    wp->rotation.y                                = 0xC00;
    EM_Char_Set(wp, wp->anim_AC, 0);
    wp->routine_0++;
}

void st00_em0a_02_pose_0(void)
{
}

void st00_em0a_02_pose_1_0(STAGE_OBJ *wp)
{
    wp->u_C.timer = 500;
    wp->routine_2++;
}

void st00_em0a_02_pose_1_1(STAGE_OBJ *wp)
{
    if (--wp->u_C.timer == 0)
    {
        wp->u_C.timer            = 0x80;
        st00_em0a_02_jet_flame_0 = st00_jet_flame_open(wp, 0x14A, 0xA, 0x244, 0);
        st00_em0a_02_jet_flame_1 = st00_jet_flame_open(wp, -0x14A, 0xA, 0x244, 0);
        wp->routine_2++;
    }
    wp->position_fixed.v.y -= 0x30750;
}

void st00_em0a_02_pose_1_2(STAGE_OBJ *wp)
{
    if (--wp->u_C.timer == 0x1C)
    {
        st00_em0a_02_jet_flame_0->routine_0 = 2;
        st00_em0a_02_jet_flame_1->routine_0 = 2;
        st00_em0a_02_jet_flame_0            = st00_jet_flame_open(wp, 0x14A, 0xA, 0x244, 1);
        st00_em0a_02_jet_flame_1            = st00_jet_flame_open(wp, -0x14A, 0xA, 0x244, 1);
    }
    if (wp->u_C.timer == 4)
    {
        st00_jet_flame_open(wp, 0x14A, 0xA, 0x208, 2);
        st00_jet_flame_open(wp, -0x14A, 0xA, 0x208, 2);
    }
    if (wp->u_C.timer == 0)
    {
        st00_em0a_02_jet_flame_0->routine_0 = 2;
        st00_em0a_02_jet_flame_1->routine_0 = 2;
        wp->routine_2++;
    }
    wp->position_fixed.v.y += -0x10750;
    wp->rotation.y += 3;
}

void st00_em0a_02_pose_1_3(STAGE_OBJ *wp)
{
    wp->rotation.y += 0xC;
    Obj_pos_set(wp, 0x900, -0xFA, 0);
}

void st00_em0a_02_pose_1_4(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st00_em0a_02_pose_1(ST00_MOVER *wp)
{
    wp->position_fixed_prev.x  = wp->position_fixed.v.x;
    wp->position_fixed_prev.y  = wp->position_fixed.v.y;
    wp->position_fixed_prev.z  = wp->position_fixed.v.z;
    wp->rotation_prev.words[0] = wp->rotation.words[0];
    wp->rotation_prev.words[1] = wp->rotation.words[1];
    st00_em0a_02_pose_1_tbl[wp->routine_2](wp);
    Ride_carry(STAGE_SCENE.slot_24[0], wp);
}

void st00_em0a_02_main(STAGE_OBJ *wp)
{
    st00_em0a_02_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

// The pouncer (also in ST09, st09_pouncer_move; a slot laid out like stcom15's): crawls and
// chases in surges, rears up and lunges a few times, and pounces in an arc when the player is
// close in front; heavy hits, ledges and its entrance (variant 1, after a scene flag) throw it
// into a tumble. Actions in st00_pouncer_action_tbl; st00_pouncer_pick_move chooses the next.
void st00_pouncer_move(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st00_pouncer_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 4))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0x30, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                  ctl->power_8 | 0x4880000,
                  0x800000, 0);
    }
    ctl->hit_14 = 0;
}

// ported from r3_st09 st09_pouncer_init
void st00_pouncer_init(STAGE_STCOM15_WORK_348 *wp)
{
    sint32 life;

    wp->rotation.x          = 0;
    wp->rotation.z          = 0;
    *(uint32 *)&wp->turn_64 = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x02000200;
    wp->scale.words[1]          = 0x200;
    wp->ctl.flags_0             = 0xE;
    *(uint32 *)&wp->ctl.timer_4 = 0;
    *(uint32 *)&wp->ctl.power_8 = 0;
    wp->ctl.hit_14              = 0;
    wp->ctl.value_18            = 0;
    Search_Player_Init(wp->ctl.track_24, Em_param_tbl[wp->kind_2]->track_F, -0x60);
    wp->ctl.timer_36 = 4;
    wp->ctl.timer_34 = wp->position.pad;
    wp->position.pad = 0;
    life             = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78       = st00_pouncer_box;
    wp->data_10      = NULL;
    wp->life_6E      = life;
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    switch (wp->variant_3)
    {
        case 0:
            wp->position.y            = Scr_height_check(wp);
            wp->position_fixed.y      = wp->position.y << 16;
            wp->routine_0             = 1;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 1:
            if (!Sce_flag_test((uint16)wp->ctl.timer_34))
            {
                wp->routine_0 = 1;
                wp->routine_1 = 4;
                wp->routine_2 = 0xFF;
                wp->routine_3 = 0;
                wp->flags_0 &= ~2;
                EM_Char_Set(wp, 0, 0);
                wp->ctl.flags_0 = (wp->ctl.flags_0 | 0x40) & ~6;
                break;
            }
            // fall through
        default:
            wp->position.y            = Scr_height_check(wp);
            wp->position_fixed.y      = wp->position.y << 16;
            wp->routine_0             = 1;
            wp->routine_1             = 1;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            wp->turn_66 = 0;
            break;
    }
    wp->scale.v.pad = 0x4210;
}

void st00_pouncer_main(ST00_ACTOR_B *wp)
{
    ST00_ACTOR_CTL_B *ctl;
    STCOM_EFFECT *fx;

    ctl = &wp->ctl;
    if (wp->ctl.flags_0 & 0x20)
    {
        if (Search_Player(ctl->track_24, wp))
        {
            wp->ctl.flags_0 |= 0x10;
        }
        else
        {
            wp->ctl.flags_0 &= ~0x10;
        }
    }
    if (ctl->flags_0 & 2)
    {
        st00_pouncer_damage(wp);
    }
    st00_pouncer_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 4:
                wp->routine_1 = 3;
                break;
            case 5:
                wp->routine_1 = 3;
                break;
            case 3:
                if (ctl->flags_0 & 0x10)
                {
                    wp->routine_1 = 2;
                    break;
                }
                // fall through
            default:
                st00_pouncer_pick_move(wp);
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (ctl->flags_0 & 0x80)
    {
        if (--ctl->u_34.timer[1] < 0)
        {
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0         = 5;
                fx->kind_2          = 0x80;
                fx->variant_3       = 0x41;
                fx->sprite.position = wp->position;
            }
            Close_EM_WORK(wp);
            Obj_item_drop(wp, &wp->joint_180);
            Sound_call2(0xA1, &wp->joint_180);
        }
    }
}

void st00_pouncer_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st00_pouncer_wait(ST00_ACTOR *wp)
{
    STAGE_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.timer_4 = 0x3C;
            wp->ctl.value_8 = 0;
            wp->ctl.flags_0 &= ~0x20;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_pouncer_crawl(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x30;
            wp->accel.x      = 4;
            ctl->timer_4     = 0x32;
            ctl->level_6     = 0x19;
            ctl->power_8     = 0;
            ctl->flags_0 &= ~0x20;
            // fall through
        case 1:
            if (--ctl->level_6 < 0)
            {
                ctl->level_6     = 0x19;
                wp->velocity.v.x = 0x30;
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            wp->velocity.v.x += wp->accel.x;
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (hit & 0xF00)
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (wp->position.y - wp->position_prev.y > 0x20)
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21))
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_pouncer_chase(STAGE_STCOM15_WORK_348 *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 2;
            wp->velocity.v.x = 0x100;
            wp->accel.x      = 0x10;
            ctl->timer_4     = 0xC;
            ctl->power_8     = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->velocity.v.x = 0x100;
                ctl->timer_4     = 0xC;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x30)) & 0xFFF;
            Obj_pos_set(wp, (uint8)wp->step_flag_A6, 0, 0);
            wp->velocity.v.x += wp->accel.x;
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (hit & 0xF00)
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (wp->position.y - wp->position_prev.y > 0x20)
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21))
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (wp->dist_80 < 0x1E848)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x40, &pl->position_fixed,
                             pl->rotation.y, 0x400))
                {
                    wp->routine_1             = 5;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->anim_AC               = wp->anim_prev_AD;
                    break;
                }
            }
            if (!(ctl->flags_0 & 0x10))
            {
                ctl->flags_0 = (ctl->flags_0 | 1) & ~0x20;
            }
            break;
    }
}

void st00_pouncer_threaten(STAGE_STCOM15_WORK_348 *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 7;
            ctl->timer_4  = 0xC;
            ctl->power_8  = 0;
            Search_Player_Reset(ctl->track_24);
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = (ctl->rand_2 & 1) + 0xC;
                ctl->timer_4  = 6;
                ctl->flags_0 |= 0x20;
            }
            else
            {
                if (ctl->timer_4 < 3)
                {
                    break;
                }
                Obj_pos_set(wp, -0x50, 0, 0);
                Scr_collision_check(wp);
                wp->position.y       = Scr_height_check(wp);
                wp->position_fixed.y = wp->position.y << 16;
                if (!(((wp->position.y - wp->position_prev.y < 0)
                           ? wp->position_prev.y - wp->position.y
                           : wp->position.y - wp->position_prev.y) < 0x21))
                {
                    wp->position       = wp->position_prev;
                    wp->position_fixed = wp->position_fixed_prev;
                }
                break;
            }
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC += 2;
            ctl->timer_4 = (ctl->rand_2 & 7) + 8;
            if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                         pl->rotation.y, 0x800))
            {
                ctl->level_6 = (ctl->rand_2 & 3) + 1;
            }
            else
            {
                ctl->level_6 = (ctl->rand_2 & 7) + 3;
            }
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                if (--ctl->level_6 < 0)
                {
                    wp->routine_2 = 4;
                    wp->anim_AC += 2;
                    ctl->timer_4 = 0xD;
                }
                else
                {
                    wp->anim_AC ^= 1;
                    ctl->timer_4 = (ctl->rand_2 & 7) + 7;
                    break;
                }
            }
            else
            {
                if (ctl->flags_0 & 0x10)
                {
                    ctl->level_6 = 0;
                }
                break;
            }
            // fall through
        case 4:
            Obj_pos_set(wp, 0x33, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21))
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_pouncer_tumble(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0xFF:
            if (!Sce_flag_test((uint16)ctl->timer_34))
            {
                break;
            }
            wp->flags_0 |= 2;
            ctl->flags_0 |= 6;
            // fall through
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 4;
            if (ctl->flags_0 & 0x40)
            {
                wp->velocity.v.x = (ctl->rand_2 & 3) << 7;
                wp->velocity.v.y = (-(ctl->rand_2 & 0x30) + 1) * 16;
                wp->accel.y      = (((ctl->rand_2 >> 3) & 6) + 1) * 16;
                ctl->flags_0 &= ~0x40;
            }
            else
            {
                wp->velocity.v.x = 0x200;
                wp->velocity.v.y = -0x100;
                wp->accel.y      = 0x40;
                wp->rotation.y &= 0xFFF;
            }
            ctl->timer_4 = 0x10;
            ctl->level_6 = 0;
            ctl->power_8 = 0;
            ctl->flags_0 &= ~0x28;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2    = 1;
                wp->velocity.v.x = 0x88;
                wp->velocity.v.y = -0xF0;
                wp->accel.y      = 0x30;
            }
            // fall through
        case 1:
            Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
            wp->velocity.v.y += wp->accel.y;
            hit = Scr_collision_check(wp);
            if (hit & 0xF00)
            {
                wp->velocity.v.x = 0;
            }
            if (hit & 0x1000)
            {
                if (++ctl->level_6 == 1)
                {
                    wp->routine_2    = 2;
                    wp->anim_AC      = 5;
                    wp->velocity.v.x = 0xF0;
                    wp->velocity.v.y = 0;
                    wp->accel.y      = 0;
                    ctl->timer_4     = 2;
                    break;
                }
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st00_pouncer_pounce(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    if (ctl->hit_14 & 0x2000000)
    {
        ctl->power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 7;
            ctl->timer_4  = 9;
            ctl->power_8  = Em_param_tbl[wp->kind_2]->power_A;
            ctl->flags_0 &= ~0x20;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = 8;
                ctl->timer_4  = 0xB;
            }
            else
            {
                Obj_pos_set(wp, -0x50, 0, 0);
                Scr_collision_check(wp);
                wp->position.y       = Scr_height_check(wp);
                wp->position_fixed.y = wp->position.y << 16;
                if (!(((wp->position.y - wp->position_prev.y < 0)
                           ? wp->position_prev.y - wp->position.y
                           : wp->position.y - wp->position_prev.y) < 0x21))
                {
                    wp->position       = wp->position_prev;
                    wp->position_fixed = wp->position_fixed_prev;
                }
                break;
            }
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 9;
            ctl->timer_4  = -3;
            Obj_pos_set(wp, 0x640, -0x5A0, 0);
            Scr_collision_check(wp);
            Sound_call2(0xBA, &wp->position);
            break;
        case 3:
            if (++ctl->timer_4 < 0)
            {
                wp->position.y -= ctl->timer_4 * ctl->timer_4 * 4;
            }
            else
            {
                wp->position.y += ctl->timer_4 * ctl->timer_4 * 4;
            }
            wp->position_fixed.y = wp->position.y << 16;
            Obj_pos_set(wp, 0x370, 0, 0);
            hit = Scr_collision_check(wp);
            if (hit & 0xF00)
            {
                wp->velocity.v.x = 0;
            }
            if (hit & 0x1000)
            {
                wp->routine_2 = 4;
                wp->anim_AC   = 0xA;
                ctl->timer_4  = 0xA;
                ctl->power_8  = 0;
            }
            if (ctl->hit_14 & 0x2000000)
            {
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                wp->rotation.y            = (wp->rotation.y + 0x800) & 0xFFF;
                ctl->power_8              = 0;
            }
            break;
        case 4:
            Obj_pos_set(wp, 0xA0, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21))
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

sint32 st00_pouncer_pick_move(ST00_ACTOR *wp)
{
    sint16 i;
    sint16 sum;

    sum = 0;
    for (i = 0; i < 4; i++)
    {
        sum += st00_pouncer_move_rate_tbl[i];
        if ((wp->ctl.value_2 & 0xF) < sum)
        {
            break;
        }
    }
    wp->routine_1 = 1;
    switch (i)
    {
        case 0:
            wp->routine_1 = 3;
            break;
        case 1:
            wp->value_66 = 0;
            // fall through
        case 2:
            wp->value_66 = 0x10;
            break;
        case 3:
            wp->value_66 = -0x10;
            break;
    }
    return 1;
}

sint32 st00_pouncer_damage(ST00_ACTOR_B *wp)
{
    STCOM_SVECTOR origin = {0, 0, 0, 0};
    ST00_ACTOR_CTL_B *ctl;
    sint32 damage;
    sint16 angle;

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
                wp->ctl.flags_0 = (wp->ctl.flags_0 & ~2) | 0x88;
                damage          = Em_param_tbl[wp->kind_2]->limit_9;
            }
            if (wp->ctl.flags_0 & 8)
            {
                wp->ctl.timer_A += damage;
                if ((wp->ctl.hit_14 & 0x20000000) ||
                    wp->ctl.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA2, &wp->position);
                    if (wp->ctl.target_1C.pad & 1)
                    {
                        angle = Calc_degree2(&wp->position, &wp->ctl.target_1C);
                        if (((wp->rotation.y - angle + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->rotation.y = angle;
                        }
                        else
                        {
                            wp->rotation.y = (angle + 0x800) & 0xFFF;
                        }
                    }
                    else
                    {
                        angle          = Calc_degree2(&origin, &wp->ctl.target_1C);
                        wp->rotation.y = angle;
                    }
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                    ctl->timer_A              = 0;
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
            else
            {
                Sound_call2(((wp->ctl.hit_14 & 0x20000000) ||
                             wp->ctl.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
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

void st00_em1d_02_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 != 0)
    {
        st00_em1d_02_main(wp);
        return;
    }
    st00_em1d_02_init(wp);
}

void st00_em1d_02_init(ST00_SWAY *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->position_fixed.x = st00_em1d_02_param_tbl[wp->variant_3].x << 16;
    wp->position_fixed.y = st00_em1d_02_param_tbl[wp->variant_3].y << 16;
    wp->position_fixed.z = st00_em1d_02_param_tbl[wp->variant_3].z << 16;
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
    wp->vel_xy_44.half[0] = st00_em1d_02_param_tbl[wp->variant_3].speed_8;
    wp->vel_xy_44.half[1] = 0;
    wp->vel_z_48          = 0;
    wp->rotation.y        = st00_em1d_02_param_tbl[wp->variant_3].rot_6;
    wp->anim_AC           = 0;
    EM_Char_Set(wp, 0, 0);
    wp->scale.v.x = wp->scale.v.y = wp->scale.v.z = 0x200;
    wp->scale.v.pad                               = 0x4210;
    wp->count_1E0                                 = 0;
    wp->period_1E2                                = st00_em1d_02_param_tbl[wp->variant_3].period_E;
    wp->step_1E4                                  = 0x1000 / wp->period_1E2;
    wp->height_1E6                                = st00_em1d_02_param_tbl[wp->variant_3].height_C;
    wp->spin_1D8                                  = st00_em1d_02_param_tbl[wp->variant_3].spin_A;
    wp->base_1DA                                  = st00_em1d_02_param_tbl[wp->variant_3].y;
    wp->routine_0++;
}

void st00_em1d_02_main(ST00_SWAY *wp)
{
    STCOM_SVECTOR unused;

    Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
    wp->rotation.y = (wp->rotation.y + wp->spin_1D8) & 0xFFF;
    wp->position.y = wp->base_1DA + ((wp->height_1E6 * rsin(wp->step_1E4 * wp->count_1E0)) >> 12);
    wp->count_1E0  = ++wp->count_1E0 % wp->period_1E2;
    EM_Char_Move(wp);
}

void st00_em1f_move(ST00_ACTOR_B *wp)
{
    ST00_ACTOR_CTL_B *ctl;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st00_em1f_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (ctl->flags_0 & 0x20)
    {
        ScaleMatrix(&wp->matrix_208, &ctl->u_34.scale);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    if (ctl->flags_0 & 8)
    {
        ctl->pos_C = wp->joint_180;
        Set_Atari(&ctl->pos_C, 0x50, 0, 0x8000, wp->index_1, &ctl->hit_14, ctl->power_8 | 0x4880000,
                  0x800000, 0x80);
    }
    ctl->hit_14 = 0;
}

void st00_em1f_init(ST00_OBJ *wp)
{
    sint16 life;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_64.word  = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x200;
    wp->value_37C      = 0x1000;
    wp->value_380      = 0x1000;
    wp->value_384      = 0;
    wp->value_348      = 0x2C;
    wp->value_34C      = 0;
    wp->value_350      = 0;
    wp->value_35C      = 0;
    wp->value_360      = 0;
    Search_Player_Init(wp->track_36C, 0, -0x60);
    life                      = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78                = st00_em1f_box;
    wp->value_10              = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    wp->life_6E               = life;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    EM_Char_Set(wp, 0, 0);
    wp->scale.v.pad = 0x4210;
    wp->value_FF    = -1;
}

void st00_em1f_main(ST00_ACTOR_B *wp)
{
    ST00_ACTOR_CTL_B *ctl;

    ctl = &wp->ctl;
    if ((wp->ctl.flags_0 & 0x40) && Search_Player(wp->ctl.track_24, wp) != 0)
    {
        wp->ctl.flags_0 |= 0x10;
    }
    else
    {
        ctl->flags_0 &= ~0x10;
    }
    if (ctl->flags_0 & 2)
    {
        st00_em1f_damage(wp);
    }
    st00_em1f_action_tbl[wp->routine_1](wp);
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
                wp->routine_1 = 1;
                break;
            case 1:
                wp->kind_2                = 3;
                wp->variant_3             = 0x40;
                *(uint32 *)&wp->routine_0 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
}

void st00_em1f_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st00_em1f_action_0(ST00_ACTOR *wp)
{
    STAGE_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.value_8 = 0;
            // fall through
        case 1:
            if (wp->dist_80 <= 0x4E200)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st00_em1f_action_1(ST00_SPINNER *wp)
{
    ST00_SPIN *spin;

    spin = &wp->spin;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0;
            wp->value_FF     = 0;
            wp->spin.timer_4 = 8;
            wp->spin.value_8 = 0;
            // fall through
        case 1:
            if (--spin->timer_4 < 0)
            {
                Obj_pos_set(wp, 0x200, 0, 0);
                spin->angle_3C += 0x800;
                spin->flags_0 |= 1;
            }
            else
            {
                Obj_pos_set(wp, 0x40, 0, 0);
                spin->angle_3C += 0x100;
            }
            break;
    }
}

sint32 st00_em1f_damage(ST00_ACTOR *wp)
{
    uint32 hit;
    sint32 damage;

    hit    = wp->ctl.hit_14;
    damage = hit & 0xFFFFFF;
    if (damage != 0)
    {
        if (hit & 0x18000000)
        {
            Sound_call2(0xA3, &wp->position);
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->ctl.flags_0           = (wp->ctl.flags_0 & ~2) | 4;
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
