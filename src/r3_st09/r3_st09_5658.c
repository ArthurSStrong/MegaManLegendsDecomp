#include "common.h"
#include "st09.h"

#ifdef __wasm32__
void Sce_flag_off(sint32 flag);
#endif

#ifdef __wasm32__
void st09_gunner_move(ST09_VIEW *wp);
#endif

#ifdef __wasm32__
void Obj_item_drop(void *wp, void *obj);
#endif

void st09_em04_move(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_FIXED_VECTOR *scale;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st09_em04_tbl[wp->routine_0](wp);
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
        // The joint matrices at +0x208, +0x228 and +0x248, scaled by the vector at the block's
        // +0x34.
        scale = &ST09_STCOM15_SCALE(ctl);
        ScaleMatrix((STCOM_MATRIX *)&wp->joints_180[0x11], scale);
        ScaleMatrix((STCOM_MATRIX *)&wp->joints_180[0x15], scale);
        ScaleMatrix((STCOM_MATRIX *)&wp->joints_180[0x19], scale);
    }
    if (wp->flags_0 & 2)
    {
        wp->position.y += ctl->turn_44;
        wp->position_fixed.y = wp->position.y << 16;
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
        wp->position.y -= ctl->turn_44;
        wp->position_fixed.y = wp->position.y << 16;
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 4))
    {
        ctl->pos_C = wp->joints_180[0];
        Set_Atari(&ctl->pos_C, 0x30, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                      ctl->power_8 | 0x4880000, 0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st09_em04_init(STAGE_STCOM15_WORK_348 *wp)
{
    sint32 life;

    wp->rotation.x          = 0;
    wp->rotation.z          = 0;
    *(uint32 *)&wp->turn_64 = 0;
    wp->flags_0 |= 2;
    st09_em04_wait_frame[wp->param_D * 2] = *(uint8 *)0x1F800000;
    st09_em04_wait[wp->param_D * 2]       = 0;
    Model_work_init(wp, NULL);
    wp->scale.words[0]           = 0x02000200;
    wp->scale.words[1]           = 0x200;
    *(uint32 *)&wp->ctl.timer_38 = 1;
    wp->ctl.hit_14               = 0;
    wp->ctl.value_18             = 0;
    *(uint32 *)&wp->ctl.timer_34 = 0x1000;
    wp->ctl.flags_0              = 0xEE;
    *(uint32 *)&wp->ctl.u_3C     = 0x1000;
    *(uint32 *)&wp->ctl.timer_4  = 0;
    *(uint32 *)&wp->ctl.power_8  = 0;
    Search_Player_Init(wp->ctl.track_24, Em_param_tbl[wp->kind_2]->track_F, -0x60);
    life                      = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78                = st09_em04_box;
    wp->data_10               = NULL;
    wp->life_6E               = life;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    wp->position.y            = Scr_height_check(wp) + 0x32;
    wp->ctl.turn_44           = -0x32;
    wp->routine_0             = 1;
    wp->routine_1             = 1;
    *(uint16 *)&wp->routine_2 = 0;
    wp->position_fixed.y      = wp->position.y << 16;
    EM_Char_Set(wp, 0xC, 0);
    wp->scale.v.pad = 0x4210;
}

void st09_em04_main(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    uint8 frame;
    sint32 i;

    ctl = &wp->ctl;
    if ((ctl->flags_0 & 0x100) && Search_Player(wp->ctl.track_24, wp) != 0)
    {
        ctl->flags_0 |= 0x10;
    }
    else
    {
        ctl->flags_0 &= ~0x10;
    }
    if (ctl->flags_0 & 2)
    {
        st09_em04_damage(wp);
    }
    if (ctl->flags_0 & 0x40)
    {
        if (wp->routine_1 >= 2 && wp->routine_1 != 6 && wp->dist_80 <= 0xAFC8)
        {
            wp->routine_1             = 5;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->flags_0 &= ~0xC0;
            st09_em04_wait[wp->param_D * 2] = 0x96;
        }
    }
    if ((ctl->flags_0 & 0x80) && st09_em04_wait[wp->param_D * 2] != 0)
    {
        if (wp->routine_1 >= 2)
        {
            wp->routine_1             = 7;
            *(uint16 *)&wp->routine_2 = 0;
        }
        ctl->flags_0 &= ~0x80;
    }
    st09_em04_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 1:
                if (ctl->flags_0 & 0x10)
                {
                    wp->routine_1 = 7;
                }
                else
                {
                    wp->routine_1 = 0;
                }
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 4:
            case 5:
            case 8:
                Obj_item_drop(wp, &wp->joints_180[0]);
                Close_EM_WORK(wp);
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 6:
            case 9:
                wp->routine_1             = 7;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            default:
                if (st09_em04_wait[wp->param_D * 2] != 0 || (ctl->flags_0 & 0x10))
                {
                    wp->routine_1 = 7;
                }
                else
                {
                    st09_em04_pick_move((ST09_ACTOR *)wp);
                }
                *(uint16 *)&wp->routine_2 = 0;
                break;
        }
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    frame = *(uint8 *)0x1F800000;
    i     = wp->param_D * 2;
    if (st09_em04_wait_frame[i] != frame && st09_em04_wait[i] != 0)
    {
        st09_em04_wait_frame[i] = frame;
        i                       = wp->param_D * 2;
        st09_em04_wait[i]       = st09_em04_wait[i] - 1;
    }
    if (ctl->flags_0 & 0x200)
    {
        if (ctl->level_6++ & 3)
        {
            *((uint8 *)wp + 0x108) = 5; // a byte past the named fields
            wp->scale.v.pad        = 0x1F;
            return;
        }
        *((uint8 *)wp + 0x108) = 6;
    }
}

void st09_em04_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st09_em04_action_0(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0xB;
            ctl->power_8  = 0;
            ctl->timer_4  = 0xB;
            ctl->flags_0 &= ~8;
            Sound_call2(0xBC, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2             = 2;
            ctl->timer_4              = 4;
            ST09_STCOM15_SCALE(ctl).y = 0x1000;
            ctl->flags_0 |= 0x20;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                wp->position.y += st09_em04_sink_bob_tbl[ctl->timer_4];
                wp->position_fixed.y = wp->position.y << 16;
                ctl->turn_44 -= st09_em04_sink_bob_tbl[ctl->timer_4];
                ST09_STCOM15_SCALE(ctl).y = st09_em04_sink_scale_tbl[ctl->timer_4];
                break;
            }
            wp->routine_2 = 3;
            ctl->timer_4  = 3;
            Sound_call2(0xBB, &wp->position);
            // fall through
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                wp->position.y += 0x11;
                wp->position_fixed.y = wp->position.y << 16;
                ctl->turn_44 -= 0x11;
                ST09_STCOM15_SCALE(ctl).y -= 0x555;
                break;
            }
            wp->routine_2             = 4;
            *((uint8 *)wp + 0x108)    = 4; // a byte past the named fields
            ST09_STCOM15_SCALE(ctl).y = 1;
            ctl->timer_4              = 0;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                wp->position.y       = Scr_height_check(wp) + 0x32;
                wp->position_fixed.y = wp->position.y << 16;
                ctl->turn_44         = -0x32;
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st09_em04_action_1(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            ctl->power_8 = 0;
            ctl->flags_0 = (ctl->flags_0 & ~8) | 0x400;
            if (st09_em04_wait[wp->param_D * 2] == 0 && wp->dist_80 > 0x20000)
            {
                break;
            }
            wp->routine_2          = 1;
            *((uint8 *)wp + 0x108) = 5; // a byte past the named fields
            ctl->timer_4           = 3;
            ctl->flags_0 |= 0x100;
            Search_Player_Reset(ctl->track_24);
            Sound_call2(0xBB, &wp->position);
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->position.y -= 0x11;
                wp->position_fixed.y = wp->position.y << 16;
                ctl->turn_44 += 0x11;
                ST09_STCOM15_SCALE(ctl).y += 0x555;
                break;
            }
            wp->routine_2             = 2;
            *((uint8 *)wp + 0x108)    = 6;
            ctl->timer_4              = 4;
            ST09_STCOM15_SCALE(ctl).y = 0x1000;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                wp->position.y += st09_em04_rise_bob_tbl[ctl->timer_4];
                wp->position_fixed.y = wp->position.y << 16;
                ctl->turn_44 -= st09_em04_rise_bob_tbl[ctl->timer_4];
                ST09_STCOM15_SCALE(ctl).y = st09_em04_rise_scale_tbl[ctl->timer_4];
                break;
            }
            wp->routine_2 = 3;
            ctl->timer_4  = 5;
            // fall through
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            ctl->timer_4  = 0xB;
            wp->anim_AC   = 0;
            Sound_call2(0xBC, &wp->position);
            ctl->flags_0 = (ctl->flags_0 | 8) & ~0x420;
            // fall through
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y =
                    (wp->rotation.y +
                     Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x80)) &
                    0xFFF;
                break;
            }
            wp->routine_2        = 5;
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            ctl->turn_44         = 0;
            ctl->timer_4         = 0x3C;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0 || (ctl->flags_0 & 0x10))
            {
                ctl->flags_0 = (ctl->flags_0 | 1) & ~0x100;
            }
            break;
    }
}

void st09_em04_action_2(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.timer_4 = 0x40;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_66) & 0xFFF;
            Obj_pos_set(wp, 0x48, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            ctl->turn_44         = 0;
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21) ||
                (hit & 0xF00))
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            break;
    }
}

void st09_em04_action_3(STAGE_ACTOR *wp)
{
    STAGE_ACTOR_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 2;
            wp->ctl.timer_4 = 4;
            wp->ctl.value_8 = 0;
            wp->ctl.flags_0 &= ~8;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st09_em04_action_4(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 timer;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 3;
            wp->velocity.v.x = 0x100;
            wp->ctl.timer_4  = 0xC;
            wp->ctl.power_8  = 0;
            wp->ctl.flags_0  = (wp->ctl.flags_0 & ~0xC2) | 0x200;
            wp->rotation.y &= 0xFFF;
            // fall through
        case 1:
            timer            = ctl->timer_4 - 1;
            ctl->timer_4     = timer;
            wp->velocity.v.y = (5 - timer) << 6;
            Obj_pos_set(wp, wp->velocity.v.x, (sint16)((5 - timer) << 6), 0);
            if (Scr_collision_check(wp) != 0)
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0         = 5;
                    fx->kind_2          = 0x80;
                    fx->variant_3       = 2;
                    fx->sprite.position = wp->joint_180;
                }
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st09_em04_action_5(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 1;
            ctl->timer_4  = 0x3C;
            ctl->power_8  = 0;
            ctl->flags_0 |= 0x200;
            // fall through
        case 1:
            Gauge_life_keep();
            if (wp->step_flag_A6 == 1)
            {
                Sound_call2(0xBD, &wp->position);
            }
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                             wp->rotation.y, 0x20)) &
                             0xFFF;
            Obj_pos_set(wp, 0x80, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            ctl->turn_44         = 0;
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21) ||
                (hit & 0xF00))
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (--ctl->timer_4 >= 0 && !(ctl->hit_14 & 0x2000000))
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 4;
            ctl->timer_4  = 0xA;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0         = 5;
                    fx->kind_2          = 0x80;
                    fx->variant_3       = 2;
                    fx->sprite.position = wp->joints_180[0];
                }
                ctl->flags_0 |= 9;
                break;
            }
            if (wp->step_flag_A6 == 1)
            {
                Sound_call2(0xBE, &wp->position);
            }
            Obj_pos_set(wp, 0, 0x200, 0);
            Scr_collision_check(wp);
            break;
    }
}

void st09_em04_action_6(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    sint32 timer;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 6;
            wp->velocity.v.x = 0x100;
            wp->ctl.timer_4  = 0xC;
            wp->ctl.power_8  = 0;
            wp->ctl.flags_0 &= ~8;
            // fall through
        case 1:
            timer            = ctl->timer_4 - 1;
            ctl->timer_4     = timer;
            wp->velocity.v.y = (7 - timer) << 6;
            Obj_pos_set(wp, wp->velocity.v.x, (sint16)((7 - timer) << 6), 0);
            if (!(Scr_collision_check(wp) & 0x1000))
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 7;
            ctl->timer_4  = 5;
            // fall through
        case 2:
            if ((sint16)--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st09_em04_action_7(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.timer_4 = 0x78;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            Gauge_life_keep();
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                             wp->rotation.y, 0x20)) &
                             0xFFF;
            Obj_pos_set(wp, 0x80, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            ctl->turn_44         = 0;
            if (wp->position.y - wp->position_prev.y > 0x20)
            {
                wp->routine_1             = 6;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                break;
            }
            if (!(((wp->position.y - wp->position_prev.y < 0)
                       ? wp->position_prev.y - wp->position.y
                       : wp->position.y - wp->position_prev.y) < 0x21) ||
                (hit & 0xF00))
            {
                wp->rotation.y     = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 0x81;
            }
            break;
    }
}

void st09_em04_action_8(ST09_ACTOR *wp)
{
    STCOM_EFFECT *fx;

    wp->ctl.power_8 = 0;
    fx              = Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0         = 5;
        fx->kind_2          = 0x80;
        fx->variant_3       = 2;
        fx->sprite.position = wp->joint_180;
    }
    wp->ctl.flags_0 |= 1;
}

void st09_em04_action_9(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    sint16 turn;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 1;
            ctl->power_8  = 0;
            // fall through
        case 1:
            turn           = Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x20);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (((turn < 0) ? -turn : turn) < 0x20)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

sint32 st09_em04_pick_move(ST09_ACTOR *wp)
{
    sint16 sum;
    sint16 i;

    sum = 0;
    for (i = 0; i < 4; i++)
    {
        sum += st09_em04_move_weight_tbl[i];
        if ((wp->ctl.random_2 & 0xF) < sum)
        {
            break;
        }
    }
    wp->routine_1 = 2;
    switch (i)
    {
        case 0:
            wp->routine_1 = 0;
            break;
        case 1:
            wp->spin_66 = 0;
            // fall through
        case 2:
            wp->spin_66 = 0x10;
            break;
        case 3:
            wp->spin_66 = -0x10;
            break;
    }
    return 1;
}

sint32 st09_em04_damage(STAGE_STCOM15_WORK_348 *wp)
{
    STCOM_SVECTOR origin = {0, 0, 0, 0};
    STAGE_STCOM15_CTL *ctl;
    uint32 damage;
    sint16 turn;
    sint16 id;

    damage = wp->ctl.hit_14 & 0xFFFFFF;
    ctl    = &wp->ctl;
    if (damage != 0)
    {
        if (!(wp->ctl.flags_0 & 0x400) && (wp->ctl.hit_14 & 0x38000000))
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                wp->ctl.flags_0 = (wp->ctl.flags_0 & ~2) | 8;
                damage          = Em_param_tbl[wp->kind_2]->limit_9;
            }
            if (wp->ctl.flags_0 & 8)
            {
                wp->ctl.timer_A += damage;
                if (!(wp->ctl.flags_0 & 0x200) && !(wp->ctl.hit_14 & 0x20000000) &&
                    wp->ctl.timer_A < Em_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA0, &wp->position);
                    if (wp->routine_1 != 3)
                    {
                        wp->routine_1             = 3;
                        *(uint16 *)&wp->routine_2 = 0;
                    }
                }
                else
                {
                    Sound_call2(0xA2, &wp->position);
                    if (ctl->target_1C.pad & 1)
                    {
                        turn = Calc_degree2(&wp->position, &ctl->target_1C);
                        if (((wp->rotation.y - turn + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->rotation.y = turn;
                        }
                        else
                        {
                            wp->rotation.y = (turn + 0x800) & 0xFFF;
                        }
                    }
                    else
                    {
                        turn = Calc_degree2(&origin, &ctl->target_1C);
                        if (((turn - wp->rotation.y + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->rotation.y = (turn + 0x800) & 0xFFF;
                        }
                        else
                        {
                            wp->rotation.y = turn;
                        }
                    }
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                    ctl->timer_A              = 0;
                }
            }
            else
            {
                id = 0xA2;
                if (!(wp->ctl.flags_0 & 0x200) && !(wp->ctl.hit_14 & 0x20000000) &&
                    wp->ctl.timer_A < Em_param_tbl[wp->kind_2]->limit_9)
                {
                    id = 0xA0;
                }
                Sound_call2(id, &wp->position);
            }
            wp->scale.v.pad        = 0x7FFF;
            *((uint8 *)wp + 0x108) = 6; // a byte past the named fields
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

// The gunner's base (also in ST1D, st1d_gunner_base_move): opens the gunner (Open_EM_WORK, from
// st09_gunner_base_spawn_tbl[value_C]) and four effects (two lights on its head), runs
// st09_gunner_move for it and flashes the lights when it fires. On its own (value_F & 0x40, no
// gunner) it spins and fires two shells (st09_gunner_base_fire); when it dies the gunner goes to
// st09_gunner_spin_main.
void st09_gunner_base_move(ST09_VIEW_B *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_SVECTOR *save;
    sint16 i;
    sint16 rot;

    ext                     = &wp->ext;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->u_15C.h[1]          = 0x4210;
    wp->ext.u_2.h           = rand();
    st09_gunner_base_tbl[wp->routine_0](wp);
    Mem_copy_words(&wp->ext.u_34, (void *)0x1F800120, 6);
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ext->flags_0 & 4))
    {
        ext->pos_C = wp->vec_180[1];
        Set_Atari(&ext->pos_C, 0x50, 0, 0x8000, wp->work_id_1, &ext->hit_14,
                      ext->power_8 | 0x4880000, 0x800000, 0);
    }
    if ((wp->flags_0 & 1) && !((uint8)wp->flags_F & 0x40))
    {
        if (!((uint8)wp->flags_F & 2))
        {
            st09_gunner_move(ext->u_4C.p);
        }
        if ((uint8)wp->flags_F & 1)
        {
            if (!((uint8)wp->flags_F & 4))
            {
                ((STAGE_OBJ *)ext->effect_50)->routine_1 = 0;
                ((STAGE_OBJ *)ext->piece_54)->routine_1  = 0;
            }
            wp->flags_F &= ~1;
        }
        for (i = 0, save = st09_gunner_base_save_pos; i < 2; i++)
        {
            *save                        = wp->position;
            *st09_gunner_base_save_fixed = wp->position_fixed;
            rot                          = wp->rotation.y;
            wp->rotation.y               = (ext->u_44.h[1] + rot) & 0xFFF;
            Obj_pos_set(wp, st09_gunner_base_fx_ofs_tbl[i], -0x8A0, 0);
            ((STAGE_FX **)&ext->effect_50)[i]->x_1C = wp->position.x;
            ((STAGE_FX **)&ext->effect_50)[i]->y_1E = wp->position.y;
            ((STAGE_FX **)&ext->effect_50)[i]->z_20 = wp->position.z;
            wp->position                            = *save;
            wp->position_fixed                      = *st09_gunner_base_save_fixed;
            wp->rotation.y                          = rot;
        }
    }
    ext->hit_14 = 0;
}

void st09_gunner_base_init(ST09_VIEW_B *wp)
{
    STAGE_ACTOR_EXT *ext;
    STAGE_OBJ *fx;
    STAGE_OBJ *obj;
    ST09_SPAWN_REC *rec;
    sint16 ground;
    sint16 life;
    sint16 i;

    ext = &wp->ext;
    if (!((uint8)wp->flags_F & 0x40))
    {
        for (i = 0; i < 4; i++)
        {
            fx                                 = (STAGE_OBJ *)Open_EFFECT_WORK();
            ((STAGE_OBJ **)&ext->effect_50)[i] = fx;
            if (fx != NULL)
            {
                ((STAGE_OBJ **)&ext->effect_50)[i]->flags_0      = 9;
                ((STAGE_OBJ **)&ext->effect_50)[i]->kind_2       = 0xF;
                ((STAGE_OBJ **)&ext->effect_50)[i]->variant_3    = 1;
                ((STAGE_OBJ **)&ext->effect_50)[i]->u_C.b.byte_C = wp->variant_3 >> 4;
            }
            else
            {
                Close_EM_WORK(wp);
                // Frees the effects taken so far only when the first one failed (then [-1]).
                while (i == 0)
                {
                    i--;
                    Close_EFFECT_WORK(((STAGE_OBJ **)&ext->effect_50)[i]);
                }
                return;
            }
        }
        wp->value_D = ((STAGE_OBJ *)ext->u_58.obj)->work_id_1;
        wp->value_E = ((STAGE_OBJ *)ext->u_5C.p)->work_id_1;
        obj         = Open_EM_WORK();
        ext->u_4C.p = obj;
        if (obj != NULL)
        {
            rec                                         = &st09_gunner_base_spawn_tbl[wp->value_C];
            ((STAGE_OBJ *)ext->u_4C.p)->flags_0         = rec->flags_0;
            ((STAGE_OBJ *)ext->u_4C.p)->kind_2          = rec->kind_2;
            ((STAGE_OBJ *)ext->u_4C.p)->variant_3       = rec->variant_3;
            ((STAGE_OBJ *)ext->u_4C.p)->value_4         = rec->value_4;
            ((STAGE_OBJ *)ext->u_4C.p)->reserved05      = rec->value_5;
            *(sint32 *)&((STAGE_OBJ *)ext->u_4C.p)->u_C = rec->value_8;
            ((STAGE_OBJ *)ext->u_4C.p)->position = ((STAGE_OBJ *)ext->u_4C.p)->position_prev =
                rec->position;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.x =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.x =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.x << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.y =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.y =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.y << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.z =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.z =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.z << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.x = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.x =
                0;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.y = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.y =
                rec->rotation_7 << 4;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.z = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.z =
                0;
            ((STAGE_OBJ *)ext->u_4C.p)->u_C.b.byte_D = wp->work_id_1;
        }
        else
        {
            Close_EM_WORK(wp);
            for (i = 0; i < 4; i++)
            {
                Close_EFFECT_WORK(((STAGE_OBJ **)&ext->effect_50)[i]);
            }
            return;
        }
    }
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->u_64.w[0]  = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158            = 0x02000200;
    wp->u_15C.w[0]           = 0x200;
    ext->u_34.w              = 0;
    ext->u_38.w              = 0;
    ext->u_3C.w              = 0;
    ext->obj_40              = NULL;
    ext->u_44.fx[0]          = NULL;
    ext->u_44.fx[1]          = NULL;
    ext->flags_0             = 6;
    *(sint32 *)&ext->u_4     = 0;
    *(sint32 *)&ext->power_8 = 0;
    ext->hit_14              = 0;
    ext->value_18            = 0;
    ext->u_24.w[1]           = 0;
    life                     = Em_param_tbl[wp->kind_2]->life_8 << 4;
    wp->box_78               = st09_gunner_base_box;
    wp->life_6E              = life;
    wp->life_max_B0          = life;
    wp->life_prev_B2         = life;
    ground                   = Scr_height_check(wp);
    wp->position.y           = ground;
    wp->position_fixed.y     = ground << 16;
    wp->routine_0            = 1;
    if ((uint8)wp->flags_F & 0x40)
    {
        wp->routine_1 = 2;
    }
    else
    {
        wp->routine_1 = 0;
    }
    *(uint16 *)&wp->routine_2 = 0;
    wp->u_15C.h[1]            = 0x4210;
}

void st09_gunner_base_main(ST09_VIEW *wp)
{
    sint16 temp_v0;

    if (wp->ext.flags_0 & 2)
    {
        st09_gunner_base_damage(wp);
    }
    st09_gunner_base_action_tbl[wp->routine_1](wp);
    temp_v0 = wp->ext.timer_A;
    if (temp_v0 != 0)
    {
        wp->ext.timer_A = temp_v0 - 1;
    }
    if (!(wp->ext.flags_0 & 8))
    {
        Solid_set(wp, 3, -1, 0);
    }
}

void st09_gunner_base_close(ST09_VIEW *wp)
{
    Close_EM_WORK(wp);
    if (!((uint8)wp->u_C.b[3] & 0x40))
    {
        Close_EFFECT_WORK(wp->ext.effect_50);
        Close_EFFECT_WORK(wp->ext.piece_54);
        if (!((uint8)wp->u_C.b[3] & 2))
        {
            Close_EM_WORK(wp->ext.u_4C.p);
            Close_EFFECT_WORK(wp->ext.u_58.obj);
            Close_EFFECT_WORK(wp->ext.u_5C.p);
        }
    }
}

void st09_gunner_base_spin(ST09_VIEW *wp)
{
    sint16 temp_v0;

    wp->ext.power_8      = 0;
    wp->ext.u_44.h[1]    = (wp->ext.u_44.h[1] + 0x40) & 0xFFF;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
}

void st09_gunner_base_fire(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STAGE_PIECE *piece;
    sint16 i;
    sint16 y;

    ext             = &wp->ext;
    wp->ext.power_8 = 0;
    switch (wp->routine_2)
    {
        case 0:
            wp->ext.u_44.h[1] = (wp->ext.u_44.h[1] + 0x40) & 0xFFF;
            if ((wp->rotation.y + wp->ext.u_44.h[1]) & 0x3FF)
            {
                break;
            }
            wp->routine_2    = 1;
            wp->ext.u_4.h[0] = 15;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                i = 0;
                do
                {
                    piece = (STAGE_PIECE *)Open_SHL_WORK();
                    if (piece != NULL)
                    {
                        piece->flags_0        = 1;
                        piece->kind_2         = 9;
                        piece->variant_3      = 1;
                        piece->position       = wp->position;
                        piece->position_fixed = wp->position_fixed;
                        piece->angle_64       = (i ? wp->rotation.y + ext->u_44.h[1] + 0x800
                                                   : wp->rotation.y + ext->u_44.h[1]) &
                                                0xFFF;
                        Obj_pos_move(&piece->position, &piece->position_fixed, piece->angle_64,
                                     0x600, -0x7C0, 0);
                    }
                    i++;
                } while (i < 2);
                wp->routine_2 = 0;
            }
            break;
    }
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 16;
}

void st09_gunner_base_die(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_EFFECT *effect;
    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->u_44.h[1] = -30;
            wp->acc_y_4E  = 3;
            effect        = Open_EFFECT_WORK();
            if (effect != NULL)
            {
                effect->flags_0         = 5;
                effect->kind_2          = 0x80;
                effect->variant_3       = 0x41;
                effect->sprite.position = wp->vec_180;
            }
            wp->u_F8.s[3]    = -1;
            wp->ext.power_8  = 0;
            wp->ext.u_4.h[0] = 10;
            wp->ext.flags_0  = (wp->ext.flags_0 & ~4) | 8;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->flags_0 &= ~2;
                wp->u_C.b[3] |= 4;
                effect = Open_EFFECT_WORK();
                if (effect != NULL)
                {
                    effect->flags_0         = 5;
                    effect->kind_2          = 0x80;
                    effect->variant_3       = 0x40;
                    effect->sprite.position = wp->vec_188;
                }
#ifdef __wasm32__
                Obj_item_drop(wp, &wp->vec_180);
#else
                Obj_item_drop(wp, &wp->vec_180, effect);
#endif
                if (!(wp->u_C.b[3] & 0x42))
                {
                    ((STAGE_OBJ *)ext->u_4C.p)->routine_0 = 4;
                }
            }
            else
            {
                Obj_pos_set(wp, 0, wp->u_44.h[1] << 4, 0);
                wp->u_44.h[1] += wp->acc_y_4E;
                Scr_collision_check(wp);
                break;
            }
            // fall through
        case 2:
            if (!(wp->u_C.b[3] & 0x40))
            {
                if (wp->u_C.b[3] & 2)
                {
                    Close_EM_WORK(wp);
                    Close_EFFECT_WORK(ext->effect_50);
                    Close_EFFECT_WORK(ext->piece_54);
                }
            }
            else
            {
                Close_EM_WORK(wp);
            }
            break;
    }
}

sint32 st09_gunner_base_damage(ST09_VIEW *wp)
{
    sint32 damage;

    damage = wp->ext.hit_14 & 0xFFFFFF;
    if (damage)
    {
        if (wp->ext.hit_14 & 0x38000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->ext.flags_0 &= ~2;
                Sound_call2(0xA2, &wp->position);
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
            }
            wp->u_15C.h[1] = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

void st09_em13_01_move(ST09_STCOM13_WORK *wp)
{
    st09_em13_01_tbl[wp->routine_0](wp);
    wp->ctl.hit_14 = 0;
}

void st09_em13_01_init(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    STCOM_FIXED_VECTOR fixed;

    wp->flags_0 |= 2;
    ctl = &wp->ctl;
    if (wp->variant_3 != 0)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    wp->scale.v.pad          = 0x4210;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->power_8 = 0;
    ctl->hit_14              = 0;
    ctl->value_18            = 0;
    ctl->flags_0 |= 2;
    // Never used.
    fixed                     = wp->position_fixed;
    ctl->u_34.target.x        = 0x5905;
    ctl->u_34.target.z        = 0x26A2;
    ctl->u_34.target.y        = 0;
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->box_78                = st09_em13_01_box2;
    wp->data_10               = st09_em13_01_box;
    wp->velocity.v.x          = 0;
    wp->velocity.v.y          = 0;
    wp->velocity.v.z          = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0x14, 0);
    st09_em13_01_main(wp);
}

void st09_em13_01_main(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st09_em13_01_action_tbl[wp->routine_1](wp);
    ctl = &wp->ctl;
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 2:
                Close_EM_WORK(wp);
                Sce_flag_on(0xC);
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 1:
                wp->routine_1             = 2;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 0:
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            default:
                *(uint16 *)&wp->routine_2 = 0;
                break;
        }
        ctl->flags_0 &= ~1;
    }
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
    if (wp->flags_0 & 1)
    {
        Solid_set(wp, 3, -1, 0);
        if ((wp->flags_0 & 1) && (ctl->flags_0 & 2))
        {
            ctl->pos_C = wp->position;
            ctl->pos_C.y -= 0x50;
            Set_Atari(&ctl->pos_C, 0x50, 0, 0x8000, wp->index_1, &ctl->hit_14, 0x4000000,
                          0x800000, 0x80);
        }
    }
}

void st09_em13_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st09_em13_01_action_0(ST09_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST09_ACTOR_CTL *ctl;
    STAGE_ACTOR *obj;
    sint16 i;
    sint32 dx;
    sint32 dz;

    pl  = &Player_work;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC  = 0x14;
            ctl->timer_4 = 0x3C;
            // fall through
        case 1:
            for (i = 0, obj = Em_work_tbl; i < 16; i++, obj++)
            {
                if ((Em_work_used & (0x80000000 >> i)) && obj->kind_2 != 0x13 &&
                    (uint8)((obj->position.x >> 9) - st09_em13_01_area.x) < st09_em13_01_area.w &&
                    (uint8)((obj->position.z >> 9) - st09_em13_01_area.z) < st09_em13_01_area.d)
                {
                    break;
                }
            }
            if (i == 16)
            {
                ctl->flags_0 |= 8;
            }
            else
            {
                ctl->flags_0 &= ~8;
            }
            if ((sint16)ctl->timer_4 != 0)
            {
                ctl->timer_4--;
            }
            dx = (pl->position.x >> 9) - st09_em13_01_area.x;
            dz = (pl->position.z >> 9) - st09_em13_01_area.z;
            if (pl->target_184 == wp)
            {
                pl->target_184 = NULL;
                if (ctl->flags_0 & 8)
                {
                    if ((sint32)Moji_flag >= 0)
                    {
                        Sce_flag_on(0x60C);
                        wp->rotation.y = 0x5D4;
                    }
                }
                else if ((sint32)Moji_flag >= 0)
                {
                    ctl->timer_4 = 0x1C2;
                    MojiTaskExec2(4, wp->timer_C + 4);
                }
            }
            else if (ctl->hit_14 & 0xFFFFFF)
            {
                if ((sint32)Moji_flag >= 0)
                {
                    ctl->timer_4 = 0x1C2;
                    MojiTaskExec2(4, wp->timer_C + 5);
                }
            }
            else if ((uint32)dx >= st09_em13_01_area.w || (uint32)dz >= st09_em13_01_area.d)
            {
                if ((sint16)ctl->timer_4 == 0)
                {
                    ctl->timer_4 = 0x1C2;
                    ctl->flags_0 &= ~4;
                    MojiTaskExec2(4, wp->timer_C);
                }
            }
            else if (!(ctl->flags_0 & 4))
            {
                ctl->flags_0 |= 4;
                Sce_flag_off(0x60A);
                Sce_flag_off(0x60B);
                MojiTaskExec2(4, wp->timer_C);
            }
            break;
        case 2: // an empty case: retail's compare chain tests 1, then < 2
            break;
    }
}

void st09_em13_01_action_1(ST09_ACTOR *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (wp->frame_A4 == 0xF || wp->frame_A4 == 0x23)
            {
                wp->routine_2++;
                wp->anim_AC = 0x15;
                Message_event_set(&wp->position, 2, 0, wp->timer_C + 6);
            }
            break;
        case 1:
            if ((sint32)Moji_flag >= 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

void st09_em13_01_action_2(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    STCOM_EFFECT *fx;
    sint32 hit;
    sint32 dx;
    sint32 dz;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC      = 2;
            wp->velocity.v.x = 0x180;
            wp->velocity.v.y = 0x180;
            wp->accel.y      = 0xC0;
            ctl->timer_4     = 8;
            Sce_flag_on(0x60D);
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &ctl->u_34.target,
                                                             wp->rotation.y, 0x60)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
            hit = Scr_collision_check(wp);
            if (wp->position.y != wp->position_prev.y)
            {
                wp->velocity.v.y += wp->accel.y;
            }
            if (hit & 0x1000)
            {
                if (wp->velocity.v.y != 0x180)
                {
                    Sound_call(0x117, 0, 0);
                }
                wp->velocity.v.y = 0x180;
            }
            dx = wp->position.x - ctl->u_34.target.x;
            dz = wp->position.z - ctl->u_34.target.z;
            // timer_4 counts as a signed halfword here
            if ((sint16)ctl->timer_4 == 0 || --*(sint16 *)&ctl->timer_4 == 0)
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0              = 3;
                    fx->kind_2               = 0x83;
                    fx->variant_3            = 0;
                    st09_em13_01_fx_pos[0]   = wp->position;
                    st09_em13_01_fx_fixed[0] = wp->position_fixed;
                    Obj_pos_move(st09_em13_01_fx_pos, st09_em13_01_fx_fixed,
                                 (wp->rotation.y + 0x800) & 0xFFF,
                                 st09_em13_01_fx_ofs_tbl[(ctl->random_2 & 3) * 4],
                                 -((rand() & 0x1F) * 16),
                                 st09_em13_01_fx_ofs_tbl_z[(ctl->random_2 & 3) * 4]);
                    fx->sprite.pos_8[0] = st09_em13_01_fx_pos[0].x;
                    fx->sprite.pos_8[1] = st09_em13_01_fx_pos[0].y;
                    fx->sprite.pos_8[2] = st09_em13_01_fx_pos[0].z;
                }
            }
            if (dx * dx + dz * dz < 0x800)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
    if (wp->step_flag_A6 == 1)
    {
        Sound_call(0x116, 0, 0);
    }
}

// The pouncer, as ST00's st00_pouncer_move.
void st09_pouncer_move(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st09_pouncer_tbl[wp->routine_0](wp);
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
                      ctl->power_8 | 0x4880000, 0x800000, 0);
    }
    ctl->hit_14 = 0;
}

void st09_pouncer_init(STAGE_STCOM15_WORK_348 *wp)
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
    wp->box_78       = st09_pouncer_box;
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

void st09_pouncer_main(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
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
        st09_pouncer_damage(wp);
    }
    st09_pouncer_action_tbl[wp->routine_1](wp);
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
                st09_pouncer_pick_move(wp);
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

void st09_pouncer_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st09_pouncer_wait(STAGE_ACTOR *wp)
{
    STAGE_ACTOR_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            wp->ctl.timer_4 = 60;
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

void st09_pouncer_crawl(STAGE_STCOM15_WORK_348 *wp)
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

void st09_pouncer_chase(STAGE_STCOM15_WORK_348 *wp)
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
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &pl->position, wp->rotation.y, 0x30)) &
                             0xFFF;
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

void st09_pouncer_threaten(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    STCOM_PL_WORK *pl;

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
                if (ctl->timer_4 >= 3)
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
                              pl->rotation.y, 0x800) != 0)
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

void st09_pouncer_tumble(STAGE_STCOM15_WORK_348 *wp)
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

void st09_pouncer_pounce(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    sint32 hit;
    sint16 t;

    ctl = &wp->ctl;
    if (wp->ctl.hit_14 & 0x2000000)
    {
        wp->ctl.power_8 = 0;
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
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 3;
                wp->anim_AC   = 9;
                ctl->timer_4  = -3;
                Obj_pos_set(wp, 0x640, -0x5A0, 0);
                Scr_collision_check(wp);
                Sound_call2(0xBA, &wp->position);
            }
            break;
        case 3:
            t = ++ctl->timer_4;
            if (t < 0)
            {
                wp->position.y -= t * t * 4;
            }
            else
            {
                wp->position.y += t * t * 4;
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

sint32 st09_pouncer_pick_move(ST09_ACTOR *wp)
{
    sint16 sum;
    sint16 i;

    sum = 0;
    for (i = 0; i < 4; i++)
    {
        sum += st09_pouncer_move_rate_tbl[i];
        if ((wp->ctl.random_2 & 0xF) < sum)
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
            wp->spin_66 = 0;
            // fall through
        case 2:
            wp->spin_66 = 0x10;
            break;
        case 3:
            wp->spin_66 = -0x10;
            break;
    }
    return 1;
}

sint32 st09_pouncer_damage(ST09_ACTOR *wp)
{
    ST09_ACTOR_CTL *ctl;
    STCOM_SVECTOR origin = {0}; // not {0, 0, 0, 0}: a separate constant from st09_em04_damage's
    STCOM_SVECTOR *from;
    uint32 damage;
    sint16 turn;
    sint16 id;
    from   = &origin;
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
                if (!(wp->ctl.hit_14 & 0x20000000) &&
                    wp->ctl.timer_A < Em_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA0, &wp->position);
                }
                else
                {
                    Sound_call2(0xA2, &wp->position);
                    if (wp->ctl.target_1C.pad & 1)
                    {
                        turn = Calc_degree2(&wp->position, &wp->ctl.target_1C);
                        if (((wp->rotation.y - turn + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->rotation.y = turn;
                        }
                        else
                        {
                            wp->rotation.y = (turn + 0x800) & 0xFFF;
                        }
                    }
                    else
                    {
                        turn           = Calc_degree2(from, &wp->ctl.target_1C);
                        wp->rotation.y = turn;
                    }
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                    ctl->timer_A              = 0;
                }
            }
            else
            {
                id = 0xA2;
                if (!(wp->ctl.hit_14 & 0x20000000))
                {
                    id = 0xA0;
                    if (wp->ctl.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
                    {
                        id = 0xA2;
                    }
                }
                Sound_call2(id, &wp->position);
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
