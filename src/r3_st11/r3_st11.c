#include "common.h"
#include "st11.h"

// Installs the stage's slot routine tables.
void st11_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st11_em_kind_tbl;
    STAGE_TABLE_5A4 = st11_w5a4_kind_tbl;
    STAGE_TABLE_10C = st11_shl_kind_tbl;
    STAGE_TABLE_48  = st11_w48_kind_tbl;
    STAGE_TABLE_24  = st11_eve_kind_tbl;
    STAGE_TABLE_50  = st11_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st11_room_init(void)
{
    void *spawn;
    sint16 *cells;

    Map_layer_set(st11_room_layer_tbl[Game_work.value_51]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.value_51].cells;
    STAGE_PL_BYTE(0x44E)      = 1;
    spawn                     = st11_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st11_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st11_room_shade_tbl[st11_room_shade_idx[Game_work.value_51]],
                 st11_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st11_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.value_52 and resets the room
// script's routines.
void st11_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st11_exit_lock_ids, st11_exit_lock_tbl[STAGE_GAME_VALUE_52]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st11_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st11_first_script_tbl[Game_work.value_51](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st11_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
    }
}

void st11_room0_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_script_1_list);
        wp->routine_4++;
    }
}

void st11_room0_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_list);
        Sce_slot_close(0);
        Sce_slot_close(1);
        wp->routine_4++;
    }
}

void st11_room0_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_list);
        wp->routine_4++;
    }
}

void st11_room0_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_script_8_list);
        wp->routine_4++;
    }
}

void st11_room0_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_script_9_list);
        wp->routine_4++;
    }
}

void st11_room0_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st11_room0_script_10_list);
        wp->routine_4++;
    }
}

// Until scene flag 0x1FF is set: opens two extra slots by scene flags, then sets 0x1FF.
sint32 st11_first_script(void)
{
    if (Room_work.routine_4 == 0)
    {
        if (Sce_flag_test(0x21B) && !Sce_flag_test(0x22B))
        {
            Sce_slot_open_keep(st11_first_script_slots_0);
        }
        if (!Sce_flag_test(0x23C))
        {
            Sce_slot_open_keep(st11_first_script_slots_1);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}
