#include "common.h"
#include "st08.h"

void st08_eve0f_move(STAGE_WORK *wp)
{
    st08_eve0f_tbl[wp->routine_0](wp);
}

void st08_eve0f_init(ST08_EV *wp)
{
    wp->key_20 = Stage_hed_model_get(0x40100);
    if (wp->key_20 == 0)
    {
        Close_EVE_WORK(wp);
        return;
    }
    wp->step_14 = wp->step_16 = wp->step_17 = wp->step_18 = wp->step_15 = 0;
    wp->timer_19                                                             = st08_eve0f_timer_0;
    wp->timer_1A = st08_eve0f_timer_1[wp->step_15 * 2];
    wp->timer_1B = st08_eve0f_timer_2[wp->step_16 * 2];
    wp->timer_1C = st08_eve0f_timer_3[wp->step_17 * 2];
    wp->timer_1D = st08_eve0f_timer_4[wp->step_18 * 2];
    wp->routine_0++;
}

void st08_eve0f_main(ST08_ANIM_EV *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK unpack;
    sint16 i;

    unpack = Model_poly_group_get((void *)wp->key_20, 0, 6);
    for (i = 0; i < 5; i++)
    {
        if (--wp->timer_19[i] == 0)
        {
            wp->step_14[i]++;
            if (st08_eve0f_anim_tbl[i][wp->step_14[i]][0] == 0xFF)
            {
                wp->step_14[i] = 0;
            }
            wp->timer_19[i] = st08_eve0f_anim_tbl[i][wp->step_14[i]][1];
            uv              = Quad_uv_get(unpack.c, i);
            uv.b[0] =
                st08_eve0f_uv_tbl[i][0] + st08_eve0f_anim_tbl[i][wp->step_14[i]][0] * 0x30;
            uv.b[2] =
                st08_eve0f_uv_tbl[i][1] + st08_eve0f_anim_tbl[i][wp->step_14[i]][0] * 0x30;
            uv.b[4] =
                st08_eve0f_uv_tbl[i][2] + st08_eve0f_anim_tbl[i][wp->step_14[i]][0] * 0x30;
            uv.b[6] =
                st08_eve0f_uv_tbl[i][3] + st08_eve0f_anim_tbl[i][wp->step_14[i]][0] * 0x30;
            Quad_uv_set(unpack.c, i, uv.w);
        }
    }
}

void st08_eve12_move(STAGE_WORK *wp)
{
    st08_eve12_tbl[wp->routine_0](wp);
}

void st08_eve12_init(ST08_EV1C *wp)
{
    wp->key_1C = Stage_hed_model_get(0x30100);
    if (wp->key_1C == 0)
    {
        Close_EVE_WORK(wp);
        return;
    }
    wp->value_14 = wp->value_16 = wp->value_17 = wp->value_18 = wp->value_15 = 0;
    wp->value_16                                                             = st08_eve12_timer_0;
    wp->value_17 = st08_eve12_timer_1[wp->value_15 * 2];
    wp->value_18 = st08_eve12_timer_2[wp->value_16 * 2];
    wp->value_19 = st08_eve12_timer_3[wp->value_17 * 2];
    wp->value_1A = st08_eve12_timer_4[wp->value_18 * 2];
    wp->routine_0++;
}

void st08_eve12_main(ST08_ANIM2_EV *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK unpack;
    sint16 i;
    uint32 frame; // the frame as 16.16: u steps by 0x40 (frame & 3), v by 0x30 (frame >> 2)

    for (i = 0; i < 2; i++)
    {
        if (--wp->timer_16[i] == 0)
        {
            wp->step_14[i]++;
            if (st08_eve12_anim_tbl[i][wp->step_14[i]][0] == 0xFF)
            {
                wp->step_14[i] = 0;
            }
            wp->timer_16[i] = st08_eve12_anim_tbl[i][wp->step_14[i]][1];
            unpack          = Model_poly_group_get((void *)wp->key_1C, 0, 5);
            uv              = Quad_uv_get(unpack.c, i);
            frame           = st08_eve12_anim_tbl[i][wp->step_14[i]][0] << 16;
            uv.b[0]         = st08_eve12_u_tbl[i][0] + (frame >> 10);
            uv.b[2]         = st08_eve12_u_tbl[i][1] + (frame >> 10);
            uv.b[4]         = st08_eve12_u_tbl[i][2] + (frame >> 10);
            uv.b[6]         = st08_eve12_u_tbl[i][3] + (frame >> 10);
            uv.b[1]         = st08_eve12_v_tbl[i][0] + (frame >> 18) * 0x30;
            uv.b[3]         = st08_eve12_v_tbl[i][1] + (frame >> 18) * 0x30;
            uv.b[5]         = st08_eve12_v_tbl[i][2] + (frame >> 18) * 0x30;
            uv.b[7]         = st08_eve12_v_tbl[i][3] + (frame >> 18) * 0x30;
            Quad_uv_set(unpack.c, i, uv.w);
        }
    }
}
