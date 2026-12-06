#include "common.h"
#include "st08.h"

void st08_shl2f_move(ST08_10C *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_MATRIX *m;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation.v;
    st08_shl2f_tbl[wp->routine_0](wp);
    m = &wp->matrix;
    RotMatrixYXZ(&wp->rotation.v, m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(m, &scale);
    Solid_set(wp, 1, -1, 0x1000008);
}

void st08_shl2f_init(ST08_10C *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_MATRIX *m;

    wp->pos_AC            = wp->position;
    wp->kind_2            = 4;
    wp->rotation.words[0] = 0;
    wp->rotation.words[1] = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->turn_64           = 0;
    wp->value_70          = 0;
    wp->value_74          = 0;
    wp->rotation.v.x      = 0;
    wp->rotation.v.z      = 0;
    wp->flags_0 |= 6;
    wp->rotation.v.y = (wp->value_C << 9) & 0xE00;
    Model_work_init(wp, &wp->variant_3);
    m          = &wp->matrix;
    wp->kind_2 = 0x2F;
    RotMatrixYXZ(&wp->rotation.v, m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(m, &scale);
    wp->value_6E = 0x400;
    wp->data_78  = st08_shl2f_box;
    wp->data_10  = NULL;
    wp->color_B4 = 0x808080;
    wp->routine_0++;
}

void func_8010A8E8(void)
{
}

void st08_shl2f_close(STAGE_FX *wp)
{
    Close_SHL_WORK(wp);
}
