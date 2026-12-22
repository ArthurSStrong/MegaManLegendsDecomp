#include "common.h"
#include "st17.h"

// The boss (5A4 slot): runs its variant (st17_boss_variant_tbl) with its record at +0x3C0.
void st17_boss_move(STAGE_OBJ *wp)
{
    st17_boss_variant_tbl[wp->variant_3](wp, wp->ext_3C0);
}

void st17_boss_scene(STAGE_OBJ *wp)
{
    sint8 step;
    uint8 anim;
    sint16 z;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 0x42;
        Model_work_init2(wp, 0);
        wp->scale.words[0]   = 0x0C000C00;
        wp->scale.words[1]   = 0xC00;
        wp->scale.v.pad      = 0x4210;
        wp->box_78           = 0;
        wp->anim_AC          = 0;
        wp->anim_prev_AD     = 0xFF;
        wp->vel_z_48.half[0] = 0;
        wp->routine_1        = 0;
        wp->routine_0++;
    }
    step = wp->u_C.b.byte_C;
    if (step < 5)
    {
        if (wp->position.z > step * 0x540 + 0x1E00)
        {
            wp->vel_z_48.half[0] = -((5 - step) * 4);
        }
        else if (wp->vel_z_48.half[0] < 0)
        {
            wp->vel_z_48.half[0] += 8;
            if (wp->vel_z_48.half[0] > 0)
            {
                wp->vel_z_48.half[0] = 0;
            }
        }
    }
    z                      = wp->position.z + wp->vel_z_48.half[0];
    wp->position.z         = z;
    wp->position_fixed.v.z = z << 16;
    anim                   = wp->anim_AC;
    if (anim != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, anim, 0);
        return;
    }
    EM_Char_Move(wp);
}

// Variant 1, the fight: runs its routine (st17_boss_tbl), then its animation.
void st17_boss_main(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    uint8 anim;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    ext->random_16          = rand();
    st17_boss_color_set(wp, ext, 0xC, 0x4210);
    st17_boss_tbl[wp->routine_0](wp, ext);
    anim = wp->anim_AC;
    if (anim != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, anim, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    ext->frame_142++;
}

// Routine 0: twelve parts' life from its parameters, their positions, and its two models.
void st17_boss_init(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    ST17_BOSS_DATA *data;
    sint16 i;
    sint16 life;
    STCOM_SVECTOR *pos;

    wp->flags_0 |= 0x42;
    Model_work_init2(wp, 0);
    wp->scale.words[0] = 0x0C000C00;
    wp->scale.words[1] = 0xC00;
    data               = Work_5A4_param_tbl[wp->kind_2];
    for (i = 0; i < 12; i++)
    {
        switch (i)
        {
            case 9:
                ext->life_A0[i] = data->life_8 * 16;
                break;
            case 0:
            case 10:
                ext->life_A0[i] = data->life_A * 16;
                break;
            case 1:
            case 11:
                ext->life_A0[i] = data->life_B * 16;
                break;
            case 2:
                ext->life_A0[i] = data->life_C * 16;
                break;
            default:
                ext->life_A0[i] = data->life_D * 16;
                break;
        }
        ext->life_max_B8[i]    = ext->life_A0[i];
        ext->hit_D0[i].value_4 = 0;
        ext->hit_D0[i].hit_0   = 0;
        ext->timer_130[i]      = 0xFF;
    }
    life = ext->life_max_B8[9] + ext->life_max_B8[0] + ext->life_max_B8[1] + ext->life_max_B8[2];
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    wp->life_6E      = life;
    st17_boss_color_set(wp, ext, 0xC, 0x4210);
    for (i = 0; i < 16; i++)
    {
        pos    = &ext->pos_20[i];
        pos->x = st17_boss_part_pos_tbl[i].x + wp->position.x;
        pos->y = st17_boss_part_pos_tbl[i].y + wp->position.y;
        pos->z = st17_boss_part_pos_tbl[i].z + wp->position.z;
    }
    ext->shot_type_1E = data->value_9;
    ext->model_C      = st17_w5a4_03_open(wp, 0, &ext->pos_20[0]);
    ext->model_10     = st17_smoke_open_variant(wp, 1, &ext->pos_20[3]);
    ext->flags_14     = 2;
    ext->timer_18     = 0;
    ext->timer_1A     = 0;
    ext->homing_4     = NULL;
    ext->homing_8     = NULL;
    ext->phase_1F     = 0;
    ext->count_13C    = 0;
    ext->count_13D    = 0;
    ext->count_13E    = 0;
    ext->part_no_13F  = 0;
    ext->flags_141    = 0;
    ext->flags_140    = 0;
    ext->frame_142    = 0;
    ext->count_144    = 0;
    Search_Player_Init(ext->track_148, 0, 0);
    wp->anim_prev_AD      = 0xFF;
    wp->u_C.b.byte_C      = 0;
    wp->vel_z_48.half[0]  = 0;
    wp->vel_xy_44.half[1] = 0;
    wp->vel_xy_44.half[0] = 0;
    wp->acc_z_50          = 0;
    wp->acc_xy_4C.half[1] = 0;
    wp->acc_xy_4C.half[0] = 0;
    wp->box_78            = 0;
    wp->anim_AC           = 0;
    wp->routine_0         = 1;
    wp->routine_1         = 0;
    wp->routine_2         = 0;
    wp->routine_3         = 0;
}

// Routine 1: runs the current action (st17_boss_action_tbl) and, when one ends, picks the next
// by which parts are broken; after action 10 goes to routine 2.
void st17_boss_fight(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    uint8 next;

    if (ext->flags_14 & 2)
    {
        st17_boss_damage(wp, ext);
    }
    st17_boss_parts_update(wp, ext);
    st17_boss_action_tbl[wp->routine_1](wp, ext);
    if (ext->flags_14 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
                wp->routine_1 = 9;
                break;
            case 3:
            case 5:
                next = 7;
                if (ext->flags_14 & 0x40)
                {
                    next = 2;
                }
                wp->routine_1 = next;
                break;
            case 1:
            case 6:
                next = 8;
                if (ext->flags_14 & 0x40)
                {
                    next = 4;
                }
                wp->routine_1 = next;
                break;
            case 2:
            case 4:
                next = 9;
                if (ext->flags_14 & 0x40)
                {
                    next = 0xA;
                }
                wp->routine_1 = next;
                break;
            case 7:
                if (ext->flags_14 & 0x40)
                {
                    wp->routine_1 = 2;
                }
                else if (ext->flags_14 & 0x10)
                {
                    wp->routine_1 = 1;
                }
                else if (ext->flags_14 & 0x20)
                {
                    wp->routine_1 = 2;
                }
                break;
            case 8:
                if (ext->flags_14 & 0x40)
                {
                    wp->routine_1 = 4;
                }
                else if (ext->flags_14 & 8)
                {
                    wp->routine_1 = 3;
                }
                else if (ext->flags_14 & 0x20)
                {
                    wp->routine_1 = 4;
                }
                break;
            case 9:
                if (ext->flags_14 & 0x40)
                {
                    wp->routine_1 = 0xA;
                }
                else if (ext->flags_14 & 8)
                {
                    wp->routine_1 = 5;
                }
                else if (ext->flags_14 & 0x10)
                {
                    wp->routine_1 = 6;
                }
                break;
            case 10:
                wp->routine_0 = 2;
                wp->routine_1 = 0;
                break;
        }
        wp->routine_2 = 0;
        ext->flags_14 &= 0xFFC6;
    }
    if (ext->flags_14 & 2)
    {
        st17_boss_atari_set(wp, ext);
    }
    st17_boss_msg_update(wp, ext);
    ext->phase_1F = (ext->phase_1F + 2) & 0x1F;
}

// Routine 2: drifts away over 0x1FC frames.
void st17_boss_leave(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    switch (wp->routine_1)
    {
        case 0:
            ext->timer_18         = 0;
            wp->acc_xy_4C.half[0] = 0;
            wp->acc_xy_4C.half[1] = 0;
            wp->acc_z_50          = 0;
            wp->routine_1++;
            // fall through
        case 1:
            if (ext->timer_18 < 0x1FC)
            {
                switch (ext->timer_18)
                {
                    case 0:
                        wp->acc_xy_4C.half[0] = -1;
                        wp->acc_xy_4C.half[1] = -1;
                        break;
                    case 0x10:
                        wp->acc_xy_4C.half[0] = 0;
                        wp->acc_xy_4C.half[1] = 0;
                        wp->u_C.b.byte_C      = 1;
                        break;
                    case 0x30:
                        wp->acc_xy_4C.half[1] = 1;
                        break;
                    case 0x40:
                        wp->acc_xy_4C.half[1] = 0;
                        break;
                    case 0x88:
                        wp->acc_z_50 = -1;
                        break;
                }
                ext->timer_18++;
            }
            else
            {
                ext->timer_18         = 0;
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
                wp->routine_1++;
            }
            break;
    }
    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    if (ext->flags_14 & 4)
    {
        wp->position.x = -0x1000;
        wp->position.y = -0x400;
        wp->position.z = 0x400;
        ext->flags_14 &= ~4;
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// Action 0: flies in over the room and settles at the centre spot.
void st17_boss_enter(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    switch (wp->routine_2)
    {
        case 0:
            ext->timer_18         = 0;
            wp->acc_xy_4C.half[0] = 0;
            wp->acc_xy_4C.half[1] = 0;
            wp->acc_z_50          = 0;
            wp->routine_2++;
            break;
        case 1:
            if (ext->timer_18 < 0xD0)
            {
                switch (ext->timer_18)
                {
                    case 0:
                        wp->acc_z_50 = -1;
                        break;
                    case 0x10:
                        wp->acc_z_50 = 0;
                        break;
                    case 0xC0:
                        wp->acc_z_50 = 1;
                        break;
                }
                ext->timer_18++;
            }
            else
            {
                ext->timer_18 = 0;
                ext->flags_14 |= 4;
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
            }
            break;
        case 2:
            if (ext->timer_18 < 0x1F0)
            {
                switch (ext->timer_18)
                {
                    case 0:
                        wp->acc_z_50 = 1;
                        break;
                    case 0x10:
                        wp->acc_z_50 = 0;
                        break;
                    case 0x100:
                        wp->acc_xy_4C.half[1] = 1;
                        break;
                    case 0x110:
                        wp->acc_xy_4C.half[1] = 0;
                        break;
                    case 0x1E0:
                        wp->acc_xy_4C.half[1] = -1;
                        wp->acc_z_50          = -1;
                        break;
                }
                ext->timer_18++;
            }
            else
            {
                ext->timer_18 = 0;
                ext->flags_14 |= 5;
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
                ext->flags_140 |= 1;
            }
            break;
    }
    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    if (ext->flags_14 & 4)
    {
        if (wp->routine_2 == 1)
        {
            wp->position.y = -0x1A00;
            wp->position.x = 0;
            wp->position.z = -0x600;
            wp->routine_2++;
        }
        else
        {
            wp->position.y = -0xC00;
            wp->position.x = 0;
            wp->position.z = 0x1800;
        }
        ext->flags_14 &= ~4;
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// Actions 1 and 3: crosses from one side spot to the other (1 to +X, 3 to -X).
void st17_boss_cross(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint16 step;
    sint16 x;

    if (wp->routine_2 == 0)
    {
        ext->timer_18         = 0;
        wp->acc_xy_4C.half[0] = 0;
        wp->acc_xy_4C.half[1] = 0;
        wp->acc_z_50          = 0;
        wp->routine_2++;
    }
    if (ext->timer_18 < 0x2F8)
    {
        switch (ext->timer_18)
        {
            case 0:
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = -1;
                break;
            case 0x74:
                step = -1;
                if (wp->routine_1 == 1)
                {
                    step = 1;
                }
                wp->acc_xy_4C.half[0] = step;
                break;
            case 0x16C:
                wp->acc_xy_4C.half[1] = 1;
                break;
            case 0x17C:
                ext->flags_14 |= 4;
                break;
            case 0x10:
            case 0x18C:
                wp->acc_xy_4C.half[1] = 0;
                break;
            case 0x274:
                step = 1;
                if (wp->routine_1 == 1)
                {
                    step = -1;
                }
                wp->acc_xy_4C.half[0] = step;
                break;
            case 0x84:
            case 0x284:
                wp->acc_xy_4C.half[0] = 0;
                break;
            case 0x2E8:
                wp->acc_xy_4C.half[1] = -1;
                break;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 5;
        wp->acc_xy_4C.half[0] = 0;
        wp->acc_xy_4C.half[1] = 0;
    }
    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    if (ext->flags_14 & 4)
    {
        if (wp->routine_2 == 1)
        {
            wp->position.x = 0;
            wp->position.y = -0x1A00;
            wp->routine_2++;
        }
        else
        {
            x = -0x1000;
            if (wp->routine_1 == 1)
            {
                x = 0x1000;
            }
            wp->position.x = x;
            wp->position.y = -0x340;
        }
        ext->flags_14 &= ~4;
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// Actions 2, 4, 5 and 6: moves between a side spot and the centre spot (2 and 4 to the
// centre, 5 to the -X side, 6 to the +X side).
void st17_boss_shift(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    if (wp->routine_2 == 0)
    {
        ext->timer_18         = 0;
        wp->acc_xy_4C.half[0] = 0;
        wp->acc_xy_4C.half[1] = 0;
        wp->acc_z_50          = 0;
        wp->routine_2++;
    }
    if (wp->routine_1 == 2 || wp->routine_1 == 4)
    {
        st17_boss_shift_in(wp, ext);
    }
    else
    {
        st17_boss_shift_out(wp, ext);
    }
    wp->vel_xy_44.half[0] += wp->acc_xy_4C.half[0];
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    wp->position.x += wp->vel_xy_44.half[0];
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    if (ext->flags_14 & 4)
    {
        switch (wp->routine_1)
        {
            case 5:
                wp->position.x = -0x1000;
                wp->position.y = -0x340;
                wp->position.z = 0x600;
                break;
            case 6:
                wp->position.x = 0x1000;
                wp->position.y = -0x340;
                wp->position.z = 0x600;
                break;
            case 4:
            case 2:
                wp->position.y = -0xC00;
                wp->position.x = 0;
                wp->position.z = 0x1800;
                break;
        }
        ext->flags_14 &= ~4;
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// Actions 7 and 8, at a side spot: bobs and fires two rounds of three shots from the gun parts
// on that side, then picks the next spot; ends at once when its main parts are broken.
void st17_boss_side_fire(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint32 shot;
    sint32 shift;
    sint16 y;

    shot  = -1;
    shift = 6; // a variable shift keeps retail's lh/sra; a constant one is done in 16 bits
    if (wp->routine_2 == 0)
    {
        ext->count_144 = 0;
        if (wp->routine_1 == 7)
        {
            ext->count_13C++;
        }
        else
        {
            ext->count_13D++;
        }
        ext->y_1C     = wp->position.y;
        ext->timer_18 = 0;
        if (ext->flags_14 & 0x40)
        {
            ext->flags_14 |= 1;
            return;
        }
        wp->routine_2++;
    }
    if (ext->timer_18 < 0xC0)
    {
        switch (ext->timer_18)
        {
            case 0x14:
            case 0x74:
                shot = 0;
                break;
            case 0x28:
            case 0x88:
                shot = 1;
                break;
            case 0x3C:
            case 0x9C:
                shot = 2;
                break;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        st17_boss_spot_next(wp, ext);
    }
    if (shot != -1)
    {
        st17_boss_side_shot(wp, ext, shot);
    }
    if (ext->timer_18 == 0xC0 && !(ext->flags_140 & 4) && ext->count_144 != 0)
    {
        ext->flags_140 |= 4;
    }
    if ((ext->flags_14 & 0x40) && !(ext->timer_18 & 0x3F))
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 1;
    }
    y                      = ext->y_1C + (Sin_tbl[ext->timer_18 & 0x3F] >> shift);
    wp->position.y         = y;
    wp->position_fixed.v.y = y << 16;
}

// Action 9, at the centre spot: bobs and fires eight shots at the player, then picks the next
// spot.
void st17_boss_center_fire(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint32 shot;
    sint32 shift;
    sint16 y;

    shot  = -1;
    shift = 6; // a variable shift keeps retail's lh/sra; a constant one is done in 16 bits
    if (wp->routine_2 == 0)
    {
        ext->y_1C     = wp->position.y;
        ext->timer_18 = 0;
        ext->count_13E++;
        if (ext->flags_14 & 0x40)
        {
            ext->flags_14 |= 1;
            return;
        }
        wp->routine_2++;
    }
    if (ext->timer_18 < 0x100)
    {
        if (ext->timer_18 < 0xC0 && ext->timer_18 % 24 == 0)
        {
            shot = ext->timer_18 / 24;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        st17_boss_spot_next(wp, ext);
    }
    if (shot != -1)
    {
        st17_boss_center_shot(wp, ext, shot);
    }
    if ((ext->flags_14 & 0x40) && !(ext->timer_18 & 0x3F))
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 1;
    }
    y                      = ext->y_1C + (Sin_tbl[ext->timer_18 & 0x3F] >> shift);
    wp->position.y         = y;
    wp->position_fixed.v.y = y << 16;
}

// Action 10, once its three main parts are broken: comes forward, then charges two homing shots
// (st17_boss_homing_open) and releases them, again and again until the core is destroyed.
void st17_boss_homing(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint16 y;
    sint32 shift;

    shift = 6; // a variable shift keeps retail's lh/sra; a constant one is done in 16 bits
    switch (wp->routine_2)
    {
        case 0:
            ext->timer_18         = 0;
            ext->timer_1A         = 0;
            wp->acc_xy_4C.half[1] = 0;
            wp->acc_z_50          = 0;
            wp->routine_2++;
            // fall through
        case 1:
            st17_boss_homing_approach(wp, ext);
            break;
        case 2:
            ext->flags_140 |= 0x40;
            st17_boss_homing_open(wp, ext);
            wp->routine_2++;
            break;
        case 3:
            if ((ext->homing_4 != NULL && ext->homing_4->value_C != 0) ||
                (ext->homing_8 != NULL && ext->homing_8->value_C != 0))
            {
                ext->timer_18 = 0;
                wp->routine_2++;
            }
            break;
        case 4:
            if (ext->timer_18 < 0x5A)
            {
                if (ext->timer_18 == 0)
                {
                    if (ext->homing_4 != NULL)
                    {
                        ext->homing_4->value_C |= 0x80;
                        ext->homing_4 = NULL;
                    }
                    if (ext->homing_8 != NULL)
                    {
                        ext->homing_8->value_C |= 0x80;
                        ext->homing_8 = NULL;
                    }
                }
                ext->timer_18++;
            }
            else
            {
                wp->routine_2 = 2;
            }
            break;
    }
    if (wp->routine_2 >= 2)
    {
        y                      = ext->y_1C + (Sin_tbl[ext->timer_1A & 0x3F] >> shift);
        wp->position.y         = y;
        wp->position_fixed.v.y = y << 16;
        if (ext->homing_4 != NULL)
        {
            ext->homing_4->position.y = wp->position.y + st17_boss_homing_offset.y;
        }
        if (ext->homing_8 != NULL)
        {
            ext->homing_8->position.y = wp->position.y + st17_boss_homing_offset.y;
        }
        ext->timer_1A++;
        if ((ext->flags_14 & 0x100) && !(ext->timer_1A & 0x3F))
        {
            if (ext->homing_4 != NULL)
            {
                Close_SHL_WORK(ext->homing_4);
            }
            if (ext->homing_8 != NULL)
            {
                Close_SHL_WORK(ext->homing_8);
            }
            ext->flags_14 |= 1;
        }
    }
}

// Takes hits off each part's life (the core only in the last action); a broken part shows on
// the models, and with the three main parts broken the last action starts.
void st17_boss_damage(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    STCOM_SVECTOR *pos;
    sint16 i;
    sint32 damage;
    sint32 damage_0;
    sint32 damage_1;
    sint32 damage_9;
    uint32 hit;
    sint32 sound;
    STCOM_SVECTOR *at;

    pos      = ext->pos_20;
    i        = 0;
    damage_9 = 0;
    damage_0 = 0;
    damage_1 = 0;
    while (i < 12)
    {
        hit    = ext->hit_D0[i].hit_0;
        damage = hit & 0xFFFFFF;
        if (damage != 0)
        {
            pos = &ext->pos_20[i];
            if (ext->timer_130[i] == 0xFF && (hit & 0x18000000))
            {
                switch (i)
                {
                    case 9:
                        damage_9 = damage;
                        break;
                    case 0:
                    case 10:
                        damage_0 = damage;
                        break;
                    case 1:
                    case 11:
                        damage_1 = damage;
                        break;
                    default:
                        ext->life_A0[i] -= damage;
                        if (ext->life_A0[i] <= 0)
                        {
                            ext->life_A0[i]   = 0;
                            ext->timer_130[i] = 0;
                            switch (i)
                            {
                                case 2:
                                    ext->model_C->u_C.b.byte_C |= 1;
                                    break;
                                case 3:
                                    ext->model_10->u_C.b.byte_C |= 1;
                                    break;
                                case 4:
                                    ext->model_10->u_C.b.byte_C |= 2;
                                    break;
                                case 5:
                                    ext->model_10->u_C.b.byte_C |= 4;
                                    break;
                                case 6:
                                    ext->model_10->u_C.b.byte_D |= 1;
                                    break;
                                case 7:
                                    ext->model_10->u_C.b.byte_D |= 2;
                                    break;
                                case 8:
                                    ext->model_10->u_C.b.byte_D |= 4;
                                    break;
                            }
                        }
                        Sound_call2(0xA0, pos);
                        st17_boss_color_set(wp, ext, i, 0x7FFF);
                        break;
                }
            }
            else
            {
                Sound_call2(0x9B, pos);
            }
        }
        i++;
    }
    if (damage_0 != 0)
    {
        ext->life_A0[0] -= damage_0;
        if (ext->life_A0[0] <= 0)
        {
            ext->life_A0[0]    = 0;
            ext->timer_130[10] = 0;
            ext->timer_130[0]  = 0;
            ext->model_C->u_C.b.byte_C |= 2;
        }
        ext->life_A0[10] = ext->life_A0[0];
        Sound_call2(0xA0, &ext->pos_20[10]);
        st17_boss_color_set(wp, ext, 0, 0x7FFF);
    }
    if (damage_1 != 0)
    {
        ext->life_A0[1] -= damage_1;
        if (ext->life_A0[1] <= 0)
        {
            ext->life_A0[1]    = 0;
            ext->timer_130[11] = 0;
            ext->timer_130[1]  = 0;
            ext->model_C->u_C.b.byte_C |= 4;
        }
        ext->life_A0[11] = ext->life_A0[1];
        Sound_call2(0xA0, &ext->pos_20[11]);
        st17_boss_color_set(wp, ext, 1, 0x7FFF);
    }
    if (damage_9 != 0)
    {
        sound = 0x9B;
        if (ext->flags_14 & 0x80)
        {
            ext->life_A0[9] -= damage_9;
            if (ext->life_A0[9] <= 0)
            {
                ext->life_A0[9]   = 0;
                ext->timer_130[9] = 0;
                ext->flags_141 |= 0x70;
                ext->flags_14 |= 0x100;
            }
            st17_boss_color_set(wp, ext, 9, 0x7FFF);
            sound = 0xA0;
            at    = &ext->pos_20[9];
        }
        else
        {
            at = pos;
        }
        Sound_call2(sound, at);
    }
    wp->life_prev_B2 = wp->life_6E;
    wp->life_6E      = ext->life_A0[9] + ext->life_A0[0] + ext->life_A0[1] + ext->life_A0[2];
    if ((ext->flags_141 & 1) && !(ext->flags_141 & 2) && wp->life_prev_B2 != wp->life_6E)
    {
        ext->flags_140 |= 2;
        ext->flags_141 |= 4;
    }
    if (!(ext->flags_14 & 0x40) && (*(uint32 *)ext->timer_130 & 0xFFFFFF) == 0x10101)
    {
        ext->flags_141 |= 0xF;
        ext->flags_14 |= 0x40;
    }
}

// Explodes newly broken parts, and regrows the gun parts (3 to 8) after a while.
void st17_boss_parts_update(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    ST17_MARK *ep;
    sint16 i;
    sint16 count;

    count = 0;
    for (i = 0; i < 10; i++)
    {
        if (ext->timer_130[i] == 0)
        {
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0 = 1;
                ep->value_4 = 0;
                switch (i)
                {
                    case 2:
                        ep->kind_2    = 0x14;
                        ep->variant_3 = 1;
                        ep->frame_E   = 0;
                        ep->target_44 = &ext->pos_20[2];
                        break;
                    case 0:
                        ep->kind_2    = 0x14;
                        ep->variant_3 = 2;
                        ep->frame_E   = 0;
                        ep->target_44 = &ext->pos_20[0];
                        break;
                    case 1:
                        ep->kind_2    = 0x14;
                        ep->variant_3 = 3;
                        ep->frame_E   = 0;
                        ep->target_44 = &ext->pos_20[1];
                        break;
                    case 9:
                        ep->kind_2    = 0x14;
                        ep->variant_3 = 4;
                        ep->frame_E   = 0;
                        ep->target_44 = &ext->pos_20[9];
                        break;
                    default:
                        ep->flags_0                      = 5;
                        ep->kind_2                       = 0x80;
                        ep->variant_3                    = 0x41;
                        ep->pos_38                       = ext->pos_20[i];
                        ep->value_D                      = 1;
                        ST17_HITBOX_TBL(wp)[i + 1].off_3 = -1;
                        Sound_call2(0xA1, &ext->pos_20[i]);
                        break;
                }
            }
            ext->timer_130[i] = 1;
        }
        else if (ext->timer_130[i] == 1 && (i == 2 || i == 0 || i == 1))
        {
            count++;
        }
    }
    if (count == 3 && !(ext->flags_141 & 0x10))
    {
        ext->flags_140 |= 0x10;
    }
    else if (count == 1 && !(ext->flags_141 & 8))
    {
        ext->flags_140 |= 8;
    }
    if (ext->frame_142 & 1)
    {
        i = 3;
        while (i < 9)
        {
            if (ext->timer_130[i] != 0xFF)
            {
                ext->timer_130[i]++;
                if (ext->timer_130[i] == 0xFF)
                {
                    ST17_HITBOX_TBL(wp)[i + 1].off_3 = 0;
                    ext->life_A0[i]                  = ext->life_max_B8[i];
                    switch (i)
                    {
                        case 3:
                            ext->model_10->u_C.b.byte_C &= ~1;
                            break;
                        case 4:
                            ext->model_10->u_C.b.byte_C &= ~2;
                            break;
                        case 5:
                            ext->model_10->u_C.b.byte_C &= ~4;
                            break;
                        case 6:
                            ext->model_10->u_C.b.byte_D &= ~1;
                            break;
                        case 7:
                            ext->model_10->u_C.b.byte_D &= ~2;
                            break;
                        case 8:
                            ext->model_10->u_C.b.byte_D &= ~4;
                            break;
                    }
                }
            }
            i++;
        }
    }
}

// Moves its parts with the body (st17_boss_part_pos_tbl) and registers their hit boxes.
void st17_boss_atari_set(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint16 i;
    STCOM_SVECTOR *pos;

    for (i = 0; i < 16; i++)
    {
        pos    = &ext->pos_20[i];
        pos->x = st17_boss_part_pos_tbl[i].x + wp->position.x;
        pos->y = st17_boss_part_pos_tbl[i].y + wp->position.y;
        pos->z = st17_boss_part_pos_tbl[i].z + wp->position.z;
        if (i < 12)
        {
            ext->hit_D0[i].hit_0 = 0;
        }
    }
    for (i = 0; i < 12; i++)
    {
        Set_Atari(&ext->pos_20[i], st17_boss_part_pos_tbl[i].pad, 0, 0x8000, wp->work_id_1,
                  &ext->hit_D0[i], 0x04880000, 0, 0x80);
    }
    Solid_set(wp, 1, -1, 0);
}

// Shows each hint message (st17_boss_msg_tbl) once, when its event bit is first set.
void st17_boss_msg_update(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    switch (wp->routine_3)
    {
        case 0:
            if (ext->flags_141 == 0x7F)
            {
                wp->routine_3 = 3;
                break;
            }
            for (ext->part_no_13F = 0; ext->part_no_13F < 7; ext->part_no_13F++)
            {
                if (((ext->flags_140 >> ext->part_no_13F) & 1) &&
                    !((ext->flags_141 >> ext->part_no_13F) & 1))
                {
                    wp->routine_3 = 1;
                    break;
                }
            }
            break;
        case 1:
            if (!(Moji_flag & 0x800000))
            {
                MojiTaskExec2(4, st17_boss_msg_tbl[ext->part_no_13F]);
                ext->flags_141 |= 1 << ext->part_no_13F;
                wp->routine_3 = 2;
            }
            else if ((ext->flags_141 >> ext->part_no_13F) & 1)
            {
                Moji_task_kill(4);
                Cd_subcmd(0, 1, 0);
                wp->routine_3 = 0;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x800000))
            {
                wp->routine_3 = 0;
            }
            break;
    }
}

// Path from a side spot to the centre (actions 2 and 4).
void st17_boss_shift_in(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint16 step;

    if (ext->timer_18 < 0x1BC)
    {
        switch (ext->timer_18)
        {
            case 0:
                wp->acc_z_50 = 1;
                break;
            case 0xAC:
                step = -1;
                if (wp->routine_1 == 2)
                {
                    step = 1;
                }
                wp->acc_xy_4C.half[0] = step;
                break;
            case 0xBC:
                wp->acc_xy_4C.half[0] = 0;
                break;
            case 0x120:
                wp->acc_xy_4C.half[1] = -1;
                wp->acc_z_50          = -1;
                break;
            case 0x130:
                wp->acc_xy_4C.half[1] = 0;
                // fall through
            case 0x10:
                wp->acc_z_50 = 0;
                break;
            case 0x1AC:
                step = 1;
                if (wp->routine_1 == 2)
                {
                    step = -1;
                }
                wp->acc_xy_4C.half[0] = step;
                wp->acc_xy_4C.half[1] = 1;
                break;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 5;
        wp->acc_xy_4C.half[0] = 0;
        wp->acc_xy_4C.half[1] = 0;
        wp->acc_z_50          = 0;
    }
}

// Path from the centre to a side spot (actions 5 and 6).
void st17_boss_shift_out(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint16 step;

    if (ext->timer_18 < 0x1BC)
    {
        switch (ext->timer_18)
        {
            case 0:
                step = -1;
                if (wp->routine_1 == 6)
                {
                    step = 1;
                }
                wp->acc_xy_4C.half[0] = step;
                wp->acc_xy_4C.half[1] = 1;
                break;
            case 0x10:
                wp->acc_xy_4C.half[0] = 0;
                wp->acc_xy_4C.half[1] = 0;
                break;
            case 0x8C:
                wp->acc_xy_4C.half[1] = -1;
                wp->acc_z_50          = -1;
                break;
            case 0x9C:
                wp->acc_xy_4C.half[1] = 0;
                wp->acc_z_50          = 0;
                break;
            case 0x100:
                step = 1;
                if (wp->routine_1 == 6)
                {
                    step = -1;
                }
                wp->acc_xy_4C.half[0] = step;
                break;
            case 0x110:
                wp->acc_xy_4C.half[0] = 0;
                break;
            case 0x1AC:
                wp->acc_z_50 = 1;
                break;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 5;
        wp->acc_xy_4C.half[0] = 0;
        wp->acc_xy_4C.half[1] = 0;
        wp->acc_z_50          = 0;
    }
}

// Comes forward to the front spot for the last action.
void st17_boss_homing_approach(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    if (ext->timer_18 < 0xB0)
    {
        switch (ext->timer_18)
        {
            case 0:
                ext->flags_140 |= 0x20;
                wp->acc_xy_4C.half[1] = 1;
                wp->acc_z_50          = 1;
                break;
            case 0x10:
                wp->acc_xy_4C.half[1] = 0;
                // fall through
            case 0x30:
                wp->acc_z_50 = 0;
                break;
            case 0x20:
                wp->acc_z_50 = -1;
                break;
            case 0xA0:
                wp->acc_xy_4C.half[1] = -1;
                break;
        }
        ext->timer_18++;
    }
    else
    {
        ext->timer_18 = 0;
        ext->flags_14 |= 0x84;
        wp->acc_xy_4C.half[1] = 0;
        wp->acc_z_50          = 0;
        wp->routine_2++;
    }
    wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
    wp->vel_z_48.half[0]  += wp->acc_z_50;
    wp->position.y += wp->vel_xy_44.half[1];
    wp->position.z += wp->vel_z_48.half[0];
    if (ext->flags_14 & 4)
    {
        wp->position.x = 0;
        wp->position.y = ext->y_1C = -0x200;
        wp->position.z             = 0x1A00;
        ext->flags_14 &= ~4;
    }
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// Sets the palette color of a part (9: all; 12: all, blinking the broken main parts).
void st17_boss_color_set(STAGE_OBJ *wp, ST17_BOSS *ext, sint16 part, sint32 color)
{
    sint16 i;

    if (part == 12)
    {
        for (i = 0; i < 12; i++)
        {
            if (wp->life_6E > 0 && i < 4)
            {
                if (i > 0)
                {
                    if (ext->life_A0[i - 1] > 0)
                    {
                        wp->pal[i].color = color;
                    }
                    else if (ext->phase_1F < 0x10)
                    {
                        wp->pal[i].color = ext->phase_1F + 0x4210;
                    }
                    else
                    {
                        wp->pal[i].color = 0x422F - ext->phase_1F;
                    }
                    continue;
                }
            }
            wp->pal[i].color = color;
        }
    }
    else if (part == 9)
    {
        for (i = 0; i < 12; i++)
        {
            wp->pal[i].color = color;
        }
    }
    else
    {
        wp->pal[part + 1].color = color;
    }
}

// Picks the next spot after a firing action: the one used least so far, sometimes the other.
void st17_boss_spot_next(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    sint32 random;

    random = (ext->random_16 >> 5) & 7;
    switch (wp->routine_1)
    {
        case 7:
            if (ext->count_13D <= ext->count_13E)
            {
                if (random == 0)
                {
                    ext->flags_14 |= 0x21;
                }
                else
                {
                    ext->flags_14 |= 0x11;
                }
            }
            else if (random != 0)
            {
                ext->flags_14 |= 0x21;
            }
            else
            {
                ext->flags_14 |= 0x11;
            }
            break;
        case 8:
            if (ext->count_13C <= ext->count_13E)
            {
                if (random == 0)
                {
                    ext->flags_14 |= 0x21;
                }
                else
                {
                    ext->flags_14 |= 9;
                }
            }
            else if (random == 0)
            {
                ext->flags_14 |= 9;
            }
            else
            {
                ext->flags_14 |= 0x21;
            }
            break;
        case 9:
            if (ext->count_13C <= ext->count_13D)
            {
                if (random != 0)
                {
                    ext->flags_14 |= 9;
                }
                else
                {
                    ext->flags_14 |= 0x11;
                }
            }
            else if (random == 0)
            {
                ext->flags_14 |= 9;
            }
            else
            {
                ext->flags_14 |= 0x11;
            }
            break;
    }
}

// Fires one shot (SHL kind 7) from gun part `index` of the current side, if it is not broken.
void st17_boss_side_shot(STAGE_OBJ *wp, ST17_BOSS *ext, sint32 index)
{
    ST17_SHOT *shot;
    ST17_MARK *ep;
    sint32 part;

    if (wp->routine_1 == 8)
    {
        part = index + 3;
    }
    else
    {
        part = index + 6;
    }
    if (ext->timer_130[part] == 0xFF)
    {
        shot = Open_SHL_WORK();
        if (shot != NULL)
        {
            shot->flags_0   = 1;
            shot->kind_2    = 7;
            shot->value_4   = 0;
            shot->variant_3 = ext->random_16 & 1;
            if (wp->routine_1 == 8)
            {
                shot->value_C = 0;
            }
            else
            {
                shot->value_C = 1;
            }
            shot->value_D            = (sint16)(ext->random_16 >> 4) % 3;
            shot->value_E            = 1;
            shot->value_F            = ext->shot_type_1E;
            shot->position           = ext->pos_20[part];
            shot->position_fixed.v.x = shot->position.x << 16;
            shot->position_fixed.v.y = shot->position.y << 16;
            shot->position_fixed.v.z = shot->position.z << 16;
            ep                       = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x14;
                ep->value_4   = 0;
                ep->variant_3 = 0;
                ep->x_1C      = shot->position.x;
                ep->y_1E      = shot->position.y;
                ep->z_20      = shot->position.z;
            }
            Sound_call2(0x1A2, &shot->position);
            ext->count_144++;
        }
    }
}

// Fires shot `index` of the centre volley (SHL kind 7, variant 2), aimed at the player.
void st17_boss_center_shot(STAGE_OBJ *wp, ST17_BOSS *ext, sint32 index)
{
    ST17_SHOT *shot;

    shot = Open_SHL_WORK();
    if (shot != NULL)
    {
        shot->flags_0    = 1;
        shot->kind_2     = 7;
        shot->variant_3  = 2;
        shot->value_C    = index;
        shot->value_D    = (ext->random_16 >> 2) & 1;
        shot->value_E    = 1;
        shot->value_F    = ext->shot_type_1E;
        shot->target_CC  = &STAGE_PL_BYTE(0x3A8);
        shot->position.x = wp->position.x + st17_boss_center_offset.x + (sint16)(index % 4) * 200;
        shot->position.y = wp->position.y + st17_boss_center_offset.y;
        shot->position.z = wp->position.z + st17_boss_center_offset.z;
        Sound_call2(0x1A1, &shot->position);
    }
}

// Opens two homing shots (SHL kind 2, st17_homing_shot_move), one on each side; they charge
// in place until released.
void st17_boss_homing_open(STAGE_OBJ *wp, ST17_BOSS *ext)
{
    ST17_SHOT *shot;

    ext->homing_4 = NULL;
    ext->homing_8 = NULL;
    shot          = Open_SHL_WORK();
    if (shot != NULL)
    {
        ext->homing_4            = shot;
        shot->flags_0            = 1;
        shot->kind_2             = 2;
        shot->value_4            = 0;
        shot->variant_3          = 0;
        shot->value_D            = 0;
        shot->position.x         = wp->position.x - st17_boss_homing_offset.x;
        shot->position.y         = wp->position.y + st17_boss_homing_offset.y;
        shot->position.z         = wp->position.z + st17_boss_homing_offset.z;
        shot->position_fixed.v.x = shot->position.x << 16;
        shot->position_fixed.v.y = shot->position.y << 16;
        shot->position_fixed.v.z = shot->position.z << 16;
    }
    shot = Open_SHL_WORK();
    if (shot != NULL)
    {
        ext->homing_8            = shot;
        shot->flags_0            = 1;
        shot->kind_2             = 2;
        shot->value_4            = 0;
        shot->variant_3          = 0;
        shot->value_D            = 0;
        shot->position.x         = wp->position.x + st17_boss_homing_offset.x;
        shot->position.y         = wp->position.y + st17_boss_homing_offset.y;
        shot->position.z         = wp->position.z + st17_boss_homing_offset.z;
        shot->position_fixed.v.x = shot->position.x << 16;
        shot->position_fixed.v.y = shot->position.y << 16;
        shot->position_fixed.v.z = shot->position.z << 16;
    }
}

void st17_w5a4_12_01_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init2(wp, 0);
        wp->scale.words[0] = 0x0C000C00;
        wp->scale.words[1] = 0xC00;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = 0;
        EM_Char_Set(wp, 0, 0);
        wp->routine_0++;
        return;
    }
    if (wp->routine_1 == 1)
    {
        wp->position.z -= 0x18;
        wp->position_fixed.v.x = wp->position.x << 0x10;
    }
    EM_Char_Move(wp);
}

void st17_w5a4_12_02_move(STAGE_OBJ *wp)
{
    ST17_RIG2 *rig;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    rig                     = (ST17_RIG2 *)&wp->ext_3C0[0x40];
    st17_w5a4_12_02_tbl[wp->routine_0](wp, rig);
    st17_w5a4_12_02_smoke_pos_set(wp, rig);
}

void st17_w5a4_12_02_init(STAGE_OBJ *wp, ST17_RIG2 *rig)
{
    wp->flags_0 |= 2;
    Model_work_init2(wp, 0);
    wp->scale.words[0]    = 0x0C000C00;
    wp->scale.words[1]    = 0xC00;
    wp->scale.v.pad       = 0x4210;
    wp->box_78            = 0;
    wp->u_C.b.byte_C      = 0;
    wp->vel_xy_44.half[0] = 0;
    wp->vel_z_48.half[0]  = 0;
    rig->slot_0           = st17_w5a4_03_open(wp, 1, &rig->pos_8[0]);
    rig->slot_4           = st17_w5a4_03_open(wp, 1, &rig->pos_8[9]);
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st17_w5a4_12_02_wait(STAGE_OBJ *wp)
{
    EM_Char_Move(wp);
    if (STAGE_SCENE_BYTE(9) == 1)
    {
        wp->routine_0++;
    }
}

void st17_w5a4_12_02_rise(STAGE_OBJ *wp)
{
    sint16 y;

    if (STAGE_SCENE_BYTE(9) == 1 || STAGE_SCENE_BYTE(9) == 3)
    {
        if (wp->u_C.b.byte_C < 0x78)
        {
            wp->rotation.x++;
            wp->u_C.b.byte_C++;
        }
        y                      = wp->position.y + 8;
        wp->position.y         = y;
        wp->position_fixed.v.y = y << 16;
    }
    else if (STAGE_SCENE_BYTE(9) == 4)
    {
        wp->u_C.b.byte_C = 0;
        wp->routine_0++;
    }
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st17_w5a4_12_02_idle(STAGE_OBJ *wp)
{
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}
