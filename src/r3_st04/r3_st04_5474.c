#include "common.h"
#include "st04.h"

// A villager who stands turned toward a spot ahead of where it starts; when the player talks to it,
// it starts event 9 (event 0x1D unless Game_work.stage_no is 4) and turns to face the player.
void st04_talker_move(STAGE_WORK *wp)
{
    st04_talker_tbl[wp->routine_0](wp);
}

void st04_talker_init(ST04_ACTOR *wp)
{
    STCOM_FIXED_VECTOR fixed;
    ST04_ACTOR_CTL *ctl;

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
    ctl->flags_0             = 2;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->power_8 = 0;
    fixed                    = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &fixed, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->data_10               = st04_talker_box;
    wp->box_78                = 0;
    wp->velocity.v.x          = 0;
    wp->velocity.v.y          = 0;
    wp->velocity.v.z          = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st04_talker_main(wp);
}

void st04_talker_main(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    ctl                     = &wp->ctl;
    if (ctl->flags_0 & 2)
    {
        st04_talker_talk_check(wp);
    }
    st04_talker_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
            case 1:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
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
        Solid_set(wp, 1, -1, 0);
    }
}

void st04_talker_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

void st04_talker_face_spot(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;
    sint32 step;
    uint8 routine;

    ctl     = &wp->ctl;
    routine = wp->routine_2;
    switch (routine)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            if (Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800) < 0)
            {
                step = -Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800);
            }
            else
            {
                step = Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800);
            }
            wp->turn_64  = (uint32)step >> 3;
            ctl->timer_4 = 0x1E;
            // fall through
        case 1:
            step           = Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if ((sint16)step == 0)
            {
                ctl->flags_0 |= 2;
                wp->routine_2++;
            }
            break;
        case 2: // empty: gives retail's compare chain
            break;
    }
}

void st04_talker_face_player(ST04_ACTOR *wp)
{
    STAGE_PL_VIEW *pl;
    ST04_ACTOR_CTL *ctl;
    uint32 turn;
    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            if (Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
            {
                turn = -Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            else
            {
                turn = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            turn >>= 3;
            wp->turn_64  = turn;
            ctl->timer_4 = (ctl->random_2 & 0x3F) + 8;
            break;
        case 1:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                             wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            if (--wp->ctl.timer_4 < 0)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
            }
            if (Scene_work.event_on_0 == 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
        case 2:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                             wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0;
                wp->routine_2--;
                wp->ctl.timer_4 = (wp->ctl.random_2 & 0x3F) + 8;
            }
            if (Scene_work.event_on_0 == 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

sint32 st04_talker_talk_check(ST04_ACTOR *wp)
{
    ST04_ACTOR *target;

    if (Player_work.target_184 == wp)
    {
        target                        = Player_work.target_184;
        target->routine_1             = 1;
        *(uint16 *)&target->routine_2 = 0;
        target->ctl.flags_0 &= ~2;
        STCOM_PLAYER_WORK_PTR->target_184 = NULL;
        if (Game_work.stage_no == 4)
        {
            Sce_event_start(9);
            STAGE_SCENE_BYTE(4) = 1;
        }
        else
        {
            Sce_event_start(0x1D);
            STAGE_SCENE_BYTE(4) = 0;
        }
    }
    return 1;
}

void st04_em0d_02_move(ST04_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st04_em0d_02_variant_tbl[wp->variant_3](wp);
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

void st04_em0d_02_variant_0(ST04_ACTOR *wp)
{
    STCOM_SVECTOR pos;
    STCOM_FIXED_VECTOR cam;
    ST04_PL_WORK *pl;
    sint16 step;

    pl = ST04_PL;
    if (Sce_flag_test(0x618))
    {
        wp->routine_0 = 0x1A;
    }
    switch (wp->routine_0)
    {
        case 0:
            st04_em0d_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (Sce_flag_test(0x610))
            {
                cam.x = wp->joint_180.x;
                cam.y = wp->joint_180.y - 0x20;
                cam.z = wp->joint_180.z;
                pos.x = -0xE10;
                pos.y = -1;
                pos.z = 0xE10;
                Camera_move_set_pause(&cam, 0x100, Calc_degree2(&pos, &wp->position) + 0x800,
                                      Camera_work.height_14);
                pl->flags_0 &= ~2;
                wp->routine_0 = 0xA;
            }
            else if (Sce_flag_test(0x60F))
            {
                wp->goal_C4.x = -0xE80;
                wp->goal_C4.y = -1;
                wp->goal_C4.z = 0x111D;
                wp->routine_0 = 0x14;
            }
            break;
        case 10:
            pos.x          = -0xE10;
            pos.y          = -1;
            pos.z          = 0x10CC;
            step           = Muku(&wp->position, &pos, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if (step == 0 && !Camera_moving())
            {
                MojiTaskExec2(0, 0x4E);
                EM_Char_Set(wp, 8, 0);
                pl->pos_438.x   = -0xE10;
                pl->pos_438.y   = -1;
                pl->pos_438.z   = 0xE10;
                pl->target_184  = NULL;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->routine_1   = 1;
                wp->routine_0++;
            }
            break;
        case 11:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_return_resume();
                pl->flags_0 |= 2;
                wp->routine_0++;
            }
            break;
        case 12:
            step           = Muku(&wp->position, &wp->goal_C4, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if (step == 0 && !Camera_moving())
            {
                Player_control_on(pl);
                Sce_flag_off(0x610);
                Sce_flag_on(0x60E);
                wp->routine_0 = 1;
            }
            break;
        case 20:
            if (Sce_flag_test(0x612))
            {
                Message_event_set(&wp->position, 2, 0, 0x4A);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 21:
            if (Message_event[0] == 0)
            {
                Sce_flag_on(0x613);
                wp->routine_0++;
            }
            break;
        case 22:
            if (Sce_flag_test(0x614))
            {
                Message_event_set(&wp->position, 2, 0, 0x4C);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 23:
            if (Message_event[0] == 0)
            {
                Sce_flag_on(0x615);
                wp->routine_0++;
            }
            break;
        case 24:
            if (Sce_flag_test(0x20))
            {
                step           = Muku(&wp->position, &wp->goal_C4, wp->rotation.y, wp->turn_64);
                wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
                if (step == 0)
                {
                    EM_Char_Set(wp, 2, 0);
                    wp->velocity.v.x = 0x140;
                    wp->routine_1    = 1;
                    wp->routine_2    = 0x28;
                    wp->routine_0++;
                }
            }
            break;
        case 25:
            if (--wp->routine_2 == 0)
            {
                wp->routine_0++;
            }
            else
            {
                Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
                if (wp->frame_A4 == 3 || wp->frame_A4 == 10)
                {
                    Sound_call2(0x10C, &wp->position);
                }
            }
            break;
        case 26:
            Close_EM_WORK(wp);
            break;
    }
}

void st04_em0d_02_init(ST04_ACTOR *wp)
{
    sint16 temp_v0;

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->data_10          = st04_em0d_02_box;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

void st04_em0f_02_move(ST04_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st04_em0f_02_variant_tbl[wp->variant_3](wp);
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

void st04_em0f_02_variant_0(ST04_ACTOR *wp)
{
    STCOM_FIXED_VECTOR unused; // unused: reserves the frame's 0x10 extra bytes
    ST04_PL_WORK *pl;
    STAGE_CAM *cam;
    sint16 step;

    cam = &Sce_camera_work;
    pl  = ST04_PL;
    if (wp->routine_0 >= 0x15 && Sce_skip_check())
    {
        Sce_flag_on(0x618);
        Sce_flag_on(0x20);
        Moji_task_kill(0);
        wp->routine_0 = 0x1D;
    }
    switch (wp->routine_0)
    {
        case 0:
            st04_em0f_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (Sce_flag_test(0x60F))
            {
                wp->goal_C4.x = -0xCB8;
                wp->goal_C4.y = -1;
                wp->goal_C4.z = 0x111D;
                wp->routine_0 = 0x14;
            }
            break;
        case 20:
            Sce_camera_start(0, 0, 0);
            cam->pos_10     = -0xDE80000;
            cam->pos_14     = -0xC80000;
            cam->pos_18     = 0xBDB0000;
            cam->rot_44     = 0x1800000;
            cam->rot_40     = 0;
            cam->rot_48     = 0x2000000;
            step            = Muku(&pl->position, &wp->position, pl->rotation.y, 0x800);
            pl->demo_seq_no = 0x30;
            pl->rot_440.y   = (pl->rot_440.y + step) & 0xFFF;
            wp->routine_0++;
            break;
        case 21:
            if (!Camera_moving())
            {
                Message_event_set(&wp->position, 2, 0, 0x48);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 22:
            if (Message_event[0] == 0)
            {
                Sce_flag_on(0x611);
                wp->routine_0++;
            }
            break;
        case 23:
            if (Sce_flag_test(0x615))
            {
                Message_event_set(&wp->position, 2, 0, 0x4D);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 24:
            if (Message_event[0] == 0)
            {
                wp->routine_0++;
            }
            break;
        case 25:
            step           = Muku(&wp->position, &wp->goal_C4, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if (step == 0)
            {
                wp->velocity.v.x = 0x140;
                wp->routine_2    = 0x14;
                wp->routine_0++;
                Sce_flag_on(0x20);
            }
            break;
        case 26:
            if (--wp->routine_2 == 0)
            {
                EM_Char_Set(wp, 2, 0);
                wp->routine_1 = 0;
                wp->routine_2 = 0x3C;
                wp->routine_0++;
            }
            break;
        case 27:
            if (--wp->routine_2 == 0)
            {
                wp->routine_2 = 0x1E;
                wp->flags_0 &= ~2;
                wp->routine_0++;
            }
            else
            {
                Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
                if (wp->frame_A4 == 3 || wp->frame_A4 == 10)
                {
                    Sound_call2(0x10C, &wp->position);
                }
            }
            break;
        case 28:
            if (--wp->routine_2 == 0)
            {
                wp->routine_0++;
            }
            break;
        case 29:
            if (!Camera_moving())
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
                Player_control_on(pl);
                pl->flags_0 |= 2;
                Close_EM_WORK(wp);
            }
            break;
    }
}

void st04_em0f_02_init(ST04_ACTOR *wp)
{
    sint16 temp_v0;

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

void st04_em13_02_move(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st04_em13_02_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    ST04_SP_132 = ctl[1].body_rot_1E;
    EM_World_Pos_Calc(wp);
    if (ctl->flags_0 & 8)
    {
        ctl->target_C = wp->joint_180;
        Set_Atari(&ctl->target_C, 0x20, 0, 0x8000, wp->work_id_1, &ctl->at_14,
                  ctl->power_8 | 0x4880000, 0x800000,
                      0x80);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    Solid_set(wp, 1, -1, 0);
    ctl->at_14.hit = 0;
}

void st04_em13_02_init(ST04_GUARD *wp)
{
    sint16 life;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->value_64   = 0;
    wp->flags_0 |= 2;
    wp->rotation.y = (wp->u_C.b.byte_C << 9) & 0xE00;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x200;
    wp->flags_348      = 0x1E;
    wp->value_34C      = 0;
    wp->value_350      = 0;
    wp->value_35C      = 0;
    Search_Player_Init(wp->track_36C, 0, -0x60);
    wp->value_384    = 0;
    wp->value_386    = 0;
    life             = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78       = st04_em13_02_box2;
    wp->data_10      = st04_em13_02_box;
    wp->life_6E      = life;
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    switch (wp->variant_3)
    {
        case 0:
            wp->routine_0             = 1;
            wp->routine_1             = 2;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 1, 0);
            break;
        case 1:
            wp->routine_0             = 5;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 2:
            wp->routine_0             = 4;
            wp->routine_1             = 3;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
    }
    wp->scale.v.pad = 0x4210;
}

void st04_em13_02_main(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->ctl.flags_0 & 0x10)
    {
        st04_em13_02_talk_check(wp);
    }
    st04_em13_02_action_tbl[wp->routine_1](wp);
    if (wp->ctl.timer_A != 0)
    {
        wp->ctl.timer_A--;
    }
    if (wp->ctl.flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 1:
                wp->routine_1 = 4;
                break;
            case 2:
            case 4:
                wp->routine_1 = 2;
                break;
            case 0:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
}

void st04_em13_02_variant_2_main(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->ctl.flags_0 & 0x10)
    {
        st04_em13_02_talk_check(wp);
    }
    st04_em13_02_action_tbl[wp->routine_1](wp);
    if (wp->ctl.timer_A != 0)
    {
        wp->ctl.timer_A--;
    }
    if (wp->ctl.flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 5:
                wp->routine_1 = 3;
                break;
            case 3:
            case 4:
                st04_em13_02_pick_move(wp);
                break;
            case 1:
                wp->routine_1 = 4;
                break;
            case 0:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
}

void st04_em13_02_variant_1_main(ST04_ACTOR *wp)
{
    if (wp->ctl.flags_0 & 0x10)
    {
        st04_em13_02_talk_check(wp);
    }
    st04_em13_02_action_tbl[wp->routine_1](wp);
    if (wp->ctl.timer_A != 0)
    {
        wp->ctl.timer_A--;
    }
    if (wp->ctl.flags_0 & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
    }
}

void st04_em13_02_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

void st04_em13_02_action_0(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0;
            ctl->timer_4  = 0x1E;
            ctl->power_8  = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st04_em13_02_action_2(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;
    uint16 idx;
    sint32 hit;
    sint32 dx;
    sint32 dz;
    sint16 y;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x31;
            ctl[1].at_14.goal.x = st04_em13_02_route[wp->ctl2.route_no_1C].x +
                                  (st04_em13_02_route[wp->ctl2.route_no_1C].w >> 1);
            ctl[1].at_14.goal.y = 0;
            ctl[1].at_14.goal.z = st04_em13_02_route[wp->ctl2.route_no_1C].z +
                                  (st04_em13_02_route[wp->ctl2.route_no_1C].d >> 1);
            ctl->power_8 = 0;
            // fall through
        case 1:
            wp->rotation.y =
                (wp->rotation.y +
                 Muku(&wp->position, &ctl[1].at_14.goal, wp->rotation.y, 8)) &
                0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            hit                  = Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->rotation.y       = (wp->rotation.y + 0x800) & 0xFFF;
                wp->position.y       = wp->position_prev.y;
                wp->position_fixed.y = wp->position_fixed_prev.y;
                break;
            }
            if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            idx = ctl[1].route_no_1C;
            dx  = wp->position.x - st04_em13_02_route[idx].x;
            dz  = wp->position.z - st04_em13_02_route[idx].z;
            if ((uint32)dx < (uint32)st04_em13_02_route[idx].w &&
                (uint32)dz < (uint32)st04_em13_02_route[idx].d)
            {
                if (++ctl[1].route_no_1C >= 4)
                {
                    ctl[1].route_no_1C = 0;
                }
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st04_em13_02_action_3(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x10;
            ctl->timer_4  = 0x14;
            ctl->power_8  = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = (ctl->random_2 & 3) * 0x17;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x17;
            ctl->timer_4  = 0x14;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st04_em13_02_action_5(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2  = 1;
            wp->rotation.y = (wp->rotation.y + 0x10) & 0xF00;
            if (wp->ctl.flags_0 & 0x40)
            {
                wp->anim_AC = 0x12;
            }
            else
            {
                wp->anim_AC = 0x13;
            }
            ctl->timer_4 = 0x27;
            ctl->power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                if (ctl->flags_0 & 0x40)
                {
                    wp->rotation.y     = (wp->rotation.y + 0x400) & 0xFFF;
                    ctl[1].body_rot_1E = 0xE53;
                }
                else
                {
                    wp->rotation.y     = (wp->rotation.y - 0x400) & 0xFFF;
                    ctl[1].body_rot_1E = 0x1AD;
                }
                wp->routine_2    = 2;
                wp->anim_AC      = 0x14;
                wp->velocity.v.x = 0x26;
                ctl->timer_4 = ctl->value_6 = ((ctl->random_2 & 3) + 1) * 32;
            }
            else
            {
                if (ctl->flags_0 & 0x40)
                {
                    ctl[1].body_rot_1E -= 0xB;
                }
                else
                {
                    ctl[1].body_rot_1E += 0xB;
                }
                break;
            }
            // fall through
        case 2:
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            hit = Scr_collision_check(wp);
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2   = 3;
                if (ctl->flags_0 & 0x40)
                {
                    wp->anim_AC = 0x13;
                }
                else
                {
                    wp->anim_AC = 0x12;
                }
                ctl[1].route_no_1C = 0;
                ctl->timer_4       = 0x27;
            }
            if (hit & 0xF00)
            {
                wp->routine_2 = 3;
                if (ctl->flags_0 & 0x40)
                {
                    wp->anim_AC        = 0x13;
                    ctl[1].route_no_1C = 1;
                }
                else
                {
                    wp->anim_AC        = 0x12;
                    ctl[1].route_no_1C = 2;
                }
                ctl->timer_4 = 0x27;
            }
            break;
        case 3:
            if (--wp->ctl.timer_4 < 0)
            {
                wp->anim_AC = 0;
                if (wp->ctl.flags_0 & 0x40)
                {
                    wp->rotation.y = (wp->rotation.y - 0x400) & 0xFFF;
                }
                else
                {
                    wp->rotation.y = (wp->rotation.y + 0x400) & 0xFFF;
                }
                ctl[1].body_rot_1E = 0;
                ctl->flags_0 |= 1;
            }
            else
            {
                if (wp->ctl.flags_0 & 0x40)
                {
                    wp->ctl2.body_rot_1E += 0xB;
                }
                else
                {
                    wp->ctl2.body_rot_1E -= 0xB;
                }
            }
            break;
    }
}

void st04_em13_02_action_1(ST04_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST04_ACTOR_CTL *ctl;
    sint16 turn;
    uint32 dir;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 1;
            if (Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
            {
                dir = -Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            else
            {
                dir = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            wp->turn_64                 = dir >> 3;
            ctl[1].body_rot_1E          = 0;
            st04_em13_02_cam_cur_weight = Camera_work.cur_weight_2;
            pl->flags_0 &= ~2;
            st04_em13_02_cam_weight_cut = Camera_work.weight_cut_3;
            Camera_work.cur_weight_2    = 0x10;
            Camera_work.weight_cut_3    = 0xF0;
            Camera_work.alt_pos_78.x    = wp->joint_180.x;
            Camera_work.alt_pos_78.y    = wp->joint_180.y;
            Camera_work.alt_pos_78.z    = wp->joint_180.z;
            Camera_work.alt_dist_30     = 0x100;
            Camera_work.alt_rot_34      = Calc_degree2(&pl->position, &wp->position) + 0x800;
            Camera_work.alt_height_38   = Camera_work.height_14;
            break;
        case 1:
            if (Camera_work.cur_weight_2 != 0)
            {
                Camera_work.cur_weight_2--;
            }
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0 && Camera_work.cur_weight_2 == 1)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = 8;
                MojiTaskExec2(0, wp->value_D);
                wp->ctl.timer_4 = 0x78;
            }
            break;
        case 2:
            if (--wp->ctl.timer_4 < 0)
            {
                wp->anim_prev_AD = 0xFF;
                wp->ctl.timer_4  = 0x78;
            }
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_2 = 3;
            }
            break;
        case 3:
            if (Camera_work.cur_weight_2 >= 0x10)
            {
                Player_work.target_184   = NULL;
                Camera_work.cur_weight_2 = st04_em13_02_cam_cur_weight;
                Camera_work.weight_cut_3 = st04_em13_02_cam_weight_cut;
                Camera_work.alt_dist_30  = Camera_work.dist_0C;
                Player_work.flags_bd &= 0x7F;
                pl->flags_0 |= 2;
                wp->ctl.flags_0 |= 0x11;
            }
            else
            {
                Camera_work.cur_weight_2++;
            }
            break;
    }
}

void st04_em13_02_action_4(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 1;
            if (wp->variant_3 == 0)
            {
                ctl[1].at_14.goal.x = st04_em13_02_route[wp->ctl2.route_no_1C].x +
                                      (st04_em13_02_route[wp->ctl2.route_no_1C].w >> 1);
                ctl[1].at_14.goal.y = 0;
                ctl[1].at_14.goal.z = st04_em13_02_route[wp->ctl2.route_no_1C].z +
                                      (st04_em13_02_route[wp->ctl2.route_no_1C].d >> 1);
            }
            else
            {
                ctl[1].at_14.goal.y = 0;
                ctl[1].at_14.goal.x = wp->position.x;
                ctl[1].at_14.goal.z = wp->position.z - 0x100;
            }
            if (Muku(&wp->position, &ctl[1].at_14.goal, wp->rotation.y, 0x800) < 0)
            {
                wp->turn_64 =
                    (uint32)-Muku(&wp->position, &ctl[1].at_14.goal, wp->rotation.y, 0x800) >> 3;
            }
            else
            {
                wp->turn_64 =
                    (uint32)Muku(&wp->position, &ctl[1].at_14.goal, wp->rotation.y, 0x800) >> 3;
            }
            ctl->timer_4 = 8;
            ctl->power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 <= 0)
            {
                ctl->flags_0 |= 1;
            }
            wp->rotation.y =
                (wp->rotation.y +
                 Muku(&wp->position, &ctl[1].at_14.goal, wp->rotation.y, wp->turn_64)) &
                0xFFF;
            break;
    }
}

sint32 st04_em13_02_pick_move(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;
    sint16 sum;
    sint16 i;

    ctl = &wp->ctl;
    sum = 0;
    for (i = 0; i < 3; i++)
    {
        sum += st04_em13_02_move_weight_tbl[wp->ctl2.route_no_1C][i];
        if ((ctl->random_2 & 0xF) < sum)
        {
            break;
        }
    }
    switch (i)
    {
        case 0:
            wp->routine_1 = 3;
            break;
        case 1:
            wp->routine_1 = 5;
            ctl->flags_0 |= 0x40;
            break;
        case 2:
            wp->routine_1 = 5;
            ctl->flags_0 &= ~0x40;
            break;
    }
    return 1;
}

// Takes the hit's damage from the actor's life, marking it dead at zero. Not referenced.
sint32 st04_actor_damage(ST04_ACTOR *wp)
{
    uint32 hit;
    uint32 damage;

    hit    = wp->ctl.at_14.hit;
    damage = hit & 0xFFFFFF;
    if (damage != 0 && (hit & 0x18000000))
    {
        wp->life_prev_B2 = wp->life_6E;
        wp->life_6E -= damage;
        if (wp->life_6E <= 0)
        {
            wp->ctl.flags_0 = (wp->ctl.flags_0 & ~2) | 4;
        }
        wp->scale.v.pad = 0x7FFF;
    }
    return 1;
}

sint32 st04_em13_02_talk_check(ST04_ACTOR *wp)
{
    if (Player_work.target_184 == wp)
    {
        wp->routine_1             = 1;
        *(uint16 *)&wp->routine_2 = 0;
        Player_work.flags_bd |= 0x80;
        wp->ctl.flags_0 &= ~0x10;
    }
    return 1;
}

void st04_em16_02_move(ST04_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st04_em16_02_variant_tbl[wp->variant_3](wp);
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

void st04_em16_02_variant_0(ST04_ACTOR *wp)
{
    ST04_PL_WORK *pl;
    sint16 step;

    pl = ST04_PL;
    if (Sce_flag_test(0x618))
    {
        wp->routine_0 = 0x1A;
    }
    switch (wp->routine_0)
    {
        case 0:
            st04_em16_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (Sce_flag_test(0x60F))
            {
                pl->pos_438.x   = -0xE10;
                pl->pos_438.y   = -1;
                pl->pos_438.z   = 0xE10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->goal_C4.x   = -0xD80;
                wp->goal_C4.y   = -1;
                wp->goal_C4.z   = 0x111D;
                wp->routine_0   = 0x14;
            }
            break;
        case 20:
            if (Sce_flag_test(0x611))
            {
                Message_event_set(&wp->position, 2, 0, 0x49);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 21:
            if (Message_event[0] == 0)
            {
                Sce_flag_on(0x612);
                wp->routine_0++;
            }
            break;
        case 22:
            if (Sce_flag_test(0x613))
            {
                Message_event_set(&wp->position, 2, 0, 0x4B);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 1;
                wp->routine_0++;
            }
            break;
        case 23:
            if (Message_event[0] == 0)
            {
                Sce_flag_on(0x614);
                wp->routine_0++;
            }
            break;
        case 24:
            if (Sce_flag_test(0x20))
            {
                step           = Muku(&wp->position, &wp->goal_C4, wp->rotation.y, wp->turn_64);
                wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
                if (step == 0)
                {
                    EM_Char_Set(wp, 2, 0);
                    wp->velocity.v.x = 0x140;
                    wp->routine_1    = 1;
                    wp->routine_2    = 0x28;
                    wp->routine_0++;
                }
            }
            break;
        case 25:
            if (--wp->routine_2 == 0)
            {
                wp->routine_0++;
            }
            else
            {
                Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
                if (wp->frame_A4 == 3 || wp->frame_A4 == 10)
                {
                    Sound_call2(0x10C, &wp->position);
                }
            }
            break;
        case 26:
            Close_EM_WORK(wp);
            break;
    }
}

void st04_em16_02_init(ST04_ACTOR *wp)
{
    sint16 temp_v0;

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}
