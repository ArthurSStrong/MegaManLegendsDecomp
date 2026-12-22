#include "common.h"
#include "shl05.h"

// Module entry: ROCK_NEO.EXE's SHL table (0x80089A28) points every special weapon here.
void shl05_move(SHL_WORK *wp)
{
    SVECTOR p;

    shl05_move_tbl[wp->routine_0](wp);
    p.vx = wp->draw.spr.x_90;
    p.vy = wp->draw.spr.y_92;
    p.vz = wp->draw.spr.z_94;
    if (wp->index_c)
    {
        Set_Atari(&p, 8, 0, 0x6000, wp->work_id_1, &wp->col_c4,
                  Weapon_5_param_tbl[Player_work.weapon_5_attack_level].flags_0 | 0x8000000, 0,
                  0x80);
    }
    else
    {
        Set_Atari(&p, 8, 0, 0x4000, wp->work_id_1, &wp->col_c4,
                  Weapon_5_param_tbl[Player_work.weapon_5_attack_level].flags_0 | 0x8000000, 0,
                  0x80);
    }
    Model_Shadow_Trans(wp, 0x18, 0x200, 0);
    Solid_mover_set(wp);
}

// Routine 0: throws the bomb along the camera pitch and player facing, with gravity ay 0x200.
void shl05_init(SHL_WORK *wp)
{
    SVECTOR dir;
    SVECTOR rot;
    VECTOR v;
    MATRIX m;

    Homing_target_clear(wp->index_c);
    wp->routine_1 = 0;
    wp->timer_b   = 0;
    wp->mode_a    = 0;
    wp->value_e   = 0;
    wp->col_c4    = 0;
    wp->col_c8    = 0;
    wp->flags_0 |= 0; // stored back unchanged in retail
    wp->flags_6 |= 0x20;
    rot.vx = Camera_pitch_get();
    rot.vy = wp->rot_y & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(&m, &dir, &v);
    dir.vx = v.vx;
    dir.vy = v.vy;
    dir.vz = v.vz;
    wp->vel.vx =
        (dir.vx * Weapon_5_param_tbl[Player_work.weapon_5_dist_level].speed_4) >> 4;
    wp->vel.vy =
        (dir.vy * Weapon_5_param_tbl[Player_work.weapon_5_dist_level].speed_4) >> 4;
    wp->vel.vz =
        (dir.vz * Weapon_5_param_tbl[Player_work.weapon_5_dist_level].speed_4) >> 4;
    wp->ax                = 0;
    wp->ay                = 0x200;
    wp->az                = 0;
    wp->hit_7c            = 0;
    wp->draw.spr.code_88  = 0x3D48000E;
    wp->draw.spr.color_8c = 0x2C808080;
    Obj_pos_adj_round(&wp->fpos, &wp->pos);
    wp->old_fpos.w.x = wp->fpos.w.x - (wp->vel.vx << 10);
    wp->old_fpos.w.y = wp->fpos.w.y;
    wp->old_fpos.w.z = wp->fpos.w.z - (wp->vel.vz << 10);
    Obj_pos_adj_round(&wp->old_fpos, &wp->old_pos);
    wp->box_78            = &shl05_box;
    wp->draw.spr.scale_96 = shl05_scale_tbl[0].scale_96;
    wp->draw.spr.scale_97 = shl05_scale_tbl[0].scale_97;
    wp->draw.spr.size_98  = 0x18;
    wp->flags_0 |= 2;
    wp->value_74 = 1;
    shl05_player_dist_set(wp);
    wp->draw.spr.x_90 = wp->pos.vx;
    wp->draw.spr.y_92 = wp->pos.vy - 8;
    wp->draw.spr.z_94 = wp->pos.vz;
    wp->value_e &= ~4;
    wp->routine_0++;
    Sound_call2(0x127, &wp->pos);
    if (shl05_map_bounce(wp))
    {
        wp->routine_0 = 3;
        wp->bit_d     = 0;
    }
}

// Routine 1: flies and bounces; blows up on a hit, or goes to routine 3 once it stops or
// after 150 frames.
void shl05_bounce(SHL_WORK *wp)
{
    SVECTOR unused;
    SHL_FX *fx;

    shl05_player_dist_set(wp);
    if (Shot_map_check(wp, 0) || wp->hit_7c)
    {
        wp->draw.spr.value_9c = 0;
        fx                    = Open_EFFECT_WORK();
        if (fx)
        {
            shl05_explosion_set(wp, fx);
        }
        wp->flags_0 = 0;
        Close_PL_SHL_WORK(wp);
        return;
    }
    wp->old_fpos          = wp->fpos;
    wp->old_pos           = wp->pos;
    wp->draw.spr.color_8c = 0x2C808080;
    shl05_pos_update(wp);
    Obj_pos_adj_round(&wp->old_fpos, &wp->old_pos);
    Obj_pos_adj_round(&wp->fpos, &wp->pos);
    if ((Game_work.stage_no == 0x10 || Game_work.stage_no == 0x11) && wp->pos.vy >= -1)
    {
        wp->flags_0 = 0;
        Close_PL_SHL_WORK(wp);
        return;
    }
    if (shl05_map_bounce(wp))
    {
        wp->routine_0 = 3;
        wp->bit_d     = 0;
    }
    if (wp->mode_a >= 150)
    {
        wp->routine_0 = 3;
        wp->bit_d     = 0;
    }
    else
    {
        wp->mode_a++;
        if (++wp->routine_1 >= 6)
        {
            wp->routine_1 = 0;
        }
    }
    wp->draw.spr.x_90     = wp->pos.vx;
    wp->draw.spr.y_92     = wp->pos.vy - 8;
    wp->draw.spr.z_94     = wp->pos.vz;
    wp->draw.spr.scale_96 = shl05_scale_tbl[wp->routine_1].scale_96;
    wp->draw.spr.scale_97 = shl05_scale_tbl[wp->routine_1].scale_97;
}

// Routine 2: explodes at once and closes.
void shl05_explode(SHL_WORK *wp)
{
    SHL_FX *fx;

    wp->draw.spr.code_88  = 0x3D48000E;
    wp->draw.spr.color_8c = 0x2C808080;
    wp->draw.spr.scale_97 = wp->draw.spr.scale_96 = 0xD8;
    wp->draw.spr.size_98                          = 0x20;
    wp->draw.spr.x_90 = wp->pos.vx = wp->fpos.h.x;
    wp->draw.spr.y_92 = wp->pos.vy = wp->fpos.h.y;
    wp->draw.spr.z_94 = wp->pos.vz = wp->fpos.h.z;
    fx                             = Open_EFFECT_WORK();
    if (fx)
    {
        shl05_explosion_set(wp, fx);
    }
    wp->flags_0 = 0;
    Close_PL_SHL_WORK(wp);
}

// Routine 3: keeps rolling and blinks (faster after 15 frames); explodes after 30 frames or on
// a hit.
void shl05_fuse(SHL_WORK *wp)
{
    SHL_FX *fx;
    sint16 mask;

    if (Shot_map_check(wp, 0) || wp->hit_7c)
    {
        wp->draw.spr.value_9c = 0;
        goto end;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    shl05_pos_update(wp);
    Obj_pos_adj_round(&wp->old_fpos, &wp->old_pos);
    Obj_pos_adj_round(&wp->fpos, &wp->pos);
    if ((Game_work.stage_no == 0x10 || Game_work.stage_no == 0x11) && wp->pos.vy >= -1)
    {
        goto remove;
    }
    shl05_map_bounce(wp);
    wp->draw.spr.x_90     = wp->pos.vx;
    wp->draw.spr.y_92     = wp->pos.vy - 8;
    wp->draw.spr.z_94     = wp->pos.vz;
    wp->draw.spr.scale_96 = shl05_scale_tbl[wp->routine_1].scale_96;
    wp->draw.spr.scale_97 = shl05_scale_tbl[wp->routine_1].scale_97;
    if (wp->vel.vx)
    {
        if (++wp->routine_1 >= 6)
        {
            wp->routine_1 = 0;
        }
    }
    shl05_player_dist_set(wp);
    if (wp->bit_d < 30)
    {
        if (wp->bit_d < 15)
        {
            mask = 1;
        }
        else
        {
            mask = -1;
        }
        if (wp->bit_d & mask)
        {
            if ((wp->draw.spr.color_8c & 0xFF) == 0xFF)
            {
                wp->draw.spr.color_8c = 0x2C808080;
            }
            else
            {
                wp->draw.spr.color_8c = 0x2CFFFFFF;
            }
        }
        wp->bit_d++;
        return;
    }
end:
    fx = Open_EFFECT_WORK();
    if (fx)
    {
        shl05_explosion_set(wp, fx);
    }
remove:
    wp->flags_0 = 0;
    Close_PL_SHL_WORK(wp);
}

// Routine 4: sets the bomb's sprite at its position, nothing else (no code moves it here).
void shl05_move_4(SHL_WORK *wp)
{
    wp->draw.spr.code_88  = 0x3D48000E;
    wp->draw.spr.color_8c = 0x2C808080;
    Obj_pos_adj_round(&wp->fpos, &wp->pos);
    wp->draw.spr.x_90     = wp->pos.vx;
    wp->draw.spr.y_92     = wp->pos.vy - 0x10;
    wp->draw.spr.z_94     = wp->pos.vz;
    wp->old_fpos          = wp->fpos;
    wp->old_pos           = wp->pos;
    wp->draw.spr.scale_97 = wp->draw.spr.scale_96 = 0xD8;
    wp->draw.spr.size_98                          = 0x20;
    wp->flags_0 |= 2;
}

// Map collision: on the floor (0x1000) the bomb stops when slow, otherwise bounces at 160/256 and
// halves its horizontal speed; smoke and sound, velocity reflected. Returns 1 when it stopped.
sint16 shl05_map_bounce(SHL_WORK *wp)
{
    SHL05_FX *fx;
    sint32 hit;
    sint32 v;
    sint16 stop;

    stop         = 0;
    wp->value_74 = 1;
    shl05_player_dist_set(wp);
    hit = Scr_collision_check(wp);
    if (hit != 0)
    {
        if (hit & 0x1000)
        {
            if ((wp->vel.vy < 0 ? -wp->vel.vy : wp->vel.vy) <= 0x1000)
            {
                stop       = 1;
                wp->vel.vx = 0;
                wp->vel.vy = 0;
                wp->vel.vz = 0;
                wp->ax     = 0;
                wp->ay     = 0;
                wp->az     = 0;
            }
            else
            {
                v          = wp->vel.vy * 160;
                v          = v < 0 ? (uint32)-v >> 8 : (uint32)v >> 8;
                wp->vel.vy = v;
                wp->vel.vx = wp->vel.vx >> 1;
                wp->vel.vz = wp->vel.vz >> 1;
            }
            if (Game_work.stage_no == 11 && wp->pos.vy == -1)
            {
                Close_PL_SHL_WORK(wp);
                Sound_call2(0x102, &wp->pos);
                fx = Open_EFFECT_WORK();
                if (fx)
                {
                    fx->spr = wp->draw.spr;
                }
                shl05_bounce_fx_set(wp, (SHL_FX *)fx);
            }
            else
            {
                Sound_call2(0x129, &wp->pos);
                fx = Open_EFFECT_WORK();
                if (fx)
                {
                    fx->routine_0 = 1;
                    fx->kind_2    = 0x83;
                    fx->variant_3 = 0;
                    fx->spr       = wp->draw.spr;
                }
            }
        }
        else
        {
            if (Game_work.stage_no != 11 || wp->pos.vy != -1)
            {
                Sound_call2(0x129, &wp->pos);
            }
            fx = Open_EFFECT_WORK();
            if (fx)
            {
                fx->routine_0 = 1;
                fx->kind_2    = 0x83;
                fx->variant_3 = 0;
                fx->spr       = wp->draw.spr;
            }
        }
        Scr_vec_reflect(&wp->vel, hit);
    }
    return stop;
}

// Adds the acceleration, clamps each velocity axis to 0x6000 and moves fpos.
void shl05_pos_update(SHL_WORK *wp)
{
    wp->vel.vx += wp->ax;
    wp->vel.vy += wp->ay;
    wp->vel.vz += wp->az;
    if (wp->vel.vx < -0x6000)
    {
        wp->vel.vx = -0x6000;
    }
    else if (wp->vel.vx > 0x6000)
    {
        wp->vel.vx = 0x6000;
    }
    if (wp->vel.vy < -0x6000)
    {
        wp->vel.vy = -0x6000;
    }
    else if (wp->vel.vy > 0x6000)
    {
        wp->vel.vy = 0x6000;
    }
    if (wp->vel.vz < -0x6000)
    {
        wp->vel.vz = -0x6000;
    }
    else if (wp->vel.vz > 0x6000)
    {
        wp->vel.vz = 0x6000;
    }
    wp->fpos.w.x += wp->vel.vx << 8;
    wp->fpos.w.y += wp->vel.vy << 8;
    wp->fpos.w.z += wp->vel.vz << 8;
    // Retail stores the position back unchanged.
    wp->pos.vx = wp->pos.vx;
    wp->pos.vy = wp->pos.vy;
    wp->pos.vz = wp->pos.vz;
}

// Sets fx up as an Effect_explosion (effect 0x80) at the bomb, bigger at the higher level.
void shl05_explosion_set(SHL_WORK *wp, SHL_FX *fx)
{
    fx->routine_0 = 5;
    fx->kind_2    = 0x80;
    fx->variant_3 = 2;
    fx->value_e   = 1;
    if (Player_work.weapon_5_attack_level == 0)
    {
        fx->size_d = 1;
    }
    else
    {
        fx->size_d = 2;
    }
    fx->pos_38 = wp->pos;
}

// Stores the bomb's distance to the player, scaled to 0..0x80, in shl05_player_dist.
void shl05_player_dist_set(SHL_WORK *wp)
{
    uint32 d;

    d = shl05_vec_distance(&Player_work.pos, &wp->pos);
    if (d < 0x1C00)
    {
        shl05_player_dist = d >> 6;
    }
    else
    {
        shl05_player_dist = 0x80;
    }
}

// Distance between two points.
sint32 shl05_vec_distance(SVECTOR *a, SVECTOR *b)
{
    sint32 dx;
    sint32 dy;
    sint32 dz;

    dx = a->vx - b->vx;
    dy = a->vy - b->vy;
    dz = a->vz - b->vz;
    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

// Sets fx up as effect 0x19 at the bomb (when it lands where Game_work.stage_no is 11 and
// y is -1; what that effect is is still unknown).
void shl05_bounce_fx_set(SHL_WORK *wp, SHL_FX *fx)
{
    fx->routine_0 = 1;
    fx->kind_2    = 0x19;
    fx->variant_3 = 0;
    fx->pos_38    = wp->pos;
}
