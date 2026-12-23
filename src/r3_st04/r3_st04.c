#include "common.h"
#include "st04.h"

#ifdef __wasm32__
void stcom36_objs_open(sint8 room);
#endif

// Installs the stage's slot routine tables.
void st04_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st04_em_kind_tbl;
    STAGE_TABLE_5A4 = st04_w5a4_kind_tbl;
    STAGE_TABLE_10C = st04_shl_kind_tbl;
    STAGE_TABLE_48  = st04_w48_kind_tbl;
    STAGE_TABLE_24  = st04_eve_kind_tbl;
    STAGE_TABLE_50  = st04_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st04_room_init(void)
{
    ST04_PL_WORK *pl;
    void *spawn;
    sint16 *cells;

    Map_layer_set(st04_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    pl                        = ST04_PL;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    if (Game_work.area_no == 0)
    {
        if (Sce_flag_test(6) && !Sce_flag_test(0x2C))
        {
            st04_room0_exit1_room = 1;
        }
        else
        {
            st04_room0_exit1_room = 0;
        }
        if (STAGE_GAME_SCE_NO < 7)
        {
            st04_room0_exit0_stage = 3;
        }
        else
        {
            st04_room0_exit0_stage = 0x1B;
        }
    }
    pl->value_44E             = 0;
    spawn                     = st04_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st04_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st04_room_shade_tbl[st04_room_shade_idx[Game_work.area_no]],
                 st04_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st04_room_reset();
}

// Locks the exits for Game_work.sce_no and resets the room script's routines.
void st04_room_reset(void)
{
    Sce_exit_lock_list(st04_exit_lock_ids, st04_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    if (STAGE_GAME_SCE_NO == 0)
    {
        if (Sce_flag_test(2))
        {
            Sce_exit_lock_list(st04_exit_lock_ids, st04_exit_lock_tbl[13]);
        }
        else if (Sce_flag_test(0x46))
        {
            Sce_exit_lock_list(st04_exit_lock_ids, st04_exit_lock_tbl[12]);
        }
    }
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st04_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st04_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st04_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st04_room0_script_0(STAGE_ROOM *wp)
{
    ST04_ACTOR *lead;
    ST04_ACTOR *ep;

    switch (wp->routine_4)
    {
        case 0:
            Sce_flag_on(0xD);
            Sce_flag_off(0x16);
            if (Sce_flag_test(0xC))
            {
                Sce_flag_on(0x609);
                Sce_flag_on(0x60A);
                Sce_flag_on(0x60B);
                Sce_flag_on(0x60C);
                Sce_flag_on(0x60D);
            }
            if (Sce_flag_test(9))
            {
                stcom36_objs_open(4);
                wp->routine_4 = 0xFF;
                st04_obj_end(1);
            }
            else if (Sce_flag_test(0xF))
            {
                stcom36_objs_open(4);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(6))
            {
                stcom36_objs_open(3);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(1))
            {
                stcom36_objs_open(0x21);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x20))
            {
                stcom36_objs_open(0x22);
                st04_obj_end(2);
                st04_obj_end(3);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x46))
            {
                stcom36_objs_open(2);
                if (!Sce_flag_test(0x20))
                {
                    lead        = Sce_slot_open_keep(&st04_room0_slots[0]);
                    ep          = Sce_slot_open_keep(&st04_room0_slots[1]);
                    ep->goal_C4 = lead->position;
                    ep          = Sce_slot_open_keep(&st04_room0_slots[2]);
                    ep->goal_C4 = lead->position;
                    Sce_slot_open_keep(&st04_room0_slots[3]);
                    wp->routine_4 = 10;
                }
                else
                {
                    wp->routine_4 = 0xFF;
                }
            }
            else if (Sce_flag_test(0xC))
            {
                stcom36_objs_open(1);
                wp->routine_4 = 0xFF;
            }
            else
            {
                stcom36_objs_open(0);
                wp->routine_4 = 0xFF;
            }
            break;
        case 10:
            if (Player_work.position.z < 0xE00)
            {
                wp->routine_4 = 0xB;
                wp->routine_5 = Player_work.routine_1 != 1;
            }
            break;
        case 11:
            if (Player_control_off(&Player_work))
            {
                Player_work.routine_0   = 3;
                Player_work.routine_1   = 0;
                Player_work.demo_seq_no = 0x30;
                Player_work.value_C     = 0;
                if (wp->routine_5 == 0)
                {
                    Sce_flag_on(0x60F);
                }
                else
                {
                    Sce_flag_on(0x610);
                }
                wp->routine_4 = 0xC;
            }
            break;
        case 12:
            if (!Sce_flag_test(0x60F) && !Sce_flag_test(0x610))
            {
                wp->routine_4 = 10;
                wp->routine_5 = 0;
            }
            else if (Sce_flag_test(0x20))
            {
                st04_obj_end(2);
                st04_obj_end(3);
                stcom36_objs_open(0x1C);
                wp->routine_4 = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

void st04_room1_script_0(STAGE_ROOM *wp)
{
    sint32 set;

    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(1))
        {
            stcom36_objs_open(7);
            st04_obj_end(1);
            st04_obj_end(2);
        }
        else
        {
            if (Sce_flag_test(0x46))
            {
                set = 7;
            }
            else if (Sce_flag_test(0xC))
            {
                set = 6;
            }
            else
            {
                set = 5;
            }
            stcom36_objs_open(set);
        }
        if (Sce_flag_test(0x22))
        {
            stcom36_objs_open(0x36);
        }
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_18(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x18);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_b(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xB);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_c_script_0(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xC);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2f(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2F);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(8);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_d(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xD);
        wp->routine_4 = 0xFF;
    }
}

void st04_room2_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_20(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x20);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_c_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xC);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(9);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_e_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xE);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_19_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x19);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_10_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x10);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_13_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x13);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_30_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x30);
        wp->routine_4 = 0xFF;
    }
}

void st04_room0_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(9);
        wp->routine_4++;
    }
}

void st04_room_objs_open_e_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xE);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_19_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x19);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_10_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x10);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_13_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x13);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_30_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x30);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_a_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xA);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_f_and_37_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xF);
        stcom36_objs_open(0x37);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_1a_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1A);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_11_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x11);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_14_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x14);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_31_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x31);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_a_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xA);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_f_and_37_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xF);
        stcom36_objs_open(0x37);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_1a_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1A);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_11_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x11);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_14_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x14);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_31_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x31);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_15_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_17_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x17);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_1b_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1B);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_12_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x12);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_16_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x16);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_32_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x32);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_15_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_17_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x17);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_1b_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1B);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_12_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x12);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_16_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x16);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_32_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x32);
        wp->routine_4 = 0xFF;
    }
}

void st04_room0_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1D);
        if (Sce_flag_test(0x22E) != 0)
        {
            st04_obj_end(3);
        }
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_23(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x23);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_26(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x26);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_29(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x29);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2C);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_33(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x33);
        wp->routine_4 = 0xFF;
    }
}

void st04_room0_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1E);
        if (Sce_flag_test(0x22E) != 0)
        {
            st04_obj_end(3);
        }
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_24(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x24);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_27(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x27);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2a(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2A);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2d(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2D);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_34(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x34);
        wp->routine_4 = 0xFF;
    }
}

void st04_room0_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1F);
        if (Sce_flag_test(0x22E) != 0)
        {
            st04_obj_end(3);
        }
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_25(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x25);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_28(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x28);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2b(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2B);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_2e(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x2E);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_35(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x35);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_38(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x38);
        wp->routine_4 = 0xFF;
    }
}

void st04_room_objs_open_39(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x39);
        wp->routine_4 = 0xFF;
    }
}

sint32 st04_room0_first_script(void)
{
    if (Sce_flag_test(0x235) != 0)
    {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E5);
        Sce_flag_on(0x7E6);
        Sce_flag_on(0x7E7);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st04_room1_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st04_event_09_run(STAGE_ROOM *wp)
{
    st04_event_09_tbl[wp->routine_4](wp);
}

void st04_event_09_step_0(STAGE_ROOM *wp)
{
    if (wp->routine_6 == 0)
    {
        Sce_script_timer_clear();
        Sce_camera_start(0, 0, 0);
        Sce_camera_work.cmd_C0 = st04_event_09_camera_0;
        wp->script_A4          = st04_event_09_script_0;
        wp->routine_6++;
    }
    if (*(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st04_event_09_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl))
            {
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st04_event_09_camera_1;
                wp->script_A4          = st04_event_09_script_1;
                STAGE_PL.routine_0     = 3;
                STAGE_PL.routine_1     = 1;
                STAGE_PL.fixed_428.x   = -0x20 << 16;
                STAGE_PL.fixed_428.y   = -1 << 16;
                STAGE_PL.fixed_428.z   = 0x130 << 16;
                STAGE_PL.flags_bd |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_y = 0;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.demo_seq_no = 0x30;
                wp->timer_C          = 10;
                wp->routine_6++;
                MojiTaskExec2(1, 0);
            }
            break;
        case 1:
            if (--wp->timer_C < 0)
            {
                STAGE_PL.demo_seq_no = 0x32;
                wp->routine_6++;
            }
            if (!(Moji_flag & 0x80000000))
            {
                Camera_work.mode_4 = 1;
                wp->flags_0        = 0;
                Player_control_on(pl);
            }
            break;
        case 2:
            if (STAGE_PL.step_ctl < 0)
            {
                wp->timer_C = (rand() & 0x1F) + 0x10;
                wp->routine_6--;
            }
            if (!(Moji_flag & 0x80000000))
            {
                Camera_work.mode_4 = 1;
                wp->flags_0        = 0;
                Player_control_on(pl);
            }
            break;
    }
    if (wp->routine_6 != 0 && *(uint8 *)wp->script_A4 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}
