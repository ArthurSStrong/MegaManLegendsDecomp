#include "common.h"
#include "st1d.h"

void st1d_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st1d_em_kind_tbl;
    STAGE_TABLE_5A4      = st1d_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st1d_shl_kind_tbl;
    STAGE_TABLE_48       = st1d_w48_kind_tbl;
    STAGE_TABLE_24       = st1d_eve_kind_tbl;
    STAGE_TABLE_50       = st1d_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

#ifdef __wasm32__
void st1d_room_reset(void);
#endif

// Sets up the current room: map, spawns.
void st1d_room_init(void)
{
    void *spawn;
    sint16 *cells;
    Map_layer_set(st1d_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_PL_BYTE(0x44E)      = 1;
    spawn                     = st1d_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st1d_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st1d_room_shade_tbl[st1d_room_shade_idx[Game_work.area_no]],
                 st1d_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st1d_room_reset();
}

// Resets the room script's routines.
void st1d_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st1d_room_script(void)
{
    st1d_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st1d_room0_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x66))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_exit_lock(0, 1, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x616))
            {
                Sce_exit_lock(0, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1d_room1_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x67))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_exit_lock(0, 1, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x617))
            {
                Sce_exit_lock(0, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1d_room2_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x68))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_exit_lock(0, 1, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x618))
            {
                Sce_exit_lock(0, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1d_script_nop(void)
{
}

void st1d_script_nop_67c(void)
{
}

void st1d_script_nop_684(void)
{
}

void st1d_w5a4_14_move(ST1D_VIEW *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->u_15C.h[1]          = 0x4210;
    wp->random_432          = rand();
    st1d_w5a4_14_tbl[wp->routine_0](wp);
}

void st1d_w5a4_14_init(ST1D_VIEW *wp)
{
    STAGE_OBJ *obj;
    sint16 life;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158  = 0x02000200;
    wp->u_15C.w[0] = 0x200;
    wp->routine_0  = 1;
    wp->anim_AC    = 0;
    EM_Char_Set(wp, 0, 0);
    wp->u_15C.h[1] = 0x4210;
    wp->box_78     = NULL;
    life           =
        (Work_5A4_param_tbl[wp->kind_2]->life_8 << 6) + (Em_param_tbl[0x48]->life_8 << 7);
    wp->life_6E      = life;
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    wp->u_70.b[3]    = Work_5A4_param_tbl[wp->kind_2]->power_A;
    wp->flags_C |= 2;
    wp->value_D        = -1;
    wp->value_E        = -1;
    wp->value_42E      = 0x3C;
    wp->partner_id_43A = 0xFF;
    wp->value_43C      = 7;
    wp->u_44.h[0]      = 0xC;
    wp->timer_42C      = 0;
    wp->value_43B      = 0;
    wp->value_422      = 0;
    wp->node_no_438    = 0;
    wp->radius_42A     = 0xA00;
    wp->node_no_438    = 0; // stored twice
    wp->u_64.h[0]      = 0;
    obj                = Open_EM_WORK();
    if (obj != NULL)
    {
        wp->child_id_439        = obj->work_id_1;
        obj->flags_0            = 1;
        obj->kind_2             = 0x59;
        obj->variant_3          = 0;
        obj->value_4            = 0;
        obj->reserved05         = 0;
        obj->rotation.y         = wp->rotation.y;
        obj->u_C.b.byte_C       = wp->work_id_1;
        obj->u_C.b.byte_D       = 0;
        obj->u_E.b.byte_E       = 0;
        obj->u_E.b.byte_F       = 0;
        obj->position           = wp->position;
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
    }
    Gauge_open(wp, 0, 0, 0x51, 0x2C580048);
    wp->hit_3F8    = 0;
    wp->u_400.w[0] = 0;
    wp->hit_408    = 0;
    wp->hit_410    = 0;
}

void st1d_w5a4_14_main(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *child;
    sint32 damage;
    STCOM_SVECTOR unused; // retail's frame has room for it

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (!(wp->flags_C & 2))
    {
        damage = wp->u_400.w[0];
        if (wp->u_400.h[0] != 0)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E < 0)
            {
                wp->value_43B = 2;
                wp->routine_2 = 0;
                wp->timer_42C = 0x3C;
            }
            else
            {
                wp->stagger_434 += damage;
                if (wp->stagger_434 >= Work_5A4_param_tbl[wp->kind_2]->limit_9)
                {
                    wp->stagger_434 = 0;
                    wp->flags_C |= 0x40;
                    Sound_call2(0xA2, &wp->position);
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
            wp->u_15C.h[1] = 0x7FFF;
        }
        else
        {
            if (wp->hit_3F8 & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
            if (wp->hit_408 & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
            if (wp->hit_410 & 0xFFFFFF)
            {
                Sound_call2(0xA3, &wp->position);
            }
        }
    }
    else if (wp->value_F != 0)
    {
        wp->u_15C.h[1] = 0x7FFF;
        wp->value_F--;
    }
    else
    {
        if (wp->u_400.w[0] & 0xFFFFFF)
        {
            Sound_call2(0xA3, &wp->position);
        }
        if (wp->hit_3F8 & 0xFFFFFF)
        {
            Sound_call2(0xA3, &wp->position);
        }
        if (wp->hit_408 & 0xFFFFFF)
        {
            Sound_call2(0xA3, &wp->position);
        }
        if (wp->hit_410 & 0xFFFFFF)
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    if (spark->routine_5B != 2 && (wp->flags_C & 0x40))
    {
        spark->routine_5B = 1;
    }
    st1d_w5a4_14_action_tbl[spark->routine_5B](wp);
    if (spark->routine_5B != 2)
    {
        child           = Obj_id_work(spark->child_59);
        child->rotation = wp->rotation;
        child->position = wp->position;
        spark->pos_10.x = wp->vec_180[0].x;
        spark->pos_10.y = wp->vec_180[0].y + 0x28;
        spark->pos_10.z = wp->vec_180[0].z;
        spark->pos_0.x  = spark->pos_10.x << 16;
        spark->pos_0.y  = spark->pos_10.y << 16;
        spark->pos_0.z  = spark->pos_10.z << 16;
        Obj_pos_move(&spark->pos_10, &spark->pos_0, wp->rotation.y & 0xFFF, -0x320, 0, 0);
        Set_Atari(&spark->pos_10, 0xC8, 0, 0x8000, wp->work_id_1, &spark->hit_18[0],
                      wp->u_70.b[3] | 0x04080000, 0, 0x80);
        spark->pos_10.x = wp->joint_x_1E0;
        spark->pos_10.y = wp->joint_y_1E2 + 0x78;
        spark->pos_10.z = wp->joint_z_1E4;
        spark->pos_0.x  = spark->pos_10.x << 16;
        spark->pos_0.y  = spark->pos_10.y << 16;
        spark->pos_0.z  = spark->pos_10.z << 16;
        Obj_pos_move(&spark->pos_10, &spark->pos_0, wp->rotation.y & 0xFFF, -0xB40, 0, 0x820);
        Set_Atari(&spark->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &spark->hit_18[2],
                      wp->u_70.b[3] | 0x04080000, 0, 0x80);
        spark->pos_10.x = wp->joint_x_1E0;
        spark->pos_10.y = wp->joint_y_1E2 + 0x78;
        spark->pos_10.z = wp->joint_z_1E4;
        spark->pos_0.x  = spark->pos_10.x << 16;
        spark->pos_0.y  = spark->pos_10.y << 16;
        spark->pos_0.z  = spark->pos_10.z << 16;
        Obj_pos_move(&spark->pos_10, &spark->pos_0, wp->rotation.y & 0xFFF, -0xB40, 0, -0x820);
        Set_Atari(&spark->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &spark->hit_18[3],
                      wp->u_70.b[3] | 0x04080000, 0, 0x80);
        spark->pos_10.x = wp->joint_x_1E0;
        spark->pos_10.y = wp->joint_y_1E2 + 0x78;
        spark->pos_10.z = wp->joint_z_1E4;
        spark->pos_0.x  = spark->pos_10.x << 16;
        spark->pos_0.y  = spark->pos_10.y << 16;
        spark->pos_0.z  = spark->pos_10.z << 16;
        Obj_pos_move(&spark->pos_10, &spark->pos_0, wp->rotation.y & 0xFFF, -0xB40, 0, 0);
        Set_Atari(&spark->pos_10, 0x46, 0, 0x8000, wp->work_id_1, &spark->hit_18[1],
                      wp->u_70.b[3] | 0x04080000, 0, 0);
        if (!(wp->flags_C & 1) && (wp->step_flag_A6 & 2))
        {
            Sound_call2(0x1C3, &wp->position);
        }
    }
    EM_Char_Move(wp);
    spark->hit_18[0].hit = 0;
    spark->hit_18[1].hit = 0;
    spark->hit_18[2].hit = 0;
    spark->hit_18[3].hit = 0;
}

void st1d_w5a4_14_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st1d_w5a4_14_action_0(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    sint8 count37;
    sint8 count3;
    sint8 i;

    spark   = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    count37 = 0;
    count3  = 0;
    for (i = 0; i < 16; i++)
    {
        if (Em_work_tbl[i].flags_0 != 0)
        {
            if (Em_work_tbl[i].kind_2 == 0x37)
            {
                count37++;
            }
            if (Em_work_tbl[i].kind_2 == 3)
            {
                count3++;
            }
        }
    }
    if (spark->count_4E == 0x3C)
    {
        wp->flags_C |= 1;
        st1d_w5a4_14_spawn_tbl[wp->routine_2](wp);
        return;
    }
    st1d_w5a4_14_path_tbl[wp->routine_1](wp);
    if (wp->value_D < 0)
    {
        spark->limit_5C = 9;
    }
    else if (wp->value_E < 0)
    {
        spark->limit_5C = 8;
    }
    if (count37 + count3 < spark->limit_5C)
    {
        spark->count_4E++;
    }
}

void st1d_w5a4_14_action_1(STAGE_OBJ *wp)
{
    st1d_w5a4_14_action_1_tbl[wp->routine_3](wp);
}

void st1d_w5a4_14_path_run(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *child;

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (!(wp->flags_C & 1))
    {
        child = Obj_id_work(wp->child_id_439);
        Obj_pos_set(wp, wp->u_44.h[0] * 16, 0, 0);
        if (wp->timer_42C == 0x140)
        {
            wp->timer_42C  = 0;
            child->anim_AC = 0;
            EM_Char_Set(child, 0, 0);
        }
        else if ((uint16)(wp->timer_42C - 0x100) < 0x40)
        {
            wp->timer_42C++;
        }
        if (wp->u_64.h[0] == 0)
        {
            if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 2)
            {
                if (wp->position.z >= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    if (spark->rand_52.h & 1)
                    {
                        spark->node_58 = 8;
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58++;
                        wp->u_64.h[0] = 1;
                        wp->routine_1++;
                        spark->angle_48 = 0x400;
                        child->anim_AC  = 4;
                        EM_Char_Set(child, 4, 0);
                    }
                    else
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58++;
                        wp->routine_1++;
                        spark->angle_48 = 0xC00;
                        child->anim_AC  = 1;
                        EM_Char_Set(child, 1, 0);
                    }
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 0)
            {
                if (wp->position.x >= st1d_w5a4_14_node_tbl[spark->node_58].x)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58++;
                    wp->routine_1++;
                    spark->angle_48 = 0;
                    child->anim_AC  = 1;
                    EM_Char_Set(child, 1, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 3)
            {
                if (wp->position.z <= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58++;
                    wp->routine_1++;
                    spark->angle_48 = 0x400;
                    child->anim_AC  = 1;
                    EM_Char_Set(child, 1, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 1 &&
                     wp->position.x <= st1d_w5a4_14_node_tbl[spark->node_58].x)
            {
                if (spark->rand_52.h & 1)
                {
                    spark->node_58 = 0xD;
                    return;
                }
                st1d_w5a4_14_turn_start(wp);
                spark->node_58++;
                wp->routine_1++;
                spark->angle_48 = 0x800;
                child->anim_AC  = 1;
                EM_Char_Set(child, 1, 0);
            }
            else
            {
                if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 7)
                {
                    if (wp->position.x <= st1d_w5a4_14_node_tbl[spark->node_58].x)
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58--;
                        wp->routine_1++;
                        spark->angle_48 = 0x800;
                        child->anim_AC  = 1;
                        EM_Char_Set(child, 1, 0);
                    }
                }
                else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 4)
                {
                    if (wp->position.z >= st1d_w5a4_14_node_tbl[spark->node_58].z)
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58--;
                        wp->routine_1++;
                        spark->angle_48 = 0xC00;
                        child->anim_AC  = 1;
                        EM_Char_Set(child, 1, 0);
                    }
                }
                else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 6)
                {
                    if (wp->position.x >= st1d_w5a4_14_node_tbl[spark->node_58].x)
                    {
                        if (spark->rand_52.h & 1)
                        {
                            st1d_w5a4_14_turn_start(wp);
                            spark->node_58--;
                            wp->routine_1++;
                            spark->angle_48 = 0;
                            child->anim_AC  = 1;
                            EM_Char_Set(child, 1, 0);
                        }
                        else
                        {
                            spark->node_58 = 2;
                        }
                    }
                }
                else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 5)
                {
                    if (wp->position.z <= st1d_w5a4_14_node_tbl[spark->node_58].z)
                    {
                        if (spark->rand_52.h & 1)
                        {
                            spark->node_58 = 7;
                            st1d_w5a4_14_turn_start(wp);
                            spark->node_58--;
                            wp->u_64.h[0] = 1;
                            wp->routine_1++;
                            spark->angle_48 = 0xC00;
                            child->anim_AC  = 4;
                            EM_Char_Set(child, 4, 0);
                        }
                        else
                        {
                            st1d_w5a4_14_turn_start(wp);
                            spark->node_58--;
                            wp->routine_1++;
                            spark->angle_48 = 0x400;
                            child->anim_AC  = 1;
                            EM_Char_Set(child, 1, 0);
                        }
                    }
                }
            }
        }
        else
        {
            spark->turn_46 = -0xF;
            if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 1)
            {
                if (wp->position.z <= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    if (spark->rand_52.h & 1)
                    {
                        spark->node_58 = 0xF;
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58--;
                        wp->u_64.h[0] = 0;
                        wp->routine_1++;
                        spark->angle_48 = 0x400;
                        child->anim_AC  = 1;
                        EM_Char_Set(child, 1, 0);
                    }
                    else
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58--;
                        wp->routine_1++;
                        spark->angle_48 = 0xC00;
                        child->anim_AC  = 4;
                        EM_Char_Set(child, 4, 0);
                    }
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 3)
            {
                if (wp->position.x >= st1d_w5a4_14_node_tbl[spark->node_58].x)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58--;
                    wp->routine_1++;
                    spark->angle_48 = 0x800;
                    child->anim_AC  = 4;
                    EM_Char_Set(child, 4, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 0)
            {
                if (wp->position.z >= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58--;
                    wp->routine_1++;
                    spark->angle_48 = 0x400;
                    child->anim_AC  = 4;
                    EM_Char_Set(child, 4, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 2)
            {
                if (wp->position.x <= st1d_w5a4_14_node_tbl[spark->node_58].x)
                {
                    if (spark->rand_52.h & 1)
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58--;
                        wp->routine_1++;
                        spark->angle_48 = 0;
                        child->anim_AC  = 4;
                        EM_Char_Set(child, 4, 0);
                    }
                    else
                    {
                        spark->node_58 = 0xA;
                    }
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 4)
            {
                if (wp->position.x <= st1d_w5a4_14_node_tbl[spark->node_58].x)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58++;
                    wp->routine_1++;
                    spark->angle_48 = 0;
                    child->anim_AC  = 4;
                    EM_Char_Set(child, 4, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 7)
            {
                if (wp->position.z <= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    st1d_w5a4_14_turn_start(wp);
                    spark->node_58++;
                    wp->routine_1++;
                    spark->angle_48 = 0xC00;
                    child->anim_AC  = 4;
                    EM_Char_Set(child, 4, 0);
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 5)
            {
                if (wp->position.x >= st1d_w5a4_14_node_tbl[spark->node_58].x)
                {
                    if (spark->rand_52.h & 1)
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58++;
                        wp->routine_1++;
                        spark->angle_48 = 0x800;
                        child->anim_AC  = 4;
                        EM_Char_Set(child, 4, 0);
                    }
                    else
                    {
                        spark->node_58 = 5;
                    }
                }
            }
            else if (st1d_w5a4_14_node_tbl[spark->node_58].kind_8 == 6)
            {
                if (wp->position.z >= st1d_w5a4_14_node_tbl[spark->node_58].z)
                {
                    if (spark->rand_52.h & 1)
                    {
                        spark->node_58 = 0;
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58++;
                        wp->u_64.h[0] = 0;
                        wp->routine_1++;
                        spark->angle_48 = 0xC00;
                        child->anim_AC  = 1;
                        EM_Char_Set(child, 1, 0);
                    }
                    else
                    {
                        st1d_w5a4_14_turn_start(wp);
                        spark->node_58++;
                        wp->routine_1++;
                        spark->angle_48 = 0x400;
                        child->anim_AC  = 4;
                        EM_Char_Set(child, 4, 0);
                    }
                }
            }
        }
    }
}

void st1d_w5a4_14_path_turn(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *child;
    uint8 dir;

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (!(wp->flags_C & 1))
    {
        child = Obj_id_work(wp->child_id_439);
        if (wp->u_64.h[0] == 0)
        {
            wp->spin_426 = 4;
        }
        else
        {
            *(sint16 *)&wp->spin_426 = -4; // a signed store (addiu)
        }
        spark->angle_48 = (spark->angle_48 + spark->turn_46) & 0xFFF;
        spark->timer_4C++;
        if (spark->timer_4C == 0x40)
        {
            if (wp->u_64.h[0] == 0)
            {
                child->anim_AC = 2;
            }
            else
            {
                child->anim_AC = 5;
            }
            EM_Char_Set(child, child->anim_AC, 0);
        }
        else if (spark->timer_4C == 0x100)
        {
            if (wp->u_64.h[0] == 0)
            {
                child->anim_AC = 3;
            }
            else
            {
                child->anim_AC = 6;
            }
            EM_Char_Set(child, child->anim_AC, 0);
        }
        if (wp->u_64.h[0] == 0)
        {
            dir = st1d_w5a4_14_node_tbl[spark->node_58].kind_8;
            if (dir == 2)
            {
                if (spark->angle_48 < 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0xC00;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 0)
            {
                if (spark->angle_48 >= 0x400)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 3)
            {
                if (spark->angle_48 >= 0x800)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0x400;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 1)
            {
                if (spark->angle_48 > 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58 = 0;
                    wp->rotation.y = 0x800;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 7)
            {
                if (spark->angle_48 > 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0x800;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 4)
            {
                if (spark->angle_48 < 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0xC00;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 6)
            {
                if (spark->angle_48 > 0x400)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58 = 0xF;
                    wp->rotation.y = 0;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 5)
            {
                if (spark->angle_48 > 0x800)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0x400;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
        }
        else
        {
            dir = st1d_w5a4_14_node_tbl[spark->node_58].kind_8;
            if (dir == 1)
            {
                if (spark->angle_48 < 0x800)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0xC00;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 3)
            {
                if (spark->angle_48 < 0x400)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0x800;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 0)
            {
                if (spark->angle_48 > 0x400)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58--;
                    wp->rotation.y = 0x400;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 2)
            {
                if (spark->angle_48 < 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58 = 7;
                    wp->rotation.y = 0;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 4)
            {
                if (spark->angle_48 < 0xC00)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 7)
            {
                if (spark->angle_48 < 0x800)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0xC00;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 5)
            {
                if (spark->angle_48 < 0x400)
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58 = 8;
                    wp->rotation.y = 0x800;
                    wp->routine_1--;
                }
                else
                {
                    st1d_w5a4_14_turn_step(wp);
                }
            }
            else if (dir == 6)
            {
                if (spark->angle_48 <= 0x400)
                {
                    st1d_w5a4_14_turn_step(wp);
                }
                else
                {
                    st1d_w5a4_14_node_snap(wp);
                    spark->node_58++;
                    wp->rotation.y = 0x400;
                    wp->routine_1--;
                }
            }
        }
    }
}

void st1d_w5a4_14_spawn_0(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *obj;

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (wp->value_D < 0 && wp->value_E < 0)
    {
        wp->anim_AC        = 5;
        wp->partner_id_43A = 0xFF;
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        wp->anim_AC = 0;
        EM_Char_Set(wp, 0, 0);
        if (wp->value_E > 0)
        {
            spark->partner_5A = wp->value_E;
            obj               = Obj_id_work(wp->value_E);
            obj->u_E.b.byte_E |= 8;
            obj = Obj_id_work(wp->value_D);
            obj->u_E.b.byte_E |= 4;
        }
        else
        {
            spark->partner_5A = wp->value_D;
            obj               = Obj_id_work(wp->value_D);
            obj->u_E.b.byte_E |= 8;
        }
    }
    wp->routine_2++;
}

void st1d_w5a4_14_spawn_1(ST1D_VIEW *wp)
{
    ST1D_VIEW *obj;

    if (wp->partner_id_43A == 0xFF)
    {
        if (wp->step_flag_A6 & 4)
        {
            Sound_call2(0x1C4, &wp->position);
        }
        if (wp->step_flag_A6 & 1)
        {
            wp->flags_C &= ~2;
        }
        if (wp->step_ctl_A7 == -1)
        {
            wp->anim_AC = 6;
            wp->routine_2++;
            EM_Char_Set(wp, 6, 0);
        }
    }
    else if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
    {
        obj = (ST1D_VIEW *)Obj_id_work(wp->partner_id_43A);
        if (obj->step_flag_A6 & 4)
        {
            Sound_call2(0x1C4, &obj->position);
        }
        if (obj->step_flag_A6 & 1)
        {
            obj->value_E &= ~2;
        }
        if (obj->step_ctl_A7 == -1)
        {
            wp->routine_2++;
            obj->value_E = (obj->value_E & ~8) | 0x10;
        }
    }
    else
    {
        wp->routine_2++;
    }
}

void st1d_w5a4_14_spawn_2(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *obj;
    ST1D_VIEW *partner;
    sint8 count37;
    sint8 count3;
    sint8 i;

    count37 = 0;
    count3  = 0;
    spark   = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (wp->partner_id_43A == 0xFF)
    {
        if (wp->step_ctl_A7 == -1)
        {
            wp->routine_2++;
        }
    }
    else if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
    {
        if (((ST1D_VIEW *)Obj_id_work(wp->partner_id_43A))->step_ctl_A7 == -1)
        {
            wp->routine_2++;
        }
    }
    else
    {
        wp->timer_430 = 0x3C;
        wp->routine_2++;
        return;
    }
    if (wp->routine_2 == 3)
    {
        for (i = 0; i < 16; i++)
        {
            if (Em_work_tbl[i].flags_0 != 0)
            {
                if (Em_work_tbl[i].kind_2 == 0x37)
                {
                    count37++;
                }
                if (Em_work_tbl[i].kind_2 == 3)
                {
                    count3++;
                }
            }
        }
        if (count3 + count37 < spark->limit_5C)
        {
            if (spark->partner_5A != 0xFF)
            {
                Obj_id_work(spark->partner_5A);
            }
            if (count3 == count37)
            {
                if (spark->rand_52.h & 1)
                {
                    obj = Open_EM_WORK();
                    if (obj != NULL)
                    {
                        obj->flags_0      = 1;
                        obj->kind_2       = 0x37;
                        obj->variant_3    = 1;
                        obj->value_4      = 0;
                        obj->reserved05   = 0;
                        obj->u_C.b.byte_C = 0;
                        obj->u_C.b.byte_D = 0;
                        obj->u_E.b.byte_E = 0;
                        obj->u_E.b.byte_F = 0;
                        if (spark->partner_5A != 0xFF)
                        {
                            partner         = (ST1D_VIEW *)Obj_id_work(spark->partner_5A);
                            obj->rotation.y = (partner->rotation.y + 0x800) & 0xFFF;
                            obj->position.x = partner->joint_x_1B8;
                            obj->position.y = partner->joint_y_1BA + 0xC0;
                            obj->position.z = partner->joint_z_1BC;
                        }
                        else
                        {
                            obj->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
                            obj->position.x = wp->joint_x_1E0;
                            obj->position.y = wp->joint_y_1E2 + 0xC0;
                            obj->position.z = wp->joint_z_1E4;
                        }
                        obj->position_fixed.v.x = obj->position.x << 16;
                        obj->position_fixed.v.y = obj->position.y << 16;
                        obj->position_fixed.v.z = obj->position.z << 16;
                    }
                }
                else
                {
                    obj = Open_EM_WORK();
                    if (obj != NULL)
                    {
                        obj->flags_0      = 1;
                        obj->kind_2       = 3;
                        obj->variant_3    = 0x41;
                        obj->value_4      = 0;
                        obj->reserved05   = 0;
                        obj->u_C.b.byte_C = 0x10;
                        obj->u_C.b.byte_D = 0;
                        obj->u_E.b.byte_E = 0;
                        obj->u_E.b.byte_F = 0;
                        if (spark->partner_5A != 0xFF)
                        {
                            partner         = (ST1D_VIEW *)Obj_id_work(spark->partner_5A);
                            obj->rotation.y = (partner->rotation.y + 0x800) & 0xFFF;
                            obj->position.x = partner->joint_x_1B8;
                            obj->position.y = partner->joint_y_1BA + 0x100;
                            obj->position.z = partner->joint_z_1BC;
                        }
                        else
                        {
                            obj->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
                            obj->position.x = wp->joint_x_1E0;
                            obj->position.y = wp->joint_y_1E2 + 0x100;
                            obj->position.z = wp->joint_z_1E4;
                        }
                        obj->position_fixed.v.x = obj->position.x << 16;
                        obj->position_fixed.v.y = obj->position.y << 16;
                        obj->position_fixed.v.z = obj->position.z << 16;
                    }
                }
            }
            else if (count37 < count3)
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0      = 1;
                    obj->kind_2       = 0x37;
                    obj->variant_3    = 1;
                    obj->value_4      = 0;
                    obj->reserved05   = 0;
                    obj->u_C.b.byte_C = 0;
                    obj->u_C.b.byte_D = 0;
                    obj->u_E.b.byte_E = 0;
                    obj->u_E.b.byte_F = 0;
                    if (spark->partner_5A != 0xFF)
                    {
                        partner         = (ST1D_VIEW *)Obj_id_work(spark->partner_5A);
                        obj->rotation.y = (partner->rotation.y + 0x800) & 0xFFF;
                        obj->position.x = partner->joint_x_1B8;
                        obj->position.y = partner->joint_y_1BA + 0xC0;
                        obj->position.z = partner->joint_z_1BC;
                    }
                    else
                    {
                        obj->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
                        obj->position.x = wp->joint_x_1E0;
                        obj->position.y = wp->joint_y_1E2 + 0xC0;
                        obj->position.z = wp->joint_z_1E4;
                    }
                    obj->position_fixed.v.x = obj->position.x << 16;
                    obj->position_fixed.v.y = obj->position.y << 16;
                    obj->position_fixed.v.z = obj->position.z << 16;
                }
            }
            else
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0      = 1;
                    obj->kind_2       = 3;
                    obj->variant_3    = 0x41;
                    obj->value_4      = 0;
                    obj->reserved05   = 0;
                    obj->u_C.b.byte_C = 0x10;
                    obj->u_C.b.byte_D = 0;
                    obj->u_E.b.byte_E = 0;
                    obj->u_E.b.byte_F = 0;
                    if (spark->partner_5A != 0xFF)
                    {
                        partner         = (ST1D_VIEW *)Obj_id_work(spark->partner_5A);
                        obj->rotation.y = (partner->rotation.y + 0x800) & 0xFFF;
                        obj->position.x = partner->joint_x_1B8;
                        obj->position.y = partner->joint_y_1BA + 0x100;
                        obj->position.z = partner->joint_z_1BC;
                    }
                    else
                    {
                        obj->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
                        obj->position.x = wp->joint_x_1E0;
                        obj->position.y = wp->joint_y_1E2 + 0x100;
                        obj->position.z = wp->joint_z_1E4;
                    }
                    obj->position_fixed.v.x = obj->position.x << 16;
                    obj->position_fixed.v.y = obj->position.y << 16;
                    obj->position_fixed.v.z = obj->position.z << 16;
                }
            }
        }
    }
    spark->timer_50 = 0;
}

void st1d_w5a4_14_spawn_3(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STAGE_OBJ *obj;

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    if (wp->timer_430 >= 0x3C)
    {
        if (wp->partner_id_43A == 0xFF)
        {
            wp->anim_AC = 7;
            EM_Char_Set(wp, 7, 0);
            wp->flags_C |= 2;
        }
        else if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
        {
            obj               = Obj_id_work(wp->partner_id_43A);
            obj->u_E.b.byte_E = (obj->u_E.b.byte_E & ~0x10) | 0x22;
        }
        spark->timer_50 = 0;
        wp->routine_2++;
    }
    else
    {
        wp->timer_430++;
    }
}

void st1d_w5a4_14_spawn_4(ST1D_VIEW *wp)
{
    ST1D_VIEW *obj;

    if (wp->partner_id_43A == 0xFF)
    {
        if (wp->step_flag_A6 & 8)
        {
            Sound_call2(0x1C5, &wp->position);
        }
        if (wp->step_ctl_A7 == -1)
        {
            wp->routine_2 = 0;
            wp->value_42E = 0;
            wp->anim_AC   = 1;
            wp->flags_C &= ~1;
            EM_Char_Set(wp, 1, 0);
        }
    }
    else if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
    {
        obj = (ST1D_VIEW *)Obj_id_work(wp->partner_id_43A);
        if (obj->step_flag_A6 & 8)
        {
            Sound_call2(0x1C5, &obj->position);
        }
        if (obj->step_ctl_A7 == -1)
        {
            obj->value_E &= ~0x20;
            wp->routine_2 = 0;
            wp->value_42E = 0;
            wp->anim_AC   = 1;
            wp->flags_C &= ~1;
            EM_Char_Set(wp, 1, 0);
            if (wp->value_E == wp->partner_id_43A)
            {
                obj = (ST1D_VIEW *)Obj_id_work(wp->value_D);
                obj->value_E &= ~4;
            }
        }
    }
    else
    {
        if (wp->value_D > 0)
        {
            obj = (ST1D_VIEW *)Obj_id_work(wp->value_D);
            obj->value_E &= ~4;
        }
        wp->routine_2 = 0;
        wp->value_42E = 0;
        wp->flags_C   = (wp->flags_C & ~1) | 0x40;
    }
}

void st1d_w5a4_14_action_1_0(ST1D_VIEW *wp)
{
    if (wp->partner_id_43A == 0xFF)
    {
        wp->anim_AC  = 7;
        wp->flags_C |= 2;
        EM_Char_Set(wp, 7, 0);
        wp->routine_3 = 3;
    }
    else
    {
        wp->anim_AC = 2;
        EM_Char_Set(wp, 2, 0);
        if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
        {
            Obj_id_work(wp->partner_id_43A)->u_E.b.byte_E = 0x42;
        }
    }
    wp->routine_3++;
}

void st1d_w5a4_14_action_1_1(ST1D_VIEW *wp)
{
    ST1D_VIEW *obj;
    sint8 done;

    if (wp->step_flag_A6 & 8)
    {
        Sound_call2(0x1C5, &wp->position);
    }
    done = wp->step_ctl_A7;
    if (done == -1)
    {
        wp->flags_C &= ~1;
        if (wp->value_E == wp->partner_id_43A || wp->value_D == wp->partner_id_43A)
        {
            obj = (ST1D_VIEW *)Obj_id_work(wp->partner_id_43A);
            if (obj->step_flag_A6 & 8)
            {
                Sound_call2(0x1C5, &obj->position);
            }
            if (obj->step_ctl_A7 == done)
            {
                wp->anim_AC = 3;
                EM_Char_Set(wp, 3, 0);
                wp->timer_430 = 0;
                wp->u_44.uh[0] *= 2;
                wp->spin_426 *= 2;
                obj->value_E &= ~0x40;
                wp->routine_3++;
                wp->flags_C |= 0x80;
                if (wp->value_E == wp->partner_id_43A)
                {
                    obj = (ST1D_VIEW *)Obj_id_work(wp->value_D);
                    obj->value_E &= ~4;
                }
            }
        }
        else
        {
            wp->anim_AC = 3;
            EM_Char_Set(wp, 3, 0);
            wp->timer_430 = 0;
            wp->u_44.uh[0] *= 2;
            wp->spin_426 *= 2;
            wp->routine_3++;
            wp->flags_C |= 0x80;
        }
    }
}

void st1d_w5a4_14_action_1_2(ST1D_VIEW *wp)
{
    if (wp->timer_430 >= 0x5A)
    {
        wp->anim_AC = 4;
        EM_Char_Set(wp, 4, 0);
        wp->routine_3++;
        return;
    }
    st1d_w5a4_14_path_tbl[wp->routine_1](wp);
    wp->timer_430++;
}

void st1d_w5a4_14_action_1_3(ST1D_VIEW *wp)
{
    if (wp->step_ctl_A7 == -1)
    {
        wp->anim_AC = 1;
        EM_Char_Set(wp, 1, 0);
        wp->u_44.h[0] = 0xC;
        wp->routine_2 = 0;
        wp->routine_3 = 0;
        wp->value_43B = 0;
        wp->value_42E = 0;
        wp->flags_C &= 0x3F;
        wp->spin_426 = (sint16)wp->spin_426 / 2;
    }
}

void st1d_w5a4_14_action_1_4(STAGE_OBJ *wp)
{
    if (wp->step_ctl_A7 == -1)
    {
        wp->anim_AC = 2;
        EM_Char_Set(wp, 2, 0);
        wp->routine_3 = 1;
    }
}

void st1d_w5a4_14_action_2(ST1D_VIEW *wp)
{
    ST1D_SPARK *spark;
    STCOM_EFFECT *fx;
    uint8 joint;

    spark = (ST1D_SPARK *)&wp->reserved3C0[0x20];
    switch (wp->routine_2)
    {
        case 0:
            if (spark->timer_4C != 0)
            {
                if (!(spark->timer_4C & 3))
                {
                    joint            = st1d_w5a4_14_spark_joint_tbl[spark->rand_52.b & 7].joint_0;
                    spark->offset_38 = st1d_w5a4_14_spark_joint_tbl[(sint8)(spark->rand_52.b & 7)]
                                           .offset_2; // indexed again, not reused
                    fx               = Open_EFFECT_WORK();
                    if (fx != NULL)
                    {
                        fx->flags_0           = 5;
                        fx->kind_2            = 0x80;
                        fx->variant_3         = 0x40;
                        fx->value_D           = spark->rand_52.b & 3;
                        fx->sprite.position.x = wp->vec_180[joint].x + spark->offset_38.x;
                        fx->sprite.position.y = wp->vec_180[joint].y + spark->offset_38.y;
                        fx->sprite.position.z = wp->vec_180[joint].z + spark->offset_38.z;
                    }
                }
            }
            else
            {
                wp->routine_2++;
            }
            spark->timer_4C--;
            break;
        case 1:
            Gauge_close(wp);
            Fade_start(14);
            wp->routine_2++;
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->flags_0 &= ~2;
                wp->routine_2++;
            }
            break;
        case 3:
            Fade_start(6);
            wp->routine_2++;
            break;
        case 4:
            if (Fade_busy == 0)
            {
                wp->routine_0 = 2;
            }
            break;
    }
}

void st1d_w5a4_14_turn_start(ST1D_VIEW *wp)
{
    wp->position.x       = st1d_w5a4_14_node_tbl[wp->node_no_438].x;
    wp->position.z       = st1d_w5a4_14_node_tbl[wp->node_no_438].z;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.x = wp->position.x << 16;
    wp->center_x_420     = wp->position.x + st1d_w5a4_14_node_tbl[wp->node_no_438].value_4;
    wp->center_z_424     = wp->position.z + st1d_w5a4_14_node_tbl[wp->node_no_438].value_6;
}

void st1d_w5a4_14_turn_step(ST1D_VIEW *wp)
{
    sint32 temp_lo;

    wp->rotation.y = ((uint16)wp->rotation.y + wp->spin_426) & 0xFFF;
    wp->position.x =
        wp->center_x_420 + ((sint32)(wp->radius_42A * rsin((sint32)wp->orbit_rot_428)) >> 0xC);
    temp_lo              = wp->radius_42A * rcos((sint32)wp->orbit_rot_428);
    wp->position_fixed.x = wp->position.x << 0x10;
    wp->position.z       = wp->center_z_424 + (temp_lo >> 0xC);
    wp->position_fixed.y = wp->position.y << 0x10;
    wp->position_fixed.z = wp->position.z << 0x10;
}

void st1d_w5a4_14_node_snap(ST1D_VIEW *wp)
{
    wp->position.x       = st1d_w5a4_14_node_tbl[wp->node_no_438].x;
    wp->position.z       = st1d_w5a4_14_node_tbl[wp->node_no_438].z;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.z = wp->position.z << 16;
}

// The gunner, as ST09's st09_gunner_move (same code, its own tables); run by
// st1d_gunner_base_move.
void st1d_gunner_move(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_SVECTOR *save;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->u_15C.h[1]          = 0x4210;
    wp->ext.u_2.h           = rand();
    st1d_gunner_tbl[wp->routine_0](wp);
    ext = &wp->ext;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    STAGE_SP_13A = ext->u_3C.h[0];
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    ext->u_4C.i = 0;
    save        = st1d_gunner_save_pos;
    do
    {
        *save                  = wp->position;
        st1d_gunner_save_fixed = wp->position_fixed;
        wp->u_64.h[0]          = wp->rotation.y;
        wp->position           = wp->vec_180[2];
        wp->position_fixed.x   = wp->position.x << 16;
        wp->position_fixed.y   = wp->position.y << 16;
        wp->position_fixed.z   = wp->position.z << 16;
        wp->rotation.y         = (ext->u_3C.h[0] + wp->rotation.y) & 0xFFF;
        Obj_pos_set(wp, 0, -0x200, st1d_gunner_fx_ofs_tbl[ext->u_4C.i]);
        ext->u_44.fx[ext->u_4C.i]->x_1C = wp->position.x;
        ext->u_44.fx[ext->u_4C.i]->y_1E = wp->position.y;
        ext->u_44.fx[ext->u_4C.i]->z_20 = wp->position.z;
        wp->position                    = *save;
        wp->position_fixed              = st1d_gunner_save_fixed;
        wp->rotation.y                  = wp->u_64.h[0];
        ext->u_4C.i++;
    } while (ext->u_4C.i < 2);
    if ((wp->flags_0 & 2) && (ext->flags_0 & 4))
    {
        ext->pos_C = wp->vec_180[0];
        ext->pos_C.y += 30;
        Set_Atari(&ext->pos_C, 0x50, 0, 0x8000, wp->work_id_1, &ext->hit_14,
                      ext->power_8 | 0x4880000, 0x800000, 0);
    }
    ext->hit_14 = 0;
}

void st1d_gunner_init(ST1D_VIEW *wp)
{
    // Em_param_tbl is declared with stcom16's shorter record; this one reads its byte 0xF.
    sint16 life;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_64.w[0]  = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158               = 0x02000200;
    wp->u_15C.w[0]              = 0x200;
    wp->ext.flags_0             = 0x26;
    *(sint32 *)&wp->ext.u_4     = 0;
    *(sint32 *)&wp->ext.power_8 = 0;
    wp->ext.hit_14              = 0;
    wp->ext.value_18            = 0;
    Search_Player_Init(wp->ext.u_24.track, ((ST1D_KIND *)Em_param_tbl[wp->kind_2])->track_F, -0x60);
    wp->ext.u_34.h[0]         = 0;
    wp->ext.u_34.h[1]         = 0;
    wp->ext.u_3C.h[0]         = 0;
    wp->ext.u_38.h[0]         = 4;
    wp->ext.obj_40            = Obj_id_work(wp->value_D);
    wp->ext.u_44.fx[0]        = (STAGE_FX *)Obj_id_work(wp->ext.obj_40->u_C.b.byte_D);
    wp->ext.u_44.fx[1]        = (STAGE_FX *)Obj_id_work(wp->ext.obj_40->u_E.b.byte_E);
    life                      = Em_param_tbl[wp->kind_2]->life_8 << 4;
    wp->box_78                = st1d_gunner_box;
    wp->value_10              = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    wp->life_6E               = life;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    EM_Char_Set(wp, 0, 0);
    wp->u_15C.h[1] = 0x4210;
}

void st1d_gunner_main(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if (Search_Player_Ang(wp->ext.u_24.track, wp, (wp->rotation.y + wp->ext.u_3C.h[0]) & 0xFFF))
    {
        wp->ext.flags_0 |= 0x100;
    }
    else
    {
        wp->ext.flags_0 &= ~0x100;
    }
    if (ext->flags_0 & 2)
    {
        st1d_gunner_damage(wp);
    }
    wp->u_64.h[0] = Muku(&wp->position, &Player_work.position,
                                  (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x40);
    if (((ext->u_3C.h[0] + wp->u_64.h[0] + 0x500) & 0xFFF) < 0xA00)
    {
        ext->u_3C.h[0] += wp->u_64.h[0];
    }
    st1d_gunner_action_tbl[wp->routine_1](wp);
    if (ext->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 6:
                wp->routine_1 = 8;
                break;
            case 7:
                wp->routine_1 = 9;
                break;
            case 4:
                wp->routine_1 = 1;
                break;
            case 12:
                wp->routine_1 = 3;
                break;
            case 0:
            case 3:
            case 11:
            case 13:
                if (!(ext->flags_0 & 0x100))
                {
                    wp->routine_1 = 0;
                    break;
                }
                // fall through
            case 8:
            case 9:
                wp->routine_1 = 4;
                break;
            default:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ext->flags_0 &= ~1;
    }
    if (ext->u_34.h[0] != 0)
    {
        ext->u_34.h[0]--;
    }
    if (ext->timer_A != 0)
    {
        ext->timer_A--;
    }
    if (ext->u_34.h[1] != 0)
    {
        ext->u_34.h[1]--;
    }
    if (ext->flags_0 & 0x800)
    {
        if (--ext->u_38.h[0] < 0)
        {
            ext->effect_50 = Open_EFFECT_WORK();
            if (ext->effect_50 != NULL)
            {
                ext->effect_50->flags_0         = 5;
                ext->effect_50->kind_2          = 0x80;
                ext->effect_50->variant_3       = 0x41;
                ext->effect_50->sprite.position = wp->position;
            }
            Close_EM_WORK(wp);
            Close_EFFECT_WORK(ext->u_44.fx[0]);
            Close_EFFECT_WORK(ext->u_44.fx[1]);
            ext->obj_40->u_E.b.byte_F |= 2;
            Obj_item_drop_n(wp, &wp->vec_180[0], 0);
            Sound_call2(0xA1, &wp->vec_180[0]);
        }
    }
}

void st1d_gunner_spin_main(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if (wp->ext.flags_0 & 2)
    {
        st1d_gunner_damage(wp);
    }
    wp->ext.u_3C.h[0] = (wp->ext.u_3C.h[0] - 0x80 - wp->ext.u_2.b[0]) & 0xFFF;
    st1d_gunner_action_tbl[wp->routine_1](wp);
    if (wp->ext.flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 6:
                wp->routine_1 = 8;
                break;
            case 7:
                wp->routine_1 = 9;
                break;
            default:
                wp->routine_1 = 2;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ext->flags_0 &= ~1;
    }
    if (ext->timer_A != 0)
    {
        ext->timer_A--;
    }
    if (ext->flags_0 & 0x800)
    {
        if (--ext->u_34.h[1] < 0)
        {
            ext->effect_50 = Open_EFFECT_WORK();
            if (ext->effect_50 != NULL)
            {
                ext->effect_50->flags_0         = 5;
                ext->effect_50->kind_2          = 0x80;
                ext->effect_50->variant_3       = 0x41;
                ext->effect_50->sprite.position = wp->position;
            }
            Close_EM_WORK(wp);
            Close_EFFECT_WORK(ext->u_44.fx[0]);
            Close_EFFECT_WORK(ext->u_44.fx[1]);
            ext->obj_40->u_E.b.byte_F |= 2;
            Obj_item_drop_n(wp, &wp->vec_180[0], 1);
            Sound_call2(0xA1, &wp->vec_180[0]);
        }
    }
}

void st1d_gunner_close(ST1D_VIEW *wp)
{
    Close_EM_WORK(wp);
    Close_EFFECT_WORK(wp->ext.u_44.fx[0]);
    Close_EFFECT_WORK(wp->ext.u_44.fx[1]);
}

void st1d_gunner_wait(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0;
            wp->ext.u_4.h[0] = 30;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st1d_gunner_walk(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    if (wp->ext.hit_14 & 0x2000000)
    {
        wp->ext.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2     = 1;
            wp->anim_AC       = 1;
            wp->ext.power_8   = 0;
            wp->ext.u_34.h[1] = (wp->ext.u_2.h & 0x1F) + 0x10;
            if (wp->variant_3 == 0)
            {
                wp->ext.u_34.h[0] = 300;
            }
            // fall through
        case 1:
            if (wp->step_flag_A6 == 2)
            {
                Sound_call2(0xB6, &wp->position);
            }
            wp->u_64.h[0] =
                Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + wp->u_64.h[0]) & 0xFFF;
            Obj_pos_set(wp, 0x100, 0, 0);
            ext->u_5C.w          = Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
                break;
            }
            if (ext->u_5C.w & 0xF00)
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 11;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (wp->variant_3 == 0 && ext->u_34.h[0] == 0)
            {
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if ((uint32)wp->dist_80 <= 0x1FFFF)
            {
                wp->routine_1             = 12;
                *(uint16 *)&wp->routine_2 = 0;
                if ((uint8)wp->frame_A4 < 15)
                {
                    ext->flags_0 |= 8;
                }
                else
                {
                    ext->flags_0 &= ~8;
                }
                break;
            }
            if (wp->variant_3 == 0 && ext->u_34.h[1] == 0 &&
                Angle_ck(&wp->position_fixed, wp->rotation.y, 0x100,
                              &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y, 0x100))
            {
                switch (st1d_gunner_pick_attack(wp))
                {
                    case 0:
                        ext->flags_0 |= 0x40;
                        // fall through
                    case 1:
                        wp->routine_1             = 12;
                        *(uint16 *)&wp->routine_2 = 0;
                        ext->flags_0 |= 0x200;
                        if ((uint8)wp->frame_A4 < 15)
                        {
                            ext->flags_0 |= 8;
                        }
                        else
                        {
                            ext->flags_0 &= ~8;
                        }
                        break;
                }
            }
            if (wp->variant_3 == 1 && ext->u_34.h[0] == 0 &&
                Angle_ck(&wp->position_fixed, (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x18,
                              &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y, 0x300))
            {
                ext->piece_54 = (STAGE_PIECE *)Open_SHL_WORK();
                if (ext->piece_54 != NULL)
                {
                    ext->piece_54->flags_0        = 1;
                    ext->piece_54->kind_2         = 9;
                    ext->piece_54->variant_3      = 0;
                    ext->piece_54->position       = wp->position;
                    ext->piece_54->position_fixed = wp->position_fixed;
                    Obj_pos_move(&ext->piece_54->position, &ext->piece_54->position_fixed,
                                 (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x6E0, -0xD00, 0);
                    ext->piece_54->angle_64 = wp->rotation.y;
                    ext->u_34.h[0]          = 60;
                    ext->obj_40->u_E.b.byte_F |= 1;
                    ext->u_44.fx[0]->routine_1 = 0;
                    ext->u_44.fx[1]->routine_1 = 0;
                }
            }
            break;
    }
}

void st1d_gunner_run(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    if (wp->ext.hit_14 & 0x2000000)
    {
        wp->ext.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 2;
            wp->ext.power_8 = Em_param_tbl[wp->kind_2]->power_A;
            // fall through
        case 1:
            if (wp->step_flag_A6 == 2)
            {
                Sound_call2(0xB6, &wp->position);
            }
            if (!(ext->flags_0 & 0x100))
            {
                ext->flags_0 |= 1;
                break;
            }
            Obj_pos_set(wp, 0x200, 0, 0);
            ext->u_5C.w          = Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
                break;
            }
            if ((ext->u_5C.w & 0xF00) || (ext->hit_14 & 0x2000000))
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 11;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if ((uint32)wp->dist_80 > 0x480000 &&
                Angle_range_check(&ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y,
                                  0x800, &wp->position_fixed, wp->rotation.y, 0x400))
            {
                wp->routine_1             = 13;
                *(uint16 *)&wp->routine_2 = 0;
                if (wp->step_flag_A6 == 1)
                {
                    ext->flags_0 |= 8;
                }
                else
                {
                    ext->flags_0 &= ~8;
                }
            }
            break;
    }
}

void st1d_gunner_stand(ST1D_VIEW *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->routine_2   = 1;
        wp->anim_AC     = 0;
        wp->ext.power_8 = 0;
    }
}

void st1d_gunner_turn(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 5;
            wp->u_64.h[1] =
                Muku(&wp->position, &wp->ext.u_58.obj->position, wp->rotation.y, 0x800) >>
                2;
            wp->ext.u_4.h[0] = 4;
            wp->ext.power_8  = 0;
            wp->ext.obj_40->u_E.b.byte_F |= 1;
            wp->ext.u_44.fx[0]->routine_1 = 0;
            wp->ext.u_44.fx[1]->routine_1 = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y,
                                            wp->u_64.h[1] < 0 ? -wp->u_64.h[1] : wp->u_64.h[1])) &
                             0xFFF;
            break;
    }
}

void st1d_gunner_turn_around(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 5;
            wp->ext.u_4.h[0] = 16;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + 0x80) & 0xFFF;
            if (--ext->u_4.h[0] <= 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st1d_gunner_knock_back(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x20;
            ext->power_8  = 0;
            ext->flags_0 &= ~0x20;
            wp->rotation.y &= 0xFFF;
            if (wp->life_6E <= 0)
            {
                ext->flags_0 &= ~4;
            }
            Obj_pos_set(wp, -0x460, 0, 0);
            Scr_collision_check(wp);
            break;
        case 1:
            wp->routine_2 = 2;
            wp->u_44.h[0] = -0x190;
            wp->u_44.h[1] = 0;
            ext->u_4.h[0] = 3;
            Obj_pos_set(wp, wp->u_44.h[0], -0x960, 0);
            Scr_collision_check(wp);
            break;
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 3;
                wp->u_44.h[1] = 0x158;
            }
            // fall through
        case 3:
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1], 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->anim_AC   = 0x21;
                    wp->routine_2 = 4;
                    wp->u_44.h[0] = -0xA0;
                    wp->u_44.h[1] = 0;
                    ext->u_4.h[0] = 6;
                }
            }
            break;
        case 4:
            if (ext->u_4.h[0] != 0)
            {
                ext->u_4.h[0]--;
            }
            wp->u_44.h[1] = (3 - ext->u_4.h[0]) << 4;
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1] << 4, 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->routine_2 = 5;
                    ext->u_4.h[0] = 10;
                }
            }
            break;
        case 5:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st1d_gunner_knock_forward(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1E;
            ext->power_8  = 0;
            ext->flags_0 &= ~0x20;
            wp->rotation.y &= 0xFFF;
            if (wp->life_6E <= 0)
            {
                ext->flags_0 &= ~4;
            }
            Obj_pos_set(wp, 0x460, 0, 0);
            Scr_collision_check(wp);
            break;
        case 1:
            wp->routine_2 = 2;
            wp->u_44.h[0] = 0x190;
            wp->u_44.h[1] = 0;
            ext->u_4.h[0] = 3;
            Obj_pos_set(wp, wp->u_44.h[0], -0x960, 0);
            Scr_collision_check(wp);
            break;
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 3;
                wp->u_44.h[1] = 0x158;
            }
            // fall through
        case 3:
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1], 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->anim_AC   = 0x1F;
                    wp->routine_2 = 4;
                    wp->u_44.h[0] = 0xA0;
                    wp->u_44.h[1] = 0;
                    ext->u_4.h[0] = 6;
                }
            }
            break;
        case 4:
            if (ext->u_4.h[0] != 0)
            {
                ext->u_4.h[0]--;
            }
            wp->u_44.h[1] = (3 - ext->u_4.h[0]) << 4;
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1] << 4, 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->routine_2 = 5;
                    ext->u_4.h[0] = 10;
                }
            }
            break;
        case 5:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st1d_gunner_knock_back_end(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1C;
            ext->u_4.h[0] = 7;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            ext->u_4.h[0] = 6;
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            ext->u_4.h[0] = 10;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 7;
            }
            else
            {
                Obj_pos_set(wp, 0xF0, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 0x21;
            }
            break;
    }
}

void st1d_gunner_knock_forward_end(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1D;
            ext->u_4.h[0] = 13;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                ext->u_4.h[0] = 3;
            }
            else
            {
                Obj_pos_set(wp, -0x50, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            ext->u_4.h[0] = 8;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 4;
            }
            break;
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 0x21;
            }
            Obj_pos_set(wp, -0x80, 0, 0);
            Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
            }
            break;
    }
}

void st1d_gunner_fall(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x11;
            ext->u_4.h[0] = 10;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
            }
            else
            {
                wp->u_44.h[1] = 10 - ext->u_4.h[0];
            }
            // fall through
        case 2:
            Obj_pos_set(wp, 0, wp->u_44.h[1] << 7, 0);
            if (!(Scr_collision_check(wp) & 0x1000))
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x12;
            ext->u_4.h[0] = 3;
            // fall through
        case 3:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            wp->u_64.h[1] =
                Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x800) / 3;
            ext->u_4.h[0] = 3;
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &ext->u_58.obj->position,
                                                wp->rotation.y, STCOM_ABS(wp->u_64.h[1]))) &
                0xFFF;
            break;
    }
}

void st1d_gunner_back_off(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0x13;
            wp->ext.u_4.h[0] = 13;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = 0;
                ext->u_4.h[0] = 6;
            }
            else
            {
                Obj_pos_set(wp, -0xF0, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st1d_gunner_leap(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            if (ext->flags_0 & 8)
            {
                wp->anim_AC   = 0x18;
                wp->u_48.h[0] = -0x1C;
            }
            else
            {
                wp->anim_AC   = 0x14;
                wp->u_48.h[0] = 0x1C;
            }
            ext->u_4.h[0] = 5;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC++;
                ext->u_4.h[0] = 10;
                Sound_call2(0xB7, &wp->position);
            }
            else
            {
                Obj_pos_set(wp, 0x200, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
            }
            break;
        case 2:
            ext->u_4.h[0]--;
            wp->u_44.h[1] = (5 - ext->u_4.h[0]) << 2;
            Obj_pos_set(wp, 0, wp->u_44.h[1] << 4, wp->u_48.h[0] << 4);
            if (Scr_collision_check(wp) & 0x1000)
            {
                Sound_call2(0xB8, &wp->position);
                if ((ext->flags_0 & 0x200) &&
                    Angle_ck(&wp->position_fixed, (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF,
                                  0x18, &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y,
                                  0x300))
                {
                    ext->flags_0 &= ~0x200;
                    ext->piece_54 = (STAGE_PIECE *)Open_SHL_WORK();
                    if (ext->piece_54 != NULL)
                    {
                        ext->piece_54->flags_0        = 1;
                        ext->piece_54->kind_2         = 9;
                        ext->piece_54->variant_3      = 0;
                        ext->piece_54->position       = wp->position;
                        ext->piece_54->position_fixed = wp->position_fixed;
                        Obj_pos_move(&ext->piece_54->position, &ext->piece_54->position_fixed,
                                     (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x6E0, -0xD00, 0);
                        ext->piece_54->angle_64 = wp->rotation.y;
                        ext->obj_40->u_E.b.byte_F |= 1;
                        ext->u_44.fx[0]->routine_1 = 0;
                        ext->u_44.fx[1]->routine_1 = 0;
                    }
                }
                wp->routine_2 = 3;
                wp->anim_AC++;
                ext->u_4.h[0] = 4;
            }
            break;
        case 3:
            if (--ext->u_4.h[0] < 0 && (ext->flags_0 & 0x40))
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 15;
            }
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
                if (ext->flags_0 & 0x40)
                {
                    if (ext->flags_0 & 8)
                    {
                        wp->rotation.y += 0x400;
                    }
                    else
                    {
                        wp->rotation.y -= 0x400;
                    }
                    wp->rotation.y &= 0xFFF;
                }
                ext->flags_0 &= ~0x40;
            }
            break;
    }
}

void st1d_gunner_dash(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            if (wp->ext.flags_0 & 8)
            {
                wp->anim_AC = 0x1B;
            }
            else
            {
                wp->anim_AC = 0x17;
            }
            ext->u_4.h[0] = 6;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                ext->u_4.h[0] = 4;
            }
            else
            {
                Obj_pos_set(wp, 0x180, 0, 0);
                ext->u_5C.w          = Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                else if (ext->u_5C.w & 0xF00)
                {
                    wp->routine_1             = 11;
                    *(uint16 *)&wp->routine_2 = 0;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->u_64.h[1] =
                Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x800) / 3;
            ext->u_4.h[0] = 3;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &ext->u_58.obj->position,
                                                wp->rotation.y, STCOM_ABS(wp->u_64.h[1]))) &
                0xFFF;
            break;
    }
}

sint32 st1d_gunner_pick_attack(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext            = &wp->ext;
    wp->u_64.h[0]  = 0;
    wp->ext.u_4C.i = 0;
    while (1)
    {
        wp->u_64.h[0] += st1d_gunner_attack_rate_tbl[ext->u_4C.i];
        if ((ext->u_2.h & 0xF) < wp->u_64.h[0])
        {
            break;
        }
        if (++ext->u_4C.i >= 2)
        {
            break;
        }
    }
    return ext->u_4C.i;
}

sint32 st1d_gunner_damage(ST1D_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if ((wp->ext.u_4C.i = wp->ext.hit_14 & 0xFFFFFF) != 0)
    {
        if (wp->ext.hit_14 & 0x38000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= wp->ext.u_4C.i;
            if (wp->life_6E <= 0)
            {
                wp->ext.flags_0 = (wp->ext.flags_0 & ~2) | 0x820;
                wp->ext.u_4C.i  = Em_param_tbl[wp->kind_2]->limit_9;
            }
            if (wp->ext.flags_0 & 0x20)
            {
                wp->ext.timer_A += wp->ext.u_4C.i;
                if ((wp->ext.hit_14 & 0x20000000) ||
                    wp->ext.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA2, &wp->position);
                    if (wp->ext.from_1C.pad & 1)
                    {
                        wp->u_64.h[0] = Calc_degree2(&wp->position, &wp->ext.from_1C);
                        if (((wp->rotation.y - wp->u_64.h[0] + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->routine_1  = 6;
                            wp->rotation.y = wp->u_64.h[0];
                        }
                        else
                        {
                            wp->routine_1  = 7;
                            wp->rotation.y = (wp->u_64.h[0] + 0x800) & 0xFFF;
                        }
                    }
                    else
                    {
                        wp->u_64.h[0] = Calc_degree2(&st1d_gunner_damage_origin, &wp->ext.from_1C);
                        if (((wp->u_64.h[0] - wp->rotation.y + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->routine_1  = 7;
                            wp->rotation.y = wp->u_64.h[0];
                        }
                        else
                        {
                            wp->routine_1  = 6;
                            wp->rotation.y = (wp->u_64.h[0] + 0x800) & 0xFFF;
                        }
                    }
                    *(uint16 *)&wp->routine_2 = 0;
                    ext->timer_A              = 0;
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
            else if ((wp->ext.hit_14 & 0x20000000) ||
                     wp->ext.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
            {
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
