#include "common.h"
#include "st10.h"

void st10_shl2d_move(ST10_PROP *wp)
{
    wp->position_fixed_prev = wp->position_fixed;
    wp->position_prev       = wp->position;
    wp->rotation_prev       = wp->rotation;
    st10_shl2d_tbl[wp->routine_0](wp);
}

void st10_shl2d_init(ST10_PROP *wp)
{
    STCOM_FIXED_VECTOR scale;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->velocity.z = 0;
    wp->velocity.y = 0;
    wp->velocity.x = 0;
    wp->turn_64    = 0x40;
    wp->box_78     = 0;
    wp->flags_0 |= 6;
    wp->position_AC = wp->position;
    RotMatrix(&wp->rotation, &wp->matrix);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix, &scale);
    wp->color_B4 = 0x808080;
    Model_work_init(wp, &wp->variant_3);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

#ifdef __wasm32__
void st10_shl2d_puff_emit(STAGE_OBJ *wp);
#endif

void st10_shl2d_main(ST10_PROP *wp)
{
    STCOM_SVECTOR pos;
    STCOM_FIXED_VECTOR scale;
    sint16 angle;
    st10_shl2d_puff_emit((STAGE_OBJ *)wp);
    wp->position_AC = wp->position;
    RotMatrixYXZ(&wp->rotation, &wp->matrix);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix, &scale);
    Solid_set(wp, 1, -1, 0);
    angle = wp->rotation.y;
    pos   = wp->position;
    pos.y -= 0x50;
    pos.x += (rsin(angle) * 0) >> 12;
    pos.z += (rcos(angle) * 0) >> 12;
    Set_Atari(&pos, 0x80, 0, 0x8000, wp->work_id_1, &wp->hit_BC, 0x8880000, 0, 0x80);
    wp->hit_BC = 0;
}

void st10_shl2d_puff_emit(STAGE_OBJ *wp)
{
    STAGE_FX *fx;

    if (wp->u_C.b.byte_C == 0)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0      = 1;
            fx->kind_2       = 0xB;
            fx->variant_3    = 3;
            fx->value_C      = 0;
            fx->timer_D      = 0;
            fx->frame_E      = 0x14;
            fx->type_F       = 8;
            fx->x_1C         = wp->position.x;
            fx->y_1E         = wp->position.y - 0x50;
            fx->z_20         = wp->position.z - 0x28;
            fx->routine_1    = 4;
            wp->u_C.b.byte_C = 8;
        }
    }
    else
    {
        wp->u_C.b.byte_C--;
    }
}

void st10_shl2e_move(STAGE_OBJ *wp)
{
    st10_shl2e_tbl[wp->routine_0](wp);
    Solid_mover_set(wp);
}

void st10_shl02_init(ST10_SHL *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR v;

    wp->col_c4 = 0;
    wp->col_c8 = 0;
    wp->box_78 = st10_shl02_box;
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
        switch (ST10_PL_SBYTE(0x508))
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
    if (!(wp->type_3 & 0x40) && ST10_PL_SBYTE(0x507) >= 3)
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
    st10_shl02_hit_effect_set(wp, 0);
    st10_shl02_atari_set(wp);
    Sound_call2(0x120, &wp->pos);
}

void st10_shl02_main(ST10_SHOT *wp)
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
        st10_shl02_hit_effect_set(wp, 1);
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
    st10_shl02_atari_set(wp);
}

void st10_shl02_atari_set(ST10_SHOT *wp)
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

void st10_shl02_hit_effect_set(ST10_SHOT *wp, sint32 arg)
{
    ST10_SHOT_FX *fx;

    fx = (ST10_SHOT_FX *)Open_EFFECT_WORK();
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
