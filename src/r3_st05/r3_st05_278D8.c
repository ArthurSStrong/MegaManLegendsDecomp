#include "common.h"
#include "st05.h"

void st05_w50_0e_move(STAGE_OBJ *wp)
{
    st05_w50_0e_tbl[wp->routine_0](wp);
}

void st05_w50_0e_init(STAGE_MATRIX_OBJ *wp)
{
    STCOM_FIXED_VECTOR scale;

    STAGE_MATRIX_IDENTITY(wp->matrix_18.w);
    wp->flags_0 |= 6;
    scale.z = 0x200;
    scale.y = 0x200;
    scale.x = 0x200;
    ScaleMatrix(&wp->matrix_18.m, &scale);
    Model_work_init(wp, NULL);
    wp->color_40 = 0x808080;
    wp->routine_0++;
}

void st05_w50_0e_main(STAGE_OBJ *wp)
{
    Solid_set(wp, 7, 0, 0);
}

void st05_w50_0f_move(STAGE_OBJ *wp)
{
    st05_w50_0f_tbl[wp->routine_0](wp);
}

void st05_w50_0f_init(STAGE_OBJ50 *wp)
{
    if (wp->value_F != 0)
    {
        wp->matrix.words[0] = 0x1000;
        wp->matrix.words[2] = 0x1000;
        wp->matrix.words[4] = 0x1000;
        wp->matrix.words[1] = 0;
        wp->matrix.words[3] = 0;
        wp->matrix.words[5] = 0;
        wp->matrix.words[6] = 0;
        wp->matrix.words[7] = 0;
        wp->flags_0 |= 6;
        st05_w50_0f_scale_z = 0x400;
        st05_w50_0f_scale_y = 0x400;
        st05_w50_0f_scale.x = 0x400;
        ScaleMatrix(&wp->matrix.m, &st05_w50_0f_scale);
        Model_work_init(wp, NULL);
        st05_w50_0f_angle = 0;
        wp->color_40      = 0x808080;
        wp->value_E       = 0x10;
        wp->value_F       = 0;
        wp->routine_1     = 0;
        wp->routine_0++;
    }
}

void st05_w50_0f_main(STAGE_OBJ50 *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (wp->value_E != 0)
            {
                wp->value_E--;
                st05_w50_0f_angle -= 0x40;
            }
            else
            {
                wp->routine_1 = 1;
            }
            break;
        case 1:
            if (wp->value_F != 0)
            {
                wp->routine_1 = 2;
                wp->value_E   = 8;
                wp->value_F   = 0;
            }
            break;
        case 2:
            if (wp->value_E != 0)
            {
                wp->value_E--;
                st05_w50_0f_angle += 0x80;
            }
            else
            {
                wp->routine_0++;
            }
            break;
    }
    STAGE_MATRIX_IDENTITY_SCALAR(wp->matrix.words);
    RotMatrixX(st05_w50_0f_angle, &wp->matrix.m);
    ScaleMatrix(&wp->matrix.m, &st05_w50_0f_scale);
}

void st05_w50_0f_close(STAGE_50 *wp)
{
    Close_WORK_50(wp);
}
