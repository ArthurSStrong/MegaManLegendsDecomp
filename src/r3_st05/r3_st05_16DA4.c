#include "common.h"
#include "st05.h"

void st05_em24_02_action_2(ST05_ACTOR *wp)
{
    ST05_ACTOR_CTL *ctl;
    STAGE_PL_VIEW *pl;

    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            wp->turn_64 = *(sint16 *)&wp->timer_C; // timer_C and value_D as one halfword
            // fall through
        case 1:
            ctl->timer_A =
                (ctl->timer_A + Muku(&wp->position, &pl->position,
                                     (wp->rotation.y + ctl->timer_A) & 0xFFF, wp->turn_64)) &
                0xFFF;
            break;
    }
    if (wp->value_F & 2)
    {
        if (Moji_flag & 0x200000)
        {
            wp->anim_AC = 8;
        }
        else if (wp->step_ctl_A7 < 0)
        {
            wp->anim_AC = 0;
        }
    }
}

void st05_em26_03_move(ST05_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st05_em26_03_variant_tbl[wp->variant_3](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_1 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_1++;
    }
}

void st05_em26_03_variant_0(ST05_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st05_em26_03_model_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st05_stcom04_talk_check(wp))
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
                    Message_event_set(&wp->position, 3, 0, st05_em26_03_msg_get());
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
                if (Message_event_mes == 0x48)
                {
                    Sce_flag_off(0x546);
                    Sce_flag_off(0x235);
                    Sce_flag_on(0x213);
                    wp->routine_0 = 0xA;
                }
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

void st05_em26_03_model_init(ST05_ACTOR *wp)
{
    sint16 y;

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x01D701D7;
    wp->scale.words[1]   = 0x1D7;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = NULL;
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 16;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->data_10          = st05_em26_03_box;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

sint32 st05_stcom04_talk_check(ST05_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        if ((sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
        {
            wp->turn_64 =
                (uint32) - (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        else
        {
            wp->turn_64 = (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        st05_stcom04_cam_target.x = wp->joint_180.x;
        st05_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st05_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st05_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

sint32 st05_em26_03_msg_get(void)
{
    sint32 id;

    if (!Sce_flag_test(0x679))
    {
        if (Sce_flag_test(0x546))
        {
            id = 0x48;
        }
        else
        {
            id = 0x46;
        }
    }
    else
    {
        id = 0x4A;
    }
    return id;
}

void st05_em28_01_move(STAGE_OBJ *wp)
{
    st05_em28_01_tbl[wp->routine_0](wp);
}

void st05_em28_01_init(ST05_ACTOR *wp)
{
    STCOM_FIXED_VECTOR fixed;

    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]           = 0x02000200;
    wp->scale.words[1]           = 0x200;
    wp->scale.v.pad              = 0x4210;
    wp->ctl2.flags_0             = 0;
    *(sint32 *)&wp->ctl2.timer_4 = 0;
    fixed                        = wp->position_fixed;
    wp->ctl2.target_C            = wp->position;
    Obj_pos_move(&wp->ctl2.target_C, &fixed, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->box_78                = st05_em28_01_box;
    wp->data_10               = NULL;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st05_em28_01_main(wp);
}

void st05_em28_01_main(ST05_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl2.random_2       = rand();
    st05_em28_01_action_tbl[wp->routine_1](wp);
    if (wp->ctl2.flags_0 & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl2.flags_0 &= ~1;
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
}

void st05_em28_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st05_em28_01_action_0(STAGE_OBJ *wp)
{
    uint8 temp_v0;

    temp_v0 = wp->routine_2;
    if (temp_v0 == 0)
    {
        wp->routine_2 = temp_v0 + 1;
        wp->anim_AC   = 0;
    }
}

void st05_em28_01_action_1(ST05_ACTOR *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0x11;
            break;
        case 1:
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0;
                wp->routine_2++;
                wp->ctl2.timer_4 = (wp->ctl2.random_2 & 0x1F) + 0x10;
            }
            break;
        case 2:
            if (--wp->ctl2.timer_4 < 0)
            {
                wp->anim_AC = 0x11;
                wp->routine_2--;
            }
            break;
    }
}

void st05_em28_01_action_2(ST05_ACTOR *wp)
{
    sint32 turn;

    switch (wp->routine_2)
    {
        case 0:
            if (wp->step_ctl_A7 >= 0)
            {
                break;
            }
            wp->routine_2++;
            wp->anim_AC = 0x10;
            wp->turn_64 = 0x1E;
            // fall through
        case 1:
            turn = Muku(&wp->position, st05_em28_01_target_tbl, wp->rotation.y, wp->turn_64);
            if ((sint16)turn != 0)
            {
                wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            }
            else
            {
                wp->routine_2++;
            }
            break;
        case 2:
            break;
    }
}

void st05_em28_01_action_3(ST05_ACTOR *wp)
{
    sint32 dx;
    sint32 dz;
    STCOM_SVECTOR *target;

    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC      = 0x12;
            wp->ctl2.timer_4 = 0x10;
            break;
        case 1:
            if (--wp->ctl2.timer_4 < 0)
            {
                wp->anim_AC      = 1;
                wp->velocity.v.x = 0x38;
                wp->turn_64      = 0x20;
                wp->routine_2++;
            }
            break;
        case 2:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call(0x111, 0, 0);
            }
            target = &st05_em28_01_target_tbl[1];
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, target, wp->rotation.y, wp->turn_64)) & 0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, wp->velocity.v.z);
            dx = wp->position.x - target->x;
            dz = wp->position.z - target->z;
            if (dx * dx + dz * dz < 0x800)
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->routine_2++;
            }
            break;
    }
}

void st05_em2a_move(ST05_ACTOR *wp)
{
    STCOM_SVECTOR unused; // unused: reserves the frame's 8 extra bytes

    wp->scale.v.pad         = 0x4210;
    wp->rotation_prev       = wp->rotation;
    wp->position_fixed_prev = wp->position_fixed;
    wp->position_prev       = wp->position;
    st05_em2a_tbl[wp->routine_0](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x100, 0);
    }
    Solid_set(wp, 3, -1, 0);
}

void st05_em2a_init(ST05_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->box_78           = st05_em2a_box2;
    wp->data_10          = st05_em2a_box;
    wp->position.y       = Scr_height_check(wp);
    wp->scale.words[0]   = 0x02000200;
    wp->rotation.y       = 0x400;
    wp->scale.words[1]   = 0x200;
    wp->velocity.v.x     = 0;
    wp->velocity.v.y     = 0;
    wp->velocity.v.z     = 0;
    wp->accel_4C.x       = 0;
    wp->accel_4C.y       = 0;
    wp->accel_4C.z       = 0;
    wp->rotation.x       = 0;
    wp->rotation.z       = 0;
    wp->value_D          = 0;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    wp->value_E          = st05_em2a_pose_tbl[0].value_4;
    EM_Char_Set(wp, (&st05_em2a_pose_tbl[wp->value_D])->anim_0, 0);
    st05_em2a_obj = wp;
    wp->routine_0++;
}

void st05_em2a_main(ST05_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (wp->value_E++ == st05_em2a_anim_tbl[wp->value_D * 2])
    {
        switch (wp->value_D)
        {
            case 0:
                if (!(rand() & 3))
                {
                    wp->value_D = 1;
                    EM_Char_Set(wp, st05_em2a_anim_tbl[1 * 2 - 1], 0);
                }
                else if (!(rand() & 3))
                {
                    wp->value_D   = 4;
                    wp->routine_0 = 2;
                    EM_Char_Set(wp, st05_em2a_anim_tbl[wp->value_D * 2 - 1], 0);
                }
                else
                {
                    Sound_call2(0x16F, &wp->position);
                }
                break;
            case 1:
                wp->value_D = 2;
                EM_Char_Set(wp, st05_em2a_anim_tbl[2 * 2 - 1], 0);
                break;
            case 2:
                if (!(rand() & 1))
                {
                    wp->value_D = 3;
                }
                EM_Char_Set(wp, st05_em2a_anim_tbl[wp->value_D * 2 - 1], 0);
                break;
            case 3:
                wp->value_D = 0;
                EM_Char_Set(wp, st05_em2a_anim_tbl[0 * 2 - 1], 0);
                Sound_call2(0x16F, &wp->position);
                break;
        }
        wp->value_E = 0;
    }
    else
    {
        if (wp->value_D == 2 && wp->value_E == 8)
        {
            Sound_call2(0x171, &wp->position);
        }
        EM_Char_Move(wp);
    }
    if (pl->target_184 == wp)
    {
        pl->target_184 = NULL;
        wp->value_D    = 0;
        EM_Char_Set(wp, st05_em2a_anim_tbl[0 * 2 - 1], 0);
        if (Sce_flag_test(0x640))
        {
            wp->routine_0 = 4;
            wp->routine_3 = 0;
        }
        else
        {
            wp->routine_0 = 3;
            pl->flags_0 ^= 2;
        }
        wp->routine_1 = 0;
        pl->flags_bd |= 0x20;
    }
}

void st05_em2a_hop(ST05_ACTOR *wp)
{
    EM_Char_Move(wp);
    wp->value_E++;
    wp->velocity.v.y += wp->accel_4C.y;
    wp->position.y += wp->velocity.v.y;
    if (wp->value_E == 8)
    {
        Sound_call2(0x171, &wp->position);
    }
    if (wp->value_E == st05_em2a_anim_tbl[wp->value_D * 2])
    {
        wp->value_D = 0;
        wp->value_E = 0;
        EM_Char_Set(wp, st05_em2a_anim_tbl[wp->value_D * 2 - 1], 0);
        wp->routine_0--;
    }
    if (wp->value_E == 3)
    {
        wp->velocity.v.y = -0x24;
        wp->accel_4C.y   = 8;
    }
    else if (wp->value_E == 0xB)
    {
        wp->velocity.v.y = 0;
        wp->accel_4C.y   = 0;
        wp->position.y   = Scr_height_check(wp);
    }
}

void st05_em2a_talk(ST05_ACTOR *wp)
{
    STCOM_FIXED_VECTOR cam;
    STCOM_PL_WORK *pl;

    EM_Char_Move(wp);
    pl = &Player_work;
    switch (wp->routine_1)
    {
        case 0:
            Scene_work.event_no_1 = 0xFF;
            Scene_work.event_on_0 = 1;
            pl->flags_0 &= ~2;
            cam.x = wp->joint_180.x;
            cam.y = wp->joint_180.y - 0x20;
            cam.z = wp->joint_180.z;
            Camera_move_set_pause(&cam, 0x100, 0x400, Camera_work.height_14 + 0x40);
            wp->routine_1++;
            break;
        case 1:
            if (Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0xB);
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_1++;
                Camera_return_resume();
            }
            break;
        case 3:
            if (Camera_moving() == 0)
            {
                Camera_work.cur_weight_2 = D_80138084;
                Camera_work.weight_cut_3 = D_80138034;
                Camera_work.alt_dist_30  = Camera_work.dist_0C;
                STAGE_PL.flags_bd &= ~0x20;
                pl->flags_0 |= 2;
                wp->routine_0       = 1;
                wp->value_E         = st05_em2a_pose_tbl[wp->value_D].value_4;
                STAGE_SCENE_BYTE(1) = 0;
                STAGE_SCENE_BYTE(0) = 0;
            }
            break;
    }
}

void st05_em2a_scene_0(STAGE_OBJ *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 0;
                STAGE_PL.demo_seq_no = 0;
                Sound_fade_start(0x10);
                Sound_work.volume_6 = 0x64;
                wp->routine_3++;
            }
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Sound_call(0xB, 0, 0);
                wp->routine_3 = 0;
                wp->routine_1++;
            }
            break;
    }
}

void st05_em2a_scene_1(ST05_ACTOR *wp)
{
    STCOM_FIXED_VECTOR cam;
    sint32 angle;
    sint32 back;

    Scene_work.event_no_1 = 0xFF;
    Scene_work.event_on_0 = 1;
    cam.x                 = (wp->joint_180.x + STCOM_PLAYER_WORK_PTR->position.x) >> 1;
    cam.y                 = ((wp->joint_180.y + STCOM_PLAYER_WORK_PTR->position.y) >> 1) - 0x60;
    cam.z                 = (wp->joint_180.z + STCOM_PLAYER_WORK_PTR->position.z) >> 1;
    angle                 = Calc_degree2(&Player_work.position, &wp->position);
    // One-pass block preserves retail's register allocation and scheduling.
    do
    {
        back = Calc_degree2(&wp->position, &Player_work.position);
        Camera_move_set_pause(&cam, 0x180, angle - 0x500, Camera_work.height_14);
    } while (0);
    wp->turn_B4 = Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x80);
    EM_Char_Set(wp, 0x14, 0);
    if ((uint32)st05_calc_distance(&Player_work.position, &wp->position) < 0x80)
    {
        *(uint32 *)&wp->ctl.flags_0 = 1;
        st05_em2a_push_z            = -(rcos(back) * 0xA8) >> 10;
        st05_em2a_push_x            = -(rsin(back) * 0xA8) >> 10;
    }
    else
    {
        *(uint32 *)&wp->ctl.flags_0 = 0;
    }
    wp->routine_1++;
}

void st05_em2a_scene_2(ST05_ACTOR *wp)
{
    ST05_PL_VIEW *pl;
    sint32 angle;

    pl = &ST05_PL;
    if (Camera_moving() == 0 && (uint32)st05_calc_distance(&pl->position, &wp->position) >= 0x80)
    {
        wp->routine_1++;
        pl->demo_seq_no = 0x82;
        wp->value_F     = 0;
        EM_Char_Set(wp, st05_em2a_pose_tbl[0].anim_0, 0);
        angle          = Calc_degree2(&pl->position, &wp->position);
        pl->angle_442  = angle;
        wp->rotation.y = angle - 0x800;
        return;
    }
    if (Camera_moving() != 0)
    {
        if ((ST05_ABS(wp->rotation.y - Calc_degree2(&wp->position, &pl->position)) & 0xFFF) < 0x83)
        {
            goto snap;
        }
        wp->rotation.y += wp->turn_B4;
    }
    else
    {
    snap:
        wp->rotation.y = Calc_degree2(&wp->position, &pl->position);
    }
    if ((uint32)st05_calc_distance(&pl->position, &wp->position) < 0x80)
    {
        pl->push_428.x += st05_em2a_push_x << 8;
        pl->push_428.z += st05_em2a_push_z << 8;
        Obj_pos_adj_round(&pl->push_428, &pl->push_438);
        pl->demo_seq_no = 0xD;
        pl->angle_442   = Calc_degree2(&pl->position, &wp->position);
    }
}

void st05_em2a_scene_3(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    temp_v0          = (uint8)wp->u_E.b.byte_F + 1;
    wp->u_E.b.byte_F = temp_v0;
    if (temp_v0 == 8)
    {
        MojiTaskExec2(0, 4);
        wp->u_C.b.byte_C = 0;
        wp->u_E.b.byte_E = 0;
        wp->u_E.b.byte_F = 0;
        wp->routine_1++;
    }
}

void st05_em2a_scene_4(ST05_ACTOR *wp)
{
    if ((uint8)wp->value_F++ < 0xAA)
    {
        return;
    }
    wp->value_E++;
    switch (wp->timer_C)
    {
        case 0:
            wp->velocity.v.y += wp->accel_4C.y;
            wp->position.y += wp->velocity.v.y;
            if (wp->value_E == 0x13)
            {
                wp->value_D = 2;
                wp->timer_C = 1;
                wp->value_E = 0;
                EM_Char_Set(wp, st05_em2a_pose_tbl[wp->value_D].anim_0, 0);
            }
            if (wp->value_E == 3)
            {
                wp->velocity.v.y = -0x24;
                wp->accel_4C.y   = 8;
            }
            else if (wp->value_E == 0xB)
            {
                wp->velocity.v.y = 0;
                wp->accel_4C.y   = 0;
                wp->position.y   = Scr_height_check(wp);
            }
            break;
        case 1:
            if (wp->value_E == 0xC)
            {
                ST05_PL.demo_seq_no = 0x83;
                wp->timer_C = wp->value_D = 2;
                wp->value_E               = 0;
                EM_Char_Set(wp, st05_em2a_pose_tbl[wp->value_D].anim_0, 0);
            }
            break;
        case 2:
            if (wp->value_E == 0xC)
            {
                wp->timer_C = wp->value_D = 3;
                wp->value_E               = 0;
                EM_Char_Set(wp, st05_em2a_pose_tbl[wp->value_D].anim_0, 0);
            }
            break;
        case 3:
            if (wp->value_E == 6)
            {
                wp->value_D = 0;
                wp->timer_C = 4;
                wp->value_E = 0;
                EM_Char_Set(wp, st05_em2a_pose_tbl[wp->value_D].anim_0, 0);
                wp->routine_1++;
            }
            break;
    }
}

void st05_em2a_scene_5(STAGE_OBJ *wp)
{
    if (!(Moji_flag & 0x08000000))
    {
        wp->routine_1++;
        Sce_flag_on(0x641);
    }
}

void st05_em2a_scene_6(STAGE_OBJ *wp)
{
    if (!Camera_moving())
    {
        STAGE_PL.flags_bd &= ~0x20;
        wp->routine_0       = 1;
        wp->u_E.b.byte_E    = st05_em2a_pose_tbl[wp->u_C.b.byte_D].value_4;
        STAGE_SCENE_BYTE(1) = 0;
        STAGE_SCENE_BYTE(0) = 0;
    }
}

void st05_em2a_scene(STAGE_OBJ *wp)
{
    EM_Char_Move(wp);
    st05_em2a_scene_tbl[wp->routine_1](wp);
}

void st05_em2a_place(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        wp->position_fixed.v.z = 0x105F0000;
        wp->position_fixed.v.x = 0x07900000;
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        wp->rotation.y   = 0x800;
        wp->u_E.b.byte_F = 0;
        wp->flags_0 |= 2;
        wp->routine_1++;
        EM_Char_Set(wp, st05_em2a_pose_tbl[0].anim_0, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st05_em2a_run_off(ST05_ACTOR *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            EM_Char_Set(wp, 0x14, 0);
            wp->turn_B4 = -0x80;
            wp->routine_1++;
            break;
        case 1:
            EM_Char_Move(wp);
            wp->rotation.y += wp->turn_B4;
            if (wp->rotation.y <= 0)
            {
                wp->rotation.y   = 0;
                wp->velocity.v.z = -0x719;
                wp->routine_1++;
            }
            break;
        case 2:
            EM_Char_Move(wp);
            wp->position_fixed.z += wp->velocity.v.z << 8;
            Obj_pos_adj_round(&wp->position_fixed, &wp->position);
            break;
    }
}

void st05_em2a_fly(ST05_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST05_SPARK *ep;
    sint32 hit;

    pl = &Player_work;
    switch (wp->value_F)
    {
        case 0:
            Sce_flag_on(0x42);
            EM_Char_Set(wp, 0x16, 0);
            wp->velocity.v.z = -(rcos(Player_work.rotation.y) << 10) >> 12;
            wp->velocity.v.x = -(rsin(Player_work.rotation.y) << 10) >> 12;
            wp->velocity.v.y = st05_em2a_bounce_speed_tbl[0];
            wp->accel_4C.y   = 0x80;
            wp->value_E      = 0;
            wp->value_F++;
            STAGE_PL.flags_bd |= 0x20;
            Sound_fade_start(0x10);
            Sce_light_add(3);
            Sound_work.volume_6 = 100;
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Sound_call(0xB, 0, 0);
                wp->value_F++;
            }
            break;
    }
    if (wp->value_F != 0)
    {
        wp->rotation.x += 0x200;
        wp->rotation.y += 0x100;
        EM_Char_Move2(wp);
        Model_key_unpack(wp);
        ST05_SP_TILT->x = wp->rotation.x;
        EM_World_Pos_Calc(wp);
        wp->velocity.v.y += wp->accel_4C.y;
        wp->position_fixed.x += wp->velocity.v.x << 12;
        wp->position_fixed.z += wp->velocity.v.z << 12;
        wp->position_fixed.y += wp->velocity.v.y << 12;
        Obj_pos_adj_round(&wp->position_fixed, &wp->position);
    }
    hit = Scr_collision_check(wp);
    if (hit != 0)
    {
        Sound_call2(0x129, &wp->position);
        if (hit & 0x1000)
        {
            if (wp->value_E >= 2)
            {
                wp->value_E++;
                wp->velocity.v.x = 0;
                wp->velocity.v.y = 0;
                wp->velocity.v.z = 0;
                wp->accel_4C.x   = 0;
                wp->accel_4C.y   = 0;
                wp->accel_4C.z   = 0;
                wp->rotation.x   = 0;
                return;
            }
            wp->value_E++;
            wp->velocity.v.y = st05_em2a_bounce_speed_tbl[wp->value_E];
            wp->velocity.v.x = (wp->velocity.v.x << 10) >> 12;
            wp->velocity.v.z = (wp->velocity.v.z << 10) >> 12;
            ep               = (ST05_SPARK *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x83;
                ep->variant_3 = 0;
                ep->x_1C      = wp->position.x;
                ep->y_1E      = wp->position.y;
                ep->z_20      = wp->position.z;
            }
        }
        Scr_vec_reflect(&wp->velocity.v, hit);
    }
    if (wp->value_E >= 3 && wp->value_F >= 2)
    {
        Sce_flag_on(0x642);
        pl->flags_bd &= ~0x20;
    }
}

void st05_em2a_fly_away(ST05_ACTOR *wp)
{
    STCOM_EFFECT *fx;

    if (wp->value_F == 0x46)
    {
        wp->turn_B4 = 0x40;
    }
    if (wp->rotation.y > 0x400)
    {
        wp->turn_B4 = 0;
    }
    if (wp->value_F == 0)
    {
        wp->position_fixed.x = 0x5430000;
        wp->position_fixed.y = 0xFFFF0000;
        wp->position_fixed.z = 0x11A00000;
        Obj_pos_adj_round(&wp->position_fixed, &wp->position);
        wp->rotation.y = 0;
        wp->turn_B4    = 0;
        wp->value_F++;
    }
    else if (wp->value_F >= 0xA)
    {
        wp->rotation.y += wp->turn_B4;
        Obj_pos_set(wp, 0x500, 0, 0);
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0         = 1;
            fx->kind_2          = 0x83;
            fx->variant_3       = 0;
            fx->sprite.pos_8[0] = wp->position.x + (rand() & 0x1F) - 0xF;
            fx->sprite.pos_8[1] = wp->position.y - (rand() & 0xF);
            fx->sprite.pos_8[2] = wp->position.z + (rand() & 0x1F) - 0xF;
        }
    }
    EM_Char_Move(wp);
    wp->value_F++;
}

void st05_em2a_state_9(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->routine_1++;
        return;
    }
    EM_Char_Move(wp);
}

sint32 st05_calc_distance(STCOM_SVECTOR *a, STCOM_SVECTOR *b)
{
    sint32 dx;
    sint32 dy;
    sint32 dz;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

// A plane (EM slot), like st0b_plane_move: runs its routine (st05_plane_tbl), animates and
// registers its hit box.
void st05_plane_move(ST05_PLANE *wp)
{
    ST05_PLANE_CTL *ctl;
    STCOM_SVECTOR *tilt;
    sint32 mask;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    ctl                     = &wp->ctl;
    st05_plane_tbl[wp->routine_0](wp, ctl);
    if ((wp->ctl.flags_0 & 0x200) || wp->anim_AC == 1)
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
        tilt = ST05_SP_TILT;
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set2(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move2(wp);
        }
        tilt->x = wp->rotation.x;
        tilt->z = (wp->rotation.x == 0) ? wp->rotation.z : 0;
        EM_World_Pos_Calc(wp);
    }
    ctl->ground_1C = 0;
    ctl->hit_18    = Scr_collision_check(wp);
    if (!(ctl->hit_18 & 0x1000) && wp->position.y == (sint16)Scr_height_check(wp))
    {
        ctl->ground_1C = 1;
    }
    mask = (ctl->flags_0 >> 2) & 0x80;
    Set_Atari(&wp->joint_180, 0xC0, 0, 0x8000, wp->work_id_1, &ctl->hit_20,
              ctl->power_10 | 0x5880000,
              0x800000, mask);
    ctl->hit_20 = 0;
}

// Routine 0: starts at its point (st05_plane_start_tbl[index_C]) with life from its parameters.
void st05_plane_init(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    STCOM_SVECTOR *start;
    sint16 life;

    start          = &st05_plane_start_tbl[wp->index_C];
    ctl->flags_0   = 0xA;
    ctl->timer_4   = 0;
    ctl->timer_6   = 0;
    ctl->count_8   = 0;
    ctl->roll_C    = -1;
    ctl->power_10  = Em_param_tbl[wp->kind_2]->life_A[0];
    ctl->hit_20    = 0;
    ctl->rise_14   = 8;
    ctl->value_24  = 0;
    ctl->sink_12   = 8;
    ctl->hit_18    = 0;
    ctl->ground_1C = 0;
    Search_Player_Init(ctl->track_28, 0xB, 0);
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x2000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->rotation.x       = 0;
    wp->rotation.y       = start->pad;
    wp->rotation.z       = 0;
    wp->position.x       = start->x;
    wp->position.y       = start->y;
    wp->position.z       = start->z;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    wp->anim_prev_AD     = 0xFF;
    wp->turn_64.w        = 0;
    wp->anim_AC          = 0;
    life                 = Em_param_tbl[wp->kind_2]->life_8 * 16;
    wp->box_78           = st05_plane_box;
    wp->routine_0        = 1;
    wp->routine_1        = 0;
    wp->routine_2        = 0;
    wp->life_6E          = life;
    wp->life_max_B0      = life;
    wp->life_prev_B2     = life;
}

// Routine 1: takes hits, keeps to the area; while flying attacks, banks and keeps its height;
// runs its action (st05_plane_action_tbl): waits, then chases and turns in turn, crashing once
// shot down.
void st05_plane_main(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (ctl->flags_0 & 2)
    {
        st05_plane_damage(wp, ctl);
    }
    st05_plane_bounds(wp, ctl);
    if (!(ctl->flags_0 & 0x200))
    {
        st05_plane_attack(wp, ctl);
        st05_plane_bank(wp, ctl);
        st05_plane_height(wp, ctl);
    }
    switch (wp->anim_AC)
    {
        case 0:
            if (ctl->flags_0 & 4)
            {
                wp->anim_AC = 1;
            }
            if (ctl->flags_0 & 0x400)
            {
                wp->anim_AC = 2;
            }
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                if (ctl->flags_0 & 4)
                {
                    wp->anim_AC      = 1;
                    wp->anim_prev_AD = 0xFF;
                }
                else
                {
                    wp->anim_AC = 0;
                }
            }
            if (ctl->flags_0 & 0x400)
            {
                wp->anim_AC = 2;
            }
            break;
        case 2:
            if (wp->step_ctl_A7 == -1)
            {
                wp->anim_AC = 3;
            }
            break;
    }
    st05_plane_action_tbl[wp->routine_1](wp, ctl);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
                if (ctl->flags_0 & 0x200)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1 = 1;
                }
                break;
            case 1:
                if (ctl->flags_0 & 0x200)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1 = 2;
                }
                break;
            case 2:
                if (ctl->flags_0 & 0x200)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1 = 1;
                }
                break;
            case 3:
                wp->routine_0 = 2;
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
}

// Same logic as st0b_plane_damage.
void st05_plane_damage(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    uint32 hit;
    sint32 damage;

    hit    = ctl->hit_20;
    damage = hit & 0xFFFFFF;
    if (damage != 0)
    {
        if (hit & 0x18000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                ctl->flags_0 = (ctl->flags_0 & ~0xE2) | 0x201;
            }
            Sound_call2(0xA0, &wp->position);
            wp->scale.v.pad = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
        ctl->flags_0 |= 4;
    }
    else
    {
        ctl->flags_0 &= ~4;
    }
}

// Clears its in-area flag (bit 3) once it heads out of the area (st05_plane_out_of_area).
void st05_plane_bounds(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (ctl->flags_0 & 0x10)
    {
        if (ctl->timer_6 > 0)
        {
            ctl->timer_6--;
            return;
        }
        ctl->flags_0 &= ~0x10;
    }
    if (ctl->flags_0 & 8)
    {
        if (st05_plane_out_of_area(wp->position.x, wp->position.z,
                                   ((wp->rotation.y + 0x200) & 0xFFF) / 0x400) != 0)
        {
            ctl->flags_0 &= ~8;
        }
    }
}

// Returns 1 when (x, z) is past the area edge on the side the plane heads to (`side`, 0-3).
sint32 st05_plane_out_of_area(sint16 x, sint16 z, sint16 side)
{
    if (x < 0x200)
    {
        switch (side)
        {
            case 0:
                if (x < -0x848 || z < 0x1000)
                {
                    return 1;
                }
                break;
            case 1:
                if (x < -0x848 || z < 0x1000 || z > 0x20B4)
                {
                    return 1;
                }
                break;
            case 2:
                if (x < -0x848 || z > 0x20B4)
                {
                    return 1;
                }
                break;
            case 3:
                if (z < 0x1000 || z > 0x20B4)
                {
                    return 1;
                }
                break;
        }
    }
    else if (z > 0x1000)
    {
        switch (side)
        {
            case 0:
                if (x > 0x1A00)
                {
                    return 1;
                }
                break;
            case 1:
                if (z > 0x20B4)
                {
                    return 1;
                }
                break;
            case 2:
                if (x > 0x1A00 || z > 0x20B4)
                {
                    return 1;
                }
                break;
            case 3:
                if (x > 0x1A00 || z > 0x20B4)
                {
                    return 1;
                }
                break;
        }
    }
    else
    {
        switch (side)
        {
            case 0:
                if (x < 0x200 || x > 0x1A00 || z < -0x200)
                {
                    return 1;
                }
                break;
            case 1:
                if (z < -0x200)
                {
                    return 1;
                }
                break;
            case 2:
                if (x < 0x200 || x > 0x1A00)
                {
                    return 1;
                }
                break;
            case 3:
                if (x > 0x1A00 || z < -0x200)
                {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// Same logic as st0b_plane_attack.
void st05_plane_attack(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (wp->anim_AC == 1)
    {
        ctl->flags_0 &= ~0x80;
    }
    if (ctl->flags_0 & 0x80)
    {
        if (ctl->flags_0 & 0x100)
        {
            if (!(ctl->count_8 & 3))
            {
                st05_plane_shot(wp, ctl);
            }
            ctl->count_8++;
        }
        else if (wp->rotation.x >= 0x200)
        {
            wp->rotation.x = 0x200;
            ctl->flags_0 |= 0x100;
        }
        else
        {
            wp->rotation.x += 0x20;
        }
    }
    else
    {
        ctl->count_8 = 0;
        ctl->flags_0 &= ~0x100;
        if (wp->rotation.x > 0)
        {
            wp->rotation.x -= 0x20;
        }
    }
    if (wp->dist_80 < 0x90000 && !(ctl->flags_0 & 0x800))
    {
        ctl->flags_0 |= 0x800;
        Sound_call2(0x150, &wp->position);
    }
    if (wp->dist_80 > 0x240000)
    {
        ctl->flags_0 &= ~0x800;
    }
}

// Same code as st0b_plane_shot.
void st05_plane_shot(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    STCOM_FIXED_VECTOR dir;
    STCOM_SVECTOR step;
    STCOM_FIXED_VECTOR ofs;
    ST05_SHOT *fx;
    sint32 spawned;

    spawned = 0;
    Calc_local_vec(&dir, wp->rotation.y, 0x600, 0, 0);
    Obj_pos_adj_round(&dir, &step);
    fx = (ST05_SHOT *)Open_SHL_WORK();
    if (fx != NULL)
    {
        fx->flags_0 = 3;
        fx->kind_2  = 1;
        fx->value_4 = 0;
        fx->type_F  = 0x24;
        Calc_local_vec(&ofs, wp->rotation.y, 0xC80, 0x1900, 0x480);
        fx->position_fixed = ofs;
        fx->position_fixed.x += wp->position_fixed.x;
        fx->position_fixed.y += wp->position_fixed.y;
        fx->position_fixed.z += wp->position_fixed.z;
        Obj_pos_adj_round(&fx->position_fixed, &fx->position);
        fx->velocity.x   = step.x << 8;
        fx->velocity.y   = 0x6000;
        fx->velocity.z   = step.z << 8;
        fx->velocity.pad = 0;
        fx->accel.z      = 0;
        fx->accel.y      = 0;
        fx->accel.x      = 0;
        spawned          = 1;
    }
    fx = (ST05_SHOT *)Open_SHL_WORK();
    if (fx != NULL)
    {
        fx->flags_0 = 3;
        fx->kind_2  = 1;
        fx->value_4 = 0;
        fx->type_F  = 0x24;
        Calc_local_vec(&ofs, wp->rotation.y, 0xC80, 0x1900, -0x480);
        fx->position_fixed = ofs;
        fx->position_fixed.x += wp->position_fixed.x;
        fx->position_fixed.y += wp->position_fixed.y;
        fx->position_fixed.z += wp->position_fixed.z;
        Obj_pos_adj_round(&fx->position_fixed, &fx->position);
        fx->velocity.x   = step.x << 8;
        fx->velocity.y   = 0x6000;
        fx->velocity.z   = step.z << 8;
        fx->velocity.pad = 0;
        fx->accel.z      = 0;
        fx->accel.y      = 0;
        fx->accel.x      = 0;
        spawned          = 1;
    }
    if (spawned)
    {
        Sound_call2(0xD0, &fx->position);
    }
}

// Same logic as st0b_plane_bank.
void st05_plane_bank(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (ctl->flags_0 & 0x40)
    {
        wp->rotation.y = (wp->rotation.y + 0x20) & 0xFFF;
        if (wp->rotation.z >= -0x7F)
        {
            wp->rotation.z -= 8;
        }
        ctl->roll_C = -1;
    }
    else if (ctl->flags_0 & 0x20)
    {
        wp->rotation.y = (wp->rotation.y - 0x20) & 0xFFF;
        if (wp->rotation.z < 0x80)
        {
            wp->rotation.z += 8;
        }
        ctl->roll_C = -1;
    }
    else if (ctl->roll_C == -1)
    {
        if (wp->rotation.z != 0)
        {
            if (wp->rotation.z > 0)
            {
                wp->rotation.z -= 8;
            }
            else
            {
                wp->rotation.z += 8;
            }
            if (wp->rotation.z != 0)
            {
                return;
            }
        }
        ctl->roll_C = (ctl->random_2 >> 4) & 3;
    }
    else
    {
        wp->rotation.z = st05_plane_bank_roll_tbl[ctl->roll_C % 36];
        ctl->roll_C    = (ctl->roll_C + 1) & 0x7FFF;
    }
}

// Rises or sinks toward a flying height that depends on the ground ahead of it.
void st05_plane_height(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    STCOM_FIXED_VECTOR ofs;
    STCOM_SVECTOR pos;
    sint16 floor;

    if (ctl->flags_0 & 0x60)
    {
        Calc_local_vec(&ofs, wp->rotation.y + 0x80, 0x300, 0, 0);
    }
    else
    {
        Calc_local_vec(&ofs, wp->rotation.y, 0x1800, 0, 0);
    }
    ofs.x += wp->position_fixed.x;
    ofs.z += wp->position_fixed.z;
    Obj_pos_adj_round(&ofs, &pos);
    if (Scr_height_calc(&pos, st05_plane_box, 0, 0xFFFF) >= -0x27F)
    {
        floor = -0x340;
    }
    else
    {
        floor = -0x4C0;
    }
    if (wp->position.y > floor)
    {
        if (ctl->sink_12 < 0x18)
        {
            ctl->sink_12 += 8;
        }
        ctl->rise_14 = 8;
        wp->position.y -= ctl->sink_12;
        if (wp->position.y < floor)
        {
            wp->position.y = floor;
        }
    }
    else if (wp->position.y < floor)
    {
        if (ctl->rise_14 < 0x18)
        {
            ctl->rise_14 += 8;
        }
        ctl->sink_12 = 8;
        wp->position.y += ctl->rise_14;
        if (wp->position.y > floor)
        {
            wp->position.y = floor;
        }
    }
    else
    {
        ctl->rise_14 = 8;
        ctl->sink_12 = 8;
    }
    wp->position_fixed.y = wp->position.y << 16;
}

// Same code as st0b_plane_facing_player.
sint32 st05_plane_facing_player(ST05_PLANE *wp)
{
    if (STCOM_ABS(wp->rotation.y - Calc_degree(&wp->position_fixed, &Player_work.position_fixed)) <
        0x50)
    {
        return 1;
    }
    return 0;
}

// Action 0: hovers in place until scene flag 0x610 is set.
void st05_plane_wait(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (Sce_flag_test(0x610) == 0)
    {
        wp->position.y = ((Sin_tbl[ctl->timer_4 & 0x3F] * 3) >> 9) - 0x400;
        ctl->timer_4++;
    }
    else
    {
        wp->position.y = -0x400;
        ctl->timer_4   = 0;
        ctl->flags_0 |= 1;
    }
    wp->position_fixed.y = wp->position.y << 16;
}

// Action 1: flies on, homing in on the player and attacking with the player ahead; breaks away
// after a while, or at once when it leaves the area.
void st05_plane_chase(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    STCOM_PL_WORK *pl;
    sint32 track;

    pl = &Player_work;
    if (wp->routine_2 == 0)
    {
        ctl->timer_4 = (sint16)ctl->random_2 % 40 + 0x5A;
        wp->routine_2++;
    }
    if (ctl->flags_0 & 8)
    {
        track = Search_Player(ctl->track_28, wp);
        Obj_pos_set(wp, 0x200, 0, 0);
        if (!(ctl->flags_0 & 0x10))
        {
            if (track != 0)
            {
                ctl->flags_0 |= 0x80;
            }
            else if (ctl->timer_4 < 0)
            {
                ctl->flags_0 &= ~0x80;
                if ((sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) > 0)
                {
                    ctl->flags_0 |= 0x41;
                }
                else
                {
                    ctl->flags_0 |= 0x21;
                }
            }
        }
        if (!(ctl->flags_0 & 0x80))
        {
            ctl->timer_4--;
        }
    }
    else
    {
        Search_Player_Reset(ctl->track_28);
        Obj_pos_set(wp, 0xC0, 0, 0);
        ctl->flags_0 &= ~0x80;
        if (ctl->random_2 & 1)
        {
            ctl->flags_0 |= 0x41;
        }
        else
        {
            ctl->flags_0 |= 0x21;
        }
    }
}

// Action 2: flies slower and turns until it faces the player again or time runs out.
void st05_plane_turn(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    if (wp->routine_2 == 0)
    {
        ctl->timer_4 = (ctl->random_2 & 0x1F) + 0x40;
        wp->routine_2++;
    }
    Obj_pos_set(wp, 0xC0, 0, 0);
    if (ctl->flags_0 & 8)
    {
        Search_Player(ctl->track_28, wp);
        if (st05_plane_facing_player(wp) != 0 || ctl->timer_4 == 0)
        {
            ctl->flags_0 = (ctl->flags_0 & ~0x60) | 1;
        }
    }
    else
    {
        Search_Player_Reset(ctl->track_28);
        if (ctl->timer_4 == 0)
        {
            ctl->timer_6 = 0x20;
            ctl->flags_0 = (ctl->flags_0 & ~0x60) | 0x19;
        }
    }
    ctl->timer_4--;
}

// Action 3, shot down: explodes and falls, breaking up.
void st05_plane_crash(ST05_PLANE *wp, ST05_PLANE_CTL *ctl)
{
    STCOM_FIXED_VECTOR vec;
    STCOM_SVECTOR pos;
    STCOM_EFFECT *fx;
    STAGE_OBJ *piece;

    switch (wp->routine_2)
    {
        case 0:
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0         = 5;
                fx->kind_2          = 0x80;
                fx->variant_3       = 0x41;
                fx->sprite.position = wp->position;
            }
            Sound_call2(0xA1, &wp->position);
            ctl->timer_4 = 0x78;
            ctl->rise_16 = 8;
            ctl->count_A = 0;
            ctl->flags_0 |= 4;
            Calc_local_vec(&vec, wp->rotation.y, 0x3C00, 0, 0);
            vec.x += wp->position_fixed.x;
            vec.z += wp->position_fixed.z;
            Obj_pos_adj_round(&vec, &pos);
            wp->routine_2 = (st05_plane_out_of_area(
                                 pos.x, pos.z, ((wp->rotation.y + 0x200) & 0xFFF) / 0x400) != 0)
                                ? 1
                                : 2;
            break;
        case 1:
            wp->rotation.y = (wp->rotation.y + 0x20) & 0xFFF;
            Obj_pos_set(wp, 0xC0, 0, 0);
            Calc_local_vec(&vec, wp->rotation.y, 0x3C00, 0, 0);
            vec.x += wp->position_fixed.x;
            vec.z += wp->position_fixed.z;
            Obj_pos_adj_round(&vec, &pos);
            if (st05_plane_out_of_area(pos.x, pos.z, ((wp->rotation.y + 0x200) & 0xFFF) / 0x400) ==
                0)
            {
                ctl->timer_4 = 0x78;
                ctl->flags_0 |= 8;
                wp->routine_2++;
            }
            else if (ctl->timer_4 <= 0)
            {
                ctl->timer_4  = 0;
                wp->routine_2 = 4;
            }
            else
            {
                ctl->timer_4--;
            }
            break;
        case 2:
            Obj_pos_set(wp, 0x100, 0, 0);
            Calc_local_vec(&vec, wp->rotation.y, 0x3C00, 0, 0);
            vec.x += wp->position_fixed.x;
            vec.z += wp->position_fixed.z;
            Obj_pos_adj_round(&vec, &pos);
            if (st05_plane_out_of_area(pos.x, pos.z, ((wp->rotation.y + 0x200) & 0xFFF) / 0x400) ==
                0)
            {
                if (Scr_height_calc(&pos, st05_plane_box, 0, 0xFFFF) >= -0x27F)
                {
                    ctl->count_A = 0;
                    ctl->flags_0 |= 0x400;
                    wp->routine_2++;
                    break;
                }
            }
            else
            {
                wp->rotation.y = (wp->rotation.y + 0x20) & 0xFFF;
                Obj_pos_set(wp, 0xC0, 0, 0);
            }
            if (ctl->timer_4 <= 0)
            {
                ctl->timer_4  = 0;
                wp->routine_2 = 4;
            }
            else
            {
                ctl->timer_4--;
            }
            break;
        case 3:
            if (ctl->count_A == 0xA)
            {
                ctl->rise_16 = 8;
            }
            if (ctl->count_A == 0x1E)
            {
                ctl->rise_16 = 0xC;
            }
            else if (ctl->count_A == 0x32)
            {
                ctl->rise_16 = 0x10;
            }
            if (ctl->count_A < 0x3C)
            {
                Obj_pos_set(wp, 0x100, 0, 0);
            }
            wp->position.y += ctl->rise_16;
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y >= -0xBF || (ctl->hit_18 & 0x1000) || ctl->ground_1C == 1)
            {
                ctl->timer_4 = 0;
                wp->routine_2++;
            }
            break;
        case 4:
            wp->position.y += ctl->rise_16;
            wp->position_fixed.y = wp->position.y << 16;
            if (ctl->timer_4 == 4)
            {
                wp->flags_0 &= ~2;
                piece = Open_EM_WORK();
                if (piece != NULL)
                {
                    piece->flags_0               = 1;
                    piece->kind_2                = 0;
                    piece->value_4               = 1;
                    piece->variant_3             = 1;
                    *(uint32 *)&piece->routine_0 = 0;
                    *(uint32 *)&piece->u_C       = 0;
                    piece->position              = wp->position;
                    piece->position_fixed.v.y -= 0xC8;
                    piece->position_fixed.v.x = piece->position.x << 16;
                    piece->position_fixed.v.y = piece->position.y << 16;
                    piece->position_fixed.v.z = piece->position.z << 16;
                    piece->rotation           = wp->rotation;
                    Obj_pos_set(piece, -0x300, -0x400, 0);
                }
                Obj_item_drop(wp, &wp->position);
            }
            if (!(ctl->timer_4 & 3))
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0           = 5;
                    fx->kind_2            = 0x80;
                    fx->variant_3         = 0x42;
                    fx->sprite.position.x = wp->position.x + (rand() & 0x3F);
                    fx->sprite.position.y = wp->position.y + (rand() & 0x3F);
                    fx->sprite.position.z = wp->position.z + (rand() & 0x3F);
                }
                Sound_call2(0xA1, &fx->sprite.position);
            }
            if (ctl->timer_4 == 9)
            {
                wp->routine_2++;
            }
            else
            {
                ctl->timer_4++;
            }
            break;
        case 5:
            ctl->flags_0 |= 1;
            break;
    }
    if (wp->routine_2 < 4)
    {
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0         = 1;
            fx->kind_2          = 0xB;
            fx->variant_3       = 3;
            fx->timer_E         = 0x14;
            fx->value_C         = 0;
            fx->value_D         = 0;
            fx->value_F         = 8;
            fx->sprite.pos_8[0] = wp->position.x;
            fx->sprite.pos_8[1] = wp->position.y;
            fx->sprite.pos_8[2] = wp->position.z;
            fx->routine_1       = ctl->random_2 & 0xF;
        }
    }
    ctl->count_A++;
}

void st05_plane_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st05_em05_01_move(ST05_ACTOR *wp)
{
    wp->scale.v.pad = 0x4210;
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    st05_em05_01_tbl[wp->routine_0](wp);
    if (wp->routine_1 != 0)
    {
        Solid_set(wp, 3, -1, 0);
    }
    else
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st05_em05_01_init(ST05_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = NULL;
    wp->data_10               = NULL;
    wp->velocity.v.x          = 0;
    wp->velocity.v.y          = 0;
    wp->position_fixed.x      = wp->position.x << 16;
    wp->position_fixed.y      = wp->position.y << 16;
    wp->position_fixed.z      = wp->position.z << 16;
    wp->scale.v.pad           = 0x4210;
    wp->position_fixed_prev.x = wp->position_fixed.x;
    wp->position_fixed_prev.y = wp->position_fixed.y;
    wp->position_fixed_prev.z = wp->position_fixed.z;
    wp->position_prev.x       = wp->position.x;
    wp->position_prev.y       = wp->position.y;
    wp->position_prev.z       = wp->position.z;
    wp->rotation_prev.x       = wp->rotation.x;
    wp->rotation_prev.y       = wp->rotation.y;
    wp->rotation_prev.z       = wp->rotation.z;
    wp->velocity.v.z          = 0;
    wp->accel_4C.x            = 0;
    wp->accel_4C.y            = 0;
    wp->accel_4C.z            = 0;
    wp->routine_1             = 0;
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
    wp->routine_0++;
}

void st05_em05_01_walk(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->u_E.b.byte_E, 0);
        wp->u_C.b.byte_D = 0;
    }
}

// The four-legged boss (5A4 slot): runs its routine (st05_boss_tbl), animates, registers its
// hit boxes, finds which area (st05_boss_zone_tbl) it and the player are in, and casts shadows.
void st05_boss_move(ST05_BOSS *wp)
{
    STCOM_PL_WORK *pl;
    ST05_BOSS_CTL *ctl;
    STCOM_SVECTOR pos;
    sint16 i;

    pl                      = &Player_work;
    ctl                     = &wp->ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    for (i = 0; i < 14; i++)
    {
        wp->joint_180[i].pad = 0x4210;
    }
    ctl->random_2 = rand();
    ctl->dist_E0  = SquareRoot0(wp->dist_80);
    st05_boss_tbl[wp->routine_0](wp);
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else if (ctl->flags_0 & 0x10)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->anim_AC, wp->frame_A4);
    }
    if (ctl->flags_0 & 8)
    {
        st05_boss_atari_set(wp);
    }
    for (i = 0; i < 16; i++)
    {
        if ((pl->position.x >> 9) >= st05_boss_zone_tbl[i][0] &&
            (pl->position.x >> 9) < st05_boss_zone_tbl[i][2] &&
            (pl->position.z >> 9) >= st05_boss_zone_tbl[i][1] &&
            (pl->position.z >> 9) < st05_boss_zone_tbl[i][3])
        {
            break;
        }
    }
    ctl->pl_zone_EC = i;
    for (i = 0; i < 4; i++)
    {
        if ((wp->position.x >> 9) >= st05_boss_zone_tbl[i][0] &&
            (wp->position.x >> 9) < st05_boss_zone_tbl[i][2] &&
            (wp->position.z >> 9) >= st05_boss_zone_tbl[i][1] &&
            (wp->position.z >> 9) < st05_boss_zone_tbl[i][3])
        {
            break;
        }
    }
    if (i == 4)
    {
        i = 3;
    }
    ctl->spot_next_ED = i;
    if (ctl->flags_0 & 0x100)
    {
        pos = wp->joint_180[0];
        pos.y += 0x1E0;
        Pos_Shadow_Trans(&pos, 0x12C, 0x200, 0);
    }
    if (ctl->flags_0 & 0x80)
    {
        for (i = 3; i < 13; i += 3)
        {
            pos = wp->joint_180[i];
            pos.y += 0xA0;
            Pos_Shadow_Trans(&pos, 0xC8, 0x155, wp->rotation.y);
        }
    }
}

// Routine 0: life from its parameters (Work_5A4_param_tbl), its model; variant 0 fights,
// variants 1 and 2 play a scene (routine 3).
void st05_boss_init(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint16 i;

    wp->flags_0 |= 2;
    ctl            = &wp->ctl;
    wp->rotation.x = 0;
    if (wp->variant_3 == 0)
    {
        wp->rotation.y = (wp->u_C.b.byte_C << 9) & 0xE00;
    }
    wp->rotation.z = 0;
    wp->value_64   = 0;
    wp->u_C.b.byte_C &= 0xF0;
    if (wp->variant_3 == 1)
    {
        Model_work_init2(wp, 0);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->scale.words[0]       = 0x4000400;
    wp->scale.words[1]       = 0x400;
    ctl->flags_0             = 0x19E;
    *(sint32 *)&ctl->timer_4 = 0;
    *(sint32 *)&ctl->power_8 = 0;
    for (i = 0; i < 9; i++)
    {
        ctl->hit_10[i].hit_0   = 0;
        ctl->hit_10[i].value_4 = 0;
    }
    Search_Player_Init(ctl->track_A0, 0xA, -0x1F4);
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Work_5A4_param_tbl[wp->kind_2]->life_8 << 6;
    wp->box_78                               = (sint32)st05_boss_box;
    switch (wp->variant_3)
    {
        case 0:
            wp->routine_0             = 1;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            break;
        case 1:
            wp->routine_0             = 3;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            break;
        case 2:
            wp->routine_0             = 3;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            break;
    }
    EM_Char_Set(wp, 0, 0);
    for (i = 0; i < 14; i++)
    {
        wp->joint_180[i].pad = 0x4210;
    }
    wp->scale.v.pad   = 0;
    ctl->spot_next_ED = 1;
    ctl->spot_no_EE   = 1;
    ctl->lob_no_EB    = 0;
    ctl->volley_no_EA = 0;
    ctl->timer_4      = 0xF;
}

// Routine 1: keeps the life gauge up when close, takes hits, runs its action
// (st05_boss_action_tbl) and picks the next one when it ends (st05_boss_action_next); solid.
void st05_boss_main(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint32 i;

    if (wp->ctl.dist_E0 < 0x1801)
    {
        Gauge_life_keep();
    }
    if (wp->ctl.flags_0 & 2)
    {
        st05_boss_damage(wp);
    }
    st05_boss_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        st05_boss_action_next(wp);
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
    }
    if (wp->ctl.timer_A != 0)
    {
        wp->ctl.timer_A--;
    }
    Solid_set(wp, 1, 0, 0x1000008);
    ctl = &wp->ctl;
    for (i = 8; i >= 0; i--)
    {
        ctl->hit_10[i].hit_0 = 0;
    }
}

void st05_boss_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

// Routine 3, in scenes: steps set by the scene (rising, landing, dropping in from above).
void st05_boss_scene(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint16 i;

    ctl = &wp->ctl;
    switch (wp->routine_1)
    {
        case 0:
            break;
        case 1:
            wp->anim_AC = 0x10;
            if (wp->frame_A4 == 4)
            {
                ctl->timer_4 = 0x78;
                ctl->flags_0 &= ~0x10;
                wp->routine_1++;
            }
            break;
        case 2:
            if (ctl->timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            if (--ctl->timer_4 == 2)
            {
                ctl->flags_0 |= 0x10;
            }
            if (ctl->timer_4 == 0)
            {
                wp->vel_xy_44.half[1] = -0x1000;
                wp->routine_1++;
            }
            wp->rotation.y = (wp->rotation.y + 6) & 0xFFF;
            break;
        case 3:
            wp->anim_AC = 0x11;
            wp->vel_xy_44.half[1] += 0x80;
            Obj_pos_set(wp, 0, wp->vel_xy_44.half[1], 0);
            wp->position_fixed.v.y = wp->position.y << 16;
            if (wp->routine_2 != 0)
            {
                for (i = 0; i < 14; i++)
                {
                    wp->joint_180[i].pad = 0x2108;
                }
            }
            break;
        case 4:
            ctl->flags_0           = (ctl->flags_0 & ~0x180) | 0x10;
            wp->position.x         = 0x800;
            wp->position.y         = -1;
            wp->position.z         = 0x2A00;
            wp->vel_xy_44.half[1]  = -0x1400;
            wp->anim_prev_AD       = 0;
            wp->rotation.y         = 0;
            wp->routine_1          = 3;
            wp->position_fixed.v.x = wp->position.x << 16;
            wp->position_fixed.v.y = wp->position.y << 16;
            wp->position_fixed.v.z = wp->position.z << 16;
            break;
        case 5:
            ctl->flags_0 |= 0x180;
            wp->position.x         = 0x400;
            wp->position.y         = -0x2800;
            wp->position.z         = 0x2100;
            wp->anim_prev_AD       = 0;
            wp->vel_xy_44.half[1]  = 0;
            wp->routine_1          = 3;
            wp->routine_2          = 1;
            wp->position_fixed.v.x = wp->position.x << 16;
            wp->position_fixed.v.y = wp->position.y << 16;
            wp->position_fixed.v.z = wp->position.z << 16;
            for (i = 0; i < 14; i++)
            {
                wp->joint_180[i].pad = 0x2108;
            }
            break;
        case 6:
            wp->vel_xy_44.half[1] += 0x80;
            Obj_pos_set(wp, 0, wp->vel_xy_44.half[1], 0);
            if (wp->position.y >= 0)
            {
                wp->position.y        = -1;
                wp->vel_z_48.half[0]  = 0;
                wp->vel_xy_44.half[1] = 0;
                wp->vel_xy_44.half[0] = 0;
                wp->anim_AC           = 0x13;
                wp->routine_1         = 0;
                st05_boss_step_fx(wp);
            }
            wp->position_fixed.v.y = wp->position.y << 16;
            break;
        case 7:
            ctl->flags_0 &= ~0x180;
            wp->routine_1 = 0;
            break;
    }
}

// Action 0: waits out its timer, then watches.
void st05_boss_wait(ST05_BOSS *wp)
{
    sint16 temp_v0;

    temp_v0 = wp->ctl.timer_4;
    if (temp_v0 != 0)
    {
        wp->ctl.timer_4 = temp_v0 - 1;
        return;
    }
    wp->routine_1 = 1;
}

// Action 1: watches the player; moves to another spot (st05_boss_spot_pick) or picks an attack
// by distance (st05_boss_attack_pick); below half life it heads for the middle spot.
void st05_boss_watch(ST05_BOSS *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (--wp->ctl.timer_4 <= 0)
            {
                wp->anim_AC = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            wp->routine_2++;
            wp->ctl.timer_4 = 0x96;
            wp->ctl.power_8 = 0;
            break;
        case 2:
            if (wp->ctl.flags_0 & 0x200)
            {
                if (wp->ctl.spot_next_ED != 1)
                {
                    wp->ctl.spot_no_EE = 1;
                    wp->ctl.flags_0   |= 1;
                    break;
                }
            }
            else if (st05_boss_spot_pick(wp))
            {
                wp->ctl.flags_0 |= 1;
                break;
            }
            else if (--wp->ctl.timer_4 <= 0)
            {
                wp->ctl.spot_no_EE = 1;
                wp->ctl.flags_0   |= 1;
                break;
            }
            st05_boss_attack_pick(wp);
            break;
    }
}

void st05_obj_nop_1b52c(void)
{
}

// Action 3: turns, runs across to its spot (sound 0xCB) and turns to face the player.
void st05_boss_dash(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    STCOM_PL_WORK *pl;
    sint32 side;
    uint16 angle;
    sint16 diff;
    uint16 rot;
    uint16 turn;

    ctl = &wp->ctl;
    pl  = &Player_work;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 2;
                break;
            case 1:
                wp->anim_AC = 3;
                Sound_call2(0xCB, &wp->position);
                break;
            case 3:
                wp->anim_AC = 4;
                break;
        }
        return;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->rotation.y = (wp->ctl.timer_4 * wp->ctl.target_C0.pad +
                              (14 - wp->ctl.timer_4) * wp->ctl.home_B8.pad) /
                             14;
            wp->ctl.timer_4++;
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_2++;
                wp->routine_3   = 0;
                wp->rotation.y  = wp->ctl.target_C0.pad;
                wp->ctl.timer_4 = st05_boss_spot_tbl[wp->ctl.spot_no_EE].pad +
                                  st05_boss_spot_tbl[wp->ctl.spot_next_ED].pad;
            }
            break;
        case 1:
            if (wp->ctl.timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            wp->vel_xy_44.half[0] = 0x400;
            Obj_pos_set(wp, 0x400, 0, 0);
            if (--wp->ctl.timer_4 == 0)
            {
                wp->vel_xy_44.half[0] = 0;
                wp->position          = st05_boss_spot_tbl[wp->ctl.spot_no_EE];
                Player_work.view_pos  = pl->position;
                wp->view_pos_C4       = wp->position;
                wp->ctl.size_C8.x     = 2;
                wp->ctl.size_C8.y     = 9;
                wp->ctl.size_C8.z     = 4;
                side                  = View_check_center(wp, pl, &wp->ctl.size_C8,
                                                          &wp->ctl.out_D0);
                angle = (Calc_degree2(&wp->position, &pl->position) + 0x1000) & 0xFFF;
                if (side & 1)
                {
                    // The two one-pass loops order the rotation load first and give it
                    // retail's register (loop depth weights its references).
                    wp->ctl.turn_sign_EF = -1;
                    do
                    {
                        rot = wp->rotation.y;
                    } while (0);
                    turn = angle - 0x1000;
                    do
                    {
                        diff = rot - turn;
                    } while (0);
                }
                else
                {
                    wp->ctl.turn_sign_EF = 1;
                    diff                 = angle - ((uint16)wp->rotation.y - 0x1000);
                }
                ctl->timer_4 = (diff & 0xFFF) / 64;
                wp->routine_2++;
            }
            break;
        case 2:
            if (wp->ctl.timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            wp->rotation.y = (wp->rotation.y + wp->ctl.turn_sign_EF * 64) & 0xFFF;
            if (--wp->ctl.timer_4 <= 0)
            {
                wp->routine_3 = 0;
                wp->routine_2++;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

void st05_obj_nop_1b8f0(void)
{
}

// Action 5: jumps to its target spot (sound 0xC9), landing with a quake (sound 0xCA).
void st05_boss_jump(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint16 steps;
    sint16 from;
    sint16 to;

    ctl = &wp->ctl;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 0x10;
                break;
            case 1:
                wp->anim_AC = 0x11;
                Sound_call2(0xC9, &wp->position);
                break;
            case 2:
                wp->anim_AC = 0x12;
                break;
        }
    }
    else
    {
        switch (wp->routine_2)
        {
            case 0:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->routine_2++;
                    wp->routine_3 = 0;
                    wp->jump_74   = 1;
                    if (wp->ctl.attack_E8 == 0)
                    {
                        wp->vel_xy_44.half[1] = -0x700;
                    }
                    else
                    {
                        wp->vel_xy_44.half[1] = -0xE00;
                    }
                    ctl->timer_4 = 0;
                }
                break;
            case 1:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->routine_2++;
                    wp->routine_3 = 0;
                }
                break;
            case 3:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->ctl.flags_0 |= 1;
                }
                break;
        }
    }
    if (wp->jump_74 != 0)
    {
        if (ctl->attack_E8 == 0)
        {
            steps = 0x1C;
        }
        else
        {
            steps = 0x38;
        }
        wp->vel_xy_44.half[1] += 0x80;
        Obj_pos_set(wp, 0, wp->vel_xy_44.half[1], 0);
        wp->position.x =
            (ctl->timer_4 * ctl->target_C0.x + (steps - ctl->timer_4) * ctl->home_B8.x) / steps;
        wp->position.z =
            (ctl->timer_4 * ctl->target_C0.z + (steps - ctl->timer_4) * ctl->home_B8.z) / steps;
        from = ctl->home_B8.pad;
        to   = ctl->target_C0.pad;
        if (to - ctl->home_B8.pad >= 0x800)
        {
            from += 0x1000;
        }
        else if (ctl->home_B8.pad - to >= 0x800)
        {
            to += 0x1000;
        }
        wp->rotation.y = (ctl->timer_4 * to + (steps - ctl->timer_4) * from) / steps;
        ctl->timer_4++;
        if (wp->position.y >= 0)
        {
            wp->position          = ctl->target_C0;
            wp->position.pad      = 0;
            wp->rotation.y        = ctl->target_C0.pad;
            ctl->home_B8          = ctl->target_C0;
            wp->routine_2         = 3;
            wp->vel_z_48.half[0]  = 0;
            wp->vel_xy_44.half[1] = 0;
            wp->vel_xy_44.half[0] = 0;
            wp->jump_74           = 0;
            wp->anim_AC           = 0x13;
            Sound_call2(0xCA, &wp->position);
            st05_boss_step_fx(wp);
            Swing_Camera2(0x1E, 0x400, 0x2800, &wp->position);
        }
        wp->position_fixed.v.x = wp->position.x << 16;
        wp->position_fixed.v.y = wp->position.y << 16;
        wp->position_fixed.v.z = wp->position.z << 16;
    }
}

// Action 6: fires a volley of shots (st05_boss_shot), turning to keep the player in front.
void st05_boss_volley(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 0x40;
                break;
            case 0xFF:
                wp->anim_AC = 0x42;
                break;
            default:
                wp->anim_AC = 0x41;
                break;
        }
    }
    else
    {
        switch (wp->routine_2)
        {
            case 0:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->routine_2++;
                    wp->routine_3 = 0;
                    if (wp->ctl.random_2 & 1)
                    {
                        if (wp->ctl.volley_no_EA != 3 && !(wp->ctl.flags_0 & 0x400))
                        {
                            wp->ctl.attack_E8   = 0;
                            wp->ctl.shot_num_E9 = 8;
                        }
                        else
                        {
                            ctl->attack_E8   = 2;
                            ctl->shot_num_E9 = 0x20;
                        }
                        ctl->volley_no_EA = (ctl->volley_no_EA + 1) & 3;
                    }
                    else
                    {
                        if (wp->ctl.lob_no_EB != 3 && !(wp->ctl.flags_0 & 0x400))
                        {
                            wp->ctl.attack_E8   = 1;
                            wp->ctl.shot_num_E9 = 4;
                        }
                        else
                        {
                            ctl->attack_E8   = 3;
                            ctl->shot_num_E9 = 8;
                        }
                        ctl->lob_no_EB = (ctl->lob_no_EB + 1) & 3;
                    }
                }
                break;
            case 0xFF:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->ctl.flags_0 |= 1;
                }
                break;
            default:
                if (ctl->attack_E8 == 2 || wp->step_ctl_A7 == -1)
                {
                    ctl->lob_angle_E6 = 0;
                    st05_boss_shot(wp);
                    if (wp->routine_2 < ctl->shot_num_E9)
                    {
                        wp->routine_2++;
                    }
                    else
                    {
                        wp->routine_2 = 0xFF;
                    }
                    wp->routine_3    = 0;
                    wp->anim_prev_AD = 0xFF;
                }
                break;
        }
    }
    st05_boss_turn_to_player(wp, 2, !(ctl->flags_0 & 0x400) ? 8 : 0x18);
}

// Action 7: sweeps a blast along the ground in front of it (st05_boss_sweep_step, sound 0xCF).
void st05_boss_sweep(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint32 turn;

    ctl = &wp->ctl;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 8;
                break;
            case 0xFF:
                wp->anim_AC = 0xA;
                break;
            case 1:
                Sound_call2(0xCF, &wp->position);
                // fall through
            default:
                wp->anim_AC = 9;
                break;
        }
    }
    else
    {
        switch (wp->routine_2)
        {
            case 0:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->routine_2++;
                    wp->routine_3   = 0;
                    wp->ctl.timer_4 = 0;
                    wp->ctl.flags_0 |= 0x40;
                }
                break;
            case 0xFF:
                if (wp->step_ctl_A7 == -1)
                {
                    wp->ctl.flags_0 |= 1;
                }
                break;
            default:
                wp->routine_2++;
                if (!(++ctl->timer_4 & 1))
                {
                    st05_boss_sweep_step(wp);
                    if (!(ctl->flags_0 & 0x40))
                    {
                        wp->routine_2 = 0xFF;
                        wp->routine_3 = 0;
                    }
                }
                break;
        }
    }
    turn = 6;
    if (!(ctl->flags_0 & 0x400))
    {
        turn = 2;
    }
    st05_boss_turn_to_player(wp, 2, turn);
}

// Action 8: lobs bombs around the player (st05_boss_lob_shot) for 0x3C frames.
void st05_boss_lob(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint32 turn;

    ctl = &wp->ctl;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        wp->anim_AC   = 0x43;
    }
    else
    {
        switch (wp->routine_2)
        {
            case 0:
                if (wp->frame_A4 == 0x10)
                {
                    wp->routine_2++;
                    wp->ctl.timer_4 = 0;
                }
                break;
            case 1:
                if (!(++wp->ctl.timer_4 & 3))
                {
                    st05_boss_lob_shot(wp);
                }
                if (wp->ctl.timer_4 >= 0x3D)
                {
                    wp->ctl.flags_0 |= 1;
                }
                break;
        }
    }
    turn = 0x10;
    if (!(ctl->flags_0 & 0x400))
    {
        turn = 4;
    }
    st05_boss_turn_to_player(wp, 2, turn);
}

// Action 9: spins faster and faster (sound 0xCD), moving about and firing, then stops.
void st05_boss_spin(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->routine_3 == 0)
    {
        wp->routine_3 = 1;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 2;
                break;
            case 1:
                wp->anim_AC = 3;
                Sound_call2(0xCC, &wp->position);
                break;
            case 3:
                wp->anim_AC = 4;
                break;
        }
        return;
    }
    switch (wp->routine_2)
    {
        case 0:
            if (wp->step_ctl_A7 == -1)
            {
                ctl->spot_no_EE = ctl->spot_next_ED;
                if (!(ctl->flags_0 & 0x400))
                {
                    ctl->timer_4     = 0x3C;
                    ctl->shot_num_E9 = ctl->random_2 & 3;
                }
                else
                {
                    ctl->timer_4     = 0x78;
                    ctl->shot_num_E9 = 0;
                }
                wp->turn_52   = 0;
                wp->routine_2 = 1;
                wp->routine_3 = 0;
            }
            break;
        case 1:
            if (ctl->timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            if (--ctl->timer_4 == 0)
            {
                wp->routine_2  = 2;
                ctl->attack_E8 = ctl->random_2 & 1;
                if (ctl->attack_E8 != 0)
                {
                    ctl->timer_4 = 0x70;
                }
                else
                {
                    ctl->timer_4 = 0x90;
                }
            }
            if ((st05_boss_turn_to_player(wp, 2, !(ctl->flags_0 & 0x400) ? 8 : 0x10) & 2) &&
                ctl->shot_num_E9 == 0)
            {
                ctl->timer_4   = 0x40;
                ctl->attack_E8 = 0;
                wp->routine_2  = 4;
            }
            break;
        case 2:
            if (ctl->timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            if (ctl->timer_4 % 10 == 0)
            {
                Sound_call2(0xCD, &wp->position);
            }
            if (ctl->timer_4-- == 0)
            {
                wp->vel_xy_44.half[0] = 0;
                wp->turn_52           = 0;
                wp->routine_2         = 3;
                wp->routine_3         = 0;
                break;
            }
            if (ctl->attack_E8 != 0)
            {
                if (wp->turn_52 < 0x80)
                {
                    wp->turn_52 += 4;
                }
                else
                {
                    if (!(ctl->flags_0 & 0x200))
                    {
                        wp->vel_xy_44.half[0] = ctl->random_2 & 0x3FF;
                    }
                    else
                    {
                        wp->vel_xy_44.half[0] = 0;
                    }
                    if (ctl->timer_4 >= 0x30 && ctl->dist_E0 >= 0x300)
                    {
                        ctl->lob_angle_E6 = 5;
                        st05_boss_shot(wp);
                    }
                }
            }
            else
            {
                if (wp->turn_52 < 0x40)
                {
                    wp->turn_52 += 2;
                }
                else
                {
                    if (!(ctl->flags_0 & 0x200))
                    {
                        wp->vel_xy_44.half[0] = ctl->random_2 & 0x1FF;
                    }
                    else
                    {
                        wp->vel_xy_44.half[0] = 0;
                    }
                    if (ctl->timer_4 >= 0x30 && ctl->timer_4 <= 0x50 && ctl->dist_E0 >= 0x300)
                    {
                        st05_boss_shot(wp);
                    }
                }
            }
            wp->rotation.y = (wp->rotation.y + wp->turn_52) & 0xFFF;
            Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                ctl->flags_0 |= 1;
            }
            break;
        case 4:
            if (ctl->timer_4 & 1)
            {
                st05_boss_step_fx(wp);
            }
            st05_boss_turn_to_player(wp, 2, !(ctl->flags_0 & 0x400) ? 0x10 : 0x20);
            if (ctl->timer_4-- != 0)
            {
                if ((ctl->timer_4 & 3) == 0)
                {
                    st05_boss_shot(wp);
                }
            }
            else
            {
                wp->vel_xy_44.half[0] = 0;
                wp->turn_52           = 0;
                wp->routine_2         = 3;
                wp->routine_3         = 0;
            }
            break;
    }
}

// Action 10: reels back after enough hits to its first leg.
void st05_boss_recoil(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2         = 1;
            wp->anim_AC           = 0x20;
            wp->vel_xy_44.half[0] = 0;
            wp->ctl.timer_4       = 0x1C;
            wp->ctl.power_8       = 0;
            wp->ctl.flags_0 &= ~4;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 5;
            }
            Obj_pos_set(wp, wp->vel_xy_44.half[0] * 8, 0, 0);
            Scr_collision_check(wp);
            wp->position.y         = Scr_height_check(wp);
            wp->position_fixed.v.y = wp->position.y << 16;
            if (((wp->position.y - wp->position_prev.y >= 0)
                     ? wp->position.y - wp->position_prev.y
                     : wp->position_prev.y - wp->position.y) > 0x20)
            {
                wp->position         = wp->position_prev;
                wp->position_fixed.v = wp->position_fixed_prev;
            }
            break;
    }
}

// Action 11: blows up joint by joint (st05_boss_die_joint_tbl) and sinks; sets scene flag 0x660
// and stops the music.
void st05_boss_die(ST05_BOSS *wp)
{
    STCOM_SVECTOR pos;
    STCOM_EFFECT *fx;
    uint8 joint;

    if (Player_work.life >= 0)
    {
        Sce_flag_on(0x660);
        Sound_seq_stop_all();
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->position           = st05_boss_spot_tbl[1];
            wp->position_fixed.v.x = wp->position.x << 16;
            wp->position_fixed.v.y = wp->position.y << 16;
            wp->position_fixed.v.z = wp->position.z << 16;
            wp->routine_2++;
            break;
        case 1:
            wp->anim_AC = 0x20;
            if (!(wp->routine_3 & 3))
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0                = 7;
                    fx->kind_2                 = 0x80;
                    fx->variant_3              = 2;
                    joint                      = st05_boss_die_joint_tbl[wp->routine_3 >> 2];
                    pos                        = wp->joint_180[joint];
                    fx->sprite.position        = pos;
                    wp->part_F8[joint].value_1 = -1;
                }
            }
            if (++wp->routine_3 >= 0x30)
            {
                wp->routine_3         = 0;
                wp->vel_xy_44.half[1] = 0;
                wp->routine_2++;
            }
            break;
        case 2:
            wp->vel_xy_44.half[1] += 0x80;
            Obj_pos_set(wp, 0, wp->vel_xy_44.half[1], 0);
            if (wp->joint_180[0].y >= -0x64)
            {
                wp->routine_2++;
            }
            break;
        case 3:
            pos   = wp->position;
            pos.y = -1;
            fx    = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0         = 7;
                fx->kind_2          = 0x80;
                fx->variant_3       = 0x24;
                fx->sprite.position = pos;
            }
            wp->routine_0             = 2;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            Ride_clear(wp);
            break;
    }
}

// Fires one shot (SHL kind 1, type 0 straight or 1 lobbed at the player), with a muzzle flash.
void st05_boss_shot(ST05_BOSS *wp)
{
    ST05_SHOT *shot;
    ST05_BOSS_CTL *ctl;
    ST05_PL_VIEW *pl;
    sint16 spread;
    sint32 angle;
    sint32 c;
    sint32 s;

    ctl  = &wp->ctl;
    pl   = &ST05_PL;
    shot = (ST05_SHOT *)Open_SHL_WORK();
    if (shot == NULL)
    {
        return;
    }
    shot->flags_0 = 3;
    shot->kind_2  = 1;
    shot->value_4 = 0;
    shot->type_F  = wp->ctl.attack_E8 & 1;
    if (shot->type_F == 0)
    {
        if (!(wp->ctl.attack_E8 & 2))
        {
            spread = (wp->ctl.random_2 & 0x1F) - 0x10;
        }
        else
        {
            spread = (wp->ctl.random_2 & 0x7F) - 0x40;
        }
    }
    else
    {
        spread = 0;
    }
    angle             = spread + 0x800;
    c                 = rcos(wp->rotation.y + angle);
    s                 = rsin(wp->rotation.y + angle);
    wp->view_pos_C4.x = wp->position.x + ((uint32)(s * ctl->dist_E0) >> 12);
    if (shot->type_F == 1)
    {
        wp->view_pos_C4.y = pl->joint_3A8[0].y + 0x50;
    }
    else
    {
        wp->view_pos_C4.y = pl->joint_3A8[0].y;
    }
    wp->view_pos_C4.z = wp->position.z + ((uint32)(c * ctl->dist_E0) >> 12);
    if (shot->type_F == 1)
    {
        shot->position_fixed.x = wp->joint_180[0].x + ((s * 3) >> 5);
        shot->position_fixed.y = wp->joint_180[0].y - 0x3C;
        shot->position_fixed.z = wp->joint_180[0].z + ((c * 3) >> 5);
    }
    else
    {
        shot->position_fixed.x = wp->joint_180[0].x + (s >> 4);
        shot->position_fixed.y = wp->joint_180[0].y + 0x100;
        shot->position_fixed.z = wp->joint_180[0].z + (c >> 4);
    }
    shot->position_fixed.x <<= 16;
    shot->position_fixed.y <<= 16;
    shot->position_fixed.z <<= 16;
    Obj_pos_adj_round(&shot->position_fixed, &shot->position);
    pl->view_pos.x = wp->view_pos_C4.x;
    pl->view_pos.y = wp->view_pos_C4.y;
    pl->view_pos.z = wp->view_pos_C4.z;
    if (shot->type_F != 0)
    {
        Obj_arc_vel_set_std(shot, pl, (ctl->attack_E8 & 2) ? 0x78 : 0x28, ctl->lob_angle_E6 << 9);
        Sound_call2(0xCE, &wp->position);
    }
    else
    {
        Obj_target_vel_set(shot, &pl->view_pos, (ctl->attack_E8 & 2) ? 0x80 : 0x60);
        Sound_call2(0xE3, &wp->position);
    }
    st05_boss_muzzle_fx(shot, ctl->attack_E8 & 1);
}

// Moves the sweeping blast one step out; it ends past the player or on a wall, and damages map
// objects it meets.
void st05_boss_sweep_step(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    STCOM_EFFECT *fx;
    STCOM_SVECTOR pos;
    sint32 work; // the cosine, then the sprite's address (one variable, as in retail)
    sint32 hit;

    work = 0;
    fx   = Open_EFFECT_WORK();
    ctl  = &wp->ctl;
    if (fx != NULL)
    {
        fx->flags_0   = 7;
        fx->kind_2    = 0x80;
        fx->variant_3 = 0xFE;
        work          = rcos(wp->rotation.y + 0x800);
        pos.x = wp->position.x + ((rsin(wp->rotation.y + 0x800) * (wp->routine_2 + 4)) >> 6);
        pos.y = -1;
        pos.z = wp->position.z + ((work * (wp->routine_2 + 4)) >> 6);
        work  = (sint32)&fx->sprite;
        ((STCOM_SPRITE *)work)->position = pos;
    }
    if (Calc_distance(&wp->position, &((STCOM_SPRITE *)work)->position) > wp->ctl.dist_E0 + 0x200 &&
        wp->routine_2 >= 0x3D)
    {
        wp->ctl.flags_0 &= ~0x40;
    }
    hit = Scr_line_calc(&((STCOM_SPRITE *)work)->position, &((STCOM_SPRITE *)work)->position, NULL,
                        0xFFFF);
    if (hit != 0)
    {
        if ((sint16)Map_obj_hit_life((void *)hit) != 0)
        {
            Map_obj_hit_damage(hit, 0x190);
            ctl->flags_0 &= ~0x40;
        }
        else if (Scr_height_calc(&((STCOM_SPRITE *)work)->position, NULL, 0, fx->reserved01) <
                 -0x80)
        {
            ctl->flags_0 &= ~0x40;
        }
    }
}

// Lobs one bomb (SHL kind 1) to a random point near the player (sound 0xCE).
void st05_boss_lob_shot(ST05_BOSS *wp)
{
    STAGE_10C *obj;
    sint32 angle;
    sint32 c;
    uint16 r;

    obj = Open_SHL_WORK();
    if (obj != NULL)
    {
        obj->flags_0       = 3;
        obj->kind_2        = 1;
        obj->reserved04[0] = 0;
        obj->value_F       = 1;
        r                  = wp->ctl.random_2;
        angle              = r & 0xFFF;
        c                  = rcos(angle);
        wp->view_pos_C4.x =
            STAGE_PL.position.x + ((rsin(angle) * (((uint16)(r << 2) >> 6) + 0x80)) >> 12);
        wp->view_pos_C4.y = STAGE_PL.position.y;
        wp->view_pos_C4.z = STAGE_PL.position.z + ((c * (((uint16)(r << 2) >> 6) + 0x80)) >> 12);
        obj->position_fixed.v.x = wp->joint_180[0].x;
        obj->position_fixed.v.y = wp->joint_180[0].y - 0x104;
        obj->position_fixed.v.z = wp->joint_180[0].z;
        obj->position_fixed.v.x <<= 16;
        obj->position_fixed.v.y <<= 16;
        obj->position_fixed.v.z <<= 16;
        Obj_pos_adj_round(&obj->position_fixed.v, &obj->position);
        STAGE_PL.view_pos.x = wp->view_pos_C4.x;
        STAGE_PL.view_pos.y = wp->view_pos_C4.y;
        STAGE_PL.view_pos.z = wp->view_pos_C4.z;
        Obj_arc_vel_set_std(obj, &Player_work, 0x32, 0);
        Sound_call2(0xCE, &wp->position);
    }
}

// Kicks up an effect (kind 0x83) at each of its four feet.
void st05_boss_step_fx(ST05_BOSS *wp)
{
    STCOM_EFFECT *fx;
    sint16 i;

    for (i = 0; i < 4; i++)
    {
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0         = 3;
            fx->reserved04[0]   = 0;
            fx->variant_3       = 3;
            fx->kind_2          = 0x83;
            fx->sprite.pos_8[0] = wp->joint_180[(i + 1) * 3].x;
            fx->sprite.pos_8[1] = -0x14;
            fx->sprite.pos_8[2] = wp->joint_180[(i + 1) * 3].z;
        }
    }
}

// Opens the muzzle effect of a shot (kind 0x84, or 0x83 when `big`).
void st05_boss_muzzle_fx(ST05_SHOT *wp, uint8 big)
{
    STCOM_EFFECT *fx;

    fx = Open_EFFECT_WORK();
    if (fx != NULL)
    {
        if (big == 0)
        {
            fx->flags_0       = 1;
            fx->kind_2        = 0x84;
            fx->variant_3     = 1;
            fx->reserved04[0] = 0;
            fx->value_C       = 0x20;
        }
        else
        {
            fx->flags_0       = 1;
            fx->kind_2        = 0x83;
            fx->reserved04[0] = 0;
            fx->variant_3     = 3;
        }
        fx->sprite.pos_8[0] = wp->position.x;
        fx->sprite.pos_8[1] = wp->position.y;
        fx->sprite.pos_8[2] = wp->position.z;
    }
}

// Turns by `turn` toward the player unless the player is within `width` in front; returns
// View_check_center's sides (bit 1: in front).
sint32 st05_boss_turn_to_player(ST05_BOSS *wp, sint16 width, sint32 turn)
{
    sint32 side;

    ST05_PL.view_pos  = ST05_PL.joint_3A8[0];
    wp->view_pos_C4   = wp->joint_180[0];
    wp->ctl.size_C8.y = 9;
    wp->ctl.size_C8.x = width;
    wp->ctl.size_C8.z = 4;
    side              = View_check_center(wp, &Player_work, &wp->ctl.size_C8, &wp->ctl.out_D0);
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

// Picks the next action when one ends: after watching, moves to its new spot (dash or jump);
// after a move, watches; after a recoil, dies at 0 life or moves on.
void st05_boss_action_next(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    STCOM_PL_WORK *pl;
    sint16 angle;

    ctl             = &wp->ctl;
    pl              = &Player_work;
    wp->ctl.timer_4 = 0;
    switch (wp->routine_1)
    {
        case 1:
            if (ctl->spot_next_ED != ctl->spot_no_EE)
            {
                angle = (ctl->spot_next_ED - ctl->spot_no_EE + 4) << 10;
                if (ctl->spot_no_EE == 3)
                {
                    angle += 0x800;
                }
                angle &= 0xFFF;
                if (angle - (wp->rotation.y - 0x1000) < ST05_ABS(angle - wp->rotation.y))
                {
                    angle += 0x1000;
                }
                ctl->home_B8       = wp->position;
                ctl->target_C0     = st05_boss_spot_tbl[ctl->spot_next_ED];
                ctl->home_B8.pad   = wp->rotation.y;
                ctl->target_C0.pad = angle;
                if (wp->position.x == st05_boss_spot_tbl[ctl->spot_next_ED].x &&
                    wp->position.z == st05_boss_spot_tbl[ctl->spot_next_ED].z)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1  = 5;
                    ctl->attack_E8 = 0;
                    ctl->flags_0  |= 0x40;
                }
            }
            break;
        case 5:
            if (ctl->flags_0 & 0x40)
            {
                wp->routine_1 = 3;
                ctl->flags_0 &= ~0x40;
            }
            else
            {
                wp->routine_1 = 1;
                ctl->timer_4  = 0x1E;
            }
            break;
        case 3:
            ctl->timer_4 = 0xA;
            st05_boss_attack_pick(wp);
            break;
        case 6:
            wp->routine_1 = 1;
            ctl->timer_4  = 0xF;
            break;
        case 7:
            wp->routine_1 = 1;
            ctl->timer_4  = 0x1E;
            break;
        case 8:
            wp->routine_1 = 1;
            ctl->timer_4  = 0x5A;
            break;
        case 9:
            if ((ctl->flags_0 & 0x200) && wp->position.x == st05_boss_spot_tbl[1].x &&
                wp->position.z == st05_boss_spot_tbl[1].z)
            {
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                ctl->timer_4              = 0xA;
                break;
            }
            ctl->home_B8       = wp->position;
            ctl->target_C0     = st05_boss_spot_tbl[ctl->spot_no_EE];
            angle              = Calc_degree2(&ctl->target_C0, &pl->position);
            ctl->home_B8.pad   = wp->rotation.y;
            ctl->target_C0.pad = angle;
            ctl->attack_E8     = 0;
            wp->routine_1      = 5;
            break;
        case 10:
            ctl->flags_0 &= ~0x40;
            if (wp->life_6E <= 0)
            {
                ctl->flags_0 &= ~0x80;
                wp->routine_1             = 0xB;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (ctl->spot_next_ED == ctl->spot_no_EE)
            {
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                ctl->timer_4              = 1;
                break;
            }
            ctl->home_B8       = wp->position;
            ctl->target_C0     = st05_boss_spot_tbl[ctl->spot_next_ED];
            angle              = Calc_degree2(&ctl->target_C0, &pl->position);
            ctl->home_B8.pad   = wp->rotation.y;
            ctl->target_C0.pad = angle;
            ctl->attack_E8     = 0;
            wp->routine_1      = 5;
            break;
    }
}

// Picks the spot to move to by the area the player is in; returns 1 if it should move.
sint32 st05_boss_spot_pick(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint32 found;
    sint32 r;
    sint32 r2;
    uint8 from;
    uint8 to;

    found = 0;
    ctl   = &wp->ctl;
    from  = wp->ctl.spot_next_ED;
    to    = wp->ctl.pl_zone_EC;
    r     = wp->ctl.random_2 & 3;
    r2    = r;
    switch (from)
    {
        case 0:
            if (to == 1 || to == 5 || to == 8 || (to == 4 && r == 0))
            {
                ctl->spot_no_EE = 1;
                found           = 1;
            }
            break;
        case 1:
            if (to == 0 || (to == 4 && r == 0))
            {
                wp->ctl.spot_no_EE = 0;
                found              = 1;
            }
            else if (to == 2 || (to == 5 && r2 == 0))
            {
                ctl->spot_no_EE = 2;
                found           = 1;
            }
            else if (to == 3 || to == 0xE || (to == 8 && r2 == 0))
            {
                ctl->spot_no_EE = 3;
                found           = 1;
            }
            break;
        case 2:
            if (to == 1 || to == 4 || to == 8 || (to == 5 && r == 0))
            {
                ctl->spot_no_EE = 1;
                found           = 1;
            }
            break;
        case 3:
            if (to == 1 || to == 4 || to == 5 || (to == 8 && r == 0))
            {
                ctl->spot_no_EE = 1;
                found           = 1;
            }
            break;
    }
    return found;
}

// Picks an attack by distance at random (st05_boss_attack_tbl), turning to the player first.
void st05_boss_attack_pick(ST05_BOSS *wp)
{
    STCOM_PL_WORK *pl;
    sint32 range;

    pl    = &Player_work;
    range = (sint32)(wp->ctl.dist_E0 << 6) >> 16;
    if (range >= 6)
    {
        wp->routine_1 = 1;
        return;
    }
    wp->routine_1             = st05_boss_attack_tbl[range][wp->ctl.random_2 & 3];
    *(uint16 *)&wp->routine_2 = 0;
    if (wp->routine_1 != 9 && !(st05_boss_turn_to_player(wp, 9, 0) & 2))
    {
        wp->ctl.home_B8           = wp->position;
        wp->ctl.target_C0         = st05_boss_spot_tbl[wp->ctl.spot_no_EE];
        wp->ctl.target_C0.pad     = Calc_degree2(&wp->ctl.target_C0, &pl->position);
        wp->ctl.attack_E8         = 0;
        wp->routine_1             = 5;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.home_B8.pad       = wp->rotation.y;
    }
}

// Registers nine hit boxes: two per leg and one at the front.
sint32 st05_boss_atari_set(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint16 i;

    ctl             = &wp->ctl;
    wp->ctl.power_8 = Work_5A4_param_tbl[wp->kind_2]->life_A[0];
    for (i = 0; i < 8; i++)
    {
        if (i < 4)
        {
            ctl->hit_pos_B0 = wp->joint_180[(i + 1) * 3];
        }
        else
        {
            ctl->hit_pos_B0 = wp->joint_180[(i - 4) * 3 + 2];
        }
        Set_Atari(&ctl->hit_pos_B0, 0xC8, 0, 0x8000, wp->work_id_1, &ctl->hit_10[i],
                  ctl->power_8 | 0x4880000, 0x800000, 0);
    }
    ctl->hit_pos_B0 = wp->joint_180[0];
    ctl->hit_pos_B0.x += rsin(wp->rotation.y + 0x800) >> 5;
    ctl->hit_pos_B0.z += rcos(wp->rotation.y + 0x800) >> 5;
    Set_Atari(&ctl->hit_pos_B0, 0xC8, 0, 0x8000, wp->work_id_1, &ctl->hit_10[8],
              ctl->power_8 | 0x4880000, 0x800000, 0);
    return 1;
}

// Takes hits off its life (flashing the leg hit); at 0 it dies in the middle spot (elsewhere it
// keeps 1 life); hits on its first leg build up to a recoil, and life thresholds raise its pace.
sint32 st05_boss_damage(ST05_BOSS *wp)
{
    ST05_BOSS_CTL *ctl;
    sint32 total;
    sint32 hit;
    sint16 i;

    total            = 0;
    wp->life_prev_B2 = wp->life_6E;
    ctl              = &wp->ctl;
    if (wp->routine_1 != 3)
    {
        for (i = 0; i < 4; i++)
        {
            hit = ctl->hit_10[i].hit_0 & 0xFFFFFF;
            if (hit != 0 && (ctl->hit_10[i].hit_0 & 0x18000000))
            {
                wp->life_6E -= hit;
                wp->joint_180[i * 3 + 1].pad = 0x7FFF;
                wp->joint_180[i * 3 + 2].pad = 0x7FFF;
                wp->joint_180[i * 3 + 3].pad = 0x7FFF;
                if (i == 0)
                {
                    total += hit;
                    Sound_call2(0xA2, &wp->position);
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
        }
        for (i = 4; i < 8; i++)
        {
            hit = ctl->hit_10[i].hit_0 & 0xFFFFFF;
            if (hit != 0 && (ctl->hit_10[i].hit_0 & 0x18000000))
            {
                wp->life_6E -= hit;
                wp->joint_180[(i - 4) * 3 + 1].pad = 0x7FFF;
                wp->joint_180[(i - 4) * 3 + 2].pad = 0x7FFF;
                wp->joint_180[(i - 4) * 3 + 3].pad = 0x7FFF;
                if (i == 4)
                {
                    total += hit;
                    Sound_call2(0xA2, &wp->position);
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
        }
        hit = ctl->hit_10[8].hit_0 & 0xFFFFFF;
        if (hit != 0 && (ctl->hit_10[8].hit_0 & 0x18000000))
        {
            wp->joint_180[0].pad  = 0x7FFF;
            wp->joint_180[13].pad = 0x7FFF;
            wp->life_6E -= hit;
            Sound_call2(0xA0, &wp->position);
        }
        if (wp->jump_74 == 1)
        {
            total = 0;
        }
    }
    else
    {
        for (i = 0; i < 9; i++)
        {
            hit = ctl->hit_10[i].hit_0 & 0xFFFFFF;
            if (hit != 0 && (ctl->hit_10[i].hit_0 & 0x18000000))
            {
                Sound_call2(0xA3, &wp->position);
            }
        }
    }
    if (wp->life_prev_B2 != wp->life_6E)
    {
        if (wp->life_6E <= 0)
        {
            if (ctl->spot_next_ED == 1)
            {
                ctl->flags_0              = (ctl->flags_0 | 4) & ~0x82;
                wp->routine_1             = 0xB;
                *(uint16 *)&wp->routine_2 = 0;
                return 1;
            }
            wp->life_6E = 1;
        }
        if (ctl->flags_0 & 4)
        {
            ctl->timer_A += total;
            if (ctl->timer_A >= Work_5A4_param_tbl[wp->kind_2]->limit_9 * 4)
            {
                wp->routine_1             = 0xA;
                *(uint16 *)&wp->routine_2 = 0;
                ctl->timer_A              = 0;
            }
        }
        if (wp->life_6E <= Work_5A4_param_tbl[wp->kind_2]->life_A[1] << 6)
        {
            ctl->flags_0 |= 0x200;
        }
        if (wp->life_6E <= Work_5A4_param_tbl[wp->kind_2]->life_A[2] << 6)
        {
            ctl->flags_0 |= 0x400;
        }
    }
    return 1;
}

void st05_w5a4_09_05_move(ST05_HOLDER *wp)
{
    st05_w5a4_09_05_tbl[wp->routine_0](wp);
    if ((wp->flags_0 & 2) && wp->value_524 != 0)
    {
        Model_Shadow_Trans(wp, 0x20, 0x200, 0);
    }
}

void st05_w5a4_09_05_init(ST05_HOLDER *wp)
{
    sint16 i;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    wp->rotation.y       = wp->u_C.b.byte_C * 16;
    st05_w5a4_09_05_face = 0;
    Model_work_init(wp, NULL);
    wp->scale.words[0]     = 0x2000200;
    wp->scale.words[1]     = 0x200;
    wp->scale.v.pad        = 0x4210;
    wp->box_78             = 0;
    wp->data_10            = st05_w5a4_09_05_box;
    wp->position.y         = Scr_height_check(wp);
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->u_C.b.byte_D       = 0;
    wp->u_E.b.byte_E       = st05_w5a4_09_05_anim_tbl[0];
    EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
    for (i = 0; i < 16; i++)
    {
        if ((Em_work_tbl[i].flags_0 & 1) && Em_work_tbl[i].kind_2 == 0x2A)
        {
            wp->target_520 = &Em_work_tbl[i];
        }
    }
    wp->routine_1           = 0;
    wp->value_524           = 0;
    st05_event_05_actors[0] = (STAGE_OBJ *)wp;
    wp->routine_0++;
}

// Keep the separate step-advance cases: their bodies and order reproduce retail's jump table.
void st05_w5a4_09_05_main(ST05_HOLDER *wp)
{
    STCOM_PL_WORK *pl;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    pl                      = &Player_work;
    if (wp->u_E.b.byte_E++ == st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2])
    {
        switch (wp->u_C.b.byte_D)
        {
            case 0:
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                break;
            case 1:
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                break;
            case 2:
                wp->u_C.b.byte_D = 9;
                break;
            case 4:
                st05_w5a4_09_05_face = 0;
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                break;
            case 3:
            case 5:
                wp->u_C.b.byte_D++;
                break;
            case 7:
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                break;
            case 8:
                st05_w5a4_09_05_face = 1;
                wp->u_C.b.byte_D     = 3;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_3, 0);
                break;
            case 6:
            case 9:
                wp->u_C.b.byte_D = 0;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[-1], 0);
                break;
        }
        wp->u_E.b.byte_E = 0;
    }
    else if (wp->target_520->routine_0 == 2 && st05_w5a4_09_05_face != 1)
    {
        st05_w5a4_09_05_face = 1;
        wp->u_C.b.byte_D     = 3;
        wp->u_E.b.byte_E     = 0;
        EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
    }
    else if (st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1] != -1)
    {
        EM_Char_Move(wp);
    }
    Model_uv_copy(wp->model_88, 0x10000F,
                  Uv_cell_offset(st05_w5a4_09_05_face_cell_tbl[st05_w5a4_09_05_face * 2], 0x33,
                                 0x37, 5));
    Model_uv_copy(wp->model_88, 0x120011,
                  Uv_cell_offset(st05_w5a4_09_05_face_cell_tbl_1[st05_w5a4_09_05_face * 2], 0x33,
                                 0x37, 5));
    if (pl->target_184 == wp)
    {
        wp->routine_1    = 1;
        wp->routine_2    = 0;
        wp->u_E.b.byte_F = 0;
        pl->target_184   = NULL;
        pl->flags_bd |= 0x20;
        pl->flags_0 ^= 2;
    }
    if (wp->routine_1 == 1)
    {
        st05_w5a4_09_05_talk((ST05_OBJ *)wp);
    }
}

void st05_w5a4_09_05_state_2(ST05_HOLDER *wp)
{
    if (wp->u_E.b.byte_E++ == st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2])
    {
        switch (wp->u_C.b.byte_D)
        {
            case 9:
                wp->u_C.b.byte_D = 0xA;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_10, 0);
                break;
            case 10:
            case 11:
            case 13:
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                break;
            case 15:
                wp->u_C.b.byte_D++;
                EM_Char_Set(wp, st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1], 0);
                wp->value_524 = 1;
                break;
            case 12:
            case 14:
            case 16:
                wp->u_C.b.byte_D++;
                break;
            case 17:
                break;
        }
        wp->u_E.b.byte_E = 0;
    }
    else if (st05_w5a4_09_05_anim_tbl[wp->u_C.b.byte_D * 2 - 1] != -1)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->anim_AC, wp->frame_A4);
    }
}

void st05_w5a4_09_05_state_3(ST05_HOLDER *wp)
{
    ST05_SPARK *ep;

    if (wp->frame_A4 == 4 || wp->frame_A4 == 0xA)
    {
        Sound_call2(0x112, &wp->position);
    }
    switch (wp->u_C.b.byte_D)
    {
        case 0:
            EM_Char_Set(wp, 6, 4);
            Obj_pos_set(wp, 0x166, 0, 0);
            ep = (ST05_SPARK *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x83;
                ep->variant_3 = 0;
                ep->x_1C      = wp->position.x + (rand() & 0x3F) - 0x1F;
                ep->y_1E      = wp->position.y + (rand() & 0x1F) - 0xF;
                ep->z_20      = wp->position.z + (rand() & 0x3F) - 0x1F;
            }
            wp->u_E.b.byte_F++;
            wp->u_C.b.byte_D++;
            break;
        case 1:
            EM_Char_Move(wp);
            if (++wp->u_E.b.byte_F == 0x3C)
            {
                wp->u_E.b.byte_F = 0;
                wp->u_C.b.byte_D++;
                break;
            }
            Obj_pos_set(wp, 0x166, 0, 0);
            ep = (ST05_SPARK *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x83;
                ep->variant_3 = 0;
                ep->x_1C      = wp->position.x + (rand() & 0x3F) - 0x1F;
                ep->y_1E      = wp->position.y + (rand() & 0x1F) - 0xF;
                ep->z_20      = wp->position.z + (rand() & 0x3F) - 0x1F;
            }
            break;
        case 2:
            EM_Char_Move(wp);
            if (++wp->u_E.b.byte_F == 0x3C)
            {
                wp->u_E.b.byte_F = 0;
                wp->u_C.b.byte_D += 2;
                break;
            }
            wp->rotation.y = (wp->rotation.y - 0x10) & 0xFFF;
            Obj_pos_set(wp, 0x166, 0, 0);
            ep = (ST05_SPARK *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x83;
                ep->variant_3 = 0;
                ep->x_1C      = wp->position.x + (rand() & 0x3F) - 0x1F;
                ep->y_1E      = wp->position.y + (rand() & 0x1F) - 0xF;
                ep->z_20      = wp->position.z + (rand() & 0x3F) - 0x1F;
            }
            break;
        case 3:
            EM_Char_Move(wp);
            if (++wp->u_E.b.byte_F == 0x78)
            {
                wp->u_C.b.byte_D++;
                break;
            }
            wp->rotation.y = (wp->rotation.y - 0x10) & 0xFFF;
            Obj_pos_set(wp, 0x166, 0, 0);
            ep = (ST05_SPARK *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x83;
                ep->variant_3 = 0;
                ep->x_1C      = wp->position.x + (rand() & 0x3F) - 0x1F;
                ep->y_1E      = wp->position.y + (rand() & 0x1F) - 0xF;
                ep->z_20      = wp->position.z + (rand() & 0x3F) - 0x1F;
            }
            break;
        case 4:
            break;
    }
}

void st05_w5a4_09_05_state_4(STAGE_OBJ *wp)
{
    if (wp->u_E.b.byte_F == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->u_E.b.byte_F++;
    }
}

void st05_w5a4_09_05_talk(ST05_OBJ *wp)
{
    STCOM_FIXED_VECTOR cam;
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            Scene_work.event_no_1 = 0xFF;
            Scene_work.event_on_0 = 1;
            pl->flags_0 &= ~2;
            cam.x = wp->joint_180[0].x;
            cam.y = wp->joint_180[0].y + 0x10;
            cam.z = wp->joint_180[0].z;
            Camera_move_set_pause(&cam, 0x100, 0xC00, Camera_work.height_14);
            wp->u_E.b.byte_F = 0;
            wp->routine_2++;
            break;
        case 1:
            if (Camera_moving() == 0)
            {
                MojiTaskExec2(0, 1);
                wp->routine_2++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                wp->u_E.b.byte_F = 0;
                wp->routine_2++;
                cam.x = st05_em2a_obj->joint_180.x;
                cam.y = st05_em2a_obj->joint_180.y;
                cam.z = st05_em2a_obj->joint_180.z;
                Camera_move_set_pause(&cam, 0x100, 0x400, 0x100);
            }
            break;
        case 3:
            if (Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0xB);
                wp->routine_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_2++;
                Camera_return_resume();
            }
            break;
        case 5:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x20;
                pl->flags_0 |= 2;
                wp->routine_1       = 0;
                STAGE_SCENE_BYTE(1) = 0;
                STAGE_SCENE_BYTE(0) = 0;
            }
            break;
    }
}

void st05_w5a4_09_06_move(ST05_OBJ *wp)
{
    ST05_TALK *talk;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    talk                    = &wp->talk_500;
    if (wp->routine_1 == 0)
    {
        if (!(STAGE_FRAME & 1))
        {
            wp->scale.v.pad = 0x3547;
        }
        else
        {
            wp->scale.v.pad = 0x3126;
        }
    }
    else
    {
        wp->scale.v.pad = 0x4210;
    }
    talk->prev_2                      = talk->flags_0;
    talk->random_14                   = rand();
    talk->eyes_prev_E                 = talk->eyes_C;
    talk->mouth_prev_12               = talk->mouth_10;
    st05_w5a4_09_06_eyes_script_prev  = st05_w5a4_09_06_eyes_script;
    st05_w5a4_09_06_mouth_script_prev = st05_w5a4_09_06_mouth_script;
    st05_w5a4_09_06_tbl[wp->routine_0](wp);
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else if (talk->flags_0 & 1)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->anim_AC, wp->frame_A4);
    }
    if (talk->eyes_prev_E != talk->eyes_C)
    {
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(talk->eyes_C, 0x33, 0x37, 5));
    }
    if (talk->mouth_prev_12 != talk->mouth_10)
    {
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(talk->mouth_10, 0x33, 0x37, 5));
    }
}

void st05_w5a4_09_06_init(ST05_OBJ *wp)
{
    wp->rotation.x       = 0;
    wp->rotation.z       = 0;
    wp->value_64         = 0;
    wp->talk_500.flags_0 = wp->talk_500.prev_2 = 1;
    *(uint32 *)&wp->talk_500.timer_4  = 0;
    *(uint32 *)&wp->talk_500.value_8  = 0;
    *(uint32 *)&wp->talk_500.eyes_C   = 0;
    *(uint32 *)&wp->talk_500.mouth_10 = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x200;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
    st05_w5a4_09_06_main(wp);
}

void st05_w5a4_09_06_main(ST05_OBJ *wp)
{
    st05_w5a4_09_06_action_tbl[wp->routine_1](wp);
    st05_w5a4_09_06_mouth_update(wp);
}

void st05_w5a4_09_06_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st05_w5a4_09_06_action_0(ST05_OBJ *wp)
{
    ST05_TALK *talk;

    talk = &wp->talk_500;
    if (wp->routine_3 == 0)
    {
        wp->routine_3        = 1;
        wp->talk_500.timer_4 = 0;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC = 1;
                talk->flags_0 &= ~1;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[3];
                talk->mouth_10               = 0xC;
                talk->eyes_C                 = 7;
                break;
            case 1:
                wp->anim_AC = 1;
                talk->flags_0 &= ~1;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[0];
                talk->mouth_10               = 3;
                talk->eyes_C                 = 0;
                break;
            case 2:
                wp->anim_AC = 1;
                talk->flags_0 &= ~1;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[0];
                talk->mouth_10               = 3;
                talk->eyes_C                 = 1;
                break;
            case 3:
                talk->flags_0 |= 1;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[1];
                talk->mouth_10               = 4;
                talk->eyes_C                 = 4;
                break;
            case 4:
                wp->anim_AC                  = 2;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[2];
                talk->mouth_10               = 9;
                talk->eyes_C                 = 6;
                break;
        }
    }
    else
    {
        wp->talk_500.timer_4++;
        switch (wp->routine_2)
        {
            case 0:
                switch (talk->timer_4)
                {
                    case 0xA:
                        talk->flags_0 |= 4;
                        break;
                    case 0xD2:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                break;
            case 1:
                switch (talk->timer_4)
                {
                    case 0x28:
                        talk->flags_0 |= 4;
                        break;
                    case 0x46:
                        talk->mouth_10 = 3;
                        talk->flags_0 &= ~4;
                        break;
                }
                break;
            case 2:
                switch (talk->timer_4)
                {
                    case 0xF:
                    case 0x73:
                        talk->flags_0 |= 4;
                        break;
                    case 0x55:
                    case 0xC3:
                        talk->mouth_10 = 3;
                        talk->flags_0 &= ~4;
                        break;
                    case 0xDD:
                        talk->eyes_C = 3;
                        break;
                    case 0xDC:
                    case 0xE0:
                        talk->eyes_C = 2;
                        break;
                }
                break;
            case 3:
                switch (talk->timer_4)
                {
                    case 0x14:
                    case 0x64:
                        talk->flags_0 |= 4;
                        break;
                    case 0x50:
                    case 0xD2:
                        talk->mouth_10 = 4;
                        talk->flags_0 &= ~4;
                        break;
                }
                if (talk->timer_4 == 0xFF)
                {
                    talk->mouth_10 = talk->eyes_C = 5;
                }
                break;
            case 4:
                switch (talk->timer_4)
                {
                    case 0xA:
                        talk->mouth_10 = 7;
                        break;
                    case 0x23:
                        talk->mouth_10 = 8;
                        break;
                    case 0x2D:
                        talk->flags_0 |= 4;
                        break;
                    case 0x64:
                        talk->mouth_10 = 9;
                        talk->flags_0 &= ~4;
                        break;
                    case 0x73:
                    case 0xBE:
                        talk->flags_0 |= 4;
                        break;
                    case 0xAA:
                    case 0x17E:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                if (talk->timer_4 == 0x6E)
                {
                    wp->anim_AC                  = 3;
                    st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[3];
                    talk->mouth_10               = 0xC;
                    talk->eyes_C                 = 7;
                }
                break;
        }
    }
}

void st05_w5a4_09_06_action_1(ST05_OBJ *wp)
{
    ST05_TALK *talk;

    talk = &wp->talk_500;
    if (wp->u_C.b.byte_D != 0)
    {
        wp->u_C.b.byte_D = 0;
        wp->routine_3    = 0;
        wp->routine_2    = wp->u_E.b.byte_E;
    }
    if (wp->routine_3 == 0)
    {
        wp->routine_3        = 1;
        wp->talk_500.timer_4 = 0;
        switch (wp->routine_2)
        {
            case 0:
                wp->anim_AC  = 4;
                talk->eyes_C = 7;
                talk->flags_0 &= ~1;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[3];
                talk->mouth_10               = 0xC;
                talk->eyes_prev_E            = 0xFF;
                talk->mouth_prev_12          = 0xFF;
                break;
            case 3:
                wp->anim_AC  = 5;
                talk->eyes_C = 8;
                break;
            case 5:
                wp->anim_AC                  = 6;
                wp->part_100[2].mesh_0       = 0x13;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[4];
                talk->mouth_10               = 0xF;
                talk->eyes_C                 = 9;
                break;
            case 6:
                wp->anim_AC            = 7;
                wp->part_100[2].mesh_0 = 4;
                break;
            case 8:
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[3];
                talk->mouth_10               = 4;
                talk->eyes_C                 = 0xB;
                break;
            case 9:
                talk->eyes_C                 = 7;
                st05_w5a4_09_06_mouth_script = st05_w5a4_09_06_mouth_script_tbl_T[2];
                talk->flags_0 |= 4;
                break;
        }
    }
    else
    {
        wp->talk_500.timer_4++;
        switch (wp->routine_2)
        {
            case 0:
                switch (talk->timer_4)
                {
                    case 0x28:
                        talk->flags_0 |= 4;
                        break;
                    case 0x4B:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                if (talk->timer_4 == 0x10)
                {
                    talk->flags_0 |= 1;
                    wp->routine_1 = 1;
                }
                break;
            case 1:
                switch (talk->timer_4)
                {
                    case 0xA:
                        talk->flags_0 |= 4;
                        break;
                    case 0x50:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                break;
            case 3:
                switch (talk->timer_4)
                {
                    case 0x5:
                    case 0x32:
                    case 0x5A:
                        talk->flags_0 |= 4;
                        break;
                    case 0x1E:
                    case 0x55:
                    case 0x94:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                break;
            case 5:
                switch (talk->timer_4)
                {
                    case 0xA:
                        talk->flags_0 |= 4;
                        break;
                    case 0xAA:
                        talk->mouth_10 = 0xF;
                        talk->flags_0 &= ~4;
                        break;
                    case 0x32:
                    case 0xB4:
                        talk->eyes_C = 0xA;
                        break;
                    case 0x36:
                    case 0xB8:
                        talk->eyes_C = 9;
                        break;
                }
                break;
            case 6:
                switch (talk->timer_4)
                {
                    case 0x5:
                    case 0xAA:
                        talk->flags_0 |= 4;
                        break;
                    case 0x87:
                    case 0xFF:
                        talk->mouth_10 = 0xF;
                        talk->flags_0 &= ~4;
                        break;
                    case 0x28:
                    case 0xC8:
                        talk->eyes_C = 0xA;
                        break;
                    case 0x2C:
                    case 0xCC:
                        talk->eyes_C = 9;
                        break;
                }
                break;
            case 8:
                switch (talk->timer_4)
                {
                    case 0x1E:
                    case 0x46:
                    case 0x78:
                    case 0xC8:
                        talk->flags_0 |= 4;
                        break;
                    case 0x41:
                    case 0x73:
                    case 0xB9:
                    case 0xFF:
                        talk->mouth_10 = 0xC;
                        talk->flags_0 &= ~4;
                        break;
                }
                switch (talk->timer_4)
                {
                    case 0x1E:
                        wp->anim_AC  = 8;
                        talk->eyes_C = 7;
                        break;
                    case 0x46:
                        wp->anim_AC = 9;
                        break;
                    case 0x5A:
                    case 0x7D:
                        wp->anim_prev_AD = 0;
                        break;
                    case 0xD2:
                        wp->anim_AC = 0xA;
                        break;
                }
                break;
            case 9:
                switch (talk->timer_4)
                {
                    case 0x1:
                        wp->anim_AC = 0xB;
                        break;
                    case 0xBE:
                    case 0x113:
                        wp->anim_AC = 0xC;
                        break;
                    case 0xF5:
                        wp->anim_AC    = 0xD;
                        talk->eyes_C   = 0xC;
                        talk->mouth_10 = 0x10;
                        talk->flags_0 &= ~4;
                        break;
                }
                break;
        }
    }
}

void st05_w5a4_09_06_mouth_update(ST05_OBJ *wp)
{
    ST05_TALK *talk;

    talk = &wp->talk_500;
    if (st05_w5a4_09_06_mouth_script != st05_w5a4_09_06_mouth_script_prev ||
        ((wp->talk_500.flags_0 ^ wp->talk_500.prev_2) & 4))
    {
        wp->talk_500.count_A = 0;
    }
    if (talk->flags_0 & 4)
    {
        if ((sint16)(talk->count_A % 3) == 0)
        {
            talk->mouth_10 = st05_w5a4_09_06_mouth_script[(sint16)(talk->count_A / 3)];
        }
        talk->count_A = (talk->count_A + 1) & 0xF;
    }
}

void st05_w5a4_09_07_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    face                    = &wp->u_4E0.face16;
    st05_w5a4_09_07_tbl[wp->routine_0](wp, face);
    st05_face_update(wp, face);
}

void st05_w5a4_09_07_pose_0(ST05_OBJ *wp, ST05_FACE *face)
{
    switch (wp->routine_1)
    {
        case 0:
            if (wp->routine_2 == 0)
            {
                wp->flags_0 |= 2;
                Model_work_init(wp, &wp->variant_3);
                wp->scale.words[0]     = 0x2000200;
                wp->scale.words[1]     = 0x200;
                wp->scale.v.pad        = 0x4210;
                wp->box_78             = 0;
                wp->position.y         = wp->position.y + Scr_height_check(wp);
                wp->position_fixed.v.y = wp->position.y << 16;
                face->count_15         = 0;
                st05_face_set(&face->face, 0);
                EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
                st05_w5a4_09_07_w48_0b_open_rand_y(wp);
                wp->routine_2++;
            }
            else
            {
                if (!(wp->frame_A4 & 1))
                {
                    st05_w5a4_09_07_w48_0b_open_rand_y(wp);
                }
                EM_Char_Move(wp);
            }
            break;
        case 1:
            if (wp->routine_2 == 0)
            {
                EM_Char_Set(wp, 0x19, 0);
                st05_w5a4_09_07_w48_0b_open_rand_y(wp);
                wp->routine_2++;
            }
            else
            {
                if (!(wp->frame_A4 & 1))
                {
                    st05_w5a4_09_07_w48_0b_open_rand_y(wp);
                }
                EM_Char_Move(wp);
            }
            break;
        case 2:
            if (face->count_15 & 1)
            {
                st05_w5a4_09_07_w48_0b_open_rand_y(wp);
            }
            face->count_15++;
            EM_Char_Set(wp, 0x1A, 0);
            break;
        case 3:
            if (wp->routine_2 == 0)
            {
                EM_Char_Set(wp, 0x1A, 0);
                wp->routine_2++;
                break;
            }
            if (wp->frame_A4 == 9)
            {
                st05_w5a4_09_07_w48_0b_open_tbl_y(wp);
            }
            EM_Char_Move(wp);
            if (Scene_work.routine_5 == 4 && Scene_work.u_8.b.sub_no == 0 &&
                Scene_work.frame_10 == 1)
            {
                wp->routine_1 = 0;
                wp->routine_2 = 0;
                wp->routine_0++;
            }
            break;
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st05_w5a4_09_07_pose_1(ST05_OBJ *wp, ST05_FACE *face)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (wp->routine_1 == 0)
    {
        face->count_15 = 0;
        face->loops_14 = 0;
        st05_face_set(&face->face, 0);
        st05_w5a4_09_07_w48_0b_open_tbl_y(wp);
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (scene->u_8.b.sub_no == 0 &&
        (scene->frame_10 == 0xE || scene->frame_10 == 0x18 || scene->frame_10 == 0x28))
    {
        st05_face_set(&face->face, 1);
        st05_w5a4_09_07_w48_0b_open_one(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st05_w5a4_09_07_pose_2(ST05_OBJ *wp, ST05_FACE *face)
{
    if (wp->routine_1 == 0)
    {
        st05_face_set(&face->face, 5);
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        face->timer_16 = 0;
        wp->routine_1++;
    }
    else
    {
        switch (face->timer_16)
        {
            case 5:
            case 0x14:
            case 0x50:
                st05_face_set(&face->face, 2);
                break;
            case 0xA:
            case 0x46:
            case 0x87:
                st05_face_set(&face->face, 5);
                break;
        }
        EM_Char_Move(wp);
        face->timer_16++;
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st05_w5a4_09_07_pose_3(ST05_OBJ *wp, STAGE_FACE16 *face)
{
    if (STAGE_SCENE_PTR->routine_7 == 3)
    {
        wp->routine_1++;
        STAGE_SCENE_PTR->routine_7++;
    }
    if (wp->routine_1 == 0)
    {
        st05_face_set(face, 3);
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
    }
    else
    {
        if (wp->step_ctl_A7 == -1)
        {
            wp->routine_1 = 0;
            wp->rotation.y += 0x80;
            wp->routine_0++;
        }
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st05_w5a4_09_07_pose_4(ST05_OBJ *wp, ST05_FACE *face)
{
    if (wp->routine_1 == 0)
    {
        wp->rotation.y = 0x800;
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        face->loops_14 = 0;
        wp->routine_1++;
    }
    else
    {
        if ((wp->step_ctl_A7 & 0x80) && face->loops_14 != 0)
        {
            wp->routine_1 = 0;
            wp->routine_0++;
        }
        else
        {
            if (wp->step_ctl_A7 & 0x80)
            {
                face->loops_14++;
            }
            wp->position_fixed.v.z += 0x43E1D;
            wp->position.z += 4;
        }
        EM_Char_Move(wp);
    }
    if (wp->step_flag_A6 != 0)
    {
        Sound_call(0x111, 0, 0);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st05_w5a4_09_07_pose_5(ST05_OBJ *wp, ST05_FACE *face)
{
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        face->count_15 = 0;
        wp->routine_1++;
    }
    else
    {
        if (wp->step_ctl_A7 == -1)
        {
            wp->routine_1 = 0;
            wp->routine_0++;
        }
        else
        {
            if (face->count_15 < 0x28)
            {
                if (!(face->count_15 & 1))
                {
                    wp->position_fixed.v.y -= 0x40000;
                    wp->position.y -= 4;
                }
                else
                {
                    wp->position_fixed.v.y -= 0x68000;
                    wp->position.y -= 3;
                }
                wp->position_fixed.v.x += 0x30000;
                wp->position.x += 3;
            }
            face->count_15++;
        }
        EM_Char_Move(wp);
    }
    if (face->count_15 < 8)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
}

void st05_w5a4_09_07_pose_6(ST05_OBJ *wp, ST05_FACE *face)
{
    if (wp->routine_1 == 0)
    {
        wp->rotation.y += 0x200;
        st05_face_set(&face->face, 6);
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        face->count_15 = 0;
        face->timer_16 = 0;
        wp->routine_1++;
        return;
    }
    if (wp->step_ctl_A7 == -1)
    {
        wp->routine_1 = 0;
        wp->routine_0++;
    }
    switch (face->timer_16)
    {
        case 0:
        case 0x41:
        case 0xAA:
            st05_face_set(&face->face, 4);
            break;
        case 0x3C:
        case 0xA5:
        case 0xFF:
            st05_face_set(&face->face, 6);
            break;
    }
    face->timer_16++;
    if (face->count_15 < 0xAA && wp->frame_A4 == 0xE)
    {
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0xE);
        face->count_15++;
        return;
    }
    EM_Char_Move(wp);
}

void st05_w5a4_09_07_pose_7(ST05_OBJ *wp, STAGE_FACE16 *face)
{
    if (wp->routine_1 == 0)
    {
        st05_face_set(face, 3);
        EM_Char_Set(wp, st05_w5a4_09_07_anim_tbl[wp->routine_0], 0);
        wp->routine_1++;
    }
    else
    {
        if (wp->step_ctl_A7 == -1)
        {
            Close_WORK_5A4(wp);
        }
        EM_Char_Move(wp);
    }
}

void st05_face_set(STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->prev_2 = face->index_4 = 0;
    face->shape_6 = face->prev_8 = face->index_A = 0;
    face->eyes_C   = st05_face_eyes_tbl[index];
    face->mouth_10 = st05_face_mouth_tbl[index];
}

void st05_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    face->prev_2 = face->shape_0;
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
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(face->shape_0, 0x33, 0x37, 5));
    }
    face->prev_8 = face->shape_6;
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
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(face->shape_6, 0x33, 0x37, 5));
    }
}

void st05_w5a4_09_07_w48_0b_open_rand_y(ST05_OBJ *wp)
{
    STCOM_EFFECT *fx;
    sint32 i;

    for (i = 0; i < 8; i++)
    {
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0         = 1;
            fx->kind_2          = 0xB;
            fx->variant_3       = 1;
            fx->value_C         = 0;
            fx->value_D         = 0;
            fx->sprite.pos_8[0] = wp->position.x +
                                  (sint8)st05_w5a4_09_07_w48_0b_open_rand_y_dx_tbl[i];
            fx->sprite.pos_8[1] = wp->position.y + (rand() & 0x3F) - 0x20;
            fx->sprite.pos_8[2] = wp->position.z +
                                  (sint8)st05_w5a4_09_07_w48_0b_open_rand_y_dz_tbl[i];
            fx->routine_1       = rand() & 0xF;
        }
    }
}

void st05_w5a4_09_07_w48_0b_open_tbl_y(ST05_OBJ *wp)
{
    STCOM_EFFECT *fx;
    sint32 i;

    for (i = 0; i < 8; i++)
    {
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0         = 1;
            fx->kind_2          = 0xB;
            fx->variant_3       = 1;
            fx->value_C         = 0;
            fx->value_D         = 0;
            fx->sprite.pos_8[0] = wp->position.x +
                                  (sint8)st05_w5a4_09_07_w48_0b_open_tbl_y_dx_tbl[i];
            fx->sprite.pos_8[1] = wp->position.y +
                                  (sint8)st05_w5a4_09_07_w48_0b_open_tbl_y_dy_tbl[i] - 0x78;
            fx->sprite.pos_8[2] = wp->position.z +
                                  (sint8)st05_w5a4_09_07_w48_0b_open_tbl_y_dz_tbl[i];
            fx->routine_1       = rand() & 0xF;
        }
    }
}

void st05_w5a4_09_07_w48_0b_open_one(ST05_OBJ *wp)
{
    STCOM_EFFECT *fx;
    sint32 dx;
    sint32 dz;

    fx = Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0         = 1;
        fx->kind_2          = 0xB;
        fx->variant_3       = 0;
        fx->value_C         = 0;
        fx->value_D         = 0;
        dx                  = (rand() & 1) - 8;
        fx->sprite.pos_8[0] = wp->position.x + dx;
        fx->sprite.pos_8[1] = -0x84;
        dz                  = (rand() & 1) - 0xF;
        fx->sprite.pos_8[2] = wp->position.z + dz;
        fx->routine_1       = 0;
    }
}
