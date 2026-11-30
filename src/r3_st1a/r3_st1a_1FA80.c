#include "common.h"
#include "st1a.h"

// A shot (SHL slot) that sprays drifting sparks from its owner: runs its routine
// (st1a_spark_shot_tbl).
void st1a_spark_shot_move(STAGE_OBJ *wp)
{
    st1a_spark_shot_tbl[wp->routine_0](wp);
}

// Routine 0: 24 sparks to go, aimed at the player.
void st1a_spark_shot_init(ST1A_EMITTER *wp)
{
    wp->routine_0   = 1;
    wp->routine_1   = 0;
    wp->routine_2   = 0;
    wp->routine_3   = 0;
    wp->count_C     = 0;
    wp->frame_D     = 0;
    wp->left_E      = 0x18;
    wp->origin_90.x = wp->position.x = wp->position_fixed.f.x.words.integer;
    wp->origin_90.y = wp->position.y = wp->position_fixed.f.y.words.integer;
    wp->origin_90.z = wp->position.z = wp->position_fixed.f.z.words.integer;
    wp->position_fixed_prev          = wp->position_fixed.v;
    wp->position_prev                = wp->position;
    wp->angle_CC =
        ratan2(Player_work.position.x - wp->position.x, Player_work.position.z - wp->position.z);
}

// Routine 1: opens a spark (effect kind 0x13) a frame at the owner's vec_188 until all 24 are out.
void st1a_spark_shot_main(ST1A_EMITTER *wp)
{
    ST1A_VIEW_G *owner;
    STAGE_FX *fx;
    owner = Obj_id_work(wp->id_F);
    fx    = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0    = 1;
        fx->kind_2     = 0x13;
        fx->variant_3  = 0;
        fx->value_C    = wp->index_1;
        fx->timer_D    = wp->frame_D;
        fx->u_28.count = wp->angle_CC;
        fx->x_1C       = owner->vec_188.x;
        fx->y_1E       = owner->vec_188.y;
        fx->z_20       = owner->vec_188.z;
        wp->count_C++;
        if (--wp->left_E == 0)
        {
            wp->routine_0++;
        }
    }
    wp->frame_D++;
}

// Routine 2: closes once its sparks are gone (each one counts itself out).
void st1a_spark_shot_end(STAGE_OBJ *wp)
{
    if (wp->u_C.b.byte_C == 0)
    {
        Close_SHL_WORK(wp);
    }
}
