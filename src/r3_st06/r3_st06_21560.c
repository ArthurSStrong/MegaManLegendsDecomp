#include "common.h"
#include "st06.h"

void st06_smoke_plume_move(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        st06_smoke_plume_init_tbl[wp->variant_3](wp);
    }
    else
    {
        st06_smoke_plume_main_tbl[wp->variant_3](wp);
    }
}

void st06_smoke_plume_init(STAGE_FX *wp)
{
    uint8 i;

    if (wp->type_F == 1)
    {
        for (i = 0; i < 16; i++)
        {
            st06_smoke_plume_puffs[wp->frame_E][i].x =
                st06_smoke_plume_src_tbl[wp->frame_E].x - (rand() & 0x7F);
            st06_smoke_plume_puffs[wp->frame_E][i].y =
                st06_smoke_plume_src_tbl[wp->frame_E].y - i * 0x28;
            st06_smoke_plume_puffs[wp->frame_E][i].z =
                st06_smoke_plume_src_tbl[wp->frame_E].z - (rand() & 0x7F);
        }
        wp->timer_D = 1;
    }
}

void st06_smoke_plume_main(STAGE_FX *wp)
{
    ST06_PUFF *p;
    uint8 n;
    sint8 count;
    sint8 i;
    uint8 shade;
    sint8 frac;
    sint32 color;

    if (wp->type_F == 1)
    {
        n     = wp->routine_1 >> 5;
        count = 16 - n;
        if (wp->routine_2 != 0)
        {
            count -= 8;
        }
        else if (count == 16)
        {
            count = 0;
        }
        frac = wp->routine_1 - (n << 5);
        for (i = 0; i < 16; i++)
        {
            if (i >= count)
            {
                shade = i - count;
            }
            else
            {
                shade = i + n + wp->routine_2 * 8;
            }
            p = Billboard_alloc();
            if (!(wp->routine_1 & 1))
            {
                st06_smoke_plume_puffs[wp->frame_E][i].x -= rand() & 7;
                st06_smoke_plume_puffs[wp->frame_E][i].z -= rand() & 3;
            }
            st06_smoke_plume_puffs[wp->frame_E][i].y -= rand() & 7;
            color     = 0x2E404040 - (frac / 8) * 0x10101;
            p->code_4 = color - shade * 0x40404;
            p->xy_8   = (uint16)st06_smoke_plume_puffs[wp->frame_E][i].x |
                      (st06_smoke_plume_puffs[wp->frame_E][i].y << 16);
            p->z_10    = st06_smoke_plume_puffs[wp->frame_E][i].z;
            p->size_18 = shade * 16 + 0x100 + frac / 2;
            p->uv_C    = 0x3D48001F;
            p->uv_1C   = 0x201F;
            p->uv_24   = 0x203F;
            p->uv_14   = 0x4E003F;
            p->pad_20  = 0;
            if (frac == 0x1F && (i == count - 1 || (count == 0 && i == 15)))
            {
                st06_smoke_plume_puffs[wp->frame_E][i].x =
                    st06_smoke_plume_src_tbl[wp->frame_E].x - (rand() & 0x7F);
                st06_smoke_plume_puffs[wp->frame_E][i].y = st06_smoke_plume_src_tbl[wp->frame_E].y;
                st06_smoke_plume_puffs[wp->frame_E][i].z =
                    st06_smoke_plume_src_tbl[wp->frame_E].z - (rand() & 0x7F);
                if (wp->h_26 == 1)
                {
                    st06_smoke_plume_puffs[wp->frame_E][i].y =
                        st06_smoke_plume_alt_y_tbl[wp->frame_E];
                }
            }
        }
        if (++wp->routine_1 == 0)
        {
            if (wp->routine_2 != 0)
            {
                wp->routine_2 = 0;
            }
            else
            {
                wp->routine_2 = 1;
            }
        }
    }
}
