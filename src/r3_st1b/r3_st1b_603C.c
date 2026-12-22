#include "common.h"
#include "st1b.h"

#ifdef __wasm32__
void Sce_flag_off(sint32 flag);
#endif

void st1b_em11_00_init(STAGE_WORK *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st1b_actor_anim_1_60ac(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st1b_em11_00_pose_1(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 8, 0);
            wp->routine_2++;
            return;
        case 1:
            if (*wp->anim_98 == 0x12)
            {
                wp->routine_2 = 0;
            }
            return;
    }
}

void st1b_em11_00_main(STAGE_OBJ *wp)
{
    st1b_em11_00_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x11, id2 0x00.
void st1b_em11_00_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_em11_00_init(wp);
    }
    st1b_em11_00_main(wp);
}

void st1b_em14_00_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st1b_actor_anim_15_6284(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x15, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_16_62d0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_17_631c(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x17, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_18(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x18, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_19_63b4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x19, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_1d(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x1DU, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_1a_644c(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x1A, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_1b(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x1BU, 0);
        wp->routine_2++;
    }
}

void st1b_em14_00_main(ST1B_VIEW *wp)
{
    st1b_em14_00_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b[1] == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed, &wp->position);
        EM_Char_Move(wp);
    }
    if (wp->u_C.b[0] != 0)
    {
        wp->u_C.b[3] = (wp->u_C.b[3] + 1) & 0x1F;
        wp->value_FC = D_8010E724[wp->u_C.b[2]][wp->u_C.b[3]];
    }
    else
    {
        wp->value_FC = D_8010E764[wp->u_C.b[2]];
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x14, id2 0x00.
void st1b_em14_00_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_em14_00_init(wp);
    }
    st1b_em14_00_main(wp);
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x25, id2 0x05.
void st1b_em25_05_move(ST1B_VIEW *wp)
{
    uint8 temp_v0;

    wp->position_prev           = wp->position;
    wp->position_fixed_prev.x   = wp->position_fixed.x;
    wp->position_fixed_prev.y   = wp->position_fixed.y;
    wp->position_fixed_prev.z   = wp->position_fixed.z;
    wp->position_fixed_prev.pad = wp->position_fixed.pad;
    wp->rotation_prev           = wp->rotation;
    st1b_em25_05_tbl[wp->routine_0](wp);
    if ((uint8)wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    temp_v0 = wp->routine_1;
    if (temp_v0 != 0)
    {
        EM_Char_Move(wp);
        return;
    }
    wp->routine_1 = temp_v0 + 1;
}

void st1b_em25_05_init(ST1B_ACTOR *wp)
{
    sint32 y;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    wp->turn_64 =
        STCOM_ABS((sint16)Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800)) >> 3;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 16;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
}

void st1b_em25_05_main(ST1B_ACTOR *wp)
{
    STCOM_FIXED_VECTOR cam;
    STAGE_PL_VIEW *pl;
    sint16 step;
    sint16 pl_step;
    pl = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->value_C   = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            if (Fade_busy == 0)
            {
                pl->demo_seq_no = 0x30;
                cam.x           = wp->joint_180.x;
                cam.y           = wp->joint_180.y - 0x20;
                cam.z           = wp->joint_180.z;
                Camera_move_set_pause(
                    &cam, 0x100, Calc_degree2(&pl->position, &wp->position) + 0x800,
                    Camera_work.height_14);
                pl->flags_0 &= ~2;
                wp->routine_2++;
            }
            break;
        case 2:
            step            = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            pl_step         = Muku(&pl->position, &wp->position, pl->rotation.y, wp->turn_64);
            wp->rotation.y  = (wp->rotation.y + step) & 0xFFF;
            pl->rot_saved_y = (pl->rot_saved_y + pl_step) & 0xFFF;
            if (step + pl_step == 0 && !Camera_moving())
            {
                MojiTaskExec2(0, 0x35);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 0;
                wp->routine_2++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_return_resume();
                wp->routine_2++;
            }
            break;
        case 4:
            if (!Camera_moving())
            {
                Player_control_on(pl);
                pl->flags_0 |= 2;
                wp->routine_0 = wp->routine_1 = wp->routine_2 = wp->routine_3 = 0;
                wp->value_D = wp->value_E = wp->value_F = wp->timer_C = 0;
                wp->value_4                                           = 1;
            }
            break;
    }
}

void st1b_em25_05_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1b_em25_00_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st1b_actor_anim_14(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x14, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_15_6afc(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x15, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_16_6b48(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_17_6b94(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x17, 0);
        wp->routine_2++;
    }
}

void st1b_actor_anim_1a_6be0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x1A, 0);
        wp->routine_2++;
    }
}

void st1b_em25_00_pose_5(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x18, 0);
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 > 0x30)
            {
                Obj_pos_set(wp, -0x40, 0, 0);
            }
            if (*wp->anim_98 == 0x45)
            {
                EM_Char_Set(wp, 0x19, 0);
                wp->routine_2++;
            }
            break;
        case 2:
            Obj_pos_set(wp, -0x40, 0, 0);
            break;
    }
}

void st1b_actor_anim_19_6d08(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x19, 0);
        wp->routine_2++;
    }
}

void st1b_em25_00_main(STAGE_OBJ *wp)
{
    st1b_em25_00_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x25, id2 0x00.
void st1b_em25_00_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_em25_00_init(wp);
    }
    st1b_em25_00_main(wp);
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x39, id2 0x01.
void st1b_em39_01_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st1b_em39_01_tbl[wp->routine_0](wp);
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

void st1b_em39_01_main(ST1B_ACTOR *wp)
{
    STAGE_PL_VIEW *pl;
    pl = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            st1b_em39_01_init(wp);
            wp->routine_1++;
            break;
        case 1:
            if (st1b_stcom04_talk_check(wp) == 0)
            {
                break;
            }
            wp->routine_1++;
            break;
        case 2:
            if (Camera_moving() != 0)
            {
                break;
            }
            Message_event_set(&wp->position, 5, 0, wp->timer_C);
            wp->routine_1++;
            break;
        case 3:
            if (Moji_flag & 0x8000000)
            {
                break;
            }
            Camera_return_resume();
            wp->routine_1++;
            break;
        case 4:
            if (Camera_moving() != 0)
            {
                break;
            }
            if (*(uint8 *)&Moji_flag == 0)
            {
                wp->routine_1++;
                Room_work.routine_4 = 0;
                Sce_flag_off(0x1FF);
            }
            else
            {
                pl->flags_bd &= ~0x40;
                wp->routine_1 = 0;
            }
            pl->flags_0 |= 2;
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st1b_em39_01_init(ST1B_VIEW *wp)
{
    sint16 temp_v0;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->value_64   = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158        = 0x02000200;
    wp->u_15C.w[0]       = 0x200;
    wp->u_15C.h[1]       = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->vec_AC.z         = 0;
    wp->vec_AC.pad       = 0;
    wp->value_10         = (sint32)st1b_em39_01_box;
    EM_Char_Set(wp, 3, 0);
    wp->routine_2 = 0;
}

sint32 st1b_stcom04_talk_check(ST1B_ACTOR *wp)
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
        st1b_stcom04_cam_target.x = wp->joint_180.x;
        st1b_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st1b_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st1b_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}
