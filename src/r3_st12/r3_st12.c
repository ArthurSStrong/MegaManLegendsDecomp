#include "common.h"
#include "st12.h"

// Installs the stage's slot routine tables.
void st12_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st12_em_kind_tbl;
    STAGE_TABLE_5A4 = st12_w5a4_kind_tbl;
    STAGE_TABLE_10C = st12_shl_kind_tbl;
    STAGE_TABLE_48  = st12_w48_kind_tbl;
    STAGE_TABLE_24  = st12_eve_kind_tbl;
    STAGE_TABLE_50  = st12_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st12_room_init(void)
{
    Map_layer_set(st12_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_AREA_SP.w  = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_AREA_SP.h  = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_AREA_SP.x0 = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_AREA_SP.z0 = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_AREA_SP.x1 = STAGE_MAP_AREA_SP.x0 + STAGE_MAP_AREA_SP.w;
    STAGE_MAP_AREA_SP.z1 = STAGE_MAP_AREA_SP.z0 + STAGE_MAP_AREA_SP.h;
    STAGE_MAP_INFO       = STAGE_CELL_INFO;
    STAGE_MAP_CELLS      = STAGE_MAP_TBL[Game_work.area_no].cells;
    if (Game_work.area_no == 0)
    {
        Sce_flag_on(0x31F);
    }
    STAGE_PL_BYTE(0x44E) = 0;
    STAGE_MAP_EXITS      = st12_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(st12_room_spawn_tbl[Game_work.area_no], Room_entry_flags);
    Fog_room_set(st12_room_shade_tbl[st12_room_shade_idx[Game_work.area_no]],
                 st12_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st12_room_reset();
}

// Resets the room script's routines (routine_4..7 of Room_work).
void st12_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st12_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st12_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st12_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st12_room0_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st12_room0_script_2_list);
        wp->routine_4++;
    }
}

void st12_room0_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st12_room0_list);
        wp->routine_4++;
    }
}

void st12_room0_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st12_room0_list);
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x21) && !Sce_flag_test(0x6A))
            {
                Sce_slot_close(0);
                Sce_event_start(0x33);
                wp->routine_4++;
                Sce_flag_on(0x6A);
            }
            break;
        case 2: // done (the empty case shapes retail's compare tree)
            break;
    }
}

void st12_room0_script_8(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    if (wp->routine_4 == 0)
    {
        for (i = 0; i < 4; i++)
        {
            Map_obj_model_swap(Scr_cell_get(&st12_room0_swap_cells[i]), st12_room0_swap_models[i]);
        }
        Sce_slot_open_list(st12_room0_script_8_list);
        wp->routine_4++;
    }
}

void st12_room0_script_9(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    if (wp->routine_4 == 0)
    {
        for (i = 0; i < 4; i++)
        {
            Map_obj_model_swap(Scr_cell_get(&st12_room0_swap_cells[i]), st12_room0_swap_models[i]);
        }
        Sce_slot_open_list(st12_room0_script_9_list);
        wp->routine_4++;
    }
}

void st12_room0_script_10(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    if (wp->routine_4 == 0)
    {
        for (i = 0; i < 4; i++)
        {
            Map_obj_model_swap(Scr_cell_get(&st12_room0_swap_cells[i]), st12_room0_swap_models[i]);
        }
        Sce_slot_open_list(st12_room0_script_10_list);
        wp->routine_4++;
    }
}

// Until scene flag 0x1FF is set: opens an extra slot, except when scene flag 0x238 is set or
// when flag 0x21 is set without 0x6A at Game_work.sce_no 7; then sets 0x1FF.
sint32 st12_first_script(void)
{
    if (!Sce_flag_test(0x21) || Sce_flag_test(0x6A) || STAGE_GAME_SCE_NO != 7)
    {
        if (!Sce_flag_test(0x238))
        {
            Sce_slot_open_keep(st12_first_script_slots);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

void st12_entry_set(uint8 arg0)
{
    Room_entry_mode   = -1;
    Room_entry_stage  = 0xC;
    Room_entry_room   = arg0;
    Room_entry_dest_z = 0;
    Room_entry_dest_y = 0;
    Room_entry_dest_x = 0;
    Room_entry_rot    = 0;
    Room_entry_flags  = 0;
}

void st12_script_nop(void)
{
}

void st12_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_FX *fx;

    if (wp->frame_10 == 0)
    {
        st12_entry_set(1);
    }
    if (wp->frame_10 == 0xB)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->y_1E    = -0x14D;
            fx->timer_D = 0;
            fx->x_1C    = 0;
            fx->z_20    = -0x370;
        }
    }
}

void st12_event_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st12_entry_set(2);
        child = wp->child_2C;
        child->flags_0 |= 6;
        child = wp->child_30;
        child->flags_0 |= 6;
        child = wp->child_34;
        child->flags_0 |= 6;
        child = wp->child_38;
        child->flags_0 |= 6;
        child = wp->child_44;
        child->flags_0 |= 6;
        child = wp->child_40;
        child->flags_0 |= 6;
        child = wp->child_3C;
        child->flags_0 |= 6;
    }
    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_34;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_38;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_44;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_40;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_3C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st12_script_nop_a74(void)
{
}

void st12_script_nop_a7c(void)
{
}

void st12_event_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st12_entry_set(3);
        child          = wp->child_2C;
        child->flags_0 = 0;
        child          = wp->child_30;
        child->flags_0 = 0;
        child          = wp->child_34;
        child->flags_0 = 0;
        child          = wp->child_38;
        child->flags_0 = 0;
        child          = wp->child_44;
        child->flags_0 = 0;
        child          = wp->child_40;
        child->flags_0 = 0;
        child          = wp->child_3C;
        child->flags_0 = 0;
        if (wp->frame_10 == 0)
        {
            child            = wp->child_24;
            child->routine_1 = 1;
            child->routine_2 = 0xA;
            child->flags_0 |= 6;
            child            = wp->child_28;
            child->routine_1 = 1;
            child->routine_2 = 0xA;
            child->flags_0 |= 6;
        }
    }
}

// Script step: hides two children, swaps four map models and requests entry 0.
// Not referenced.
void st12_event_script_step_unused(STAGE_ROOM *wp)
{
    uint32 i;

    if (wp->frame_10 == 0)
    {
        wp->child_24->flags_0 = 0;
        wp->child_28->flags_0 = 0;
        for (i = 0; i < 4; i++)
        {
            Map_obj_model_swap(Scr_map_cell_get(0, &st12_event_script_unused_swap_cells[i]),
                               st12_event_script_unused_swap_models[i]);
        }
        st12_entry_set(0);
    }
}

void st12_event_script_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st12_entry_set(4);
        child = wp->child_48;
        child->flags_0 |= 6;
        child = wp->child_4C;
        child->flags_0 |= 6;
        child = wp->child_50;
        child->flags_0 |= 6;
    }
}

void st12_event_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0xA)
    {
        child            = wp->child_48;
        child->routine_1 = 1;
        child->routine_2 = 0x14;
        child            = wp->child_4C;
        child->routine_1 = 1;
        child->routine_2 = 0x15;
        child            = wp->child_50;
        child->routine_1 = 1;
        child->routine_2 = 0x16;
    }
}

void st12_event_init(STAGE_ROOM *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st12_event_camera;
    wp->script_A4          = st12_event_script;
    for (i = 0; i < 0xC; i++)
    {
        Sce_slot_open(&st12_event_slot_tbl[i]);
    }
}

void st12_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st12_event_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                Sce_camera_start(0, 0, 0);
                wp->routine_4++;
                pl->flags_0 ^= 2;
            }
            break;
        case 1:
            Sound_seq_stop_all();
            Sound_se_stop_all();
            Cd_xa_play_id(0x20010015);
            wp->routine_4++;
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 5;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 4:
            Fade_start(3);
            wp->routine_4++;
            // fall through
        case 5:
            st12_event_init(wp);
            wp->routine_4++;
            // fall through
        case 6:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4 = 10;
            }
            // fall through
        case 10:
            st12_event_step_call((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x13;
                Room_entry_room     = 2;
                Room_entry_dest_x   = 0x100;
                Room_entry_dest_y   = -0x61;
                Room_entry_dest_z   = 0x80;
                Room_entry_rot      = 0x800;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                wp->flags_0         = 0;
                pl->fixed_428.x     = 0xFE << 16;
                pl->fixed_428.y     = -0x61 << 16;
                pl->fixed_428.z     = 0xBF << 16;
                pl->flags_0 |= 3;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_saved_x = 0;
                pl->rot_saved_y = 0x804;
                pl->rot_saved_z = 0;
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
            }
            break;
    }
}
