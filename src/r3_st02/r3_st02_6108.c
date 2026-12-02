#include "common.h"
#include "st02.h"

// Same code as st1e_uv_anim_open.
void st02_uv_anim_open(STAGE_EV *wp)
{
    STAGE_EV *ep;
    sint32 base;
    sint32 i;

    base = (Game_work.value_50 != 2) ? 5 : 0;
    for (i = 0; i < 5; i++)
    {
        ep = Open_EVE_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->kind_2    = 6;
            ep->variant_3 = i;
            ep->step_D    = 0;
            ep->timer_C   = 0;
            ep->value_F   = 1;
            ep->key_1C    = Stage_hed_model_get(st02_uv_anim_model_tbl[i + base]);
            if (wp->flags_6 & 0x20)
            {
                ep->flags_6 |= 0x20;
            }
        }
    }
    Close_EVE_WORK(wp);
}

void st02_uv_anim_0(STAGE_OBJ *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK u;
    sint32 u0;

    u       = Model_poly_group_get((void *)wp->position_fixed.v.x, 0, 4);
    uv      = Quad_uv_get(u.c, 0);
    u0      = (++wp->u_C.b.byte_C & 0x18) * 8;
    uv.b[0] = u0 + 6;
    uv.b[2] = u0 + 1;
    uv.b[4] = u0 + 0x3D;
    uv.b[6] = u0 + 0x3F;
    Quad_uv_set(u.c, 0, uv.w);
}

void st02_uv_anim_1(STAGE_OBJ *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK u;
    sint32 u0;

    u  = Model_poly_group_get((void *)wp->position_fixed.v.x, 0, 4);
    uv = Quad_uv_get(u.c, 0);
    if (++wp->u_C.b.byte_C == st02_uv_anim_1_frames_tbl[wp->u_C.b.byte_D].hold)
    {
        wp->u_C.b.byte_D++;
        wp->u_C.b.byte_C = 0;
        if (wp->u_C.b.byte_D == 14)
        {
            wp->u_C.b.byte_D = 0;
        }
    }
    u0      = st02_uv_anim_1_frames_tbl[wp->u_C.b.byte_D].frame * 0x30;
    uv.b[0] = u0 + 1;
    uv.b[2] = u0 + 0x2E;
    uv.b[4] = u0 + 1;
    uv.b[6] = u0 + 0x2E;
    Quad_uv_set(u.c, 0, uv.w);
}

void st02_uv_anim_2(STAGE_OBJ *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK u;
    sint32 u0;

    u  = Model_poly_group_get((void *)wp->position_fixed.v.x, 0, 5);
    uv = Quad_uv_get(u.c, 0);
    if (++wp->u_C.b.byte_C == st02_uv_anim_2_frames_tbl[wp->u_C.b.byte_D].hold)
    {
        wp->u_C.b.byte_D++;
        wp->u_C.b.byte_C = 0;
        if (wp->u_C.b.byte_D == 5)
        {
            wp->u_C.b.byte_D = 0;
        }
    }
    u0      = st02_uv_anim_1_frames_tbl[wp->u_C.b.byte_D].frame * 0x30; // the first table's frames
    uv.b[0] = u0 + 0x2E;
    uv.b[2] = u0 + 0x2E;
    uv.b[4] = u0 + 1;
    uv.b[6] = u0 + 1;
    Quad_uv_set(u.c, 0, uv.w);
}

void st02_uv_anim_3(STAGE_OBJ *wp)
{
    STAGE_UV4 uv;
    STAGE_UNPACK u;
    uint8 u0;

    u  = Model_poly_group_get((void *)wp->position_fixed.v.x, 0, 6);
    uv = Quad_uv_get(u.c, 0);
    if (++wp->u_C.b.byte_C == st02_uv_anim_3_frames_tbl[wp->u_C.b.byte_D].hold)
    {
        wp->u_C.b.byte_D++;
        wp->u_C.b.byte_C = 0;
        if (wp->u_C.b.byte_D == 9)
        {
            wp->u_C.b.byte_D = 0;
        }
    }
    u0      = st02_uv_anim_1_frames_tbl[wp->u_C.b.byte_D].frame * 0x30; // the first table's frames
    uv.b[0] = u0;
    uv.b[2] = u0 + 0x2F;
    uv.b[4] = u0;
    uv.b[6] = u0 + 0x2F;
    Quad_uv_set(u.c, 0, uv.w);
}

void st02_uv_anim_4(STAGE_EV *wp)
{
    STAGE_UNPACK u;
    STAGE_UV4 uv;
    sint32 x;
    sint32 y;

    if (++wp->timer_C == st02_uv_anim_4_frames_tbl[wp->step_D].hold)
    {
        wp->step_D++;
        wp->timer_C = 0;
        if (wp->step_D == 0xC)
        {
            wp->step_D = 0;
        }
    }
    x       = (uint8)(st02_uv_anim_4_frames_tbl[wp->step_D].frame % 6) * 0x28;
    y       = (uint8)(st02_uv_anim_4_frames_tbl[wp->step_D].frame / 6) * 0x28;
    u       = Model_poly_group_get((void *)wp->key_1C, 0, 7);
    uv      = Quad_uv_get(u.c, 0);
    uv.b[0] = x + 0x23;
    uv.b[2] = x + 0x26;
    uv.b[4] = x + 4;
    uv.b[6] = x + 1;
    uv.b[1] = y + 0x54;
    uv.b[3] = y + 0x67;
    uv.b[5] = y + 0x54;
    uv.b[7] = y + 0x67;
    Quad_uv_set(u.c, 0, uv.w);
    uv      = Quad_uv_get(u.c, 1);
    uv.b[0] = x + 0x20;
    uv.b[2] = x + 0x23;
    uv.b[4] = x + 7;
    uv.b[6] = x + 4;
    uv.b[1] = y + 0x41;
    uv.b[3] = y + 0x54;
    uv.b[5] = y + 0x41;
    uv.b[7] = y + 0x54;
    Quad_uv_set(u.c, 1, uv.w);
}

void func_801066DC(void)
{
}

// Same code as st1e_uv_anim_move.
void st02_uv_anim_move(STAGE_EV *wp)
{
    if (wp->value_F == 0)
    {
        st02_uv_anim_open(wp);
        return;
    }
    st02_uv_anim_tbl[wp->variant_3](wp);
}
