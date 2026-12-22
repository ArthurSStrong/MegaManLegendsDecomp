#include "common.h"
#include "st1b.h"

// The stage's EM (0x3C0-byte slot) table: kind 0x0A, id2 0x08.
void st1b_em0a_08_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    st1b_em0a_08_tbl[wp->routine_0](wp, (sint16 *)&wp->reserved30C[0x1C]);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    Solid_set(wp, 1, -1, 0);
}

void st1b_em0a_08_init(STAGE_OBJ *wp, uint16 *arg1)
{
    wp->flags_0 |= 0x42;
    Model_work_init(wp, NULL);
    wp->scale.words[0]           = 0x02000200;
    wp->scale.words[1]           = 0x42100200;
    wp->box_78                   = 0;
    wp->anim_AC                  = 0;
    wp->anim_prev_AD             = 0xFF;
    wp->u_C.b.byte_C             = 0;
    wp->vel_z_48.words.fraction  = 0;
    wp->vel_xy_44.words.integer  = 0;
    wp->vel_xy_44.words.fraction = 0;
    *arg1                        = (uint16)wp->position.y;
    wp->routine_1                = 0;
    wp->routine_0++;
}

void st1b_em0a_08_main(STAGE_OBJ *wp, sint16 *base)
{
    wp->position_fixed.v.y = rsin(++wp->u_C.b.byte_C << 6) * 0x140 + (*base << 16);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st1b_em0a_08_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st1b_em0a_00_init(STAGE_WORK *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st1b_em0a_00_pose_0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->timer_C = 0;
        wp->routine_2++;
    }
    else
    {
        wp->position_fixed.v.y = rsin(++wp->timer_C << 6) * 0x140 + 0xFC180000;
    }
}

void st1b_em0a_00_pose_1(STAGE_OBJ *wp)
{
    sint16 temp_v0;
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position_fixed.v.y = -0x03E80000;
            return;
        case 1:
            wp->position_fixed.v.y += 0xFFFF0000;
            return;
        case 2:
            wp->vel_xy_44.words.integer = -0x2000;
            wp->routine_2++;
        case 3:
            temp_v0                     = (uint16)wp->vel_xy_44.words.integer - 0x88;
            wp->vel_xy_44.words.integer = temp_v0;
            wp->position_fixed.v.y += (sint32)(temp_v0 << 0x10) >> 0xC;
            return;
    }
}

void st1b_em0a_00_main(STAGE_OBJ *wp)
{
    st1b_em0a_00_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A, id2 0x00.
void st1b_em0a_00_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_em0a_00_init(wp);
    }
    st1b_em0a_00_main(wp);
}
