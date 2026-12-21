#include "common.h"
#include "st14.h"

void st14_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st14_em_kind_tbl;
    STAGE_TABLE_5A4 = st14_w5a4_kind_tbl;
    STAGE_TABLE_10C = st14_shl_kind_tbl;
    STAGE_TABLE_48  = st14_w48_kind_tbl;
    STAGE_TABLE_24  = st14_eve_kind_tbl;
    STAGE_TABLE_50  = st14_w50_kind_tbl;
}

#ifdef __wasm32__
void st14_room_reset(void);
#endif

// Sets up the current room: map, spawns.
void st14_room_init(void)
{
    void *spawn;
    sint16 *cells;
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.value_51].cells;
    STAGE_PL_BYTE(0x44E)      = 1;
    spawn                     = st14_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st14_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st14_room_shade_tbl[st14_room_shade_idx[Game_work.value_51]],
                 st14_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(st14_room_automap_tbl[Game_work.value_51]);
    st14_room_reset();
}

// Locks the exits for Game_work.value_52 and resets the room script's routines.
void st14_room_reset(void)
{
    Sce_exit_lock_list(st14_exit_lock_ids, st14_exit_lock_tbl[STAGE_GAME_VALUE_52]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st14_room_script(void)
{
    st14_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
}

void st14_room0_script_6(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            STAGE_GAME.value_194 = 0;
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x7B0))
            {
                Sce_event_start(0);
            }
            break;
    }
}

void st14_room1_script_6(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st14_room2_script_6(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st14_room3_script_6(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            STAGE_GAME.value_194 = 0;
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x7B0))
            {
                Sce_event_start(0);
            }
            break;
    }
}

void st14_room4_script_6(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x50))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_slot_open(st14_room4_script_6_slot);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x27))
            {
                Sce_event_start(0x25);
                wp->routine_4++;
            }
            break;
        case 2:
            if (st14_pl_in_box(&st14_room4_script_6_box))
            {
                Sce_flag_on(0x41);
                Sce_event_start(0x28);
                Sce_exit_lock_list(st14_exit_lock_ids, st14_room4_script_6_locks_0);
                wp->routine_4++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x50))
            {
                MojiTaskExec2(4, 0x10);
                Sce_exit_lock_list(st14_exit_lock_ids, st14_room4_script_6_locks_1);
                wp->routine_4 = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

// The same test as st1a check_block: the player's cell fits in a sint8.
sint32 st14_pl_in_box(ST14_BOX *box)
{
    sint8 x;
    sint8 z;

    x = STAGE_PL.position.x >> 9;
    if ((uint16)(x - box->x) < box->w)
    {
        z = STAGE_PL.position.z >> 9;
        if ((uint16)(z - box->z) < box->h)
        {
            return 1;
        }
    }
    return 0;
}

void st14_event_25_run(STAGE_ROOM *wp)
{
    st14_event_25_tbl[wp->routine_4](wp);
}

void st14_event_25_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                Sound_fade_start(0x10);
                wp->routine_5++;
            }
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Player_work.flags_0 &= ~3;
                Obj_work_flag_change(0x56, 5);
                Obj_work_flag_change(0x28, 0x80);
                Sce_camera_start(0, 0, 0);
                wp->reserved09[1] = 2;
                // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
                *(uint32 *)&wp->timer_C = 0;
                Sce_camera_work.cmd_C0  = st14_event_25_camera_0;
                wp->tbl_A4              = st14_event_25_script_0;
                Sce_slot_open(&st14_event_25_slots[0]);
                Sce_slot_open(&st14_event_25_slots[1]);
                Sce_camera_script_exec();
                Sce_script_update();
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_5++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 3:
            Cd_xa_play_id(0x2001000C);
            Fade_start(1);
            Sce_camera_script_exec();
            Sce_script_update();
            wp->routine_5++;
            break;
        case 4:
            if (Sce_cd_reading() && Fade_busy == 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st14_event_25_camera_1;
                wp->tbl_A4             = st14_event_25_script_1;
                wp->routine_5          = 0;
                wp->reserved09[1] &= 3;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
    }
    if (Sce_skip_check())
    {
        wp->reserved09[1] |= 1;
    }
}

void st14_event_25_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 == 0xFF)
    {
        Fade_start(10);
        wp->routine_5 = 0;
        wp->routine_4++;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if (wp->reserved09[1] == 3)
        {
            wp->child_28->routine_0 = 2;
            Fade_start(8);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
        else if (Sce_skip_check())
        {
            if (wp->reserved09[1] & 2)
            {
                wp->child_28->routine_0 = 2;
            }
            Fade_start(8);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st14_event_25_step_2(STAGE_ROOM *wp)
{
    if (Fade_busy == 0)
    {
        switch (wp->routine_5)
        {
            case 0:
                Close_WORK_5A4(wp->child_24);
                wp->routine_5++;
                break;
            case 1:
                Cd_subcmd(0, 1, 0);
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                Player_control_on(&Player_work);
                Player_work.flags_0 |= 3;
                wp->routine_5++;
                break;
            case 2:
                Obj_work_flag_change(0x56, 0xA);
                Sce_flag_on(0x529);
                Sce_light_add(0xE);
                Sound_fade_start(0x20);
                wp->flags_0 = 0;
                Fade_start(2);
                break;
        }
    }
    if (wp->reserved09[1] != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st14_event_25_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 5:
            child            = wp->child_24;
            child->routine_1 = 1;
            child->routine_2 = 0;
            break;
        case 0x43:
            child            = wp->child_24;
            child->routine_1 = 2;
            child->routine_2 = 0;
            break;
        case 0x8D:
            child            = wp->child_24;
            child->routine_1 = 3;
            child->routine_2 = 0;
            break;
        case 0xCD:
            wp->reserved09[1] &= 1;
            wp->child_28->routine_0 = 2;
            break;
        case 0x9:
        case 0x19:
        case 0x29:
        case 0x39:
        case 0x48:
        case 0x55:
            child = wp->child_24;
            Sound_call2(0x90, &child->position);
            break;
    }
}

void st14_script_nop(void)
{
}

void st14_event_25_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_24;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st14_event_28_run(STAGE_ROOM *wp)
{
    st14_event_28_tbl[wp->routine_4](wp);
}

void st14_event_28_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                wp->reserved09[1] = 0x80;
                Sound_fade_start(0x10);
                wp->routine_5++;
            }
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Player_work.flags_0 &= ~3;
                Obj_work_flag_change(0x10, 0x80);
                Obj_work_flag_change(0x56, 5);
                Obj_work_flag_change(0x28, 0x80);
                Sce_camera_start(0, 0, 0);
                // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
                *(uint32 *)&wp->timer_C = 0;
                Sce_camera_work.cmd_C0  = st14_event_28_camera_0;
                wp->tbl_A4              = st14_event_28_script_0;
                Sce_slot_open(st14_event_28_slots);
                Sce_camera_script_exec();
                Sce_script_update();
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Cd_xa_play_id(0x2000001B);
                wp->routine_5++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 3:
            if (Sce_cd_reading())
            {
                wp->routine_5++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 4:
            if (Fade_busy == 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st14_event_28_camera_1;
                wp->tbl_A4             = st14_event_28_script_1;
                wp->routine_5          = 0;
                wp->reserved09[1] &= 1;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
    }
    if (Sce_skip_check())
    {
        wp->reserved09[1] |= 1;
    }
}

#ifdef NON_MATCHING
// Only the table call differs: retail sets a0 from s0 in the jalr delay slot (as in r3_st17's
// st17_event_34_step_1).
void st14_event_28_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 == 0xFF || (wp->tbl_A4[1](wp), Sce_skip_check() != 0) ||
        wp->reserved09[1] == 1)
    {
        wp->routine_5 = 0;
        wp->routine_4++;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}
#else
void st14_event_28_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 == 0xFF)
    {
        wp->routine_4++;
        wp->routine_5 = 0;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if (Sce_skip_check() != 0 || wp->reserved09[1] == 1)
        {
            wp->routine_4++;
            wp->routine_5 = 0;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}
#endif

void st14_event_28_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    Cd_subcmd(0, 1, 0);
    Obj_work_flag_change(0x56, 0xA);
    Close_WORK_5A4(wp->child_24);
    st14_w5a4_17_00_open();
    pl = &Player_work;
    Player_control_on(pl);
    pl->flags_0 |= 3;
    Draw_dist_far();
    Camera_work.mode_4 = 1;
    Camera_reset();
    Sound_call(0x28, 0, 0);
    wp->flags_0 = 0;
}

void st14_event_28_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 temp_v1;

    temp_v1 = wp->frame_10;
    child   = wp->child_24;
    switch (temp_v1)
    {
        case 0xEB:
            child->routine_1    = 1;
            child->u_C.b.byte_D = 0;
            child->u_E.b.byte_E = 0;
            return;
        case 0x14F:
            child->u_C.b.byte_D++;
            child->u_E.b.byte_E++;
            return;
        case 0x163:
            child->routine_1 = 2;
            child->routine_2 = 0;
            return;
    }
}

void st14_script_nop_10a0(void)
{
}

void st14_event_28_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 temp_v1;

    temp_v1 = wp->frame_10;
    switch (temp_v1)
    {
        case 0x0:
            child               = wp->child_24;
            child->routine_1    = 3;
            child->u_E.b.byte_E = 0;
            return;
        case 0x64:
            child               = wp->child_24;
            child->routine_1    = 4;
            child->u_C.b.byte_D = 0;
            return;
    }
}

void st14_w5a4_17_00_open(void)
{
    STAGE_OBJ *wp;

    wp = Open_WORK_5A4();
    if (wp != NULL)
    {
        wp->flags_0            = 1;
        wp->kind_2             = 0x17;
        wp->position.x         = -0x104;
        wp->position.y         = 0;
        wp->position.z         = -0x15E0;
        wp->value_4            = 0;
        wp->variant_3          = 0;
        wp->u_C.b.byte_C       = 0;
        wp->u_C.b.byte_D       = 0;
        wp->u_E.b.byte_E       = 0;
        wp->u_E.b.byte_F       = 0;
        wp->routine_0          = 0;
        wp->position_fixed.v.x = wp->position.x << 16;
        wp->position_fixed.v.y = wp->position.y << 16;
        wp->position_fixed.v.z = wp->position.z << 16;
        Gauge_open(wp, 0, 0, 0x51, 0x7080);
    }
}
