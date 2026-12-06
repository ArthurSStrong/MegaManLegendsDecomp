#include "common.h"
#include "st03.h"

void st03_shl15_move(STAGE_PROP *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->rand_BE             = rand();
    st03_shl15_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    if (wp->flags_0 & 1)
    {
        ((ST03_DRAW3_FUNC)Solid_set)(wp, 1, -1);
    }
}

void st03_shl15_init(STAGE_PROP *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->position_AC = wp->position;
    wp->rotation.x  = 0;
    wp->rotation.z  = 0;
    wp->value_44    = 0;
    wp->value_48    = 0;
    wp->value_64    = 0;
    wp->value_70    = 0;
    wp->value_74    = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->flags_BC = 0;
    wp->u_C0.w   = 0;
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->value_6E              = 0x400;
    wp->data_78               = st03_shl15_box2;
    wp->data_10               = st03_shl15_box;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    wp->color_B4              = 0x808080;
    st03_shl15_main(wp);
}

void st03_shl15_main(STAGE_PROP *wp)
{
    st03_shl15_action_tbl[wp->routine_1](wp);
    wp->position_AC = wp->position;
    if (wp->flags_BC & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->flags_BC &= ~1;
    }
}

void st03_shl15_close(STAGE_OBJ *wp)
{
    Close_SHL_WORK(wp);
}

void st03_shl15_action_0(STAGE_PROP *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->u_C0.h[0] = 0;
            wp->value_44  = 0;
            wp->value_48  = 0;
            // fall through
        case 1:
            if (pl->target_184 == wp)
            {
                Message_event_set(&wp->position, 0, 0, wp->value_C);
                wp->routine_2++;
            }
            break;
        case 2:
            if (Message_event[0] == 0)
            {
                wp->routine_2--;
            }
            break;
    }
}
