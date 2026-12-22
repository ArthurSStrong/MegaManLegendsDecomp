#include "common.h"
#include "st06.h"

void st06_shl16_move(STAGE_OBJ *wp)
{
    st06_shl16_tbl[wp->routine_0](wp);
}

void st06_shl16_init(ST06_10C *wp)
{
    STCOM_MATRIX rot;

    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->matrix_8C.w[0]      = 0x200;
    wp->matrix_8C.w[2]      = 0x200;
    wp->matrix_8C.w[4]      = 0x200;
    wp->matrix_8C.w[1]      = 0;
    wp->matrix_8C.w[3]      = 0;
    wp->matrix_8C.m.m[2][2] = 0x400;
    wp->routine_0++;
    RotMatrixYXZ(&wp->rotation, &rot);
    MulMatrix2(&rot, &wp->matrix_8C.m);
}

void st06_shl16_main(ST06_10C *wp)
{
    ST06_PARTS *parts;
    STCOM_MATRIX rot;
    uint32 lit;

    lit   = wp->owner_B8->parts_2C8.lit_14;
    parts = &wp->owner_B8->parts_2C8;
    if (lit >> 1 == wp->variant_3 && (lit & 1))
    {
        wp->matrix_8C.w[0] = 0x200;
        wp->matrix_8C.w[1] = 0;
        wp->matrix_8C.w[2] = 0x200;
        wp->matrix_8C.w[3] = 0;
        wp->matrix_8C.w[4] = 0x200;
        RotMatrixYXZ(&wp->rotation, &rot);
        MulMatrix2(&rot, &wp->matrix_8C.m);
    }
    if (!(parts->mask_10 & (1 << wp->variant_3)))
    {
        Close_SHL_WORK(wp);
    }
}

void st06_shl16_close(STAGE_OBJ *wp)
{
    Close_SHL_WORK(wp);
}

void st06_shl29_matrix_set(ST06_10C_B *wp, sint16 scale)
{
    STCOM_FIXED_VECTOR v;

    wp->pos_AC = wp->position;
    RotMatrixYXZ(&wp->rotation.v, &wp->matrix);
    v.x = scale;
    v.y = scale;
    v.z = scale;
    ScaleMatrix(&wp->matrix, &v);
}

void st06_shl29_move(ST06_10C_B *wp)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->path_no_C    = 0;
            wp->turn_left_D  = 0;
            wp->turn_64      = 0;
            wp->rotation.v.x = 0;
            wp->rotation.v.z = 0;
            wp->turn_64      = 0;
            wp->value_70     = 0;
            wp->air_word_74  = 0;
            wp->color_B4     = 0x808080;
            wp->flags_0 |= 6;
            st06_shl29_matrix_set(wp, 0x200);
            wp->kind_2    = 4;
            wp->variant_3 = 8;
            Model_work_init(wp, &wp->variant_3);
            wp->kind_2 = 0x29;
            wp->routine_0++;
            break;
        case 1:
            if (wp->turn_left_D == 0)
            {
                if (wp->rotation.v.y == 0x800)
                {
                    if (wp->position.z >= st06_shl29_path_tbl[wp->path_no_C].limit_0)
                    {
                        wp->turn_left_D = 8;
                    }
                }
                else if (wp->rotation.v.y == 0x400 &&
                         wp->position.x <= st06_shl29_path_tbl[wp->path_no_C].limit_0)
                {
                    wp->turn_left_D = 8;
                }
                if (wp->turn_left_D == 8)
                {
                    if (st06_shl29_path_tbl[wp->path_no_C].turn_2 == 0)
                    {
                        Close_SHL_WORK(wp);
                        break;
                    }
                    wp->path_no_C++;
                }
            }
            else
            {
                wp->rotation.v.y += st06_shl29_path_tbl[wp->path_no_C - 1].turn_2;
                wp->turn_left_D--;
            }
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            st06_shl29_matrix_set(wp, 0x200);
            break;
    }
}
