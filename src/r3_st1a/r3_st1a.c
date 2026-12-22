#include "common.h"
#include "st1a.h"

// Installs the stage's slot routine tables.
void st1a_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st1a_em_kind_tbl;
    STAGE_TABLE_5A4      = st1a_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st1a_shl_kind_tbl;
    STAGE_TABLE_48       = st1a_w48_kind_tbl;
    STAGE_TABLE_24       = st1a_eve_kind_tbl;
    STAGE_TABLE_50       = st1a_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st1a_room_init(void)
{
    STAGE_MAP_WORK *mw;
    sint32 room;
    void *spawns;
    STAGE_PL_VIEW *pl;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st1a_room_layer_tbl[Game_work.area_no]);
    room      = Game_work.area_no;
    mw->w     = STAGE_MAP_TBL[room].w;
    mw->h     = STAGE_MAP_TBL[room].h;
    mw->x0    = STAGE_MAP_TBL[room].x0;
    mw->z0    = STAGE_MAP_TBL[room].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[room].cells;
    mw->info  = STAGE_CELL_INFO;
    pl        = &STAGE_PL;
    switch (room)
    {
        case 2:
        case 0xB:
        case 0xF:
            if (STAGE_SCENE_BYTE(0) != 0 && STAGE_SCENE_BYTE(1) != 0)
            {
                pl->weapon_mode     = -1;
                pl->weapon_right_no = 0;
                pl->weapon_left_no  = 1;
                Pl00_shot_enable_off(pl);
                Pl00_shot_enable_on(pl);
                break;
            }
            // fall through
        default:
            pl->weapon_mode = 1;
            break;
    }
    spawns                    = st1a_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st1a_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st1a_room_shade_tbl[st1a_room_shade_idx[Game_work.area_no]],
                 st1a_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(st1a_room_automap_tbl[Game_work.area_no]);
    st1a_room_reset();
}

// Resets the room script's routines.
void st1a_room_reset(void)
{
    Room_work_1 = 0;
}

// Runs the current room's script.
void st1a_room_script(void)
{
    st1a_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st1a_room0_script_0(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (Game_work.sce_no == 8)
            {
                wp->routine_4 = 1;
            }
            else
            {
                wp->routine_4 = 0xFF;
            }
            break;
        case 1:
            if (Sce_flag_test(0x56))
            {
                Sce_no_advance();
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1a_room1_script_0(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos = {0, 0, 0x200, 0};

    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x35))
            {
                Map_obj_model_swap(Scr_cell_get(&pos), 0x31500);
                wp->routine_4 = 0xFF;
            }
            else
            {
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x604))
            {
                Sce_flag_on(0x35);
                Sce_event_start(0x43);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1a_room2_script_0(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x57))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_slot_open_list(st1a_room2_script_0_list);
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x57))
            {
                Sce_flag_on(0x57);
                Sce_event_start(0x44);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1a_room3_script_0(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st1a_script_nop(void)
{
}

void st1a_room5_script_0(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st1a_script_nop_c8c(void)
{
}

void st1a_script_nop_c94(void)
{
}

void st1a_script_nop_c9c(void)
{
}
