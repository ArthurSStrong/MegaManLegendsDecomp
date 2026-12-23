#include "common.h"
#include "st0f.h"

void st0f_em13_03_move(ST0F_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0f_em13_03_tbl[wp->routine_0](wp);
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

void st0f_em13_03_main(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;
    ST0F_CTL *ctl;
    sint16 turn;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_1)
    {
        case 0:
            st0f_em13_03_model_init(wp);
            wp->routine_1++;
            break;
        case 1:
            if (st0f_em13_03_stcom04_talk_check(wp))
            {
                wp->routine_1++;
            }
            break;
        case 2:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0)
            {
                if (Camera_moving() == 0)
                {
                    Message_event_set(&wp->position, 3, 0, st0f_em13_03_msg_get());
                    EM_Char_Set(wp, 8, 0);
                    wp->routine_2 = 0;
                    wp->routine_1++;
                }
            }
            break;
        case 3:
            if (Message_event[0] == 0)
            {
                Camera_return_resume();
                wp->routine_1++;
            }
            break;
        case 4:
            turn           = Muku_angle(ctl->angle_0, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0)
            {
                if (Camera_moving() == 0)
                {
                    pl->flags_bd &= ~0x40;
                    pl->flags_0 |= 2;
                    wp->routine_1 = 1;
                }
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st0f_em13_03_model_init(ST0F_OBJ *wp)
{
    wp->turn_64    = 0x80;
    wp->rotation.z = 0;
    wp->rotation.x = 0;
    wp->flags_0 |= 2;
    wp->ctl.angle_0 = wp->rotation.y;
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
    wp->data_10          = st0f_em13_03_box;
    EM_Char_Set(wp, 0, 0);
    wp->routine_2 = 0;
}

sint32 st0f_em13_03_stcom04_talk_check(ST0F_OBJ *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (pl->target_184 == wp)
    {
        wp->turn_64 =
            STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >> 3;
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        st0f_em13_03_stcom04_cam_target.x = wp->joint_180.x;
        st0f_em13_03_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st0f_em13_03_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st0f_em13_03_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

sint32 st0f_em13_03_msg_get(void)
{
    sint32 r;

    if (Sce_flag_test(0x211))
    {
        r = 0xA;
    }
    else if (Sce_flag_test(0x545))
    {
        r = 8;
    }
    else if (Sce_flag_test(0x209))
    {
        r = 7;
        Sce_flag_on(0x20A);
    }
    else
    {
        r = 5;
    }
    return r;
}

void st0f_em26_02_move(ST0F_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0f_em26_02_variant_tbl[wp->variant_3](wp);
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
