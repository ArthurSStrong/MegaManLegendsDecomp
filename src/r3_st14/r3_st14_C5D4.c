#include "common.h"
#include "st14.h"

void st14_em4b_move(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_6        = rand();
    st14_em4b_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else if (wp->ctl.flags_4 & 0x10)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->anim_prev_AD, wp->frame_A4);
    }
    if (ctl->flags_4 & 8)
    {
        st14_em4b_atari_set(wp);
    }
}

void st14_em4b_init(ST14_ACTOR *wp)
{
    wp->u_E.b.byte_F = 1;
    wp->rotation.x   = 0;
    wp->rotation.z   = 0;
    wp->value_64     = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]      = 0x2000200;
    wp->scale.words[1]      = 0x200;
    wp->ctl.flags_4         = 0x5A;
    *(sint32 *)&wp->ctl.u_8 = 0; // a cast store: the union field lets the table load move above it
    *(sint32 *)&wp->ctl.u_C = 0;
    Search_Player_Init(wp->ctl.u_28.track, Em_param_tbl[wp->kind_2]->track_F, -0x60);
    wp->ctl.hit_18       = 0;
    wp->ctl.value_1C     = 0;
    wp->ctl.u_28.w[1]    = 0;
    wp->ctl.chase_num_3E = 0;
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Em_param_tbl[wp->kind_2]->life_8 * 16;
    wp->box_78                = st14_em4b_box;
    wp->routine_0             = 1;
    wp->routine_1             = 1;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 1, 0);
    wp->scale.v.pad    = 0x4210;
    wp->velocity.v.x   = 0x180;
    wp->velocity.v.z   = 0;
    wp->velocity.v.y   = 0;
    wp->accel.words[0] = 0;
    wp->accel.words[1] = 0;
}

void st14_em4b_main(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    sint32 side;

    ctl = &wp->ctl;
    if (Search_Player(wp->ctl.u_28.track, wp))
    {
        wp->ctl.flags_4 |= 0x20;
    }
    else
    {
        wp->ctl.flags_4 &= ~0x20;
    }
    if (ctl->flags_4 & 2)
    {
        st14_em4b_damage(wp);
    }
    st14_em4b_action_tbl[wp->routine_1](wp);
    side = 0;
    if (wp->position_prev.x < -0x500 && wp->position.x >= -0x500)
    {
        side = 1;
    }
    if (wp->position_prev.x > -0x300 && wp->position.x <= -0x300)
    {
        side = 2;
    }
    if (wp->position_prev.x > 0x100 && wp->position.x <= 0x100)
    {
        side = 3;
    }
    if (wp->position_prev.x < -0x100 && wp->position.x >= -0x100)
    {
        side = 4;
    }
    if (side != 0)
    {
        st14_w48_17_open(wp, side - 1);
    }
    if (ctl->flags_4 & 1)
    {
        st14_em4b_pick_move(wp);
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_4 &= ~1;
    }
    if (ctl->u_C.h.timer_E != 0)
    {
        ctl->u_C.h.timer_E--;
    }
    ctl->hit_18 = 0;
}

void st14_em4b_die(ST14_ACTOR *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            wp->velocity.v.x = 0;
            wp->velocity.v.y = 0;
            wp->velocity.v.z = 0;
            wp->anim_AC      = 4;
            wp->routine_3++;
            break;
        case 1:
            wp->velocity.v.y += 0x40;
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            if (wp->position.y >= -1)
            {
                st14_em4b_explosion_open(&wp->joint_180[0]);
                st14_em4b_explosion_open(&wp->joint_180[1]);
                st14_em4b_explosion_open(&wp->joint_180[7]);
                st14_em4b_explosion_open(&wp->joint_180[8]);
                func_80047148_2(wp, &wp->joint_180[0]);
                Close_EM_WORK(wp);
            }
            break;
    }
}

void st14_em4b_state_3(STAGE_OBJ *wp)
{
    wp->anim_AC = 0;
}

void st14_em4b_action_0(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    sint32 dir;

    ctl = &wp->ctl;
    dir = st14_em4b_face_player(wp, 2, 8);
    switch (wp->routine_3)
    {
        case 0:
            wp->ctl.u_8.h[0] = 0x1E;
            wp->anim_AC      = 0;
            wp->routine_3    = 1;
            break;
        case 1:
            if (--wp->ctl.u_8.h[0] == 0)
            {
                wp->routine_3 = 2;
            }
            break;
        case 2:
            if (wp->ctl.flags_4 & 0x20)
            {
                wp->ctl.flags_4 |= 0x80;
                if (dir & 2)
                {
                    wp->ctl.flags_4 |= 0x100;
                }
            }
            ctl->flags_4 |= 1;
            break;
    }
}

void st14_em4b_action_1(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    sint32 r;

    ctl = &wp->ctl;
    switch (wp->routine_3)
    {
        case 0:
            wp->routine_3 = 1;
            ctl->u_8.h[0] = ctl->random_6 % 60 + 30;
            break;
        case 1:
            if (--ctl->u_8.h[0] == 0)
            {
                r                = ctl->random_6 & 0xF;
                wp->velocity.v.x = 0x180;
                if (r < 7)
                {
                    ctl->turn_3C  = 0;
                    wp->routine_3 = 0;
                }
                else if (r < 0xB)
                {
                    ctl->turn_3C  = 0x20;
                    wp->routine_3 = 0;
                }
                else if (r < 0xF)
                {
                    ctl->turn_3C  = -0x20;
                    wp->routine_3 = 0;
                }
                else
                {
                    ctl->turn_3C     = 0;
                    wp->velocity.v.x = 0;
                    wp->routine_3    = 2;
                }
            }
            break;
        case 2:
            wp->routine_3 = 3;
            wp->anim_AC   = 2;
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_3 = 4;
            }
            break;
        case 4:
            wp->routine_3    = 1;
            wp->velocity.v.x = 0x180;
            wp->anim_AC      = 1;
            wp->rotation.y -= 0x800;
            ctl->u_8.h[0] = 2;
            break;
    }
    wp->rotation.y = (wp->rotation.y + ctl->turn_3C) & 0xFFF;
    Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    if (st14_em4b_edge_check(wp) != 0)
    {
        wp->position         = wp->position_prev;
        wp->position_fixed.v = wp->position_fixed_prev;
        ctl->turn_3C         = 0;
        wp->velocity.v.x     = 0;
        wp->routine_3        = 2;
    }
    wp->position.y         = -0x200;
    wp->position_fixed.v.y = -0x2000000;
    if (ctl->flags_4 & 0x20)
    {
        ctl->flags_4 |= 1;
    }
}

void st14_em4b_action_2(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    sint32 angle;
    uint32 rot;
    uint32 turn;
    uint32 rot5;

    ctl = &wp->ctl;
    switch (wp->routine_3)
    {
        case 0:
            wp->anim_AC = 1;
            if (wp->position.x < -0x200)
            {
                if (wp->position.x < -0x800)
                {
                    wp->routine_3 = 5;
                    angle         = 0xC00;
                }
                else
                {
                    angle         = 0x400;
                    wp->routine_3 = 1;
                }
            }
            else if (wp->position.x > 0x400)
            {
                wp->routine_3 = 5;
                angle         = 0x400;
            }
            else
            {
                angle         = 0xC00;
                wp->routine_3 = 1;
            }
            ctl->rot_to_3A   = angle;
            ctl->rot_from_38 = wp->rotation.y;
            ctl->u_8.h[0]    = ctl->u_8.h[1] = 30;
            if (ctl->rot_to_3A - ctl->rot_from_38 >= 0x800)
            {
                ctl->rot_from_38 += 0x1000;
            }
            else if (ctl->rot_from_38 - ctl->rot_to_3A >= 0x800)
            {
                ctl->rot_to_3A += 0x1000;
            }
            break;
        case 1:
            ctl->u_8.h[0]--;
            wp->rotation.y =
                (ctl->u_8.h[0] * ctl->rot_from_38 +
                 (ctl->u_8.h[1] - ctl->u_8.h[0]) * ctl->rot_to_3A) /
                ctl->u_8.h[1];
            if (ctl->u_8.h[0] == 0)
            {
                rot              = (uint16)ctl->rot_to_3A;
                wp->velocity.v.x = 0x200;
                wp->routine_3    = 2;
                wp->rotation.y   = rot & 0xFFF;
            }
            break;
        case 2:
            func_8002FEA4_int(wp, wp->velocity.v.x, 0, 0);
            if (wp->position.x < -0x200)
            {
                if (wp->position.x < -0xA00)
                {
                    wp->anim_AC   = 2;
                    wp->routine_3 = 3;
                }
            }
            else if (wp->position.x > 0x600)
            {
                wp->anim_AC   = 2;
                wp->routine_3 = 3;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_3 = 4;
            }
            break;
        case 4:
            wp->anim_AC    = 1;
            turn           = (uint16)wp->rotation.y + 0x800;
            wp->routine_3  = 6;
            wp->rotation.y = turn & 0xFFF;
            break;
        case 5:
            ctl->u_8.h[0]--;
            wp->rotation.y =
                (ctl->u_8.h[0] * ctl->rot_from_38 +
                 (ctl->u_8.h[1] - ctl->u_8.h[0]) * ctl->rot_to_3A) /
                ctl->u_8.h[1];
            if (ctl->u_8.h[0] == 0)
            {
                rot5             = (uint16)ctl->rot_to_3A;
                wp->velocity.v.x = 0x200;
                wp->routine_3    = 6;
                wp->rotation.y   = rot5 & 0xFFF;
            }
            break;
        case 6:
            func_8002FEA4_int(wp, wp->velocity.v.x, 0, 0);
            if (wp->position.x < -0x200)
            {
                if (wp->position.x > -0x800)
                {
                    wp->anim_AC   = 8;
                    wp->routine_3 = 7;
                }
            }
            else if (wp->position.x < 0x400)
            {
                wp->anim_AC   = 8;
                wp->routine_3 = 7;
            }
            break;
        case 7:
            func_8002FEA4_int(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                wp->anim_AC   = 9;
                wp->routine_3 = 8;
            }
            break;
        case 8:
            func_8002FEA4_int(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                wp->anim_AC      = 0xA;
                wp->routine_3    = 9;
                wp->velocity.v.y = 0;
            }
            break;
        case 9:
            wp->velocity.v.y += 0x40;
            func_8002FEA4_int(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
            if (wp->position.y >= -1)
            {
                wp->position.x         = -0x200;
                wp->position.y         = -1;
                wp->anim_AC            = 0xB;
                wp->routine_3          = 0xA;
                wp->velocity.v.y       = 0;
                wp->velocity.words[1]  = 0;
                wp->position_fixed.v.x = wp->position.x << 16;
                wp->position_fixed.v.y = wp->position.y << 16;
            }
            break;
        case 10:
            wp->velocity.v.x -= 0x20;
            func_8002FEA4_int(wp, wp->velocity.v.x, 0, 0);
            if (wp->velocity.v.x == 0)
            {
                wp->anim_AC = 0;
                ctl->flags_4 |= 1;
            }
            break;
    }
}

void st14_em4b_action_3(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_3)
    {
        case 0:
            wp->anim_AC   = 0xC;
            wp->routine_3 = 1;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->velocity.v.x = 0x200;
                wp->velocity.v.y = -0x400;
                ctl->u_8.h[0]    = 0x10;
                wp->anim_AC      = 0xD;
                wp->routine_3    = 2;
                Sound_call2(0x194, &wp->position);
            }
            break;
        case 2:
            ctl->u_8.h[0]--;
            Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
            wp->velocity.v.y += 0x40;
            if (ctl->u_8.h[0] == 0)
            {
                wp->anim_AC   = 0xE;
                wp->routine_3 = 3;
            }
            break;
        case 3:
            wp->velocity.v.y = 0;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                wp->velocity.v.x = 0x180;
                wp->anim_AC      = 0xF;
                wp->velocity.v.y = 0;
                wp->routine_3    = 4;
            }
            break;
        case 4:
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                Search_Player_Reset(ctl->u_28.track);
                wp->anim_AC = 1;
                ctl->flags_4 |= 1;
            }
            break;
    }
}

void st14_em4b_action_4(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    STCOM_PL_WORK *pl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_3)
    {
        case 0:
            wp->ctl.vec_48      = wp->position;
            wp->ctl.vec_40      = wp->ctl.vec_48;
            wp->ctl.rot_from_38 = wp->rotation.y;
            if ((wp->ctl.flags_4 & 0x80) && wp->ctl.chase_num_3E < 3)
            {
                wp->ctl.rot_to_3A = Calc_degree2(&wp->ctl.vec_48, &pl->position);
            }
            else
            {
                ctl->rot_to_3A = (ctl->random_6 & 1) ? 0x400 : 0xC00;
                ctl->vec_48.x  = -0x200;
            }
            if (ctl->rot_to_3A - ctl->rot_from_38 >= 0x800)
            {
                ctl->rot_from_38 += 0x1000;
            }
            else if (ctl->rot_from_38 - ctl->rot_to_3A >= 0x800)
            {
                ctl->rot_to_3A += 0x1000;
            }
            ctl->u_8.h[0] = ctl->u_8.h[1] = 30;
            wp->anim_AC                   = 0x10;
            wp->routine_3                 = 1;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->anim_AC      = 0x11;
                wp->velocity.v.y = -0x400;
                wp->routine_3    = 2;
                Sound_call2(0x194, &wp->position);
            }
            break;
        case 2:
            if (wp->velocity.v.y >= 0)
            {
                wp->anim_AC = 0x12;
            }
            wp->ctl.u_8.h[0]--;
            wp->velocity.v.y += 0x40;
            Obj_pos_set(wp, 0, wp->velocity.v.y, 0);
            wp->position.x = (wp->ctl.u_8.h[0] * wp->ctl.vec_40.x +
                              (wp->ctl.u_8.h[1] - wp->ctl.u_8.h[0]) * wp->ctl.vec_48.x) /
                             wp->ctl.u_8.h[1];
            wp->rotation.y = (wp->ctl.u_8.h[0] * wp->ctl.rot_from_38 +
                              (wp->ctl.u_8.h[1] - wp->ctl.u_8.h[0]) * wp->ctl.rot_to_3A) /
                             wp->ctl.u_8.h[1];
            if (wp->ctl.u_8.h[0] == 0)
            {
                wp->position           = wp->ctl.vec_48;
                wp->anim_AC            = 0x13;
                wp->routine_3          = 3;
                wp->position_fixed.v.x = wp->position.x << 16;
                wp->position_fixed.v.y = wp->position.y << 16;
                wp->position_fixed.v.z = wp->position.z << 16;
                wp->rotation.y         = wp->ctl.rot_to_3A & 0xFFF;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->ctl.flags_4 |= 1;
            }
            break;
    }
}

void st14_em4b_action_5(ST14_ACTOR *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            wp->anim_AC   = 5;
            wp->routine_3 = 1;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->ctl.u_8.h[0] = 0x3C;
                wp->anim_AC      = 6;
                wp->routine_3    = 2;
            }
            break;
        case 2:
            st14_em4b_face_player(wp, 2, 0x10);
            if (!(wp->ctl.u_8.h[0] & 0xF))
            {
                st14_shl28_open(wp);
            }
            if (--wp->ctl.u_8.h[0] == 0)
            {
                wp->anim_AC   = 7;
                wp->routine_3 = 3;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->ctl.flags_4 |= 1;
            }
            break;
    }
}

void st14_em4b_action_6(ST14_VILLAGER *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            wp->anim_AC   = 3;
            wp->routine_3 = 1;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->flags_32C |= 1;
            }
            break;
    }
}

void st14_em4b_action_7(ST14_VILLAGER *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            wp->anim_AC   = 4;
            wp->routine_3 = 1;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->flags_32C |= 1;
            }
            break;
    }
}

void st14_em4b_explosion_open(STCOM_SVECTOR *pos)
{
    STAGE_FX *fx;

    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0          = 5;
        fx->kind_2           = 0x80;
        fx->variant_3        = 0x42;
        fx->value_38.half[0] = pos->x;
        fx->value_38.half[1] = pos->y;
        fx->value_3C.half[0] = pos->z;
    }
}

void st14_shl28_open(ST14_ACTOR *wp)
{
    ST14_PIECE *piece;

    piece = (ST14_PIECE *)Open_SHL_WORK();
    if (piece != NULL)
    {
        piece->flags_0    = 5;
        piece->kind_2     = 0x28;
        piece->variant_3  = 0;
        piece->position   = wp->joint_180[1];
        piece->rotation.x = wp->rotation.x;
        piece->rotation.y = wp->rotation.y;
    }
    Sound_call2(0x193, &wp->position);
}

// Sound_call2 is called without a prototype here (ST14_SOUND_CALL2).
void st14_w48_17_open(ST14_ACTOR *wp, sint32 side)
{
    STAGE_FX *fx;
    uint8 n;

    n  = side;
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 5;
        fx->kind_2    = 0x17;
        fx->variant_3 = 0;
        fx->value_C   = n;
        if (side & 2)
        {
            fx->value_38.half[0] = 0;
        }
        else
        {
            fx->value_38.half[0] = -0x400;
        }
        fx->value_38.half[1] = wp->position.y - 0x80;
        fx->value_3C.half[0] = wp->position.z;
    }
    ST14_SOUND_CALL2((n & 1) == 0 ? 0x192 : 0x195, &wp->position);
}

sint32 st14_em4b_face_player(ST14_ACTOR *wp, sint32 width, sint32 turn)
{
    STCOM_FIXED_VECTOR out;
    STCOM_SVECTOR size;
    sint32 side;

    ST14_PL.view_pos = ST14_PL.value_3A8;
    wp->view_pos_C4  = wp->joint_180[0];
    size.y           = 9;
    size.x           = width;
    size.z           = 4;
    side             = View_check_center(wp, &Player_work, &size, &out);
    if (!(side & 2))
    {
        if (side & 1)
        {
            wp->rotation.y = wp->rotation.y - turn;
        }
        else
        {
            wp->rotation.y = wp->rotation.y + turn;
        }
        wp->rotation.y &= 0xFFF;
    }
    return side;
}

void st14_em4b_pick_move(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->ctl.flags_4 & 0x200)
    {
        wp->ctl.flags_4 &= ~0x200;
        wp->routine_1 = 7;
        return;
    }
    switch (wp->routine_1)
    {
        case 0:
            ctl->flags_4 &= ~4;
            if ((ctl->flags_4 & 0x100) && ctl->chase_num_3E < 3)
            {
                ctl->flags_4 |= 4;
                if (wp->dist_80 > 0x40000)
                {
                    wp->routine_1 = 5;
                }
                else if ((ctl->random_6 & 0xF) < 0xD)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 5;
                }
            }
            else
            {
                wp->routine_1 = 4;
            }
            ctl->flags_4 &= ~0x100;
            break;
        case 1:
            wp->routine_1 = 2;
            break;
        case 2:
            ctl->flags_4 |= 0x80;
            wp->routine_1 = 4;
            break;
        case 3:
            wp->routine_1 = 1;
            break;
        case 4:
            if ((ctl->flags_4 & 0x80) && ctl->chase_num_3E < 3)
            {
                ctl->flags_4 |= 4;
                if (wp->dist_80 > 0x40000)
                {
                    wp->routine_1 = 5;
                }
                else if ((ctl->random_6 & 0xF) < 0xD)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 5;
                }
            }
            else
            {
                ctl->chase_num_3E = 0;
                wp->routine_1     = 3;
            }
            ctl->flags_4 &= ~0x80;
            break;
        case 5:
        case 6:
            ctl->chase_num_3E++;
            // fall through
        case 7:
            wp->routine_1 = 0;
            break;
    }
}

sint16 st14_em4b_edge_check(ST14_ACTOR *wp)
{
    STCOM_SVECTOR pos;
    sint32 blocked;
    uint16 t;

    pos     = wp->position;
    blocked = 0;
    if ((uint16)(wp->rotation.y - 0x400) >= 0x800)
    {
        pos.z -= 0x100;
    }
    else
    {
        pos.z += 0x100;
    }
    if ((sint16)Scr_height_calc(&pos, NULL, 0, wp->work_id_1) !=
        (sint16)Scr_height_calc(&wp->position, NULL, 0, wp->work_id_1))
    {
        blocked = 1;
    }
    if (wp->position.x < -0x200)
    {
        t = wp->position.x + 0x1100;
    }
    else
    {
        t = wp->position.x - 0x100;
    }
    if (t > 0xC00)
    {
        blocked = 1;
    }
    return blocked;
}

sint32 st14_em4b_atari_set(ST14_ACTOR *wp)
{
    if (wp->routine_1 == 6 && wp->routine_3 == 1)
    {
        wp->ctl.u_C.h.kind_C = Em_param_tbl[wp->kind_2]->power_B;
        wp->ctl.pos_10       = wp->joint_180[8];
        Set_Atari(&wp->ctl.pos_10, 0x80, 0, 0x8000, wp->work_id_1, &wp->ctl.hit_18,
                      wp->ctl.u_C.h.kind_C | 0x5880000, 0x800000, 0);
    }
    else
    {
        wp->ctl.u_C.h.kind_C = Em_param_tbl[wp->kind_2]->power_A;
        wp->ctl.pos_10       = wp->joint_180[0];
        Set_Atari(&wp->ctl.pos_10, 0x80, 0, 0x8000, wp->work_id_1, &wp->ctl.hit_18,
                      wp->ctl.u_C.h.kind_C | 0x4880000, 0x800000, 0);
    }
    return 1;
}

sint32 st14_em4b_damage(ST14_ACTOR *wp)
{
    ST14_ACTOR_CTL *ctl;
    sint32 hit;
    sint32 damage;

    ctl              = &wp->ctl;
    hit              = wp->ctl.hit_18;
    damage           = hit & 0xFFFFFF;
    wp->life_prev_B2 = wp->life_6E;
    if (damage != 0 && (hit & 0x18000000))
    {
        wp->scale.v.pad = 0x7FFF;
        wp->life_6E -= damage;
        Sound_call2(0xA0, &wp->position);
    }
    damage = wp->life_prev_B2 - wp->life_6E;
    if (damage != 0)
    {
        if (wp->life_6E <= 0)
        {
            if ((uint16)(wp->position.x + 0x400) <= 0x400)
            {
                st14_em4b_explosion_open(&wp->position);
                wp->routine_0             = 2;
                wp->routine_1             = 0;
                *(uint16 *)&wp->routine_2 = 0;
                return 1;
            }
            wp->life_6E = 1;
        }
        if (ctl->flags_4 & 4)
        {
            ctl->u_C.h.timer_E += damage;
            if (ctl->u_C.h.timer_E >= Em_param_tbl[wp->kind_2]->limit_9 * 4)
            {
                ctl->u_C.h.timer_E = 0;
                ctl->flags_4 |= 0x201;
            }
        }
    }
    return 1;
}

void st14_w5a4_05_06_move(ST14_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    st14_w5a4_05_06_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        EM_Char_Move(wp);
    }
    st14_face_update((STAGE_OBJ *)wp, face);
}

void st14_w5a4_05_06_pose_0(ST14_TALKER *wp)
{
    STAGE_FACE16 *face;
    uint32 i;

    face = &wp->face_500;
    wp->flags_0 |= 2;
    wp->rotation.x = 0;
    if (wp->variant_3 == 0)
    {
        wp->rotation.y = 0xC00;
    }
    else
    {
        wp->rotation.y = 0x800;
    }
    wp->scale.words[0] = 0x02000200;
    wp->rotation.z     = 0;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0;
    for (i = 0; i < 24; i++)
    {
        wp->pal[i].color = 0x4210;
    }
    wp->pal[21].color |= 0x8000;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    st14_face_set(wp, face, 0);
    wp->part_100[2].hide_3  = 0;
    wp->part_100[5].hide_3  = 0;
    wp->part_100[16].hide_3 = -1;
    wp->part_100[17].hide_3 = -1;
    wp->part_100[18].hide_3 = -1;
    wp->part_100[19].hide_3 = -1;
    wp->routine_2           = 0;
    wp->value_D++;
}

void st14_w5a4_05_06_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (wp->variant_3 == 0)
    {
        wp->position.x += 3;
    }
    else
    {
        wp->position.z += 3;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
}

void st14_w5a4_05_06_pose_2(ST14_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x4B)
    {
        st14_face_set(wp, face, 1);
    }
}

void st14_w5a4_05_06_pose_3(ST14_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->part_100[2].hide_3  = -1;
        wp->part_100[5].hide_3  = -1;
        wp->part_100[16].hide_3 = 0;
        wp->part_100[17].hide_3 = 0;
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0xBF:
            st14_face_set(wp, face, 2);
            break;
        case 0xC9:
            st14_face_set(wp, face, 3);
            break;
        case 0xCD:
            st14_face_set(wp, face, 4);
            wp->part_100[18].hide_3 = 0;
            wp->part_100[19].hide_3 = 0;
            break;
    }
}

void st14_w5a4_05_06_pose_4(ST14_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x12, 0);
        st14_face_set(wp, face, 5);
        wp->routine_2++;
    }
}

void st14_w5a4_05_06_pose_5(ST14_TALKER *wp)
{
    STAGE_SCENE_WORK *scene;
    STAGE_FACE16 *face;

    scene = &Scene_work;
    face  = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        if (wp->variant_3 == 0)
        {
            wp->rotation.y = 0x100;
        }
        else
        {
            wp->rotation.y = 0x400;
        }
        EM_Char_Set(wp, 0x14, 0);
        wp->part_100[5].hide_3  = 0;
        wp->part_100[2].hide_3  = 0;
        wp->part_100[18].hide_3 = -1;
        wp->part_100[17].hide_3 = -1;
        wp->part_100[16].hide_3 = -1;
        wp->part_100[19].hide_3 = -1;
        st14_face_set(wp, face, 8);
        wp->routine_2++;
    }
    switch (scene->frame_10)
    {
        case 0x1E:
        case 0xA0:
            st14_face_set(wp, face, 6);
            break;
        case 0x46:
        case 0x7C:
            st14_face_set(wp, face, 7);
            break;
        case 0x5A:
        case 0x8C:
            st14_face_set(wp, face, 8);
            break;
    }
}

void st14_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st14_face_eyes_tbl[index];
    face->mouth_10 = st14_face_mouth_tbl[index];
}

void st14_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_0, 0x2A, 0x33, 6));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_6, 0x2A, 0x33, 6));
    }
    face->prev_8 = face->shape_6;
}

void st14_w5a4_15_move(STAGE_OBJ *wp)
{
    st14_w5a4_15_pose_tbl[wp->routine_1](wp);
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
}

void st14_w5a4_15_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, &wp->variant_3);
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->rotation.y     = 0x800;
        EM_Char_Set(wp, 0, 0);
        wp->u_C.b.byte_D++;
        wp->u_E.b.byte_E++;
        wp->routine_2++;
    }
}

void st14_w5a4_15_pose_1(STAGE_OBJ *wp)
{
    if (wp->u_E.b.byte_E == 0)
    {
        wp->position.y -= 6;
    }
}

void st14_w5a4_15_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (wp->frame_A4 == 0x56)
    {
        wp->u_C.b.byte_D++;
    }
}

void st14_w5a4_15_pose_3(STAGE_OBJ *wp)
{
    if (wp->u_E.b.byte_E == 0)
    {
        wp->position.y += 3;
    }
}

void st14_w5a4_15_pose_4(STAGE_OBJ *wp)
{
    if (wp->frame_A4 < 0x5E)
    {
        wp->position.y += 5;
    }
    else if (wp->frame_A4 < 0x6F)
    {
        wp->position.y -= 1;
    }
    if (wp->frame_A4 < 0x67)
    {
        wp->position.z += 0xB;
    }
    else if (wp->frame_A4 < 0x6F)
    {
        wp->position.z -= 0x10;
    }
}

void st14_w5a4_17_move(STAGE_OBJ *wp)
{
    st14_w5a4_17_tbl[wp->routine_0](wp);
}

void st14_w5a4_17_init(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    uint32 i;

    wp->scale.x    = 0x200;
    wp->scale.y    = 0x200;
    wp->scale.z    = 0x200;
    wp->scale.pad  = 0x4210;
    wp->rotation.x = 0;
    wp->rotation.y = 0x800;
    wp->rotation.z = 0;
    wp->velocity.x = wp->velocity.y = wp->velocity.z = 0;
    wp->accel.x = wp->accel.y = wp->accel.z = 0;
    wp->flags_0 |= 2;
    wp->position_fixed.y = Scr_height_check(wp);
    wp->position.y       = wp->position_fixed.y >> 16;
    Model_work_init(wp, NULL);
    ext = &wp->ext;
    Gauge_life_alert();
    wp->box_78  = st14_w5a4_17_box;
    wp->life_6E = wp->life_max_B0 = Work_5A4_param_tbl[wp->kind_2]->life_8 * 16;
    wp->damage_B2         = 0;
    wp->air_flag_74       = 0;
    wp->ext.flags_0       = 0;
    wp->ext.invincible_90 = 0;
    wp->ext.warned_92     = 0;
    for (i = 0; i < 6; i++)
    {
        ext->hit_3C[i].flags   = 0;
        ext->hit_3C[i].value_4 = 0;
        ext->power_6C[i]       = 0;
    }
    ext->timer_88   = 0x72;
    ext->target_4.x = -0x100;
    ext->target_4.z = -0x1700;
    ext->count_8A   = 0;
    ext->target_4.y = -1;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

void st14_w5a4_17_main(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    uint32 i;

    ext                     = &wp->ext;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.pad           = 0x4210;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->air_flag_prev_75    = wp->air_flag_74;
    st14_w5a4_17_damage(wp);
    wp->ext.speed_step_8C = 0;
    for (i = 0; i < 6; i++)
    {
        if (wp->dist_80 >= st14_w5a4_17_speed_step_tbl[i])
        {
            ext->speed_step_8C++;
        }
    }
    ext->value_84 = Calc_distance(&wp->position, &ext->target_4);
    st14_w5a4_17_action_tbl[wp->routine_1](wp);
    if (wp->routine_0 != 2)
    {
        if (wp->anim_AC != wp->anim_prev_AD)
        {
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move(wp);
        }
        st14_w5a4_17_wall_check(wp);
        st14_w5a4_17_atari_set(wp);
        if (wp->flags_0 & 2)
        {
            Model_Shadow_Trans(wp, 0x138, 0x200, 0);
        }
    }
}

void st14_w5a4_17_damage(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    sint32 i;
    sint32 damage;

    ext              = &wp->ext;
    wp->ext.react_8E = 0;
    if (!(STAGE_FRAME & 3) && wp->damage_B2 != 0)
    {
        wp->damage_B2--;
    }
    damage = 0;
    for (i = 1; i < 6; i++)
    {
        damage |= ext->hit_3C[i].flags & 0xFFFFFF;
    }
    if (damage != 0)
    {
        Sound_call2(0xA3, &wp->position);
        return;
    }
    damage = ext->hit_3C[0].flags & 0xFFFFFF;
    if (damage == 0)
    {
        return;
    }
    if (ext->invincible_90 != 0)
    {
        Sound_call2(0xA3, &wp->position);
        return;
    }
    wp->life_6E -= damage;
    wp->damage_B2 += damage;
    Sound_call2(0xA0, &wp->position);
    wp->scale.pad = 0x7FFF;
    if (wp->life_6E <= 0)
    {
        wp->life_6E   = 0;
        ext->react_8E = -1;
        return;
    }
    if (ext->warned_92 == 0 && wp->life_6E <= wp->life_max_B0 / 4 * 3)
    {
        MojiTaskExec2(0, 0xF);
        ext->warned_92 = 1;
    }
    if (wp->damage_B2 >= Work_5A4_param_tbl[wp->kind_2]->limit_9 * 16)
    {
        ext->react_8E = 1;
    }
}

void st14_w5a4_17_atari_set(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    uint32 i;

    ext = &wp->ext;
    if (wp->ext.power_6C[5] == 0)
    {
        st14_w5a4_17_atari_size_5 = 0x48;
    }
    else
    {
        st14_w5a4_17_atari_size_5 = 0xC0;
    }
    for (i = 0; i < 6; i++)
    {
        ext->hit_3C[i].flags = 0;
        ext->pos_C[i]        = wp->joint_180[st14_w5a4_17_atari_joint_tbl[i]];
        if (i == 0)
        {
            Set_Atari(&ext->pos_C[0], st14_w5a4_17_atari_size_tbl[0], 0, 0x8000, wp->work_id_1,
                      &ext->hit_3C[0], ext->power_6C[0] | 0x4080000, 0, 0);
        }
        else
        {
            Set_Atari(&ext->pos_C[i], st14_w5a4_17_atari_size_tbl[i], 0, 0x8000, wp->work_id_1,
                      &ext->hit_3C[i], ext->power_6C[i] | 0x4080000, 0, 0x80);
        }
    }
}

void st14_w5a4_17_wall_check(ST14_VILLAGER *wp)
{
    sint32 *flags;
    sint32 ground;
    wp->ext.flags_0 = 0;
    flags           = &wp->ext.flags_0;
    if (Scr_collision_check(wp) & 0xF00)
    {
        wp->ext.flags_0 |= 1;
    }
    if (wp->air_flag_74 == 0)
    {
        ground = Scr_height_check(wp);
        if (ground != wp->position_prev.y)
        {
            if (wp->air_flag_prev_75 == 0)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
                wp->ext.flags_0 |= 4;
            }
        }
        else
        {
            wp->position.y            = ground;
            wp->position_fixed_prev.y = ground << 16; // retail stores the saved copy here
        }
        *flags |= 2;
    }
}

void st14_w5a4_17_action_0(STAGE_OBJ *wp)
{
    st14_w5a4_17_action_1_set(wp);
}

void st14_w5a4_17_action_1(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    STCOM_PL_WORK *pl;
    sint32 shake;

    ext = &wp->ext;
    pl  = &Player_work;
    if (st14_w5a4_17_damage_react(wp) != 0)
    {
        return;
    }
    wp->rotation.y =
        (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x10)) &
        0xFFF;
    if (wp->ext.value_84 >= 0x600)
    {
        st14_w5a4_17_action_6_start(wp);
        return;
    }
    if (wp->ext.count_8A == 0)
    {
        if (wp->dist_80 <= 90000)
        {
            st14_w5a4_17_action_3_start(wp);
            return;
        }
    }
    else
    {
        wp->ext.count_8A--;
    }
    if (ext->timer_88 == 0)
    {
        if (wp->life_6E != 0)
        {
            st14_w5a4_17_action_2_start(wp);
            return;
        }
        ext->timer_88 = 0x72;
    }
    else
    {
        ext->timer_88--;
    }
    shake = wp->frame_A4 == 0xC;
    if (wp->frame_A4 == 0x2A)
    {
        shake = 1;
    }
    if (shake)
    {
        Swing_Camera2(0x1E, 0x64, 0xFA0, &wp->position);
        Sound_call2(0x198, &wp->position);
    }
    Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
}

void st14_w5a4_17_action_2(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    STCOM_PL_WORK *pl;
    sint32 i;
    sint32 hit;

    ext = &wp->ext;
    pl  = &Player_work;
    if (wp->step_ctl_A7 != 0)
    {
        st14_w5a4_17_action_1_set(wp);
        return;
    }
    if (wp->frame_A4 == 0x12)
    {
        wp->velocity.x = 0x400;
    }
    if (wp->frame_A4 == 0x15)
    {
        Sound_call2(0x19C, &wp->position);
        wp->velocity.x      = (wp->ext.speed_step_8C + 1) * 0x140;
        wp->ext.power_6C[0] = Work_5A4_param_tbl[wp->kind_2]->power_A | 0x1000000;
        wp->ext.power_6C[1] = Work_5A4_param_tbl[wp->kind_2]->power_A | 0x1000000;
    }
    if (wp->frame_A4 == 0x20)
    {
        Sound_call2(0x19D, &wp->position);
        Swing_Camera2(0x1E, 0x64, 0x1388, &wp->position);
    }
    hit = 0;
    for (i = 0; i < 6; i++)
    {
        hit |= ext->hit_3C[i].flags & 0x2000000;
    }
    if (wp->frame_A4 == 0x28 || hit != 0)
    {
        wp->velocity.x   = 0;
        ext->power_6C[0] = 0;
        ext->power_6C[1] = 0;
    }
    if (wp->velocity.x != 0)
    {
        wp->rotation.y =
            (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x30)) &
            0xFFF;
        Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
    }
}

void st14_w5a4_17_action_3(ST14_VILLAGER *wp)
{
    if (st14_w5a4_17_damage_react(wp) == 0)
    {
        wp->rotation.y = (wp->rotation.y + 8) & 0xFFF;
        if (wp->frame_A4 == 0xD)
        {
            Sound_call2(0x199, &wp->position);
            wp->ext.power_6C[5] = Work_5A4_param_tbl[wp->kind_2]->power_B | 0x1000000;
        }
        if (wp->step_ctl_A7 != 0)
        {
            wp->ext.power_6C[5] = 0;
            st14_w5a4_17_action_1_set(wp);
        }
    }
}

void st14_w5a4_17_action_4(ST14_VILLAGER *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        st14_w5a4_17_action_1_set(wp);
    }
}

void st14_w5a4_17_action_5(ST14_VILLAGER *wp)
{
    STCOM_EFFECT *effect;

    if (wp->step_ctl_A7 != 0)
    {
        effect = Open_EFFECT_WORK();
        if (effect != NULL)
        {
            effect->flags_0         = 5;
            effect->kind_2          = 0x80;
            effect->variant_3       = 0;
            effect->sprite.position = wp->position;
            effect->value_D         = 2;
        }
#ifdef __wasm32__
        Obj_item_drop(wp, &wp->position);
#else
        Obj_item_drop(wp, &wp->position, effect);
#endif
        Gauge_life_auto_hide();
        Gauge_close(wp);
        wp->routine_0 = 2;
        wp->routine_1 = 0;
        wp->routine_2 = 0;
        wp->flags_0 &= ~2;
    }
}

void st14_w5a4_17_action_6(STAGE_OBJ *wp)
{
    st14_w5a4_17_action_6_tbl[wp->routine_2](wp);
}

void st14_w5a4_17_action_6_0(ST14_VILLAGER *wp)
{
    st14_w5a4_17_target_turn(wp);
    if (wp->step_ctl_A7 != 0)
    {
        wp->anim_AC     = 7;
        wp->velocity.x  = 0x300;
        wp->velocity.y  = -0x480;
        wp->accel.y     = 0x48;
        wp->air_flag_74 = 1;
        Sound_call2(0x19A, &wp->position);
        wp->routine_2++;
    }
}

void st14_w5a4_17_action_6_1(ST14_VILLAGER *wp)
{
    st14_w5a4_17_target_turn(wp);
    Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
    wp->velocity.y += wp->accel.y;
    if (wp->step_ctl_A7 != 0)
    {
        wp->anim_AC = 8;
        wp->routine_2++;
    }
}

void st14_w5a4_17_action_6_2(ST14_VILLAGER *wp)
{
    STCOM_EFFECT *effect;

    st14_w5a4_17_target_turn(wp);
    if (wp->air_flag_74 == 0)
    {
        wp->anim_AC      = 9;
        wp->ext.fx_94    = NULL;
        wp->ext.timer_88 = 0;
        wp->ext.count_8A = 3;
        Sound_call2(0x19B, &wp->position);
        effect = Open_EFFECT_WORK();
        if (effect != NULL)
        {
            effect->flags_0         = 5;
            effect->kind_2          = 0x80;
            effect->variant_3       = 6;
            effect->sprite.position = wp->position;
            effect->value_C         = 0;
            effect->value_D         = 0;
            effect->timer_E         = 0;
            effect->value_F         = 1;
            wp->ext.fx_94           = effect;
        }
        wp->routine_2++;
    }
    else
    {
        Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
        wp->velocity.y += wp->accel.y;
    }
}

void st14_w5a4_17_action_6_3(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;

    ext = &wp->ext;
    if (wp->ext.timer_88 == 0)
    {
        if (wp->ext.count_8A != 0)
        {
            wp->ext.count_8A--;
            Swing_Camera2(0x1E, 0x64, st14_w5a4_17_swing_tbl[wp->ext.count_8A], &wp->position);
        }
        wp->ext.timer_88 = st14_w5a4_17_swing_timer_tbl[wp->ext.count_8A];
    }
    else
    {
        wp->ext.timer_88--;
    }
    if ((sint8)ext->fx_94->flags_0 == 0 && wp->step_ctl_A7 != 0)
    {
        st14_w5a4_17_action_1_set(wp);
    }
}

void st14_w5a4_17_action_1_set(ST14_VILLAGER *wp)
{
    wp->anim_AC           = 1;
    wp->velocity.x        = 0x68;
    wp->velocity.y        = 0;
    wp->accel.y           = 0;
    wp->ext.timer_88      = 0x72;
    wp->ext.invincible_90 = 0;
    wp->routine_1         = 1;
    wp->routine_2         = 0;
}

void st14_w5a4_17_action_2_start(ST14_VILLAGER *wp)
{
    wp->anim_AC    = 2;
    wp->velocity.x = wp->velocity.y = wp->velocity.z = 0;
    wp->accel.x = wp->accel.y = wp->accel.z = 0;
    wp->routine_1                           = 2;
    wp->routine_2                           = 0;
}

void st14_w5a4_17_action_3_start(ST14_VILLAGER *wp)
{
    wp->anim_AC      = 3;
    wp->ext.count_8A = 0x39;
    wp->routine_1    = 3;
    wp->routine_2    = 0;
}

void st14_w5a4_17_action_6_start(ST14_VILLAGER *wp)
{
    wp->anim_AC           = 6;
    wp->ext.invincible_90 = 1;
    wp->velocity.x = wp->velocity.y = wp->velocity.z = 0;
    wp->accel.x = wp->accel.y = wp->accel.z = 0;
    wp->routine_1                           = 6;
    wp->routine_2                           = 0;
}

sint32 st14_w5a4_17_damage_react(ST14_VILLAGER *wp)
{
    ST14_VILLAGER_EXT *ext;
    uint32 i;

    ext = &wp->ext;
    if (ext->react_8E == 0)
    {
        return 0;
    }
    wp->damage_B2 = 0;
    for (i = 0; i < 6; i++)
    {
        ext->power_6C[i] = 0;
    }
    ext->invincible_90 = 1;
    if (ext->react_8E > 0)
    {
        wp->anim_AC   = 5;
        wp->routine_1 = 4;
    }
    else
    {
        wp->anim_AC   = 4;
        wp->routine_1 = 5;
    }
    wp->routine_2 = 0;
    return 1;
}

void st14_w5a4_17_target_turn(STAGE_OBJ *wp)
{
    wp->rotation.y = ((uint16)wp->rotation.y +
                      Muku(&wp->position, (STCOM_SVECTOR *)&wp->u_4E0.face.eyes_4,
                                    (sint32)wp->rotation.y, 0x80)) &
                     0xFFF;
}

void st14_w5a4_17_close(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        if (Sound_fade_flags == 0)
        {
            Sound_fade_start(0x10);
            wp->routine_1++;
        }
    }
    else if (Sound_fade_flags == 0)
    {
        Sce_flag_on(0x50);
        Sound_call(0x27, 0, 0);
        Close_WORK_5A4(wp);
    }
}
