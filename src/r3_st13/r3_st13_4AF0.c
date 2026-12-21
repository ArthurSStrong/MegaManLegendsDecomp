#include "common.h"
#include "st13.h"

// Same code as st1a_spark_move.
void st13_spark_move(STAGE_OBJ *wp)
{
    st13_spark_variant_tbl[wp->variant_3](wp);
}

// Same code as st1a_spark_run.
void st13_spark_run(STAGE_OBJ *wp)
{
    st13_spark_tbl[wp->routine_0](wp);
}

// Same code as st1a_spark_init.
void st13_spark_init(ST13_SPARK *wp)
{
    wp->routine_0    = 1;
    wp->ctl.shade_18 = 0x80;
    wp->ctl.timer_6  = 0x24;
    wp->routine_1    = 0;
    wp->routine_2    = 0;
    wp->routine_3    = 0;
    wp->ctl.bob_4    = 0;
    wp->flags_0 |= 2;
    wp->ctl.wobble_1A   = wp->value_D;
    wp->ctl.frame_19    = rand() & 3;
    wp->ctl.origin_10.x = wp->u_1C.spr.x;
    wp->ctl.hit_8       = 0;
    wp->ctl.value_C     = 0;
    wp->ctl.origin_10.y = wp->u_1C.spr.y;
    wp->mode_14         = 0x3D08002E;
    wp->ctl.origin_10.z = wp->u_1C.spr.z;
    wp->color_18 =
        0x2E000000 | (wp->ctl.shade_18 << 16) | (wp->ctl.shade_18 << 8) | wp->ctl.shade_18;
    wp->u_1C.spr.u = st13_spark_uv_tbl[wp->ctl.frame_19].u;
    wp->u_1C.spr.v = st13_spark_uv_tbl[wp->ctl.frame_19].v;
    wp->w_24       = 0x20;
    Set_Atari(&wp->u_1C.pos, 0x20, 0, 0xA000, wp->index_1, &wp->ctl.hit_8, 0x68000010, 0, 0x80);
}

// Same code as st1a_spark_main.
void st13_spark_main(ST13_SPARK *wp)
{
    ST13_SPARK_CTL *ctl;
    STCOM_SVECTOR pos;
    sint32 angle;
    sint32 c;

    ctl = &wp->ctl;
    if (Scr_line_calc(&wp->u_1C.pos, &wp->u_1C.pos, st13_spark_box, wp->index_1) == 0 &&
        !(ctl->hit_8 & 0x2000000))
    {
        wp->ctl.shade_18 = (ctl->timer_6 < 6) ? ctl->timer_6 * 16 : 0x80;
        c                = ctl->shade_18;
        wp->color_18     = 0x2E000000 | (c << 16) | (c << 8) | c;
        if (++ctl->frame_19 >= 7)
        {
            ctl->frame_19 = 0;
        }
        wp->u_1C.spr.u = st13_spark_uv_tbl[ctl->frame_19].u;
        wp->u_1C.spr.v = st13_spark_uv_tbl[ctl->frame_19].v;
        wp->w_24 += 2;
        ctl->wobble_1A++;
        angle = (ctl->angle_0 + ((rsin((ctl->wobble_1A & 0x3F) << 6) << 8) >> 12)) & 0xFFF;
        wp->u_1C.pos.x += (rsin(angle) * 40) >> 12;
        wp->u_1C.pos.z += (rcos(angle) * 40) >> 12;
        ctl->bob_4     = (ctl->bob_4 + 0x20) & 0xFFF;
        wp->u_1C.pos.y = ctl->origin_10.y + ((rsin(ctl->bob_4) * 80) >> 12);
        pos.x          = wp->u_1C.pos.x;
        pos.y          = wp->u_1C.pos.y;
        pos.z          = wp->u_1C.pos.z;
        pos.y          = Scr_height_calc(&pos, st13_spark_box, 0, wp->index_1);
        if (pos.y < wp->u_1C.pos.y)
        {
            wp->u_1C.pos.y = pos.y;
        }
        Set_Atari(&wp->u_1C.pos, wp->w_24, 0, 0xA000, wp->index_1, &ctl->hit_8, 0x68000010, 0,
                  0x80);
        ctl->hit_8 = 0;
        if (--ctl->timer_6 != 0)
        {
            return;
        }
    }
    wp->routine_0++;
}

// Same code as st1a_spark_end.
void st13_spark_end(STAGE_FX *wp)
{
    STAGE_OBJ *owner;

    owner = Obj_id_work(wp->value_C);
    owner->u_C.b.byte_C--;
    Close_EFFECT_WORK(wp);
}
