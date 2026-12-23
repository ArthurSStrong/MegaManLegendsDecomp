#include "common.h"
#include "st03.h"

#ifdef __wasm32__
void Sce_flag_off(sint32 flag);
void stcom36_objs_open(sint8 room);
#endif

void st03_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st03_em_kind_tbl;
    STAGE_TABLE_5A4 = st03_w5a4_kind_tbl;
    STAGE_TABLE_10C = st03_shl_kind_tbl;
    STAGE_TABLE_48  = st03_w48_kind_tbl;
    STAGE_TABLE_24  = st03_eve_kind_tbl;
    STAGE_TABLE_50  = st03_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st03_room_init(void)
{
    ST03_PL *pl;
    void *spawns;
    sint32 room;

    Map_layer_set(st03_room_layer_tbl[Game_work.area_no]);
    room                      = Game_work.area_no;
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[room].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[room].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[room].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[room].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    STAGE_MAP_WORK_PTR->cells = STAGE_MAP_TBL[room].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    pl                        = ST03_PL_PTR;
    if (STAGE_GAME_SCE_NO == 0)
    {
        switch (room)
        {
            case 0:
            case 2:
                if (!Sce_flag_test(0x1A))
                {
                    pl->weapon_mode = 0;
                }
                else
                {
                    pl->weapon_mode = 1;
                }
                break;
            case 1:
                if (Sce_flag_test(0x1A))
                {
                    STAGE_GAME_BYTE(0x79) = 3;
                    STAGE_GAME_BYTE(0x7A) = 1;
                    STAGE_GAME_BYTE(0x7B) = 0;
                    STAGE_PL_BYTE(0x44E)  = 1;
                }
                else if (!Sce_flag_test(3))
                {
                    STAGE_PL_BYTE(0x44E) = 0;
                    pl->flags_0 |= 3;
                }
                break;
            default:
                pl->weapon_mode = 0;
                break;
        }
    }
    else
    {
        switch (room)
        {
            case 1:
                STAGE_GAME_BYTE(0x79) = 3;
                STAGE_GAME_BYTE(0x7A) = 1;
                STAGE_GAME_BYTE(0x7B) = 0;
                // fall through
            case 0:
            case 2:
                pl->weapon_mode = 1;
                break;
            default:
                pl->weapon_mode = 0;
                break;
        }
    }
    spawns                    = st03_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st03_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st03_room_shade_tbl[st03_room_shade_idx[Game_work.area_no]],
                 st03_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st03_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.sce_no and resets the room script's
// routines.
void st03_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st03_exit_lock_ids, st03_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    if (STAGE_GAME_SCE_NO == 0)
    {
        if (Sce_flag_test(2))
        {
            Sce_exit_lock_list(st03_exit_lock_ids, st03_exit_lock_tbl[14]);
        }
        else if (Sce_flag_test(0xE))
        {
            Sce_exit_lock_list(st03_exit_lock_ids, st03_exit_lock_tbl[13]);
        }
        else if (Sce_flag_test(0))
        {
            Sce_exit_lock_list(st03_exit_lock_ids, st03_exit_lock_tbl[12]);
        }
    }
    *(uint32 *)&Room_work.routine_4 = 0;
    if (st03_smoke_columns_on == 1)
    {
        st03_smoke_columns_close();
    }
    st03_smoke_columns_on = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st03_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st03_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st03_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st03_room0_script_0(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(2) == 0))
    {
        stcom36_objs_open(0x11);
        wp->routine_4 = 0xFF;
    }
}

#ifdef __wasm32__
void st03_smoke_columns_open(sint32 set);
#endif

void st03_room1_script_0(STAGE_ROOM *wp)
{
    sint32 dx;
    sint32 dz;

    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0xC))
            {
                stcom36_objs_open(5);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0xE))
            {
                stcom36_objs_open(4);
                wp->routine_4 = 0xFF;
                st03_smoke_columns_open(1);
            }
            else if (Sce_flag_test(0xD))
            {
                stcom36_objs_open(3);
                wp->routine_4 = 0xFF;
                st03_smoke_columns_open(1);
            }
            else if (Sce_flag_test(0))
            {
                stcom36_objs_open(2);
                wp->routine_4 = 0xFF;
                st03_smoke_columns_open(0);
            }
            else if (Sce_flag_test(4))
            {
                stcom36_objs_open(1);
                wp->routine_4 = 2;
                st03_smoke_columns_open(0);
            }
            else if (Sce_flag_test(3))
            {
                stcom36_objs_open(0);
                wp->routine_4 = 1;
                st03_smoke_columns_open(0);
            }
            else
            {
                stcom36_objs_open(0);
                Sce_event_start(8);
                Scene_work.routine_4 = 0;
                wp->routine_4        = 1;
                st03_smoke_columns_open(0);
            }
            break;
        case 1:
            if (Sce_flag_test(3))
            {
                if (Sce_flag_test(4))
                {
                    wp->routine_4++;
                }
                else if (!Sce_flag_test(0x605))
                {
                    dx = (Player_work.position.x >> 9) - st03_event_08_area;
                    dz = (Player_work.position.z >> 9) - st03_event_08_area_z;
                    if ((uint32)dx < st03_event_08_area_w && (uint32)dz < st03_event_08_area_d)
                    {
                        Sce_event_start(8);
                        Scene_work.routine_4 = 1;
                        Sce_flag_on(0x605);
                    }
                }
            }
            break;
        case 2:
            if (!Sce_flag_test(0))
            {
                if (Sce_flag_test(0x604))
                {
                    Sce_flag_off(0x604);
                    Sce_event_start(8);
                    Scene_work.routine_4 = 2;
                }
                break;
            }
            wp->routine_4++;
            break;
    }
}

void st03_room2_script_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;

    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(6))
            {
                stcom36_objs_open(0x10);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x17))
            {
                stcom36_objs_open(0xC);
                wp->routine_4 = 2;
            }
            else if (Sce_flag_test(1) && Sce_flag_test(2))
            {
                wp->routine_4 = 2;
                Sce_event_start(8);
                Scene_work.routine_4 = 3;
            }
            else if (Sce_flag_test(0x1A))
            {
                stcom36_objs_open(0xA);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0xC))
            {
                stcom36_objs_open(9);
                if (Sce_flag_test(0x22) && !Sce_flag_test(0x45))
                {
                    st03_obj_end(0);
                    obj = Sce_slot_open(st03_room2_slots);
                    obj->flags_6 &= ~0x20;
                }
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0xE))
            {
                stcom36_objs_open(8);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0xD))
            {
                stcom36_objs_open(7);
                Sce_flag_on(0x60A);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(4))
            {
                stcom36_objs_open(6);
                Sce_flag_on(0x60A);
                wp->routine_4 = 0xFF;
            }
            else
            {
                stcom36_objs_open(6);
                Sce_flag_on(0x60A);
                wp->routine_4 = 0xFF;
            }
            break;
        case 2:
            if (Sce_flag_test(6))
            {
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x604))
            {
                Sce_flag_off(0x604);
                Sce_event_start(8);
                Scene_work.routine_4 = 4;
            }
            break;
        case 3:
            if (Sce_flag_test(0x1A))
            {
                MojiTaskExec2(0, 0x67);
                stcom36_objs_end(0);
                stcom36_objs_open(0xA);
                wp->routine_4 = 0xFF;
            }
            break;
        case 4:
            obj = ST03_SCENE_OBJ_0;
            Sce_event_start(0x60);
            ST03_SCENE_OBJ_0 = obj;
            wp->routine_4    = 5;
            break;
        case 5:
            if (Sce_flag_test(0x45))
            {
                if (ST03_SCENE_OBJ_0->flags_0 != 0)
                {
                    Close_EM_WORK(ST03_SCENE_OBJ_0);
                }
                Sce_event_start(0x61);
                Sce_flag_on(0x46);
                wp->routine_4 = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

void st03_room_objs_open_16(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x16);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_12(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x12);
        wp->routine_4 = 0xFF;
    }
}

void st03_room2_script_1(STAGE_ROOM *wp)
{
    sint32 dx;
    sint32 dz;

    switch (wp->routine_4)
    {
        case 0:
            stcom36_objs_open(0x14);
            wp->routine_4 = 1;
            // fall through
        case 1:
            if (Sce_flag_test(0x2C) && !Sce_flag_test(0x2D) && !Sce_flag_test(0x26) &&
                !Sce_flag_test(0x2E))
            {
                dx = (Player_work.position.x >> 8) - st03_event_1c_area;
                dz = (Player_work.position.z >> 8) - st03_event_1c_area_z;
                if ((uint32)dx < st03_event_1c_area_w && (uint32)dz < st03_event_1c_area_d)
                {
                    Sce_event_start(0x1C);
                    Sce_flag_on(0x2E);
                }
            }
            else
            {
                wp->routine_4 = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

void st03_room0_script_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;
    if (wp->routine_4 == 0)
    {
        obj = Open_EM_WORK();
        if (obj != NULL)
        {
            obj->flags_0 = 1;
            obj->kind_2  = 9;
            obj->value_4 = 2;
        }
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_13_and_25_script_2(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x13);
        stcom36_objs_open(0x25);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_15_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        wp->routine_4 = 0xFF;
    }
}

void st03_script_nop(void)
{
}

void st03_room_objs_open_13_and_25_script_3(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x13);
        stcom36_objs_open(0x25);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_15_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_17(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x17);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_18(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x18);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_19(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x19);
        wp->routine_4 = 0xFF;
    }
}

void st03_script_nop_12bc(void)
{
}

void st03_room_objs_open_13(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x13);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_15_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1a(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1A);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1b(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1B);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1c(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1C);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1d(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1D);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1e(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1E);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_1f(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1F);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_20(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x20);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_21(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x21);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_22_script_9(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x22);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_23_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x23);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_24_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x24);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_22_script_10(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x22);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_23_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x23);
        wp->routine_4 = 0xFF;
    }
}

void st03_room_objs_open_24_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x24);
        wp->routine_4 = 0xFF;
    }
}

sint32 st03_room0_first_script(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x235) != 0)
            {
                Sce_flag_on(0x7E2);
                Sce_flag_on(0x7E3);
                Sce_flag_on(0x7E4);
                Sce_flag_on(0x7E8);
            }
            break;
        case 0xFF:
            return 1;
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st03_room1_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x235) != 0))
    {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E8);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st03_room2_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x235) != 0))
    {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E8);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st03_room7_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x238) != 0))
    {
        if (Sce_flag_test(0x239) != 0)
        {
            st03_level_slots_open();
        }
        else
        {
            Sce_flag_on(0x239);
            Sce_slot_open_keep(st03_room7_slots);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st03_room8_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x239) != 0))
    {
        st03_level_slots_open();
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st03_room3_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st03_smoke_columns_open(sint32 set)
{
    ST03_EMIT *emit;

    st03_smoke_columns_on = 1;
    switch (set)
    {
        case 0:
            emit = st03_smoke_column_set_0;
            st03_smoke_sparks[0] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[0][0].width_8,
                                       ST03_EMIT_TBL[0][0].growth_9, ST03_EMIT_TBL[0][0].count_A,
                                       ST03_EMIT_TBL[0][0].rise_C, 0);
            emit++;
            st03_smoke_sparks[1] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[0][1].width_8,
                                       ST03_EMIT_TBL[0][1].growth_9, ST03_EMIT_TBL[0][1].count_A,
                                       ST03_EMIT_TBL[0][1].rise_C, 0);
            emit++;
            st03_smoke_sparks[2] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[0][2].width_8,
                                       ST03_EMIT_TBL[0][2].growth_9, ST03_EMIT_TBL[0][2].count_A,
                                       ST03_EMIT_TBL[0][2].rise_C, 0);
            emit++;
            st03_smoke_sparks[3] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[0][3].width_8,
                                       ST03_EMIT_TBL[0][3].growth_9, ST03_EMIT_TBL[0][3].count_A,
                                       ST03_EMIT_TBL[0][3].rise_C, 0);
            break;
        case 1:
            emit = st03_smoke_column_set_1;
            st03_smoke_sparks[0] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[1][0].width_8,
                                       ST03_EMIT_TBL[1][0].growth_9, ST03_EMIT_TBL[1][0].count_A,
                                       ST03_EMIT_TBL[1][0].rise_C, 0);
            emit++;
            st03_smoke_sparks[1] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[1][1].width_8,
                                       ST03_EMIT_TBL[1][1].growth_9, ST03_EMIT_TBL[1][1].count_A,
                                       ST03_EMIT_TBL[1][1].rise_C, 0);
            emit++;
            st03_smoke_sparks[2] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[1][2].width_8,
                                       ST03_EMIT_TBL[1][2].growth_9, ST03_EMIT_TBL[1][2].count_A,
                                       ST03_EMIT_TBL[1][2].rise_C, 0);
            emit++;
            st03_smoke_sparks[3] =
                st03_smoke_column_open(&emit->pos, ST03_EMIT_TBL[1][3].width_8,
                                       ST03_EMIT_TBL[1][3].growth_9, ST03_EMIT_TBL[1][3].count_A,
                                       ST03_EMIT_TBL[1][3].rise_C, 0);
            break;
    }
}

void st03_smoke_columns_close(void)
{
    sint16 i;
    for (i = 0; i < 4; i++)
    {
        st03_smoke_sparks[i]->routine_0 = 2;
    }
}

void st03_level_slots_open(void)
{
    uint8 state;
    uint8 *count;
    uint8 base;
    uint8 i;
    state = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch (state)
    {
        case 0:
            if (STAGE_GAME_COUNT_62 >= 11)
            {
                Sce_flag_on(0x23A);
                Sce_flag_off(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 1:
            if (STAGE_GAME_COUNT_62 >= 21)
            {
                Sce_flag_off(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 2:
            if (STAGE_GAME_COUNT_62 >= 31)
            {
                Sce_flag_on(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
    }
    if (Game_work.area_no == 8)
    {
        count = &st03_level_slot_counts_room8[state];
        base  = 0xA;
    }
    else
    {
        count = &st03_level_slot_counts[state];
        base  = 2;
    }
    for (i = 0; i < *count; i++)
    {
        Sce_slot_open_keep(&st03_level_slots[base + i]);
    }
}

void st03_event_08_run(STAGE_ROOM *wp)
{
    st03_event_08_tbl[wp->routine_4](wp);
}

void st03_event_08_step_0(STAGE_ROOM_WORK *wp)
{
    ST03_PL *pl;
    ST03_ACTOR *obj;

    pl = ST03_PL_PTR;
    switch (wp->routine_6)
    {
        case 0:
            wp->routine_6++;
            // fall through
        case 1:
            if (!Player_control_off(pl))
            {
                break;
            }
            Sce_script_timer_clear();
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st03_event_08_camera_0;
            wp->script_A4          = (STAGE_ROOM_FUNC *)st03_event_08_script_0;
            wp->routine_6++;
            // fall through
        case 2:
            pl->routine_8   = 3;
            pl->routine_9   = 1;
            pl->fixed_428.x = 0xEE180000;
            pl->fixed_428.y = 0xFFFF0000;
            pl->fixed_428.z = 0x05970000;
            pl->flags_BD |= 0x10;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->anim_448    = 0x30;
            pl->rot_440.x   = 0;
            pl->rot_440.y   = 0;
            pl->rot_440.z   = 0;
            obj             = ST03_SPAWNED_0;
            obj->value_4    = 2;
            obj->routine_0  = 0;
            obj->rotation.y = 0xE77;
            obj             = st03_event_actors[0];
            obj->value_4    = 1;
            obj->routine_0  = 0;
            obj->rotation.y = 0xECE;
            wp->routine_6++;
            break;
        case 3:
            if (ST03_GAME_1 != 2)
            {
                break;
            }
            wp->routine_7 = 1;
            wp->routine_6++;
            Sce_script_timer_clear();
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st03_event_08_camera_1;
            wp->script_A4          = (STAGE_ROOM_FUNC *)st03_event_08_script_1;
            // fall through
        case 4:
            if (((uint8 *)wp->script_A4)[1] == 1)
            {
                wp->routine_6++;
                pl->fixed_428.x = 0xEE180000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x05970000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0x4E7;
                wp->timer_C   = 0xF;
            }
            break;
        case 5:
            if (--wp->timer_C < 0)
            {
                MojiTaskExec2(0, 1);
                wp->routine_6++;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 2);
                wp->routine_6++;
                obj                        = ST03_SPAWNED_0;
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
            }
            // fall through
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                MojiTaskExec2(0, 3);
                wp->routine_6++;
                obj                        = ST03_SPAWNED_0;
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
            }
            // fall through
        case 8:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                wp->routine_6++;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 4;
                *(uint16 *)&obj->routine_2 = 0;
            }
            // fall through
        case 9:
            if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                MojiTaskExec2(0, 4);
                wp->routine_6++;
            }
            break;
        case 10:
            if (!(Moji_flag & 0x08000000))
            {
                wp->timer_C = 8;
                wp->routine_6++;
            }
            break;
        case 11:
            if (--wp->timer_C == 0)
            {
                Player_control_on(pl);
                wp->flags_0        = 0;
                Camera_work.mode_4 = 1;
                Sce_flag_on(3);
                stcom36_objs_end();
                stcom36_objs_open(0);
            }
            break;
    }
    if (wp->routine_6 >= 2 && *(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if ((uint32)(wp->routine_6 - 3) < 8 && Sce_skip_check())
    {
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        Sound_call(0x108, 0, 0);
        wp->routine_6 = 0xB;
        wp->timer_C   = 1;
        Sce_flag_on(0xA);
        pl->fixed_428.x = 0xEE180000;
        pl->fixed_428.y = 0xFFFF0000;
        pl->fixed_428.z = 0x05970000;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
        pl->rot_440.y = 0x4E7;
    }
}

void st03_event_08_step_1(STAGE_ROOM_WORK *wp)
{
    ST03_PL *pl;
    sint32 turn;
    sint16 y;

    pl = ST03_PL_PTR;
    switch (wp->routine_6)
    {
        case 0:
        case 1:
            if (!Player_control_off(pl))
            {
                break;
            }
            wp->routine_7 = 0xA;
            wp->routine_6 += 2;
            pl->routine_8 = 3;
            pl->routine_9 = 1;
            pl->flags_BD |= 0x10;
            pl->pos_438   = pl->position;
            pl->fixed_428 = pl->position_fixed;
            pl->rot_440   = pl->rotation;
            pl->anim_448  = 0x30;
            // fall through
        case 2:
            if (wp->routine_7 != 0)
            {
                wp->routine_7--;
                break;
            }
            y = pl->position.y;
            if (y != Scr_height_check(pl))
            {
                break;
            }
            turn = Muku(&pl->position, &st03_event_08_pl_goal, pl->rotation.y, 0x20);
            if ((sint16)turn == 0)
            {
                pl->anim_448 = 0x30;
                wp->routine_6++;
                MojiTaskExec2(0, 0x1F);
            }
            else
            {
                pl->anim_448  = 0xD;
                pl->rot_440.y = (pl->rot_440.y + turn) & 0xFFF;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Sound_call(0x10E, 0, 0);
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st03_event_08_camera_2;
                wp->script_A4          = st03_event_08_script_2;
                pl->fixed_428.x        = 0xF6400000;
                pl->fixed_428.y        = 0xFFFF0000;
                pl->fixed_428.z        = 0x13C90000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y                               = 0x8C0;
                st03_event_actors[2]->routine_1             = 1;
                *(uint16 *)&st03_event_actors[2]->routine_2 = 0;
                st03_event_actors[2]->rotation.y            = 0x600;
                wp->routine_7                               = 0xA;
                wp->routine_6++;
            }
            break;
        case 4:
            if (((uint8 *)wp->script_A4)[1] == 1)
            {
                if (wp->routine_7 == 0)
                {
                    pl->rot_440.y = (pl->rot_440.y + 0x20) & 0xFFF;
                }
                else
                {
                    wp->routine_7--;
                }
            }
            else if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x20);
            }
            break;
        case 5:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_6 += 2;
                pl->rot_440.y      = 0;
                Camera_work.mode_4 = 1;
                Sce_flag_on(4);
                stcom36_objs_end();
                stcom36_objs_open(1);
            }
            break;
        case 6:
            wp->routine_6++;
            pl->rot_440.y = 0;
            Sce_flag_on(4);
            stcom36_objs_end();
            stcom36_objs_open(1);
            break;
        case 7:
            wp->flags_0 = 0;
            Player_control_on(pl);
            break;
    }
    if (wp->routine_6 == 4 && *(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if ((uint32)(wp->routine_6 - 2) < 4 && Sce_skip_check())
    {
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        Sound_call(0x108, 0, 0);
        if (wp->routine_6 < 4)
        {
            wp->routine_6 = 6;
        }
        else
        {
            wp->routine_6 = 5;
        }
        pl->fixed_428.x = 0xF6400000;
        pl->fixed_428.y = 0xFFFF0000;
        pl->fixed_428.z = 0x13C90000;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
    }
}

void st03_event_08_step_2(STAGE_ROOM_WORK *wp)
{
    STCOM_FIXED_VECTOR vec;
    STCOM_SVECTOR pos;
    ST03_PL *pl;
    ST03_ACTOR *obj;

    pl = ST03_PL_PTR;
    switch (wp->routine_6)
    {
        case 0:
            obj   = st03_event_actors[0];
            pos   = obj->position;
            vec.x = obj->position.x;
            vec.y = obj->position.y - 0x50;
            vec.z = obj->position.z;
            Camera_move_set(&vec, 0x12C, Calc_degree2(&pos, &pl->position) + 0x20,
                            Camera_work.height_14 + 0x61);
            pl->flags_BD |= 0x40;
            pl->flags_0 &= ~2;
            wp->routine_6++;
            break;
        case 1:
            if (Camera_moving() == 0)
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x2D);
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000) && Player_control_off(pl))
            {
                Camera_return_set();
                pl->flags_BD &= ~0x40;
                wp->routine_6++;
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st03_event_08_camera_3;
                wp->script_A4          = (STAGE_ROOM_FUNC *)st03_event_08_script_3;
                MojiTaskExec2(0, 0x2E);
                pl->routine_8   = 3;
                pl->routine_9   = 1;
                pl->fixed_428.x = 0xF4940000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x048C0000;
                pl->flags_BD |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0x82C;
                pl->rot_440.x = 0;
                pl->rot_440.z = 0;
                pl->anim_448  = 0x30;
                stcom36_objs_end();
                stcom36_objs_open(1);
                Sce_flag_off(0x606);
                Sce_flag_off(0x607);
                obj            = st03_event_actors[2];
                obj->value_4   = 1;
                obj->routine_0 = 0;
                obj            = st03_event_actors[3];
                obj->value_4   = 1;
                obj->routine_0 = 0;
                obj            = st03_event_actors[0];
                obj->value_4   = 1;
                obj->routine_0 = 0;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                pl->flags_0 |= 2;
                Sce_script_next();
                obj                        = st03_event_actors[2];
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->timer_C               = st03_event_actors[2]->work_id_1;
            }
            break;
        case 4:
            if (Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                wp->routine_6++;
                MojiTaskExec2(0, 0x2F);
                obj                        = st03_event_actors[2];
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[0];
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x31);
                obj                        = st03_event_actors[2];
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[3];
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x33);
                obj                        = st03_event_actors[2];
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                obj                        = st03_event_actors[3];
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                obj                        = st03_event_actors[2];
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->timer_C               = st03_event_actors[3]->work_id_1;
                obj->value_D               = st03_event_actors[4]->work_id_1;
                wp->timer_C                = 0xC8;
            }
            break;
        case 8:
            if (--wp->timer_C == 0x8C)
            {
                obj                        = st03_event_actors[0];
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                obj->timer_C               = st03_event_actors[4]->work_id_1;
            }
            if (wp->timer_C == 0x50)
            {
                wp->routine_6++;
                obj                        = st03_event_actors[3];
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                obj->timer_C               = st03_event_actors[4]->work_id_1;
            }
            break;
        case 9:
            if (--wp->timer_C < 0)
            {
                Sce_script_next();
                wp->routine_6++;
                pl->fixed_428.x = 0xF5D70000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x04540000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rotation.y = 0x6CC;
                st03_obj_end(3);
                st03_obj_end(4);
                st03_obj_end(1);
                wp->timer_C = 0xB4;
                Sound_call(0x10F, 0, 0);
                st03_event_actors[4]->rotation.y = 0x800;
                st03_event_actors[4]->value_F |= 0x40;
                st03_event_actors[4]->routine_1 = 1;
                st03_event_actors[4]->routine_2 = 0;
                st03_event_actors[4]->routine_3 = 0;
            }
            break;
        case 10:
            if (--wp->timer_C < 0)
            {
                pl->rot_440.y = 0x800;
                wp->routine_6++;
            }
            break;
        case 11:
            Player_control_on(pl);
            Camera_work.mode_4 = 1;
            Camera_reset();
            st03_obj_end(5);
            wp->flags_0 = 0;
            Sce_flag_on(0);
            break;
        case 12:
            Camera_return_set();
            Player_control_on(pl);
            wp->flags_0 = 0;
            Sce_flag_on(0);
            pl->flags_BD &= ~0x40;
            pl->flags_0 |= 2;
            break;
    }
    if ((uint32)(wp->routine_6 - 3) < 8 && *(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if (wp->routine_6 < 11 && Sce_skip_check())
    {
        st03_obj_end(3);
        st03_obj_end(4);
        st03_obj_end(1);
        st03_obj_end(5);
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        Sound_call(0x108, 0, 0);
        if (wp->routine_6 >= 2)
        {
            wp->routine_6 = 0xB;
        }
        else
        {
            wp->routine_6 = 0xC;
        }
        pl->routine_8   = 3;
        pl->routine_9   = 1;
        pl->fixed_428.x = 0xF5D70000;
        pl->fixed_428.y = 0xFFFF0000;
        pl->fixed_428.z = 0x04540000;
        pl->flags_BD |= 0x10;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
        pl->rot_440.x = 0;
        pl->rot_440.y = 0x800;
        pl->rot_440.z = 0;
        pl->anim_448  = 0;
    }
}

void st03_event_08_step_4(STAGE_ROOM_WORK *wp)
{
    STCOM_FIXED_VECTOR vec;
    STCOM_SVECTOR pos;
    ST03_PL *pl;
    ST03_ACTOR *obj;
    ST03_ACTOR *spawned;

    pl = ST03_PL_PTR;
    switch (wp->routine_6)
    {
        case 0:
            spawned = ST03_SPAWNED_0;
            pos     = spawned->position;
            vec.x   = spawned->position.x;
            vec.y   = spawned->position.y - 0x80;
            vec.z   = spawned->position.z;
            Camera_move_set(&vec, 0x140, Calc_degree2(&pos, &pl->position),
                            Camera_work.height_14 - 0x30);
            pl->flags_BD |= 0x40;
            pl->flags_0 &= ~2;
            wp->routine_6++;
            break;
        case 1:
            if (Camera_moving() == 0)
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x5F);
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000) && Player_control_off(pl))
            {
                Camera_return_set();
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st03_event_08_camera_6;
                wp->script_A4          = (STAGE_ROOM_FUNC *)st03_event_08_script_5;
                pl->routine_8          = 3;
                pl->routine_9          = 1;
                pl->fixed_428.x        = 0x18BD0000;
                pl->fixed_428.y        = 0xFFFF0000;
                pl->fixed_428.z        = 0x50290000;
                pl->flags_0 |= 2;
                pl->flags_BD |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0xDE8;
                pl->rot_440.x = 0;
                pl->rot_440.z = 0;
                pl->anim_448  = 0x30;
                stcom36_objs_end();
                stcom36_objs_open(0xD);
                wp->routine_6++;
            }
            break;
        case 3:
            obj                        = st03_event_actors[0];
            obj->routine_1             = 2;
            *(uint16 *)&obj->routine_2 = 0;
            Sound_call(0x150, 0, 0);
            wp->timer_C = 0x5A;
            wp->routine_6++;
            // fall through
        case 4:
            if (--wp->timer_C < 0)
            {
                Sound_call(0x150, 0, 0);
                wp->timer_C = 0x28;
                wp->routine_6++;
            }
            break;
        case 5:
            if (--wp->timer_C < 0)
            {
                obj                        = st03_event_actors[1];
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x609);
                wp->timer_C = 0x14;
                wp->routine_6++;
            }
            break;
        case 6:
            if (--wp->timer_C < 0)
            {
                MojiTaskExec2(0, 0x35);
                wp->routine_6++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                pl->fixed_428.x = 0x18220000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x4F7C0000;
                pl->flags_0 &= ~2;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0x9B2;
                Sce_script_next();
                Sound_call(0x150, 0, 0);
                Sound_call(0x150, 0, 0);
                stcom36_objs_end();
                stcom36_objs_open(0xE);
                wp->routine_6++;
            }
            break;
        case 8:
            obj                        = st03_event_actors[0];
            obj->routine_1             = 2;
            *(uint16 *)&obj->routine_2 = 0;
            obj                        = st03_event_actors[1];
            obj->routine_1             = 2;
            *(uint16 *)&obj->routine_2 = 0;
            obj                        = st03_event_actors[2];
            obj->routine_1             = 2;
            *(uint16 *)&obj->routine_2 = 0;
            wp->timer_C                = 0x14;
            wp->routine_6++;
            break;
        case 9:
            if (--wp->timer_C < 0)
            {
                Sce_flag_on(0x609);
                wp->timer_C = 0x168;
                wp->routine_6++;
                st03_event_08_se = st03_event_08_se_tbl;
            }
            break;
        case 10:
            if (wp->timer_C != 0)
            {
                if (--wp->timer_C != 0 && wp->timer_C == st03_event_08_se->time_0)
                {
                    Sound_call2(st03_event_08_se->se_2, &pl->position);
                    st03_event_08_se++;
                }
            }
            if (wp->timer_C == 0x96)
            {
                MojiTaskExec2(0, 0x36);
                Sce_flag_on(0x609);
                Sound_call(0x15, 0, 0);
            }
            if (wp->timer_C <= 0x5A && !(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                Sce_flag_on(0x609);
            }
            break;
        case 11:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                MojiTaskExec2(0, 0x37);
                wp->routine_6++;
            }
            break;
        case 12:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                stcom36_objs_end();
                stcom36_objs_open(0xF);
                wp->timer_C = 0x1E;
                wp->routine_6++;
                pl->flags_0 |= 2;
            }
            break;
        case 13:
            if (--wp->timer_C < 0)
            {
                Sce_flag_on(0x609);
                wp->timer_C = 0x14;
                wp->routine_6++;
            }
            break;
        case 14:
            if (--wp->timer_C < 0)
            {
                pl->anim_448 = 1;
                wp->timer_C  = 0xC;
                wp->routine_6++;
            }
            break;
        case 15:
            spawned               = ST03_SPAWNED_0;
            st03_event_08_pl_turn = Muku(&pl->pos_438, &spawned->position, pl->rot_440.y, 0x50);
            pl->rot_440.y         = (pl->rot_440.y + st03_event_08_pl_turn) & 0xFFF;
            Pl_pos_set(pl, 0x200, 0, 0);
            if (--wp->timer_C < 0)
            {
                MojiTaskExec2(0, 0x39);
                pl->anim_448  = 0x32;
                pl->rot_440.y = 0x800;
                wp->routine_6++;
            }
            break;
        case 16:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                Player_control_on(pl);
                wp->flags_0        = 0;
                Camera_work.mode_4 = 1;
                Camera_reset();
                stcom36_objs_end();
                Sce_flag_on(6);
                Sce_flag_on(0xB);
                stcom36_objs_open(0x10);
            }
            break;
        case 17:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                Camera_return_set();
                Player_control_on(pl);
                wp->flags_0 = 0;
                stcom36_objs_end();
                Sce_flag_on(6);
                Sce_flag_on(0xB);
                stcom36_objs_open(0x10);
            }
            break;
    }
    if ((uint32)(wp->routine_6 - 3) < 13 && *(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if (wp->routine_6 < 16 && Sce_skip_check())
    {
        Sce_flag_on(0x607);
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        Sound_call(0x108, 0, 0);
        if (wp->routine_6 >= 2)
        {
            wp->routine_6 = 0x10;
        }
        else
        {
            wp->routine_6 = 0x11;
        }
        pl->routine_8   = 3;
        pl->routine_9   = 1;
        pl->fixed_428.x = 0x18820000;
        pl->fixed_428.y = 0xFFFF0000;
        pl->fixed_428.z = 0x510A0000;
        pl->flags_BD |= 0x10;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
        pl->rot_440.x = 0;
        pl->rot_440.y = 0x800;
        pl->rot_440.z = 0;
    }
}

void st03_event_08_step_3(STAGE_ROOM_WORK *wp)
{
    ST03_PL *pl;
    ST03_ACTOR *spawned;
    ST03_ACTOR *obj;
    sint16 turn;
    sint32 value; // the angle, then the timer: one variable keeps both in v0

    obj     = ST03_SPAWNED_0;
    spawned = obj;
    pl      = ST03_PL_PTR;
    switch (wp->routine_6)
    {
        case 0:
            if (!Player_control_off(pl))
            {
                break;
            }
            stcom36_objs_open(0xB);
            Sce_script_timer_clear();
            Sce_camera_start(0, 0, 0);
            if (Sce_flag_test(0x16))
            {
                Sce_camera_work.cmd_C0 = st03_event_08_camera_5;
            }
            else
            {
                Sce_camera_work.cmd_C0 = st03_event_08_camera_4;
            }
            wp->script_A4 = (STAGE_ROOM_FUNC *)st03_event_08_script_4;
            wp->routine_6++;
            MojiTaskExec2(0, 0x5E);
            // fall through
        case 1:
            pl->routine_8 = 3;
            pl->routine_9 = 1;
            pl->flags_BD |= 0x10;
            if (Sce_flag_test(0x16))
            {
                pl->fixed_428.x = 0x1CDC0000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x50400000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                value         = 0x59C;
                pl->rot_440.y = value;
                value         = 0xA;
            }
            else
            {
                pl->fixed_428.x = 0x170B0000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x5E9F0000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                value         = 0x1D1;
                pl->rot_440.y = value;
                value         = 0xC;
            }
            pl->rot_440.x = 0;
            pl->rot_440.z = 0;
            wp->timer_C   = value;
            pl->anim_448  = 0x30;
            wp->routine_6++;
            break;
        case 2:
            if (ST03_GAME_1 != 2)
            {
                break;
            }
            wp->routine_6++;
            pl->anim_448 = 1;
            // fall through
        case 3:
            Pl_pos_set(pl, 0x200, 0, 0);
            if (wp->timer_C == 5)
            {
                Sce_script_next();
                spawned->routine_1             = 3;
                *(uint16 *)&spawned->routine_2 = 0;
            }
            if (--wp->timer_C == 0)
            {
                pl->anim_448 = 0x30;
                wp->routine_6++;
            }
            break;
        case 4:
            if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                MojiTaskExec2(0, 0x47);
                stcom36_objs_end();
                stcom36_objs_open(0xC);
                obj = ST03_SPAWNED_0;
                if (Sce_flag_test(0x16))
                {
                    obj->rotation.y = 0xBB8;
                }
                else
                {
                    obj->rotation.y = 0x767;
                }
                obj = st03_event_actors[0];
                if (Sce_flag_test(0x16))
                {
                    obj->rotation.y = 0x800;
                }
                else
                {
                    obj->rotation.y = 0x727;
                }
                Camera_work.mode_4 = 1;
                wp->timer_C        = 0x1E;
                wp->routine_6++;
            }
            break;
        case 5:
            if (--wp->timer_C == 0)
            {
                pl->anim_448 = 0xD;
                wp->routine_6++;
            }
            break;
        case 6:
            turn          = Muku(&pl->pos_438, &obj->position, pl->rot_440.y, 0x20);
            pl->rot_440.y = (pl->rot_440.y + turn) & 0xFFF;
            if (turn == 0)
            {
                pl->anim_448 = 0x31;
                wp->timer_C  = 0x1E;
                wp->routine_6++;
            }
            break;
        case 7:
            if ((wp->timer_C == 0 || --wp->timer_C == 0) && !(Moji_flag & 0x08000000))
            {
                Player_control_on(pl);
                wp->flags_0 = 0;
                Sce_flag_on(0x17);
            }
            break;
    }
    if (wp->routine_6 != 0)
    {
        if (wp->routine_6 < 5 && *(uint8 *)wp->script_A4 != 0xFF)
        {
            wp->script_A4[1](wp);
        }
        if (wp->routine_6 != 0 && wp->routine_6 < 7 && Sce_skip_check())
        {
            if (wp->routine_6 < 5)
            {
                Camera_work.mode_4 = 1;
            }
            MojiTaskKill();
            Message_event_clear();
            Cd_subcmd(0, 1, 0);
            Sound_se_stop_all();
            Sound_call(0x108, 0, 0);
            wp->routine_6 = 7;
            wp->timer_C   = 0;
            pl->routine_8 = 3;
            pl->routine_9 = 1;
            pl->flags_BD |= 0x10;
            if (Sce_flag_test(0x16))
            {
                pl->fixed_428.x = 0x1BDA0000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x50FD0000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0x315;
            }
            else
            {
                pl->fixed_428.x = 0x16100000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x5D7D0000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_440.y = 0xFCF;
            }
            pl->rot_440.x = 0;
            pl->rot_440.z = 0;
            stcom36_objs_end();
            stcom36_objs_open(0xC);
            obj = ST03_SPAWNED_0;
            if (Sce_flag_test(0x16))
            {
                obj->rotation.y = 0xBB8;
            }
            else
            {
                obj->rotation.y = 0x767;
            }
            obj = st03_event_actors[0];
            if (Sce_flag_test(0x16))
            {
                obj->rotation.y = 0x800;
            }
            else
            {
                obj->rotation.y = 0x727;
            }
        }
    }
}
