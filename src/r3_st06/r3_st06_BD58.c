#include "common.h"
#include "st06.h"

void st06_em05_05_move(ST06_ACTOR *wp)
{
    wp->scale.v.pad = 0x4210;
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    st06_em05_05_variant_tbl[wp->variant_3](wp);
    if (wp->routine_1 != 0)
    {
        Solid_set(wp, 3, -1, 0);
    }
    else
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st06_em05_05_variant_0(STAGE_OBJ *wp)
{
    st06_em05_05_variant_0_tbl[wp->routine_0](wp);
}

void st06_em05_05_variant_1(STAGE_OBJ *wp)
{
    st06_em05_05_variant_1_tbl[wp->routine_0](wp);
}

// Statement order found by search; retail stores position_prev.z twice.
void st06_em05_05_variant_0_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->position_fixed.x      = wp->position.x << 16;
    wp->box_78                = NULL;
    wp->data_10               = NULL;
    wp->position_fixed.y      = wp->position.y << 16;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->position_fixed.z      = wp->position.z << 16;
    wp->position_fixed_prev.x = wp->position_fixed.x;
    wp->position_fixed_prev.y = wp->position_fixed.y;
    wp->position_prev.z       = wp->position.z;
    wp->scale.words[0]        = 0x2000200;
    wp->position_prev.x       = wp->position.x;
    wp->position_prev.y       = wp->position.y;
    wp->velocity.v.x          = 0;
    wp->position_prev.z       = wp->position.z;
    wp->rotation_prev.x       = wp->rotation.x;
    wp->rotation_prev.y       = wp->rotation.y;
    wp->velocity.v.y          = 0;
    wp->scale.words[1]        = 0x200;
    wp->rotation_prev.z       = wp->rotation.z;
    wp->scale.v.pad           = 0x4210;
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

void st06_em05_05_talk_check(ST06_ACTOR *wp)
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
        st06_em05_05_talk_angle = Calc_degree2(&wp->position, &pl->position);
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

void st06_em05_05_walk(STAGE_OBJ *wp)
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

void st06_em05_05_variant_1_init(ST06_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->data_10               = st06_em05_05_box;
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

void st06_em05_05_face_player(ST06_ACTOR *wp)
{
    sint16 turn;

    turn           = Muku_angle(st06_em05_05_talk_angle, wp->rotation.y, wp->turn_64);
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

void st06_em05_05_talk(STAGE_OBJ *wp)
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

void st06_em05_05_turn_back(ST06_ACTOR *wp)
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

void st06_em0b_move(STAGE_OBJ *wp)
{
    st06_em0b_variant_tbl[wp->variant_3](wp);
}

void st06_em0b_variant_0(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init2(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        EM_Char_Set(wp, 0, 0);
        wp->routine_0++;
        return;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    EM_Char_Move(wp);
}
