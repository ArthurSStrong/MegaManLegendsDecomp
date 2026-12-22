#include "common.h"
#include "st1d.h"

void st1d_gunner_base_move(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_SVECTOR *save;
    sint16 i;
    sint16 rot;

    ext                     = &wp->ext;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->u_15C.h[1]          = 0x4210;
    wp->ext.u_2.h           = rand();
    st1d_gunner_base_tbl[wp->routine_0](wp);
    Mem_copy_words(&wp->ext.u_34, (void *)0x1F800120, 6);
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ext->flags_0 & 4))
    {
        ext->pos_C = wp->vec_180[1];
        Set_Atari(&ext->pos_C, 0x50, 0, 0x8000, wp->work_id_1, &ext->hit_14,
                      ext->power_8 | 0x4880000, 0x800000, 0);
    }
    if ((wp->flags_0 & 1) && !((uint8)wp->value_F & 0x40))
    {
        if (!((uint8)wp->value_F & 2))
        {
            st1d_gunner_move(ext->u_4C.p);
        }
        if ((uint8)wp->value_F & 1)
        {
            if (!((uint8)wp->value_F & 4))
            {
                ((STAGE_OBJ *)ext->effect_50)->routine_1 = 0;
                ((STAGE_OBJ *)ext->piece_54)->routine_1  = 0;
            }
            wp->value_F &= ~1;
        }
        for (i = 0, save = st1d_gunner_base_save_pos; i < 2; i++)
        {
            *save                        = wp->position;
            *st1d_gunner_base_save_fixed = wp->position_fixed;
            rot                          = wp->rotation.y;
            wp->rotation.y               = (ext->u_44.h[1] + rot) & 0xFFF;
            Obj_pos_set(wp, st1d_gunner_base_fx_ofs_tbl[i], -0x8A0, 0);
            ((STAGE_FX **)&ext->effect_50)[i]->x_1C = wp->position.x;
            ((STAGE_FX **)&ext->effect_50)[i]->y_1E = wp->position.y;
            ((STAGE_FX **)&ext->effect_50)[i]->z_20 = wp->position.z;
            wp->position                            = *save;
            wp->position_fixed                      = *st1d_gunner_base_save_fixed;
            wp->rotation.y                          = rot;
        }
    }
    ext->hit_14 = 0;
}

void st1d_gunner_base_init(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STAGE_OBJ *fx;
    STAGE_OBJ *obj;
    ST1D_SPAWN_REC *rec;
    sint32 ground;
    sint16 life;
    sint16 i;

    ext = &wp->ext;
    if (!((uint8)wp->value_F & 0x40))
    {
        for (i = 0; i < 4; i++)
        {
            fx                                 = (STAGE_OBJ *)Open_EFFECT_WORK();
            ((STAGE_OBJ **)&ext->effect_50)[i] = fx;
            if (fx != NULL)
            {
                ((STAGE_OBJ **)&ext->effect_50)[i]->flags_0      = 9;
                ((STAGE_OBJ **)&ext->effect_50)[i]->kind_2       = 0xF;
                ((STAGE_OBJ **)&ext->effect_50)[i]->variant_3    = 1;
                ((STAGE_OBJ **)&ext->effect_50)[i]->u_C.b.byte_C = wp->variant_3 >> 4;
            }
            else
            {
                Close_EM_WORK(wp);
                // Frees the effects taken so far only when the first one failed (then [-1]).
                while (i == 0)
                {
                    i--;
                    Close_EFFECT_WORK(((STAGE_OBJ **)&ext->effect_50)[i]);
                }
                return;
            }
        }
        wp->value_D = ((STAGE_OBJ *)ext->u_58.obj)->work_id_1;
        wp->value_E = ((STAGE_OBJ *)ext->u_5C.p)->work_id_1;
        obj         = Open_EM_WORK();
        ext->u_4C.p = obj;
        if (obj != NULL)
        {
            rec                                         = &st1d_gunner_base_spawn_tbl[wp->flags_C];
            ((STAGE_OBJ *)ext->u_4C.p)->flags_0         = rec->flags_0;
            ((STAGE_OBJ *)ext->u_4C.p)->kind_2          = rec->kind_2;
            ((STAGE_OBJ *)ext->u_4C.p)->variant_3       = rec->variant_3;
            ((STAGE_OBJ *)ext->u_4C.p)->value_4         = rec->value_4;
            ((STAGE_OBJ *)ext->u_4C.p)->reserved05      = rec->value_5;
            *(sint32 *)&((STAGE_OBJ *)ext->u_4C.p)->u_C = rec->value_8;
            ((STAGE_OBJ *)ext->u_4C.p)->position = ((STAGE_OBJ *)ext->u_4C.p)->position_prev =
                rec->position;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.x =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.x =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.x << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.y =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.y =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.y << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->position_fixed.v.z =
                ((STAGE_OBJ *)ext->u_4C.p)->position_fixed_prev.z =
                    ((STAGE_OBJ *)ext->u_4C.p)->position.z << 16;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.x = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.x =
                0;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.y = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.y =
                rec->rotation_7 << 4;
            ((STAGE_OBJ *)ext->u_4C.p)->rotation.z = ((STAGE_OBJ *)ext->u_4C.p)->rotation_prev.z =
                0;
            ((STAGE_OBJ *)ext->u_4C.p)->u_C.b.byte_D = wp->work_id_1;
        }
        else
        {
            Close_EM_WORK(wp);
            for (i = 0; i < 4; i++)
            {
                Close_EFFECT_WORK(((STAGE_OBJ **)&ext->effect_50)[i]);
            }
            return;
        }
    }
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->u_64.w[0]  = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158            = 0x02000200;
    wp->u_15C.w[0]           = 0x200;
    ext->u_34.w              = 0;
    ext->u_38.w              = 0;
    ext->u_3C.w              = 0;
    ext->obj_40              = NULL;
    ext->u_44.fx[0]          = NULL;
    ext->u_44.fx[1]          = NULL;
    ext->flags_0             = 6;
    *(sint32 *)&ext->u_4     = 0;
    *(sint32 *)&ext->power_8 = 0;
    ext->hit_14              = 0;
    ext->value_18            = 0;
    ext->u_24.w[1]           = 0;
    life                     = Em_param_tbl[wp->kind_2]->life_8 << 4;
    wp->box_78               = st1d_gunner_base_box;
    wp->life_6E              = life;
    wp->life_max_B0          = life;
    wp->life_prev_B2         = life;
    ground                   = Scr_height_check(wp);
    wp->position.y           = ground;
    wp->position_fixed.y     = ground << 16;
    wp->routine_0            = 1;
    if ((uint8)wp->value_F & 0x40)
    {
        wp->routine_1 = 2;
    }
    else
    {
        wp->routine_1 = 0;
    }
    *(uint16 *)&wp->routine_2 = 0;
    wp->u_15C.h[1]            = 0x4210;
}

void st1d_gunner_base_main(ST1D_VIEW *wp)
{
    sint16 temp_v0;

    if (wp->ext.flags_0 & 2)
    {
        st1d_gunner_base_damage(wp);
    }
    st1d_gunner_base_action_tbl[wp->routine_1](wp);
    temp_v0 = wp->ext.timer_A;
    if (temp_v0 != 0)
    {
        wp->ext.timer_A = temp_v0 - 1;
    }
    if (!(wp->ext.flags_0 & 8))
    {
        Solid_set(wp, 3, -1, 0);
    }
}

void st1d_gunner_base_close(ST1D_VIEW *wp)
{
    Close_EM_WORK(wp);
    if (!((uint8)wp->value_F & 0x40))
    {
        Close_EFFECT_WORK(wp->ext.effect_50);
        Close_EFFECT_WORK(wp->ext.piece_54);
        if (!((uint8)wp->value_F & 2))
        {
            Close_EM_WORK(wp->ext.u_4C.p);
            Close_EFFECT_WORK(wp->ext.u_58.obj);
            Close_EFFECT_WORK(wp->ext.u_5C.p);
        }
    }
}

void st1d_gunner_base_spin(ST1D_VIEW *wp)
{
    sint16 temp_v0;

    wp->ext.power_8      = 0;
    wp->ext.u_44.h[1]    = (wp->ext.u_44.h[1] + 0x40) & 0xFFF;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
}

void st1d_gunner_base_fire(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STAGE_PIECE *piece;
    sint16 i;
    sint16 y;

    ext             = &wp->ext;
    wp->ext.power_8 = 0;
    switch (wp->routine_2)
    {
        case 0:
            wp->ext.u_44.h[1] = (wp->ext.u_44.h[1] + 0x40) & 0xFFF;
            if ((wp->rotation.y + wp->ext.u_44.h[1]) & 0x3FF)
            {
                break;
            }
            wp->routine_2    = 1;
            wp->ext.u_4.h[0] = 15;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                i = 0;
                do
                {
                    piece = (STAGE_PIECE *)Open_SHL_WORK();
                    if (piece != NULL)
                    {
                        piece->flags_0        = 1;
                        piece->kind_2         = 9;
                        piece->variant_3      = 1;
                        piece->position       = wp->position;
                        piece->position_fixed = wp->position_fixed;
                        piece->angle_64       = (i ? wp->rotation.y + ext->u_44.h[1] + 0x800
                                                   : wp->rotation.y + ext->u_44.h[1]) &
                                                0xFFF;
                        Obj_pos_move(&piece->position, &piece->position_fixed, piece->angle_64,
                                     0x600, -0x7C0, 0);
                    }
                    i++;
                } while (i < 2);
                wp->routine_2 = 0;
            }
            break;
    }
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 16;
}

void st1d_gunner_base_die(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_EFFECT *effect;
    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->u_44.h[1] = -30;
            wp->acc_y_4E  = 3;
            effect        = Open_EFFECT_WORK();
            if (effect != NULL)
            {
                effect->flags_0         = 5;
                effect->kind_2          = 0x80;
                effect->variant_3       = 0x41;
                effect->sprite.position = wp->vec_180[0];
            }
            wp->value_FB     = -1;
            wp->ext.power_8  = 0;
            wp->ext.u_4.h[0] = 10;
            wp->ext.flags_0  = (wp->ext.flags_0 & ~4) | 8;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->flags_0 &= ~2;
                wp->value_F |= 4;
                effect = Open_EFFECT_WORK();
                if (effect != NULL)
                {
                    effect->flags_0         = 5;
                    effect->kind_2          = 0x80;
                    effect->variant_3       = 0x40;
                    effect->sprite.position = wp->vec_180[1];
                }
#ifdef __wasm32__
                Obj_item_drop(wp, &wp->vec_180[0]);
#else
                Obj_item_drop(wp, &wp->vec_180[0], effect);
#endif
                if (!(wp->value_F & 0x42))
                {
                    ((STAGE_OBJ *)ext->u_4C.p)->routine_0 = 4;
                }
            }
            else
            {
                Obj_pos_set(wp, 0, wp->u_44.h[1] << 4, 0);
                wp->u_44.h[1] += wp->acc_y_4E;
                Scr_collision_check(wp);
                break;
            }
            // fall through
        case 2:
            if (!(wp->value_F & 0x40))
            {
                if (wp->value_F & 2)
                {
                    Close_EM_WORK(wp);
                    Close_EFFECT_WORK(ext->effect_50);
                    Close_EFFECT_WORK(ext->piece_54);
                }
            }
            else
            {
                Close_EM_WORK(wp);
            }
            break;
    }
}

sint32 st1d_gunner_base_damage(ST1D_VIEW *wp)
{
    sint32 damage;

    damage = wp->ext.hit_14 & 0xFFFFFF;
    if (damage)
    {
        if (wp->ext.hit_14 & 0x38000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                wp->routine_1             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                wp->ext.flags_0 &= ~2;
                Sound_call2(0xA2, &wp->position);
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
            }
            wp->u_15C.h[1] = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}
