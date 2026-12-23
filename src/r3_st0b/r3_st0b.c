#include "common.h"
#include "st0b.h"

// Installs the stage's slot routine tables.
void st0b_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st0b_em_kind_tbl;
    STAGE_TABLE_5A4 = st0b_w5a4_kind_tbl;
    STAGE_TABLE_10C = st0b_shl_kind_tbl;
    STAGE_TABLE_48  = st0b_w48_kind_tbl;
    STAGE_TABLE_24  = st0b_eve_kind_tbl;
    STAGE_TABLE_50  = st0b_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st0b_room_init(void)
{
    STAGE_MAP_WORK *mw;
    sint32 room;
    void *spawns;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st0b_room_layer_tbl[Game_work.area_no]);
    room                 = Game_work.area_no;
    mw->w                = STAGE_MAP_TBL[room].w;
    mw->h                = STAGE_MAP_TBL[room].h;
    mw->x0               = STAGE_MAP_TBL[room].x0;
    mw->z0               = STAGE_MAP_TBL[room].z0;
    mw->x1               = mw->x0 + mw->w;
    mw->z1               = mw->z0 + mw->h;
    mw->cells            = STAGE_MAP_TBL[room].cells;
    mw->info             = STAGE_CELL_INFO;
    STAGE_PL_BYTE(0x44E) = 1;
    if (STAGE_GAME.warp_flag)
    {
        STAGE_GAME.warp_stage_no = 8;
        STAGE_GAME.warp_area_no  = 0;
    }
    spawns    = st0b_room_spawn_tbl[room];
    mw->exits = st0b_room_exit_tbl[room];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st0b_room_shade_tbl[st0b_room_shade_idx[Game_work.area_no]],
                 st0b_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st0b_room_reset();
}

// Clears the room's slot list and resets the room script's routines.
void st0b_room_reset(void)
{
    Sce_slot_list_clear();
    Room_work_1 = 0;
}

// Runs the current room's script.
void st0b_room_script(void)
{
    st0b_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st0b_room2_script_5(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x1C))
            {
                wp->routine_4 = 2;
            }
            else
            {
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x1B))
            {
                Sce_event_start(0x21);
                wp->routine_4 = 0xFF;
            }
            break;
        case 2:
            if (Sce_flag_test(0x1F))
            {
                Sce_event_start(0x26);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st0b_room3_script_5(STAGE_ROOM *wp)
{
    if ((wp->routine_5 == 0) && (Sce_flag_test(0x1D) != 0))
    {
        Sce_event_start(0x23);
        wp->routine_5 = 0xFF;
    }
}

void st0b_room2_script_6(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x27))
            {
                Sce_slot_open_list(Sce_flag_test(0x54) ? &st0b_room_list
                                                       : st0b_room2_script_6_list);
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_slot_open_list(&st0b_room_list);
                if (Sce_flag_test(0x29))
                {
                    wp->routine_4 = 0xFF;
                }
                else
                {
                    wp->routine_4 = 1;
                }
            }
            break;
        case 1:
            if (Sce_flag_test(0x29))
            {
                Sce_event_start(0x27);
                wp->routine_4 = 0xFF;
            }
            break;
        case 2: // idle: the switch needs it for retail's compare tree
            break;
    }
}

void st0b_room_list_open(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0b_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st0b_event_21_run(STAGE_ROOM *wp)
{
    st0b_event_21_tbl[wp->routine_4](wp);
}

void st0b_event_21_step_0(STAGE_ROOM *wp)
{
    ST0B_PL *pl;
    STAGE_OBJ *child;

    pl = ST0B_PL_PTR;
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x7E, 0x80);
            Sce_camera_start(0, 0, 0);
            wp->work_A = 0x80;
            // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
            *(uint32 *)&wp->timer_C = 0;
            Sce_camera_work.cmd_C0  = st0b_event_21_camera_0;
            wp->script_A4           = st0b_event_21_script_0;
            Sce_slot_open(&st0b_event_21_slots_0[0]);
            child            = wp->child_24;
            child->routine_1 = 9;
            child->routine_2 = 0;
            st0b_event_21_entry_set(0, 0);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->flags_0 |= 1;
                pl->flags_BD |= 0x10;
                wp->routine_5++;
            }
            break;
        case 2:
            Fade_start(2);
            Cd_read_comb(0x7D);
            wp->routine_5++;
            break;
        case 3:
            if (Fade_busy == 0 && Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x2000000D);
                Close_WORK_5A4(wp->child_24);
                Sce_slot_open(&st0b_event_21_slots_0[0]);
                Sce_slot_open(&st0b_event_21_slots_0[1]);
                Sce_slot_open(&st0b_event_21_slots_0[2]);
                wp->routine_5++;
            }
            break;
        case 4:
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0b_event_21_camera_1;
                wp->script_A4          = st0b_event_21_script_1;
                wp->routine_5          = 0;
                wp->work_A &= 1;
                wp->routine_4++;
            }
            break;
    }
    st0b_event_21_screen_tile_draw(st0b_event_21_dark, st0b_event_21_dark, st0b_event_21_dark, 2);
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0b_event_21_step_1(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 == 0xFF)
    {
        Fade_start(0x14);
        wp->routine_4++;
        wp->routine_5 = 0;
    }
    else
    {
        wp->script_A4[1](wp);
        if (Sce_skip_check() != 0 || wp->work_A == 1)
        {
            Fade_start(8);
            wp->routine_4++;
            wp->routine_5 = 0;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0b_event_21_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (Fade_busy == 0)
    {
        switch (wp->routine_5)
        {
            case 0:
                Cd_subcmd(0, 1, 0);
                Obj_work_flag_change(0x7E, 0x80);
                Cd_read_comb(0x7E);
                wp->routine_5++;
                break;
            case 1:
                if (Cd_read_sync2() == 0)
                {
                    Draw_dist_far();
                    wp->routine_5++;
                }
                break;
            case 2:
                Camera_work.mode_4 = 1;
                Camera_reset();
                pl = &Player_work;
                Player_control_on(pl);
                STAGE_PL.ride_flag = 0;
                pl->flags_0 |= 3;
                wp->routine_5++;
                break;
            case 3:
                st0b_event_21_entry_set(1, 2);
                wp->flags_0 = 0;
                break;
        }
    }
    if (wp->work_A != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st0b_event_21_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (st0b_event_21_dark != 0)
    {
        st0b_event_21_screen_tile_draw(st0b_event_21_dark, st0b_event_21_dark,
                                       st0b_event_21_dark, 2);
        st0b_event_21_dark--;
    }
    if (wp->frame_10 == 0x64)
    {
        child               = wp->child_24;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_21_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 0:
            child               = wp->child_24;
            child->routine_1    = 2;
            child->routine_2    = 0;
            child->u_C.b.byte_D = 0;
            break;
        case 40:
            wp->child_28->u_C.b.byte_D = 0;
            break;
        case 50:
            wp->child_2C->u_C.b.byte_D = 0;
            break;
    }
}

void st0b_event_21_script_1_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_24);
        Close_WORK_5A4(wp->child_28);
        Close_EM_WORK(wp->child_2C);
        st0b_event_21_entry_set(0, 2);
    }
}

void st0b_event_21_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_FX *fx;

    if (wp->frame_10 == 0x1E)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->x_1C    = -0x1068;
            fx->y_1E    = -0x1CF;
            fx->timer_D = 0;
            fx->z_20    = -0x15EF;
        }
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->x_1C    = -0x1068;
            fx->y_1E    = -0x1CF;
            fx->timer_D = 0;
            fx->z_20    = -0x1630;
        }
    }
}

void st0b_event_21_script_1_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Sce_slot_open(&st0b_event_21_slots_1[0]);
        Sce_slot_open(&st0b_event_21_slots_1[1]);
        Sce_slot_open(&st0b_event_21_slots_1[2]);
        Sce_slot_open(&st0b_event_21_slots_1[3]);
        Sce_slot_open(&st0b_event_21_slots_1[4]);
    }
}

void st0b_event_21_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_28);
        Close_EM_WORK(wp->child_2C);
        Close_EM_WORK(wp->child_30);
        Close_EM_WORK(wp->child_34);
        Close_EM_WORK(wp->child_38);
        st0b_event_21_entry_set(0, 0);
        wp->routine_6 = 0;
    }
    if (wp->routine_6 == 0)
    {
        Sce_slot_open(&st0b_event_21_slots_0[0]);
        child            = wp->child_24;
        child->routine_1 = 3;
        child->routine_2 = 0;
        Sce_slot_open(&st0b_event_21_slots_0[1]);
        child            = wp->child_28;
        child->routine_1 = 2;
        child->routine_2 = 0;
        Sce_slot_open(&st0b_event_21_slots_0[2]);
        obj            = wp->child_2C;
        obj->routine_1 = 0;
        obj->routine_2 = 0;
        wp->routine_6++;
    }
}

void st0b_event_21_script_1_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0xA)
    {
        child               = wp->child_28;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_21_script_1_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 5;
        child->routine_2 = 0;
        child            = wp->child_28;
        child->routine_1 = 4;
    }
}

void st0b_event_21_script_1_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 0:
            child            = wp->child_24;
            child->routine_1 = 6;
            child->routine_2 = 0;
            break;
        case 0x50:
            child            = wp->child_24;
            child->routine_1 = 7;
            child->routine_2 = 0;
            break;
        case 0x104:
            child            = wp->child_24;
            child->routine_1 = 8;
            child->routine_2 = 0;
            break;
    }
}

void st0b_event_21_script_1_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
}

void st0b_event_21_entry_set(sint32 arg0, uint8 arg1)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0xB;
    Room_entry_room     = arg1;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    if (arg0 != 0)
    {
        Room_entry_dest_x = 0xA00;
        Room_entry_dest_y = -0x262;
        Room_entry_dest_z = -0x2000;
        Room_entry_rot    = 0x600;
        return;
    }
    Room_entry_dest_x = 0;
    Room_entry_dest_y = 0;
    Room_entry_dest_z = 0;
    Room_entry_rot    = 0;
}

// Draws a translucent full-screen rectangle (abr: the blend mode).
void st0b_event_21_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr)
{
    ST0B_TILE *tile;
    DR_MODE *mode;

    tile = (ST0B_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->g0   = g;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->r0   = r;
    tile->b0   = b;
    tile->code |= 2;
    mode = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st0b_event_23_run(STAGE_ROOM *wp)
{
    st0b_event_23_tbl[wp->routine_4](wp);
}

void st0b_event_23_step_0(STAGE_ROOM *wp)
{
    ST0B_PL *pl;

    pl = ST0B_PL_PTR;
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x7E, 0x80);
            Sce_camera_start(0, 0, 0);
            wp->work_A = 0x80;
            // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
            *(uint32 *)&wp->timer_C = 0;
            Sce_camera_work.cmd_C0  = st0b_event_23_camera_0;
            wp->script_A4           = st0b_event_23_script_0;
            st0b_event_23_entry_set(4);
            Cd_read_comb(0x7F);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->flags_0 &= ~3;
                pl->flags_BD |= 0x10;
                wp->routine_5++;
            }
            break;
        case 2:
            pl->routine_1++;
            wp->routine_5++;
            break;
        case 3:
            if (Cd_read_sync2() == 0)
            {
                Sce_slot_open(&st0b_event_23_slots_0[0]);
                Sce_slot_open(&st0b_event_23_slots_0[1]);
                Sce_slot_open(&st0b_event_23_slots_0[2]);
                Cd_xa_play_id(0x2000000C);
                wp->routine_5++;
            }
            break;
        case 4:
            if (Sce_cd_reading() != 0)
            {
                Fade_start(2);
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0b_event_23_camera_1;
                wp->script_A4          = st0b_event_23_script_1;
                wp->routine_5++;
            }
            break;
        case 5:
            if (Fade_busy == 0)
            {
                wp->routine_5 = 0;
                wp->routine_6 = 0;
                wp->routine_7 = 0;
                wp->work_A &= 1;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0b_event_23_step_1(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 == 0xFF)
    {
        Fade_start(0xA);
        wp->routine_4++;
        wp->routine_5 = 0;
    }
    else
    {
        wp->script_A4[1](wp);
        if ((wp->cut_no_8 != 2 && Sce_skip_check() != 0) || wp->work_A == 1)
        {
            Fade_start(8);
            wp->routine_4++;
            wp->routine_5 = 0;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

// Registers: retail keeps the constant 2 of the camera stores in a0 (the call's first argument) and
// loads &Player_work into a1 before them
void st0b_event_23_step_2(STAGE_ROOM_WORK *wp)
{
    if (Fade_busy == 0)
    {
        switch (wp->routine_5)
        {
            case 0:
                Cd_subcmd(0, 1, 0);
                Obj_work_flag_change(0x7E, 0x80);
                wp->routine_5++;
                break;
            case 1:
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                Player_control_on(&Player_work);
                wp->routine_5++;
                break;
            case 2:
                Room_entry_mode     = 2;
                Room_entry_room     = 2;
                Room_entry_stage    = 0xB;
                Room_entry_dest_x   = -0x200;
                Room_entry_dest_y   = -0x101;
                Room_entry_dest_z   = -0x300;
                Room_entry_rot      = 0x800;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                STAGE_PL.ride_flag  = 0;
                STAGE_GAME.aim_lock = 0;
                Player_work.flags_0 |= 3;
                Sce_no_advance();
                wp->flags_0 = 0;
                break;
        }
    }
    if (wp->work_A != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st0b_event_23_script_1_step_0(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0x1E:
            wp->child_24->u_C.b.byte_D = 0;
            wp->child_28->u_C.b.byte_D = 0;
            wp->child_3C->u_C.b.byte_D = 0;
            wp->routine_6++;
            break;
        case 0x23:
        case 0x3A:
        case 0x3E:
            wp->routine_7++;
            break;
        case 0x37:
        case 0x3B:
        case 0x3F:
            wp->routine_7 = 0;
            break;
    }
    if (wp->routine_6 != 0)
    {
        Sce_camera_work.off_A4 = st0b_event_23_step_0_shake_tbl[STAGE_FRAME & 3] << 16;
    }
    if (wp->routine_7 != 0)
    {
        st0b_event_23_screen_tile_draw(0x80, 0x80, 0x80, 2);
    }
}

void st0b_event_23_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 0:
            wp->routine_6          = 0;
            Sce_camera_work.off_A4 = 0;
            child                  = wp->child_24;
            child->routine_1       = 2;
            child->routine_2       = 0;
            child->u_C.b.byte_D    = 0;
            break;
        case 0xB4:
            wp->routine_6++;
            break;
        case 0xFA:
            wp->routine_6          = 0;
            Sce_camera_work.off_A4 = 0;
            break;
    }
    if (wp->routine_6 != 0)
    {
        Sce_camera_work.off_A4 = st0b_event_23_step_1_shake_tbl[STAGE_FRAME & 3] << 16;
    }
}

void st0b_event_23_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->routine_1    = 2;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_23_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_3C;
        child->routine_1    = 2;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_23_script_1_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_24;
        child->routine_1    = 3;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_23_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_24;
        child->routine_1    = 4;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st0b_event_23_script_1_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_24);
        Close_WORK_5A4(wp->child_28);
        Close_EM_WORK(wp->child_3C);
        Sce_slot_open(&st0b_event_23_slots_0[3]);
        wp->child_24->routine_1 = 2;
        st0b_event_23_entry_set(5);
    }
    if (wp->frame_10 == 0x46)
    {
        Fade_start(0xE);
    }
    st0b_event_23_dust(wp);
}

void st0b_event_23_script_1_step_7(STAGE_ROOM *wp)
{
    sint32 i;

    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Cd_subcmd(0, 1, 0);
                Close_WORK_5A4(wp->child_24);
                Obj_work_flag_change(0x7E, 0x80);
                wp->work_A = 0x80;
                Fade_start(7);
                Cd_read_comb(0x80);
                wp->routine_5++;
            }
            break;
        case 1:
            if (Cd_read_sync2() == 0 && Fade_busy == 0)
            {
                Cd_xa_play_id(0x20000010);
                wp->frame_10 = 0;
                wp->routine_5++;
            }
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                if (wp->frame_10 == 0x14)
                {
                    for (i = 0; i < 4; i++)
                    {
                        Sce_slot_open(&st0b_event_23_slots_3[i]);
                    }
                    Sce_slot_open(&st0b_event_23_slots_2[0]);
                    Sce_slot_open(&st0b_event_23_slots_2[7]);
                    wp->work_A &= 1;
                    wp->routine_5++;
                }
            }
            else
            {
                wp->frame_10 = 0;
            }
            break;
        case 3:
            if (wp->frame_10 == 500)
            {
                wp->routine_5 = 0;
                Sce_script_next();
                for (i = 0; i < 4; i++)
                {
                    Close_EM_WORK((&wp->child_24)[i]);
                }
                Close_EM_WORK(wp->child_3C);
                Close_SHL_WORK(wp->child_38);
                Sce_slot_open(st0b_event_23_slots_0);
                st0b_event_23_entry_set(1);
            }
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
}

void st0b_event_23_script_1_step_8(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0x96:
            wp->child_24->u_C.b.byte_D = 0;
            break;
        case 0xB4:
            Sce_slot_open(st0b_event_23_slots_1);
            break;
    }
}

void st0b_event_23_script_1_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_24;
        child->u_C.b.byte_D++;
    }
}

void st0b_event_23_script_1_step_10(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_24);
        Close_WORK_5A4(wp->child_28);
        Sce_slot_open(&st0b_event_23_slots_0[4]);
        Sce_slot_open(&st0b_event_23_slots_0[2]);
        Sce_slot_open(&st0b_event_23_slots_0[9]);
        st0b_event_23_entry_set(5);
    }
}

void st0b_event_23_script_1_step_11(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_3C);
        Close_SHL_WORK(wp->child_38);
        Close_EM_WORK(wp->child_24);
        Sce_slot_open(&st0b_event_23_slots_0[0]);
        Sce_slot_open(&st0b_event_23_slots_0[1]);
        st0b_event_23_entry_set(1);
    }
}

void st0b_event_23_script_1_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 7;
        child            = wp->child_24;
        child->u_C.b.byte_D++;
    }
    if (wp->frame_10 == 0x1E)
    {
        other               = wp->child_28;
        other->u_C.b.byte_D = 0;
    }
}

void st0b_event_23_script_1_step_13(STAGE_ROOM *wp)
{
    sint32 i;

    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_24);
        Close_WORK_5A4(wp->child_28);
        Sce_slot_open(&st0b_event_23_slots_0[2]);
        Sce_slot_open(&st0b_event_23_slots_0[9]);
        for (i = 0; i < 5; i++)
        {
            Sce_slot_open(&st0b_event_23_slots_0[4 + i]);
        }
        st0b_event_23_entry_set(5);
    }
}

void st0b_event_23_entry_set(uint8 arg0)
{
    Room_entry_stage    = 0xB;
    Room_entry_mode     = -1;
    Room_entry_room     = arg0;
    Room_entry_flags    = 0;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

// Draws a translucent full-screen rectangle (abr: the blend mode).
void st0b_event_23_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr)
{
    ST0B_TILE *tile;
    DR_MODE *mode;

    tile = (ST0B_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->g0   = g;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->r0   = r;
    tile->b0   = b;
    tile->code |= 2;
    mode = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st0b_event_23_dust(STAGE_ROOM *wp)
{
    ST0B_DUST *ep;
    STCOM_SVECTOR pos[8] = {{-0xB8, -0x64, -0x1F4, 0},  {0x64, -0x2BC, 0xC8, 0},
                            {0xDC, -0x78, -0xA, 0},     {-0xB4, -0xC8, 0xFA, 0},
                            {0x82, -0x96, -0x12C, 0},   {-0xDC, -0x1A4, -0xDC, 0},
                            {-0xC8, -0x190, -0x12C, 0}, {-0x29, -0x320, 0x78, 0}};

    switch (wp->frame_10)
    {
        case 0x14:
        case 0x1C:
        case 0x24:
        case 0x28:
        case 0x30:
        case 0x38:
        case 0x3C:
        case 0x44:
        case 0x4C:
            ep = (ST0B_DUST *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 5;
                ep->kind_2    = 0x80;
                ep->variant_3 = 0x41;
                ep->value_4   = 0;
                ep->value_C   = 0;
                ep->value_D   = 3;
                ep->pos_38.x  = st0b_event_23_dust_pos[wp->frame_10 / 20 - 1].x + (rand() & 0x1F);
                ep->pos_38.y  = st0b_event_23_dust_pos[wp->frame_10 / 20 - 1].y + (rand() & 0x1F);
                ep->pos_38.z  = st0b_event_23_dust_pos[wp->frame_10 / 20 - 1].z - 0x1F;
            }
            // fall through
        case 0xA:
        case 0x1E:
        case 0x34:
        case 0x46:
        case 0x50:
        case 0x58:
            ep = (ST0B_DUST *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 5;
                ep->kind_2    = 0x80;
                ep->value_4   = 0;
                ep->variant_3 = 0x40;
                ep->value_C   = 0;
                ep->value_D   = 0;
                ep->pos_38.x  = pos[rand() & 7].x;
                ep->pos_38.y  = pos[rand() & 7].y;
                ep->pos_38.z  = pos[rand() & 7].z;
            }
            break;
    }
}

void st0b_event_26_run(STAGE_ROOM *wp)
{
    st0b_event_26_tbl[wp->routine_4](wp);
}

void st0b_event_26_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                Player_work.routine_0 = 3;
                Player_work.routine_1 = 0;
                pl->flags_0 &= ~2;
                wp->routine_5++;
                st0b_event_26_dist = 0x190;
            }
            break;
        case 1:
            Obj_work_flag_change(0x56, 0x80);
            obj = Sce_slot_open(st0b_event_26_slots);
            obj->flags_6 &= ~0x20;
            Cd_xa_play_id(0x20010008);
            wp->routine_5++;
            break;
        case 2:
            Sce_camera_start(0, 0, 0);
            // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
            *(uint32 *)&wp->timer_C = 0;
            Sce_camera_work.cmd_C0  = st0b_event_26_camera_1;
            wp->script_A4           = st0b_event_26_script_1;
            Fade_start(2);
            Sce_camera_script_exec();
            Sce_script_update();
            wp->routine_5++;
            // fall through
        case 3:
            Sce_camera_script_exec();
            Sce_script_update();
            if (Fade_busy == 0)
            {
                Sce_camera_work.cmd_C0 = st0b_event_26_camera_0;
                wp->script_A4          = st0b_event_26_script_0;
                wp->routine_5          = 0;
                wp->routine_6          = 0;
                wp->routine_7          = 0;
                wp->routine_4++;
            }
            break;
    }
}

void st0b_event_26_step_1(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
        if (Sce_skip_check() != 0 && !(wp->work_A & 0x80))
        {
            wp->work_A |= 1;
            Fade_start(0xA);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    else
    {
        wp->routine_5 = 0;
        wp->routine_4 += 2;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0b_event_26_step_2(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if (Fade_busy == 0)
    {
        wp->routine_4++;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0b_event_26_step_3(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            wp->routine_5++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x56, 0x80);
                if (wp->work_A & 1)
                {
                    Draw_dist_far();
                }
                Sce_script_next();
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                Cd_subcmd(0, 1, 0);
                wp->routine_5++;
            }
            break;
        case 2:
            Room_entry_mode     = 2;
            Room_entry_stage    = 0xD;
            Room_entry_dest_x   = 0x708;
            Room_entry_dest_y   = -0x81;
            Room_entry_room     = 0;
            Room_entry_dest_z   = -0x28;
            Room_entry_rot      = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 2;
            STAGE_PL.ride_flag  = 0;
            Player_work.flags_0 |= 3;
            STAGE_GAME.aim_lock = 0;
            Sce_flag_off(0x1F);
            wp->flags_0 = 0;
            break;
    }
}

void st0b_event_26_script_0_step_0(void)
{
    Sce_script_next();
}

void st0b_event_26_script_0_step_1(STAGE_ROOM *wp)
{
    STCOM_FIXED_VECTOR fixed;
    STCOM_SVECTOR move;
    STAGE_OBJ *obj;

    obj = wp->child_24;
    switch (wp->routine_6)
    {
        case 0:
            if (st0b_event_26_dist > 0xC8)
            {
                st0b_event_26_dist -= 8;
            }
            else if (wp->frame_10 >= 0x74)
            {
                wp->routine_6++;
            }
            break;
        case 1:
            if (st0b_event_26_dist < 0x3C0)
            {
                st0b_event_26_dist += 0x10;
            }
            break;
    }
    Calc_local_vec(&fixed, obj->rotation.y, st0b_event_26_dist, 0, 0);
    Obj_pos_adj_round(&fixed, &move);
    obj->position.x += move.x;
    obj->position.z += move.z;
}

void st0b_event_26_script_0_step_4(STAGE_ROOM *wp)
{
    STCOM_FIXED_VECTOR fixed;
    STCOM_SVECTOR move;
    STAGE_OBJ *obj;

    obj = wp->child_24;
    switch (wp->routine_6)
    {
        case 0:
        case 1:
            wp->routine_6++;
            break;
        case 2:
            Fade_start(0xA);
            wp->routine_6++;
            break;
        case 3:
            if (Fade_busy == 0)
            {
                Sce_script_next();
            }
            break;
    }
    Calc_local_vec(&fixed, obj->rotation.y, st0b_event_26_dist, 0, 0);
    Obj_pos_adj_round(&fixed, &move);
    obj->position.x += move.x;
    obj->position.z += move.z;
}

void st0b_w5a4_09_08_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    st0b_w5a4_09_08_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    st0b_w5a4_09_08_face_update(wp, face);
}

void st0b_w5a4_09_08_pose_0(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    wp->flags_0 |= 2;
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    Model_work_init(wp, &wp->variant_3);
    switch (Scene_work.u_8.b.cut_no)
    {
        case 0:
            EM_Char_Set(wp, 8, 0);
            st0b_w5a4_09_08_face_set(wp, face, 3);
            wp->routine_1 = 1;
            break;
        case 3:
            EM_Char_Set(wp, 0xA, 0);
            st0b_w5a4_09_08_face_set(wp, face, 4);
            wp->position.x = 0x104;
            wp->position.y = 0x14;
            wp->position.z = 0xD2;
            wp->routine_1  = 3;
            break;
        case 5:
            EM_Char_Set(wp, 0xB, 0);
            st0b_w5a4_09_08_face_set(wp, face, 7);
            wp->position.x = 0x104;
            wp->position.y = 0x14;
            wp->position.z = 0xD2;
            wp->routine_1  = 4;
            break;
    }
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_09_08_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        st0b_w5a4_09_08_face_set(wp, face, 3);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x1E)
    {
        st0b_w5a4_09_08_face_set(wp, face, 0);
    }
}

void st0b_w5a4_09_08_pose_2(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 9, 0);
        st0b_w5a4_09_08_face_set(wp, face, 1);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x19)
    {
        st0b_w5a4_09_08_face_set(wp, face, 2);
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x91)
    {
        st0b_w5a4_09_08_face_set(wp, face, 5);
    }
}

void st0b_w5a4_09_08_pose_3(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xA, 0);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 1:
            st0b_w5a4_09_08_face_set(wp, face, 4);
            wp->u_C.b.byte_D = 0;
            break;
        case 0x55:
            st0b_w5a4_09_08_face_set(wp, face, 4);
            break;
        case 0x48:
        case 0xAA:
            st0b_w5a4_09_08_face_set(wp, face, 6);
            break;
    }
}

void st0b_w5a4_09_08_pose_4(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xB, 0);
        st0b_w5a4_09_08_face_set(wp, face, 7);
        wp->routine_2++;
    }
    if (STAGE_SCENE_BYTE(9) == 1)
    {
        switch (Scene_work.frame_10)
        {
            case 0x20:
                st0b_w5a4_09_08_face_set(wp, face, 8);
                break;
            case 0x12C:
            case 0x15E:
                st0b_w5a4_09_08_face_set(wp, face, 9);
                break;
        }
    }
}

void st0b_w5a4_09_08_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st0b_w5a4_09_08_face_eyes_tbl[index];
    face->mouth_10 = st0b_w5a4_09_08_face_mouth_tbl[index];
}

void st0b_w5a4_09_08_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(face->shape_0, 0x33, 0x37, 5));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(face->shape_6, 0x33, 0x37, 5));
    }
    face->prev_8 = face->shape_6;
}

void st0b_w5a4_09_09_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    st0b_w5a4_09_09_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    st0b_w5a4_09_09_face_update(wp, face);
}

void st0b_w5a4_09_09_pose_0(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 1, 0);
    st0b_w5a4_09_09_face_set(wp, &wp->u_4E0.face, 0);
    wp->routine_1 = 1;
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_09_09_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0x28:
            st0b_w5a4_09_09_face_set(wp, face, 1);
            break;
        case 0x41:
            st0b_w5a4_09_09_face_set(wp, face, 0);
            break;
    }
}

void st0b_w5a4_09_09_pose_2(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 2, 0);
    st0b_w5a4_09_09_face_set(wp, &wp->u_4E0.face, 0xB);
    wp->routine_1 = 3;
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_09_09_pose_3(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        st0b_w5a4_09_09_face_set(wp, face, 2);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0xA:
        case 0x2D:
        case 0x96:
            st0b_w5a4_09_09_face_set(wp, face, 3);
            break;
        case 0x1E:
        case 0x87:
        case 0xC0:
            st0b_w5a4_09_09_face_set(wp, face, 0xB);
            break;
    }
}

void st0b_obj_nop(void)
{
}

void st0b_w5a4_09_09_pose_5(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        st0b_w5a4_09_09_face_set(wp, face, 5);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0x64:
            st0b_w5a4_09_09_face_set(wp, face, 6);
            break;
        case 0x50:
        case 0x91:
            st0b_w5a4_09_09_face_set(wp, face, 7);
            break;
        case 0x9B:
        case 0xD2:
            st0b_w5a4_09_09_face_set(wp, face, 0xC);
            break;
        case 0xB4:
        case 0x11D:
            st0b_w5a4_09_09_face_set(wp, face, 5);
            break;
        case 0x12C:
            st0b_w5a4_09_09_face_set(wp, face, 8);
            break;
        case 0x140:
            st0b_w5a4_09_09_face_set(wp, face, 0xD);
            break;
        case 0x16D:
            st0b_w5a4_09_09_face_set(wp, face, 0xE);
            break;
        case 0x190:
            st0b_w5a4_09_09_face_set(wp, face, 0xA);
            break;
    }
}

void st0b_w5a4_09_09_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st0b_w5a4_09_09_face_eyes_tbl[index];
    face->mouth_10 = st0b_w5a4_09_09_face_mouth_tbl[index];
}

void st0b_w5a4_09_09_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(face->shape_0, 0x33, 0x37, 5));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(face->shape_6, 0x33, 0x37, 5));
    }
    face->prev_8 = face->shape_6;
}

void st0b_w5a4_0b_05_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    st0b_w5a4_0b_05_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    st0b_w5a4_0b_05_face_update(wp, face);
}

void st0b_w5a4_0b_05_pose_0(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    face = &wp->u_4E0.face16;
    switch (Scene_work.u_8.b.cut_no)
    {
        case 0:
            EM_Char_Set(wp, 8, 0);
            st0b_w5a4_0b_05_face_set(wp, face, 1);
            wp->routine_1 = 1;
            break;
        case 3:
            EM_Char_Set(wp, 0xC, 0);
            st0b_w5a4_0b_05_face_set(wp, face, 6);
            wp->position.x = 0xFF;
            wp->position.y = 0;
            wp->position.z = 0x190;
            EM_Char_Move(wp);
            wp->routine_1 = 5;
            break;
        case 5:
            EM_Char_Set(wp, 0xD, 0);
            st0b_w5a4_0b_05_face_set(wp, face, 8);
            wp->position.x = 0xFF;
            wp->position.y = 0;
            wp->position.z = 0x190;
            EM_Char_Move(wp);
            wp->routine_1 = 6;
            break;
    }
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0b_05_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        st0b_w5a4_0b_05_face_set(wp, face, 1);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x1E)
    {
        st0b_w5a4_0b_05_face_set(wp, face, 0);
    }
}

void st0b_w5a4_0b_05_pose_2(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 9, 0);
        st0b_w5a4_0b_05_face_set(wp, face, 1);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0xA)
    {
        st0b_w5a4_0b_05_face_set(wp, face, 2);
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x23)
    {
        st0b_w5a4_0b_05_face_set(wp, face, 1);
    }
}

void st0b_w5a4_0b_05_pose_3(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xA, 0);
        st0b_w5a4_0b_05_face_set(wp, face, 3);
        wp->routine_2++;
    }
}

void st0b_w5a4_0b_05_pose_4(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xB, 0);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 7)
    {
        st0b_w5a4_0b_05_face_set(wp, face, 4);
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x4B)
    {
        st0b_w5a4_0b_05_face_set(wp, face, 5);
    }
}

void st0b_w5a4_0b_05_pose_5(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xC, 0);
        st0b_w5a4_0b_05_face_set(wp, face, 6);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 5:
        case 0x8C:
            st0b_w5a4_0b_05_face_set(wp, face, 7);
            break;
        case 0x80:
            st0b_w5a4_0b_05_face_set(wp, face, 6);
            break;
    }
}

void st0b_w5a4_0b_05_pose_6(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xD, 0);
        st0b_w5a4_0b_05_face_set(wp, face, 8);
        wp->routine_2++;
    }
    if (Scene_work.u_8.b.sub_no == 0)
    {
        switch (Scene_work.frame_10)
        {
            case 0x14:
            case 0x46:
                st0b_w5a4_0b_05_face_set(wp, face, 0xB);
                break;
            case 0x32:
                st0b_w5a4_0b_05_face_set(wp, face, 8);
                wp->u_C.b.byte_D = 0;
                break;
            case 0x50:
                st0b_w5a4_0b_05_face_set(wp, face, 9);
                break;
            case 0x10E:
                st0b_w5a4_0b_05_face_set(wp, face, 9);
                wp->u_C.b.byte_D = 0;
                break;
            case 0x39:
            case 0x11D:
                wp->u_C.b.byte_D++;
                break;
            case 0xF0:
            case 0x172:
                st0b_w5a4_0b_05_face_set(wp, face, 0xC);
                break;
            case 0x190:
                st0b_w5a4_0b_05_face_set(wp, face, 0xA);
                wp->u_C.b.byte_D = 0;
                break;
        }
    }
}

void st0b_obj_nop_3bc0(void)
{
}

void st0b_w5a4_0b_05_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st0b_w5a4_0b_05_face_eyes_tbl[index];
    face->mouth_10 = st0b_w5a4_0b_05_face_mouth_tbl[index];
}

void st0b_w5a4_0b_05_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_0, 0x2A, 0x40, 6));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_6, 0x2A, 0x40, 6));
    }
    face->prev_8 = face->shape_6;
}

void st0b_w5a4_0b_06_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    st0b_w5a4_0b_06_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    if (STAGE_SCENE_BYTE(7) == 0)
    {
        st0b_w5a4_0b_06_face_update(wp, face);
    }
}

void st0b_w5a4_0b_06_pose_0(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 1, 0);
    st0b_w5a4_0b_06_face_set(wp, &wp->u_4E0.face, 0);
    wp->routine_1 = 1;
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0b_06_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 0);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0x50:
        case 0xAA:
            st0b_w5a4_0b_06_face_set(wp, face, 1);
            break;
        case 0x96:
        case 0x104:
            st0b_w5a4_0b_06_face_set(wp, face, 2);
            break;
    }
}

void st0b_w5a4_0b_06_pose_2(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 3);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x28)
    {
        st0b_w5a4_0b_06_face_set(wp, face, 2);
    }
}

void st0b_w5a4_0b_06_pose_3(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 3, 0);
    wp->routine_1 = 4;
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0b_06_pose_4(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 4);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0x14:
            st0b_w5a4_0b_06_face_set(wp, face, 5);
            break;
        case 0xC3:
            st0b_w5a4_0b_06_face_set(wp, face, 4);
            break;
    }
}

void st0b_w5a4_0b_06_pose_5(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 7);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0x19:
        case 0xAA:
            st0b_w5a4_0b_06_face_set(wp, face, 6);
            break;
        case 0x28:
            st0b_w5a4_0b_06_face_set(wp, face, 7);
            break;
    }
}

void st0b_w5a4_0b_06_pose_6(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 8);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0xA:
            st0b_w5a4_0b_06_face_set(wp, face, 9);
            break;
        case 0x4B:
            st0b_w5a4_0b_06_face_set(wp, face, 10);
            break;
    }
}

void st0b_w5a4_0b_06_pose_7(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 9);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0xDC)
    {
        st0b_w5a4_0b_06_face_set(wp, face, 0xA);
    }
}

void st0b_w5a4_0b_06_pose_8(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 9);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x127)
    {
        st0b_w5a4_0b_06_face_set(wp, face, 0xB);
    }
}

void st0b_w5a4_0b_06_pose_9(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x42100200;
        wp->flags_0 |= 2;
        Model_work_init2(wp, 0);
        EM_Char_Set(wp, 0, 0);
        st0b_w5a4_0b_06_face_set(wp, face, 0);
        wp->u_C.b.byte_D++;
        wp->routine_2++;
    }
}

void st0b_w5a4_0b_06_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st0b_w5a4_0b_06_face_eyes_tbl[index];
    face->mouth_10 = st0b_w5a4_0b_06_face_mouth_tbl[index];
}

void st0b_w5a4_0b_06_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_0, 0x2A, 0x40, 6));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_6, 0x2A, 0x40, 6));
    }
    face->prev_8 = face->shape_6;
}

void st0b_w5a4_0c_01_move(ST0B_OBJ *wp)
{
    st0b_w5a4_0c_01_tbl[wp->routine_0](wp);
    wp->value_464 = 0;
    wp->value_418 = 0;
    wp->value_398 = 0;
    wp->value_3AC = 0;
    wp->value_3F0 = 0;
    wp->value_404 = 0;
}

void st0b_w5a4_0c_01_init(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STAGE_OBJ *child;
    sint32 i;
    sint16 life;

    ctl = (ST0B_CTL *)&wp->flags_380;
    wp->flags_0 |= 2;
    wp->flags_6 |= 0x20;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2800280;
    wp->scale.words[1] = 0x280;
    wp->scale.v.pad    = 0;
    for (i = 0; i < 9; i++)
    {
        wp->pal[i].color = 0x4210;
    }
    wp->rotation.x           = 0;
    wp->rotation.z           = 0;
    wp->value_64             = 0;
    wp->vel_xy_44.value      = 0;
    wp->vel_z_48.value       = 0;
    wp->u_C.b.byte_D         = 0;
    ctl->flags_0             = 0x467C;
    ctl->msg_D8              = 0;
    *(uint32 *)&ctl->index_4 = 0;
    *(uint32 *)&ctl->value_8 = 0;
    Search_Player_Init(ctl->track_38, 0, -0x60);
    ctl->timer_C               = 0;
    ctl->slot_60               = Obj_id_work(wp->u_C.b.byte_C);
    ctl->index_E               = 0;
    *(uint32 *)&ctl->act_A4[0] = 0;
    *(uint32 *)&ctl->act_A4[1] = 0;
    ctl->toggle_F              = 0;
    *(uint32 *)&ctl->act_A4[2] = 0;
    ctl->time_64               = 0;
    ctl->wave_CC               = 0;
    ctl->value_E4              = 0;
    ctl->value_E8              = 0;
    ctl->hit_90.hit_8          = 0;
    ctl->hit_90.value_C        = 0;
    ctl->hit_90.size_10 = ctl->hit_90.size_12 = wp->life_max_B0;
    ctl->count_DC      = 0;
    ctl->volley_ptr_E0 = st0b_w5a4_0c_01_volley_phase_tbl;
    for (i = 0; i < 2; i++)
    {
        ctl->hit_10[i].hit_8   = 0;
        ctl->hit_10[i].value_C = 0;
        ctl->hit_68[i].hit_8   = 0;
        ctl->hit_68[i].value_C = 0;
        ctl->hit_10[i].size_10 = ctl->hit_10[i].size_12 = Work_5A4_param_tbl[wp->kind_2]->size_A
                                                          << 5;
        ctl->hit_68[i].size_10 = ctl->hit_68[i].size_12 = Work_5A4_param_tbl[wp->kind_2]->size_B
                                                          << 5;
    }
    life             = Work_5A4_param_tbl[wp->kind_2]->life_8 << 5;
    wp->box_78       = (sint32)st0b_w5a4_0c_01_box;
    wp->value_10     = 0;
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = life;
    switch (wp->variant_3)
    {
        case 0:
            wp->routine_0             = 3;
            wp->routine_1             = 1;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            wp->u_E.b.byte_E = 0;
            ctl->base_DA     = -1;
            break;
        case 1:
            wp->routine_0             = 1;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, wp->anim_AC, wp->reservedA4[0]);
            ctl->base_DA = -1;
            ctl->flags_0 |= 0x2000;
            break;
    }
    child = Open_EM_WORK();
    if (child != NULL)
    {
        ctl->child_D0         = child;
        child->flags_0        = 1;
        child->kind_2         = 0x31;
        child->value_4        = 0;
        child->variant_3      = 0;
        child->position       = wp->position;
        child->position_fixed = wp->position_fixed;
        child->rotation       = wp->rotation;
        child->u_C.b.byte_C   = wp->work_id_1;
    }
    else
    {
        Close_WORK_5A4(wp);
    }
    st0b_w5a4_0c_01_main(wp);
}

// Register only: retail loads routine_1 into v1 for the 0/2 toggle (li v0,2 in the delay slot);
// here v0 (score 2).
void st0b_w5a4_0c_01_main(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;
    sint32 i;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    ctl                     = (ST0B_CTL *)&wp->flags_380;
    pl                      = &STAGE_PL;
    if (wp->flags_380 & 0x4000)
    {
        for (i = 0; i < 9; i++)
        {
            wp->pal[i].color = 0x4210;
        }
    }
    else
    {
        wp->scale.v.pad = 0x4210;
    }
    ctl->child_D0->scale.v.pad = 0x4210;
    ctl->rand_2                = rand();
    Gauge_life_keep();
    if (ctl->flags_0 & 0x40)
    {
        st0b_w5a4_0c_01_damage(wp);
    }
    if ((ctl->flags_0 & 0x1000) && Angle_range_check2(&wp->position, wp->rotation.y, 0x20,
                                                      &pl->position, pl->rotation.y, 0x800) != 0)
    {
        ctl->flags_0 = (ctl->flags_0 & ~0x1000) | 2;
    }
    wp->rotation.y         = (wp->rotation.y - 2) & 0xFFF;
    wp->position.y         = (Sin_tbl[ctl->wave_CC++] >> 8) - 1;
    wp->position_fixed.v.y = wp->position.y << 16;
    ctl->wave_CC &= 0x3F;
    st0b_w5a4_0c_01_action_tbl[wp->routine_1](wp);
    for (i = 0; i < 2; i++)
    {
        ctl->index_E = i;
        if (ctl->flags_0 & (0x10 << i))
        {
            st0b_w5a4_0c_01_gun_tbl[ctl->act_A4[i].index_0](wp);
        }
    }
    if (ctl->flags_0 & 2)
    {
        st0b_w5a4_0c_01_shoot_tbl[ctl->act_A4[3].index_0](wp);
    }
    if (ctl->flags_0 & 0x400)
    {
        st0b_w5a4_0c_01_volley_tbl[ctl->act_A4[2].index_0](wp);
    }
    if (ctl->flags_0 & 1)
    {
        // Toggle between states 0 and 2; case 2 has its own body in retail's compare chain.
        switch (wp->routine_1)
        {
            case 0:
                wp->routine_1 = 2;
                break;
            case 2:
                wp->routine_1 = 0;
                break;
            default:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_C != 0)
    {
        ctl->timer_C--;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (ctl->flags_0 & 0x200)
    {
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set2(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move2(wp);
        }
        ST0B_SP_160->value_A = ctl->act_A4[0].angle_4;
        ST0B_SP_160->value_2 = ctl->act_A4[1].angle_4;
        EM_World_Pos_Calc(wp);
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
    Solid_set(wp, 1, 0, 0);
    if (wp->flags_0 & 1)
    {
        if (ctl->flags_0 & 2)
        {
            ctl->child_D0->flags_0 |= 2;
            ctl->child_D0->position       = wp->position;
            ctl->child_D0->position_fixed = wp->position_fixed;
            ctl->child_D0->rotation.y     = wp->rotation.y;
            Obj_pos_move(&ctl->child_D0->position, &ctl->child_D0->position_fixed.v, wp->rotation.y,
                         st0b_w5a4_0c_01_child_ofs.x * 16, st0b_w5a4_0c_01_child_ofs.y * 16,
                         st0b_w5a4_0c_01_child_ofs.z * 16);
            ctl->hit_90.pos_0   = ctl->child_D0->position;
            ctl->hit_90.pos_0.y = ctl->child_D0->position.y - 0x40;
            Set_Atari(&ctl->hit_90, 0x60, 0, 0x8000, wp->work_id_1, &ctl->hit_90.hit_8, 0x04080000,
                      0,
                      0x80);
        }
        else
        {
            ctl->child_D0->flags_0 &= ~2;
            ctl->child_D0->position       = wp->position;
            ctl->child_D0->position_fixed = wp->position_fixed;
        }
        if (ctl->flags_0 & 4)
        {
            ctl->hit_10[0].pos_0 = ST0B_OBJ_JOINT(wp)[4];
            Set_Atari(&ctl->hit_10[0], 0xA0, 0, 0x8000, wp->work_id_1, &ctl->hit_10[0].hit_8,
                      0x04080000, 0, 0);
        }
        if (ctl->flags_0 & 8)
        {
            ctl->hit_10[1].pos_0 = ST0B_OBJ_JOINT(wp)[6];
            Set_Atari(&ctl->hit_10[1], 0xA0, 0, 0x8000, wp->work_id_1, &ctl->hit_10[1].hit_8,
                      0x04080000, 0, 0);
        }
        if (ctl->flags_0 & 0x10)
        {
            ctl->hit_68[0].pos_0 = ST0B_OBJ_JOINT(wp)[8];
            ctl->hit_68[0].pos_0.y -= 0x40;
            Set_Atari(&ctl->hit_68[0], 0x60, 0, 0x8000, wp->work_id_1, &ctl->hit_68[0].hit_8,
                      0x04080000, 0, 0);
        }
        if (ctl->flags_0 & 0x20)
        {
            ctl->hit_68[1].pos_0 = ST0B_OBJ_JOINT(wp)[7];
            ctl->hit_68[1].pos_0.y -= 0x40;
            Set_Atari(&ctl->hit_68[1], 0x60, 0, 0x8000, wp->work_id_1, &ctl->hit_68[1].hit_8,
                      0x04080000, 0, 0);
        }
    }
    if (wp->u_E.b.byte_E != 0 && (sint32)Moji_flag >= 0)
    {
        if (!(ctl->msg_D8 & 8) && wp->u_C.b.byte_D >= 4)
        {
            ctl->msg_D8 |= 0xF;
            MojiTaskExec2(4, 0x10);
            ctl->flags_0 &= ~0x2000;
        }
        if (!(ctl->msg_D8 & 4) && wp->u_C.b.byte_D == 3)
        {
            ctl->msg_D8 |= 7;
            MojiTaskExec2(4, 0xE);
        }
        if (!(ctl->msg_D8 & 2) && wp->u_C.b.byte_D == 1)
        {
            ctl->msg_D8 |= 3;
            MojiTaskExec2(4, 0xA);
        }
        if (!(ctl->msg_D8 & 1) && wp->u_C.b.byte_D == 0)
        {
            ctl->msg_D8 |= 1;
            MojiTaskExec2(4, 0xD);
        }
    }
    st0b_w5a4_0c_01_wake_open(wp);
}

void st0b_w5a4_0c_01_variant_0_main(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    sint32 i;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    ctl                     = (ST0B_CTL *)&wp->flags_380;
    if (wp->flags_380 & 0x4000)
    {
        for (i = 0; i < 9; i++)
        {
            wp->pal[i].color = 0x4210;
        }
    }
    else
    {
        wp->scale.v.pad = 0x4210;
    }
    ctl->child_D0->scale.v.pad = 0x4210;
    ctl->rand_2                = rand();
    Gauge_life_keep();
    wp->position.y         = ctl->base_DA + (Sin_tbl[ctl->wave_CC++] >> 8);
    wp->position_fixed.v.y = wp->position.y << 16;
    ctl->wave_CC &= 0x3F;
    st0b_w5a4_0c_01_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 0x400)
    {
        st0b_w5a4_0c_01_volley_tbl[ctl->act_A4[2].index_0](wp);
    }
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 1:
                wp->routine_1             = 3;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            case 3:
                wp->routine_0             = 0;
                wp->variant_3             = 1;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            default:
                *(uint16 *)&wp->routine_2 = 0;
                break;
        }
        ctl->flags_0 &= ~1;
    }
    if (ctl->timer_C != 0)
    {
        ctl->timer_C--;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
    if (ctl->flags_0 & 0x200)
    {
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set2(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move2(wp);
        }
    }
    else
    {
        Model_key_unpack(wp);
    }
    EM_World_Pos_Calc(wp);
    Solid_set(wp, 1, 0, 0);
    st0b_w5a4_0c_01_wake_open(wp);
}

void st0b_w5a4_0c_01_close(ST0B_OBJ *wp)
{
    Close_WORK_5A4(wp);
    Close_EM_WORK(wp->child_450);
}

void st0b_w5a4_0c_01_action_4(STAGE_OBJ *wp)
{
    uint8 temp_v0;

    temp_v0 = wp->routine_2;
    if (temp_v0 == 0)
    {
        wp->routine_2 = temp_v0 + 1;
        wp->anim_AC   = 0;
    }
}

void st0b_w5a4_0c_01_action_0(ST0B_OBJ *wp)
{
    STAGE_PL_VIEW *pl;
    uint16 *flags;

    flags = &wp->flags_380;
    pl    = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 3;
            *flags      = (*flags | 0x200) & ~0x400;
            // fall through
        case 1:
            if (*flags & 0xC)
            {
                if (Angle_range_check2(&wp->position, wp->rotation.y, 0x100, &pl->position,
                                       pl->rotation.y, 0x800) != 0)
                {
                    *flags |= 1;
                }
            }
            else if (!(*flags & 0x3C))
            {
                *flags |= 0x400;
            }
            break;
    }
    if ((*flags & 4) && wp->step_flag_A6 == 1)
    {
        Sound_call2(0x143, &wp->position);
    }
    if ((*flags & 8) && wp->step_flag_A6 == 2)
    {
        Sound_call2(0x146, &wp->position);
    }
}

#ifdef __wasm32__
void st0b_w5a4_0c_01_splash_near_player(ST0B_OBJ *wp);
#endif

void st0b_w5a4_0c_01_action_2(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STCOM_EFFECT *ep;
    STCOM_PL_WORK *pl;
    sint32 joint;

    pl  = &Player_work;
    ctl = (ST0B_CTL *)&wp->flags_380;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            ctl->flags_0 |= 0x600;
            // fall through
        case 1:
            if ((ctl->flags_0 & 0xC) == 0xC)
            {
                wp->anim_AC = ctl->toggle_F + 1;
                ctl->toggle_F ^= 1;
            }
            else if (ctl->flags_0 & 4)
            {
                wp->anim_AC = 1;
            }
            else
            {
                wp->anim_AC = 2;
            }
            wp->routine_2++;
            break;
        case 2:
            joint = (wp->step_flag_A6 & 0xF0) >> 4;
            if (wp->step_flag_A6 & 0xF0)
            {
                ep = Open_EFFECT_WORK();
                if (ep != NULL)
                {
                    ep->flags_0   = 9;
                    ep->kind_2    = 0xF;
                    ep->variant_3 = 3;
                    ep->value_C   = 0;
                    ep->sprite.pos_8[0] =
                        ((STCOM_SVECTOR *)((uint8 *)wp + (joint << 3) + 0x180))->x;
                    ep->sprite.pos_8[1] =
                        ((STCOM_SVECTOR *)((uint8 *)wp + (joint << 3) + 0x180))->y;
                    ep->sprite.pos_8[2] =
                        ((STCOM_SVECTOR *)((uint8 *)wp + (joint << 3) + 0x180))->z;
                }
                st0b_w5a4_0c_01_splash_near_player(wp);
                wp->routine_2++;
                Set_Atari(&pl->position, 0x60, 0, 0x8000, wp->work_id_1, &wp->value_464,
                          Work_5A4_param_tbl[wp->kind_2]->hit_E | 0x04000000, 0, 0x80);
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                if (Angle_range_check2(&wp->position, wp->rotation.y, 0x100, &pl->position,
                                       Player_work.rotation.y, 0x800) == 0)
                {
                    ctl->flags_0 |= 1;
                }
                else
                {
                    wp->routine_2 = 1;
                    wp->anim_AC   = 0;
                }
            }
            break;
    }
    if ((wp->step_flag_A6 & 0xF) == 1)
    {
        Sound_call2(0x152, &wp->position);
    }
    if ((wp->step_flag_A6 & 0xF) == 2)
    {
        Sound_call2(0x153, &wp->position);
    }
}

void st0b_w5a4_0c_01_action_1(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STAGE_PL_VIEW *pl;

    ctl = (ST0B_CTL *)&wp->flags_380;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC           = 3;
            wp->vel_xy_44.half[0] = 0x80;
            wp->acc_xy_4C.half[0] = 0x20;
            wp->value_3E4         = 0;
            wp->flags_380 |= 0x200;
            // fall through
        case 1:
            if (Calc_distance_xz_sq(&wp->position, &pl->position) <= 0x7FFFFF)
            {
                if (wp->vel_xy_44.half[0] != 0)
                {
                    wp->vel_xy_44.half[0] -= 0x20;
                }
            }
            else if (wp->vel_xy_44.half[0] < 0x100)
            {
                wp->vel_xy_44.half[0] += 0x10;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x40)) & 0xFFF;
            Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
            if (ctl->time_64 >= 0x5AB)
            {
                ctl->flags_0 = (ctl->flags_0 | 1) & ~0x400;
            }
            break;
    }
    ctl->time_64++;
}

#ifdef __wasm32__
void st0b_w5a4_0c_01_splash_open(ST0B_OBJ *wp);
#endif

void st0b_w5a4_0c_01_action_3(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STAGE_PL_VIEW *pl;
    STCOM_SVECTOR *pt;
    uint32 dx;
    uint32 dz;

    ctl = (ST0B_CTL *)&wp->flags_380;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC           = 3;
            wp->vel_xy_44.half[0] = 0x180;
            wp->acc_xy_4C.half[0] = 0x40;
            ctl->index_4          = 0;
            ctl->count_6          = 0;
            ctl->base_DA          = 0x45F;
            ctl->flags_0       |= 0x200;
            ctl->volley_ptr_E0 += 2;
            ctl->flags_0       &= ~0x400;
            wp->position.x         = st0b_w5a4_0c_01_start_pos[0];
            wp->position.y         = st0b_w5a4_0c_01_start_pos[1];
            wp->position.z         = st0b_w5a4_0c_01_start_pos[2];
            wp->position_fixed.v.x = st0b_w5a4_0c_01_start_pos[0] << 16;
            wp->position_fixed.v.y = st0b_w5a4_0c_01_start_pos[1] << 16;
            wp->position_fixed.v.z = st0b_w5a4_0c_01_start_pos[2] << 16;
            wp->rotation.y         = st0b_w5a4_0c_01_start_pos[3];
            wp->part_F8[0].hide_3  = -1;
            wp->part_F8[1].hide_3  = -1;
            wp->part_F8[3].hide_3  = -1;
            wp->part_F8[4].hide_3  = -1;
            wp->part_F8[5].hide_3  = -1;
            wp->part_F8[6].hide_3  = -1;
            wp->part_F8[7].hide_3  = -1;
            wp->part_F8[8].hide_3  = -1;
            // fall through
        case 1:
            ctl->path_D4 = &st0b_w5a4_0c_01_path_tbl[Game_work.area_no - 2][ctl->index_4];
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, ctl->path_D4, wp->rotation.y, 0x40)) & 0xFFF;
            if (Calc_distance_xz_sq(&wp->position, &pl->position) <= 0x7FFFFF)
            {
                if (wp->vel_xy_44.half[0] != 0)
                {
                    wp->vel_xy_44.half[0] -= 0x40;
                }
            }
            else if (wp->vel_xy_44.half[0] < 0x300)
            {
                wp->vel_xy_44.half[0] += 0x20;
            }
            Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
            pt = ctl->path_D4;
            dx = wp->position.x - (pt->x - 0x200);
            dz = wp->position.z - (pt->z - 0x200);
            if (dx < 0x400 && dz < 0x400)
            {
                ctl->index_4++;
                if (ctl->path_D4[1].pad < 0)
                {
                    ctl->path_D4 += 1;
                    wp->routine_3 = 0;
                    wp->routine_2++;
                    ctl->index_4 = st0b_w5a4_0c_01_sink_time_tbl[0][0];
                }
            }
            else if (ctl->index_4 == 2)
            {
                if (ctl->count_6 == 0)
                {
                    st0b_w5a4_0c_01_splash_near_player(wp);
                }
                ctl->count_6 = (ctl->count_6 + 1) & 0x3F;
                ctl->flags_0 |= 0x400;
            }
            break;
        case 2:
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, wp->target_454, wp->rotation.y, 0x40)) &
                0xFFF;
            if (Calc_distance_xz_sq(&wp->position, wp->target_454) <= 0x1FFFF)
            {
                if (wp->vel_xy_44.half[0] != 0)
                {
                    wp->vel_xy_44.half[0] -= 0x40;
                }
            }
            else if (wp->vel_xy_44.half[0] < 0x300)
            {
                wp->vel_xy_44.half[0] += 0x20;
            }
            if (wp->vel_xy_44.half[0] != 0)
            {
                Obj_pos_set(wp, wp->vel_xy_44.half[0], 0, 0);
            }
            if (wp->routine_3 != 4)
            {
                ctl->base_DA -= 0x20;
                if ((*(uint16 *)0x1F800002 & 0xF) < 8)
                {
                    st0b_w5a4_0c_01_splash_open(wp);
                }
                if (wp->routine_3 != 4 && --ctl->index_4 == 0)
                {
                    // dx doubles as the index (retail reuses its register)
                    for (dx = 0; st0b_w5a4_0c_01_sink_parts_tbl[wp->routine_3][dx] != 0xFF; dx++)
                    {
                        wp->part_F8[st0b_w5a4_0c_01_sink_parts_tbl[wp->routine_3][dx]].hide_3 = 0;
                    }
                    if (++wp->routine_3 < 4)
                    {
                        ctl->index_4 = st0b_w5a4_0c_01_sink_time_tbl[wp->routine_3][0];
                    }
                }
            }
            if (wp->vel_xy_44.half[0] == 0 && wp->routine_3 == 4)
            {
                wp->routine_2++;
                ctl->flags_0       |= 1;
                ctl->volley_ptr_E0 += 2;
            }
            break;
    }
    ctl->time_64++;
}

void st0b_w5a4_0c_01_gun_init(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    ST0B_ACT *act;

    ctl = ST0B_OBJ_CTL(wp);
    act = &ctl->act_A4[ctl->index_E];
    act->index_0++;
    act->angle_4 = 0;
    act->step_6  = 0;
}

void st0b_w5a4_0c_01_gun_fire(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    ST0B_ACT *act;
    STAGE_PL_VIEW *pl;
    ST0B_SHELL *shell;
    sint16 turn;

    ctl = (ST0B_CTL *)&wp->flags_380;
    act = &ctl->act_A4[ctl->index_E];
    pl  = &STAGE_PL;
    switch (act->state_1)
    {
        case 0:
            act->state_1++;
            act->step_6  = (sint8)st0b_w5a4_0c_01_gun_step_tbl[ctl->rand_2 & 7];
            act->timer_2 = 0;
            act->count_3 = (rand() & 0x1F) + 0x10;
            // fall through
        case 1:
            if (act->timer_2 != 0)
            {
                act->timer_2--;
            }
            if (act->count_3 == 0)
            {
                if (((act->angle_4 + act->step_6 + 0x190) & 0xFFF) < 0x320)
                {
                    act->angle_4 = (act->angle_4 + act->step_6) & 0xFFF;
                    turn         = Muku(&ST0B_OBJ_JOINT(wp)[8 - ctl->index_E], &pl->position,
                                        (wp->rotation.y + act->angle_4 + 0x800) & 0xFFF, 0x800);
                    if (act->timer_2 == 0 && (uint16)(turn + 0x9F) < 0x7F)
                    {
                        shell = (ST0B_SHELL *)Open_SHL_WORK();
                        if (shell != NULL)
                        {
                            act->timer_2            = 0x14;
                            shell->flags_0          = 3;
                            shell->kind_2           = 6;
                            shell->variant_3        = 0x80;
                            shell->position         = ST0B_OBJ_JOINT(wp)[8 - ctl->index_E];
                            shell->position_fixed.x = shell->position.x << 16;
                            shell->position_fixed.y = shell->position.y << 16;
                            shell->position_fixed.z = shell->position.z << 16;
                            shell->angle_64 = (wp->rotation.y + act->angle_4 + 0x800) & 0xFFF;
                            Obj_pos_move(&shell->position, &shell->position_fixed, shell->angle_64,
                                         st0b_w5a4_0c_01_gun_ofs.x * 16,
                                         st0b_w5a4_0c_01_gun_ofs.y * 16,
                                         st0b_w5a4_0c_01_gun_ofs.z * 16);
                            shell->dist_9C =
                                Calc_distance_xz(&pl->position.x, &wp->position.x) / 24;
                            shell->height_A0 = (pl->position.y - wp->position.y >= 0
                                                    ? pl->position.y - wp->position.y
                                                    : wp->position.y - pl->position.y) /
                                               20;
                            Sound_call2(0x145, &shell->position);
                        }
                    }
                }
                else
                {
                    act->state_1 = 0;
                }
            }
            else
            {
                act->count_3--;
            }
            break;
    }
}

void st0b_w5a4_0c_01_volley_init(ST0B_OBJ *wp)
{
    wp->value_438 = 0;
    wp->value_43A = 0;
    wp->value_434++;
}

void st0b_w5a4_0c_01_volley_run(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    ST0B_STEP *st;
    uint8 count;

    ctl = (ST0B_CTL *)&wp->flags_380;
    st  = (ST0B_STEP *)&wp->value_434;
    switch (wp->volley_step_435)
    {
        case 0:
            wp->volley_step_435++;
            wp->value_436 = 0;
            // fall through
        case 1:
            if (ctl->timer_C == 0)
            {
                st->step_1++;
                st->count_3  = ctl->volley_ptr_E0[0] + 1;
                st->timer_4  = ctl->volley_ptr_E0[1];
                st->reload_6 = ctl->volley_ptr_E0[1];
            }
            break;
        case 2:
            if ((sint16)--wp->value_438 < 0)
            {
                count = --wp->value_437;
                if (count == 0)
                {
                    wp->volley_step_435 = 1;
                    wp->value_38C       = 0x78;
                }
                else
                {
                    st0b_w5a4_0c_01_volley_shot_open(wp, count & 1);
                }
                st->timer_4 = st->reload_6;
            }
            break;
    }
}

void st0b_w5a4_0c_01_shoot_init(ST0B_OBJ *wp)
{
    wp->scale.v.pad = 0x4210;
    wp->value_440   = 0;
    wp->reload_442  = 0;
    wp->value_43C++;
    wp->u_C.b.byte_D++;
    wp->flags_380 &= ~0x4000;
    wp->child_450->flags_0 |= 2;
    wp->value_45E = 0;
}

void st0b_w5a4_0c_01_shoot_run(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    ST0B_SHOOT *st;
    ST0B_10C *shot;
    STCOM_PL_WORK *pl;

    ctl = (ST0B_CTL *)&wp->flags_380;
    pl  = &Player_work;
    st  = (ST0B_SHOOT *)&wp->value_43C;
    switch (wp->shoot_step_43D)
    {
        case 0:
            wp->shoot_step_43D++;
            wp->value_43E = 0;
            // fall through
        case 1:
            if (Angle_range_check2(&ctl->child_D0->position, (wp->rotation.y + 0x800) & 0xFFF,
                                   0x400, &pl->position, pl->rotation.y, 0x800) != 0)
            {
                ctl->slot_60 = (ST0B_10C *)Open_SHL_WORK();
                if (ctl->slot_60 != NULL)
                {
                    shot                 = ctl->slot_60;
                    shot->flags_0        = 1;
                    shot->kind_2         = 2;
                    shot->value_4        = 0;
                    shot->variant_3      = 0;
                    shot->value_D        = 1;
                    shot->position       = wp->position;
                    shot->position_fixed = wp->position_fixed;
                    Obj_pos_move(&shot->position, &shot->position_fixed.v, wp->rotation.y,
                                 st0b_w5a4_0c_01_shot_ofs << 4, st0b_w5a4_0c_01_shot_ofs_y << 4,
                                 st0b_w5a4_0c_01_shot_ofs_z << 4);
                    ctl->flags_0 |= 0x800;
                    st->step_1++;
                }
            }
            break;
        case 2:
            shot = wp->slot_3E0;
            if (wp->flags_380 & 0x800)
            {
                if (shot->value_C != 0)
                {
                    wp->shoot_step_43D++;
                    shot->value_C -= 0x80;
                    wp->reload_442 = Work_5A4_param_tbl[wp->kind_2]->reload_D;
                    wp->flags_380 &= ~0x800;
                }
                shot->position       = wp->position;
                shot->position_fixed = wp->position_fixed;
                Obj_pos_move(&shot->position, &shot->position_fixed.v, wp->rotation.y,
                             st0b_w5a4_0c_01_shot_ofs << 4, st0b_w5a4_0c_01_shot_ofs_y << 4,
                             st0b_w5a4_0c_01_shot_ofs_z << 4);
            }
            else
            {
                wp->shoot_step_43D++;
                wp->reload_442 = Work_5A4_param_tbl[wp->kind_2]->reload_D;
            }
            break;
        case 3:
            if ((sint16)--wp->reload_442 < 0)
            {
                wp->shoot_step_43D = 0;
                wp->value_43E      = 0;
                wp->value_45E      = 0;
            }
            break;
    }
}

sint32 st0b_w5a4_0c_01_damage(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    ST0B_HITBOX *hit;
    sint32 i;
    sint32 damage;
    ST0B_HITBOX *hits[5] = {&ST0B_OBJ_CTL(wp)->hit_90, &ST0B_OBJ_CTL(wp)->hit_10[0],
                            &ST0B_OBJ_CTL(wp)->hit_10[1], &ST0B_OBJ_CTL(wp)->hit_68[0],
                            &ST0B_OBJ_CTL(wp)->hit_68[1]};

    ctl = ST0B_OBJ_CTL(wp);
    for (i = 0; i < 5; i++)
    {
        hit = hits[i];
        if (hit->size_10 > 0 && (damage = hit->hit_8 & 0xFFFFFF) != 0)
        {
            if (hit->hit_8 & 0x38000000)
            {
                hit->size_10 -= damage;
                if (hit->size_10 <= 0)
                {
                    hit->size_10 = 0;
                    damage       = Work_5A4_param_tbl[wp->kind_2]->limit_9;
                    ctl->flags_0 &= ~(2 << i);
                    st0b_w5a4_0c_01_break_tbl[i](wp);
                    ctl->count_DE = Work_5A4_param_tbl[wp->kind_2]->count_C;
                }
                if (ctl->flags_0 & 0x800)
                {
                    if (++ctl->count_DE >= Work_5A4_param_tbl[wp->kind_2]->count_C)
                    {
                        ctl->count_DE = 0;
                        Close_SHL_WORK(ctl->slot_60);
                        ctl->flags_0 &= ~0x800;
                    }
                }
                if (ctl->flags_0 & 0x80)
                {
                    ctl->timer_A += damage;
                    if ((hit->hit_8 & 0x20000000) ||
                        ctl->timer_A >= Work_5A4_param_tbl[wp->kind_2]->limit_9)
                    {
                        Sound_call2(0xA2, &wp->position);
                        ctl->timer_A = 0;
                    }
                    else
                    {
                        Sound_call2(0xA0, &wp->position);
                    }
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
                if (i != 0)
                {
                    if (!(ctl->flags_0 & 0x3C))
                    {
                        ctl->flags_0 |= 0x1000;
                    }
                    wp->pal[st0b_w5a4_0c_01_damage_pal_tbl[i]].color = 0x7FFF;
                    if (i < 3)
                    {
                        wp->pal[st0b_w5a4_0c_01_damage_pal_tbl[i] - 1].color = 0x7FFF;
                    }
                }
                else
                {
                    ctl->child_D0->scale.v.pad = 0x7FFF;
                    wp->scale.v.pad            = 0x7FFF;
                    wp->life_6E                = ctl->hit_90.size_10;
                }
            }
            else
            {
                Sound_call2(0xA3, &wp->position);
            }
        }
    }
    return 1;
}

void st0b_w5a4_0c_01_break_1(ST0B_JOINTED *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x80;
        ep->variant_3       = 0x42;
        ep->value_C         = 1;
        ep->value_D         = 2;
        ep->sprite.position = wp->joint_180[4];
    }
    wp->part_100[1].hide_3 = -1;
    wp->part_100[2].hide_3 = -1;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0c_01_break_2(ST0B_JOINTED *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x80;
        ep->variant_3       = 0x42;
        ep->value_C         = 1;
        ep->value_D         = 2;
        ep->sprite.position = wp->joint_180[6];
    }
    wp->part_100[3].hide_3 = -1;
    wp->part_100[4].hide_3 = -1;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0c_01_break_3(ST0B_JOINTED *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x80;
        ep->variant_3       = 0x42;
        ep->value_C         = 1;
        ep->value_D         = 2;
        ep->sprite.position = wp->joint_180[8];
    }
    wp->part_100[6].hide_3 = -1;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0c_01_break_4(ST0B_JOINTED *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x80;
        ep->variant_3       = 0x42;
        ep->value_C         = 1;
        ep->value_D         = 2;
        ep->sprite.position = wp->joint_180[7];
    }
    wp->part_100[5].hide_3 = -1;
    wp->u_C.b.byte_D++;
}

void st0b_w5a4_0c_01_break_0(ST0B_OBJ *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x80;
        ep->variant_3       = 0x42;
        ep->value_C         = 1;
        ep->value_D         = 2;
        ep->sprite.position = wp->child_450->position;
    }
    wp->child_450->flags_0 &= ~2;
}

sint32 st0b_w5a4_0c_01_volley_shot_open(ST0B_OBJ *wp, sint32 side)
{
    ST0B_10C *fx;
    ST0B_CTL *ctl;

    fx  = (ST0B_10C *)Open_SHL_WORK();
    ctl = (ST0B_CTL *)&wp->flags_380;
    if (fx != NULL)
    {
        fx->flags_0            = 1;
        fx->variant_3          = 4;
        fx->kind_2             = 0;
        fx->target_B8          = &STAGE_PL.parts_posl_0_x;
        fx->position           = ST0B_OBJ_JOINT(wp)[2];
        fx->position_fixed.v.x = fx->position.x << 16;
        fx->position_fixed.v.y = fx->position.y << 16;
        fx->position_fixed.v.z = fx->position.z << 16;
        if (side != 0)
        {
            Obj_pos_move(&fx->position, &fx->position_fixed.v, wp->rotation.y,
                         st0b_w5a4_0c_01_volley_ofs << 4, st0b_w5a4_0c_01_volley_ofs_y << 4,
                         st0b_w5a4_0c_01_volley_ofs_z << 4);
        }
        else
        {
            Obj_pos_move(&fx->position, &fx->position_fixed.v, wp->rotation.y,
                         st0b_w5a4_0c_01_volley_ofs << 4, st0b_w5a4_0c_01_volley_ofs_y << 4,
                         -st0b_w5a4_0c_01_volley_ofs_z << 4);
        }
        ctl->rot_48.words[0] = 0;
        ctl->rot_48.words[1] = 0;
        ctl->rot_48.v.x      = 0xC00;
        ctl->rot_48.v.y      = wp->rotation.y;
        ctl->rot_48.v.z      = 0;
        RotMatrixYXZ(&ctl->rot_48.v, &fx->matrix_8C.m);
        ctl->scale_50.x   = 0x200;
        ctl->scale_50.y   = 0x200;
        ctl->scale_50.z   = 0x200;
        ctl->scale_50.pad = 0;
        ScaleMatrix(&fx->matrix_8C.m, &ctl->scale_50);
        Sound_call2(0x144, &wp->position);
        return 1;
    }
    return 0;
}

void st0b_w5a4_0c_01_splash_near_player(ST0B_OBJ *wp)
{
    STCOM_EFFECT *ep;
    sint32 dist;
    sint32 angle;
    STCOM_PL_WORK *pl;

    pl = &Player_work;

    wp->pos_3C8   = pl->position;
    wp->fixed_3D0 = Player_work.position_fixed;
    dist          = ((rand() & 3) << 7) + 0x100;
    angle         = Calc_degree2(&pl->position, &wp->position);
    Obj_pos_move(&wp->pos_3C8, &wp->fixed_3D0, (angle + ((rand() & 3) << 5)) & 0xFFF, dist << 4, 0,
                 0);
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0           = 5;
        ep->kind_2            = 0x10;
        ep->variant_3         = 0;
        ep->value_C           = 0;
        ep->sprite.position   = wp->pos_3C8;
        ep->sprite.position.y = -1;
    }
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0           = 5;
        ep->kind_2            = 0x10;
        ep->variant_3         = 1;
        ep->value_C           = 0;
        ep->sprite.position   = wp->pos_3C8;
        ep->sprite.position.y = -1;
    }
    Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
    st0b_drops_open(1, 0, 8, &wp->pos_3C8);
}

void st0b_w5a4_0c_01_wake_open(ST0B_OBJ *wp)
{
    ST0B_CTL *ctl;
    STCOM_EFFECT *ep;

    ctl = (ST0B_CTL *)&wp->flags_380;
    if (wp->value_45C == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            wp->pos_3C8   = wp->position;
            wp->fixed_3D0 = wp->position_fixed.v;
            Obj_pos_move(&wp->pos_3C8, &wp->fixed_3D0, wp->rotation.y, 0x1000, 0, 0);
            ep->flags_0   = 5;
            ep->kind_2    = 0x10;
            ep->variant_3 = 1;
            if (wp->value_45A != -1)
            {
                ep->value_C = 1;
            }
            else
            {
                ep->value_C = 2;
            }
            ep->sprite.position   = wp->position;
            ep->sprite.position.y = -1;
        }
    }
    ctl->count_DC = (ctl->count_DC + 1) & 0xF;
}

void st0b_w5a4_0c_01_splash_open(ST0B_OBJ *wp)
{
    STCOM_EFFECT *ep;

    wp->pos_3C8   = wp->position;
    wp->fixed_3D0 = wp->position_fixed.v;
    Obj_pos_move(&wp->pos_3C8, &wp->fixed_3D0, wp->rotation.y, 0x1000, 0, 0);
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0           = 5;
        ep->kind_2            = 0x10;
        ep->variant_3         = 0;
        ep->value_C           = 0;
        ep->sprite.position   = wp->pos_3C8;
        ep->sprite.position.y = -1;
    }
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0           = 5;
        ep->kind_2            = 0x10;
        ep->variant_3         = 1;
        ep->value_C           = 0;
        ep->sprite.position   = wp->pos_3C8;
        ep->sprite.position.y = -1;
    }
    st0b_drops_open(1, 0, 8, &wp->pos_3C8);
}

// Not referenced.
void st0b_w5a4_0c_01_close_unused(ST0B_OBJ *wp)
{
    st0b_w5a4_0c_01_close(wp);
}

void st0b_w5a4_0c_02_move(ST0B_PROP *wp)
{
    st0b_w5a4_0c_02_pose_tbl[wp->routine_1](wp, &wp->value_380);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
}

void st0b_w5a4_0c_02_pose_0(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    EM_Char_Set(wp, 0, 0);
    wp->u_C.b.byte_D = 0;
    wp->routine_1    = 1;
    wp->routine_2    = 0;
}

void st0b_w5a4_0c_02_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->position.x = (uint16)wp->position.x + 2;
        wp->position.y = (uint16)wp->position.y - 1;
    }
}

// The origin array occupies the local stack area; only its first entry is used.
void st0b_w5a4_0c_02_pose_2(STAGE_OBJ *wp, ST0B_GRID_OBJ **out)
{
    uint32 i;
    STCOM_SVECTOR *origin[4];
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    EM_Char_Set(wp, 0, 0);
    for (i = 3; i < 9; i++)
    {
        ((ST0B_OBJ *)wp)->part_F8[i].hide_3 = -1;
    }
    wp->routine_1 = 3;
    wp->routine_2 = 0;
    wp->u_C.b.byte_D++;
    origin[0]                  = (STCOM_SVECTOR *)st0b_w5a4_0c_02_smoke_origin;
    *out                       = st0b_smoke_open(wp, 3, origin[0]);
    *(uint8 *)&(*out)->value_C = 7;
}

void st0b_obj_nop_7298(void)
{
}
