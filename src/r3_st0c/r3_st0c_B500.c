#include "common.h"
#include "st0c.h"

void st0c_obj_nop(void)
{
}

void st0c_w50_15_variant_0_1(STAGE_FX *wp)
{
    wp->value_38.half[0] += 2;
    if (--wp->value_38.half[1] == -100)
    {
        wp->routine_1++;
    }
}

void st0c_obj_nop_b54c(void)
{
}

void st0c_w50_15_variant_0_3(STAGE_FX *wp)
{
    wp->value_38.half[0] -= 2;
    if (++wp->value_38.half[1] == 0)
    {
        wp->routine_1 = 0;
    }
}

void st0c_w50_15_variant_0(STAGE_OBJ *wp)
{
    st0c_w50_15_variant_0_tbl[wp->routine_1](wp);
}

void st0c_obj_nop_b5bc(void)
{
}

void st0c_w50_15_variant_1_1(STAGE_FX *wp)
{
    wp->value_38.half[0] -= 2;
    if (++wp->value_38.half[1] == 100)
    {
        wp->routine_1++;
    }
}

void st0c_obj_nop_b608(void)
{
}

void st0c_w50_15_variant_1_3(STAGE_FX *wp)
{
    wp->value_38.words.fraction += 2;
    wp->value_38.words.integer--;
    if ((sint16)wp->value_38.words.fraction == 0)
    {
        wp->routine_1 = 0;
    }
}

void st0c_w50_15_variant_1(STAGE_OBJ *wp)
{
    st0c_w50_15_variant_1_tbl[wp->routine_1](wp);
}

void st0c_w50_15_variant_2_0(void)
{
}

void st0c_w50_15_variant_2_1(STAGE_OBJ *wp)
{
    wp->u_C.timer += 0x11;
}

void st0c_w50_15_variant_2(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        st0c_w50_15_variant_2_0();
        return;
    }
    st0c_w50_15_variant_2_1(wp);
}

void st0c_w50_15_move(ST0C_WHEEL *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR unused_sv; // unused: retail's frame has room for it and the two matrices below
    STAGE_PANEL_MATRIX rot;
    STAGE_PANEL_MATRIX unused_m[2];
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 4;
        Model_work_init(wp, &wp->variant_3);
        wp->value_10 = 0;
        wp->color_40 = 0x808080;
        wp->routine_0++;
    }
    st0c_w50_15_variant_tbl[wp->variant_3](wp);
    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[3] = 0;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    scale.x = scale.y = scale.z = 0x1000;
    ScaleMatrix(&wp->matrix.m, &scale);
    rot.words[0] = 0x1000;
    rot.words[2] = 0x1000;
    rot.words[4] = 0x1000;
    rot.words[1] = 0;
    rot.words[3] = 0;
    rot.words[5] = 0;
    rot.words[6] = 0;
    rot.words[7] = 0;
    RotMatrixZ(wp->angle_C, &rot.m);
    MulMatrix(&wp->matrix.m, &rot.m);
}
