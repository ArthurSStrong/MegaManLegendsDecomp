#include "common.h"
#include "shl0b.h"

// Module entry: ROCK_NEO.EXE's SHL table (0x80089A28) points every special weapon here.
void shl0b_move(SHL_WORK *wp)
{
    shl0b_move_tbl[wp->routine_0](wp);
    Solid_mover_set(wp);
}

void shl0b_init(SHL_WORK *wp)
{
    SVECTOR rot;
    VECTOR v;

    Homing_target_clear(wp->bit_d);
    wp->box_78   = &shl0b_box;
    wp->value_74 = 1;
    wp->timer_cc = 0xF0;
    wp->col_bc   = 0;
    wp->col_c0   = 0;
    wp->col_c4   = 0;
    wp->col_c8   = 0;
    wp->flags_0 |= 6;
    wp->flags_6 |= 0x20;
    wp->level_d0 = Player_work.weapon_11_attack_level;
    wp->power_d4 = Player_weapon_attack_calc(&Player_work, 0xB);
    rot.vx       = 0;
    rot.vy       = wp->rot_y & 0xFFF;
    rot.vz       = 0;
    RotMatrixYXZ(&rot, &wp->draw.mdl.mtx_8c);
    v.vy = 0x1000;
    v.vz = 0x1000;
    v.vx = 0x1000;
    ScaleMatrix(&wp->draw.mdl.mtx_8c, &v);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1000;
    ApplyMatrix(&wp->draw.mdl.mtx_8c, &rot, &v);
    wp->vel.vx          = (uint32)(v.vx * 5) >> 1;
    wp->vel.vy          = (uint32)(v.vy * 5) >> 1;
    wp->vel.vz          = (uint32)(v.vz * 5) >> 1;
    wp->ax              = 0;
    wp->ay              = 0x200;
    wp->az              = 0;
    wp->draw.mdl.pos.vx = wp->pos.vx = wp->fpos.h.x;
    wp->draw.mdl.pos.vy = wp->pos.vy = wp->fpos.h.y;
    wp->draw.mdl.pos.vz = wp->pos.vz = wp->fpos.h.z;
    wp->old_fpos                     = wp->fpos;
    wp->old_fpos.w.x -= wp->vel.vx << 8;
    wp->old_fpos.w.y -= wp->vel.vy << 8;
    wp->old_fpos.w.z -= wp->vel.vz << 8;
    wp->old_pos.vx = wp->old_fpos.w.x >> 16;
    wp->old_pos.vy = wp->old_fpos.w.y >> 16;
    wp->old_pos.vz = wp->old_fpos.w.z >> 16;
    wp->hit_7c     = 0;
    v.vz           = 0x200;
    v.vx           = 0x200;
    v.vy           = 0x300;
    ScaleMatrix(&wp->draw.mdl.mtx_8c, &v);
    if (wp->level_d0)
    {
        wp->draw.mdl.color_b4 = 0x8080C0;
    }
    else
    {
        wp->draw.mdl.color_b4 = 0x808080;
    }
    Model_work_init(wp, 0);
    shl0b_atari_set(wp, 0x4000);
    Sound_call2(0x132, &wp->pos);
    wp->routine_0 = 1;
}

void shl0b_bounce(SHL_WORK *wp)
{
    sint32 hit;

    if (Shot_map_check(wp, 0) == 0x7FFF || wp->hit_7c || !Scr_cell_get(&wp->pos))
    {
        shl0b_explosion_set(wp);
        Close_PL_SHL_WORK(wp);
        return;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    wp->vel.vy += wp->ay;
    wp->fpos.w.x += wp->vel.vx << 8;
    wp->fpos.w.y += wp->vel.vy << 8;
    wp->fpos.w.z += wp->vel.vz << 8;
    wp->draw.mdl.pos.vx = wp->pos.vx = wp->fpos.h.x;
    wp->draw.mdl.pos.vy = wp->pos.vy = wp->fpos.h.y;
    wp->draw.mdl.pos.vz = wp->pos.vz = wp->fpos.h.z;
    hit                              = Scr_collision_check(wp);
    if (hit >= 0)
    {
        if (hit & 0x1000)
        {
            wp->value_74  = 0;
            wp->routine_0 = 2;
        }
        Scr_vec_reflect(&wp->vel, hit);
    }
    else
    {
        wp->value_74  = 0;
        wp->routine_0 = 2;
    }
    shl0b_atari_set(wp, 0x4000);
}

void shl0b_wait(SHL_WORK *wp)
{
    if (Shot_map_check(wp, 0) == 0x7FFF)
    {
        shl0b_explosion_set(wp);
        Close_PL_SHL_WORK(wp);
        return;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    Scr_event_check(wp);
    Scr_collision_check(wp);
    wp->pos.vy          = Scr_height_check(wp);
    wp->fpos.w.y        = wp->pos.vy << 16;
    wp->draw.mdl.pos.vx = wp->pos.vx;
    wp->draw.mdl.pos.vy = wp->pos.vy;
    wp->draw.mdl.pos.vz = wp->pos.vz;
    if (--wp->timer_cc == 0)
    {
        wp->timer_cc  = 0x3C;
        wp->routine_0 = 3;
    }
    shl0b_atari_set(wp, 0x6000);
}

// Routine 3: sits on the ground flashing (sound every 4 frames) until value_cc runs out or
// it leaves the map, then explodes.
void shl0b_fuse(SHL_WORK *wp)
{
    sint32 *timer; // retail keeps &wp->value_cc in a saved register from the start

    timer = &wp->timer_cc;
    if (Shot_map_check(wp, 0) == 0x7FFF)
    {
        goto end;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    Scr_event_check(wp);
    Scr_collision_check(wp);
    wp->pos.vy          = Scr_height_check(wp);
    wp->fpos.w.y        = wp->pos.vy << 16;
    wp->draw.mdl.pos.vx = wp->pos.vx;
    wp->draw.mdl.pos.vy = wp->pos.vy;
    wp->draw.mdl.pos.vz = wp->pos.vz;
    if (SHL_FRAME & 2)
    {
        if (SHL_FRAME & 1)
        {
            Sound_call2(0x133, &wp->pos);
        }
        wp->draw.mdl.color_b4 = 0xE0E0E0;
    }
    else if (wp->level_d0)
    {
        wp->draw.mdl.color_b4 = 0x8080C0;
    }
    else
    {
        wp->draw.mdl.color_b4 = 0x808080;
    }
    if (--*timer == 0)
    {
    end:
        shl0b_explosion_set(wp);
        Close_PL_SHL_WORK(wp);
        return;
    }
    shl0b_atari_set(wp, 0x6000);
}

// Sets the shot's hit sphere 0x28 above it, with layer arg.
void shl0b_atari_set(SHL_WORK *wp, uint16 arg)
{
    SVECTOR p;

    p.vx = wp->pos.vx;
    p.vy = wp->pos.vy - 0x28;
    p.vz = wp->pos.vz;
    Set_Atari(&p, 0x30, 0, arg, wp->work_id_1, &wp->col_c4, wp->power_d4 | 0x8000000, 0, 0x80);
    wp->col_bc = 0;
    wp->col_c0 = 0;
    wp->col_c4 = 0;
    wp->col_c8 = 0;
}

// Opens an Effect_explosion (effect 0x80) at the shot, sized by shl0b_explosion_size_tbl[value_d0].
void shl0b_explosion_set(SHL_WORK *wp)
{
    SHL_FX *fx;

    fx = Open_EFFECT_WORK();
    if (fx)
    {
        fx->routine_0 = 5;
        fx->kind_2    = 0x80;
        fx->variant_3 = 2;
        fx->value_c   = 1;
        fx->size_d    = shl0b_explosion_size_tbl[wp->level_d0];
        fx->value_e   = 1;
        fx->pos_38    = wp->pos;
    }
}
