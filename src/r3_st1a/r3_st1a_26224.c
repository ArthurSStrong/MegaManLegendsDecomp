#include "common.h"
#include "st1a.h"

void st1a_w50_31_move(ST1A_50 *wp)
{
    st1a_w50_31_tbl[wp->routine_0](wp, &Scene_work, &wp->rot_48);
    st1a_w50_31_matrix_set(wp, &wp->rot_48);
}

void st1a_w50_31_init(STAGE_FX *wp)
{
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->value_40 = 0x808080;
    if (wp->variant_3 == 0)
    {
        wp->value_38.words.integer = 0x100;
    }
    wp->routine_1 = 0;
    wp->routine_0++;
}

void st1a_w50_31_main(ST1A_50 *wp, STAGE_SCENE_WORK *scene, STCOM_SVECTOR *rot)
{
    st1a_w50_31_main_variant_tbl[wp->variant_3](wp, scene, rot);
}

void st1a_w50_31_main_variant_0(STAGE_FX *wp, STAGE_SCENE_WORK *scene)
{
    switch (wp->routine_1)
    {
        case 0:
            if (scene->u_8.b.sub_no == 0x19 && scene->frame_10 == 5)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            wp->value_38.half[1] -= 0x20;
            if (wp->value_38.half[1] == 0)
            {
                wp->routine_1++;
            }
            break;
        case 2:
            break;
    }
}

void st1a_w50_31_main_variant_1(STAGE_FX *wp, STAGE_SCENE_WORK *scene)
{
    switch (wp->routine_1)
    {
        case 0:
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 0x55)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            wp->value_38.half[1] += 8;
            if (wp->value_38.half[1] == 0x100)
            {
                wp->routine_1++;
            }
            break;
        case 2:
            break;
    }
}

void st1a_w50_31_matrix_set(ST1A_50 *wp, STCOM_SVECTOR *rot)
{
    STCOM_FIXED_VECTOR scale;

    STAGE_MATRIX_IDENTITY(wp->matrix_18.w);
    scale.x   = 0x1000;
    scale.y   = 0x1000;
    scale.z   = 0x1000;
    scale.pad = 0;
    ScaleMatrix(&wp->matrix_18.m, &scale);
    RotMatrixY(wp->angle_C << 6, &wp->matrix_18.m);
}

void st1a_door_move(STAGE_OBJ *wp)
{
    st1a_door_tbl[wp->routine_0](wp);
    st1a_door_matrix_set(wp);
    if (wp->u_E.b.byte_F != 0)
    {
        st1a_door_color_set(wp);
    }
}

void st1a_door_init(STAGE_OBJ *wp)
{
    st1a_door_init_tbl[wp->variant_3](wp);
}

void st1a_locked_door_0_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    if (Sce_flag_test(0x5A))
    {
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[0]), 0x10060200);
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[5]), 0x10060300);
        wp->routine_0 = 2;
        return;
    }
    st1a_door_setup(wp);
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->u_E.b.byte_F = 1;
    st1a_door_part_open(wp);
}

void st1a_locked_door_1_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    if (Sce_flag_test(0x5B))
    {
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[1]), 0x10060200);
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[6]), 0x10060300);
        wp->routine_0 = 2;
        return;
    }
    st1a_door_setup(wp);
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->u_E.b.byte_F = 1;
    st1a_door_part_open(wp);
}

void st1a_locked_door_2_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    if (Sce_flag_test(0x5C))
    {
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[2]), 0x10060200);
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[7]), 0x10060300);
        wp->routine_0 = 2;
        return;
    }
    st1a_door_setup(wp);
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->u_E.b.byte_F = 1;
    st1a_door_part_open(wp);
}

void st1a_auto_door_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    st1a_door_setup(wp);
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->u_E.b.byte_F = 1;
    st1a_door_part_open(wp);
}

void st1a_event_door_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    if (Sce_flag_test(0x56))
    {
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[4]), 0x10060100);
        Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[9]), 0x10060102);
        wp->routine_0 = 2;
        return;
    }
    wp->kind_2 = 0x2F;
    st1a_door_setup(wp);
    wp->kind_2       = 0x36;
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    wp->u_E.b.byte_F = 1;
    st1a_door_part_open(wp);
}

void st1a_door_part_init(ST1A_FX *wp)
{
    if (wp->owner_44->variant_3 == 4)
    {
        wp->kind_2 = 0x2F;
    }
    st1a_door_setup((STAGE_FX *)wp);
    wp->kind_2  = 0x36;
    wp->value_C = 1;
    wp->timer_D = 1;
    wp->type_F  = 0;
}

void st1a_scene_door_init(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    st1a_door_setup(wp);
    wp->u_C.b.byte_C = 2;
    wp->u_E.b.byte_F = 0;
    wp->u_C.b.byte_D = wp->variant_3 != 6;
}

void st1a_door_main(STAGE_OBJ *wp)
{
    st1a_door_main_tbl[wp->variant_3](wp);
}

// Variant 0, a locked door: when touched (Game_work +0x174 bit 0) shows message 0xB; with scene
// flag 0x5A set it opens (sounds 0x105/0x185) by swapping its two cells (st1a_door_cell_tbl).
void st1a_locked_door_0(STAGE_EV *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (ST1A_GAME_U32(0x174) & 1)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0xB);
                ST1A_GAME_U32(0x174) &= ~1;
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                if (Sce_flag_test(0x5A))
                {
                    wp->routine_1++;
                }
                else
                {
                    STAGE_PL_BYTE(0xBD) &= ~0x40;
                    wp->routine_1 = 0;
                }
            }
            break;
        case 3:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            if (--wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[0]), 0x10060200);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[0 + 5]), 0x10060300);
                STAGE_PL_BYTE(0xBD) &= ~0x40;
                wp->routine_0 = 2;
            }
            break;
    }
}

// Variant 1: the same door with message 0xF, scene flag 0x5B and bit 1.
void st1a_locked_door_1(STAGE_EV *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (ST1A_GAME_U32(0x174) & 2)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0xF);
                ST1A_GAME_U32(0x174) &= ~2;
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                if (Sce_flag_test(0x5B))
                {
                    wp->routine_1++;
                }
                else
                {
                    STAGE_PL_BYTE(0xBD) &= ~0x40;
                    wp->routine_1 = 0;
                }
            }
            break;
        case 3:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            if (--wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[1]), 0x10060200);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[1 + 5]), 0x10060300);
                STAGE_PL_BYTE(0xBD) &= ~0x40;
                wp->routine_0 = 2;
            }
            break;
    }
}

// Variant 2: the same door with message 0x11, scene flag 0x5C and bit 2.
void st1a_locked_door_2(STAGE_EV *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (ST1A_GAME_U32(0x174) & 4)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0x11);
                ST1A_GAME_U32(0x174) &= ~4;
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                if (Sce_flag_test(0x5C))
                {
                    wp->routine_1++;
                }
                else
                {
                    STAGE_PL_BYTE(0xBD) &= ~0x40;
                    wp->routine_1 = 0;
                }
            }
            break;
        case 3:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            if (--wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[2]), 0x10060200);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[2 + 5]), 0x10060300);
                STAGE_PL_BYTE(0xBD) &= ~0x40;
                wp->routine_0 = 2;
            }
            break;
    }
}

// Variant 3: opens when touched (bit 3) and closes again once the player is away (sounds
// 0x106/0x186).
void st1a_auto_door(STAGE_EV *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (ST1A_GAME_U32(0x174) & 8)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            wp->value_E--;
            if (wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[3]), 0x10060200);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[3 + 5]), 0x10060300);
                wp->routine_1++;
            }
            break;
        case 2:
            if (STCOM_ABS(Player_work.position.z - 0x500) > 0x200)
            {
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[3]), 0x63200);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[3 + 5]), 0x63300);
                wp->routine_1++;
            }
            break;
        case 3:
            if (wp->value_E == 0)
            {
                Sound_call(0x106, 0, 0);
            }
            if (++wp->value_E == 0x20)
            {
                Sound_call(0x186, 0, 0);
                wp->routine_1 = 0;
            }
            break;
    }
    if (wp->value_E == 0)
    {
        wp->flags_0 &= ~2;
    }
    else
    {
        wp->flags_0 |= 2;
    }
    ST1A_GAME_U32(0x174) &= ~8;
}

// Variant 4: when touched (bit 4) shows message 0x13; opens once Game_work +0x17C is 1.
void st1a_event_door(STAGE_EV *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (STAGE_GAME_U16(0x17C) == 1)
            {
                STAGE_GAME_U16(0x17C) = 0;
                wp->routine_1         = 3;
            }
            else if (ST1A_GAME_U32(0x174) & 0x10)
            {
                wp->routine_1 = 1;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0x13);
                ST1A_GAME_U32(0x174) &= ~0x10;
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_1++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                STAGE_PL_BYTE(0xBD) &= ~0x40;
                wp->routine_1 = 0;
            }
            break;
        case 3:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            if (--wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[4]), 0x10060100);
                Map_obj_model_swap(Scr_cell_get(&st1a_door_cell_tbl[4 + 5]), 0x10060102);
                wp->routine_0 = 2;
            }
            break;
    }
}

void st1a_door_part(ST1A_FOLLOWER *wp)
{
    ST1A_FOLLOWER *owner;

    owner         = wp->owner_44;
    wp->routine_0 = owner->routine_0;
    wp->value_E   = owner->value_E;
    wp->value_40  = owner->value_40;
    if (wp->value_E == 0)
    {
        wp->flags_0 &= ~2;
    }
    else
    {
        wp->flags_0 |= 2;
    }
}

void st1a_scene_door(STAGE_FX *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (STAGE_SCENE_BYTE(9) == 0x21 && Scene_work.frame_10 == 0)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (--wp->frame_E == 0)
            {
                wp->routine_1++;
            }
            break;
        case 2:
            break;
    }
}

void st1a_door_close(STAGE_50 *wp)
{
    Close_WORK_50(wp);
}

void st1a_door_matrix_set(ST1A_50 *wp)
{
    STCOM_FIXED_VECTOR scale;

    STAGE_MATRIX_IDENTITY(wp->matrix_18.w);
    scale.x   = wp->value_E << 7;
    scale.y   = 0x1000;
    scale.z   = 0x1000;
    scale.pad = 0;
    ScaleMatrix(&wp->matrix_18.m, &scale);
    RotMatrixY((wp->value_D != 0) << 11, &wp->matrix_18.m);
}

void st1a_door_setup(STAGE_FX *wp)
{
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->value_40  = 0x808080;
    wp->frame_E   = 0x20;
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

void st1a_door_part_open(ST1A_50 *wp)
{
    ST1A_50 *child;

    child = (ST1A_50 *)Open_WORK_50();
    if (child != NULL)
    {
        child->flags_0   = 1;
        child->kind_2    = 0x36;
        child->variant_3 = 5;
        if (wp->variant_3 != 4)
        {
            child->pos_38.x = wp->pos_38.x + 0x300;
        }
        else
        {
            child->pos_38.x = wp->pos_38.x + 0x200;
        }
        child->pos_38.y = wp->pos_38.y;
        child->pos_38.z = wp->pos_38.z;
        child->link_44  = wp;
        wp->link_44     = child;
    }
}

void st1a_door_color_set(ST1A_50 *wp)
{
    STCOM_SVECTOR sxy_player;
    STCOM_SVECTOR sxy_edge;
    STCOM_SVECTOR sxy_pos;
    STCOM_SVECTOR edge;
    STCOM_FIXED_VECTOR out;
    STCOM_FIXED_VECTOR player;
    STCOM_FIXED_VECTOR a;
    STCOM_FIXED_VECTOR b;
    STAGE_MATRIX m;
    sint32 edge_x;

    edge_x = 0x200;
    if (wp->variant_3 != 4)
    {
        edge_x = 0x300;
    }
    edge.x = edge_x;
    edge.y = 0;
    edge.z = 0;
    m.w[0] = 0x1000;
    m.w[1] = 0;
    m.w[2] = 0x1000;
    m.w[3] = 0;
    m.w[4] = 0x1000;
    RotMatrixY((wp->value_D != 0) << 11, &m.m);
    ApplyMatrix(&m.m, &edge, &out);
    edge.x = out.x += wp->pos_38.x;
    edge.y = out.y += wp->pos_38.y;
    edge.z = out.z += wp->pos_38.z;
    STCOM_GTE_SET_MATRIX(0x1F800008);
    STCOM_GTE_LDV0(&Player_work.position);
    STCOM_GTE_RTV0TR();
    STCOM_GTE_STLVNL(&player);
    STCOM_GTE_RTPS();
    STCOM_GTE_STSXY(&sxy_player);
    STCOM_GTE_LDV0(&edge);
    STCOM_GTE_RTV0TR();
    STCOM_GTE_STLVNL(&a);
    STCOM_GTE_RTPS();
    STCOM_GTE_STSXY(&sxy_edge);
    STCOM_GTE_LDV0(&wp->pos_38);
    STCOM_GTE_RTV0TR();
    STCOM_GTE_STLVNL(&b);
    STCOM_GTE_RTPS();
    STCOM_GTE_STSXY(&sxy_pos);
    if (b.x != a.x && (b.z - a.z) * (player.x - a.x) / (b.x - a.x) + a.z < player.z &&
        ((sxy_player.x < sxy_edge.x && sxy_pos.x < sxy_player.x) ||
         (sxy_edge.x < sxy_player.x && sxy_player.x < sxy_pos.x)))
    {
        wp->color_40 = 0x2404040;
        return;
    }
    wp->color_40 = 0x808080;
}

void st1a_w50_37_move(STAGE_OBJ *wp)
{
    st1a_w50_37_tbl[wp->routine_0](wp);
    st1a_w50_37_matrix_set(wp);
}

void st1a_w50_37_init(STAGE_OBJ *wp)
{
    st1a_w50_37_init_variant_tbl[wp->variant_3](wp);
}

void st1a_w50_37_init_variant_0(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    st1a_w50_37_setup(wp);
    wp->u_C.b.byte_C = 0;
    wp->u_C.b.byte_D = 0;
    st1a_w50_37_open_1(wp);
}

void st1a_w50_37_init_variant_1(STAGE_OBJ *wp)
{
    st1a_w50_37_setup(wp);
    wp->u_C.b.byte_C = 1;
    wp->u_C.b.byte_D = 1;
}

#ifdef __wasm32__
void st1a_w50_37_open_3(ST1A_50 *wp);
#endif

void st1a_w50_37_init_variant_2(STAGE_OBJ50 *wp)
{
    STAGE_OBJ50 *ep;
    sint8 i;

    if (Sce_flag_test(0x57) || Sce_flag_test(0x58) || Sce_flag_test(0x6C))
    {
        wp->routine_0 = 2;
        return;
    }
    wp->value_44  = 0;
    wp->kind_2    = 0x16;
    wp->variant_3 = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->kind_2    = 0x37;
    wp->variant_3 = 2;
    wp->color_40  = 0x2808080;
    st1a_w50_37_open_3(wp);
    for (i = 0; i < 12; i++)
    {
        ep = (STAGE_OBJ50 *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->kind_2    = 0x18;
            ep->variant_3 = 1;
            ep->u_C.b.lo  = wp->index_1;
        }
    }
    wp->value_48  = 0;
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

void st1a_w50_37_init_variant_3(STAGE_OBJ *wp)
{
    wp->kind_2    = 0x16;
    wp->variant_3 = 1;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->kind_2                  = 0x37;
    wp->variant_3               = 3;
    wp->position_fixed_prev.pad = 0x2C808080;
    wp->vel_z_48.value          = 0;
    wp->routine_0               = 1;
    wp->routine_1               = 0;
    wp->routine_2               = 0;
    wp->routine_3               = 0;
}

void st1a_w50_37_init_variant_4(STAGE_OBJ *wp)
{
    st1a_w50_37_setup(wp);
    wp->u_C.b.byte_C = 2;
    wp->u_C.b.byte_D = wp->variant_3 != 4;
}

void st1a_w50_37_main(STAGE_OBJ *wp)
{
    st1a_w50_37_main_variant_tbl[wp->variant_3](wp);
}

void st1a_w50_37_main_variant_0(STAGE_EV *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            if (Sce_flag_test(0x57))
            {
                wp->routine_1 = 0xFF;
            }
            else
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (ST1A_GAME_U32(0x174) & 0x20)
            {
                ST1A_GAME_U32(0x174) &= ~0x20;
                wp->routine_1++;
            }
            break;
        case 2:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_1++;
            }
            break;
        case 3:
            pl->routine_1++;
            wp->routine_1++;
            break;
        case 4:
            Pl_demo_pad[0] = 0;
            pl->flags_bd |= 0x20;
            wp->routine_1++;
            break;
        case 5:
            if (wp->value_E == 0x20)
            {
                Sound_call(0x105, 0, 0);
            }
            if (--wp->value_E == 0)
            {
                Sound_call(0x185, 0, 0);
                Map_obj_model_swap(Scr_cell_get(&st1a_w50_37_gate_cells[0]), 0x10060400);
                Map_obj_model_swap(Scr_cell_get(&st1a_w50_37_gate_cells[1]), 0x10060500);
                wp->value_F = 0;
                if (pl->rotation.y < 0x800)
                {
                    wp->routine_1 = 6;
                }
                else if (pl->rotation.y <= 0x800)
                {
                    wp->routine_1 = 8;
                }
                else
                {
                    wp->routine_1 = 7;
                }
            }
            break;
        case 6:
            if ((pl->rotation.y & 0xFFF) > 0x800)
            {
                Pl_demo_pad[0] = 0;
                pl->flags_bd   |= 0x10;
                pl->pos_438     = pl->position;
                pl->fixed_428   = pl->position_fixed;
                pl->rot_saved_y = 0x800;
                pl->rot_saved_x = 0;
                pl->rot_saved_z = 0;
                wp->routine_1   = 8;
            }
            else
            {
                Pl_demo_pad[0] = ST1A_PL_U16(pl, 0x12A);
            }
            break;
        case 7:
            if ((pl->rotation.y & 0xFFF) < 0x800)
            {
                Pl_demo_pad[0] = 0;
                pl->flags_bd   |= 0x10;
                pl->pos_438     = pl->position;
                pl->fixed_428   = pl->position_fixed;
                pl->rot_saved_y = 0x800;
                pl->rot_saved_x = 0;
                pl->rot_saved_z = 0;
                wp->routine_1   = 8;
            }
            else
            {
                Pl_demo_pad[0] = ST1A_PL_U16(pl, 0x128);
            }
            break;
        case 8:
            Sound_fade_start(0x10);
            wp->routine_1++;
            // fall through
        case 9:
            Pl_demo_pad[0] = pl->key_forward;
            if (pl->position.z > 0x300)
            {
                Pl_demo_pad[0] = 0;
                wp->routine_1++;
            }
            break;
        case 10:
            Pl_demo_pad[0] = 0;
            if (++wp->value_F == 0xF)
            {
                wp->value_E = 0x20;
                Map_obj_model_swap(Scr_cell_get(&st1a_w50_37_gate_cells[0]), 0x60400);
                Map_obj_model_swap(Scr_cell_get(&st1a_w50_37_gate_cells[1]), 0x60500);
                wp->routine_1++;
            }
            break;
        case 11:
            if (Sound_fade_flags == 0)
            {
                Sce_flag_on(0x57);
                wp->routine_1 = 0xFF;
            }
            break;
    }
}

void st1a_w50_37_main_variant_1(ST1A_FOLLOWER *wp)
{
    wp->routine_0 = wp->owner_44->routine_0;
    wp->value_E   = wp->owner_44->value_E;
    if (wp->value_E == 0)
    {
        wp->flags_0 &= ~2;
    }
    else
    {
        wp->flags_0 |= 2;
    }
}

void st1a_w50_37_main_variant_2(STAGE_OBJ *wp)
{
    wp->vel_z_48.value = (wp->vel_z_48.value + 8) & 0xFFF;
}

void st1a_w50_37_main_variant_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    child        = wp->child_44;
    wp->child_48 = child->vel_z_48.value;
}

void st1a_obj_nop_27f14(void)
{
}

void st1a_w50_37_close(STAGE_50 *wp)
{
    Close_WORK_50(wp);
}

void st1a_w50_37_matrix_set(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[3] = 0;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    if (wp->variant_3 == 2 || wp->variant_3 == 3)
    {
        scale.x = scale.y = scale.z = 0x600;
        scale.pad                   = 0;
        ScaleMatrix(&wp->matrix.m, &scale);
        RotMatrixY(wp->value_48, &wp->matrix.m);
    }
    else
    {
        scale.x   = wp->value_E << 7;
        scale.y   = 0x1000;
        scale.z   = 0x1000;
        scale.pad = 0;
        ScaleMatrix(&wp->matrix.m, &scale);
        RotMatrixY((wp->u_C.b.hi != 0) << 11, &wp->matrix.m);
    }
}

// Same code as st1a_door_setup.
void st1a_w50_37_setup(STAGE_FX *wp)
{
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->value_40  = 0x808080;
    wp->frame_E   = 0x20;
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

void st1a_w50_37_open_1(ST1A_50 *wp)
{
    ST1A_50 *child;

    child = (ST1A_50 *)Open_WORK_50();
    if (child != NULL)
    {
        child->flags_0   = 1;
        child->kind_2    = 0x37;
        child->variant_3 = 1;
        child->pos_38.x  = wp->pos_38.x + 0x400;
        child->pos_38.y  = wp->pos_38.y;
        child->pos_38.z  = wp->pos_38.z;
        child->link_44   = wp;
        wp->link_44      = child;
    }
}

void st1a_w50_37_open_3(ST1A_50 *wp)
{
    ST1A_50 *child;

    child = (ST1A_50 *)Open_WORK_50();
    if (child != NULL)
    {
        child->flags_0   = 1;
        child->kind_2    = 0x37;
        child->variant_3 = 3;
        child->pos_38.x  = wp->pos_38.x;
        child->pos_38.y  = wp->pos_38.y;
        child->pos_38.z  = wp->pos_38.z;
        child->link_44   = wp;
        wp->link_44      = child;
    }
}

void st1a_w50_3a_move(ST1A_50 *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR scale;

    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 6;
            Model_work_init(wp, &wp->variant_3);
            wp->color_40 = 0x808080;
            wp->routine_0++;
            // fall through
        case 1:
            rot.x = 0;
            rot.y = 0;
            rot.z = 0;
            RotMatrixYXZ(&rot, &wp->matrix_18.m);
            scale.x = 0x1000;
            scale.y = 0x1000;
            scale.z = 0x1000;
            ScaleMatrix(&wp->matrix_18.m, &scale);
            break;
    }
}

void st1a_w50_3b_move(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale = {0x2000, 0x2000, 0x2000, 0};

    st1a_w50_3b_tbl[wp->routine_0](wp);
    if (wp->u_C.b.lo == -1)
    {
        if ((wp->value_E & 3) == 0)
        {
            wp->u_C.b.hi += wp->u_C.b.lo;
        }
        wp->value_E++;
    }
    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[3] = 0;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    wp->pos_38.y += wp->u_C.b.hi;
    ScaleMatrix(&wp->matrix.m, &scale);
    RotMatrixY(0x800, &wp->matrix.m);
}

void st1a_w50_3b_init(STAGE_FX *wp)
{
    wp->kind_2 = 0x29;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->value_C   = 0;
    wp->kind_2    = 0x3B;
    wp->value_40  = 0x808080;
    wp->timer_D   = 4;
    wp->frame_E   = 0;
    wp->type_F    = 0;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_0++;
}

void st1a_w50_3b_main(STAGE_OBJ *wp)
{
    st1a_w50_3b_main_tbl[wp->routine_1](wp, &Scene_work);
}

void st1a_w50_3b_main_0(STAGE_OBJ *wp)
{
    sint8 temp_v1;

    temp_v1 = wp->u_E.b.byte_F;
    if (temp_v1 == 0x66)
    {
        wp->u_E.b.byte_E = 0;
        wp->u_C.b.byte_C = -1;
    }
    else if (temp_v1 == 0x76)
    {
        wp->u_C.b.byte_C = 0;
        wp->u_C.b.byte_D = 0;
        wp->routine_2    = 0;
        wp->routine_1++;
    }
    wp->u_E.b.byte_F++;
}

void st1a_w50_3b_main_1(STAGE_FX *wp, STAGE_SCENE_WORK *scene)
{
    switch (wp->routine_2)
    {
        case 0:
            if (scene->u_8.b.sub_no == 0xF && scene->frame_10 == 0x258)
            {
                wp->frame_E = 0;
                wp->value_C = -1;
                wp->timer_D = 0;
                wp->routine_2++;
            }
            break;
        case 1:
            if (scene->frame_10 == 0x268)
            {
                wp->value_C = 0;
                wp->routine_2++;
            }
            break;
        case 2:
            break;
    }
}
