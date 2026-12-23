#include "common.h"
#include "st0d.h"

void st0d_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st0d_em_kind_tbl;
    STAGE_TABLE_5A4 = st0d_w5a4_kind_tbl;
    STAGE_TABLE_10C = st0d_shl_kind_tbl;
    STAGE_TABLE_48  = st0d_w48_kind_tbl;
    STAGE_TABLE_24  = st0d_eve_kind_tbl;
    STAGE_TABLE_50  = st0d_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st0d_room_init(void)
{
    void *spawn;
    sint16 *cells;
    Map_layer_set(st0d_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_PL_BYTE(0x44E)      = 0;
    spawn                     = st0d_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st0d_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st0d_room_shade_tbl[st0d_room_shade_idx[Game_work.area_no]],
                 st0d_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    *(uint32 *)&Room_work.routine_4 = 0;
    st0d_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.sce_no and resets the room script's
// routines.
void st0d_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st0d_exit_lock_ids, st0d_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st0d_room_script(void)
{
    st0d_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st0d_room0_script_2(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_list_2);
        st0d_room0_state_set(0);
        wp->routine_4++;
    }
}

void st0d_room1_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_list_2);
        if (Sce_flag_test(0x31) == 0)
        {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0)
        {
            Sce_flag_on(0x7E3);
        }
        wp->routine_5++;
    }
}

void st0d_room0_script_3(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_list_2);
        st0d_room0_state_set(0);
        wp->routine_4++;
    }
}

void st0d_room1_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_list_2);
        if (Sce_flag_test(0x31) == 0)
        {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0)
        {
            Sce_flag_on(0x7E3);
        }
        wp->routine_5++;
    }
}

void st0d_room0_script_4(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st0d_room0_script_4_list);
            st0d_room0_state_set(1);
            wp->routine_4++;
            break;
        case 1:
            if (!(Moji_flag & 0x8000000) && Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                st0d_room0_entry_set(0xD, 4);
                wp->routine_4++;
            }
            break;
    }
}

void st0d_room1_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_list_2);
        if (Sce_flag_test(0x31) == 0)
        {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0)
        {
            Sce_flag_on(0x7E3);
        }
        wp->routine_5++;
    }
}

void st0d_room4_script_4(void)
{
    if (Sce_flag_test(0x11) == 0)
    {
        Sce_flag_on(0x11);
        Sce_event_start(0x20);
        Sce_flag_select(0x2EA);
    }
}

void st0d_room0_script_5(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st0d_room0_script_5_list);
            st0d_room0_state_set(2);
            wp->routine_4 = 1;
            break;
        case 1:
            if (Sce_flag_test(0x605))
            {
                Sce_event_start(0x22);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st0d_room1_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_script_5_list);
        if (Sce_flag_test(0x31) == 0)
        {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0)
        {
            Sce_flag_on(0x7E3);
        }
        wp->routine_5++;
    }
}

void st0d_room0_script_6(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_list_6);
        st0d_room0_state_set(3);
        wp->routine_4++;
    }
}

void st0d_room1_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_list_6);
        wp->routine_5++;
    }
}

void st0d_room0_script_7(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_list_6);
        st0d_room0_state_set(3);
        wp->routine_4++;
    }
}

void st0d_room1_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_list_6);
        wp->routine_5++;
    }
}

void st0d_room0_script_8(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_script_8_list);
        st0d_room0_state_set(3);
        wp->routine_4++;
    }
}

void st0d_room1_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_script_8_list);
        wp->routine_5++;
    }
}

void st0d_room0_script_9(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_script_9_list);
        st0d_room0_state_set(3);
        wp->routine_4++;
    }
}

void st0d_room1_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_script_9_list);
        wp->routine_5++;
    }
}

void st0d_room0_script_10(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0d_room0_script_10_list);
        st0d_room0_state_set(3);
        wp->routine_4++;
    }
}

void st0d_room1_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_5 == 0)
    {
        Sce_slot_open_list(&st0d_room1_script_10_list);
        wp->routine_5++;
    }
}

void st0d_room0_state_set(sint32 arg)
{
    uint32 key        = 0x1100;
    STCOM_SVECTOR pos = {0x100, 0, 0, 0};
    ST0D_ACTOR *obj;

    switch (arg)
    {
        case 0:
            break;
        case 1:
            break;
        case 2:
            key = 0x1200;
            obj = (ST0D_ACTOR *)Open_SHL_WORK();
            if (obj != NULL)
            {
                obj->flags_0          = 1;
                obj->kind_2           = 0x12;
                obj->variant_3        = 3;
                obj->position.x       = 0x700;
                obj->position.y       = -1;
                obj->position_fixed.x = obj->position.x << 16;
                obj->rotation.z       = 0;
                obj->rotation.x       = 0;
                obj->position.z       = -0x4AA;
                obj->position_fixed.y = obj->position.y << 16;
                obj->timer_C          = 0;
                obj->position_fixed.z = obj->position.z << 16;
                if (Sce_flag_test(0x12))
                {
                    obj->value_D = 0;
                }
                else
                {
                    obj->value_D = 1;
                }
                obj->rotation.y = 0;
            }
            break;
        case 3:
            key = 0x1200;
            obj = (ST0D_ACTOR *)Open_SHL_WORK();
            if (obj != NULL)
            {
                obj->flags_0          = 1;
                obj->kind_2           = 0x12;
                obj->rotation.z       = 0;
                obj->variant_3        = 3;
                obj->position.x       = 0x700;
                obj->position.y       = -1;
                obj->position_fixed.x = obj->position.x << 16;
                obj->position_fixed.y = obj->position.y << 16;
                obj->rotation.x       = 0;
                obj->rotation.y       = 0;
                obj->position.z       = -0x4AA;
                obj->timer_C          = 0;
                obj->value_D          = 2;
                obj->position_fixed.z = obj->position.z << 16;
            }
            break;
    }
    Map_obj_model_swap(Scr_cell_get(&pos), key);
}

void st0d_room0_entry_set(uint8 arg0, uint8 arg1)
{
    Room_entry_mode     = 2;
    Room_entry_stage    = arg0;
    Room_entry_room     = arg1;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xA;
    Room_entry_fade_in  = 2;
}

void st0d_event_20_run(STAGE_ROOM *wp)
{
    st0d_event_20_tbl[wp->routine_4](wp);
}

void st0d_event_20_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st0d_event_20_camera_0;
            wp->script_A4          = st0d_event_20_script_0;
            wp->timer_C            = 0;
            Sce_slot_open(st0d_event_20_slots_0);
            Sce_slot_open(st0d_event_20_slots_0 + 0x14);
            Sound_fade_start(0x10);
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(&Player_work))
            {
                Player_work.routine_0 = 3;
                Player_work.routine_1 = 0;
                Player_work.flags_0 &= ~2;
                wp->work_A = 0;
                Cd_xa_play_id(0x20000012);
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0d_event_20_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_script_exec();
            if (Sce_cd_reading())
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0d_event_20_camera_1;
                wp->script_A4          = st0d_event_20_script_1;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->cut_no_8 != 0xFF)
            {
                wp->script_A4[1](wp);
                if (Sce_skip_check() && !(wp->work_A & 0x80) && Sound_fade_flags == 0 &&
                    Fade_busy == 0)
                {
                    wp->work_A |= 1;
                    st0d_entry_mode_set(1, 0);
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            else
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            break;
    }
    Sce_script_update();
}

void st0d_event_20_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x56, 0x80);
            Draw_dist_far();
            Cd_subcmd(0, 1, 0);
            wp->routine_5++;
            break;
        case 1:
            if (Room_entry_mode_A[0] == 2)
            {
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                Sce_no_advance();
                wp->flags_0 = 0;
                Room_entry_mode_A[0]++;
            }
            break;
    }
}

void st0d_script_nop(void)
{
}

void st0d_event_20_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.x         = 0xAE;
        child->position.y         = -0x18A;
        child->position.z         = -0x105;
        child->position_fixed.v.x = 0xAE0000;
        child->position_fixed.v.y = -0x018A0000;
        child->position_fixed.v.z = -0x01050000;
        child->rotation.y         = 0x400;
        child                     = wp->child_28;
        child->position.x         = 0x56;
        child->position.y         = -0x1DD;
        child->position.z         = -0x14B;
        child->position_fixed.v.x = 0x560000;
        child->position_fixed.v.y = -0x01DD0000;
        child->position_fixed.v.z = -0x014B0000;
        child->rotation.y         = 0x400;
        st0d_entry_mode_set(0, 2);
    }
}

void st0d_script_nop_11bc(void)
{
}

void st0d_script_nop_11c4(void)
{
}

void st0d_event_20_script_1_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.x         = 0x84;
        child->position.y         = -0x1DD;
        child->position.z         = -0x104;
        child->position_fixed.v.x = 0x84 << 16;
        child->position_fixed.v.y = -0x1DD << 16;
        child->position_fixed.v.z = -0x104 << 16;
        child->rotation.y         = 0x5C7;
        Sce_slot_open(st0d_event_20_slots_1);
    }
    if (wp->frame_10 == 0x5A)
    {
        Sce_slot_open(st0d_event_20_slots_3);
    }
}

void st0d_event_20_script_1_step_5(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_34);
    }
}

void st0d_event_20_script_1_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        wp->work_A |= 0x80;
        Fade_start(0xA);
    }
}

void st0d_event_20_script_1_step_7(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Sce_slot_open(st0d_event_20_slots_2);
        Fade_start(2);
    }
    if (Fade_busy == 0)
    {
        wp->work_A &= 0x7F;
    }
}

void st0d_event_20_script_1_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.x         = 0x30;
        child->position.z         = -0x122;
        child->position_fixed.v.x = 0x300000;
        child->position_fixed.v.z = -0x01220000;
        child->position.y         = -0x1DD;
        child->position_fixed.v.y = -0x01DD0000;
        child->rotation.y         = 0x4E3;
        child                     = wp->child_28;
        child->position.y         = -0x17D;
        child->position.z         = -0xA0;
        child->position_fixed.v.y = -0x017D0000;
        child->position_fixed.v.z = -0xA00000;
        child->position.x         = 0;
        child->position_fixed.v.x = 0;
        child->rotation.y         = 0xC00;
        child                     = wp->child_2C;
        child->position.x         = -0x16;
        child->position.z         = -0x14C;
        child->position_fixed.v.x = -0x160000;
        child->position_fixed.v.z = -0x014C0000;
        child->position.y         = -0x1DD;
        child->position_fixed.v.y = -0x01DD0000;
        child->rotation.y         = 0x7D0;
        Close_SHL_WORK(wp->child_30);
    }
    if (wp->frame_10 == 0x82)
    {
        child                     = wp->child_28;
        child->position.y         = -0x1DD;
        child->position.z         = -0x7A;
        child->position_fixed.v.y = -0x01DD0000;
        child->position.x         = 0;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.z = -0x7A0000;
        child->rotation.y         = 0;
    }
}

void st0d_event_20_script_1_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 &= 0xFD;
        child             = wp->child_2C;
        child->rotation.y = 0x872;
    }
}

void st0d_event_20_script_1_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 |= 2;
        child = wp->child_2C;
        child->flags_0 &= 0xFD;
    }
}

void st0d_event_20_script_1_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 &= 0xFD;
    }
    if (wp->frame_10 == 0x3C)
    {
        st0d_entry_mode_set(2, 0);
    }
}

// Requests entry to ST0D room `arg` at (0x708, -0x81, -0x28) facing 0. mode 0: walk in
// (Room_entry.mode -1, no fades); 1 and 2: Room_entry.mode 1, with fade-out 8 or 0xA.
void st0d_entry_mode_set(sint32 mode, uint8 arg)
{
    ST0D_ENTRY *entry;

    entry = &Room_entry;
    switch (mode)
    {
        case 0:
            Room_entry_mode     = -1;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 0xFF;
            break;
        case 1:
            Room_entry_mode     = 1;
            Room_entry_fade_out = 8;
            Room_entry_fade_in  = 2;
            break;
        case 2:
            Room_entry_mode     = 1;
            Room_entry_fade_out = 0xA;
            Room_entry_fade_in  = 2;
            break;
    }
    entry->stage   = 0xD;
    entry->dest_x  = 0x708;
    entry->dest_y  = -0x81;
    entry->room    = arg;
    entry->dest_z  = -0x28;
    entry->rot     = 0;
    entry->flags15 = 0;
}

void st0d_event_22_run(STAGE_ROOM *wp)
{
    st0d_event_22_tbl[wp->routine_4](wp);
}

void st0d_event_22_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Sound_fade_start(0x10);
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_5++;
            }
            break;
        case 2:
            Obj_work_flag_change(0x56, 0x80);
            wp->work_A = 0x80;
            if (!Sce_flag_test(0x12))
            {
                wp->work_B = 0;
                Sce_flag_on(0x12);
            }
            else
            {
                wp->work_B = 1;
            }
            Sce_flag_off(0x604);
            Sce_slot_open(st0d_event_22_slots_0);
            st0d_event_22_entry_set(5);
            wp->routine_5++;
            break;
        case 3:
            pl->routine_0   = 3;
            pl->rot_saved_x = 0;
            pl->routine_1   = 1;
            pl->rot_saved_y = 0;
            pl->rot_saved_z = 0;
            pl->demo_seq_no = 0;
            pl->pos_438.x   = 0x700;
            pl->pos_438.y   = -0x25C;
            pl->flags_bd   |= 0x10;
            pl->pos_438.z   = -0x4AA;
            pl->fixed_428.x = pl->pos_438.x << 16;
            pl->fixed_428.y = pl->pos_438.y << 16;
            pl->air_flag    = 0;
            pl->fixed_428.z = pl->pos_438.z << 16;
            pl->ride_flag   = 1;
            pl->ride_obj    = wp->child_24;
            Sce_camera_start(0, 0, 0);
            wp->timer_C = 0;
            if (wp->work_B == 0)
            {
                Sce_camera_work.cmd_C0 = st0d_event_22_camera_0;
                wp->script_A4          = st0d_event_22_script_0;
                Sce_slot_open(st0d_event_22_slots_2);
                Sce_slot_open(st0d_event_22_slots_2 + 0x14);
                Cd_read_comb(0x8A);
            }
            else
            {
                Sce_camera_work.cmd_C0 = st0d_event_22_camera_2;
                wp->script_A4          = st0d_event_22_script_0;
            }
            Fade_start(2);
            Sce_camera_script_exec();
            Sce_script_update();
            wp->routine_5++;
            break;
        case 4:
            if (Sce_skip_check() != 0)
            {
                wp->work_A |= 1;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->work_B == 0)
            {
                if (Fade_busy == 0 && Cd_read_sync2() == 0)
                {
                    Cd_xa_play_id(0x20000014);
                    wp->routine_5++;
                }
            }
            else if (Fade_busy == 0)
            {
                Cd_xa_play_id(0x20000015);
                wp->routine_5++;
            }
            break;
        case 5:
            if (Sce_skip_check() != 0)
            {
                wp->work_A |= 1;
            }
            pl->flags_bd |= 0x20;
            Sce_camera_script_exec();
            Sce_script_update();
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                if (wp->work_B == 0)
                {
                    Sce_camera_work.cmd_C0 = st0d_event_22_camera_1;
                    wp->script_A4          = st0d_event_22_script_1;
                }
                else
                {
                    Sce_camera_work.cmd_C0 = st0d_event_22_camera_3;
                    wp->script_A4          = st0d_event_22_script_2;
                }
                wp->routine_5 = 0;
                wp->routine_6 = 0;
                wp->routine_7 = 0;
                wp->work_A &= 0x7F;
                wp->routine_4++;
            }
            break;
    }
}

void st0d_event_22_step_1(STAGE_ROOM *wp)
{
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
    if (wp->cut_no_8 == 0xFF)
    {
        wp->routine_5 = 0;
        wp->routine_4++;
    }
    else
    {
        wp->script_A4[1](wp);
        if ((wp->work_A & 1) && !(wp->work_A & 0x80))
        {
            Fade_start(8);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0d_event_22_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x56, 0x80);
            Cd_subcmd(0, 1, 0);
            if (wp->work_A & 1)
            {
                Draw_dist_far();
            }
            wp->routine_5++;
            break;
        case 1:
            if (Sound_fade_flags == 0 && Fade_busy == 0)
            {
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_5++;
            }
            break;
        case 2:
            Room_entry_mode     = 2;
            Room_entry_stage    = 0xB;
            Room_entry_dest_x   = 0x3200;
            Room_entry_dest_y   = -0x262;
            Room_entry_room     = 2;
            Room_entry_dest_z   = 0x400;
            Room_entry_rot      = 0x400;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 2;
            STAGE_PL.ride_flag  = 0;
            STAGE_PL.flags_0 &= 0xFC;
            wp->flags_0 = 0;
            break;
    }
}

void st0d_script_nop_1be0(void)
{
}

void st0d_event_22_script_1_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 &= ~2;
        Close_EM_WORK(wp->child_2C);
        Close_EM_WORK(wp->child_30);
        Sce_slot_open(st0d_event_22_slots_1);
        st0d_event_22_entry_set(3);
    }
}

void st0d_event_22_script_1_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 |= 2;
        Close_WORK_5A4(wp->child_28);
        Sce_slot_open(&st0d_event_22_slots_3[0]);
        Sce_slot_open(&st0d_event_22_slots_3[1]);
        wp->child_24->routine_1 = 1;
        st0d_event_22_entry_set(5);
    }
    else if (wp->frame_10 == 0x5A)
    {
        Sce_slot_open(&st0d_event_22_slots_4[0]);
        Sce_slot_open(&st0d_event_22_slots_4[1]);
    }
    else if (wp->frame_10 == 0xFE)
    {
        wp->work_A |= 0x80;
        Fade_start(0xA);
    }
}

void st0d_event_22_script_2_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 |= 2;
        Sce_slot_open(&st0d_event_22_slots_3[0]);
        Sce_slot_open(&st0d_event_22_slots_3[1]);
        wp->child_24->routine_1 = 1;
        st0d_event_22_entry_set(5);
    }
    else if (wp->frame_10 == 0x5A)
    {
        Sce_slot_open(&st0d_event_22_slots_4[0]);
        Sce_slot_open(&st0d_event_22_slots_4[1]);
    }
    else if (wp->frame_10 == 0xDD)
    {
        wp->work_A |= 0x80;
        Fade_start(0xA);
    }
}

void st0d_event_22_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0xD;
    Room_entry_dest_x   = 0x700;
    Room_entry_dest_y   = -0x25C;
    Room_entry_dest_z   = -0x4AA;
    Room_entry_room     = arg0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st0d_event_53_pl_set(void)
{
    STAGE_PL.routine_0   = 3;
    STAGE_PL.routine_1   = 1;
    STAGE_PL.pos_438.x   = -0x19F;
    STAGE_PL.pos_438.y   = -0x81;
    STAGE_PL.pos_438.z   = -0xED;
    STAGE_PL.fixed_428.x = -0x19F << 16;
    STAGE_PL.fixed_428.y = -0x81 << 16;
    STAGE_PL.fixed_428.z = -0xED << 16;
    STAGE_PL.rot_saved_x = 0;
    STAGE_PL.rot_saved_y = 0x400;
    STAGE_PL.rot_saved_z = 0;
    STAGE_PL.demo_seq_no = 0;
    STAGE_PL.flags_bd |= 0x10;
}

void st0d_event_53_run(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;

    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Fade_start(9);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Fade_busy == 0)
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0 = 1;
                    obj->kind_2  = 0x55;
                }
                st0d_event_53_pl_set();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.pos_10 = -0x19F << 16;
                Sce_camera_work.pos_14 = -0x117 << 16;
                Sce_camera_work.pos_18 = -0xED << 16;
                Sce_camera_work.rot_40 = 0xC00 << 16;
                Sce_camera_work.rot_44 = 0x150 << 16;
                Sce_camera_work.rot_48 = 0x200 << 16;
                Fade_start(1);
                wp->routine_4++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
    }
}

void st0d_w5a4_05_05_move(STAGE_OBJ *wp)
{
    STAGE_FACE *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    st0d_w5a4_05_05_tbl[wp->routine_0](wp, &Scene_work, face);
    st0d_w5a4_05_05_face_update(wp, face);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, wp->u_4E0.face.start_frame_2);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st0d_w5a4_05_05_init(STAGE_OBJ *wp, sint32 arg, STAGE_FACE *face)
{
    wp->flags_0 = (uint8)wp->flags_0 | 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]  = 0x02000200;
    wp->scale.words[1]  = 0x200;
    wp->scale.v.pad     = 0x4210;
    wp->anim_AC         = 0x10;
    wp->box_78          = 0;
    wp->anim_prev_AD    = 0xFF;
    face->start_frame_2 = 0;
    st0d_w5a4_05_05_face_eyes_set(wp, face, 0);
    st0d_w5a4_05_05_face_mouth_set(wp, face, 0);
    wp->routine_1 = 0;
    wp->routine_0++;
}

void st0d_w5a4_05_05_main(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->anim_prev_AD = 0xFF;
            if (ST0D_SCENE_HALF_4(scene) == 0x101)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            Obj_pos_set(wp, 0, -0x24, 0);
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 1)
            {
                wp->anim_AC         = 0x11;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 2:
            if (wp->frame_A4 < 0x37)
            {
                Obj_pos_set(wp, 8, -0x18, 0);
            }
            if (scene->u_8.b.sub_no == 1)
            {
                if (scene->frame_10 == 0x4B)
                {
                    st0d_w5a4_05_05_face_eyes_set(wp, face, 8);
                }
                else if (scene->frame_10 == 0xAA)
                {
                    st0d_w5a4_05_05_face_eyes_set(wp, face, 9);
                    st0d_w5a4_05_05_face_mouth_set(wp, face, 1);
                    wp->anim_AC         = 0x12;
                    face->start_frame_2 = 0;
                    wp->routine_1++;
                }
            }
            break;
        case 3:
            if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 0x2D)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 2);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 2);
                wp->anim_AC         = 0x13;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 4:
            if (scene->u_8.b.sub_no == 3)
            {
                if (scene->frame_10 == 0x55)
                {
                    st0d_w5a4_05_05_face_mouth_set(wp, face, 6);
                }
                else if (scene->frame_10 == 0xB4)
                {
                    st0d_w5a4_05_05_face_eyes_set(wp, face, 0xA);
                    st0d_w5a4_05_05_face_mouth_set(wp, face, 2);
                }
            }
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 1)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 0xB);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 9);
                wp->anim_AC         = 0x14;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 5:
            if (wp->frame_A4 == 0x19)
            {
                wp->anim_AC         = 0x14;
                wp->anim_prev_AD    = 0xFF;
                face->start_frame_2 = 0x19;
                wp->routine_1++;
            }
            break;
        case 6:
            wp->anim_prev_AD    = 0xFF;
            face->start_frame_2 = 0x19;
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 0x28)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 3);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 8);
                wp->routine_1++;
            }
            break;
        case 7:
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 0x46)
            {
                st0d_w5a4_05_05_face_mouth_set(wp, face, 3);
            }
            else if (scene->u_8.b.sub_no == 5 && scene->frame_10 == 1)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 1);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 4);
                wp->anim_AC         = 0x15;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 8:
            if (scene->u_8.b.sub_no == 5 && scene->frame_10 == 0x14)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 0xC);
            }
            else if (scene->u_8.b.sub_no == 6 && scene->frame_10 == 2)
            {
                wp->anim_AC         = 0;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 9:
            if (scene->u_8.b.sub_no == 6 && scene->frame_10 == 0xA)
            {
                wp->anim_AC         = 2;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 10:
            Obj_pos_set(wp, 0x30, 0, 0);
            if (scene->u_8.b.cut_no == 1)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 0);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 0);
                wp->anim_AC   = 0x16;
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
    }
}

void st0d_w5a4_05_05_cut_1(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->routine_1++;
            break;
        case 1:
            if (scene->u_8.b.sub_no == 2 && scene->frame_10 == 1)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 5);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 5);
                wp->anim_AC = 0x17;
                wp->routine_1++;
            }
            break;
        case 2:
            if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 0x14)
            {
                st0d_w5a4_05_05_face_mouth_set(wp, face, 0xB);
                wp->anim_AC = 0x18;
                wp->routine_1++;
            }
            break;
        case 3:
            if (wp->frame_A4 == 0xB)
            {
                wp->anim_AC         = 0x18;
                wp->anim_prev_AD    = 0xFF;
                face->start_frame_2 = 0xB;
                wp->routine_1++;
            }
            break;
        case 4:
            wp->anim_prev_AD    = 0xFF;
            face->start_frame_2 = 0xB;
            if (scene->u_8.b.sub_no == 3)
            {
                if (scene->frame_10 == 0x50)
                {
                    st0d_w5a4_05_05_face_mouth_set(wp, face, 5);
                }
                else if (scene->frame_10 == 0x64)
                {
                    st0d_w5a4_05_05_face_eyes_set(wp, face, 0xD);
                    wp->routine_1++;
                }
            }
            break;
        case 5:
            if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 0xA0)
            {
                wp->anim_AC         = 0x1A;
                face->start_frame_2 = 0;
                st0d_w5a4_05_05_face_eyes_set(wp, face, 0xD);
                wp->routine_1++;
            }
            break;
        case 6:
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 1)
            {
                st0d_w5a4_05_05_face_eyes_set(wp, face, 7);
                st0d_w5a4_05_05_face_mouth_set(wp, face, 4);
                wp->anim_AC = 0x19;
                wp->routine_1++;
            }
            break;
        case 7:
            break;
    }
}

void st0d_w5a4_05_05_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st0d_w5a4_05_05_face_eyes_tbl[index];
}

void st0d_w5a4_05_05_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st0d_w5a4_05_05_face_mouth_tbl[index];
}

void st0d_w5a4_05_05_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
{
    if (face->eyes_4[face->index_E + 1] != 0x7E)
    {
        if (face->eyes_4[face->index_E + 1] == 0x7F)
        {
            face->index_E = 0;
        }
        else
        {
            face->index_E++;
        }
    }
    face->shape_C = face->eyes_4[face->index_E];
    if (face->shape_C != face->prev_D)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_C, 0x2A, 0x33, 6));
    }
    face->prev_D = face->shape_C;
    if (face->mouth_8[face->index_11 + 1] != 0x7E)
    {
        if (face->mouth_8[face->index_11 + 1] == 0x7F)
        {
            face->index_11 = 0;
        }
        else
        {
            face->index_11++;
        }
    }
    face->shape_F = face->mouth_8[face->index_11];
    if (face->shape_F != face->prev_10)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_F, 0x2A, 0x33, 6));
    }
    face->prev_10 = face->shape_F;
}

void st0d_w5a4_06_move(STAGE_OBJ *wp)
{
    STAGE_FACE *face;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    st0d_w5a4_06_variant_tbl[wp->variant_3](wp, &Scene_work, face);
    st0d_w5a4_06_face_update(wp, face);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, wp->u_4E0.face.start_frame_2);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

// Called through st0d_w5a4_06_variant_tbl with (wp, scene, face); face passes through to the
// second table.
void st0d_w5a4_06_variant_0(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    st0d_w5a4_06_variant_0_tbl[wp->routine_0](wp, &Scene_work, face);
}

void st0d_w5a4_06_variant_0_init(STAGE_OBJ *wp, sint32 arg, STAGE_FACE *face)
{
    sint8 i;

    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0;
    for (i = 0; i < 0x12; i++)
    {
        wp->pal[i].color = 0x4210;
    }
    wp->pal[0x12].color = 0x4210;
    wp->pal[0x13].color = 0xC210;
    wp->anim_AC         = 1;
    wp->box_78          = 0;
    wp->anim_prev_AD    = 0xFF;
    face->start_frame_2 = 0;
    face->timer_0       = 0;
    st0d_w5a4_06_face_eyes_set(wp, face, 0);
    st0d_w5a4_06_face_mouth_set(wp, face, 0);
    wp->routine_1 = 0;
    wp->routine_0++;
}

void st0d_w5a4_06_variant_0_main(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->anim_prev_AD = 0xFF;
            if (ST0D_SCENE_HALF_4(scene) == 0x101)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 1)
            {
                switch (scene->frame_10)
                {
                    case 1:
                        st0d_w5a4_06_face_eyes_set(wp, face, 4);
                        break;
                    case 10:
                        st0d_w5a4_06_face_mouth_set(wp, face, 7);
                        break;
                    case 0x28:
                        st0d_w5a4_06_face_mouth_set(wp, face, 0);
                        break;
                    case 0x32:
                        st0d_w5a4_06_face_mouth_set(wp, face, 7);
                        wp->routine_1++;
                        break;
                }
            }
            break;
        case 2:
            if (scene->u_8.b.sub_no == 1)
            {
                switch (scene->frame_10)
                {
                    case 0x6E:
                        st0d_w5a4_06_face_mouth_set(wp, face, 0);
                        break;
                    case 0x78:
                        st0d_w5a4_06_face_eyes_set(wp, face, 1);
                        st0d_w5a4_06_face_mouth_set(wp, face, 2);
                        break;
                    case 0x96:
                        wp->anim_AC         = 2;
                        face->start_frame_2 = 0;
                        wp->routine_1++;
                        break;
                }
            }
            break;
        case 3:
            if (wp->step_ctl_A7 == -1)
            {
                wp->vel_xy_44.half[0] = 0;
                wp->vel_z_48.half[0]  = 0;
                wp->anim_AC           = 3;
                face->start_frame_2   = 0;
                wp->routine_1++;
            }
            break;
        case 4:
            if (wp->frame_A4 == 4)
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 0);
                st0d_w5a4_06_face_mouth_set(wp, face, 7);
                wp->anim_AC         = 3;
                wp->anim_prev_AD    = 0xFF;
                face->start_frame_2 = 4;
                wp->routine_1++;
            }
            break;
        case 5:
            wp->anim_prev_AD    = 0xFF;
            face->start_frame_2 = 4;
            if (scene->u_8.b.sub_no == 1)
            {
                if (scene->frame_10 == 0xAF)
                {
                    st0d_w5a4_06_face_mouth_set(wp, face, 0);
                }
            }
            else if (scene->u_8.b.sub_no == 3)
            {
                if (scene->frame_10 == 1)
                {
                    st0d_w5a4_06_face_mouth_set(wp, face, 0);
                }
                else if (scene->frame_10 == 10)
                {
                    st0d_w5a4_06_face_eyes_set(wp, face, 5);
                    wp->routine_1++;
                }
            }
            break;
        case 6:
            if (wp->frame_A4 == 5)
            {
                wp->vel_xy_44.half[0] = 0x56;
                wp->vel_z_48.half[0]  = -0x6B;
            }
            else if (wp->frame_A4 == 0x14)
            {
                wp->vel_xy_44.half[0] = 0;
                wp->vel_z_48.half[0]  = 0;
            }
            else if (wp->frame_A4 == 0x34)
            {
                wp->vel_xy_44.half[0] = 0;
                wp->vel_z_48.half[0]  = -0x80;
            }
            else if (wp->step_ctl_A7 == -1)
            {
                ST0D_OBJ_SBYTE(wp, 0x143) = -1;
                ST0D_OBJ_SBYTE(wp, 0x147) = -1;
                wp->flags_0 &= ~2;
                wp->routine_1++;
            }
            Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, wp->vel_z_48.half[0]);
            break;
        case 7:
            if (scene->u_8.both == 1)
            {
                wp->anim_AC = 5;
                wp->flags_0 |= 2;
                face->start_frame_2 = 0;
                st0d_w5a4_06_face_eyes_set(wp, face, 2);
                st0d_w5a4_06_face_mouth_set(wp, face, 3);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
    }
}

void st0d_w5a4_06_variant_0_state_2(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 1)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (wp->frame_A4 >= 0x11 && wp->step_ctl_A7 != -1)
            {
                wp->position.z--;
                wp->position_fixed.v.z = wp->position.z << 16;
            }
            if (scene->u_8.b.sub_no == 1)
            {
                switch (scene->frame_10)
                {
                    case 5:
                        st0d_w5a4_06_face_mouth_set(wp, face, 8);
                        break;
                    case 0x28:
                        st0d_w5a4_06_face_mouth_set(wp, face, 6);
                        break;
                    case 0x32:
                        st0d_w5a4_06_face_eyes_set(wp, face, 6);
                        st0d_w5a4_06_face_mouth_set(wp, face, 9);
                        break;
                    case 0x82:
                        st0d_w5a4_06_face_eyes_set(wp, face, 3);
                        st0d_w5a4_06_face_mouth_set(wp, face, 4);
                        wp->anim_AC         = 6;
                        face->start_frame_2 = 9;
                        face->timer_0       = 0;
                        wp->routine_1++;
                        break;
                }
            }
            break;
        case 2:
            if (face->timer_0 < 0x26)
            {
                Obj_pos_set(wp, 0x21, 0, 0);
                face->timer_0++;
            }
            else
            {
                wp->anim_AC         = 7;
                face->start_frame_2 = 0;
                face->timer_0       = 0;
                wp->routine_1++;
            }
            break;
        case 3:
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 0xD7)
            {
                wp->anim_AC         = 8;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 4:
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 0x19A)
            {
                wp->anim_AC         = 9;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 5:
            if (wp->frame_A4 == 0xA)
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 7);
                wp->anim_AC         = 9;
                wp->anim_prev_AD    = 0xFF;
                face->start_frame_2 = 0xA;
                wp->routine_1++;
            }
            break;
        case 6:
            wp->anim_prev_AD    = 0xFF;
            face->start_frame_2 = 0xA;
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 0x1C7)
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 7);
                wp->routine_1++;
            }
            break;
        case 7:
            if (scene->u_8.b.sub_no == 1 && (scene->frame_10 == 0x203 || scene->frame_10 == 0x230))
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 7);
            }
            if (scene->u_8.b.sub_no == 2 && scene->frame_10 == 1)
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 2);
                st0d_w5a4_06_face_mouth_set(wp, face, 3);
                wp->anim_AC         = 0xA;
                face->start_frame_2 = 0;
                wp->routine_1++;
            }
            break;
        case 8:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 0x64)
            {
                st0d_w5a4_06_face_eyes_set(wp, face, 8);
                wp->routine_1++;
            }
            break;
        case 9:
            if (scene->frame_10 == 0x78)
            {
                st0d_w5a4_06_face_mouth_set(wp, face, 0xA);
            }
            if (wp->frame_A4 == 0x23)
            {
                wp->anim_AC         = 0xA;
                wp->anim_prev_AD    = 0xFF;
                face->start_frame_2 = 0x23;
                wp->routine_1++;
            }
            break;
        case 10:
            wp->anim_prev_AD    = 0xFF;
            face->start_frame_2 = 0x23;
            if (scene->u_8.b.sub_no == 3)
            {
                switch (scene->frame_10)
                {
                    case 0x9B:
                        st0d_w5a4_06_face_mouth_set(wp, face, 3);
                        break;
                    case 0xA5:
                        st0d_w5a4_06_face_eyes_set(wp, face, 8);
                        break;
                    case 0xAF:
                        wp->routine_1++;
                        break;
                }
            }
            break;
        case 11:
            switch (scene->frame_10)
            {
                case 0xB4:
                    st0d_w5a4_06_face_mouth_set(wp, face, 0xA);
                    break;
                case 0xF5:
                    st0d_w5a4_06_face_mouth_set(wp, face, 3);
                    break;
                case 0xFF:
                    st0d_w5a4_06_face_mouth_set(wp, face, 0xA);
                    break;
                case 0x12C:
                    st0d_w5a4_06_face_mouth_set(wp, face, 3);
                    break;
                case 0x145:
                    st0d_w5a4_06_face_eyes_set(wp, face, 8);
                    break;
                case 0x140:
                    st0d_w5a4_06_face_mouth_set(wp, face, 0xA);
                    break;
                case 0x159:
                    st0d_w5a4_06_face_mouth_set(wp, face, 3);
                    break;
            }
            break;
    }
}

void st0d_w5a4_06_variant_1(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0]  = 0x02000200;
            wp->scale.words[1]  = 0x200;
            wp->scale.v.pad     = 0x4210;
            wp->anim_AC         = 1;
            wp->box_78          = 0;
            face->start_frame_2 = 0;
            wp->anim_prev_AD    = 0xFF;
            st0d_w5a4_06_face_eyes_set(wp, face, 9);
            st0d_w5a4_06_face_mouth_set(wp, face, 0xB);
            wp->routine_0++;
            break;
        case 1:
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_0++;
            }
            break;
        case 2:
            wp->anim_AC         = 2;
            face->start_frame_2 = 0;
            wp->routine_0++;
            break;
    }
    switch (scene->frame_10)
    {
        case 0x14:
            st0d_w5a4_06_face_mouth_set(wp, face, 0xE);
            break;
        case 0x23:
            st0d_w5a4_06_face_mouth_set(wp, face, 0xB);
            break;
        case 0x32:
            st0d_w5a4_06_face_mouth_set(wp, face, 0xE);
            break;
        case 0x4B:
            st0d_w5a4_06_face_mouth_set(wp, face, 0xB);
            break;
        case 0x4D:
            st0d_w5a4_06_face_eyes_set(wp, face, 0xB);
            break;
        case 0x78:
            st0d_w5a4_06_face_eyes_set(wp, face, 0xC);
            st0d_w5a4_06_face_mouth_set(wp, face, 0xF);
            break;
        case 0x82:
            st0d_w5a4_06_face_mouth_set(wp, face, 0xD);
            break;
    }
}

void st0d_w5a4_06_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st0d_w5a4_06_face_eyes_tbl[index];
}

void st0d_w5a4_06_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st0d_w5a4_06_face_mouth_tbl[index];
}

void st0d_w5a4_06_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
{
    if (face->eyes_4[face->index_E + 1] != 0x3F)
    {
        if (face->eyes_4[face->index_E + 1] == 0x7F)
        {
            face->index_E = 0;
        }
        else
        {
            face->index_E++;
        }
    }
    face->shape_C = face->eyes_4[face->index_E];
    if (face->shape_C != face->prev_D)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_C, 0x33, 0x37, 5));
    }
    face->prev_D = face->shape_C;
    if (face->mouth_8[face->index_11 + 1] != 0x3F)
    {
        if (face->mouth_8[face->index_11 + 1] == 0x7F)
        {
            face->index_11 = 0;
        }
        else
        {
            face->index_11++;
        }
    }
    face->shape_F = face->mouth_8[face->index_11];
    if (face->shape_F != face->prev_10)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_F, 0x33, 0x37, 5));
    }
    face->prev_10 = face->shape_F;
}

void st0d_w5a4_0e_move(STAGE_OBJ *wp)
{
    STAGE_FACE *face;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    st0d_w5a4_0e_run(wp, &Scene_work, face);
    st0d_w5a4_0e_face_update(wp, face);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st0d_w5a4_0e_run(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    STCOM_FIXED_VECTOR step;
    STCOM_SVECTOR move;

    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0] = 0x02000200;
            wp->scale.words[1] = 0x200;
            wp->scale.v.pad    = 0x4210;
            wp->anim_AC        = 1;
            wp->box_78         = 0;
            wp->anim_prev_AD   = 0xFF;
            st0d_w5a4_0e_face_eyes_set(wp, face, 0);
            wp->routine_0++;
            break;
        case 1:
            Obj_pos_set(wp, 0x2E, 0, 0);
            if (scene->frame_10 >= 0xD)
            {
                wp->rotation.y -= 0x16;
            }
            if (scene->frame_10 == 0x20)
            {
                wp->anim_AC = 2;
                wp->routine_0++;
            }
            break;
        case 2:
            if (wp->frame_A4 < 0x11)
            {
                Calc_local_vec(&step, wp->rotation.y - 0x1B8, 0x2E, 0, 0);
                Obj_pos_adj_round(&step, &move);
                wp->position.x += move.x;
                wp->position.z += move.z;
                wp->position_fixed.v.x += step.x;
                wp->position_fixed.v.z += step.z;
            }
            if (scene->u_8.b.sub_no == 4)
            {
                if (scene->frame_10 == 0x69)
                {
                    st0d_w5a4_0e_face_eyes_set(wp, face, 1);
                }
                else if (scene->frame_10 == 0xB4)
                {
                    wp->anim_AC = 3;
                    wp->routine_0++;
                }
            }
            break;
        case 3:
            if (wp->frame_A4 == 0x19)
            {
                st0d_w5a4_0e_face_eyes_set(wp, face, 2);
            }
            else if (wp->frame_A4 == 0x1A)
            {
                st0d_w5a4_0e_face_eyes_set(wp, face, 3);
            }
            if (scene->u_8.both == 1)
            {
                wp->routine_0++;
            }
            break;
        case 4:
            if (scene->u_8.b.sub_no == 1)
            {
                switch (scene->frame_10)
                {
                    case 0x78:
                    case 0xB4:
                    case 0x10E:
                        st0d_w5a4_0e_face_eyes_set(wp, face, 4);
                        break;
                    case 0x118:
                        wp->routine_0++;
                        break;
                }
            }
            break;
        case 5:
            if (scene->u_8.b.sub_no == 2 && scene->frame_10 == 1)
            {
                wp->anim_AC         = 6;
                face->start_frame_2 = 0;
                wp->routine_0++;
            }
            break;
        case 6:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 2)
            {
                if (scene->frame_10 == 0x23 || scene->frame_10 == 0x46)
                {
                    st0d_w5a4_0e_face_eyes_set(wp, face, 4);
                }
                else if (scene->frame_10 == 0x96)
                {
                    wp->routine_0++;
                }
            }
            break;
        case 7:
            if (scene->u_8.b.sub_no == 2 && scene->frame_10 == 0xE6)
            {
                wp->anim_AC         = 4;
                face->start_frame_2 = 0;
                st0d_w5a4_0e_face_eyes_set(wp, face, 5);
                wp->routine_0++;
            }
            break;
        case 8:
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_0++;
            }
            break;
        case 9:
            st0d_w5a4_0e_face_eyes_set(wp, face, 5);
            wp->routine_0++;
            break;
        case 10:
            break;
    }
}

void st0d_w5a4_0e_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st0d_w5a4_0e_face_eyes_tbl[index];
}

void st0d_w5a4_0e_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
{
    if (face->eyes_4[face->index_E + 1] != 0x7E)
    {
        if (face->eyes_4[face->index_E + 1] == 0x7F)
        {
            face->index_E = 0;
        }
        else
        {
            face->index_E++;
        }
    }
    face->shape_C = face->eyes_4[face->index_E];
    if (face->shape_C != face->prev_D)
    {
        Model_uv_copy(wp->model_88, 0xC000B, Uv_cell_offset(face->shape_C, 0x1F, 0x21, 8));
    }
    face->prev_D = face->shape_C;
}

// Same code as st0b_float_move, with ST0D's table.
void st0d_float_move(STAGE_10C *wp)
{
    st0d_float_variant_tbl[wp->variant_3](wp, &wp->x_CC);
}

const STCOM_FIXED_VECTOR st0d_unit_scale = {0x200, 0x200, 0x200, 0};

// Same code as st0b_scene_boat_move, with ST0D's table.
void st0d_scene_boat_move(STAGE_PROP *wp, uint16 *bob)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0d_unit_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0d_scene_boat_tbl[wp->routine_0](wp, bob);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
}

// Same code as st0b_scene_boat_init.
void st0d_scene_boat_init(ST0D_ACTOR *wp, uint16 *bob)
{
    STAGE_FX *fx;

    wp->flags_0 = (uint8)wp->flags_0 | 6;
    if (STAGE_GAME.stage_no == 0xD)
    {
        Model_work_init2(wp, 0);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->color_B4     = 0x808080;
    wp->data_10      = NULL;
    bob[0]           = 0;
    bob[1]           = wp->position.y;
    wp->velocity.v.x = 0;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    fx               = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 0;
        fx->value_C   = wp->work_id_1;
        fx->timer_D   = 0;
        fx->flags_6 |= 0x20;
    }
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 1;
        fx->value_C   = wp->work_id_1;
        fx->flags_6 |= 0x20;
    }
    wp->routine_0++;
}

// Same code as st0b_scene_boat_main.
void st0d_scene_boat_main(ST0D_ACTOR *wp, uint16 *bob)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    switch (wp->routine_1)
    {
        case 0:
            wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
            bob[0]++;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 1:
            wp->timer_C          = 1;
            wp->position.y       = bob[1];
            wp->position_fixed.y = wp->position.y << 16;
            wp->routine_1++;
            // fall through
        case 2:
            if (wp->velocity.v.x < 0x190)
            {
                wp->velocity.v.x += 8;
            }
            if ((uint32)(scene->frame_10 - 0x14) < 0x64)
            {
                wp->rotation.y += 8;
            }
            else if (scene->frame_10 == 0x78)
            {
                wp->routine_1++;
            }
            break;
        case 3:
            if (wp->velocity.v.x < 0x300)
            {
                wp->velocity.v.x += 0x10;
            }
            break;
    }
    Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

// A boat (SHL slot) that follows a path of steps on the water, carrying the player: runs its
// routine (st0d_ferry_tbl), then is solid and registers its hit boxes.
void st0d_ferry_move(ST0D_FERRY *wp, ST0D_PATH *path)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0d_unit_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    st0d_ferry_tbl[wp->routine_0](wp, &wp->path);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
    st0d_ferry_atari_set(wp, &wp->path);
    wp->hit_BC = 0;
    wp->hit_C4 = 0;
}

// Routine 0: starts on its path (st0d_ferry_path1 for variant 1, st0d_ferry_path0 otherwise) and
// opens its two effects (kind 0x15).
void st0d_ferry_init(ST0D_FERRY *wp, ST0D_PATH *path)
{
    STAGE_FX *fx;
    STCOM_SVECTOR *origin[2];

    wp->flags_0 = (uint8)wp->flags_0 | 6;
    Model_work_init(wp, NULL);
    wp->velocity.v.x = 0x100;
    wp->color_B4     = 0x808080;
    wp->data_10      = NULL;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    path->x_10       = wp->velocity.v.x << 16;
    path->z_14       = wp->velocity.v.z << 16;
    path->rot_20     = wp->rotation.y << 16;
    if (wp->variant_3 == 1)
    {
        path->step_2C = st0d_ferry_path1;
    }
    else
    {
        path->step_2C = st0d_ferry_path0;
    }
    st0d_ferry_step_start(wp, path);
    wp->hit_BC   = 0;
    wp->value_C0 = 0;
    wp->hit_C4   = 0;
    wp->value_C8 = 0;
    fx           = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 0;
        fx->value_C   = wp->work_id_1;
        fx->timer_D   = 0;
        fx->flags_6 |= 0x20;
    }
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 1;
        fx->value_C   = wp->work_id_1;
        fx->flags_6 |= 0x20;
    }
    origin[1]     = &wp->position;
    origin[0]     = &wp->position;
    path->grid_28 = st0d_smoke_open((STAGE_OBJ *)wp, 2, origin[0]);
    wp->routine_1 = 0;
    wp->routine_0++;
}

// Routine 1: moves and turns toward the current step; at the end of a step goes to the next (or
// jumps into st0d_ferry_steps), teleporting itself and the player when the step says so.
void st0d_ferry_main(ST0D_FERRY *wp, ST0D_PATH *path)
{
    sint32 dx;
    sint32 dz;
    sint32 damage;
    sint32 damage2;

    damage  = 0;
    damage2 = 0;
    if (--path->timer_4 <= 0)
    {
        if (path->timer_4 == 0)
        {
            path->x_10   = path->x_6 << 16;
            path->z_14   = path->z_8 << 16;
            path->rot_20 = path->rot_A << 16;
            if (path->next_C < 0)
            {
                if (path->next_C != -1)
                {
                    path->step_2C = &st0d_ferry_steps[path->next_C & 0x7F];
                }
            }
            else
            {
                path->step_2C++;
            }
        }
        if (path->step_2C->flag_0 != 0)
        {
            dx = (path->step_2C->x_2 - wp->position.x) << 16;
            dz = (path->step_2C->z_4 - wp->position.z) << 16;
            wp->position_fixed.v.x += dx;
            wp->position_fixed.v.z += dz;
            wp->position_fixed_prev.x += dx;
            wp->position_fixed_prev.z += dz;
            Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
            Obj_pos_adj_round(&wp->position_fixed_prev, &wp->position_prev);
            Player_work_obj.position_fixed.v.x += dx;
            Player_work_obj.position_fixed.v.z += dz;
            Player_work_obj.position_fixed_prev.x += dx;
            Player_work_obj.position_fixed_prev.z += dz;
            Obj_pos_adj_round(&Player_work_obj.position_fixed.v, &Player_work_obj.position);
            Obj_pos_adj_round(&Player_work_obj.position_fixed_prev, &Player_work_obj.position_prev);
            path->step_2C++;
        }
        st0d_ferry_step_start(wp, path);
    }
    path->x_10 += path->dx_18;
    wp->velocity.v.x = path->x_10 >> 16;
    path->z_14 += path->dz_1C;
    wp->velocity.v.z = path->z_14 >> 16;
    path->rot_20 += path->drot_24;
    wp->rotation.y = path->rot_20 >> 16;
    Obj_pos_set(wp, wp->velocity.v.x, 0, wp->velocity.v.z);
    if (wp->routine_1 == 0 && Calc_distance_xz(&wp->position.x, &st0d_ferry_switch_pos.x) < 0x40U)
    {
        path->step_2C = st0d_ferry_steps;
        if (st0d_ferry_steps[0].flag_0 != 0)
        {
            path->timer_4 = st0d_ferry_steps_frames;
        }
        else
        {
            st0d_ferry_step_start(wp, path);
        }
        wp->routine_1++;
    }
    if ((wp->hit_BC & 0xFFFFFF) && (wp->hit_BC & 0x1C000000))
    {
        damage = wp->hit_BC & 0xFFFFFF;
    }
    if ((wp->hit_C4 & 0xFFFFFF) && (wp->hit_C4 & 0x1C000000))
    {
        damage2 = wp->hit_C4 & 0xFFFFFF;
    }
    if (damage < damage2)
    {
        damage = damage2;
    }
    if (damage != 0 && STAGE_GAME.value_174 == 0)
    {
        Swing_Camera2(0x1E, 0x400, 0x2800, &wp->position);
        STAGE_GAME.ship_life -= damage;
        if (STAGE_GAME.ship_life < 0)
        {
            STAGE_GAME.ship_life = 0;
        }
        if ((sint16)STAGE_GAME.ship_life_max / 2 >= STAGE_GAME.ship_life)
        {
            path->grid_28->u_C.flags |= 1;
        }
    }
}

// Loads the path's current step: its frames, target and the per-frame move and turn.
void st0d_ferry_step_start(ST0D_FERRY *wp, ST0D_PATH *path)
{
    ST0D_PATH_STEP *step;
    sint32 turn;

    step          = path->step_2C;
    path->timer_4 = step->frames_8;
    path->x_6     = step->x_2;
    path->z_8     = step->z_4;
    path->rot_A   = step->rot_6;
    path->next_C  = step->next_A;
    path->dx_18   = ((path->x_6 - wp->velocity.v.x) << 16) / path->timer_4;
    path->dz_1C   = ((path->z_8 - wp->velocity.v.z) << 16) / path->timer_4;
    turn          = (path->rot_A - wp->rotation.y) & 0xFFF;
    if (turn > 0x800)
    {
        turn -= 0x1000;
    }
    if (turn < -0x800)
    {
        turn = 0x1000 - turn;
    }
    path->drot_24 = (turn << 16) / path->timer_4;
}

// Registers its two hit boxes (the deck and 0x280 below).
void st0d_ferry_atari_set(ST0D_FERRY *wp, ST0D_PATH *path)
{
    if (wp->flags_0 & 1)
    {
        path->box_38 = wp->position;
        path->box_30 = path->box_38;
        path->box_38.y -= 0x280;
        Set_Atari(&path->box_30, 0x100, 0, 0, wp->work_id_1, &wp->hit_BC, 0x2000000, 0, 0);
        Set_Atari(&path->box_38, 0x60, 0, 0, wp->work_id_1, &wp->hit_C4, 0x2000000, 0, 0);
    }
}

// A sign that bobs in place and can be read: runs its routine (st0d_sign_tbl), bobs on a sine and
// is solid.
void st0d_sign_move(STAGE_PROP *wp, uint16 *bob)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0d_unit_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0d_sign_tbl[wp->routine_0](wp, bob);
    wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
}

// Routine 0: model and the bob around its spawn height.
void st0d_sign_init(ST0D_ACTOR *wp, uint16 *bob)
{
    wp->flags_0 = (uint8)wp->flags_0 | 6;
    if (STAGE_GAME.stage_no == 0xD)
    {
        Model_work_init2(wp, 0);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->color_B4     = 0x808080;
    wp->data_10      = st0d_sign_box;
    wp->timer_C      = 0;
    wp->value_E      = 1;
    bob[0]           = 0;
    bob[1]           = wp->position.y;
    wp->velocity.v.x = 0;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    wp->routine_1    = 0;
    wp->routine_0++;
}
