#include "common.h"
#include "st0f.h"

// Installs the stage's slot routine tables.
void st0f_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st0f_em_kind_tbl;
    STAGE_TABLE_5A4      = st0f_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st0f_shl_kind_tbl;
    STAGE_TABLE_48       = st0f_w48_kind_tbl;
    STAGE_TABLE_24       = st0f_eve_kind_tbl;
    STAGE_TABLE_50       = st0f_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st0f_room_init(void)
{
    void *spawn;
    sint16 *cells;

    STAGE_MAP_WORK_PTR->w      = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h      = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0     = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0     = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->x1     = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1     = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                = STAGE_MAP_TBL[Game_work.value_51].cells;
    STAGE_PL_BYTE(0x44E) = 0;
    spawn                = st0f_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->info   = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells  = cells;
    STAGE_MAP_WORK_PTR->exits  = st0f_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st0f_room_shade_tbl[st0f_room_shade_idx[Game_work.value_51]],
                 st0f_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st0f_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.value_52 and resets the room script's
// routines.
void st0f_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st0f_exit_lock_ids, st0f_exit_lock_tbl[STAGE_GAME_VALUE_52]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st0f_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st0f_first_script_tbl[Game_work.value_51](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st0f_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
    }
}

void st0f_room0_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_script_0_list);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_script_nop(void)
{
}

void st0f_room_list_open_35c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_35c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_script_0_list);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_1(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_script_1_list);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_script_nop_458(void)
{
}

void st0f_room_list_open_460(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_460);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_1(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_2(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_2);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_script_nop_52c(void)
{
}

void st0f_room_list_open_534(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_534);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_2(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_2);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_3(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_2);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_script_nop_630(void)
{
}

void st0f_room_list_open_638(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_534);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_3(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_2);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_4(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_2);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_script_nop_734(void)
{
}

void st0f_room_list_open_73c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_73c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_4(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_4);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_5(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_2);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_script_nop_838(void)
{
}

void st0f_room_list_open_840(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_73c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_5(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_4);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_6(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_6);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_room_list_open_93c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_93c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_6(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_6);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_7(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_list_6);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_room_list_open_a38(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_93c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_7(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_list_6);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_8(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_script_8_list);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_room_list_open_b34(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_b34);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_8(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_script_8_list);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_9(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_script_9_list);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_room_list_open_c30(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_c30);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_9(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_script_9_list);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st0f_room0_script_10(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room0_script_10_list);
            wp->routine_4 = 0xE1;
            break;
    }
}

void st0f_room_list_open_d2c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0f_room_list_d2c);
        wp->routine_4 = 0xFF;
    }
}

void st0f_room3_script_10(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
        case 1:
            Sce_slot_open_list(st0f_room3_script_10_list);
            wp->routine_4 = 0xFF;
            break;
    }
}

sint32 st0f_room0_first_script(void)
{
    if (Room_work.routine_4 == 0 && Sce_flag_test(0x27) && Sce_flag_test(0x207) &&
        !Sce_flag_test(0x545))
    {
        Sce_slot_open_keep(st0f_room0_slots);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st0f_room1_first_script(STAGE_ROOM_WORK *wp)
{
    ST0F_SCENE_SLOT *slot;

    switch (wp->routine_4)
    {
        case 0:
            if (STAGE_GAME_VALUE_52 >= 2)
            {
                slot = Sce_slot_open_keep(st0f_room1_slots_1);
                wp->routine_4++;
                if (Sce_flag_test(0x212) && !Sce_flag_test(0x214))
                {
                    STAGE_PL_BYTE(0xBD) |= 0x40;
                    slot->value_3 = 2;
                    return 1;
                }
                if (Sce_flag_test(0x209) && !Sce_flag_test(0x211) && Sce_flag_test(0x545))
                {
                    Sce_slot_open_keep(st0f_room1_slots_0);
                }
                return 1;
            }
            break;
        case 1:
            return 1;
        case 2: // the empty case shapes retail's compare tree
            break;
    }
    wp->routine_4 = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st0f_room2_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}
