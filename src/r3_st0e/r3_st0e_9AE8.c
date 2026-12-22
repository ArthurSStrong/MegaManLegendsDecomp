#include "common.h"
#include "st0e.h"

// The spark spinner: a model turning about y (a translucent copy turns with it) that draws
// in sparks. Variant 0 opens 7 sparks (effect kind 0x18, stcom34_move) aimed at its slot.
void st0e_spark_spinner_move(STAGE_OBJ *wp)
{
    st0e_spark_spinner_tbl[wp->routine_0](wp);
}

void st0e_spark_spinner_init(STAGE_SPIN *wp)
{
    STCOM_EFFECT *effect;
    STAGE_SPIN *child;
    uint32 i;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->color_40 = 0x2808080;
    wp->angle_4C = 0;
    if (wp->variant_3 == 0)
    {
        for (i = 0; i < 7; i++)
        {
            effect = Open_EFFECT_WORK();
            if (effect != NULL)
            {
                st0e_spark_spinner_sparks[i] = effect;
                effect->flags_0              = 1;
                effect->kind_2               = 0x18;
                effect->variant_3            = 0;
                effect->value_C              = wp->work_id_1;
            }
        }
    }
    child = (STAGE_SPIN *)Open_WORK_50();
    if (child != NULL)
    {
        child->flags_0   = wp->flags_0;
        child->kind_2    = wp->kind_2;
        child->variant_3 = 1;
        child->value_C   = 0;
        child->value_D   = 0;
        child->value_E   = 0;
        child->value_F   = 0;
        child->pos_38.x  = wp->pos_38.x;
        child->pos_38.y  = wp->pos_38.y;
        child->pos_38.z  = wp->pos_38.z;
        Model_work_init(child, &child->variant_3);
        child->color_40 = 0x2C808080;
        child->angle_4C = 0;
        child->routine_0++;
        wp->slot_48 = child;
        wp->value_D++;
    }
    wp->routine_0++;
}

void st0e_spark_spinner_main(STAGE_SPIN *wp)
{
    wp->matrix_18.w[1] = 0;
    wp->matrix_18.w[3] = 0;
    wp->matrix_18.w[5] = 0;
    wp->matrix_18.w[6] = 0;
    wp->matrix_18.w[7] = 0;
    wp->angle_4C += 0x20;
    wp->matrix_18.w[0] = 0x1000;
    wp->matrix_18.w[2] = 0x1000;
    wp->matrix_18.w[4] = 0x1000;
    RotMatrixY(wp->angle_4C, &wp->matrix_18.m);
    ScaleMatrix(&wp->matrix_18.m, &st0e_spark_spinner_scale);
}

void st0e_spark_spinner_close(STAGE_SPIN *wp)
{
    uint32 i;

    Close_WORK_50(wp);
    if (wp->value_D != 0)
    {
        Close_WORK_50(wp->slot_48);
    }
    for (i = 0; i < 7; i++)
    {
        Close_EFFECT_WORK(st0e_spark_spinner_sparks[i]);
    }
}
