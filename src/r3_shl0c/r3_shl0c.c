#include "common.h"
#include "shl0c.h"

// Module entry: ROCK_NEO.EXE's SHL table (0x80089A28) points every special weapon here.
void shl0c_move(SHL_WORK *wp)
{
    shl0c_move_tbl[wp->routine_0](wp);
}

// Routine 0: sets the shot up.
void shl0c_init(SHL_WORK *wp)
{
    SVECTOR rot;
    SVECTOR p;
    VECTOR v;

    wp->box_78 = &shl0c_box;
    wp->col_bc = 0;
    wp->col_c0 = 0;
    wp->col_c4 = 0;
    wp->col_c8 = 0;
    wp->flags_0 |= 6;
    wp->flags_6 |= 0x20;
    Homing_target_clear(wp->bit_d);
    wp->value_f = Player_work.weapon_12_sp_perform;
    rot.vx      = Camera_pitch_get();
    rot.vy      = Player_work.rot.vy & 0xFFF;
    rot.vz      = 0;
    RotMatrixYXZ(&rot, &wp->draw.mdl.mtx_8c);
    v.vx = v.vy = v.vz = shl0c_scale_tbl[wp->value_f];
    ScaleMatrix(&wp->draw.mdl.mtx_8c, &v);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1000;
    ApplyMatrix(&wp->draw.mdl.mtx_8c, &rot, &v);
    wp->vel.vx          = (uint32)(v.vx * 5) >> 1;
    wp->vel.vy          = (uint32)(v.vy * 5) >> 1;
    wp->vel.vz          = (uint32)(v.vz * 5) >> 1;
    p                   = Player_work.pos_3c8;
    wp->fpos.w.x        = (p.vx << 16) + (wp->vel.vx << 10);
    wp->fpos.w.y        = (p.vy << 16) + (wp->vel.vy << 10);
    wp->fpos.w.z        = (p.vz << 16) + (wp->vel.vz << 10);
    wp->draw.mdl.pos.vx = wp->pos.vx = wp->fpos.h.x;
    wp->draw.mdl.pos.vy = wp->pos.vy = wp->fpos.h.y;
    wp->draw.mdl.pos.vz = wp->pos.vz = wp->fpos.h.z;
    wp->old_fpos                     = wp->fpos;
    wp->old_pos                      = wp->pos;
    wp->draw.mdl.color_b4            = 0x02808080;
    Model_work_init(wp, 0);
    shl0c_atari_set(wp);
    Sound_call2(0x134, &wp->pos);
    wp->routine_0++;
}

// Routine 1: runs the shot until it closes itself.
void shl0c_main(SHL_WORK *wp)
{
    SVECTOR rot;
    SVECTOR p;
    VECTOR v;
    SHL_MODEL *mp;

    mp = &wp->draw.mdl;
    if (shl0c_fire_released())
    {
        goto end;
    }
    wp->draw.mdl.color_b4 = 0x02808080;
    if (wp->col_c4 & 0x0C000000)
    {
        wp->draw.mdl.color_b4 = 0x02E0E0E0;
        Player_work.value_44c |= 3;
    }
    else if (shl0c_enemy_shot_check(wp))
    {
        Player_work.value_44c |= 1;
    }
    if (Player_work.weapon_12_bullet_left == 0)
    {
    end:
        Sound_call2(0x135, &wp->pos);
        Close_PL_SHL_WORK(wp);
        return;
    }
    if (Player_work.weapon_12_bullet_left != 0x7FFF)
    {
        Player_work.weapon_12_bullet_left--;
    }
    rot.vx = Camera_pitch_get();
    rot.vy = Player_work.rot.vy & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &wp->draw.mdl.mtx_8c);
    v.vx = v.vy = v.vz = shl0c_scale_tbl[wp->value_f];
    ScaleMatrix(&wp->draw.mdl.mtx_8c, &v);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1000;
    ApplyMatrix(&wp->draw.mdl.mtx_8c, &rot, &v);
    wp->vel.vx   = (uint32)(v.vx * 5) >> 1;
    wp->vel.vy   = (uint32)(v.vy * 5) >> 1;
    wp->vel.vz   = (uint32)(v.vz * 5) >> 1;
    p            = Player_work.pos_3c8;
    wp->fpos.w.x = (p.vx << 16) + (wp->vel.vx << 10);
    wp->fpos.w.y = (p.vy << 16) + (wp->vel.vy << 10);
    wp->fpos.w.z = (p.vz << 16) + (wp->vel.vz << 10);
    mp->pos.vx = wp->pos.vx = wp->fpos.h.x;
    mp->pos.vy = wp->pos.vy = wp->fpos.h.y;
    mp->pos.vz = wp->pos.vz = wp->fpos.h.z;
    wp->old_fpos            = wp->fpos;
    wp->old_pos             = wp->pos;
    shl0c_atari_set(wp);
}

uint8 shl0c_fire_released(void)
{
    if ((PLAYER_WORK_PTR->pad_cur & PLAYER_WORK_PTR->key_shot_r) && Pl_shot_busy(&Player_work))
    {
        return 0;
    }
    return 1;
}

// Sets the shot's two hit boxes (hit and guard layer) one step ahead, sized by level.
void shl0c_atari_set(SHL_WORK *wp)
{
    SVECTOR p;

    p.vx = (wp->fpos.w.x + (wp->vel.vx << 10)) >> 16;
    p.vy = (wp->fpos.w.y + (wp->vel.vy << 10)) >> 16;
    p.vz = (wp->fpos.w.z + (wp->vel.vz << 10)) >> 16;
    Set_Atari(&p, shl0c_atari_size_tbl[wp->value_f], 0, 0, wp->work_id_1, &wp->col_c4, 0x2000001, 0,
              0x80);
    Set_Atari(&p, shl0c_atari_size_tbl[wp->value_f], 0, 0x4000, wp->work_id_1, &wp->col_bc,
              0x28000001, 0, 0x80);
    wp->col_bc = 0;
    wp->col_c0 = 0;
    wp->col_c4 = 0;
    wp->col_c8 = 0;
}

// 1 if an enemy shot (Shl_work_tbl) is within 1000 units of the player and inside the arc
// shl0c_range_tbl[level] around the player's facing.
uint8 shl0c_enemy_shot_check(SHL_WORK *wp)
{
    SVECTOR p;
    SVECTOR r;
    SVECTOR q;
    VECTOR d;
    SHL0C_OBJ *obj;
    uint32 i;
    uint32 ang;
    uint32 hi;
    uint32 range;

    p     = Player_work.pos;
    r     = Player_work.rot;
    range = shl0c_range_tbl[wp->value_f];
    for (i = 0; i < 32; i++)
    {
        obj = &Shl_work_tbl[i];
        if (obj->flag_0 == 0)
        {
            continue;
        }
        q    = obj->pos;
        d.vx = p.vx - q.vx;
        if (d.vx < -2000 || d.vx > 2000)
        {
            continue;
        }
        d.vy = p.vy - q.vy;
        if (d.vy < -2000 || d.vy > 2000)
        {
            continue;
        }
        d.vz = p.vz - q.vz;
        if (d.vz < -2000 || d.vz > 2000)
        {
            continue;
        }
        if ((uint32)(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz) > 999999)
        {
            continue;
        }
        ang = ratan2(d.vx, d.vz) & 0xFFF;
        hi  = (r.vy + range) & 0xFFF;
        if (hi < r.vy || ((r.vy - range) & 0xFFF) > r.vy)
        {
            if (ang < hi || ((r.vy - range) & 0xFFF) < ang)
            {
                return 1;
            }
        }
        else if (ang < hi && ((r.vy - range) & 0xFFF) < ang)
        {
            return 1;
        }
    }
    return 0;
}
