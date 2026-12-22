#include "common.h"
#include "st17.h"

// The homing shot: same code as st0b_homing_shot_move and its routines, with ST17's tables.
void st17_homing_shot_move(STAGE_OBJ *wp)
{
    st17_homing_shot_tbl[wp->routine_0](wp);
}

void st17_homing_shot_init(ST17_10C_B *wp)
{
    wp->routine_0           = 1;
    wp->routine_3           = 0x18;
    wp->sprite.u_E          = 0x60;
    wp->sprite.v_F          = 0x20;
    wp->sprite.size_10      = 8;
    wp->sprite.mode_0       = 0x3D48002E;
    wp->sprite.color_4.word = 0x2E40E040;
    wp->routine_1           = 0;
    wp->routine_2           = 0;
    wp->byte_C              = 0;
    wp->byte_E              = 0;
    wp->byte_F              = 0;
    wp->count_CC            = 0;
    wp->flags_0 |= 2;
    wp->sprite.pos_8[0] = wp->position.x = wp->position_fixed.f.x.words.integer;
    wp->sprite.pos_8[1] = wp->position.y = wp->position_fixed.f.y.words.integer;
    wp->sprite.pos_8[2] = wp->position.z = wp->position_fixed.f.z.words.integer;
    wp->position_fixed_prev              = wp->position_fixed.v;
    wp->position_prev                    = wp->position;
    wp->sprite.hit_14                    = 0;
    Sound_call2(0xF0, &wp->position);
}

void st17_homing_shot_charge(ST17_10C *wp)
{
    wp->count_CC++;
    wp->sprite.pos_8[0] = wp->position.x;
    wp->sprite.pos_8[1] = wp->position.y;
    wp->sprite.pos_8[2] = wp->position.z;
    if (wp->routine_3 == 0)
    {
        wp->byte_C = 1;
        wp->routine_0++;
        wp->sprite.dir_1C = st17_homing_shot_aim(wp);
        Sound_call2(0xF1, &wp->position);
    }
    else
    {
        st17_homing_shot_charge_draw(wp);
    }
}

void st17_homing_shot_fly(ST17_10C_B *wp)
{
    STCOM_SVECTOR dir;
    STCOM_SVECTOR target;
    sint32 hit;

    hit = Scr_line_check(wp);
    if (hit != 0)
    {
        Map_obj_hit_damage(hit, st17_homing_shot_damage_tbl[wp->byte_D]);
        wp->routine_3 = 0x18;
        wp->count_CC  = 0;
        wp->routine_0++;
        Sound_call2(0xF2, &wp->position);
        return;
    }
    if (wp->sprite.hit_14 & 0x2000000)
    {
        wp->routine_3 = 0x18;
        wp->count_CC  = 0;
        wp->routine_0++;
        Sound_call2(0xF2, &wp->position);
        return;
    }
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->position_prev       = wp->position;
    if (wp->byte_C >= 0)
    {
        wp->sprite.pos_8[0] = wp->position.x;
        wp->sprite.pos_8[1] = wp->position.y;
        wp->sprite.pos_8[2] = wp->position.z;
        wp->trail_D4[0]     = wp->position;
        wp->trail_D4[1]     = wp->trail_D4[0];
        wp->trail_D4[2]     = wp->trail_D4[1];
        wp->trail_D4[3]     = wp->trail_D4[2];
        wp->trail_D4[4]     = wp->trail_D4[3];
        wp->trail_D4[5]     = wp->trail_D4[4];
        return;
    }
    if (--wp->routine_3 == 0)
    {
        Close_SHL_WORK(wp);
    }
    else
    {
        target = st17_homing_shot_aim((ST17_10C *)wp);
        Vec_turn_toward(&dir, &target, &wp->sprite.dir_1C, 0x32, 0xFFFB10B);
        wp->sprite.dir_1C     = dir;
        wp->vel_xy_44.half[0] = (dir.x * 25) >> 2;
        wp->vel_xy_44.half[1] = (dir.y * 25) >> 2;
        wp->vel_z_48.half[0]  = (dir.z * 25) >> 2;
        wp->position_fixed.v.x += wp->vel_xy_44.half[0] << 8;
        wp->position_fixed.v.y += wp->vel_xy_44.half[1] << 8;
        wp->position_fixed.v.z += wp->vel_z_48.half[0] << 8;
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        st17_homing_shot_trail_draw((ST17_TRAIL *)wp);
        wp->trail_D4[5]     = wp->trail_D4[4];
        wp->trail_D4[4]     = wp->trail_D4[3];
        wp->trail_D4[3]     = wp->trail_D4[2];
        wp->trail_D4[2]     = wp->trail_D4[1];
        wp->trail_D4[1]     = wp->trail_D4[0];
        wp->trail_D4[0]     = wp->position;
        wp->sprite.pos_8[0] = wp->position.x;
        wp->sprite.pos_8[1] = wp->position.y;
        wp->sprite.pos_8[2] = wp->position.z;
    }
    if (wp->flags_0 & 1)
    {
        Set_Atari(&wp->position, 0xC0, 0, 0xA000, wp->reserved01, &wp->sprite.hit_14,
                  st17_homing_shot_atari_tbl[wp->byte_D] | 0x49000000, 0, 0x80);
    }
    wp->sprite.hit_14 = 0;
}

void st17_homing_shot_burst(ST17_10C *wp)
{
    uint8 c;
    uint8 g;

    if (wp->count_CC < 4)
    {
        c                       = 0x40 - wp->count_CC * 0x10;
        g                       = 0xE0 - wp->count_CC * 0x38;
        wp->sprite.color_4.word = 0x2E000000 | (c << 16) | (g << 8) | c;
    }
    else
    {
        wp->sprite.color_4.word = 0x2E000000;
        wp->flags_0 &= ~2;
    }
    wp->count_CC++;
    if (wp->routine_3 == 0)
    {
        Close_SHL_WORK(wp);
    }
    else
    {
        st17_homing_shot_burst_draw(wp);
    }
}

STCOM_SVECTOR st17_homing_shot_aim(ST17_10C *wp)
{
    STCOM_SVECTOR dir;
    STCOM_FIXED_VECTOR d;

    d.x = Player_work.position.x - wp->position.x;
    d.y = Player_work.position.y - wp->position.y;
    d.z = Player_work.position.z - wp->position.z;
    if (d.x > 0x687E || d.x < -0x687E || d.y > 0x687E || d.y < -0x687E || d.z > 0x687E ||
        d.z < -0x687E)
    {
        d.x >>= 2;
        d.y >>= 2;
        d.z >>= 2;
    }
    VectorNormalS(&d, &dir);
    return dir;
}

// code, xy, uv_1C, uv_24 first; this keeps source order and the other operand order.
void st17_homing_shot_trail_draw(ST17_TRAIL *wp)
{
    STCOM23_PACKET *p;
    uint8 i;

    for (i = 0; i < 6; i++)
    {
        p         = Billboard_alloc();
        p->code_4 = 0x2E80C080;
        // Index first: retail adds i * 8 to wp (not wp to it).
        p->xy_8    = (i + wp->point_D4)->xy_0;
        p->z_10    = (i + wp->point_D4)->z_4;
        p->uv_C    = 0x3D482080;
        p->uv_14   = 0x2E209F;
        p->uv_1C   = 0x3F80;
        p->uv_24   = 0x3F9F;
        p->size_18 = 0xC0 - i * 24;
        p->pad_20  = 0;
    }
}

void st17_homing_shot_charge_draw(ST17_10C *wp)
{
    STCOM23_PACKET *p;
    STCOM_SVECTOR pos;
    sint16 t;
    sint16 angle;
    sint16 radius;
    sint16 height;
    uint8 r;
    uint8 g;
    uint8 b;
    uint8 i;

    for (i = 0; i < 24; i++)
    {
        t = wp->count_CC;
        if (st17_homing_shot_spark_tbl[i].start_0 < t &&
            t < st17_homing_shot_spark_tbl[i].start_0 + 0x10)
        {
            p      = Billboard_alloc();
            t      = wp->count_CC - st17_homing_shot_spark_tbl[i].start_0;
            angle  = (st17_homing_shot_spark_tbl[i].angle_4 + t * 24) & 0xFFF;
            height = st17_homing_shot_spark_tbl[i].height_6 -
                     t * (st17_homing_shot_spark_tbl[i].height_6 / 16);
            radius = st17_homing_shot_spark_tbl[i].radius_2 -
                     t * (st17_homing_shot_spark_tbl[i].radius_2 / 16);
            if (t < 8)
            {
                r = (t + 1) * 12;
                g = (t + 1) * 28;
                b = r;
            }
            else
            {
                r = 0x60;
                g = 0xE0;
                b = 0x60;
            }
            pos.x      = wp->position.x + ((rsin(angle) * radius) >> 12);
            pos.z      = wp->position.z + ((rcos(angle) * radius) >> 12);
            pos.y      = wp->position.y + height;
            p->code_4  = 0x2E000000 | (b << 16) | (g << 8) | r;
            p->xy_8    = (pos.y << 16) + pos.x;
            p->z_10    = pos.z;
            p->uv_C    = 0x3D482040;
            p->uv_1C   = 0x3F40;
            p->uv_24   = 0x3F5F;
            p->uv_14   = 0x2E205F;
            p->size_18 = 0x40;
            p->pad_20  = 0;
        }
        if (t == st17_homing_shot_spark_tbl[i].start_0 + 0x10)
        {
            wp->routine_3--;
            wp->sprite.size_10 += 8;
        }
    }
}

void st17_homing_shot_burst_draw(ST17_10C *wp)
{
    STCOM23_PACKET *p;
    STCOM_SVECTOR pos;
    sint16 t;
    sint16 angle;
    sint16 radius;
    sint16 height;
    uint8 r;
    uint8 g;
    uint8 b;
    uint8 i;

    for (i = 0; i < 24; i++)
    {
        if (wp->count_CC < st17_homing_shot_spark_tbl[i].start_0 + 0x10)
        {
            p = Billboard_alloc();
            if (wp->count_CC < st17_homing_shot_spark_tbl[i].start_0)
            {
                r      = 0x60;
                g      = 0xE0;
                b      = 0x60;
                angle  = st17_homing_shot_spark_tbl[i].angle_4;
                height = (st17_homing_shot_spark_tbl[i].height_6 / 16) * wp->count_CC;
                radius = (st17_homing_shot_spark_tbl[i].radius_2 / 16) * wp->count_CC;
            }
            else
            {
                t      = wp->count_CC - st17_homing_shot_spark_tbl[i].start_0;
                r      = 0x60 - t * 6;
                g      = -0x20 - t * 14;
                b      = r;
                angle  = st17_homing_shot_spark_tbl[i].angle_4;
                height = st17_homing_shot_spark_tbl[i].start_0 *
                         (st17_homing_shot_spark_tbl[i].height_6 / 16);
                radius = st17_homing_shot_spark_tbl[i].start_0 *
                         (st17_homing_shot_spark_tbl[i].radius_2 / 16);
                height += t * (st17_homing_shot_spark_tbl[i].height_6 / 32);
                radius += t * (st17_homing_shot_spark_tbl[i].radius_2 / 32);
            }
            pos.x      = wp->position.x + ((rsin(angle) * radius) >> 12);
            pos.z      = wp->position.z + ((rcos(angle) * radius) >> 12);
            pos.y      = wp->position.y + height;
            p->code_4  = 0x2E000000 | (b << 16) | (g << 8) | r;
            p->xy_8    = (pos.y << 16) + pos.x;
            p->z_10    = pos.z;
            p->uv_C    = 0x3D482040;
            p->uv_1C   = 0x3F40;
            p->uv_24   = 0x3F5F;
            p->uv_14   = 0x2E205F;
            p->size_18 = 0x30;
            p->pad_20  = 0;
        }
        if (wp->count_CC == st17_homing_shot_spark_tbl[i].start_0 + 0x10)
        {
            wp->routine_3--;
        }
    }
}

// The boss's shot (SHL kind 7, st17_boss_side_shot and st17_boss_center_shot): runs its routine
// (st17_boss_shot_tbl).
void st17_boss_shot_move(ST17_10C *wp)
{
    st17_boss_shot_tbl[wp->routine_0](wp, &wp->part_D0);
}

// Routine 0: variants 0 and 1 fly sideways (byte_C picks the side) to a random end point;
// variant 2 starts with a random push by its volley index.
void st17_boss_shot_init(ST17_10C *wp, ST17_PART_D0 *part)
{
    uint32 r;
    sint16 r16;

    wp->flags_0 |= 2;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    part->flags_0           = 0;
    part->frame_1           = 0;
    part->timer_4           = 0;
    part->value_6           = 0;
    r                       = rand();
    r16                     = r; // case 2 reads a 16-bit copy (keeps its own register)
    switch (wp->variant_3)
    {
        case 0:
        case 1:
            if (wp->byte_C == 0)
            {
                part->end_x_A         = wp->position.x - ((r & 0xF) + 0x1900);
                wp->vel_xy_44.half[0] = -0x50 - (sint32)((r >> 2) & 3);
            }
            else
            {
                part->end_x_A         = wp->position.x + ((r & 0xF) + 0x1900);
                wp->vel_xy_44.half[0] = ((r >> 2) & 3) + 0x50;
            }
            wp->vel_xy_44.words.integer = 0;
            wp->vel_z_48.words.fraction = 0;
            wp->sprite.mode_0           = 0x3D08000E;
            wp->sprite.color_4.word     = 0x2C808080;
            wp->sprite.u_E              = st17_boss_shot_u_tbl[0];
            wp->sprite.v_F              = st17_boss_shot_v_tbl[0];
            break;
        case 2:
            switch (wp->byte_C)
            {
                case 0:
                case 7:
                    wp->acc_xy_4C.half[0] = -0x20 - (r16 & 0xF);
                    break;
                case 1:
                case 6:
                    wp->acc_xy_4C.half[0] = -0x10 - (r16 & 7);
                    break;
                case 2:
                case 5:
                    wp->acc_xy_4C.half[0] = (r16 & 7) + 0x10;
                    break;
                case 3:
                case 4:
                    wp->acc_xy_4C.half[0] = (r16 & 0xF) + 0x20;
                    break;
            }
            if (!(wp->byte_C & 1))
            {
                wp->acc_xy_4C.words.integer = -0x20 - (sint32)((r16 >> 3) & 0xF);
                wp->acc_z_50                = -0x10;
            }
            else
            {
                wp->acc_xy_4C.words.integer = ((r16 >> 3) & 0xF) + 0x20;
                wp->acc_z_50                = -0x10;
            }
            part->value_E           = (r16 >> 6) & 0xF;
            wp->sprite.mode_0       = 0x3C48000E;
            wp->sprite.color_4.word = 0x2C808080;
            wp->sprite.u_E          = st17_boss_shot_chase_u_tbl[0];
            wp->sprite.v_F          = st17_boss_shot_chase_v_tbl[0];
            break;
    }
    part->value_C       = wp->byte_F + wp->byte_D * 2;
    wp->sprite.size_10  = 0x40;
    wp->value_C8        = 0;
    wp->hit_C4          = 0;
    wp->value_C0        = 0;
    wp->hit_BC          = 0;
    wp->routine_0       = 1;
    wp->routine_1       = 0;
    wp->routine_2       = 0;
    wp->routine_3       = 0;
    wp->sprite.pos_8[0] = wp->position.x;
    wp->sprite.pos_8[1] = wp->position.y;
    wp->sprite.pos_8[2] = wp->position.z;
}

// Routine 1: moves by its variant (st17_boss_shot_variant_tbl), registers its hit box, and
// ends on a hit, a wall or its end point.
void st17_boss_shot_main(ST17_10C *wp, ST17_PART_D0 *part)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    part->random_2          = rand();
    st17_boss_shot_variant_tbl[wp->variant_3](wp, part);
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
    wp->sprite.pos_8[0]    = wp->position.x;
    wp->sprite.pos_8[1]    = wp->position.y;
    wp->sprite.pos_8[2]    = wp->position.z;
    st17_boss_shot_atari_set(wp, part);
    if (part->flags_0 & 1)
    {
        part->flags_0 &= ~1;
        wp->routine_0 = 2;
        wp->routine_1 = 0;
    }
}

// Routine 2: leaves an explosion effect and closes.
void st17_boss_shot_end(ST17_10C *wp, ST17_PART_D0 *part)
{
    ST17_MARK *ep;

    switch (wp->routine_1)
    {
        case 0:
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 5;
                ep->kind_2    = 0x80;
                ep->variant_3 = 0x41;
                ep->pos_38    = wp->position;
                ep->value_D   = 0;
            }
            wp->routine_1++;
            break;
        case 1:
            Close_SHL_WORK(wp);
            break;
    }
}

// Variant 0: flies straight.
void st17_boss_shot_straight(ST17_10C *wp, ST17_PART_D0 *part)
{
    uint8 frame;

    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    frame          = (part->frame_1 >> 1) % 6;
    wp->sprite.u_E = st17_boss_shot_u_tbl[frame * 2];
    wp->sprite.v_F = st17_boss_shot_v_tbl[frame * 2];
    part->frame_1++;
}

// Variant 1: flies straight, then past a random point curves back and drops.
void st17_boss_shot_drop(ST17_10C *wp, ST17_PART_D0 *part)
{
    uint8 frame;

    switch (wp->routine_1)
    {
        case 0:
            part->limit_x_8 = (rand() & 7) * 0x84 + 0x3A0;
            if (wp->byte_C == 1)
            {
                part->limit_x_8 = -part->limit_x_8;
            }
            wp->routine_1++;
            break;
        case 1:
            if (wp->byte_C == 0)
            {
                if (wp->position.x < part->limit_x_8)
                {
                    wp->routine_1++;
                }
            }
            else if (wp->position.x > part->limit_x_8)
            {
                wp->routine_1++;
            }
            break;
        case 2:
            if (part->timer_4 < 0x10)
            {
                if (wp->byte_C == 0)
                {
                    wp->vel_xy_44.half[0]++;
                }
                else
                {
                    wp->vel_xy_44.half[0]--;
                }
                wp->vel_xy_44.half[1]++;
                part->timer_4++;
            }
            else
            {
                wp->routine_1++;
            }
            break;
    }
    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    frame          = (part->frame_1 >> 1) % 6;
    wp->sprite.u_E = st17_boss_shot_u_tbl[frame * 2];
    wp->sprite.v_F = st17_boss_shot_v_tbl[frame * 2];
    part->frame_1++;
}

// Variant 2: slows from its push, bobs, then chases its target (the player) until it reaches
// it or 0x100 frames pass.
void st17_boss_shot_chase(ST17_10C *wp, ST17_PART_D0 *part)
{
    sint16 d;
    uint8 index;

    part->dx_10 = ST17_TARGET_CC(wp)->x - wp->position.x;
    part->dy_12 = ST17_TARGET_CC(wp)->y - wp->position.y;
    part->dz_14 = ST17_TARGET_CC(wp)->z - wp->position.z;
    switch (wp->routine_1)
    {
        case 0:
            if (part->timer_4 < 0x10)
            {
                wp->vel_xy_44.half[0] = (wp->acc_xy_4C.half[0] / 16) * (0x10 - part->timer_4);
                wp->vel_xy_44.half[1] = (wp->acc_xy_4C.half[1] / 16) * (0x10 - part->timer_4);
                wp->vel_z_48.half[0]  = (wp->acc_z_50 / 16) * (0x10 - part->timer_4);
                part->timer_4++;
            }
            else
            {
                part->timer_4         = 0;
                wp->vel_xy_44.half[0] = 0;
                wp->vel_xy_44.half[1] = 0;
                wp->vel_z_48.half[0]  = 0;
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
                wp->routine_1++;
            }
            break;
        case 1:
            if (part->timer_4 < 0x40)
            {
                switch (part->timer_4 >> 2)
                {
                    case 6:
                        wp->acc_xy_4C.half[1] = -1;
                        break;
                    case 2:
                    case 10:
                        wp->acc_xy_4C.half[1] = 0;
                        break;
                    case 0:
                    case 14:
                        wp->acc_xy_4C.half[1] = 1;
                        break;
                }
                part->timer_4++;
                wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
            }
            else
            {
                part->timer_4         = 0;
                wp->vel_xy_44.half[0] = 0;
                wp->vel_xy_44.half[1] = 0;
                wp->vel_z_48.half[0]  = 0;
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
                wp->routine_1++;
            }
            break;
        case 2:
            d = part->dx_10 >> 6;
            if (part->dx_10 > 0)
            {
                wp->vel_xy_44.half[0] = d + 4;
            }
            else
            {
                wp->vel_xy_44.half[0] = d - 4;
            }
            d = part->dy_12 >> 6;
            if (part->dy_12 > 0)
            {
                wp->vel_xy_44.half[1] = d + 4;
            }
            else
            {
                wp->vel_xy_44.half[1] = d - 4;
            }
            d = part->dz_14 >> 6;
            if (part->dz_14 > 0)
            {
                wp->vel_z_48.half[0] = d + 4;
            }
            else
            {
                wp->vel_z_48.half[0] = d - 4;
            }
            if (STCOM_ABS(part->dx_10) < 0x400 || STCOM_ABS(part->dy_12) < 0x400 ||
                STCOM_ABS(part->dz_14) < 0x400)
            {
                part->timer_4 = 0;
                wp->routine_1++;
            }
            break;
        case 3:
            if (part->value_E == 0)
            {
                d = part->dx_10 >> 4;
                if (part->dx_10 > 0)
                {
                    wp->vel_xy_44.half[0] = d + 0xC;
                }
                else
                {
                    wp->vel_xy_44.half[0] = d - 0xC;
                }
                d = part->dy_12 >> 4;
                if (part->dy_12 > 0)
                {
                    wp->vel_xy_44.half[1] = d + 0xC;
                }
                else
                {
                    wp->vel_xy_44.half[1] = d - 0xC;
                }
                d = part->dz_14 >> 4;
                if (part->dz_14 > 0)
                {
                    wp->vel_z_48.half[0] = d + 0xC;
                }
                else
                {
                    wp->vel_z_48.half[0] = d - 0xC;
                }
            }
            else
            {
                d = part->dx_10 >> 5;
                if (part->dx_10 > 0)
                {
                    wp->vel_xy_44.half[0] = d + 8;
                }
                else
                {
                    wp->vel_xy_44.half[0] = d - 8;
                }
                d = part->dy_12 >> 5;
                if (part->dy_12 > 0)
                {
                    wp->vel_xy_44.half[1] = d + 8;
                }
                else
                {
                    wp->vel_xy_44.half[1] = d - 8;
                }
                d = part->dz_14 >> 5;
                if (part->dz_14 > 0)
                {
                    wp->vel_z_48.half[0] = d + 8;
                }
                else
                {
                    wp->vel_z_48.half[0] = d - 8;
                }
            }
            if (part->timer_4 < 0x100)
            {
                part->timer_4++;
            }
            else
            {
                part->timer_4 = 0;
                part->flags_0 |= 1;
            }
            if (STCOM_ABS(part->dx_10) < 0x28 && STCOM_ABS(part->dy_12) < 0x28 &&
                STCOM_ABS(part->dz_14) < 0x28)
            {
                part->timer_4 = 0;
                part->flags_0 |= 1;
            }
            break;
    }
    wp->position.x += wp->vel_xy_44.half[0] + ((part->random_2 >> 2) & 3);
    wp->position.y += wp->vel_xy_44.half[1] + ((part->random_2 >> 4) & 3);
    wp->position.z += wp->vel_z_48.half[0];
    if (wp->routine_1 == 0)
    {
        wp->sprite.u_E = st17_boss_shot_chase_u_tbl[0];
        wp->sprite.v_F = st17_boss_shot_chase_v_tbl[0];
    }
    else
    {
        index          = part->frame_1 & 0x1E;
        wp->sprite.u_E = st17_boss_shot_chase_u_tbl[index];
        wp->sprite.v_F = st17_boss_shot_chase_v_tbl[index];
        part->frame_1++;
    }
}

// Registers its hit box, and flags it to end on a hit, a wall or past its end point.
void st17_boss_shot_atari_set(ST17_10C *wp, ST17_PART_D0 *part)
{
    sint32 flag;
    sint32 variant;

    if (wp->hit_BC & 0x0A000000)
    {
        part->flags_0 |= 1;
    }
    else
    {
        flag    = (wp->byte_E != 0) << 7;
        variant = wp->variant_3;
        if (variant >= 0)
        {
            if (variant < 2)
            {
                if ((wp->byte_C == 0 && wp->position.x < part->end_x_A) ||
                    (wp->byte_C == 1 && wp->position.x > part->end_x_A))
                {
                    part->flags_0 |= 1;
                }
            }
        }
        Set_Atari(&wp->position, 0x40, 0, 0x8000, wp->reserved01, &wp->hit_BC,
                  part->value_C | 0x04000000, 0, flag);
    }
    wp->hit_BC = 0;
    if (Scr_line_check(wp) != 0)
    {
        part->flags_0 |= 1;
    }
}

void st17_shl2e_move(STAGE_OBJ *wp)
{
    st17_shl2e_tbl[wp->routine_0](wp);
    Solid_mover_set(wp);
}

void st17_shl02_init(ST17_SHL *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR v;

    wp->col_c4 = 0;
    wp->col_c8 = 0;
    wp->box_78 = st17_shl02_box;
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
        switch (ST17_PL_SBYTE(0x508))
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
    if (!(wp->type_3 & 0x40) && ST17_PL_SBYTE(0x507) >= 3)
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
    st17_shl02_hit_effect_set(wp, 0);
    st17_shl02_atari_set(wp);
    Sound_call2(0x120, &wp->pos);
}

void st17_shl02_main(ST17_SHL *wp)
{
    if (Shot_map_check((STCOM23_WORK *)wp, 0) || wp->hit_7c)
    {
        if (wp->type_3 & 0x40)
        {
            Close_SHL_WORK(wp);
        }
        else
        {
            Close_PL_SHL_WORK(wp);
        }
        st17_shl02_hit_effect_set(wp, 1);
        return;
    }
    wp->old_fpos = wp->fpos;
    wp->old_pos  = wp->pos;
    if (wp->timer_b-- != 0)
    {
        wp->fpos.v.x += wp->vel.x << 8;
        wp->fpos.v.y += wp->vel.y << 8;
        wp->fpos.v.z += wp->vel.z << 8;
        wp->mpos.x = wp->pos.x = wp->fpos.f.x.words.integer;
        wp->mpos.y = wp->pos.y = wp->fpos.f.y.words.integer;
        wp->mpos.z = wp->pos.z = wp->fpos.f.z.words.integer;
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
    st17_shl02_atari_set(wp);
}

void st17_shl02_atari_set(ST17_SHL *wp)
{
    STCOM_SVECTOR p;
    sint32 flags;

    flags = Player_weapon_attack_calc(&Player_work, 2);
    p.x   = wp->pos.x * 2 - wp->old_pos.x;
    p.y   = wp->pos.y * 2 - wp->old_pos.y;
    p.z   = wp->pos.z * 2 - wp->old_pos.z;
    if (ST17_PL_SBYTE(0x171) == 0)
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

void st17_shl02_hit_effect_set(ST17_SHL *wp, sint32 arg)
{
    ST17_SHL_FX *fx;

    fx = Open_EFFECT_WORK();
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

void st17_boss_part_fx_move(STAGE_OBJ *wp)
{
    st17_boss_part_fx_tbl[wp->variant_3](wp);
}

void st17_boss_part_fx_0(STAGE_FX *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->mode_14  = 0x3D48000E;
        wp->color_18 = 0x2E808080;
        wp->u_22     = st17_boss_part_fx_0_uv_tbl[0];
        wp->v_23     = st17_boss_part_fx_0_uv_tbl_v[0];
        wp->w_24     = 0x60;
        wp->value_C  = 0;
        wp->timer_D  = 0;
        wp->routine_0++;
    }
    if (wp->value_C < 12)
    {
        wp->timer_D = (wp->value_C >> 1) % 6;
        wp->u_22    = st17_boss_part_fx_0_uv_tbl[wp->timer_D * 2];
        wp->v_23    = st17_boss_part_fx_0_uv_tbl_v[wp->timer_D * 2];
        wp->y_1E -= 6 + (rand() & 7);
        wp->z_20 += 12 + (rand() & 7);
        wp->value_C++;
        wp->w_24 += 2;
        wp->color_18 -= 0x80808;
    }
    else
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_boss_part_fx_1(ST17_MARK *wp)
{
    ST17_MARK *ep;
    sint16 r;
    sint16 dx;
    sint16 dz;
    sint32 t;

    if (wp->frame_E % 5 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 5;
            ep->kind_2    = 0x80;
            ep->variant_3 = 0x41;
            ep->value_D   = 2;
            ep->pos_38    = *wp->target_44;
            r             = rand();
            t             = (r >> 2) & 0x1FF;
            dx            = t;
            if (!(r & 1))
            {
                dx = -t;
            }
            t  = (r >> 6) & 0x1FF;
            dz = t;
            if (!((r >> 4) & 1))
            {
                dz = -t;
            }
            ep->pos_38.x += dx;
            ep->pos_38.y += 0x400 - ((r >> 8) & 0xFF);
            ep->pos_38.z += dz;
        }
    }
    if (++wp->frame_E == 41)
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_boss_part_fx_2(ST17_MARK *wp)
{
    ST17_MARK *ep;
    STCOM_SVECTOR *pos;
    sint16 r;
    sint16 dx;
    sint16 dy;
    sint16 dz;

    if (wp->frame_E % 5 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 5;
            ep->kind_2    = 0x80;
            ep->variant_3 = 0x41;
            ep->value_D   = 2;
            ep->pos_38    = *wp->target_44;
            pos           = &ep->pos_38;
            r             = rand();
            if (r & 1)
            {
                dx = ((r >> 2) & 0xFF) - 0x300;
            }
            else
            {
                dx = -0x300 - ((r >> 2) & 0x1FF);
            }
            if ((r >> 4) & 1)
            {
                dy = 0x180 - ((r >> 6) & 0xFF);
            }
            else
            {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1)
            {
                dz = 0x100 - ((r >> 10) & 0xFF);
            }
            else
            {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos->x += dx;
            pos->y += dy;
            pos->z += dz;
        }
    }
    if (++wp->frame_E == 41)
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_boss_part_fx_3(ST17_MARK *wp)
{
    ST17_MARK *ep;
    STCOM_SVECTOR *pos;
    sint16 r;
    sint16 dx;
    sint16 dy;
    sint16 dz;

    if (wp->frame_E % 5 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 5;
            ep->kind_2    = 0x80;
            ep->variant_3 = 0x41;
            ep->value_D   = 2;
            ep->pos_38    = *wp->target_44;
            pos           = &ep->pos_38;
            r             = rand();
            if (r & 1)
            {
                dx = 0x300 - ((r >> 2) & 0xFF);
            }
            else
            {
                dx = ((r >> 2) & 0x1FF) + 0x300;
            }
            if ((r >> 4) & 1)
            {
                dy = 0x180 - ((r >> 6) & 0xFF);
            }
            else
            {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1)
            {
                dz = 0x100 - ((r >> 10) & 0xFF);
            }
            else
            {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos->x += dx;
            pos->y += dy;
            pos->z += dz;
        }
    }
    if (++wp->frame_E == 41)
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_boss_part_fx_4(ST17_MARK *wp)
{
    ST17_MARK *ep;
    sint16 r;
    sint16 dx;
    sint16 dy;
    sint32 t;

    if (wp->frame_E % 5 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 5;
            ep->kind_2    = 0x80;
            ep->variant_3 = 0x41;
            ep->value_D   = 2;
            ep->pos_38    = *wp->target_44;
            r             = rand();
            t             = (r >> 2) & 0x1FF;
            dx            = t;
            if (!(r & 1))
            {
                dx = -t;
            }
            t  = (r >> 6) & 0x1FF;
            dy = t;
            if (!((r >> 4) & 1))
            {
                dy = -t;
            }
            ep->pos_38.x += dx;
            ep->pos_38.y += dy;
            ep->pos_38.z += -0x280 + ((r >> 8) & 0xFF);
        }
    }
    if (++wp->frame_E == 51)
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_burst_move(STAGE_OBJ *wp)
{
    st17_burst_variant_tbl[wp->variant_3](wp);
}

void st17_burst_flash_move(STAGE_OBJ *wp)
{
    st17_burst_flash_tbl[wp->routine_0](wp);
}

void st17_burst_flash_init(STAGE_FX *wp)
{
    STCOM_SVECTOR v;
    STCOM_SVECTOR joint;
    STCOM_FIXED_VECTOR out;
    STCOM_MATRIX m;
    ST17_JOINT_OWNER *owner;

    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
    wp->routine_0 = 1;
    wp->flags_6 |= 0x20;
    wp->type_F   = 0;
    wp->color_18 = 0x2E404040;
    wp->mode_14  = 0x3D080029;
    wp->frame_E  = 2;
    wp->u_22     = st17_burst_flash_uv_tbl[wp->type_F * 2];
    wp->v_23     = st17_burst_flash_uv_tbl_v[wp->type_F * 2];
    wp->w_24     = 0x30;
    owner        = Obj_id_work(wp->value_C);
    m            = owner->matrix_1E8[wp->timer_D];
    v.x          = st17_burst_flash_offset_tbl[wp->timer_D - 1].x;
    v.y          = 0;
    v.z          = st17_burst_flash_offset_tbl[wp->timer_D - 1].z;
    ApplyMatrix(&m, &v, &out);
    joint = owner->joint_180[wp->timer_D];
    out.x += joint.x;
    out.y += joint.y;
    out.z += joint.z;
    wp->x_1C       = out.x;
    wp->y_1E       = out.y;
    wp->z_20       = out.z;
    wp->u_28.count = wp->timer_D * 10 + 0xA0;
}

void st17_burst_flash_wait(STAGE_OBJ *wp)
{
    if (--wp->position_fixed.v.pad == 0)
    {
        wp->routine_0            = 2;
        wp->position_fixed.v.pad = 4;
    }
}

void st17_burst_flash_glow(STAGE_FX *wp)
{
    st17_screen_glow_draw(wp->u_28.count);
    if (--wp->u_28.count == 0)
    {
        wp->routine_0 = 3;
        wp->flags_0 |= 2;
    }
}

void st17_burst_flash_anim(STAGE_FX *wp)
{
    if (--wp->frame_E == 0)
    {
        wp->frame_E = 2;
        wp->type_F++;
        wp->u_22 = st17_burst_flash_uv_tbl[wp->type_F * 2];
        wp->v_23 = st17_burst_flash_uv_tbl_v[wp->type_F * 2];
        if (wp->type_F == 2)
        {
            wp->color_18 = 0x2E808080;
        }
        wp->mode_14 = 0x3D480009;
    }
    wp->w_24++;
    if (wp->type_F == 0xB)
    {
        wp->routine_0 = 4;
    }
}

void st17_burst_flash_end(STAGE_FX *wp)
{
    sint8 temp_v0;

    temp_v0     = (uint8)wp->frame_E - 1;
    wp->frame_E = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        Close_EFFECT_WORK(wp);
    }
}

void st17_burst_ball_move(STAGE_OBJ *wp)
{
    st17_burst_ball_tbl[wp->routine_0](wp);
}

void st17_burst_ball_init(STAGE_FX *wp)
{
    wp->routine_1 = 0;
    wp->routine_0 = 1;
    wp->routine_3 = wp->timer_D;
    wp->color_18  = 0x2EC0C0C0;
    wp->mode_14   = 0x3D08002E;
    wp->frame_E   = 0x10;
    wp->u_22      = 0xE0;
    wp->routine_2 = 0;
    wp->type_F    = 0;
    wp->timer_D   = wp->timer_D * 6 + 8;
    wp->v_23      = 0x60;
}

void st17_burst_ball_wait(ST17_BURST *wp)
{
    uint32 i;
    uint32 j;
    sint16 d;
    ST17_JOINT_OWNER *owner;
    uint32 h;
    uint8 *pairs;
    uint8 *pair;

    pairs = wp->pair_28[0];
    if (--wp->timer_D == 0)
    {
        wp->routine_0 = 2;
        wp->flags_0 |= 2;
        if (STAGE_SCENE_BYTE(8) == 5 || STAGE_SCENE_BYTE(8) != 7)
        {
            i        = ((rand() & 0xF) + 0x10) << 6;
            d        = ((rand() & 7) + 0xD) << 7;
            h        = (uint32)(rsin(d) * 75) >> 8;
            d        = (uint32)(rcos(d) * 75) >> 8;
            wp->w_24 = 50;
        }
        else
        {
            i        = (rand() & 0x1F) << 6;
            d        = ((rand() & 7) + 0xC) << 7;
            h        = (uint32)(rsin(d) * 25) >> 6;
            d        = (uint32)(rcos(d) * 25) >> 6;
            wp->w_24 = 100;
        }
        owner    = Obj_id_work(wp->value_C);
        wp->x_1C = owner->position.x + ((rcos(i) * d) >> 12);
        wp->z_20 = owner->position.z + ((rsin(i) * d) >> 12);
        wp->y_1E = owner->position.y + h;
        j        = 0;
        pair     = pairs;
        do
        {
            j++;
            pair[0] = rand() & 0x1F;
            pair[1] = (rand() & 7) + 0xC;
            pair += 2;
        } while (j < 12);
        if (wp->routine_3 & 1)
        {
            if (rand() & 1)
            {
                Sound_call(0xA4, 0, 0);
            }
            else
            {
                Sound_call(0xA5, 0, 0);
            }
        }
        else if (!(rand() & 0xF))
        {
            Sound_call(0xA4, 0, 0);
        }
    }
}

void st17_burst_ball_grow(STAGE_FX *wp)
{
    sint32 c;

    wp->x_1C += (rcos(0) * 10) >> 12;
    wp->z_20 += (rsin(0) * 10) >> 12;
    wp->frame_E--;
    c            = wp->frame_E * 12;
    wp->color_18 = 0x2E000000 + (c << 16) + (c << 8) + c;
    wp->w_24 += 8;
    wp->timer_D++;
    wp->type_F++;
    st17_burst_ball_draw(wp);
    if (wp->frame_E == 0)
    {
        wp->routine_0 = 3;
        wp->flags_0 &= ~2;
    }
}

void st17_burst_ball_fade(STAGE_FX *wp)
{
    wp->x_1C += (rcos(0) * 10) >> 12;
    wp->z_20 += (rsin(0) * 10) >> 12;
    wp->timer_D++;
    wp->type_F--;
    st17_burst_ball_draw(wp);
    if (wp->type_F == 0)
    {
        Close_EFFECT_WORK(wp);
    }
}

// Draws the burst's twelve sparks. The code constant is assigned inside the colour expression
// so loop.c keeps it in the loop (a literal is associated with c << 16 and hoisted), and the
// first uv word is computed before it so the u/v invariants are hoisted first.
void st17_burst_ball_draw(STAGE_FX *wp)
{
    STCOM_SVECTOR_W pos;
    uint8 *pairs;
    STCOM23_PACKET *p;
    uint8 *pair;
    sint32 latitude;
    sint32 longitude;
    sint32 h;
    sint16 dist;
    uint8 i;
    uint8 c;
    sint32 r;
    uint8 u;
    uint32 color;
    uint8 v;
    uint32 uv;

    pairs = ((ST17_BURST *)wp)->pair_28[0];
    i     = 0;
    c     = (uint8)(wp->type_F * 6);
    u     = 0x40;
    v     = 0;
    r     = wp->timer_D * 2 + 100;
    do
    {
        pair      = (uint8 *)(i * 2 + (uint32)pairs);
        latitude  = pair[1] << 7;
        h         = (rsin(latitude) * r) >> 12;
        dist      = (rcos(latitude) * r) >> 12;
        longitude = pair[0] << 7;
        pos.v.x   = wp->x_1C + ((rcos(longitude) * dist) >> 12);
        pos.v.z   = wp->z_20 + ((rsin(longitude) * dist) >> 12);
        pos.v.y   = wp->y_1E + h;
        p         = Billboard_alloc();
        uv        = 0x3D480000 | (v << 8) | u;
        p->code_4 = (c << 16) | ((c << 8) | (color = 0x2E000000)) | c;
        p->uv_C   = uv;
        p->uv_14  = 0x4E0000 | (v << 8) | (u + 0x1F);
        p->uv_1C  = ((v + 0x1F) << 8) | u;
        p->uv_24  = ((v + 0x1F) << 8) | (u + 0x1F);
        p->xy_8   = *(uint32 *)&pos.v.x;
        p->z_10   = *(uint32 *)&pos.v.z;
        if (STAGE_SCENE_BYTE(8) == 5 || STAGE_SCENE_BYTE(8) != 7)
        {
            p->size_18 = wp->timer_D + 0x50;
        }
        else
        {
            p->size_18 = wp->timer_D + 0x82;
        }
        i++;
        p->pad_20 = 0;
    } while (i < 12);
}

// Draws a translucent grey full-screen rectangle (level: its brightness in steps of 32).
void st17_screen_glow_draw(uint8 level)
{
    ST17_TILE *tile;
    DR_MODE *mode;
    sint32 c;

    c    = level << 5;
    tile = (ST17_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->code |= 2;
    tile->b0 = tile->g0 = tile->r0 = c;
    mode                           = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(mode, 0, 0, 0x2F, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}
