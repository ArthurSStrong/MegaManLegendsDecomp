#include "common.h"
#include "st09.h"

// Same code as st05_eve_kind_0. Not referenced: no slot of st09_eve_kind_tbl points here.
void st09_eve_kind_0(STAGE_OBJ *wp)
{
    st09_eve_kind_0_tbl[wp->routine_0](wp);
}

void st09_eve_kind_0_init(ST09_EVENT *wp)
{
    ST09_MODEL *model;

    model = (ST09_MODEL *)Stage_hed_model_get(0x50000);
    if (model == NULL)
    {
        Close_EVE_WORK(wp);
        return;
    }
    model = (ST09_MODEL *)((uint32)model & 0xFFFFFF);
    wp->u_8.routine_0++;
    st09_eve_kind_0_part_0 = model->part_18[0];
    st09_eve_kind_0_part_1 = model->part_18[1];
    wp->color_1C[0]        = model->part_18[0]->color_24;
    wp->color_1C[1]        = model->part_18[1]->color_24;
}

void st09_eve_kind_0_main(ST09_EVENT *wp)
{
    sint32 i;
    uint32 *color;
    uint32 a;
    uint32 b;

    for (i = 0; i < 2; i++)
    {
        color = wp->color_1C[i];
        a     = color[0];
        b     = color[1];
        a += 0x10001;
        b += 0x10001;
        if (a > 0xC0C0FEBF)
        {
            a = 0xC080FE80;
            b = 0xC0BFFEBF;
        }
        color[0] = a;
        color[1] = b;
        color[2] = a;
        color[3] = b;
        color[4] = a;
        color[5] = b;
        color[6] = a;
        color[7] = b;
    }
}

void st09_obj_nop_171fc(void)
{
}

void st09_obj_nop_17204(void)
{
}

void st09_eve02_move(STAGE_OBJ *wp)
{
    st09_eve02_tbl[wp->routine_0](wp);
}

void st09_eve02_init(ST09_EVENT *wp)
{
    uint32 i;

    for (i = 0; i < 3; i++)
    {
        wp->cell_C[i]                  = Scr_cell_get(&st09_eve02_pos_tbl[i]);
        wp->value_14[i]                = 0x80;
        wp->delay_5[i]                 = i << 6;
        ST09_MAP_OBJS[wp->cell_C[i]].y = -0x180;
    }
    wp->u_8.word = 0;
    wp->value_4++;
}

void st09_eve02_main(ST09_EVENT *wp)
{
    if (Scr_cell_get(&Player_work.position) == wp->cell_C[0])
    {
        wp->value_4++;
    }
}

void st09_eve02_close(ST09_EVENT *wp)
{
    uint32 i;

    for (i = 0; i < 3; i++)
    {
        if (wp->delay_5[i] != 0)
        {
            wp->delay_5[i]--;
            continue;
        }
        switch (wp->u_8.state[i])
        {
            case 0:
                ST09_MAP_OBJS[wp->cell_C[i]].y -= 3;
                if (ST09_MAP_OBJS[wp->cell_C[i]].y < -0x2FF)
                {
                    wp->u_8.state[i] = 1;
                }
                break;
            case 1:
                ST09_MAP_OBJS[wp->cell_C[i]].y += 3;
                if (ST09_MAP_OBJS[wp->cell_C[i]].y >= -0x180)
                {
                    wp->u_8.state[i] = 0;
                }
                break;
        }
    }
}
