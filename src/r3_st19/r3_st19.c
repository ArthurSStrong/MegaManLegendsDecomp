#include "common.h"
#include "st19.h"

// Installs the stage's slot routine tables.
void st19_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st19_em_kind_tbl;
    STAGE_TABLE_5A4      = st19_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st19_shl_kind_tbl;
    STAGE_TABLE_48       = st19_w48_kind_tbl;
    STAGE_TABLE_24       = st19_eve_kind_tbl;
    STAGE_TABLE_50       = st19_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st19_room_init(void)
{
    STAGE_MAP_WORK *mw;
    STAGE_MAP *map;
    void *spawns;
    STAGE_PL_VIEW *pl;

    mw  = STAGE_MAP_WORK_PTR;
    map = &STAGE_MAP_TBL[Game_work.value_51];
    Map_layer_set(st19_room_layer_tbl[Game_work.value_51]);
    mw->w     = map->w;
    mw->h     = map->h;
    mw->x0    = map->x0;
    mw->z0    = map->z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = map->cells;
    mw->info  = STAGE_CELL_INFO;
    pl        = &STAGE_PL;
    switch (Game_work.value_51)
    {
        case 0:
            STAGE_PL.value_44E = 1;
            break;
        case 3:
            Sce_flag_on(0x31D);
            // fall through
        default:
            pl->value_44E = 0;
            break;
    }
    spawns                    = st19_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st19_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st19_room_shade_tbl[st19_room_shade_idx[Game_work.value_51]],
                 st19_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st19_room_reset();
}

// Sets up the room's scene flags and restarts its script.
void st19_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st19_exit_lock_ids, st19_exit_lock_tbl[STAGE_GAME_VALUE_52]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st19_room_script(void)
{
    st19_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
}

void st19_room0_script_0(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x52))
            {
                Player_work.flags_bd |= 0x40;
                wp->routine_4++;
            }
            break;
        case 1:
            Sound_fade_start(0x10);
            Fade_start(0xD);
            wp->routine_4++;
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Sce_event_start(0x42);
                wp->routine_4++;
            }
            break;
    }
}

void st19_room1_script_0(STAGE_ROOM *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x34) != 0))
    {
        Sce_event_start(0x41);
        wp->routine_4++;
    }
}
