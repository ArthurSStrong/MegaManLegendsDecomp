#include "common.h"
#include "st1d.h"

void st1d_em48_move(ST1D_ARM *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_46         = rand();
    wp->rotation.y =
        (Calc_degree2(&Obj_id_work(wp->parent_C)->position, &wp->position) + 0x800) & 0xFFF;
    st1d_em48_tbl[wp->routine_0](wp);
    wp->ctl.hit_18[0].hit = 0;
    wp->ctl.hit_18[1].hit = 0;
    wp->ctl.hit_18[2].hit = 0;
    wp->ctl.hit_18[3].hit = 0;
}

void st1d_em48_init(ST1D_ARM *wp)
{
    ST1D_ARM_OWNER *owner;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x10001000;
    wp->scale.words[1] = 0x1000;
    wp->routine_0      = 1;
    wp->anim_prev_AD   = 0;
    wp->anim_AC        = 0;
    EM_Char_Set2(wp, 0, 0);
    owner          = (ST1D_ARM_OWNER *)Obj_id_work(wp->owner_D);
    wp->matrix_160 = *ST1D_BONE_MATRIX(owner, wp->variant_3);
    // offset first
    EM_World_Pos_Calc_Mtx(wp, (STCOM_MATRIX *)((uint8 *)owner + (wp->variant_3 * 32 + 0x208)));
    wp->scale.v.pad  = 0x4210;
    wp->box_78       = 0;
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Em_param_tbl[wp->kind_2]->life_8 << 6;
    wp->power_73                                     = Em_param_tbl[wp->kind_2]->power_A;
    wp->flags_E |= 2;
}

void st1d_em48_main(ST1D_ARM *wp)
{
    ST1D_ARM_CTL *ctl;
    ST1D_ARM_OWNER *parent;
    ST1D_ARM_OWNER *owner;
    sint16 damage;
    ctl    = &wp->ctl;
    parent = (ST1D_ARM_OWNER *)Obj_id_work(wp->parent_C);
    owner  = (ST1D_ARM_OWNER *)Obj_id_work(wp->owner_D);
    if (wp->routine_1 != 2)
    {
        if (ctl->stagger_42 != 0)
        {
            ctl->stagger_42--;
        }
        if (!(wp->flags_E & 2))
        {
            damage = ctl->hit_18[1].hit;
            if (damage != 0)
            {
                wp->life_prev_B2 = wp->life_6E;
                wp->life_6E -= damage;
                parent->life_prev_B2 = parent->life_6E;
                parent->life_6E -= damage;
                if (wp->variant_3 != 0)
                {
                    parent->timer_F = 2;
                }
                else
                {
                    parent->timer_F = 1;
                }
                if (wp->life_6E < 0)
                {
                    parent         = (ST1D_ARM_OWNER *)Obj_id_work(wp->parent_C);
                    wp->routine_1  = 2;
                    ctl->timer_48  = 0x3C;
                    wp->matrix_160 = *ST1D_BONE_MATRIX(owner, wp->variant_3);
                    if (wp->variant_3 == 0)
                    {
                        parent->arm_D = -1;
                        owner->arm_D  = -1;
                    }
                    else
                    {
                        parent->arm_E = -1;
                        owner->arm_E  = -1;
                    }
                }
                else
                {
                    ctl->stagger_42 += damage;
                    if (ctl->stagger_42 >= Em_param_tbl[wp->kind_2]->limit_9)
                    {
                        ctl->stagger_42 = 0;
                        parent->flags_C |= 0x40;
                        Sound_call2(0xA2, &wp->position);
                    }
                    else
                    {
                        Sound_call2(0xA0, &wp->position);
                    }
                }
                wp->scale.v.pad = 0x7FFF;
            }
            else
            {
                if (ctl->hit_18[0].hit & 0xFFFFFF)
                {
                    Sound_call2(0xA3, &wp->position);
                }
                if (ctl->hit_18[2].hit & 0xFFFFFF)
                {
                    Sound_call2(0xA3, &wp->position);
                }
                if (ctl->hit_18[3].hit & 0xFFFFFF)
                {
                    Sound_call2(0xA3, &wp->position);
                }
            }
        }
        else if (parent->timer_F != 0)
        {
            wp->scale.v.pad = 0x7FFF;
            parent->timer_F--;
        }
        else
        {
            if (ctl->hit_18[1].hit & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
            if (ctl->hit_18[0].hit & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
            if (ctl->hit_18[2].hit & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
            if (ctl->hit_18[3].hit & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
        }
        if (wp->routine_1 != 2)
        {
            if (!(wp->flags_E & 0x40))
            {
                wp->routine_1 = 0;
            }
            else
            {
                wp->routine_1 = 1;
            }
        }
    }
    st1d_em48_action_tbl[wp->routine_1](wp);
    if (wp->routine_1 != 2)
    {
        EM_Char_Move2(wp);
        wp->matrix_160 = *ST1D_BONE_MATRIX(owner, wp->variant_3);
        EM_World_Pos_Calc_Mtx(wp, (STCOM_MATRIX *)((uint8 *)owner + (wp->variant_3 * 32 + 0x208)));
        if (parent->flags_C & 0x80)
        {
            EM_Char_Move2(wp);
            wp->matrix_160 = *ST1D_BONE_MATRIX(owner, wp->variant_3);
            EM_World_Pos_Calc_Mtx(wp,
                                  (STCOM_MATRIX *)((uint8 *)owner + (wp->variant_3 * 32 + 0x208)));
        }
        ctl->pos_10.x = wp->joints_180[0].x;
        ctl->pos_10.y = wp->joints_180[0].y + 0x28;
        ctl->pos_10.z = wp->joints_180[0].z;
        ctl->pos_0.x  = ctl->pos_10.x << 16;
        ctl->pos_0.y  = ctl->pos_10.y << 16;
        ctl->pos_0.z  = ctl->pos_10.z << 16;
        Obj_pos_move(&ctl->pos_10, &ctl->pos_0, wp->rotation.y & 0xFFF, -0x320, 0, 0);
        Set_Atari(&ctl->pos_10, 0xC8, 0, 0x8000, wp->work_id_1, &ctl->hit_18[0],
                  wp->power_73 | 0x04080000, 0, 0x80);
        ctl->pos_10.x = wp->joints_180[7].x;
        ctl->pos_10.y = wp->joints_180[7].y + 0x78;
        ctl->pos_10.z = wp->joints_180[7].z;
        ctl->pos_0.x  = ctl->pos_10.x << 16;
        ctl->pos_0.y  = ctl->pos_10.y << 16;
        ctl->pos_0.z  = ctl->pos_10.z << 16;
        Obj_pos_move(&ctl->pos_10, &ctl->pos_0, wp->rotation.y & 0xFFF, -0xF00, 0, 0x820);
        Set_Atari(&ctl->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &ctl->hit_18[2],
                  wp->power_73 | 0x04080000, 0, 0x80);
        ctl->pos_10.x = wp->joints_180[7].x;
        ctl->pos_10.y = wp->joints_180[7].y + 0x78;
        ctl->pos_10.z = wp->joints_180[7].z;
        ctl->pos_0.x  = ctl->pos_10.x << 16;
        ctl->pos_0.y  = ctl->pos_10.y << 16;
        ctl->pos_0.z  = ctl->pos_10.z << 16;
        Obj_pos_move(&ctl->pos_10, &ctl->pos_0, wp->rotation.y & 0xFFF, -0xF00, 0, -0x820);
        Set_Atari(&ctl->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &ctl->hit_18[3],
                  wp->power_73 | 0x04080000, 0, 0x80);
        ctl->pos_10.x = wp->joints_180[7].x;
        ctl->pos_10.y = wp->joints_180[7].y + 0x78;
        ctl->pos_10.z = wp->joints_180[7].z;
        ctl->pos_0.x  = ctl->pos_10.x << 16;
        ctl->pos_0.y  = ctl->pos_10.y << 16;
        ctl->pos_0.z  = ctl->pos_10.z << 16;
        Obj_pos_move(&ctl->pos_10, &ctl->pos_0, wp->rotation.y & 0xFFF, -0xF00, 0, 0);
        Set_Atari(&ctl->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &ctl->hit_18[1],
                  wp->power_73 | 0x04080000, 0, 0);
    }
    else
    {
        EM_Char_Move2(wp);
        EM_World_Pos_Calc_Mtx(wp, &wp->matrix_160);
    }
}

void st1d_em48_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1d_em48_action_0(ST1D_ARM *wp)
{
    if (!(((ST1D_ARM_OWNER *)Obj_id_work(wp->parent_C))->flags_C & 1))
    {
        ST1D_ARM_ANIM(wp, 1);
    }
    else if (wp->flags_E & 4)
    {
        ST1D_ARM_ANIM(wp, 0);
    }
    else if (wp->flags_E & 8)
    {
        ST1D_ARM_ANIM(wp, 3);
    }
    else if (wp->flags_E & 0x10)
    {
        ST1D_ARM_ANIM(wp, 4);
    }
    else if (wp->flags_E & 0x20)
    {
        ST1D_ARM_ANIM(wp, 5);
    }
}

void st1d_em48_action_1(STAGE_OBJ *wp)
{
    st1d_em48_action_1_tbl[wp->routine_2](wp);
}

void st1d_em48_action_1_0(STAGE_OBJ *wp)
{
    if (!((uint8)wp->u_E.b.byte_E & 4))
    {
        wp->anim_AC      = 5;
        wp->anim_prev_AD = 5;
        EM_Char_Set2(wp, (sint32)wp->anim_AC, 0);
        wp->routine_2++;
        return;
    }
    wp->routine_1 = 0;
}

void st1d_em48_action_1_1(STAGE_OBJ *wp)
{
    if (wp->step_ctl_A7 == -1)
    {
        wp->routine_2 = 0;
        wp->routine_1 = 0;
    }
}

void st1d_em48_action_2(ST1D_VIEW *wp)
{
    ST1D_SPARK2 *spark;
    STCOM_EFFECT *fx;
    uint8 joint;

    spark = (ST1D_SPARK2 *)&wp->reserved1E6[0x308 - 0x1E6];
    if (spark->timer_48 != 0)
    {
        if (!(spark->timer_48 & 3))
        {
            joint = st1d_em48_spark_joint_tbl[spark->value_46 & 7].joint_0;
            // indexed again, not reused
            spark->offset_38 =
                st1d_em48_spark_joint_tbl[(sint8)(spark->value_46 & 7)].offset_2;
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0           = 5;
                fx->kind_2            = 0x80;
                fx->variant_3         = 0x40;
                fx->value_D           = spark->value_46 & 3;
                fx->sprite.position.x = wp->vec_180[joint].x + spark->offset_38.x;
                fx->sprite.position.y = wp->vec_180[joint].y + spark->offset_38.y;
                fx->sprite.position.z = wp->vec_180[joint].z + spark->offset_38.z;
            }
        }
    }
    else
    {
        wp->routine_0 = 2;
    }
    spark->timer_48--;
}

// The shooter (also in ST1A, st1a_shooter_move): patrols, turning back at walls; when it sees
// the player it attacks with one of three patterns (aimed shots, a 24-shot burst, or volleys in
// four turning directions; st1d_shooter_fire), the odds set by variant_3 & 0xF
// (st1d_shooter_pick_attack_tbl). Heavy hits stagger it; it dies exploding joint by joint.
void st1d_shooter_move(ST1D_VIEW *wp)
{
    wp->position_prev           = wp->position;
    wp->position_fixed_prev.x   = wp->position_fixed.x;
    wp->position_fixed_prev.y   = wp->position_fixed.y;
    wp->position_fixed_prev.z   = wp->position_fixed.z;
    wp->position_fixed_prev.pad = wp->position_fixed.pad;
    wp->rotation_prev           = wp->rotation;
    wp->u_15C.h[1]              = 0x4210;
    wp->ext.random_8A           = rand();
    st1d_shooter_tbl[wp->routine_0](wp);
    wp->ext.u_24.w[1] = 0;
}

void st1d_shooter_init(ST1D_VIEW *wp)
{
    ST1D_CTL *ctl;
    STCOM16_STUN *stun;

    ctl            = ST1D_CTL_OF(wp);
    stun           = (STCOM16_STUN *)&wp->timer_1D8;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    wp->value_F = wp->variant_3 & 0xF;
    Model_work_init(wp, &wp->value_F);
    wp->value_158  = 0x02000200;
    wp->u_15C.w[0] = 0x200;
    ctl->hit_8     = 0;
    ctl->value_C   = 0;
    if (!(wp->variant_3 & 0xF0))
    {
        ctl->flags_6C = 0x28;
    }
    else
    {
        ctl->flags_6C = 8;
    }
    ctl->stagger_66 = 0;
    stun->damage_0  = 0;
    wp->u_70.b[3]   = Em_param_tbl[wp->kind_2]->power_A;
    Search_Player_Init(ctl->track_18, 7, -0x60);
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Em_param_tbl[wp->kind_2]->life_8 << 5;
    wp->routine_1    = 0;
    wp->routine_0    = 1;
    wp->u_74.b[0]    = 0;
    wp->u_15C.h[1]   = 0x4210;
    wp->anim_AC      = 0;
    wp->box_78       = st1d_shooter_box;
    wp->u_44.h[0]    = 0x140;
    wp->anim_prev_AD = 0;
    EM_Char_Set(wp, wp->anim_AC, 0);
    ctl->ground_60 = Scr_collision_check(wp);
    ctl->angle_64  = (wp->rotation.y + 0x800) & 0xFFF;
}

void st1d_shooter_main(ST1D_VIEW *wp)
{
    ST1D_CTL *ctl;
    STCOM16_STUN *stun;
    sint32 damage;

    ctl  = ST1D_CTL_OF(wp);
    stun = (STCOM16_STUN *)&wp->timer_1D8;
    if (Search_Player(ctl->track_18, wp) == 0)
    {
        ctl->flags_6C &= ~0x10;
    }
    else
    {
        ctl->flags_6C |= 0x10;
    }
    if (ctl->stagger_66 != 0)
    {
        ctl->stagger_66--;
    }
    damage = ctl->hit_8 & 0xFFFFFF;
    if (damage != 0)
    {
        wp->life_prev_B2 = wp->life_6E;
        wp->life_6E -= damage;
        if (wp->life_6E <= 0)
        {
            ctl->flags_6C &= ~8;
            wp->anim_AC      = 9;
            wp->routine_1    = 5;
            wp->anim_prev_AD = 9;
            EM_Char_Set(wp, wp->anim_AC, 0);
            stun->damage_0 = 0;
            stun->timer_5  = 0;
        }
        else
        {
            ctl->stagger_66 += damage;
            if (!(ctl->flags_6C & 4) && ctl->stagger_66 >= Em_param_tbl[wp->kind_2]->limit_9 * 16)
            {
                ctl->flags_6C |= 4;
                ctl->stagger_66  = 0;
                wp->anim_AC      = 9;
                wp->routine_1    = 4;
                wp->routine_2    = 0;
                wp->anim_prev_AD = 9;
                EM_Char_Set(wp, wp->anim_AC, 0);
                Sound_call2(0xA2, &wp->position);
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
                if (wp->routine_1 != 2 && wp->routine_1 != 4)
                {
                    wp->routine_1 = 3;
                    if (wp->anim_AC == 0)
                    {
                        wp->anim_AC      = 1;
                        wp->anim_prev_AD = 1;
                        EM_Char_Set(wp, wp->anim_AC, 0);
                    }
                }
            }
            wp->u_15C.h[1] = 0x7FFF;
        }
    }
    if ((ctl->flags_6C & 8) && wp->routine_1 != 2 &&
        ((ctl->ground_60 & 0xF00) || wp->routine_1 == 1))
    {
        wp->routine_1 = 1;
    }
    st1d_shooter_action_tbl[wp->routine_1](wp);
    EM_Char_Move(wp);
    if (wp->step_flag_A6 & 0x40)
    {
        Sound_call2(0x1BD, &wp->position);
    }
    ctl->ground_60       = Scr_collision_check(wp);
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    if ((ctl->flags_6C & 8) && wp->routine_1 != 1 && (ctl->ground_60 & 0xF00))
    {
        ctl->angle_64 = (wp->rotation.y + 0x800) & 0xFFF;
        if (wp->rotation.y - wp->rotation_prev.y > 0)
        {
            wp->flags_C = 0;
        }
        else
        {
            wp->flags_C = 1;
        }
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0xA0, 0x200, 0);
    }
    if (ctl->flags_6C & 8)
    {
        ctl->pos_0.x = wp->vec_180[0].x;
        ctl->pos_0.y = wp->vec_180[0].y - 0x2E;
        ctl->pos_0.z = wp->vec_180[0].z;
        Set_Atari(&ctl->pos_0, 0xE0, 0, 0x8000, wp->work_id_1, &ctl->hit_8,
                  wp->u_70.b[3] | 0x04080000, 0, 0);
    }
}

void st1d_shooter_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1d_shooter_patrol(ST1D_VIEW *wp)
{
    ST1D_CTL *ctl;
    STCOM16_STUN *stun;
    uint32 n;

    ctl  = ST1D_CTL_OF(wp);
    stun = (STCOM16_STUN *)&wp->timer_1D8;
    if (ctl->flags_6C & 0x20)
    {
        if (wp->timer_1D8 == 0)
        {
            n = ctl->rand_6A & 0xF;
            if (n < 4)
            {
                wp->routine_2 = 1;
            }
            else if (n < 7)
            {
                wp->routine_2 = 2;
            }
            else if (n < 10)
            {
                wp->routine_2 = 3;
            }
            else
            {
                wp->routine_2 = 0;
                wp->anim_AC   = 0;
                EM_Char_Set(wp, 0, 0);
            }
            stun->damage_0 = 0x78;
        }
        else
        {
            wp->timer_1D8--;
        }
        if (wp->routine_2 != 0)
        {
            if (wp->anim_AC != 1)
            {
                wp->anim_AC = 1;
                EM_Char_Set(wp, 1, 0);
                wp->anim_prev_AD = wp->anim_AC;
            }
            if (wp->routine_2 == 1)
            {
                wp->rotation.y = (wp->rotation.y + 0x20) & 0xFFF;
            }
            else if (wp->routine_2 == 2)
            {
                wp->rotation.y = (wp->rotation.y - 0x20) & 0xFFF;
            }
            Obj_pos_set(wp, wp->u_44.h[0], 0, 0);
        }
    }
    if (ctl->flags_6C & 0x10)
    {
        ctl->flags_6C |= 0x20;
        wp->routine_1  = 2;
        wp->routine_3  = 0;
        stun->damage_0 = 0;
    }
}

void st1d_shooter_turn_back(ST1D_VIEW *wp)
{
    if (wp->rotation.y == wp->ext.value_84)
    {
        wp->routine_1 = 0;
        wp->timer_1D8 = 0;
    }
    else if (wp->flags_C != 0)
    {
        wp->rotation.y = (wp->rotation.y - 0x20) & 0xFFF;
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + 0x20) & 0xFFF;
    }
}

void st1d_shooter_attack(ST1D_VIEW *wp)
{
    ST1D_SHOT *shot;
    shot = (ST1D_SHOT *)&wp->timer_1D8;
    if ((wp->ext.flags_8C & 0x10) || wp->routine_3 != 0)
    {
        if (wp->routine_3 < 2)
        {
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &STAGE_PL.position,
                                                    wp->rotation.y & 0xFFF, 0x20)) &
                             0xFFF;
        }
        if (wp->routine_3 == 0)
        {
            Obj_pos_set(wp, wp->u_44.h[0], 0, 0);
        }
        if (wp->timer_1D8 == 0)
        {
            st1d_shooter_pick_attack_tbl[wp->variant_3 & 0xF](wp);
            if (wp->routine_3 == 1)
            {
                if (wp->step_flag_A6 & 1)
                {
                    wp->value_E = 1;
                }
                if (wp->value_E == 1)
                {
                    if (wp->step_flag_A6 != 4)
                    {
                        if (wp->timer_1DC == 0)
                        {
                            st1d_shooter_fire(wp, 0);
                            wp->timer_1DC = 4 - (wp->variant_3 & 0xF);
                        }
                        else
                        {
                            wp->timer_1DC--;
                        }
                    }
                    else
                    {
                        wp->value_E = 2;
                    }
                }
                else if (wp->step_ctl_A7 == -1)
                {
                    wp->anim_AC      = 1;
                    wp->anim_prev_AD = 1;
                    EM_Char_Set(wp, wp->anim_AC, 0);
                    wp->timer_1D8 = 0x2D;
                    wp->routine_3 = 0;
                }
            }
            if (wp->routine_3 == 2)
            {
                if (wp->value_E == 0)
                {
                    if (wp->step_ctl_A7 == -1)
                    {
                        wp->anim_AC      = 4;
                        wp->anim_prev_AD = 4;
                        EM_Char_Set(wp, wp->anim_AC, 0);
                        wp->value_E   = 1;
                        shot->count_2 = 0x18;
                    }
                }
                else if (wp->value_E == 1)
                {
                    if (shot->count_2 != 0)
                    {
                        if (shot->delay_4 == 0)
                        {
                            st1d_shooter_fire(wp, 1);
                            shot->delay_4 = 3;
                        }
                        else
                        {
                            shot->delay_4--;
                        }
                        shot->count_2--;
                    }
                    else
                    {
                        wp->anim_AC      = 5;
                        wp->anim_prev_AD = 5;
                        EM_Char_Set(wp, wp->anim_AC, 0);
                        wp->value_E = 2;
                    }
                }
                else if (wp->step_ctl_A7 == -1)
                {
                    wp->anim_AC      = 1;
                    wp->anim_prev_AD = 1;
                    EM_Char_Set(wp, wp->anim_AC, 0);
                    shot->timer_0 = 0x2D;
                    wp->routine_3 = 0;
                }
            }
            if (wp->routine_3 == 3)
            {
                if (wp->step_flag_A6 & 8)
                {
                    Sound_call2(0x1BF, &wp->position);
                }
                else if (wp->step_flag_A6 & 0x10)
                {
                    Sound_call2(0x1C0, &wp->position);
                }
                else if (wp->step_flag_A6 & 0x20)
                {
                    Sound_call2(0x1C1, &wp->position);
                }
                if (wp->value_E == 0)
                {
                    if (wp->step_ctl_A7 == -1)
                    {
                        wp->anim_AC      = 7;
                        wp->anim_prev_AD = 7;
                        EM_Char_Set(wp, wp->anim_AC, 0);
                        wp->value_E   = 1;
                        shot->count_2 = ((wp->variant_3 & 0xF) + 4) * 4 + 1;
                        shot->index_6 = 0;
                    }
                }
                else if (wp->value_E == 1)
                {
                    if (shot->count_2 != 0)
                    {
                        if (shot->count_2 != 1)
                        {
                            if (shot->delay_4 == 0)
                            {
                                Sound_call2(0x1C2, &wp->position);
                                st1d_shooter_fire(wp, 2);
                                shot->count_2--;
                                shot->index_6++;
                                st1d_shooter_fire(wp, 2);
                                shot->count_2--;
                                shot->index_6++;
                                st1d_shooter_fire(wp, 2);
                                shot->count_2--;
                                shot->index_6++;
                                st1d_shooter_fire(wp, 2);
                                shot->delay_4 = 0x1E;
                                shot->index_6++;
                                shot->count_2--;
                                if (shot->index_6 >= 0x10)
                                {
                                    shot->index_6 = 0;
                                }
                            }
                            else
                            {
                                shot->delay_4--;
                            }
                        }
                        else if (shot->delay_4 == 0)
                        {
                            shot->count_2--;
                        }
                        else
                        {
                            shot->delay_4--;
                        }
                    }
                    else
                    {
                        wp->anim_AC      = 8;
                        wp->anim_prev_AD = 8;
                        EM_Char_Set(wp, wp->anim_AC, 0);
                        wp->value_E = 2;
                    }
                }
                else if (wp->step_ctl_A7 == -1)
                {
                    wp->anim_AC      = 1;
                    wp->anim_prev_AD = 1;
                    EM_Char_Set(wp, wp->anim_AC, 0);
                    shot->timer_0 = 0x2D;
                    wp->routine_3 = 0;
                }
            }
        }
        else
        {
            wp->timer_1D8--;
        }
    }
    else
    {
        wp->routine_1 = 0;
        wp->routine_2 = 0;
        wp->timer_1D8 = 0;
    }
}

void st1d_shooter_pick_attack_0(ST1D_VIEW *wp)
{
    uint32 n;

    if (wp->routine_3 == 0)
    {
        wp->timer_1DC = 0;
        wp->value_E   = 0;
        n             = wp->ext.random_8A & 7;
        if (n == 0)
        {
            wp->anim_AC      = 2;
            wp->routine_3    = 1;
            wp->anim_prev_AD = 2;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else if (n < 5)
        {
            wp->anim_AC      = 3;
            wp->routine_3    = 2;
            wp->anim_prev_AD = 3;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            wp->anim_AC      = 6;
            wp->routine_3    = 3;
            wp->anim_prev_AD = 6;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
    }
}

void st1d_shooter_pick_attack_1(ST1D_VIEW *wp)
{
    uint32 n;

    if (wp->routine_3 == 0)
    {
        wp->timer_1DC = 0;
        wp->value_E   = 0;
        n             = wp->ext.random_8A;
        if ((n & 0xF) < 5)
        {
            wp->anim_AC      = 2;
            wp->routine_3    = 1;
            wp->anim_prev_AD = 2;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else if ((n & 7) < 0xA)
        {
            wp->anim_AC      = 3;
            wp->routine_3    = 2;
            wp->anim_prev_AD = 3;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            wp->anim_AC      = 6;
            wp->routine_3    = 3;
            wp->anim_prev_AD = 6;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
    }
}

void st1d_shooter_pick_attack_2(ST1D_VIEW *wp)
{
    uint32 n;

    if (wp->routine_3 == 0)
    {
        wp->timer_1DC = 0;
        wp->value_E   = 0;
        n             = wp->ext.random_8A & 7;
        if (n < 4)
        {
            wp->anim_AC      = 2;
            wp->routine_3    = 1;
            wp->anim_prev_AD = 2;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else if (n < 6)
        {
            wp->anim_AC      = 3;
            wp->routine_3    = 2;
            wp->anim_prev_AD = 3;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            wp->anim_AC      = 6;
            wp->routine_3    = 3;
            wp->anim_prev_AD = 6;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
    }
}

void st1d_shooter_face(ST1D_VIEW *wp)
{
    sint32 turn;

    turn           = Muku(&wp->position, &STAGE_PL.position, wp->rotation.y & 0xFFF, 0x20);
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (wp->ext.flags_8C & 0x10)
    {
        wp->routine_1 = 2;
        wp->routine_3 = 0;
        wp->timer_1D8 = 0;
        wp->ext.flags_8C |= 0x20;
    }
    else if ((sint16)turn == 0)
    {
        wp->routine_1 = 0;
        wp->routine_2 = 0;
        wp->timer_1D8 = 0;
    }
}

void st1d_shooter_recover(ST1D_VIEW *wp)
{
    if ((wp->step_ctl_A7 == -1) || (wp->routine_2 == 1))
    {
        wp->routine_2 = 1;
        wp->ext.flags_8C &= 0xFB;
        if (wp->anim_prev_AD != 1)
        {
            wp->anim_AC      = 1;
            wp->anim_prev_AD = 1;
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        wp->routine_1 = 2;
        wp->routine_3 = 0;
        wp->timer_1D8 = 0;
        wp->ext.flags_8C |= 0x20;
    }
}

void st1d_shooter_die(ST1D_VIEW *wp)
{
    STCOM16_STUN *stun;
    STCOM_EFFECT *fx;
    uint8 joint;

    stun = (STCOM16_STUN *)&wp->timer_1D8;
    if (wp->timer_1D8 == 0)
    {
        if (wp->value_1DD == 8)
        {
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0           = 5;
                fx->kind_2            = 0x80;
                fx->variant_3         = 0x40;
                fx->value_D           = 3;
                fx->sprite.position.x = wp->vec_180[0].x;
                fx->sprite.position.y = wp->vec_180[0].y;
                fx->sprite.position.z = wp->vec_180[0].z;
            }
            func_80047148_2(wp, wp->vec_180);
            wp->routine_0 = 2;
        }
        else
        {
            joint = st1d_shooter_die_tbl[wp->value_1DD].joint_0;
            fx    = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0           = 5;
                fx->kind_2            = 0x80;
                fx->variant_3         = 0x40;
                fx->value_D           = st1d_shooter_die_tbl[wp->value_1DD].look_1;
                fx->sprite.position.x = wp->vec_180[joint].x;
                fx->sprite.position.y = wp->vec_180[joint].y;
                fx->sprite.position.z = wp->vec_180[joint].z;
            }
        }
        stun->damage_0 = 4;
        stun->timer_5++;
    }
    else
    {
        wp->timer_1D8--;
    }
}

// Fires a shot (kind 0: aimed with a spread, 1: straight back, 2: one of 16 directions).
void st1d_shooter_fire(ST1D_VIEW *wp, uint8 kind)
{
    ST1D_CTL *ctl;
    ST1D_SHOT *shot;
    STAGE_PL_VIEW *pl;
    ST1D_SHOT_OBJ *obj;
    sint32 dist;
    sint16 spread;
    sint32 c;
    sint32 s;
    sint32 offset;
    spread = 0;
    dist   = SquareRoot0(wp->dist_80);
    ctl    = ST1D_CTL_OF(wp);
    pl     = &STAGE_PL;
    obj    = (ST1D_SHOT_OBJ *)Open_SHL_WORK();
    shot   = (ST1D_SHOT *)&wp->timer_1D8;
    if (obj != NULL)
    {
        obj->flags_0 = 3;
        obj->kind_2  = 1;
        obj->value_4 = 0;
        if (!(kind & 2))
        {
            Sound_call2(0x1BE, &wp->position);
            obj->type_F = 0x10;
        }
        else
        {
            obj->type_F = 9;
        }
        if (kind == 0)
        {
            switch (wp->variant_3 & 0xF)
            {
                case 0:
                    spread = (ctl->rand_6A & 0x3F) - 0x20;
                    break;
                case 1:
                    spread = (ctl->rand_6A & 0x7F) - 0x40;
                    break;
                case 2:
                    spread = (ctl->rand_6A & 0x3FF) - 0x200;
                    break;
            }
            offset = spread + 0x800;
            c      = rcos(wp->rotation.y + offset);
            s      = rsin(wp->rotation.y + offset);
        }
        else if (kind == 1)
        {
            c = rcos(wp->rotation.y + 0x800);
            s = rsin(wp->rotation.y + 0x800);
        }
        else
        {
            c = rcos(wp->rotation.y + st1d_shooter_fire_angle_tbl[shot->index_6]);
            s = rsin(wp->rotation.y + st1d_shooter_fire_angle_tbl[shot->index_6]);
        }
        if (obj->type_F == 0x10)
        {
            obj->position.x       = wp->vec_180[0].x;
            obj->position.y       = wp->vec_180[0].y;
            obj->position.z       = wp->vec_180[0].z;
            obj->position_fixed.x = obj->position.x << 16;
            obj->position_fixed.y = obj->position.y << 16;
            obj->position_fixed.z = obj->position.z << 16;
            Obj_pos_move(&obj->position, &obj->position_fixed, wp->rotation.y & 0xFFF, 0x550, 0, 0);
            pl->view_pos.x = obj->position.x + (s * dist >> 12);
            if (kind == 0)
            {
                pl->view_pos.y = pl->parts_posl_0_y + ((ctl->rand_6A & 0x3F) - 0x20);
            }
            else
            {
                pl->view_pos.y = pl->parts_posl_8_y + 0x30;
            }
            pl->view_pos.z = obj->position.z + (c * dist >> 12);
            Obj_target_vel_set(obj, &pl->view_pos, 0x30);
        }
        else
        {
            obj->position.x       = wp->vec_180[1].x;
            obj->position.y       = wp->vec_180[1].y;
            obj->position.z       = wp->vec_180[1].z;
            obj->position_fixed.x = obj->position.x << 16;
            obj->position_fixed.y = obj->position.y << 16;
            obj->position_fixed.z = obj->position.z << 16;
            Obj_pos_move(&obj->position, &obj->position_fixed, wp->rotation.y & 0xFFF, 0x550, 0, 0);
            pl->view_pos.x = obj->position.x + (s * ((ctl->rand_6A & 0x3FF) + 0x80) >> 12);
            pl->view_pos.y = obj->position.y;
            pl->view_pos.z = obj->position.z + (c * ((ctl->rand_6A & 0x3FF) + 0x80) >> 12);
            Obj_arc_vel_set(obj, pl, 0x14, 0, 0xFF);
        }
    }
}

void st1d_em59_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->scale.v.pad         = 0x4210;
    st1d_em59_tbl[wp->routine_0](wp);
}

void st1d_em59_init(ST1D_VIEW *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *owner;
    sint8 i;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158  = 0x02000200;
    wp->u_15C.w[0] = 0x200;
    wp->u_15C.h[1] = 0x4210;
    wp->box_78     = NULL;
    wp->anim_AC    = 0;
    EM_Char_Set(wp, 0, 0);
    for (i = 0; i < 2; i++)
    {
        child = Open_EM_WORK();
        if (child != NULL)
        {
            if (i == 0)
            {
                wp->value_D = child->work_id_1;
            }
            else
            {
                wp->value_E = child->work_id_1;
            }
            child->flags_0            = 1;
            child->kind_2             = 0x48;
            child->variant_3          = i;
            child->value_4            = 0;
            child->reserved05         = 0;
            child->rotation.y         = wp->rotation.y;
            child->u_C.b.byte_C       = wp->flags_C;
            child->u_C.b.byte_D       = wp->work_id_1;
            child->u_E.b.byte_E       = 0;
            child->u_E.b.byte_F       = 0;
            child->position           = wp->vec_180[i + 1];
            child->position_fixed.v.x = child->position.x << 16;
            child->position_fixed.v.y = child->position.y << 16;
            child->position_fixed.v.z = child->position.z << 16;
        }
    }
    owner               = Obj_id_work(wp->flags_C);
    owner->u_C.b.byte_D = wp->value_D;
    owner->u_E.b.byte_E = wp->value_E;
    wp->routine_0       = 1;
}

void st1d_em59_main(ST1D_VIEW *wp)
{
    STAGE_OBJ *owner;
    STAGE_OBJ *part[2];

    owner = Obj_id_work(wp->flags_C);
    if (owner->life_6E >= 0)
    {
        if (!(owner->u_C.b.byte_C & 1))
        {
            EM_Char_Move(wp);
        }
        if (wp->value_D > 0)
        {
            part[0] = Obj_id_work(wp->value_D);
            if (part[0]->life_6E >= 0)
            {
                part[0]->position = wp->vec_180[1];
            }
        }
        if (wp->value_E > 0)
        {
            part[1] = Obj_id_work(wp->value_E);
            if (part[1]->life_6E >= 0)
            {
                part[1]->position = wp->vec_180[2];
            }
        }
    }
    else
    {
        wp->routine_0 = 2;
    }
}

void st1d_em59_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1d_stcom16_move(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_FADE *fade;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    ctl                     = &wp->ctl;
    wp->stun.rand_2         = rand();
    fade                    = &wp->fade;
    if (wp->variant_3 == 2 && wp->routine_0 != 0)
    {
        wp->flags_0 |= 2;
    }
    st1d_stcom16_move_tbl[wp->routine_0](wp);
    if (wp->variant_3 == 2)
    {
        if (wp->routine_0 != 0)
        {
            if (fade->on_3 != 0 && fade->r_0 == 0)
            {
                Sound_call2(0x190, &wp->position);
                fade->on_3 = 0;
            }
            if (fade->on_3 == 0 && fade->r_0 > 0)
            {
                Sound_call2(0x191, &wp->position);
                fade->on_3 = 1;
            }
            if ((wp->scale.v.pad & 0x8000) && fade->b_2 == 0)
            {
                wp->flags_0 &= ~2;
            }
        }
    }
    if (wp->variant_3 == 2 && (ctl->hit_8 & 0xFFFFFF))
    {
        wp->scale.v.pad = 0x7FFF;
    }
    ctl->hit_8 = 0;
}

#ifdef __wasm32__
void st1d_stcom16_move_main(STCOM16_WORK *wp);
#endif

void st1d_stcom16_move_init(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    Em_work_color_dim(wp);
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->kind_2     = 0x37;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->kind_2              = 0x67;
    wp->scale.words[0]      = 0x1800180;
    wp->scale.words[1]      = 0x180;
    wp->box_78              = st1d_stcom16_box;
    *(uint32 *)&wp->fade    = 0;
    *(uint32 *)wp->value_70 = 0;
    *(uint32 *)&wp->jump_74 = 0;
    wp->ctl.timer_3E        = 0;
    wp->power_73            = Em_param_tbl[wp->kind_2]->power_A;
    wp->ground.power_4      = Em_param_tbl[wp->kind_2]->power_B;
    wp->stun.hits_4         = 0;
    wp->stun.damage_0       = 0;
    wp->stun.timer_5        = 30;
    wp->fade.on_3           = 0;
    wp->ground.flags_6      = 0;
    Search_Player_Init(wp->ctl.track_20, 5, -0x60);
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Em_param_tbl[wp->kind_2]->life_8 << 4;
    ctl                                              = &wp->ctl;
    wp->routine_0                                    = 1;
    if (wp->variant_3 == 0)
    {
        wp->velocity.v.x = 0x80;
        wp->routine_1    = 0;
        wp->routine_2    = 0;
        wp->param_F      = 0;
        wp->anim_AC      = 1;
        wp->ctl.timer_3D = 120;
        wp->ctl.count_3C = 0;
    }
    else
    {
        wp->routine_0    = 3;
        wp->velocity.v.x = 0x2D0;
        wp->anim_AC      = 0;
        wp->ctl.timer_3D = 120;
        wp->ctl.count_3C = 0;
    }
    wp->scale.v.pad = 0x4210;
    wp->accel.y     = 0x60;
    EM_Char_Set(wp, wp->anim_AC, 0);
    ctl->hit_8 = 0;
    st1d_stcom16_move_main(wp);
}

void st1d_stcom16_move_main(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_GROUND *ground;
    STCOM16_STUN *stun;
    STCOM16_FADE *fade;
    STCOM_PL_WORK *pl;
    uint32 damage;
    sint32 dir;
    STCOM_SVECTOR claw;
    STCOM_FIXED_VECTOR ofs;
    ctl    = &wp->ctl;
    ground = &wp->ground;
    stun   = &wp->stun;
    fade   = &wp->fade;
    pl     = &Player_work;
    wp->ground.flags_6 &= ~8;
    if (Search_Player(wp->ctl.track_20, wp))
    {
        wp->ground.flags_6 |= 8;
    }
    if (wp->stun.timer_5 != 0)
    {
        wp->stun.timer_5--;
    }
    if (wp->stun.damage_0 != 0)
    {
        wp->stun.damage_0--;
    }
    damage = wp->ctl.hit_8 & 0xFFFFFF;
    if (damage != 0)
    {
        if (wp->routine_1 == 1)
        {
            wp->stun.hits_4++;
        }
        wp->life_prev_B2 = wp->life_6E;
        wp->life_6E -= damage;
        wp->stun.damage_0 += damage;
        if (wp->life_6E <= 0)
        {
            wp->routine_1 = 7;
            wp->ground.flags_6 &= ~2;
        }
        else
        {
            wp->scale.v.pad = 0x7FFF;
            if ((!(wp->ground.flags_6 & 0x10) &&
                 wp->stun.damage_0 >= Em_param_tbl[wp->kind_2]->limit_9) ||
                (wp->ctl.hit_8 & 0x20000000))
            {
                if (wp->routine_1 != 5)
                {
                    Sound_call2(0xA2, &wp->position);
                    ground->flags_6 = (ground->flags_6 | 0x10) & ~0x20;
                    stun->damage_0  = 0;
                    stun->hits_4    = 0;
                    stun->timer_5   = 30;
                    wp->routine_1   = 6;
                    dir = Calc_hit_side(&wp->position, &ctl->target_10, wp->rotation.y, 0);
                    wp->velocity.v.x = 0x120;
                    wp->velocity.v.y = -0x120;
                    ground->flags_6 &= ~2;
                    wp->rotation.y = (dir + 0x800) & 0xFFF;
                    if (!(dir & 0xFFFF0000))
                    {
                        wp->routine_2 = 0;
                        wp->anim_AC   = 8;
                        EM_Char_Set(wp, 8, 0);
                    }
                    else
                    {
                        wp->routine_2 = 1;
                        wp->anim_AC   = 10;
                        EM_Char_Set(wp, 10, 0);
                    }
                }
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
                if (wp->stun.timer_5 != 0)
                {
                    if (wp->stun.hits_4 == 2 && wp->routine_1 != 5)
                    {
                        wp->routine_1 = 5;
                        wp->routine_2 = 0;
                        wp->anim_AC   = 6;
                        EM_Char_Set(wp, 6, 0);
                        wp->ground.flags_6 |= 0x40;
                    }
                }
                else
                {
                    wp->stun.timer_5 = 30;
                    wp->stun.hits_4  = 0;
                    if (!Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                                  Player_work.rotation.y, 0x400) &&
                        wp->routine_1 != 8)
                    {
                        wp->routine_1 = 6;
                        wp->routine_2 = 4;
                        Muku(&wp->position, &pl->position, wp->rotation.y, wp->ctl.turn_3A);
                        wp->anim_AC = 13;
                        EM_Char_Set(wp, 13, 0);
                    }
                }
            }
        }
    }
    else if (!(wp->routine_1 == 2 || wp->routine_1 == 3 || wp->routine_1 == 4 ||
               wp->routine_1 == 5 || (wp->ground.flags_6 & 0x10) || wp->routine_1 == 8))
    {
        if (wp->ctl.timer_3E != 0)
        {
            wp->ctl.timer_3E--;
        }
        if (wp->ground.flags_6 & 8)
        {
            if (wp->routine_1 != 1)
            {
                if (Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed,
                             Player_work.rotation.y, 0x400))
                {
                    if (wp->dist_80 > 0x120000)
                    {
                        wp->routine_1 = 1;
                        wp->routine_2 = 0;
                    }
                    else if (wp->dist_80 <= 0x44AA1 && wp->ctl.timer_3E == 0)
                    {
                        if (wp->variant_3 != 2)
                        {
                            wp->routine_1 = 3;
                            wp->routine_2 = 0;
                        }
                        else
                        {
                            wp->routine_1 = 3;
                            wp->routine_2 = 5;
                            wp->fade.r_0 = wp->fade.g_1 = wp->fade.b_2 = 0;
                        }
                        ctl->turn_3A = 0x80;
                    }
                    else
                    {
                        wp->routine_1 = 0;
                        wp->routine_2 = 6;
                        if (!(ground->flags_6 & 0x80))
                        {
                            ground->count_7 = 0;
                            ground->flags_6 |= 0x80;
                        }
                        ctl->turn_3A = 0x10;
                        if (wp->variant_3 != 2 && !(ground->flags_6 & 1))
                        {
                            wp->routine_1   = 4;
                            wp->anim_AC     = 5;
                            ground->flags_6 = (ground->flags_6 | 3) & ~0x80;
                            EM_Char_Set(wp, wp->anim_AC, 0);
                        }
                    }
                }
                else
                {
                    wp->routine_1 = 0;
                    wp->routine_2 = 6;
                    if (!(wp->ground.flags_6 & 0x80))
                    {
                        wp->ground.count_7 = 0;
                        wp->ground.flags_6 |= 0x80;
                    }
                    wp->ctl.turn_3A = 0x10;
                    if (wp->dist_80 <= 0x44AA1 && wp->ctl.timer_3E == 0)
                    {
                        if (wp->variant_3 != 2)
                        {
                            wp->routine_1 = 3;
                            wp->routine_2 = 0;
                        }
                        else
                        {
                            wp->routine_1 = 3;
                            wp->routine_2 = 5;
                            wp->fade.r_0 = wp->fade.g_1 = wp->fade.b_2 = 0;
                        }
                        ground->flags_6 &= ~0x80;
                        ctl->turn_3A = 0x80;
                    }
                }
            }
            if (wp->routine_1 == 0 && wp->routine_2 == 6 && wp->anim_AC != 1)
            {
                wp->anim_AC = 1;
                EM_Char_Set(wp, 1, 0);
            }
        }
        else if (wp->routine_1 == 0)
        {
            if (wp->routine_2 == 6)
            {
                wp->velocity.v.x = 0x80;
                wp->routine_2    = 0;
                wp->param_F      = 0;
                wp->ctl.timer_3D = 120;
                wp->ctl.count_3C = 0;
                wp->ground.flags_6 &= ~0x81;
            }
        }
    }
    st1d_stcom16_state_tbl[wp->routine_1](wp);
    if (wp->step_flag_A6 & 4)
    {
        Sound_call2(0x159, &wp->position);
    }
    else if (wp->step_flag_A6 & 8)
    {
        Sound_call2(0x15A, &wp->position);
    }
    if (wp->routine_1 != 5 && wp->routine_1 != 6 && wp->routine_1 != 7)
    {
        st1d_stcom16_ground_check(wp);
    }
    if (wp->variant_3 == 2)
    {
        if ((wp->scale.v.pad & 0x8000) && fade->b_2 == 0)
        {
            wp->flags_0 &= ~2;
        }
        if (!(wp->flags_0 & 2))
        {
            ctl->pos_0 = wp->joints_180[0];
            Set_Atari(&ctl->pos_0, 0x78, 0, 0x8000, wp->work_id_1, &ctl->hit_8,
                      wp->power_73 | 0x4080000, 0x800000, 0x80);
        }
        else
        {
            ctl->pos_0 = wp->joints_180[0];
            Set_Atari(&ctl->pos_0, 0x78, 0, 0x8000, wp->work_id_1, &ctl->hit_8,
                      wp->power_73 | 0x4080000, 0x800000, 0);
        }
    }
    else
    {
        ctl->pos_0 = wp->joints_180[0];
        Set_Atari(&ctl->pos_0, 0x78, 0, 0x8000, wp->work_id_1, &ctl->hit_8,
                  wp->power_73 | 0x4080000,
                  0x800000, 0);
    }
    if (ground->flags_6 & 2)
    {
        claw.y = 0x738;
        claw.x = 0;
        claw.z = -0x30;
        ApplyMatrix(&wp->mats_1E8[2], &claw, &ofs);
        ctl->pos_0.x = wp->joints_180[2].x + ofs.x;
        ctl->pos_0.y = wp->joints_180[2].y + ofs.y;
        ctl->pos_0.z = wp->joints_180[2].z + ofs.z;
        Set_Atari(&ctl->pos_0, 0x3C, 0, 0x8000, wp->work_id_1, ctl->hit_18,
                  ground->power_4 | 0x5080000, 0, 0x80);
        ApplyMatrix(&wp->mats_1E8[4], &claw, &ofs);
        ctl->pos_0.x = wp->joints_180[4].x + ofs.x;
        ctl->pos_0.y = wp->joints_180[4].y + ofs.y;
        ctl->pos_0.z = wp->joints_180[4].z + ofs.z;
        Set_Atari(&ctl->pos_0, 0x3C, 0, 0x8000, wp->work_id_1, ctl->hit_18,
                  ground->power_4 | 0x5080000, 0, 0x80);
    }
    if (wp->variant_3 != 2 && (wp->flags_0 & 2))
    {
        Model_Shadow_Trans(wp, 0xA0, 0x200, 0);
    }
}

void st1d_stcom16_erase(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1d_stcom16_drop_wait(STCOM16_WORK *wp)
{
    STCOM16_FADE *fade;

    fade = &wp->fade;
    if (wp->dist_80 <= 0x120000 || STCOM_STAGE_ROOM == 0x21D)
    {
        wp->routine_0 = 1;
        wp->routine_1 = 5;
        wp->routine_2 = 0;
        wp->anim_AC   = 6;
        EM_Char_Set(wp, 6, 0);
        wp->ground.flags_6 |= 0x40;
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (wp->variant_3 == 2)
    {
        wp->scale.v.pad = -0x8000;
        fade->r_0 = fade->g_1 = fade->b_2 = 0;
    }
}

void st1d_stcom16_patrol(STCOM16_WORK *wp)
{
    st1d_stcom16_patrol_tbl[wp->routine_2](wp);
    if (wp->variant_3 == 2)
    {
        wp->scale.v.pad =
            (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
        wp->fade.r_0 -= 4;
        wp->fade.g_1 -= 4;
        if (wp->fade.r_0 < 0)
        {
            wp->fade.r_0 = 0;
            wp->fade.g_1 = 0;
            wp->scale.v.pad |= 0x8000;
        }
        if (wp->scale.v.pad & 0x8000)
        {
            if (--wp->fade.b_2 < 0)
            {
                wp->fade.b_2 = 0;
            }
        }
    }
}

void st1d_stcom16_walk(STCOM16_WORK *wp)
{
    if (wp->ground.hit_0 & 0xF00)
    {
        wp->ctl.angle_38 = (wp->rotation.y + 0x800) & 0xFFF;
        wp->routine_2    = 5;
        if (wp->rotation.y > wp->ctl.angle_38)
        {
            wp->anim_AC = 14;
        }
        else
        {
            wp->anim_AC = 13;
        }
        EM_Char_Set(wp, wp->anim_AC, 0);
        st1d_stcom16_turn_back(wp);
    }
    else
    {
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
        if (wp->ctl.timer_3D == 0)
        {
            if (wp->step_flag_A6 == 1)
            {
                if (!(wp->stun.rand_2 & 1))
                {
                    if (wp->param_F == 0)
                    {
                        wp->ctl.count_3C++;
                    }
                    if (wp->ctl.count_3C != 1)
                    {
                        wp->ctl.timer_3D = 120;
                        wp->param_F      = 0;
                        return;
                    }
                }
                wp->routine_2       = 3;
                wp->param_D         = -0x80;
                wp->param_E         = 0;
                wp->param_F         = 3;
                wp->ctl.position_30 = wp->position;
                wp->ctl.timer_3D    = 10;
                wp->ctl.count_3C    = 0;
                wp->ctl.angle_38    = wp->rotation.y;
            }
        }
        else
        {
            wp->ctl.timer_3D--;
        }
    }
}

void st1d_stcom16_look_turn(STCOM16_WORK *wp)
{
    if (wp->param_E == 0)
    {
        if (wp->rotation.y == ((wp->ctl.angle_38 - 0x400) & 0xFFF))
        {
            wp->routine_2    = 2;
            wp->ctl.timer_3D = 5;
        }
        else
        {
            wp->rotation.y -= 0x40;
        }
    }
    else if (wp->rotation.y == ((wp->ctl.angle_38 + 0x400) & 0xFFF))
    {
        wp->routine_2    = 2;
        wp->ctl.timer_3D = 5;
    }
    else
    {
        wp->rotation.y += 0x40;
    }
    wp->rotation.y &= 0xFFF;
}

void st1d_stcom16_look_end(ST1D_VIEW *wp)
{
    sint8 temp_v0;

    temp_v0                = (uint8)wp->ext.u_5C.b.value_1 - 1;
    wp->ext.u_5C.b.value_1 = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        wp->u_44.h[0]          = 0x80;
        wp->ext.u_5C.b.value_1 = 0x78;
        wp->routine_2          = 0;
        wp->anim_AC            = 1;
        wp->value_CA &= 0xFE;
        EM_Char_Set(wp, 1, 0);
    }
}

void st1d_stcom16_look(STCOM16_WORK *wp)
{
    wp->routine_2    = 1;
    wp->ctl.timer_3D = 10;
    if (wp->stun.rand_2 & 1)
    {
        wp->param_E = 0;
        wp->anim_AC = 13;
    }
    else
    {
        wp->param_E = 1;
        wp->anim_AC = 14;
    }
    EM_Char_Set(wp, wp->anim_AC, 0);
}

void st1d_stcom16_look_wait(STCOM16_WORK *wp)
{
    if (wp->ctl.timer_3D == 0)
    {
        wp->routine_2 = 1;
    }
    else
    {
        wp->ctl.timer_3D--;
    }
}

void st1d_stcom16_turn_back(STCOM16_WORK *wp)
{
    if (wp->rotation.y == wp->ctl.angle_38)
    {
        wp->velocity.v.x = 0x80;
        wp->routine_2    = 0;
        wp->param_F      = 0;
        wp->ctl.count_3C = 0;
        wp->anim_AC      = 1;
        wp->ground.flags_6 &= ~1;
        EM_Char_Set(wp, 1, 0);
    }
    else if (wp->ctl.angle_38 < wp->rotation.y)
    {
        wp->rotation.y -= 0x80;
    }
    else
    {
        wp->rotation.y += 0x80;
    }
    wp->rotation.y &= 0xFFF;
}

void st1d_stcom16_chase(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->variant_3 == 2 && wp->routine_1 == 0 && wp->routine_2 == 6)
    {
        if (wp->ground.count_7 < 180)
        {
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                    wp->rotation.y, wp->ctl.turn_3A)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            wp->ground.count_7++;
        }
        else
        {
            wp->ground.count_7 = 0;
            wp->routine_1      = 1;
            wp->routine_2      = 0;
            wp->ground.flags_6 &= ~0x80;
        }
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                wp->rotation.y, ctl->turn_3A)) &
                         0xFFF;
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    }
}

void st1d_stcom16_charge(STCOM16_WORK *wp)
{
    st1d_stcom16_charge_tbl[wp->routine_2](wp);
    if (wp->variant_3 == 2)
    {
        if (wp->ctl.timer_3F == 0)
        {
            wp->scale.v.pad = (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) |
                              ((wp->fade.b_2 & 0x1F) << 10);
            wp->fade.b_2++;
            wp->scale.v.pad |= 0x8000;
            if (wp->fade.b_2 >= 16)
            {
                wp->scale.v.pad &= 0x7FFF;
                wp->fade.b_2 = 16;
                if (wp->fade.r_0 != 16)
                {
                    wp->fade.r_0 += 4;
                    wp->fade.g_1 += 4;
                }
            }
        }
        else
        {
            wp->ctl.timer_3F--;
            wp->scale.v.pad = -0x8000;
            wp->fade.r_0 = wp->fade.g_1 = wp->fade.b_2 = 0;
        }
    }
}

void st1d_stcom16_charge_init(STCOM16_WORK *wp)
{
    wp->anim_AC = 0;
    EM_Char_Set(wp, 0, 0);
    wp->ctl.timer_3D = 10;
    wp->stun.timer_6 = 90;
    wp->routine_2    = 1;
    wp->ctl.timer_3F = 1;
}

void st1d_stcom16_charge_aim(STCOM16_WORK *wp)
{
    wp->ctl.timer_3F = 1;
    if (wp->ctl.timer_3D != 0)
    {
        wp->ctl.timer_3D--;
        wp->rotation.y =
            (wp->rotation.y + Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x80)) &
            0xFFF;
    }
    else
    {
        wp->anim_AC = 2;
        EM_Char_Set(wp, 2, 0);
        if (wp->variant_3 == 2)
        {
            wp->ctl.timer_3F = 7;
            wp->fade.r_0     = 0;
            wp->fade.g_1     = 0;
            wp->fade.b_2     = 0;
        }
        wp->velocity.v.x = 0x2D0;
        wp->routine_2    = 2;
        wp->ctl.turn_3A  = 0x10;
    }
}

void st1d_stcom16_charge_run(STCOM16_WORK *wp)
{
    if (!Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &Player_work.position_fixed,
                  Player_work.rotation.y, 0x400) ||
        wp->stun.timer_6 == 0)
    {
        if (wp->variant_3 == 2 && wp->stun.timer_6 == 0)
        {
            wp->routine_1 = 5;
            wp->routine_2 = 0;
            wp->anim_AC   = 6;
            EM_Char_Set(wp, 6, 0);
            wp->ground.flags_6 |= 0x40;
        }
        else
        {
            wp->routine_2      = 3;
            wp->ctl.timer_3D   = 20;
            wp->ground.count_7 = 0;
            wp->ground.flags_6 |= 0x80;
            st1d_stcom16_charge_stop(wp);
        }
    }
    else
    {
        wp->stun.timer_6--;
        if (wp->dist_80 <= 0x2BF1F)
        {
            wp->anim_AC   = 4;
            wp->routine_1 = 2;
            wp->ground.flags_6 |= 2;
            EM_Char_Set(wp, wp->anim_AC, 0);
            wp->ground.power_4 = Em_param_tbl[wp->kind_2]->power_C;
            st1d_stcom16_bite(wp);
        }
        else
        {
            st1d_stcom16_chase(wp);
        }
    }
}

void st1d_stcom16_charge_stop(STCOM16_WORK *wp)
{
    if (wp->ground.hit_0 & 0xF00)
    {
        wp->velocity.v.x = 0x80;
        wp->routine_2    = 5;
        wp->routine_1    = 0;
        wp->ctl.angle_38 = (wp->rotation.y + 0x800) & 0xFFF;
        if (wp->ctl.angle_38 < wp->rotation.y)
        {
            wp->anim_AC = 14;
        }
        else
        {
            wp->anim_AC = 13;
        }
        EM_Char_Set(wp, wp->anim_AC, 0);
        st1d_stcom16_turn_back(wp);
    }
    else if (wp->ctl.timer_3D != 0)
    {
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
        wp->ctl.timer_3D--;
    }
    else if (wp->step_flag_A6 != 1)
    {
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    }
    else
    {
        wp->routine_1    = 0;
        wp->velocity.v.x = 0x80;
    }
}

void st1d_stcom16_charge_wait(ST1D_VIEW *wp)
{
    sint8 temp_v0;

    temp_v0 = wp->ext.u_5C.b.value_1;
    if (temp_v0 != 0)
    {
        wp->ext.u_5C.b.value_1 = temp_v0 - 1;
        return;
    }
    wp->routine_1 = 0;
    wp->u_44.h[0] = 0x80;
}

void st1d_stcom16_bite(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_GROUND *ground;

    ctl    = &wp->ctl;
    ground = &wp->ground;
    if (wp->step_flag_A6 == 0)
    {
        wp->ctl.turn_3A = 0x20;
        st1d_stcom16_chase(wp);
    }
    if (wp->variant_3 == 2)
    {
        wp->scale.v.pad =
            (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
        wp->fade.b_2++;
        wp->scale.v.pad |= 0x8000;
        if (wp->fade.b_2 >= 16)
        {
            wp->scale.v.pad &= 0x7FFF;
            wp->fade.b_2 = 16;
            if (wp->fade.r_0 != 16)
            {
                wp->fade.r_0 += 4;
                wp->fade.g_1 += 4;
            }
        }
    }
    if (wp->step_ctl_A7 == -1)
    {
        if (wp->variant_3 != 2)
        {
            ground->flags_6 &= ~2;
            wp->velocity.v.x = 0x80;
            wp->routine_1    = 0;
            ctl->turn_3A     = 0x10;
            ctl->timer_3E    = 60;
            ground->count_7  = 0;
            ground->flags_6 |= 0x80;
        }
        else
        {
            wp->routine_1 = 8;
            wp->routine_2 = 0;
        }
    }
}

void st1d_stcom16_claw(STAGE_OBJ *wp)
{
    st1d_stcom16_claw_tbl[wp->routine_2](wp);
}

void st1d_stcom16_claw_aim(STCOM16_WORK *wp)
{
    sint16 turn;

    turn           = Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn_3A);
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (turn == 0)
    {
        wp->anim_AC = 3;
        wp->ground.flags_6 |= 2;
        EM_Char_Set(wp, wp->anim_AC, 0);
        wp->ground.power_4 = Em_param_tbl[wp->kind_2]->power_B;
        wp->routine_2      = 1;
    }
}

void st1d_stcom16_claw_wait(STCOM16_WORK *wp)
{
    if (wp->step_flag_A6 == 2)
    {
        wp->routine_2 = 2;
    }
}

void st1d_stcom16_claw_out(STCOM16_WORK *wp)
{
    wp->ctl.claw_ofs_4D += 8;
    if (wp->step_flag_A6 == 1)
    {
        wp->routine_2 = 3;
    }
}

void st1d_stcom16_claw_back(STCOM16_WORK *wp)
{
    wp->ctl.claw_ofs_4D -= 8;
    if (wp->ctl.claw_ofs_4D <= 32)
    {
        wp->routine_2 = 4;
        wp->ground.flags_6 &= ~2;
    }
}

void st1d_stcom16_claw_end(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_GROUND *ground;

    ctl    = &wp->ctl;
    ground = &wp->ground;
    if (wp->step_ctl_A7 == -1)
    {
        wp->ctl.timer_3E = 60;
        if (wp->variant_3 != 2)
        {
            wp->routine_1 = 0;
            wp->routine_2 = 6;
        }
        else
        {
            wp->routine_1 = 8;
            wp->routine_2 = 0;
        }
        if (ground->flags_6 & 0x80)
        {
            ground->count_7 = 0;
            ground->flags_6 |= 0x80;
        }
        ctl->turn_3A = 0x10;
        wp->anim_AC  = 1;
        EM_Char_Set(wp, 1, 0);
    }
}

void st1d_stcom16_claw_appear(STCOM16_WORK *wp)
{
    wp->anim_AC = 5;
    EM_Char_Set(wp, 5, 0);
    wp->routine_2 = 6;
    wp->scale.v.pad =
        (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
    wp->fade.b_2++;
    wp->scale.v.pad |= 0x8000;
    if (wp->fade.b_2 >= 16)
    {
        wp->scale.v.pad &= 0x7FFF;
        wp->fade.b_2 = 16;
        if (wp->fade.r_0 != 16)
        {
            wp->fade.r_0 += 4;
            wp->fade.g_1 += 4;
        }
    }
}

void st1d_stcom16_claw_appear_wait(STCOM16_WORK *wp)
{
    wp->rotation.y = (wp->rotation.y +
                      Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn_3A)) &
                     0xFFF;
    if (wp->step_ctl_A7 == -1)
    {
        wp->routine_2 = 0;
    }
    wp->scale.v.pad =
        (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
    wp->fade.b_2++;
    wp->scale.v.pad |= 0x8000;
    if (wp->fade.b_2 >= 16)
    {
        wp->scale.v.pad &= 0x7FFF;
        wp->fade.b_2 = 16;
        if (wp->fade.r_0 != 16)
        {
            wp->fade.r_0 += 4;
            wp->fade.g_1 += 4;
        }
    }
}

void st1d_stcom16_notice(STCOM16_WORK *wp)
{
    wp->rotation.y = (wp->rotation.y +
                      Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn_3A)) &
                     0xFFF;
    if (wp->step_ctl_A7 == -1)
    {
        wp->routine_1 = 1;
        wp->routine_2 = 0;
    }
    if (wp->variant_3 == 2)
    {
        wp->scale.v.pad =
            (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
        wp->fade.r_0 -= 4;
        wp->fade.g_1 -= 4;
        if (wp->fade.r_0 < 0)
        {
            wp->fade.r_0 = 0;
            wp->fade.g_1 = 0;
            wp->scale.v.pad |= 0x8000;
        }
        if (wp->scale.v.pad & 0x8000)
        {
            if (--wp->fade.b_2 < 0)
            {
                wp->fade.b_2 = 0;
            }
        }
    }
}

void st1d_stcom16_jump(STCOM16_WORK *wp)
{
    STCOM16_GROUND *ground;
    sint32 y;

    ground = &wp->ground;
    st1d_stcom16_jump_tbl[wp->routine_2](wp);
    if (wp->variant_3 == 2)
    {
        if (wp->fade.b_2 == 0)
        {
            wp->scale.v.pad = -0x8000;
            wp->fade.r_0 = wp->fade.g_1 = wp->fade.b_2 = 0;
        }
        else
        {
            wp->scale.v.pad = (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) |
                              ((wp->fade.b_2 & 0x1F) << 10);
            wp->fade.r_0 -= 4;
            wp->fade.g_1 -= 4;
            if (wp->fade.r_0 < 0)
            {
                wp->fade.r_0 = 0;
                wp->fade.g_1 = 0;
                wp->scale.v.pad |= 0x8000;
            }
            if (wp->scale.v.pad & 0x8000)
            {
                if (--wp->fade.b_2 < 0)
                {
                    wp->fade.b_2 = 0;
                }
            }
        }
    }
    EM_Char_Move(wp);
    ground->hit_0 = Scr_collision_check(wp);
    y             = Scr_height_check(wp);
    if (!(ground->flags_6 & 0x40))
    {
        if (y - wp->position_prev.y >= 16)
        {
            if (wp->routine_1 != 5)
            {
                wp->routine_1 = 5;
                wp->routine_2 = 0;
                wp->anim_AC   = 6;
                EM_Char_Set(wp, 6, 0);
            }
        }
        else
        {
            if (wp->routine_1 == 5)
            {
                if (wp->routine_2 != 2)
                {
                    wp->routine_2 = 2;
                    wp->anim_AC   = 7;
                    EM_Char_Set(wp, 7, 0);
                    wp->jump_74 = 0;
                }
            }
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
        }
    }
}

void st1d_stcom16_jump_start(ST1D_VIEW *wp)
{
    if (wp->step_flag_A6 == 1)
    {
        wp->u_44.h[1] = -0x300;
        wp->routine_2 = 1;
        wp->u_74.b[0] = 1;
        Sound_call2(0x15F, &wp->position);
    }
}

void st1d_stcom16_jump_air(STCOM16_WORK *wp)
{
    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
    wp->velocity.v.y += wp->accel.y;
    if (wp->velocity.v.y >= 0)
    {
        if (wp->stun.hits_4 == 2)
        {
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x10)) &
                             0xFFF;
        }
        wp->ground.flags_6 &= ~0x40;
    }
}

void st1d_stcom16_jump_land(ST1D_VIEW *wp)
{
    if (wp->step_ctl_A7 == -1)
    {
        wp->anim_AC = 1;
        EM_Char_Set(wp, 1, 0);
        wp->u_44.h[0]          = 0x80;
        wp->routine_1          = 0;
        wp->routine_2          = 0;
        wp->value_F            = 0;
        wp->ext.u_5C.b.value_1 = 0x78;
        wp->ext.u_5C.b.value_0 = 0;
        wp->value_CA &= 0xFC;
    }
}

void st1d_stcom16_knock_back(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_GROUND *ground;
    sint32 y;

    ctl    = &wp->ctl;
    ground = &wp->ground;
    if (wp->variant_3 == 2)
    {
        wp->scale.v.pad =
            (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
        wp->fade.b_2++;
        wp->scale.v.pad |= 0x8000;
        if (wp->fade.b_2 >= 16)
        {
            wp->scale.v.pad &= 0x7FFF;
            wp->fade.b_2 = 16;
            if (wp->fade.r_0 != 16)
            {
                wp->fade.r_0 += 4;
                wp->fade.g_1 += 4;
            }
        }
    }
    switch (wp->routine_2)
    {
        case 0:
            Obj_pos_move(&wp->position, &wp->position_fixed, (wp->rotation.y + 0x800) & 0xFFF,
                         wp->velocity.v.x, wp->velocity.v.y, 0);
            wp->velocity.v.y += wp->accel.y;
            break;
        case 1:
            Obj_pos_move(&wp->position, &wp->position_fixed, wp->rotation.y & 0xFFF,
                         wp->velocity.v.x, wp->velocity.v.y, 0);
            wp->velocity.v.y += wp->accel.y;
            break;
        case 2:
            if (wp->step_ctl_A7 == -1)
            {
                wp->anim_AC = 12;
                EM_Char_Set(wp, 12, 0);
                wp->routine_2 = 3;
            }
            break;
        case 3:
        case 4:
            if (wp->step_ctl_A7 == -1)
            {
                if (wp->variant_3 == 2 && (ground->flags_6 & 0x10))
                {
                    wp->routine_1 = 8;
                    wp->routine_2 = 0;
                }
                else
                {
                    wp->anim_AC = 1;
                    EM_Char_Set(wp, 1, 0);
                    wp->routine_1 = 0;
                    wp->routine_2 = 0;
                }
                wp->velocity.v.x    = 0x80;
                wp->param_F         = 0;
                ctl->timer_3D       = 120;
                ctl->count_3C       = 0;
                ground->flags_6     = 0;
                wp->ctl.claw_ofs_4D = 32;
            }
            if (wp->routine_2 == 4)
            {
                wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                        wp->rotation.y, 0x80)) &
                                 0xFFF;
            }
            break;
    }
    EM_Char_Move(wp);
    ground->hit_0 = Scr_collision_check(wp);
    y             = Scr_height_check(wp);
    if ((ground->flags_6 & 0x10) && !(ground->flags_6 & 0x20) && y == wp->position.y)
    {
        if (wp->routine_2 == 0)
        {
            wp->anim_AC = 9;
            EM_Char_Set(wp, 9, 0);
        }
        else
        {
            wp->anim_AC = 11;
            EM_Char_Set(wp, 11, 0);
        }
        wp->routine_2 = 2;
        ground->flags_6 |= 0x20;
    }
}

void st1d_stcom16_die(STCOM16_WORK *wp)
{
    STCOM_EFFECT *effect;

    effect = Open_EFFECT_WORK();
    if (effect != NULL)
    {
        effect->flags_0         = 5;
        effect->kind_2          = 0x80;
        effect->variant_3       = 0x40;
        effect->sprite.position = wp->joints_180[0];
#ifdef __wasm32__
        Obj_item_drop(wp, &wp->joints_180[0]);
#else
        Obj_item_drop(wp, &wp->joints_180[0], effect);
#endif
    }
    wp->routine_0 = 2;
    wp->flags_0 &= ~2;
}

void st1d_stcom16_vanish(STCOM16_WORK *wp)
{
    st1d_stcom16_vanish_tbl[wp->routine_2](wp);
    if (wp->ctl.timer_3F == 0)
    {
        wp->scale.v.pad =
            (wp->fade.r_0 & 0x1F) | ((wp->fade.g_1 & 0x1F) << 5) | ((wp->fade.b_2 & 0x1F) << 10);
        wp->fade.r_0 -= 4;
        wp->fade.g_1 -= 4;
        if (wp->fade.r_0 < 0)
        {
            wp->fade.r_0 = 0;
            wp->fade.g_1 = 0;
            wp->scale.v.pad |= 0x8000;
        }
        if (wp->scale.v.pad & 0x8000)
        {
            if (--wp->fade.b_2 < 0)
            {
                wp->fade.b_2 = 0;
            }
        }
    }
    else
    {
        wp->ctl.timer_3F--;
        wp->scale.v.pad = 0x4210;
    }
}

void st1d_stcom16_vanish_init(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;
    STCOM16_FADE *fade;

    ctl  = &wp->ctl;
    fade = &wp->fade;
    if (wp->stun.rand_2 & 1)
    {
        wp->anim_AC = 13;
        EM_Char_Set(wp, 13, 0);
        wp->param_E      = 0;
        wp->ctl.angle_38 = wp->rotation.y;
    }
    else
    {
        wp->anim_AC = 14;
        EM_Char_Set(wp, 14, 0);
        wp->param_E      = 1;
        wp->ctl.angle_38 = wp->rotation.y;
    }
    wp->routine_2 = 1;
    ctl->timer_3F = 1;
    fade->r_0     = 16;
    fade->g_1     = 16;
    fade->b_2     = 16;
}

void st1d_stcom16_vanish_turn(STCOM16_WORK *wp)
{
    st1d_stcom16_look_turn(wp);
    wp->ctl.timer_3F = 1;
    wp->fade.r_0     = 16;
    wp->fade.g_1     = 16;
    wp->fade.b_2     = 16;
}

void st1d_stcom16_vanish_run_start(ST1D_VIEW *wp)
{
    wp->anim_AC = 2;
    EM_Char_Set(wp, 2, 0);
    wp->routine_2          = 3;
    wp->u_44.h[0]          = 0x2D0;
    wp->ext.u_58.h[1]      = 0x10;
    wp->ext.u_5C.b.value_3 = 0xF;
    wp->u_64.b[0]          = 0x10;
    wp->u_64.b[1]          = 0x10;
    wp->u_64.b[2]          = 0x10;
}

void st1d_stcom16_vanish_run(STCOM16_WORK *wp)
{
    STCOM16_CTL *ctl;

    ctl = &wp->ctl;
    if ((wp->ground.hit_0 & 0xF00) || wp->dist_80 > 0x480000)
    {
        wp->ctl.angle_38 = (wp->rotation.y + 0x800) & 0xFFF;
        if (wp->ctl.angle_38 < wp->rotation.y)
        {
            wp->anim_AC = 14;
        }
        else
        {
            wp->anim_AC = 13;
        }
        EM_Char_Set(wp, wp->anim_AC, 0);
        wp->routine_2 = 4;
        ctl->angle_38 = (wp->rotation.y + 0x800) & 0xFFF;
    }
    else
    {
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    }
}

void st1d_stcom16_vanish_turn_back(STCOM16_WORK *wp)
{
    if (wp->rotation.y == wp->ctl.angle_38)
    {
        wp->velocity.v.x = 0x80;
        wp->routine_1    = 0;
        wp->routine_2    = 0;
        wp->param_F      = 0;
        wp->ctl.count_3C = 0;
        wp->anim_AC      = 1;
        wp->ground.flags_6 &= ~1;
        EM_Char_Set(wp, 1, 0);
    }
    else if (wp->ctl.angle_38 < wp->rotation.y)
    {
        wp->rotation.y -= 0x80;
    }
    else
    {
        wp->rotation.y += 0x80;
    }
    wp->rotation.y &= 0xFFF;
}

void st1d_stcom16_ground_check(STCOM16_WORK *wp)
{
    sint32 y;

    EM_Char_Move(wp);
    wp->ground.hit_0 = Scr_collision_check(wp);
    y                = Scr_height_check(wp);
    if (y - wp->position_prev.y >= 16)
    {
        wp->routine_1 = 5;
        wp->routine_2 = 0;
        wp->anim_AC   = 6;
        EM_Char_Set(wp, 6, 0);
    }
    else
    {
        wp->position.y       = y;
        wp->position_fixed.y = y << 16;
    }
}
