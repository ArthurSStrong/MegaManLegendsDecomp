#include "common.h"
#include "st06.h"

void st06_eve07_move(STAGE_OBJ *wp)
{
    st06_eve07_tbl[wp->routine_0](wp);
}

void st06_eve07_init(STAGE_OBJ *wp)
{
    uint32 temp_v0;

    temp_v0                = Stage_hed_model_get(0x200000);
    st06_eve07_frame       = 0;
    wp->position_fixed.v.x = (sint32)temp_v0;
    wp->routine_0++;
}

void st06_eve07_main(ST06_EVENT *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK unpack;
    sint16 i;
    sint16 wrap;

    wrap = 0;
    st06_eve07_frame++;
    unpack = Model_poly_group_get(wp->slot_1C, 0, 2);
    for (i = 0; i < 8; i++)
    {
        uv = Quad_uv_get(unpack.c, i);
        if (wrap || (i == 0 && uv.b[0] >= 0xA0))
        {
            wrap = 1;
            uv.b[0] -= 0x1F;
            uv.b[2] -= 0x1F;
            uv.b[4] -= 0x1F;
            uv.b[6] -= 0x1F;
        }
        else
        {
            uv.b[0]++;
            uv.b[2]++;
            uv.b[4]++;
            uv.b[6]++;
        }
        Quad_uv_set(unpack.c, i, uv.w);
    }
    unpack = Model_poly_group_get(wp->slot_1C, 1, 2);
    for (i = 0; i < 4; i++)
    {
        uv = Quad_uv_get(unpack.c, i);
        if (wrap)
        {
            uv.b[0] -= 0x1F;
            uv.b[2] -= 0x1F;
            uv.b[4] -= 0x1F;
            uv.b[6] -= 0x1F;
        }
        else
        {
            uv.b[0]++;
            uv.b[2]++;
            uv.b[4]++;
            uv.b[6]++;
        }
        Quad_uv_set(unpack.c, i, uv.w);
    }
}

void st06_stcom34_move(STAGE_OBJ *wp)
{
    st06_eve08_tbl[wp->routine_0](wp);
}

void st06_eve08_init(ST06_EVENT *wp)
{
    ST06_SLOT50 *slot;
    ST06_SHOT *shot;
    STCOM_EFFECT *fx;
    sint32 i;

    if (Sce_flag_test(0x640))
    {
        wp->routine_0 = 2;
        return;
    }
    slot = (ST06_SLOT50 *)Open_WORK_50();
    if (slot != NULL)
    {
        slot->flags_0   = 1;
        slot->kind_2    = 0x13;
        slot->value_4   = 0;
        slot->variant_3 = 0;
        slot->value_C   = 0;
        wp->slot_1C     = slot;
    }
    shot = (ST06_SHOT *)Open_SHL_WORK();
    if (shot != NULL)
    {
        shot->flags_0   = 1;
        shot->kind_2    = 0xF;
        shot->variant_3 = 0;
        shot->value_C   = 0;
    }
    for (i = 0; i < 6; i++)
    {
        fx = Open_EFFECT_WORK();
        if (fx != NULL)
        {
            st06_eve08_effects[i] = fx;
            fx->flags_0           = 1;
            fx->kind_2            = 0xC;
            fx->variant_3         = 0;
            fx->value_C           = 0;
            fx->value_D           = 0;
            fx->timer_E           = i;
            fx->value_F           = 0;
            fx->routine_1         = 6 - i * 2;
            fx->routine_2         = 0;
        }
    }
    for (i = 0; i < 7; i++)
    {
        st06_eve08_life[i] = Map_obj_life(Scr_cell_get(&st06_eve08_pos_tbl[i]));
    }
    wp->routine_1 = 0;
    wp->routine_0++;
}

void st06_eve08_main(ST06_EVENT *wp)
{
    sint32 level;

    level = st06_eve08_life_min();
    st06_eve08_effects_set(level);
    if (wp->routine_1 == 0)
    {
        if (STAGE_SCENE_BYTE(0) == 0)
        {
            if (Sce_flag_test(0x627) && !Sce_flag_test(0x622) && Player_atari_off())
            {
                Sce_flag_on(0x621);
                Sce_flag_on(0x622);
            }
            else if (level < 0x7E && !Sce_flag_test(0x623) && !Sce_flag_test(0x624) &&
                     !Sce_flag_test(0x625) && Player_atari_off())
            {
                Sce_flag_on(0x621);
                Sce_flag_on(0x623);
            }
            else if (level < 0x3F && Sce_flag_test(0x623) && !Sce_flag_test(0x624) &&
                     !Sce_flag_test(0x625) && Player_atari_off())
            {
                Sce_flag_on(0x621);
                Sce_flag_on(0x624);
            }
            else if (level == 0 && Sce_flag_test(0x623) && Sce_flag_test(0x624) &&
                     !Sce_flag_test(0x625) && Player_atari_off())
            {
                Sce_flag_on(0x621);
                Sce_flag_on(0x625);
                if (!Sce_flag_test(0x629))
                {
                    Sce_flag_on(0x629);
                }
            }
            else if (Sce_flag_test(0x628) && !Sce_flag_test(0x626) && Player_atari_off())
            {
                Sce_flag_on(0x621);
                Sce_flag_on(0x626);
                wp->routine_1++;
            }
        }
    }
    else
    {
        if (!Sce_flag_test(0x629) && level == 0)
        {
            Sce_flag_on(0x629);
        }
        if (Sce_flag_test(0x640))
        {
            Sound_fade_start(0x10);
            wp->routine_1 = 0;
            wp->routine_0++;
        }
    }
}

void st06_eve08_close(STAGE_EVENT *wp)
{
    sint32 i;

    for (i = 0; i < 6; i++)
    {
        Close_EFFECT_WORK(st06_eve08_effects[i]);
    }
    Close_EVE_WORK(wp);
}

sint32 st06_eve08_life_min(void)
{
    sint32 i;
    sint32 best;
    sint32 d;

    i    = 0;
    best = 0xBB;
    for (; i < 7; i++)
    {
        d = Map_obj_life(Scr_cell_get(&st06_eve08_pos_tbl[i]));
        if (d < st06_eve08_life[i] && d < best)
        {
            best = d;
        }
        st06_eve08_life[i] = d;
    }
    return best;
}

void st06_eve08_effects_set(sint32 level)
{
    sint32 i;

    if (level < 0x9C)
    {
        st06_eve08_effects[0]->value_F = 1;
    }
    if (level < 0x7D)
    {
        st06_eve08_effects[1]->value_F = 1;
    }
    if (level < 0x5E)
    {
        st06_eve08_effects[2]->value_F = 1;
    }
    if (level < 0x3E)
    {
        st06_eve08_effects[3]->value_F = 1;
    }
    if (level < 0x1F)
    {
        st06_eve08_effects[4]->value_F = 1;
    }
    if (level == 0)
    {
        st06_eve08_effects[5]->value_F = 1;
        for (i = 0; i < 6; i++)
        {
            st06_eve08_effects[i]->sprite.rot_12 = 1;
        }
    }
}
