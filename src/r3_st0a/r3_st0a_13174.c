#include "common.h"
#include "st0a.h"

void st0a_shl2e_move(STAGE_OBJ *wp)
{
    st0a_shl2e_tbl[wp->routine_0](wp);
    Solid_mover_set(wp);
}

void st0a_shl02_init(ST0A_SHL *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR v;

    wp->col_c4 = 0;
    wp->col_c8 = 0;
    wp->box_78 = st0a_shl02_box;
    wp->flags_0 |= 6;
    wp->flags_6 |= 0x20;
    if (wp->type_3 & 0x40)
    {
        rot.x = wp->rot_x;
    }
    else
    {
        Homing_target_clear(wp->bit_d);
        rot.x = Camera_pitch_get();
    }
    rot.y = wp->rot_y & 0xFFF;
    rot.z = 0;
    if (wp->type_3 & 0x40)
    {
        rot.x += ((rand() & 7) - 4) * 2;
        rot.y += ((rand() & 7) - 4) * 2;
    }
    else
    {
        switch (ST0A_PL_SBYTE(0x508))
        {
            case 0:
                rot.x += ((rand() & 3) - 2) * 2;
                rot.y += ((rand() & 3) - 2) * 2;
                break;
            case 1:
                rot.x += ((rand() & 7) - 4) * 2;
                rot.y += ((rand() & 7) - 4) * 2;
                break;
            case 2: // shares default; listing it gives retail's compare tree
            default:
                rot.x += ((rand() & 0xF) - 8) * 2;
                rot.y += ((rand() & 0xF) - 8) * 2;
                break;
        }
    }
    RotMatrixYXZ(&rot, &wp->mtx_8c);
    v.y = 0x1000;
    v.z = 0x1000;
    v.x = 0x1000;
    ScaleMatrix(&wp->mtx_8c, &v);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(&wp->mtx_8c, &rot, &v);
    if (!(wp->type_3 & 0x40) && ST0A_PL_SBYTE(0x507) >= 3)
    {
        wp->vel.x = (uint32)(v.x * 15) >> 1;
        wp->vel.y = (uint32)(v.y * 15) >> 1;
        wp->vel.z = (uint32)(v.z * 15) >> 1;
    }
    else
    {
        wp->vel.x = (uint32)(v.x * 25) >> 2;
        wp->vel.y = (uint32)(v.y * 25) >> 2;
        wp->vel.z = (uint32)(v.z * 25) >> 2;
    }
    wp->ax     = 0;
    wp->ay     = 0;
    wp->az     = 0;
    wp->hit_7c = 0;
    if (wp->type_3 & 0x40)
    {
        wp->fpos.v.x += wp->vel.x * 0x1C0;
        wp->fpos.v.y += wp->vel.y * 0x1C0;
        wp->fpos.v.z += wp->vel.z * 0x1C0;
    }
    wp->mpos.x = wp->pos.x = wp->fpos.f.x.words.integer;
    wp->mpos.y = wp->pos.y = wp->fpos.f.y.words.integer;
    wp->mpos.z = wp->pos.z = wp->fpos.f.z.words.integer;
    wp->old_fpos           = wp->fpos;
    wp->old_pos            = wp->pos;
    wp->color_b4           = 0x02808080;
    wp->kind_2             = 0x82;
    Model_work_init(wp, 0);
    wp->kind_2  = 0x2E;
    wp->timer_b = Player_weapon_dist_calc(&Player_work, 2);
    wp->routine_0++;
    st0a_shl02_hit_effect_set(wp, 0);
    st0a_shl02_atari_set(wp);
    Sound_call2(0x120, &wp->pos);
}

void st0a_shl02_main(ST0A_SHOT *wp)
{
    if (Shot_map_check((STCOM23_WORK *)wp, 0) || wp->hit_7C)
    {
        if (wp->type_3 & 0x40)
        {
            Close_SHL_WORK(wp);
        }
        else
        {
            Close_PL_SHL_WORK(wp);
        }
        st0a_shl02_hit_effect_set(wp, 1);
        return;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    if (wp->timer_B-- != 0)
    {
        wp->fpos.w.x += wp->vel.x << 8;
        wp->fpos.w.y += wp->vel.y << 8;
        wp->fpos.w.z += wp->vel.z << 8;
        wp->model_pos_AC.x = wp->pos.x = wp->fpos.h.x;
        wp->model_pos_AC.y = wp->pos.y = wp->fpos.h.y;
        wp->model_pos_AC.z = wp->pos.z = wp->fpos.h.z;
    }
    else
    {
        if (wp->type_3 & 0x40)
        {
            Close_SHL_WORK(wp);
        }
        else
        {
            Close_PL_SHL_WORK(wp);
        }
        return;
    }
    st0a_shl02_atari_set(wp);
}

void st0a_shl02_atari_set(ST0A_SHOT *wp)
{
    STCOM_SVECTOR p;
    sint32 flags;

    flags = Player_weapon_attack_calc(&Player_work, 2);
    p.x   = wp->pos.x * 2 - wp->old_pos.x;
    p.y   = wp->pos.y * 2 - wp->old_pos.y;
    p.z   = wp->pos.z * 2 - wp->old_pos.z;
    if (STAGE_PL.weapon_left_no == 0)
    {
        flags = 0x1000;
    }
    if (wp->type_3 & 0x40)
    {
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0xA000, wp->work_id_1, &wp->col_C4, 0x8000005,
                   0, 0x80);
    }
    else if (wp->index_C)
    {
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0x6000, wp->work_id_1, &wp->col_C4,
                   flags | 0x8000000, 0, 0x80);
    }
    else
    {
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0x4000, wp->work_id_1, &wp->col_C4,
                   flags | 0x8000000, 0, 0x80);
    }
}

void st0a_shl02_hit_effect_set(ST0A_SHOT *wp, sint32 arg)
{
    ST0A_SHOT_FX *fx;

    fx = (ST0A_SHOT_FX *)Open_EFFECT_WORK();
    if (fx)
    {
        fx->routine_0 = 1;
        fx->kind_2    = 0x85;
        fx->x_1C      = wp->pos.x;
        fx->y_1E      = wp->pos.y;
        fx->z_20      = wp->pos.z;
        fx->vx_30     = wp->vel.x;
        fx->vy_32     = wp->vel.y;
        fx->vz_34     = wp->vel.z;
        if (wp->type_3 == 0x40)
        {
            fx->rot_40    = (wp->rot_y + 0x400) & 0xFFF;
            fx->variant_3 = arg + 0x10;
        }
        else if (wp->type_3 == 0x41)
        {
            fx->rot_40    = (wp->rot_y - 0x400) & 0xFFF;
            fx->variant_3 = arg + 0x10;
        }
        else if (wp->type_3 == 0x42)
        {
            fx->rot_40    = 0xFFFF;
            fx->variant_3 = arg + 0x10;
        }
        else
        {
            fx->rot_40    = (wp->rot_y + 0x400) & 0xFFF;
            fx->variant_3 = arg;
        }
    }
}

void st0a_smoke_column_puff_main(STAGE_SPARK *wp)
{
    STAGE_OBJ *owner;

    owner = wp->owner_2C;
    if (--wp->timer_D == 0 || owner->routine_0 == 2)
    {
        wp->timer_D = 0;
        wp->routine_0++;
    }
    wp->color_18 = wp->timer_D + (wp->timer_D << 8) + (wp->timer_D << 16) + 0x2E000000;
    wp->w_24 += wp->type_F;
    wp->y_1E += wp->rise_28;
}

void st0a_smoke_column_puff_init(STAGE_SPARK *wp)
{
    wp->flags_0 |= 2;
    wp->routine_0++;
    st0a_smoke_column_puff_main(wp);
}

void st0a_smoke_column_puff_close(STAGE_OBJ *wp)
{
    Close_EFFECT_WORK(wp);
}

void st0a_smoke_column_puff_move(STAGE_OBJ *wp)
{
    st0a_smoke_column_puff_tbl[wp->routine_0](wp);
}

void st0a_smoke_column_emit(ST0A_SPARK *wp)
{
    ST0A_SPARK *ep;
    sint32 i;

    if (++wp->routine_3 == 8)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->variant_3 = 1;
            ep->flags_6   = wp->flags_6;
            ep->value_C   = 0;
            ep->timer_D   = (rand() & 7) * 2 + 0x40;
            ep->x_1C      = wp->x_1C + (rand() & 0xF);
            ep->y_1E      = wp->y_1E;
            ep->z_20      = wp->z_20 + (rand() & 0xF);
            ep->mode_14   = 0x3D48004E;
            ep->u_22      = ((rand() & 3) << 5) + 0x20;
            ep->v_23      = 0;
            ep->w_24      = wp->width_E;
            ep->type_F    = wp->type_F;
            ep->rise_28   = wp->rise_28;
            ep->owner_2C  = wp;
            for (i = 0; i < wp->count_26; i++)
            {
                st0a_smoke_column_puff_move(ep);
            }
            wp->count_26  = 0;
            wp->routine_3 = rand() & 3;
        }
    }
}

void st0a_smoke_column_move(STAGE_OBJ *wp)
{
    if (wp->variant_3 == 1)
    {
        st0a_smoke_column_puff_move(wp);
        return;
    }
    if (wp->routine_0 != 2)
    {
        st0a_smoke_column_emit(wp);
        return;
    }
    Close_EFFECT_WORK((STCOM_EFFECT *)wp);
}

ST0A_SPARK *st0a_smoke_column_open(STAGE_XYZ *pos, sint32 width, sint32 growth, sint16 count,
                                   sint32 rise, uint8 flag)
{
    ST0A_SPARK *ep;
    sint32 i;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0;
        ep->variant_3 = 0;
        ep->value_C   = 0;
        ep->width_E   = width;
        ep->type_F    = growth;
        ep->x_1C      = pos->x;
        ep->y_1E      = pos->y;
        ep->z_20      = pos->z;
        ep->count_26  = count;
        if (flag)
        {
            ep->flags_6 |= 0x20;
        }
        else
        {
            ep->flags_6 &= ~0x20;
        }
        ep->rise_28 = rise;
        for (i = 0; i < count; i++)
        {
            st0a_smoke_column_emit(ep);
        }
    }
    return ep;
}
