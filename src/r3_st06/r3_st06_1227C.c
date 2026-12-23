#include "common.h"
#include "st06.h"

void st06_em24_03_action_2(ST06_ACTOR *wp)
{
    sint16 turn;

    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            wp->turn_64 = 0x20;
            // fall through
        case 1:
            turn = Muku(&wp->position, &st06_em24_03_look_pos,
                        (wp->rotation.y + wp->ctl.timer_A) & 0xFFF, wp->turn_64);
            wp->ctl.timer_A = (wp->ctl.timer_A + turn) & 0xFFF;
            if (turn == 0)
            {
                wp->anim_AC = 0;
                wp->routine_2++;
                Sce_flag_on(0x609);
            }
            break;
        case 2:
            break;
    }
}

void st06_em24_03_action_3(ST06_ACTOR *wp)
{
    sint32 dx;
    sint32 dz;

    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x2C;
            wp->turn_64      = st06_em24_03_target_tbl[wp->value_D].pad;
            break;
        case 1:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call(0xD7, 0, 0);
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &st06_em24_03_target_tbl[wp->value_D],
                                                wp->rotation.y, wp->turn_64)) &
                0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, wp->velocity.v.z);
            dx = wp->position.x - st06_em24_03_target_tbl[wp->value_D].x;
            dz = wp->position.z - st06_em24_03_target_tbl[wp->value_D].z;
            if (dx * dx + dz * dz < st06_em24_03_range_tbl[wp->value_D])
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->routine_2++;
                Sce_flag_on(0x608);
            }
            break;
        case 2:
            break;
    }
}

sint32 st06_em24_03_talk_check(ST06_ACTOR *wp)
{
    if (STAGE_PL.target_184 == wp)
    {
        Sce_flag_on(0x605);
        Player_work.target_184 = NULL;
    }
    return 1;
}

void st06_em25_02_move(ST06_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st06_em25_02_variant_tbl[wp->variant_3](wp);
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

#ifdef __wasm32__
void st06_em25_02_init(ST06_ACTOR *wp);
#endif

void st06_em25_02_variant_0(ST06_ACTOR *wp)
{
    ST06_SCENE *scene;
    STCOM_PL_WORK *pl;
    sint16 turn;

    scene = (ST06_SCENE *)&Scene_work;
    pl    = &Player_work;
    if (scene->routine_0 == 0)
    {
        wp->routine_0 = 0xA;
    }
    switch (wp->routine_0)
    {
        case 0:
            st06_em25_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (STAGE_GAME.value_1 == 2)
            {
                MojiTaskExec2(0, 0x29);
                EM_Char_Set(wp, 8, 0);
                wp->routine_0++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                Sce_script_next();
                wp->routine_0++;
            }
            break;
        case 3:
            if (scene->sub_no_9 == 1)
            {
                wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                                 wp->rotation.y, wp->turn_64)) &
                                 0xFFF;
            }
            else
            {
                wp->routine_0++;
            }
            break;
        case 4:
            if (scene->sub_no_9 == 3)
            {
                wp->position.x = 0xA0;
                wp->position.z = -0x12C;
                wp->rotation.y = 0x700;
                wp->routine_0++;
            }
            break;
        case 5:
            if (scene->sub_no_9 == 5)
            {
                wp->routine_0++;
            }
            break;
        case 6:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0 && Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0x30);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x8000000))
            {
                if (!(Moji_flag & 0xFF))
                {
                    Sce_script_next();
                    wp->routine_0 = 0xA;
                }
                else
                {
                    turn = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
                    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
                    if (turn == 0 && Camera_moving() == 0)
                    {
                        MojiTaskExec2(0, 0x31);
                        EM_Char_Set(wp, 8, 0);
                        wp->routine_1 = 0;
                        wp->routine_0++;
                    }
                }
            }
            break;
        case 8:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_0 = 6;
            }
            break;
        case 10:
            wp->variant_3 = 1;
            wp->routine_0 = 1;
            wp->routine_1 = 0;
            break;
    }
}

void st06_em25_02_variant_1(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st06_em25_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st06_em25_02_stcom04_talk_check(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0 && Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0x49);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Camera_return_resume();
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

void st06_em25_02_init(ST06_ACTOR *wp)
{
    wp->rotation.x   = 0;
    wp->rotation.y   = 0x12C;
    wp->rotation.z   = 0;
    wp->turn_64      = 0x80;
    wp->velocity.v.z = 0;
    wp->velocity.v.y = 0;
    wp->velocity.v.x = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x2000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->data_10          = st06_em25_02_box;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

sint32 st06_em25_02_stcom04_talk_check(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        if ((sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
        {
            wp->turn_64 = (uint32) - (sint16)Muku(&wp->position, &pl->position,
                                                           wp->rotation.y, 0x800) >>
                          3;
        }
        else
        {
            wp->turn_64 =
                (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        st06_em25_02_stcom04_cam_target.x = wp->joint_180.x;
        st06_em25_02_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st06_em25_02_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st06_em25_02_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

void st06_em25_04_move(ST06_ACTOR *wp)
{
    wp->scale.v.pad = 0x4210;
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    st06_em25_04_variant_tbl[wp->variant_3](wp);
    if (wp->routine_1 != 0)
    {
        Solid_set(wp, 3, -1, 0);
    }
    else
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st06_em25_04_variant_0(STAGE_OBJ *wp)
{
    st06_em25_04_variant_0_tbl[wp->routine_0](wp);
}

void st06_em25_04_variant_1(STAGE_OBJ *wp)
{
    st06_em25_04_variant_1_tbl[wp->routine_0](wp);
}

void st06_em25_04_variant_0_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->data_10               = st06_em25_04_box;
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = 0;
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
    wp->turn_64               = 0x80;
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
    wp->routine_0++;
}

void st06_em25_04_talk_check(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_FIXED_VECTOR cam;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x80;
        cam.x = wp->joint_180.x;
        cam.y = wp->joint_180.y - 0x20;
        cam.z = wp->joint_180.z;
        Camera_move_set_pause(&cam, 0x100, Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        EM_Char_Set(wp, 1, 0);
        st06_em25_04_talk_angle = Calc_degree2(&wp->position, &pl->position);
        wp->routine_0           = 2;
        return;
    }
    if (wp->value_D == 0)
    {
        EM_Char_Move(wp);
        return;
    }
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
}

void st06_em25_04_walk(STAGE_OBJ *wp)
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

void st06_em25_04_variant_1_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->data_10               = st06_em25_04_box;
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = 0;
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
    wp->turn_64               = 0x80;
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
    wp->routine_0++;
}

void st06_em25_04_face_player(ST06_ACTOR *wp)
{
    sint16 turn;

    turn           = Muku_angle(st06_em25_04_talk_angle, wp->rotation.y, wp->turn_64);
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (turn == 0 && Camera_moving() == 0)
    {
        Message_event_set(&wp->position, 3, 0, wp->timer_C);
        EM_Char_Set(wp, 8, 0);
        wp->routine_1 = 1;
        wp->routine_0++;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st06_em25_04_talk(STAGE_OBJ *wp)
{
    if ((sint8)*Message_event == 0)
    {
        Camera_return_resume();
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
        return;
    }
    EM_Char_Move(wp);
}

void st06_em25_04_turn_back(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    turn           = Muku_angle(wp->rotation_prev.y, wp->rotation.y, wp->turn_64);
    pl             = &Player_work;
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (turn == 0 && Camera_moving() == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_1 = 0;
        pl->flags_bd &= ~0x80;
        pl->flags_0 |= 2;
        wp->routine_0 = 1;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st06_em25_0b_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    st06_em25_0b_variant_tbl[wp->variant_3](wp);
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
        Model_Shadow_Trans(wp, 0x50, 0x200, 0);
    }
    wp->anim_prev_AD = wp->anim_AC;
}

void st06_em25_0b_variant_0(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st06_em25_0b_model_init(wp);
        wp->routine_0++;
    }
}

void st06_em25_0b_variant_1(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st06_em25_0b_model_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st06_em25_0b_talk_start(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0 && Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0x13);
                wp->anim_AC = 8;
                wp->routine_0++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x80;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st06_em25_0b_model_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x2000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    wp->data_10          = st06_em25_0b_box;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->anim_AC          = 0;
    wp->anim_prev_AD     = 0xFF;
}

sint32 st06_em25_0b_talk_start(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        if ((sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
        {
            wp->turn_64 = (uint32) - (sint16)Muku(&wp->position, &pl->position,
                                                           wp->rotation.y, 0x800) >>
                          3;
        }
        else
        {
            wp->turn_64 =
                (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x80;
        st06_em25_0b_cam_target.x = wp->joint_180.x;
        st06_em25_0b_cam_target.y = wp->joint_180.y - 0x20;
        st06_em25_0b_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st06_em25_0b_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

void st06_em26_04_move(ST06_ACTOR *wp)
{
    wp->scale.v.pad = 0x4210;
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    st06_em26_04_variant_tbl[wp->variant_3](wp);
    if (wp->routine_1 != 0)
    {
        Solid_set(wp, 3, -1, 0);
    }
    else
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st06_em26_04_variant_0(STAGE_OBJ *wp)
{
    st06_em26_04_variant_0_tbl[wp->routine_0](wp);
}

void st06_em26_04_variant_1(STAGE_OBJ *wp)
{
    st06_em26_04_variant_1_tbl[wp->routine_0](wp);
}

void st06_em26_04_variant_0_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->data_10               = st06_em26_04_box;
    wp->scale.words[0]        = 0x1D701D7;
    wp->scale.words[1]        = 0x1D7;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = 0;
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
    wp->turn_64               = 0x80;
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
    wp->routine_0++;
}

void st06_em26_04_talk_check(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_FIXED_VECTOR cam;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x80;
        cam.x = wp->joint_180.x;
        cam.y = wp->joint_180.y - 0x20;
        cam.z = wp->joint_180.z;
        Camera_move_set_pause(&cam, 0x100, Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        EM_Char_Set(wp, 1, 0);
        st06_em26_04_talk_angle = Calc_degree2(&wp->position, &pl->position);
        wp->routine_0           = 2;
        return;
    }
    if (wp->value_D == 0)
    {
        EM_Char_Move(wp);
        return;
    }
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
}

void st06_em26_04_walk(STAGE_OBJ *wp)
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

void st06_em26_04_variant_1_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->data_10               = st06_em26_04_box;
    wp->scale.words[0]        = 0x1D701D7;
    wp->scale.words[1]        = 0x1D7;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = 0;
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
    wp->turn_64               = 0x80;
    EM_Char_Set(wp, wp->value_E, 0);
    wp->value_D = 0;
    wp->routine_0++;
}

void st06_em26_04_face_player(ST06_ACTOR *wp)
{
    sint16 turn;

    turn           = Muku_angle(st06_em26_04_talk_angle, wp->rotation.y, wp->turn_64);
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (turn == 0 && Camera_moving() == 0)
    {
        Message_event_set(&wp->position, 1, 0, wp->timer_C);
        EM_Char_Set(wp, 8, 0);
        wp->routine_1 = 1;
        wp->routine_0++;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st06_em26_04_talk(STAGE_OBJ *wp)
{
    if ((sint8)*Message_event == 0)
    {
        Camera_return_resume();
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
        return;
    }
    EM_Char_Move(wp);
}

void st06_em26_04_turn_back(ST06_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    turn           = Muku_angle(wp->rotation_prev.y, wp->rotation.y, wp->turn_64);
    pl             = &Player_work;
    wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    if (turn == 0 && Camera_moving() == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_1 = 0;
        pl->flags_bd &= ~0x80;
        pl->flags_0 |= 2;
        wp->routine_0 = 1;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st06_em28_02_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st06_em28_02_tbl[wp->routine_0](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_2 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_2++;
    }
}

void st06_em28_02_init(ST06_ACTOR *wp)
{
    STCOM_FIXED_VECTOR unused; // retail's frame has room for it

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->scale.v.pad           = 0x4210;
    wp->position.y            = Scr_height_check(wp);
    wp->position_fixed.y      = wp->position.y << 16;
    wp->box_78                = st06_em28_02_box;
    wp->life_6E               = 0;
    wp->life_max_B0           = 0;
    wp->life_prev_B2          = 0;
    wp->data_10               = NULL;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 2, 0);
}

void st06_em28_02_main(ST06_OBJ *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (Fade_busy == 0)
            {
                MojiTaskExec2(0, 0x12);
                wp->routine_1++;
                Sound_call(0x16F, 0, 0);
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                wp->vel_xy_44.half[0] = 0x200;
                wp->u_C.b.byte_C      = -0x60;
                wp->routine_1++;
            }
            break;
        case 2:
            if (--wp->u_C.b.byte_C == 0)
            {
                Sce_script_next();
                wp->u_C.b.byte_C      = 3;
                wp->vel_xy_44.half[0] = 0;
                wp->routine_1++;
            }
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0x112, &wp->position);
                if (!(rand() & 3))
                {
                    Sound_call2(0x171, &wp->position);
                }
            }
            // fall through
        case 3:
            if (STAGE_SCENE_PTR->u_8.b.sub_no == 2)
            {
                MojiTaskExec2(0, 0x14);
                wp->position.x         = 0x1EA;
                wp->position.y         = -1;
                wp->position.z         = -0x1371;
                wp->vel_xy_44.half[0]  = 0x140;
                wp->u_C.b.byte_C       = -0x22;
                wp->rotation.y         = 0;
                wp->position_fixed.v.x = wp->position.x << 16;
                wp->position_fixed.v.y = wp->position.y << 16;
                wp->position_fixed.v.z = wp->position.z << 16;
                wp->routine_1++;
            }
            break;
        case 4:
            if (--wp->u_C.b.byte_C == 0)
            {
                wp->routine_0 = 2;
                wp->routine_1 = 0;
            }
            if (wp->step_flag_A6 != 0)
            {
                Sound_call(0x112, 0, 0);
                if (!(rand() & 3))
                {
                    Sound_call(0x171, 0, 0);
                }
            }
            break;
    }
    Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
}

void st06_em28_02_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st06_em2a_01_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st06_em2a_01_tbl[wp->routine_0](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_2 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_2++;
    }
}

void st06_em2a_01_init(ST06_ACTOR *wp)
{
    STCOM_FIXED_VECTOR unused; // retail's frame has room for it

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->scale.v.pad           = 0x4210;
    wp->position.y            = Scr_height_check(wp);
    wp->position_fixed.y      = wp->position.y << 16;
    wp->box_78                = st06_em2a_01_box;
    wp->life_6E               = 0;
    wp->life_max_B0           = 0;
    wp->life_prev_B2          = 0;
    wp->data_10               = NULL;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 2, 0);
}

void st06_em2a_01_main(ST06_OBJ *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (Fade_busy == 0)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                wp->vel_xy_44.half[0] = 0x200;
                wp->u_C.b.byte_C      = -0x60;
                wp->routine_1++;
            }
            break;
        case 2:
            if (--wp->u_C.b.byte_C == 0)
            {
                wp->u_C.b.byte_C      = 3;
                wp->vel_xy_44.half[0] = 0;
                wp->routine_1++;
            }
            break;
        case 3:
            if (STAGE_SCENE_PTR->u_8.b.sub_no == 2)
            {
                wp->position.x         = 0x1EA;
                wp->position.y         = -1;
                wp->position.z         = -0x130D;
                wp->vel_xy_44.half[0]  = 0x140;
                wp->u_C.b.byte_C       = -0x22;
                wp->rotation.y         = 0;
                wp->position_fixed.v.x = wp->position.x << 16;
                wp->position_fixed.v.y = wp->position.y << 16;
                wp->position_fixed.v.z = wp->position.z << 16;
                wp->routine_1++;
            }
            break;
        case 4:
            if (--wp->u_C.b.byte_C == 0)
            {
                wp->routine_0 = 2;
                wp->routine_1 = 0;
            }
            break;
    }
    Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
}

void st06_em2a_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st06_em2d_move(STAGE_OBJ *wp)
{
    st06_em2d_variant_tbl[wp->variant_3](wp);
}

void st06_em2d_variant_0(STAGE_OBJ *wp)
{
    st06_em2d_variant_0_tbl[wp->routine_0](wp);
    st06_em2d_cue_update(wp);
}

void st06_em2d_variant_0_init(ST06_OBJ *wp)
{
    ST06_ANIM *anim;

    if (wp->routine_1 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = NULL;
        wp->position.y += Scr_height_check(wp);
        wp->position_fixed.v.y = wp->position.y << 16;
        anim                   = &st06_em2d_anim_tbl[wp->routine_0];
        EM_Char_Set(wp, anim->anim_0, anim->arg_1);
        wp->u_C.b.byte_D = 0;
        wp->u_E.b.byte_E = 1;
        wp->u_E.b.byte_F = 0;
        wp->routine_1++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        EM_Char_Move(wp);
        if (STAGE_SCENE_PTR->u_8.b.sub_no == 1)
        {
            wp->routine_1 = 0;
            wp->routine_0++;
        }
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st06_em2d_variant_0_state_1(ST06_OBJ *wp)
{
    ST06_ANIM *anim;

    if (wp->routine_1 == 0)
    {
        anim = &st06_em2d_anim_tbl[wp->routine_0];
        EM_Char_Set(wp, anim->anim_0, anim->arg_1);
        wp->u_C.b.byte_C = anim->loops_2;
        wp->routine_1++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        if (wp->routine_0 == 2 && wp->frame_A4 == 0x17)
        {
            wp->part_100[3].mesh_0 = 0xC;
        }
        if (wp->step_ctl_A7 == -1)
        {
            if (wp->u_C.ub.byte_C == 0)
            {
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            else
            {
                wp->u_C.ub.byte_C--;
            }
        }
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st06_em2d_variant_0_state_8(STAGE_OBJ *wp)
{
    ST06_ANIM *anim;

    if (wp->routine_1 == 0)
    {
        anim = &st06_em2d_anim_tbl[wp->routine_0];
        EM_Char_Set(wp, anim->anim_0, anim->arg_1);
        wp->routine_1++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st06_em2d_cue_update(ST06_ACTOR *wp)
{
    ST06_CUE *cue;

    cue = &st06_em2d_cue_tbl[wp->value_D];
    if (cue->scene_0 != 0xFF && Scene_work.u_8.b.sub_no == cue->scene_0 &&
        Scene_work.frame_10 == cue->frame_2)
    {
        wp->value_D++;
        wp->value_F = 0;
        wp->value_E = wp->value_E == 0;
    }
    if (wp->value_E != 0)
    {
        if (wp->value_F == 0)
        {
            wp->mesh_FC = (wp->mesh_FC == 0xB) ? 1 : 0xB;
        }
        wp->value_F = (wp->value_F + 1) & 3;
    }
    else
    {
        wp->mesh_FC = 0xB;
        wp->value_F = 0;
    }
}

void st06_em2e_move(STAGE_OBJ *wp)
{
    st06_em2e_tbl[wp->routine_0](wp);
}

void st06_em2e_init(ST06_BEAM *wp)
{
    STCOM_SVECTOR ahead;
    STCOM_FIXED_VECTOR unused; // retail's frame has room for it
    STCOM_FIXED_VECTOR dir;

    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->box_78         = NULL;
    wp->value_10       = 0;
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    wp->box_78         = NULL;
    wp->value_10       = 0;
    wp->rotation.z     = 0;
    wp->rotation.y &= 0xFFF;
    wp->rotation.x &= 0xFFF;
    wp->rotation.y += Muku(&wp->position, ST06_PL_JOINT, wp->rotation.y, 0x200);
    wp->rotation.x += Muku_elevation(&wp->position, ST06_PL_JOINT, 0xC00, 0x400);
    wp->parts_2C8.origin_0 = wp->position;
    wp->parts_2C8.mask_10  = 0;
    wp->parts_2C8.lit_14   = 0;
    wp->parts_2C8.hit_8    = 0;
    wp->parts_2C8.value_C  = 0;
    wp->routine_3          = 0;
    wp->routine_0++;
    EM_Char_Set2(wp, 0, 0);
    EM_World_Pos_Calc_YXZ(wp);
    ahead.x = 0;
    ahead.y = 0;
    ahead.z = -0x1000;
    ApplyMatrix(&wp->matrix_160, &ahead, &dir);
    VectorNormalS(&dir, &wp->dir_44);
}

void st06_em2e_state_1(STAGE_OBJ *wp)
{
    wp->routine_0++;
}

void st06_em2e_state_2(STAGE_OBJ *wp)
{
    wp->routine_0++;
    Sound_call2(0xFF, &wp->position);
}

void st06_em2e_extend(ST06_BEAM *wp)
{
    sint32 d;

    wp->position_prev = wp->position;
    st06_em2e_segment_open(wp, wp->routine_3);
    d              = ++wp->routine_3 * 100;
    wp->position.x = wp->parts_2C8.origin_0.x + ((wp->dir_44.x * d) >> 12);
    wp->position.y = wp->parts_2C8.origin_0.y + ((wp->dir_44.y * d) >> 12);
    wp->position.z = wp->parts_2C8.origin_0.z + ((wp->dir_44.z * d) >> 12);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
    if (st06_em2e_wall_check(wp))
    {
        Sound_key_off_voice(0x12);
        Sound_call2(0x140, &wp->position);
        wp->position_prev = wp->position;
        wp->routine_0 += 2;
        EM_Char_Set2(wp, 2, 0);
        EM_World_Pos_Calc_YXZ(wp);
        wp->routine_3 *= 2;
        return;
    }
    if (wp->routine_3 >= 0x14)
    {
        Sound_key_off_voice(0x12);
        wp->routine_0++;
        EM_Char_Set2(wp, 1, 0);
        EM_World_Pos_Calc_YXZ(wp);
        wp->routine_2 = 0xF;
    }
    st06_em2e_atari_set(wp);
    wp->parts_2C8.lit_14 = wp->routine_3 * 2;
}

void st06_em2e_hold(ST06_BEAM *wp)
{
    if (wp->step_ctl_A7 < 0 && --wp->routine_2 == 0)
    {
        Sound_call2(0x140, &wp->position);
        wp->position_prev = wp->position;
        wp->routine_0++;
        EM_Char_Set2(wp, 2, 0);
        EM_World_Pos_Calc_YXZ(wp);
        wp->routine_3 *= 2;
    }
    else
    {
        EM_Char_Move2(wp);
        EM_World_Pos_Calc_YXZ(wp);
        st06_em2e_atari_set(wp);
    }
}

void st06_em2e_retract(ST06_BEAM *wp)
{
    ST06_PARTS *parts;
    sint32 d;

    parts = &wp->parts_2C8;
    if (wp->step_ctl_A7 < 0)
    {
        wp->position_prev = wp->position;
        st06_em2e_segment_close(wp, wp->routine_3 >> 1);
        d              = --wp->routine_3 * 0x32;
        wp->position.x = wp->parts_2C8.origin_0.x + ((wp->dir_44.x * d) >> 12);
        wp->position.y = wp->parts_2C8.origin_0.y + ((wp->dir_44.y * d) >> 12);
        wp->position.z = wp->parts_2C8.origin_0.z + ((wp->dir_44.z * d) >> 12);
        if (wp->routine_3 == 0)
        {
            wp->routine_0++;
        }
    }
    parts->lit_14 = wp->routine_3;
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st06_em2e_close(STAGE_OBJ *wp)
{
    wp->u_C.b.byte_C = 1;
    Close_EM_WORK(wp);
    Sound_key_off_voice(0x12);
}

sint32 st06_em2e_wall_check(ST06_BEAM *wp)
{
    if (!(wp->parts_2C8.hit_8 & 0xFF000000))
    {
        return Scr_line_check(wp) != 0;
    }
    return 1;
}

void st06_em2e_atari_set(ST06_BEAM *wp)
{
    Set_Atari(&wp->pos_1A0, 0x20, 0, 0xA000, wp->work_id_1, &wp->parts_2C8.hit_8, 0x64000010, 0,
                  0);
    wp->parts_2C8.hit_8 = 0;
}

void st06_em2e_segment_open(ST06_BEAM *wp, uint8 index)
{
    ST06_10C *part;

    part = (ST06_10C *)Open_SHL_WORK();
    if (part != NULL)
    {
        part->flags_0     = 1;
        part->kind_2      = 0x16;
        part->variant_3   = index;
        part->owner_B8    = wp;
        part->position_AC = wp->position;
        part->rotation    = wp->rotation;
        part->color_B4    = 0x808080;
        wp->parts_2C8.mask_10 |= 1 << index;
    }
}

void st06_em2e_segment_close(ST06_BEAM *wp, sint32 arg1)
{
    wp->parts_2C8.mask_10 &= ~(1 << arg1);
}

void st06_em2f_move(ST06_OBJ *wp)
{
    sint8 temp_v0;
    uint8 temp_v0_2;

    if ((uint8)wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x100, 0);
    }
    st06_em2f_tbl[wp->routine_0](wp);
    temp_v0          = (uint8)wp->u_E.b.byte_E + 1;
    wp->u_E.b.byte_E = temp_v0;
    if (temp_v0 >= 3)
    {
        wp->u_E.b.byte_E = 0;
        temp_v0_2        = wp->value_FC + 1;
        wp->value_FC     = temp_v0_2;
        if ((uint32)(temp_v0_2 & 0xFF) >= 5)
        {
            wp->value_FC = 1;
        }
    }
}

void st06_em2f_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->scale.words[0]    = 0x2000200;
    wp->scale.words[1]    = 0x200;
    wp->scale.v.pad       = 0x4210;
    wp->box_78            = 0;
    wp->value_10          = 0;
    wp->vel_xy_44.half[0] = 0;
    wp->vel_xy_44.half[1] = 0;
    wp->vel_z_48.half[0]  = 0;
    wp->acc_xy_4C.half[0] = 0;
    wp->acc_xy_4C.half[1] = 0;
    wp->acc_z_50          = 0;
    EM_Char_Set(wp, 0x10, 0);
    if ((uint8)wp->u_C.b.byte_C != 0xFF)
    {
        wp->routine_0++;
    }
    else
    {
        *(uint32 *)&wp->routine_0 = 0;
        wp->routine_0             = 6;
    }
    *(uint32 *)&wp->u_C = 0;
}

void st06_em2f_walk_in(STAGE_OBJ *wp)
{
    uint8 temp_v0;

    EM_Char_Move(wp);
    Obj_pos_set(wp, 0x61, 0, 0);
    temp_v0          = (uint8)wp->u_E.b.byte_F;
    wp->u_E.b.byte_F = temp_v0 + 1;
    if ((sint8)temp_v0 == 0x2D)
    {
        wp->routine_0++;
    }
}

void st06_em2f_idle(STAGE_OBJ *wp)
{
    EM_Char_Move(wp);
}

void st06_em2f_rise(STAGE_OBJ *wp)
{
    wp->position_fixed.v.y -= 0x400000;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st06_em2f_ride(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;

    obj                    = STAGE_SCENE.slot_24[0];
    wp->position           = obj->position;
    wp->position_fixed.v.x = obj->position_fixed.v.x;
    wp->position_fixed.v.y = obj->position_fixed.v.y + 0x02600000;
    wp->position_fixed.v.z = obj->position_fixed.v.z;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st06_em2f_shake(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;

    obj                    = STAGE_SCENE_OBJ(0);
    wp->position_fixed.v.x = obj->position_fixed.v.x;
    wp->position_fixed.v.z = obj->position_fixed.v.z;
    wp->u_E.b.byte_F ^= 1;
    if (wp->u_E.b.byte_F & 1)
    {
        wp->position_fixed.v.x += -0x80000;
    }
    else
    {
        wp->position_fixed.v.x += 0x80000;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st06_em2f_drop(STAGE_OBJ *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->routine_1++;
            wp->routine_2         = 0x1E;
            wp->routine_3         = 3;
            wp->vel_xy_44.half[1] = -0x40;
            wp->vel_xy_44.half[0] = 0;
            wp->acc_xy_4C.half[1] = 2;
            // fall through
        case 1:
            Obj_pos_set(wp, (sint16)(wp->vel_xy_44.half[0] << 4),
                          (sint16)(wp->vel_xy_44.half[1] << 4), 0);
            wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
            if (Scr_collision_check(wp) & 0x1000)
            {
                Sound_call2(0x155, &wp->position);
                wp->vel_xy_44.half[1] = -0x40;
                wp->acc_xy_4C.half[1] <<= 1;
                if (--wp->routine_3 == 0)
                {
                    wp->routine_1++;
                }
            }
            if (wp->routine_2 == 0)
            {
                Sce_flag_on(0x640);
                Sce_flag_on(0x51);
                wp->routine_2++;
            }
            else
            {
                wp->routine_2--;
            }
            break;
        case 2:
            break;
    }
    EM_Char_Move(wp);
}

void st06_em32_01_move(STAGE_OBJ *wp)
{
    wp->scale.v.pad = 0x4210;
    st06_em32_01_tbl[wp->routine_0](wp);
}

void st06_em32_01_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->rotation.y        = 0xC00;
    wp->scale.words[1]    = 0x200;
    wp->vel_xy_44.half[0] = 0x1640;
    wp->vel_xy_44.half[1] = -0x10B0;
    wp->acc_xy_4C.half[0] = -0x40;
    wp->box_78            = 0;
    wp->value_10          = 0;
    wp->scale.words[0]    = 0x2000200;
    wp->vel_z_48.half[0]  = 0;
    wp->acc_xy_4C.half[1] = 0x30;
    wp->acc_z_50          = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st06_em32_01_idle(STAGE_OBJ *wp)
{
    EM_Char_Move(wp);
}

void st06_em32_01_fly_away(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
    wp->position_fixed.v.y -= wp->vel_xy_44.half[1] << 12;
    wp->position.y = wp->position_fixed.v.y >> 16;
    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    EM_Char_Move(wp);
}

void st06_em32_01_return_start(ST06_10C *wp)
{
    wp->acc_x_4C  = -0x40;
    wp->routine_0 = 4;
    EM_Char_Move(wp);
}

void st06_em32_01_return(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;

    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    Obj_pos_set(wp, (sint16)-wp->vel_xy_44.half[0], 0, 0);
    wp->position_fixed.v.y -= wp->vel_xy_44.half[1] << 12;
    wp->position.y = wp->position_fixed.v.y >> 16;
    EM_Char_Move(wp);
    obj                     = STAGE_SCENE_OBJ(1);
    obj->position_fixed.v.x = wp->position_fixed.v.x;
    obj->position_fixed.v.y = wp->position_fixed.v.y + 0x2600000;
    obj->position_fixed.v.z = wp->position_fixed.v.z;
    Obj_pos_adj_round(&obj->position_fixed.v, &obj->position);
}

void st06_em3f_move(STAGE_OBJ *wp)
{
    st06_em3f_variant_tbl[wp->variant_3](wp);
}

void st06_em3f_variant_0(ST06_ACTOR *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x4000400;
        wp->scale.words[1] = 0x400;
        wp->scale.v.pad    = 0x4210;
        wp->rotation.y     = 0x8C0;
        EM_Char_Set(wp, 3, 0);
        wp->routine_0++;
    }
    if ((Scene_work.frame_10 & 7) < 4)
    {
        wp->mesh_FC = 1;
    }
    else
    {
        wp->mesh_FC = 0xB;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    EM_Char_Move(wp);
}

void st06_em42_01_move(ST06_ACTOR *wp)
{
    wp->scale.v.pad = 0x4210;
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    st06_em42_01_tbl[wp->routine_0](wp);
    if (wp->routine_1 != 0)
    {
        Solid_set(wp, 3, -1, 0);
    }
    else
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st06_em42_01_init(ST06_ACTOR_B *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]        = 0x2000200;
    wp->scale.words[1]        = 0x200;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->box_78                = 0;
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

void st06_em42_01_main(STAGE_OBJ *wp)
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
