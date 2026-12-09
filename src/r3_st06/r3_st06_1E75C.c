#include "common.h"
#include "st06.h"

// A boat (SHL slot) with 0x180 life: runs its routine (st06_boat_tbl) and registers its
// hit box.
void st06_boat_move(ST06_BOAT *wp)
{
    wp->color_B4 = 0x808080;
    st06_boat_tbl[wp->routine_0](wp, &wp->ctl_CC);
    Set_Atari(&wp->position, 0x200, 0, 0x8000, wp->value_1, &wp->ctl_CC.hit_10, 0x4880000, 0, 0x80);
    wp->ctl_CC.hit_10 = 0;
}

#ifdef __wasm32__
void st06_boat_matrix_set(ST06_BOAT *wp);
#endif

// Routine 0: bobs at its mooring until the scene ends.
void st06_boat_wait(ST06_BOAT *wp, ST06_BOAT_CTL *ctl)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->position.x = 0x870;
            wp->position.y = -0x610;
            wp->position.z = -0x328;
            wp->rotation.x = 0;
            wp->rotation.y = 0x400;
            wp->rotation.z = 0;
            wp->flags_0 |= 6;
            wp->position_AC = wp->position;
            Model_work_init(wp, NULL);
            wp->color_B4     = 0x808080;
            wp->data_78      = st06_boat_box;
            wp->sway_D       = 0;
            wp->timer_C      = 0;
            ctl->flags_0     = 1;
            ctl->wave_4      = 0;
            ctl->life_prev_C = 0x180;
            ctl->life_8      = 0x180;
            wp->routine_2    = 0;
            wp->routine_1++;
            break;
        case 1:
            wp->position_prev       = wp->position;
            wp->position_fixed_prev = wp->position_fixed;
            wp->rotation_prev       = wp->rotation;
            wp->position.y          = ((D_800BBCF8[ctl->wave_4] * 16) >> 12) - 0x610;
            ctl->wave_4             = (ctl->wave_4 + 1) & 0x3F;
            if (STAGE_SCENE_PTR->reserved00[0] == 0)
            {
                wp->routine_1 = 0;
                wp->routine_2 = 0;
                wp->routine_0++;
            }
            break;
    }
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    st06_boat_matrix_set(wp);
    wp->position_AC = wp->position;
    Model_Shadow_Trans(wp, 0x12C, 0x200, 0);
}

#ifdef __wasm32__
void st06_boat_damage(ST06_BOAT *wp, ST06_BOAT_CTL *ctl);
#endif

// Routine 1: sails in, turns in a half circle and heads off to its circling spot.
void st06_boat_arrive(ST06_BOAT *wp, ST06_BOAT_CTL *ctl)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st06_boat_damage(wp, ctl);
    switch (wp->routine_1)
    {
        case 0:
            wp->position.y = -0xC00;
            wp->routine_1++;
            break;
        case 1:
            wp->position.x -= 0xC;
            wp->position.y = ((D_800BBCF8[ctl->wave_4] * 16) >> 12) - 0xC00;
            ctl->wave_4    = (ctl->wave_4 + 1) & 0x3F;
            if (wp->position.x < 0)
            {
                wp->position.x = 0;
                ctl->angle_2   = 0x800;
                wp->routine_1++;
            }
            break;
        case 2:
            ctl->angle_2   = (ctl->angle_2 + 2) & 0xFFF;
            wp->rotation.y = (wp->rotation.y + 2) & 0xFFF;
            wp->position.x = (uint32)(rsin(ctl->angle_2) * 0xB) >> 4;
            wp->position.z = ((rcos(ctl->angle_2) * 0xB00) >> 12) + 0x7D8;
            wp->position.y = ((D_800BBCF8[ctl->wave_4] * 16) >> 12) - 0xC00;
            ctl->wave_4    = (ctl->wave_4 + 1) & 0x3F;
            if (wp->rotation.y == 0x800)
            {
                wp->routine_1++;
            }
            break;
        case 3:
            wp->position.z += 0xC;
            wp->position.y = ((D_800BBCF8[ctl->wave_4] * 16) >> 12) - 0xC00;
            ctl->wave_4    = (ctl->wave_4 + 1) & 0x3F;
            if (wp->position.z > 0x1000)
            {
                wp->position.x = -0xB00;
                wp->position.y = -0xC00;
                wp->position.z = 0x1000;
                wp->rotation.y = 0x800;
                wp->rotation.x = 0;
                wp->rotation.z = 0;
                ctl->angle_2   = 0xC00;
                wp->routine_1  = 0;
                wp->routine_0++;
            }
            break;
    }
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    st06_boat_matrix_set(wp);
    wp->position_AC = wp->position;
}

// Routine 2: circles on the waves.
void st06_boat_circle(ST06_BOAT *wp, ST06_BOAT_CTL *ctl)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st06_boat_damage(wp, ctl);
    ctl->angle_2         = (ctl->angle_2 + 2) & 0xFFF;
    wp->rotation.y       = (wp->rotation.y + 2) & 0xFFF;
    wp->position.x       = (uint32)(rsin(ctl->angle_2) * 0xB) >> 4;
    wp->position.z       = ((rcos(ctl->angle_2) * 0xB00) >> 12) + 0x1000;
    wp->position.y       = ((D_800BBCF8[ctl->wave_4] * 16) >> 12) - 0xC00;
    ctl->wave_4          = (ctl->wave_4 + 1) & 0x3F;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    st06_boat_matrix_set(wp);
    wp->position_AC = wp->position;
}

// Takes hits off its life (flashing white, sound 0xA0; 0x9B once destroyed); at 0 it gives off
// effects (kind 0x80) for 0x15 frames, then an effect of kind 0xB every frame.
// The z jitter reuses `hit` (live across blocks, so local-alloc doesn't tie its shift to the
// result); the mask in a local keeps combine from folding (rnd << 16) >> 22 & 0xF into a srl.
void st06_boat_damage(ST06_BOAT *wp, ST06_BOAT_CTL *ctl)
{
    STCOM_FIXED_VECTOR fixed;
    STCOM_SVECTOR pos;
    STCOM_EFFECT *fx;
    uint32 rnd;
    uint16 bits;
    sint32 damage;
    sint32 mask;
    sint32 hit;

    hit    = ctl->hit_10;
    damage = hit & 0xFFFFFF;
    if (damage != 0 && (hit & 0x38000000))
    {
        if (ctl->flags_0 & 1)
        {
            ctl->life_prev_C = ctl->life_8;
            ctl->life_8 -= damage;
            if (ctl->life_8 <= 0)
            {
                ctl->flags_0 &= ~1;
                wp->timer_C   = 0;
                wp->routine_2 = 1;
                Sce_light_add(0x1B);
            }
            Sound_call2(0xA0, &wp->position);
            wp->color_B4 = 0xFFFFFF;
        }
        else
        {
            Sound_call2(0x9B, &wp->position);
        }
    }
    switch (wp->routine_2)
    {
        case 0:
            break;
        case 1:
            if (wp->timer_C % 5 == 0)
            {
                mask = 0xF;
                fx   = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    rnd           = rand();
                    bits          = rnd;
                    fx->flags_0   = 5;
                    fx->kind_2    = 0x80;
                    fx->variant_3 = 0x41;
                    fx->value_D   = 1;
                    Calc_local_vec(&fixed, wp->rotation.y, -0x2000, 0, 0);
                    Obj_pos_adj_round(&fixed, &pos);
                    if (!(rnd & 1))
                    {
                        pos.x += (rnd >> 2) & 0xF;
                    }
                    else
                    {
                        pos.x -= (rnd >> 2) & 0xF;
                    }
                    hit = (sint16)bits << 16;
                    pos.z += (hit >> 22) & mask;
                    fx->sprite.position.x = wp->position.x + pos.x;
                    fx->sprite.position.z = wp->position.z + pos.z;
                    fx->sprite.position.y = wp->position.y + ((bits >> 8) & 0xF);
                }
            }
            wp->timer_C++;
            if (wp->timer_C == 0x15)
            {
                wp->routine_2++;
            }
            break;
        case 2:
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0   = 1;
                fx->kind_2    = 0xB;
                fx->variant_3 = 3;
                fx->timer_E   = 0x28;
                fx->value_C   = 0;
                fx->value_D   = 0;
                fx->value_F   = 0xC;
                Calc_local_vec(&fixed, wp->rotation.y, -0x2000, 0, 0);
                Obj_pos_adj_round(&fixed, &pos);
                fx->sprite.pos_8[0] = wp->position.x + pos.x;
                fx->sprite.pos_8[1] = wp->position.y;
                fx->sprite.pos_8[2] = wp->position.z + pos.z;
                fx->routine_1       = rand() & 0xF;
            }
            break;
    }
}

// Builds its matrix at 0x200 scale from its turn and, once destroyed, a roll from
// st06_boat_sway_tbl.
void st06_boat_matrix_set(ST06_BOAT *wp)
{
    STCOM_FIXED_VECTOR scale = {0x200, 0x200, 0x200, 0};

    if (wp->routine_2 != 0)
    {
        wp->rotation.z = st06_boat_sway_tbl[(uint8)(wp->sway_D % 36)];
        wp->sway_D++;
    }
    STAGE_MATRIX_IDENTITY(wp->matrix_8C.w);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    RotMatrixY(wp->rotation.y, &wp->matrix_8C.m);
    RotMatrixZ(wp->rotation.z, &wp->matrix_8C.m);
}

void st06_shl10_move(STAGE_OBJ *wp)
{
    st06_shl10_tbl[wp->routine_0](wp);
}

void st06_shl10_init(ST06_10C *wp)
{
    ST06_10C *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->color_B4 = 0x808080;
    wp->value_78 = 0;
    STAGE_MATRIX_IDENTITY(wp->matrix_8C.w);
    wp->routine_0++;
    ScaleMatrix(&wp->matrix_8C.m, &st06_shl10_scale);
    wp->position_AC = wp->position;
}

void st06_shl10_follow(ST06_10C *wp)
{
    ST06_10C *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->rotation.z     = 0;
    wp->position_AC    = wp->position;
}

void st06_shl10_shake(ST06_10C *wp)
{
    ST06_10C *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->value_C ^= 1;
    wp->position_AC = wp->position;
    if (wp->value_C & 1)
    {
        wp->position_AC.x += 8;
    }
    else
    {
        wp->position_AC.x -= 8;
    }
}
