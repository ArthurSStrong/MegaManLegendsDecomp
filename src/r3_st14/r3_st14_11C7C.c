#include "common.h"
#include "st14.h"

void st14_shl23_move(ST14_PROP *wp)
{
    wp->position_prev           = wp->position;
    wp->position_fixed_prev.x   = wp->position_fixed.v.x;
    wp->position_fixed_prev.y   = wp->position_fixed.v.y;
    wp->position_fixed_prev.z   = wp->position_fixed.v.z;
    wp->position_fixed_prev.pad = wp->position_fixed.v.pad;
    wp->rotation_prev           = wp->rotation;
    st14_shl23_tbl[wp->routine_0](wp);
    if ((uint8)wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
}

void st14_shl23_init(ST14_PROP *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->rotation.x = 0;
    wp->rotation.y = 0x800;
    wp->rotation.z = 0;
    wp->flags_0 |= 6;
    wp->model.pos_AC = wp->position;
    RotMatrix(&wp->rotation, &wp->model.matrix_8C);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->model.matrix_8C, &scale);
    wp->model.color_B4 = 0x808080;
    Model_work_init(wp, &wp->variant_3);
    wp->data_78 = NULL;
    wp->data_10 = st14_shl23_box;
    wp->routine_0++;
}

void st14_shl23_main(STAGE_OBJ *wp)
{
    if (STAGE_PL.target_184 == wp && !Sce_flag_test(0x635))
    {
        Sce_flag_on(0x635);
        wp->routine_1 = 0;
        wp->routine_0++;
    }
    Solid_set(wp, 1, -1, 0);
}

void st14_shl23_close(ST14_PROP *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_1)
    {
        case 0:
            if (Player_control_off(pl))
            {
                Player_work.routine_0  = 3;
                Player_work.routine_1  = 0;
                Player_work.value_C    = 0;
                Message_event_set(&wp->position, 2, 0, 0xA);
                Player_work.target_184 = NULL;
                wp->routine_1++;
            }
            break;
        case 1:
            Player_work.demo_seq_no = 0x30;
            wp->routine_1++;
            break;
        case 2:
            if (Message_event[0] == 0)
            {
                Camera_return_resume();
                wp->routine_1++;
            }
            break;
        case 3:
            if (Camera_moving() == 0)
            {
                Player_control_on(pl);
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
                wp->routine_1 = 0;
            }
            break;
    }
}

void st14_shl28_move(ST14_PROP *wp)
{
    st14_shl28_tbl[wp->routine_0](wp);
}

void st14_shl28_init(ST14_PROP *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR scale;

    wp->data_78 = st14_shl28_box;
    wp->hit_BC  = 0;
    wp->hit_C0  = 0;
    wp->hit_C4  = 0;
    wp->hit_C8  = 0;
    wp->flags_0 |= 6;
    rot.x = (wp->angle_64.x + 0x400) & 0xFFF;
    rot.y = wp->angle_64.y & 0xFFF;
    rot.z = 0;
    RotMatrixYXZ(&rot, &wp->model.matrix_8C);
    scale.z = 0x100;
    scale.x = 0x100;
    scale.y = 0x200;
    ScaleMatrix(&wp->model.matrix_8C, &scale);
    wp->velocity.x = (uint32)(-rsin(wp->angle_64.y) * 25) >> 11;
    wp->velocity.y = 0;
    wp->velocity.z = (uint32)(-rcos(wp->angle_64.y) * 25) >> 11;
    wp->position.x += wp->velocity.x;
    wp->position.y += wp->velocity.y;
    wp->position.z += wp->velocity.z;
    wp->accel.x                = 0;
    wp->accel.y                = 0;
    wp->accel.z                = 0;
    wp->model.pos_AC.x         = wp->position.x;
    wp->model.pos_AC.y         = wp->position.y;
    wp->model.pos_AC.z         = wp->position.z;
    wp->position_fixed.v.x     = wp->position.x << 16;
    wp->position_fixed.v.y     = wp->position.y << 16;
    wp->position_fixed.v.z     = wp->position.z << 16;
    wp->position_fixed_prev    = wp->position_fixed.v;
    wp->position_prev          = wp->position;
    wp->model.color_B4         = 0x2808080;
    Model_work_init(wp, NULL);
    st14_shl28_atari_set(wp);
    wp->count_F = 0;
    wp->routine_0++;
}

void st14_shl28_main(ST14_PROP *wp)
{
    ST14_MODEL *model;
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR scale;
    sint32 level;

    model = &wp->model;
    if (Shot_map_check(wp, 0) || ++wp->count_F == 0x40)
    {
        Close_SHL_WORK(wp);
        return;
    }
    if (wp->count_F < 0x30)
    {
        wp->model.color_B4 = 0x2808080;
    }
    else
    {
        level              = (-0x80 - (wp->count_F - 0x30) * 8) & 0xFF;
        wp->model.color_B4 = 0x2000000 + (level << 16) + (level << 8) + level;
    }
    rot.x = (wp->angle_64.x + 0x400) & 0xFFF;
    rot.y = wp->angle_64.y & 0xFFF;
    rot.z = 0;
    RotMatrixYXZ(&rot, &wp->model.matrix_8C);
    scale.x = scale.z = (wp->count_F << 5) + 0x200;
    scale.y           = 0x200;
    ScaleMatrix(&wp->model.matrix_8C, &scale);
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->position_prev       = wp->position;
    wp->position_fixed.v.x += wp->velocity.x << 16;
    wp->position_fixed.v.y += wp->velocity.y << 16;
    wp->position_fixed.v.z += wp->velocity.z << 16;
    model->pos_AC.x = wp->position.x = wp->position_fixed.f.x.words.integer;
    model->pos_AC.y = wp->position.y = wp->position_fixed.f.y.words.integer;
    model->pos_AC.z = wp->position.z = wp->position_fixed.f.z.words.integer;
    if (wp->count_F < 0x3C)
    {
        st14_shl28_atari_set(wp);
    }
}

void st14_shl28_atari_set(ST14_PROP *wp)
{
    Set_Atari(&wp->position, wp->count_F * 3 + 0x40, 0, 0xA000, wp->work_id_1, &wp->hit_BC,
                  0x8000020, 0, 0x80);
    wp->hit_BC = 0;
    wp->hit_C0 = 0;
    wp->hit_C4 = 0;
    wp->hit_C8 = 0;
}
