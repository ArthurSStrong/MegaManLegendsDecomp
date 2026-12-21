#include "common.h"
#include "st10.h"

void st10_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st10_em_kind_tbl;
    STAGE_TABLE_5A4 = st10_w5a4_kind_tbl;
    STAGE_TABLE_10C = st10_shl_kind_tbl;
    STAGE_TABLE_48  = st10_w48_kind_tbl;
    STAGE_TABLE_24  = st10_eve_kind_tbl;
    STAGE_TABLE_50  = st10_w50_kind_tbl;
}

#ifdef __wasm32__
void st10_room_reset(void);
#endif

// Sets up the current room: map, spawns.
void st10_room_init(void)
{
    STAGE_PL_VIEW *pl;
    void *spawn;
    sint16 *cells;
    Map_layer_set(st10_room_layer_tbl[Game_work.value_51]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.value_51].cells;
    pl                        = &STAGE_PL;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    if (!Sce_flag_test(0x21B) && Sce_flag_test(0x21A) && STAGE_GAME_COUNT_62 >= 11)
    {
        Sce_flag_on(0x21B);
    }
    if (!Sce_flag_test(0x218) && Sce_flag_test(0x217) && STAGE_GAME_COUNT_62 >= 11)
    {
        Sce_flag_on(0x218);
    }
    if (Game_work.value_51 == 0)
    {
        if (Sce_flag_test(0x21B))
        {
            st10_room0_spawn_3 = st10_room0_spawn_3_21b;
            Map_obj_model_swap(Scr_cell_get(&st10_room_swap_cell), 0x180300);
        }
        else if (Sce_flag_test(0x218))
        {
            st10_room0_spawn_3 = st10_room0_spawn_3_218;
            Map_obj_model_swap(Scr_cell_get(&st10_room_swap_cell), 0x180200);
        }
        pl->value_44E = 1;
    }
    else
    {
        pl->value_44E = 0;
    }
    spawn                     = st10_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st10_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st10_room_shade_tbl[st10_room_shade_idx[Game_work.value_51]],
                 st10_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st10_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.value_52 and resets the room script's
// routines.
void st10_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
    Sce_slot_list_clear();
    Sce_exit_lock_list(st10_exit_lock_ids, st10_exit_lock_tbl[STAGE_GAME_VALUE_52]);
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st10_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st10_first_script_tbl[Game_work.value_51](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st10_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
    }
}

void st10_room0_script_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *slot;

    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room0_script_1_list);
        if (!Sce_flag_test(0x48))
        {
            Sce_event_start(0x63);
            Sce_flag_on(0x48);
        }
        else
        {
            slot = Sce_slot_open(st10_room0_slots_0);
            slot->flags_6 &= ~0x20;
        }
        wp->routine_4++;
    }
}

void st10_script_nop(void)
{
}

void st10_room4_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room4_script_1_list);
        wp->routine_4++;
    }
}

void st10_room5_script(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room5_script_list);
        wp->routine_4++;
    }
}

void st10_room0_script(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room0_script_list);
        wp->routine_4++;
    }
}
