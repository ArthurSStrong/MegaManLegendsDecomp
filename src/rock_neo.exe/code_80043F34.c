#include "common.h"
#include "code_80043f34.h"

// Small data reached through $gp
uint8 effect_smoke_time_small[4];
uint8 effect_smoke_time_mid[4];
uint8 effect_smoke_time_large[4];

void Effect_explosion(CODE43_WORK *wp)
{
    Effect_explosion_tbl[wp->routine_8](wp);
}

// The 4..6 range test is a switch: retail compares i < 7 and i < 4 separately.
void Effect_explosion_init(CODE43_WORK *wp)
{
    sint32 st;
    uint32 i;
    CODE43_WORK *n;

    if (wp->variant_3 == 0xFE)
    {
        wp->sound_flag_c = 0;
        wp->variant_3    = 0xC2;
    }
    else
    {
        wp->sound_flag_c = 1;
    }
    if (wp->sel_e != 0)
    {
        wp->flags_0 |= 0x82;
    }
    else
    {
        wp->flags_0 |= 2;
    }
    st                 = wp->variant_3 & 0xF;
    CODE43_H(wp, 0x44) = Effect_explosion_speed_tbl[st][wp->sel_d].a;
    CODE43_H(wp, 0x46) = Effect_explosion_speed_tbl[st][wp->sel_d].b;
    wp->word_40        = 0x2808080;
    wp->index_a        = 0;
    wp->pos_38.w       = 0;
    CODE43_W(wp, 0x18) = 0x1000;
    CODE43_W(wp, 0x1C) = 0;
    CODE43_W(wp, 0x20) = 0x1000;
    CODE43_W(wp, 0x24) = 0;
    CODE43_W(wp, 0x28) = 0x1000;
    CODE43_W(wp, 0x2C) = 0;
    CODE43_W(wp, 0x30) = 0;
    CODE43_W(wp, 0x34) = 0;
    CODE43_H(wp, 0x28) = 0;
    CODE43_H(wp, 0x20) = 0;
    CODE43_H(wp, 0x18) = 0;
    if (wp->variant_3 & 0x80)
    {
        st = 0;
    }
    else if (wp->variant_3 & 0x20)
    {
        Sound_call2(0xA4, &wp->pos_38);
        wp->sound_flag_c = 0;
        st               = 2;
        Swing_Camera(0x1E);
        n = Open_EFFECT_WORK();
        if (n != 0)
        {
            n->flags_0               = 5;
            n->kind_2                = 0x80;
            n->variant_3             = 5;
            *(CODE43_B8 *)&n->pos_38 = *(CODE43_B8 *)&wp->pos_38;
        }
        n = Open_EFFECT_WORK();
        if (n != 0)
        {
            n->flags_0               = 0x45;
            n->kind_2                = 0x80;
            n->variant_3             = 6;
            *(CODE43_B8 *)&n->pos_38 = *(CODE43_B8 *)&wp->pos_38;
        }
    }
    else
    {
        i  = wp->variant_3 & 0xF;
        st = i;
        switch (i)
        {
            case 4:
            case 5:
            case 6:
                break;
            default:
                if (Scr_point_height(&wp->pos_38) - wp->pos_38.y < 0x1E)
                {
                    st = 0;
                }
                else
                {
                    st = 1;
                }
                break;
        }
    }
    wp->kind_2 = Effect_explosion_model_tbl[wp->sel_e];
    Model_work_init(wp, &st);
    wp->kind_2 = 0x80;
    wp->routine_8++;
    wp->timer_b = 0;
    if (wp->sound_flag_c != 0)
    {
        Sound_call2(0xA1, &wp->pos_38);
    }
}

// One temporary `t` serves three values (the player x, the y difference and the squared
// radius); that reuse gives retail's load order and registers for the distance terms and the
// squares. Loading the raw w before the (sint16) / 2 gives retail's lhu and radius register.
void Effect_explosion_move(CODE43_WORK *wp)
{
    uint32 add;
    uint32 dist;
    sint32 dx;
    sint32 dy;
    sint32 dz;
    sint32 r;
    sint32 t;

    Effect_explosion_size_tbl[wp->count_9](wp);
    add = Effect_explosion_damage_tbl[wp->sel_d];
    switch (wp->sel_e)
    {
        case 0:
            if (wp->variant_3 & 0x40)
            {
                Set_Atari(&wp->pos_38, (sint16)wp->pos_38.w / 2, 0, 0xA000, wp->byte_1,
                          effect_explosion_hit, add | 0x10000000, 0, 0x80);
            }
            else if (wp->variant_3 == 6)
            {
                if (wp->sel_f != 0)
                {
                    t    = CODE43_PLAYER_H(0x14);
                    dx   = t - wp->pos_38.x;
                    t    = CODE43_PLAYER_H(0x16) - wp->pos_38.y;
                    dy   = t;
                    dz   = CODE43_PLAYER_H(0x18) - wp->pos_38.z;
                    dist = dx * dx + dy * dy + dz * dz;
                    r    = (uint16)wp->pos_38.w;
                    r    = (sint16)r / 2;
                    t    = r * r;
                    if (t >= dist && CODE43_PLAYER_B(0x74) == 0)
                    {
                        CODE43_PLAYER_W(0x188) |= 0x10000000;
                        switch (wp->sel_f)
                        {
                            case 1:
                            default:
                                add = 0x20;
                                break;
                            case 2:
                                add = 0x30;
                                break;
                            case 3:
                                add = 0x40;
                                break;
                        }
                        CODE43_PLAYER_W(0x188) = (CODE43_PLAYER_W(0x188) & 0xFF000000) |
                                                 ((CODE43_PLAYER_W(0x188) & 0xFFFFFF) + add) |
                                                 0x01000000;
                    }
                }
                else
                {
                    Set_Atari(&wp->pos_38, (sint16)wp->pos_38.w / 2, 0, 0xC000, wp->byte_1,
                              effect_explosion_hit, 0x31000000, 0, 0x80);
                }
            }
            else
            {
                Set_Atari(&wp->pos_38, (sint16)wp->pos_38.w / 2, 0, 0xC000, wp->byte_1,
                          effect_explosion_hit, add | 0x10000000, 0, 0x80);
            }
            break;
        case 1:
            Set_Atari(&wp->pos_38, (sint16)wp->pos_38.w / 2, 0, 0x4000, wp->byte_1,
                      effect_explosion_hit, add | 0x10000000, 0, 0x80);
            break;
        case 2:
        default:
            break;
    }
}

void Effect_explosion_size(CODE43_WORK *wp)
{
    sint16 *v;
    sint32 c;
    sint32 w;
    sint32 lim;

    v = (sint16 *)&wp->word_44;
    switch (wp->variant_3 & 0xF)
    {
        case 0:
        case 3:
        default:
            v[0] += v[1];
            wp->pos_38.w += v[0];
            if (v[0] <= 0)
            {
                lim = Effect_explosion_pulse_tbl[wp->sel_d].limit;
                if (wp->pos_38.w < lim)
                {
                    wp->routine_8++;
                    wp->pos_38.w = 0;
                    return;
                }
                v[1] = 0;
                v[0] = Effect_explosion_pulse_tbl[wp->sel_d].speed;
                if (Effect_explosion_pulse_tbl[wp->sel_d].high < wp->pos_38.w)
                {
                    c = 0x80;
                }
                else
                {
                    c = ((wp->pos_38.w - lim) << 7) / wp->pos_38.w;
                }
            }
            else
            {
                c = 0x80;
            }
            if (c < 0)
            {
                c = 0;
            }
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            break;
        case 1:
            v[0] += v[1];
            w = wp->pos_38.w += v[0];
            if (w <= 0)
            {
                wp->routine_8++;
                wp->pos_38.w = 0;
                return;
            }
            lim = Effect_explosion_fade_tbl[wp->sel_d].limit;
            if (v[0] <= 0 && w <= lim)
            {
                c = 0x60 - ((lim - w) << 7) / lim;
            }
            else
            {
                c = 0x80;
            }
            if (c >= 0x100)
            {
                c = 0xFF;
            }
            if (c < 0)
            {
                c = 0;
            }
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            break;
        case 2:
            v[0] += v[1];
            wp->pos_38.w += v[0];
            if (v[0] <= 0)
            {
                wp->routine_8++;
                wp->pos_38.w = 0;
                return;
            }
            if (Effect_explosion_dim_tbl[wp->sel_d].limit < wp->pos_38.w)
            {
                wp->index_a += Effect_explosion_dim_tbl[wp->sel_d].step;
                if (wp->index_a <= 0x80)
                {
                    c = 0x80 - wp->index_a;
                }
                else
                {
                    c = 0;
                }
            }
            else
            {
                c = 0x80;
            }
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            break;
        case 4:
            v[0] += v[1];
            wp->pos_38.w += v[0];
            if (v[0] <= 0)
            {
                if (wp->pos_38.w < 100)
                {
                    wp->routine_8++;
                    wp->pos_38.w = 0;
                }
                v[1] = 0;
                v[0] = -20;
                if (wp->pos_38.w > 0x400)
                {
                    c = 0x80;
                }
                else
                {
                    c = wp->pos_38.w >> 3;
                }
            }
            else
            {
                c = 0x80;
            }
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            break;
        case 5:
            v[0] += v[1];
            wp->pos_38.w += v[0];
            if (v[0] < 0x82)
            {
                wp->index_a++;
            }
            if (wp->index_a >= 8)
            {
                wp->index_a = 8;
                wp->routine_8++;
            }
            c           = (8 - wp->index_a) * 16;
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            break;
        case 6:
            v[0] += v[1];
            wp->pos_38.w += v[0];
            if (wp->pos_38.w > 0x800)
            {
                wp->index_a += 10;
                if (wp->index_a <= 0x80)
                {
                    c = 0x80 - wp->index_a;
                }
                else
                {
                    c = 0;
                }
            }
            else
            {
                c = 0x80;
            }
            wp->word_40 = (c | 0x2000000 | (c << 8)) | (c << 16);
            if (c == 0)
            {
                wp->routine_8++;
                wp->pos_38.w = 0;
            }
            break;
    }
    CODE43_W(wp, 0x18) = 0x1000;
    CODE43_W(wp, 0x20) = 0x1000;
    CODE43_W(wp, 0x28) = 0x1000;
    CODE43_W(wp, 0x1C) = 0;
    CODE43_W(wp, 0x24) = 0;
    CODE43_W(wp, 0x2C) = 0;
    CODE43_W(wp, 0x30) = 0;
    CODE43_W(wp, 0x34) = 0;
    CODE43_H(wp, 0x18) = CODE43_H(wp, 0x20) = CODE43_H(wp, 0x28) = wp->pos_38.w;
    RotMatrixY(++wp->timer_b << 7, (uint8 *)wp + 0x18);
}

void Effect_explosion_size_nop_1(CODE43_WORK *wp)
{
}

void Effect_explosion_size_nop_2(CODE43_WORK *wp)
{
}

void Effect_explosion_end(CODE43_WORK *wp)
{
    Close_EFFECT_WORK(wp);
}

void Effect_ghost(CODE43_WORK *wp)
{
    Effect_ghost_tbl[wp->routine_8](wp);
}

void Effect_ghost_init(CODE43_WORK *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, 0);
    wp->word_40 = 0x2808080;
    wp->word_44 = wp->u14.parent->inner_70->value_10;
    wp->routine_8++;
    wp->timer_b = 0x10;
}

void Effect_ghost_grow(CODE43_WORK *wp)
{
    CODE43_VEC scale;

    if (--wp->timer_b == 0)
    {
        wp->routine_8++;
    }
    scale.vx = scale.vy = scale.vz = 0x1115;
    ScaleMatrix(&wp->color_18, &scale);
    wp->word_40 += 0xFFF7F7F8;
}

void Effect_ghost_end(CODE43_WORK *wp)
{
    wp->flags_0 = 0;
    Close_EFFECT_WORK(wp);
}

void Effect_ghost_nop_3(CODE43_WORK *wp)
{
}

void Effect_ghost_nop_4(CODE43_WORK *wp)
{
}

void Effect_buster_hit(CODE43_WORK *wp)
{
    Effect_buster_hit_tbl[wp->routine_8](wp);
}

void Effect_buster_hit_init(CODE43_WORK *wp)
{
    wp->u14.word    = 0x3D48002E;
    wp->color_18    = 0x2E808080;
    wp->flags_0    |= 0x22;
    wp->u_22        = Effect_buster_hit_u_tbl[0];
    wp->v_23        = Effect_buster_hit_v_tbl[0];
    wp->hit_size_24 = Effect_buster_hit_size_tbl[0];
    wp->value_26    = rand() & 0x3F;
    wp->timer_b     = Effect_buster_hit_time_tbl[0];
    wp->index_a     = 0;
    wp->count_9     = 0;
    wp->routine_8++;
    if (wp->sound_flag_c != 0)
    {
        Sound_call2(0x9B, wp->sound_1c);
    }
}

void Effect_buster_hit_move(CODE43_WORK *wp)
{
    uint8 i;
    uint32 unused[2];

    wp->count_9++;
    if (--wp->timer_b == 0)
    {
        i = ++wp->index_a;
        if (i >= 6)
        {
            Close_EFFECT_WORK(wp);
        }
        else
        {
            wp->timer_b     = Effect_buster_hit_time_tbl[i];
            wp->u_22        = Effect_buster_hit_u_tbl[i * 2];
            wp->v_23        = Effect_buster_hit_v_tbl[i * 2];
            wp->hit_size_24 = Effect_buster_hit_size_tbl[wp->count_9];
        }
    }
}

void Effect_smoke(CODE43_WORK *wp)
{
    Effect_smoke_tbl[wp->routine_8](wp);
}

void Effect_smoke_init(CODE43_WORK *wp)
{
    wp->u14.word = 0x3D48002E;
    wp->color_18 = 0x2E404040;
    wp->u_22     = 0x20;
    wp->v_23     = 0;
    wp->flags_0 |= 2;
    wp->reserved04[2] |= 0x20;
    switch (wp->variant_3)
    {
        case 0:
        default:
            wp->hit_size_24 = 0xD;
            wp->timer_b     = effect_smoke_time_small[0];
            wp->variant_3   = 0;
            break;
        case 1:
            wp->hit_size_24 = 0x20;
            wp->timer_b     = effect_smoke_time_mid[0];
            wp->variant_3   = 1;
            break;
        case 2:
            wp->hit_size_24 = 0x40;
            wp->timer_b     = effect_smoke_time_large[0];
            wp->variant_3   = 2;
            break;
        case 3:
            wp->hit_size_24 = 0x80;
            wp->timer_b     = effect_smoke_time_small[0];
            wp->variant_3   = 0;
            break;
    }
    wp->index_a = 0;
    wp->routine_8++;
}

void Effect_smoke_move1(CODE43_WORK *wp)
{
    uint8 t;

    switch (wp->variant_3)
    {
        case 0:
            wp->y_1e--;
            wp->hit_size_24++;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 1:
            wp->hit_size_24--;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 2:
        default:
            wp->y_1e        -= 5;
            wp->hit_size_24 += 6;
            wp->color_18 += 0x40404;
            break;
    }
    if (--wp->timer_b == 0)
    {
        t = Effect_smoke_time_1[wp->variant_3 * 4];
        wp->routine_8++;
        wp->u_22    = 0x40;
        wp->timer_b = t;
    }
}

void Effect_smoke_move2(CODE43_WORK *wp)
{
    uint8 t;

    switch (wp->variant_3)
    {
        case 0:
            wp->y_1e--;
            wp->hit_size_24++;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 1:
            wp->hit_size_24--;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 2:
        default:
            wp->y_1e        -= 5;
            wp->hit_size_24 -= 2;
            wp->color_18 += 0xFFFBFBFC;
            break;
    }
    if (--wp->timer_b == 0)
    {
        t = Effect_smoke_time_2[wp->variant_3 * 4];
        wp->routine_8++;
        wp->u_22    = 0x60;
        wp->timer_b = t;
    }
}

void Effect_smoke_move3(CODE43_WORK *wp)
{
    uint8 t;

    switch (wp->variant_3)
    {
        case 0:
            wp->y_1e -= 2;
            wp->hit_size_24++;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 1:
            wp->hit_size_24--;
            wp->color_18 += 0xFFFBFBFC;
            break;
        case 2:
        default:
            wp->y_1e        -= 5;
            wp->hit_size_24 -= 2;
            wp->color_18 += 0xFFFBFBFC;
            break;
    }
    if (--wp->timer_b == 0)
    {
        t = Effect_smoke_time_3[wp->variant_3 * 4];
        wp->routine_8++;
        wp->u_22    = 0x80;
        wp->timer_b = t;
    }
}

void Effect_smoke_end(CODE43_WORK *wp)
{
    if (--wp->timer_b == 0)
    {
        wp->flags_0 = 0;
        Close_EFFECT_WORK(wp);
    }
}

void Effect_arm_hit(CODE43_WORK *wp)
{
    Effect_arm_hit_tbl[wp->routine_8](wp);
}

void Effect_arm_hit_init(CODE43_WORK *wp)
{
    wp->u14.word = 0x3D48002E;
    wp->color_18 = 0x2E208080;
    wp->flags_0 |= 0x22;
    wp->u_22     = Effect_arm_hit_u_tbl[0];
    wp->v_23     = Effect_arm_hit_v_tbl[0];
    if (wp->variant_3 == 0)
    {
        wp->sound_flag_c = 0xC;
    }
    wp->hit_size_24 = (Effect_arm_hit_size_tbl[0] * wp->sound_flag_c) >> 4;
    wp->value_26    = rand() & 0x3F;
    wp->timer_b     = Effect_arm_hit_time_tbl[0];
    wp->index_a     = 0;
    wp->count_9     = 0;
    wp->routine_8++;
}

void Effect_arm_hit_move(CODE43_WORK *wp)
{
    uint8 i;
    uint32 unused[2];

    wp->count_9++;
    if (--wp->timer_b == 0)
    {
        i = ++wp->index_a;
        if (i >= 6)
        {
            Close_EFFECT_WORK(wp);
        }
        else
        {
            wp->timer_b     = Effect_arm_hit_time_tbl[i];
            wp->u_22        = Effect_arm_hit_u_tbl[i * 2];
            wp->v_23        = Effect_arm_hit_v_tbl[i * 2];
            wp->hit_size_24 = (Effect_arm_hit_size_tbl[wp->count_9] * wp->sound_flag_c) >> 4;
        }
    }
}

void Effect_shot_hit(CODE43_WORK *wp)
{
    Effect_shot_hit_tbl[wp->routine_8](wp);
}

void Effect_shot_hit_init(CODE43_WORK *wp)
{
    uint32 i;

    wp->flags_0 |= 0x22;
    i = wp->variant_3;
    if (i >= 0x10)
    {
        wp->hit_size_24 = 0x40;
        i               = wp->variant_3 -= 0x10;
    }
    else
    {
        wp->hit_size_24 = Effect_shot_hit_param_tbl[i].value_24;
    }
    wp->u14.word  = Effect_shot_hit_param_tbl[i].word_14;
    wp->color_18  = Effect_shot_hit_param_tbl[i].word_18;
    wp->u_22      = Effect_shot_hit_param_tbl[i].value_22;
    wp->v_23      = Effect_shot_hit_param_tbl[i].value_23;
    wp->index_a   = 0;
    wp->routine_8 = Effect_shot_hit_param_tbl[i].routine_8;
}

// Closes when word_40 (the direction) is 0xFFFF; otherwise steps back one velocity step
// (once the size is 0x40 or more) and halves the size.
void Effect_shot_hit_step_back(CODE43_WORK *wp)
{
    if (wp->word_40 == 0xFFFF)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    wp->u_22 = 0xA0;
    wp->v_23 = 0x40;
    wp->routine_8++;
    if (wp->hit_size_24 >= 0x40)
    {
        CODE43_HALF_1C(wp) -= wp->vx_30 / 256;
        wp->y_1e -= wp->vy_32 / 256;
        wp->z_20 -= wp->vz_34 / 256;
    }
    wp->hit_size_24 >>= 1;
}

// Launches the spark along the word_40 direction with a small random rise and gravity 5.
void Effect_shot_hit_launch(CODE43_WORK *wp)
{
    wp->value_26 = rand() & 0x3F;
    wp->index_a  = 0x10;
    wp->routine_8++;
    wp->vx_30    = (uint32)-rsin(wp->word_40) >> 9;
    wp->vy_32    = (rand() & 3) - 0x14;
    wp->vz_34    = (uint32)-rcos(wp->word_40) >> 9;
    wp->acc_z_2c = 0;
    wp->acc_x_28 = 0;
    wp->acc_y_2a = 5;
}

// Flies and fades for 16 frames, or ends early when Scr_line_calc reports a hit.
void Effect_shot_hit_fly(CODE43_WORK *wp)
{
    uint16 dx;
    uint16 dy;
    uint16 dz;

    if (Scr_line_calc(wp->sound_1c, wp->sound_1c, 0, wp->byte_1) == 0)
    {
        wp->u14.word = 0x3D48002E;
        wp->color_18 = 0x2E000000 | (wp->index_a << 3) | (wp->index_a << 11) | (wp->index_a << 19);
        if (wp->index_a-- != 0)
        {
            dx        = wp->vx_30 + wp->acc_x_28;
            dy        = wp->vy_32 + wp->acc_y_2a;
            wp->vx_30 = dx;
            CODE43_HALF_1C(wp) += dx;
            dz = wp->vz_34 + wp->acc_z_2c;
            wp->y_1e += dy;
            wp->vy_32 = dy;
            wp->vz_34 = dz;
            wp->z_20     += dz;
            wp->value_26 += 8;
            return;
        }
    }
    wp->routine_8++;
}

void Effect_shot_hit_end(CODE43_WORK *wp)
{
    Close_EFFECT_WORK(wp);
}

// Flash frames (routines 5-7) from Effect_shot_hit_flash_tbl; the first plays sound 0x121,
// the last ends.
void Effect_shot_hit_flash_start(CODE43_WORK *wp)
{
    wp->u_22 = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].a;
    wp->v_23 = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].b;
    wp->routine_8++;
    Sound_call2(0x121, wp->sound_1c);
}

void Effect_shot_hit_flash_next(CODE43_WORK *wp)
{
    wp->u_22 = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].a;
    wp->v_23 = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].b;
    wp->routine_8++;
}

void Effect_shot_hit_flash_last(CODE43_WORK *wp)
{
    wp->u_22      = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].a;
    wp->v_23      = Effect_shot_hit_flash_tbl[wp->routine_8 - 5].b;
    wp->routine_8 = 4;
}

void Effect_debris(CODE43_WORK *wp)
{
    Effect_debris_tbl[wp->routine_8](wp);
}
