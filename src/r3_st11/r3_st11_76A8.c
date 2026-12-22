#include "common.h"
#include "st11.h"

// A copy of shl02 (the stage's own copy of that weapon's shot; type_3 0x40 when another object
// fires it): runs its routine.
void st11_shl02_move(STAGE_OBJ *wp)
{
    st11_shl02_move_tbl[wp->routine_0](wp);
    Solid_mover_set(wp);
}

// Routine 0: launches the shot along the aim, spread by level.
void st11_shl02_init(ST11_SHL *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR v;

    wp->col_c4 = 0;
    wp->col_c8 = 0;
    wp->box_78 = st11_shl02_box;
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
        switch (ST11_PL_SBYTE(0x508))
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
    if (!(wp->type_3 & 0x40) && ST11_PL_SBYTE(0x507) >= 3)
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
    st11_shl02_hit_effect_set(wp, 0);
    st11_shl02_atari_set(wp);
    Sound_call2(0x120, &wp->pos);
}

// Routine 1: flies for the weapon's range; closes on a hit, a wall or at the end.
void st11_shl02_main(STAGE_SHOT *wp)
{
    if (Shot_map_check(wp, 0) || wp->hit_7c)
    {
        if (wp->type_3 & 0x40)
        {
            Close_SHL_WORK(wp);
        }
        else
        {
            Close_PL_SHL_WORK(wp);
        }
        st11_shl02_hit_effect_set(wp, 1);
        return;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    if (wp->timer_b-- != 0)
    {
        wp->fpos.w.x += wp->vel.x << 8;
        wp->fpos.w.y += wp->vel.y << 8;
        wp->fpos.w.z += wp->vel.z << 8;
        wp->draw_pos.x = wp->pos.x = wp->fpos.h.x;
        wp->draw_pos.y = wp->pos.y = wp->fpos.h.y;
        wp->draw_pos.z = wp->pos.z = wp->fpos.h.z;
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
    st11_shl02_atari_set(wp);
}

// Sets the shot's hit capsule ahead of its position.
void st11_shl02_atari_set(STAGE_SHOT *wp)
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
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0xA000, wp->work_id_1, &wp->col_c4, 0x8000005,
                   0,
                   0x80);
    }
    else if (wp->index_c)
    {
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0x6000, wp->work_id_1, &wp->col_c4,
                   flags | 0x8000000, 0, 0x80);
    }
    else
    {
        Set_Atari2(&p, 0x20, &wp->pos, 0x20, 0x200, 0x4000, wp->work_id_1, &wp->col_c4,
                   flags | 0x8000000, 0, 0x80);
    }
}

// Opens a hit effect (0x85) at the shot.
void st11_shl02_hit_effect_set(STAGE_SHOT *wp, sint32 arg)
{
    STAGE_SHOT_FX *fx;

    fx = (STAGE_SHOT_FX *)Open_EFFECT_WORK();
    if (fx)
    {
        fx->routine_0 = 1;
        fx->kind_2    = 0x85;
        fx->x_1c      = wp->pos.x;
        fx->y_1e      = wp->pos.y;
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
