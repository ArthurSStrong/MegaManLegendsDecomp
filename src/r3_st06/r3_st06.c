#include "common.h"
#include "st06.h"

// Installs the stage's slot routine tables.
void st06_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st06_em_kind_tbl;
    STAGE_TABLE_5A4 = st06_w5a4_kind_tbl;
    STAGE_TABLE_10C = st06_shl_kind_tbl;
    STAGE_TABLE_48  = st06_w48_kind_tbl;
    STAGE_TABLE_24  = st06_eve_kind_tbl;
    STAGE_TABLE_50  = st06_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st06_room_init(void)
{
    STAGE_MAP_WORK *mw;
    sint32 room;
    void *spawns;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st06_room_layer_tbl[Game_work.value_51]);
    room      = Game_work.value_51;
    mw->w     = STAGE_MAP_TBL[room].w;
    mw->h     = STAGE_MAP_TBL[room].h;
    mw->x0    = STAGE_MAP_TBL[room].x0;
    mw->z0    = STAGE_MAP_TBL[room].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[room].cells;
    mw->info  = STAGE_CELL_INFO;
    if (STAGE_GAME_VALUE_52 == 0 && room == 2)
    {
        STAGE_PL_BYTE(0x44E) = 1;
    }
    else
    {
        STAGE_PL_BYTE(0x44E) = 0;
    }
    spawns                    = st06_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st06_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st06_room_shade_tbl[st06_room_shade_idx[Game_work.value_51]],
                 st06_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st06_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.value_52 and resets the room script's
// routines.
void st06_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st06_exit_lock_ids, st06_exit_lock_tbl[STAGE_GAME_VALUE_52]);
    if (STAGE_GAME_VALUE_52 == 0)
    {
        if (Sce_flag_test(1))
        {
            Sce_exit_lock_list(st06_exit_lock_ids, st06_exit_lock_tbl[13]);
        }
        else if (Sce_flag_test(2))
        {
            Sce_exit_lock_list(st06_exit_lock_ids, st06_exit_lock_tbl[12]);
        }
    }
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st06_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st06_first_script_tbl[Game_work.value_51](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st06_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
    }
}

void st06_room0_script_0(STAGE_ROOM_WORK *wp)
{
    STAGE_OBJ *obj;

    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x47))
            {
                st06_objs_open(1);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(2))
            {
                Sce_event_start(0x62);
                Sce_flag_on(0x47);
                wp->routine_4 = 0xFF;
            }
            else
            {
                st06_objs_open(0);
                wp->routine_4 = 1;
            }
            break;
        case 1:
            obj                        = st06_objs_3;
            obj->variant_3             = 1;
            obj->value_4               = 3;
            *(uint32 *)&obj->routine_0 = 0;
            *(uint32 *)&obj->u_C       = 0;
            obj                        = st06_objs_4;
            obj->value_4               = 3;
            obj->variant_3             = 0;
            *(uint32 *)&obj->routine_0 = 0;
            *(uint32 *)&obj->u_C       = 0;
            wp->routine_4              = 2;
            break;
        case 2:
            if (Sce_flag_test(0x605))
            {
                Sce_event_start(0xD);
                STAGE_SCENE_BYTE(4) = 0;
                wp->routine_4       = 3;
            }
            break;
    }
}

void st06_room1_script_0(ST06_OBJ *wp)
{
    if (wp->value_4 == 0)
    {
        if (Sce_flag_test(0x2C) == 0)
        {
            if (Sce_flag_test(2) != 0)
            {
                st06_em_pair_open(st06_em_pair_spawn);
            }
            else
            {
                Sce_flag_on(2);
                Sce_event_start(0xB);
            }
        }
        wp->value_4 = 0xFF;
    }
}

void st06_room2_script_0(STAGE_ROOM_WORK *wp)
{
    STAGE_EVENT *ev;

    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x641))
            {
                wp->routine_4 = 2;
            }
            else
            {
                Sce_exit_lock(5, 1, 0);
                Sce_exit_lock(0, 1, 0);
                Sce_flag_on(0x620);
                Sce_event_start(0xF);
                ev = Open_EVE_WORK();
                if (ev != NULL)
                {
                    ev->flags_0 = 1;
                    ev->kind_2  = 8;
                }
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x621))
            {
                Sce_event_start(0x10);
            }
            else if (Sce_flag_test(0x640))
            {
                if (Sce_flag_test(0x630))
                {
                    wp->routine_4 = 2;
                }
                else
                {
                    Sce_flag_on(0x641);
                    Sce_event_start(0x11);
                    wp->routine_4 = 2;
                }
            }
            break;
        case 2:
            Sce_event_start(0x13);
            wp->routine_4 = 0xFF;
            break;
    }
}

void st06_room5_script_0(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x630) == 0)
        {
            Sce_flag_on(0x630);
            Sce_event_start(0x12);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room0_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        st06_objs_open(2);
        wp->routine_4 = 0xFF;
        st06_obj_end(Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B ? 3 : 2);
    }
}

void st06_room1_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x13))
        {
            st06_em_pair_open(st06_em_pair_spawn);
        }
        else if (Sce_flag_test(0x10))
        {
            Sce_flag_on(0x13);
            Sce_event_start(0x1A);
        }
        else if (Sce_flag_test(0x2C))
        {
            st06_em_pair_open(st06_em_pair_spawn_2c);
        }
        else
        {
            st06_em_pair_open(st06_em_pair_spawn);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room4_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x13))
        {
            st06_em_pair_open(st06_em_pair_spawn);
        }
        else if (Sce_flag_test(0x10))
        {
            Sce_flag_on(0x13);
            Sce_event_start(0x1A);
        }
        else if (Sce_flag_test(0x2C))
        {
            st06_em_pair_open(st06_em_pair_spawn_2c);
        }
        else
        {
            st06_em_pair_open(st06_em_pair_spawn);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room0_script(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        st06_objs_open(3);
        if (Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B)
        {
            st06_obj_end(3);
        }
        else
        {
            st06_obj_end(2);
        }
        if (Scr_cell_attr(st06_room0_cell_pos_1) != 0x4B)
        {
            st06_obj_end(5);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room1_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        wp->routine_4 = 0xFF;
    }
}

void st06_room0_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        st06_objs_open(4);
        if (Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B)
        {
            st06_obj_end(5);
        }
        else
        {
            st06_obj_end(1);
        }
        if (Scr_cell_attr(st06_room0_cell_pos_2) != 0x4B)
        {
            st06_obj_end(3);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room0_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        st06_objs_open(5);
        if (Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B)
        {
            st06_obj_end(5);
        }
        else
        {
            st06_obj_end(1);
        }
        if (Scr_cell_attr(st06_room0_cell_pos_2) != 0x4B)
        {
            st06_obj_end(3);
        }
        wp->routine_4 = 0xFF;
    }
}

void st06_room0_script_9(ST06_OBJ *wp)
{
    if (wp->value_4 == 0)
    {
        st06_objs_open(6);
        if (Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B)
        {
            st06_obj_end(5);
        }
        else
        {
            st06_obj_end(1);
        }
        if (Scr_cell_attr(st06_room0_cell_pos_2) != 0x4B)
        {
            st06_obj_end(3);
        }
        wp->value_4 = 0xFF;
    }
}

void st06_room0_script_10(ST06_OBJ *wp)
{
    if (wp->value_4 == 0)
    {
        st06_objs_open(7);
        if (Scr_cell_attr(st06_room0_cell_pos_0) == 0x4B)
        {
            st06_obj_end(5);
        }
        else
        {
            st06_obj_end(1);
        }
        if (Scr_cell_attr(st06_room0_cell_pos_2) != 0x4B)
        {
            st06_obj_end(3);
        }
        wp->value_4 = 0xFF;
    }
}

sint32 st06_room0_first_script(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x236))
        {
            Sce_flag_on(0x7E1);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E5);
        }
        if ((Sce_flag_test(0x245) || Sce_flag_test(0x243) || Sce_flag_test(0x244)) &&
            STAGE_GAME_VALUE_52 < 0xB)
        {
            Sce_event_start(0x59);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st06_room1_first_script(void)
{
    if (STAGE_GAME_VALUE_52 >= 2)
    {
        st06_em_open(st06_em14_02_spawn);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st06_room2_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st06_em_pair_open(ST06_SPAWN *rec)
{
    STAGE_OBJ *obj;
    sint32 i;

    for (i = 0; i < 2; rec++, i++)
    {
        obj = Open_EM_WORK();
        if (obj != NULL)
        {
            st06_em_pair[i] = obj;
            obj->flags_0    = 1;
            obj->kind_2     = rec->kind_1;
            obj->value_4    = rec->handler_2;
            obj->variant_3  = 1;
            *(sint32 *)&obj->position.x = *(sint32 *)&rec->pos_C.x; // x and y
            *(sint32 *)&obj->u_C        = rec->value_8;
            obj->position.z             = rec->pos_C.z;
            obj->rotation.y             = rec->pos_C.pad;
            obj->position_fixed.v.x     = rec->pos_C.x << 16;
            obj->position_fixed.v.y     = rec->pos_C.y << 16;
            obj->position_fixed.v.z     = rec->pos_C.z << 16;
        }
    }
}

void st06_em_open(ST06_SPAWN *rec)
{
    STAGE_OBJ *obj;

    obj = Open_EM_WORK();
    if (obj != NULL)
    {
        obj->flags_0                = 1;
        obj->kind_2                 = rec->kind_1;
        obj->value_4                = rec->handler_2;
        obj->variant_3              = rec->variant_4;
        *(sint32 *)&obj->position.x = *(sint32 *)&rec->pos_C.x; // x and y
        *(sint32 *)&obj->u_C        = rec->value_8;
        obj->position.z             = rec->pos_C.z;
        obj->rotation.y             = rec->pos_C.pad;
        obj->position_fixed.v.x     = rec->pos_C.x << 16;
        obj->position_fixed.v.y     = rec->pos_C.y << 16;
        obj->position_fixed.v.z     = rec->pos_C.z << 16;
    }
}

// Closes the two objects st06_em_pair_open spawns. Not referenced.
void st06_em_pair_close(void)
{
    Close_EM_WORK(st06_em_pair[0]);
    Close_EM_WORK(st06_em_pair_1);
}

void st06_event_0b_run(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        st06_event_0b_init(wp);
        return;
    }
    st06_event_0b_main(wp);
}

void st06_event_0b_init(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st06_event_0b_camera_0;
            wp->tbl_A4             = st06_event_0b_script_0;
            Sce_slot_open(&st06_em_pair_spawn[0]);
            Sce_slot_open(&st06_em_pair_spawn[1]);
            st06_em_pair[0]   = wp->child_24;
            st06_em_pair[1]   = wp->child_28;
            wp->reserved09[1] = 0;
            wp->reserved09[2] = 0;
            wp->timer_C       = 0;
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->pos_438.y = -1;
                pl->pos_438.z = -0x8C;
                pl->value_442 = 0x800;
                pl->value_448 = 0x30;
                pl->pos_438.x = 0;
                pl->value_440 = 0;
                pl->value_444 = 0;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->routine_5   = 0;
                wp->routine_4++;
            }
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_0b_main(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            wp->tbl_A4[1](wp);
            if (STAGE_GAME.value_1 == 2 && wp->child_24->routine_0 != 0 &&
                wp->child_28->routine_0 != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0b_camera_0;
                wp->tbl_A4             = st06_event_0b_script_1;
                wp->routine_5++;
            }
            break;
        case 1:
            wp->tbl_A4[1](wp);
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_5++;
            }
            break;
        case 2:
            MojiTaskExec2(0, 0xC);
            wp->reserved09[1] = 1;
            wp->routine_5++;
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0b_camera_1;
                wp->tbl_A4             = st06_event_0b_script_1;
                wp->routine_5++;
            }
            break;
        case 4:
            STAGE_PL.flags_0 &= ~2;
            wp->tbl_A4[1](wp);
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_5++;
            }
            break;
        case 5:
            MojiTaskExec2(0, 0xD);
            wp->reserved09[1] = 2;
            wp->routine_5++;
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0b_camera_2;
                wp->tbl_A4             = st06_event_0b_script_1;
                wp->routine_5++;
            }
            break;
        case 7:
            STAGE_PL.flags_0 |= 2;
            wp->tbl_A4[1](wp);
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_5++;
            }
            break;
        case 8:
            MojiTaskExec2(0, 0xE);
            wp->reserved09[1] = 1;
            wp->routine_5++;
            break;
        case 9:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_5++;
            }
            break;
        case 10:
            MojiTaskExec2(0, 0xF);
            wp->reserved09[1] = 2;
            wp->routine_5++;
            break;
        case 11:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_5++;
            }
            break;
        case 12:
            MojiTaskExec2(0, 0x10);
            wp->reserved09[1] = 1;
            wp->routine_5++;
            break;
        case 13:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0b_camera_3;
                wp->tbl_A4             = st06_event_0b_script_1;
                wp->routine_5++;
            }
            break;
        case 14:
            wp->tbl_A4[1](wp);
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_5++;
            }
            break;
        case 15:
            MojiTaskExec2(0, 0x11);
            wp->reserved09[1] = 2;
            wp->routine_5++;
            break;
        case 16:
            if (!(Moji_flag & 0x08000000))
            {
                STAGE_PL.value_448 = 0;
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0b_camera_0;
                wp->tbl_A4             = st06_event_0b_script_1;
                wp->routine_5++;
            }
            break;
        case 17:
            wp->tbl_A4[1](wp);
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_5++;
            }
            break;
        case 18:
            MojiTaskExec2(0, 0x12);
            wp->reserved09[1] = 1;
            wp->routine_5++;
            break;
        case 19:
            wp->reserved09[2] |= 0x80;
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_5 = 0x15;
            }
            break;
        case 20:
            if (Fade_busy == 0)
            {
                Fade_start(1);
                wp->routine_5++;
            }
            break;
        case 21:
            if (Fade_busy == 0)
            {
                wp->routine_5++;
            }
            break;
        case 22:
            Player_control_on(&Player_work);
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            Close_EM_WORK(wp->child_24);
            Close_EM_WORK(wp->child_28);
            st06_em_pair_open(st06_em_pair_spawn);
            wp->flags_0 = 0;
            break;
    }
    if (Moji_flag & 0x200000)
    {
        if (wp->reserved09[1] == 1)
        {
            wp->child_24->anim_AC      = 8;
            wp->child_24->anim_prev_AD = 0xFF;
        }
        else if (wp->reserved09[1] == 2)
        {
            wp->child_28->anim_AC      = 8;
            wp->child_28->anim_prev_AD = 0xFF;
        }
    }
    if (Sce_skip_check() != 0 && !(wp->reserved09[2] & 0x80))
    {
        Fade_start(9);
        if (Moji_flag & 0x08000000)
        {
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
        }
        wp->routine_5 = 0x14;
        wp->reserved09[2] |= 0x81;
    }
}

void st06_stcom36_script_run_1a38(void)
{
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_0d_run(STAGE_ROOM_WORK *wp)
{
    STAGE_REC *rec;

    rec = st06_event_task_tbl;
    st06_event_0d_tbl[wp->routine_4](wp);
    for (; rec < &st06_event_task_tbl[8]; rec++)
    {
        if (rec->active_0 & 1)
        {
            ((STAGE_SLOT_FUNC)rec->data_4)(rec);
        }
    }
}

void st06_event_0d_step_0(STAGE_ROOM *wp)
{
    STAGE_ROOM2_FUNC *tbl;
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl))
            {
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st06_event_0d_camera;
                wp->tbl_A4             = st06_event_0d_script;
                MojiTaskExec2(0, 0xA);
                Sce_flag_off(0x607);
                Sce_flag_off(0x608);
                Sce_flag_off(0x609);
                Sce_flag_off(0x604);
                st06_event_task_clear();
                st06_event_task_set(0, 0);
                st06_event_task_set(1, 1);
                st06_event_task_set(2, 2);
                wp->routine_6++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x608);
                wp->routine_6++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x604))
            {
                Sce_flag_off(0x604);
                Fade_start(0xA);
                wp->routine_6++;
            }
            break;
        case 3:
            if (Fade_busy == 0)
            {
                st06_event_task_stop(0);
                st06_event_task_stop(1);
                st06_event_task_stop(2);
                st06_objs_end();
                Room_entry_mode     = 2;
                Room_entry_stage    = 6;
                Room_entry_room     = 1;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                Camera_work.mode_4  = 1;
                Player_control_on(pl);
                wp->flags_0 = 0;
            }
            break;
    }
    if (wp->routine_6 != 0)
    {
        tbl = wp->tbl_A4;
        if (*(uint8 *)tbl != 0xFF)
        {
            tbl[1](wp);
        }
        if (wp->routine_6 != 0 && wp->routine_6 < 3 && Sce_skip_check())
        {
            MojiTaskKill();
            Message_event_clear();
            Cd_subcmd(0, 1, 0);
            Sound_se_stop_all();
            Sce_flag_on(0x604);
            wp->routine_6 = 2;
        }
    }
}

void st06_event_task_0(STAGE_REC_S *rec)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (rec->step_2)
    {
        case 0:
            rec->step_2++;
            // fall through
        case 1:
            pl->routine_0   = 3;
            pl->routine_1   = 1;
            pl->fixed_428.x = 0x2580000;
            pl->fixed_428.y = 0xFCFF0000;
            pl->fixed_428.z = 0x8340000;
            pl->flags_bd |= 0x10;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->value_442 = 0x990;
            pl->value_440 = 0;
            pl->value_444 = 0;
            pl->value_448 = 0x30;
            rec->step_2++;
            break;
        case 2:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                rec->timer_8 = 0x20;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                pl->value_448 = 0xD;
                rec->timer_8  = 0x10;
                rec->step_2++;
            }
            break;
        case 4:
            if (--rec->timer_8 == 0)
            {
                pl->value_448 = 0x30;
                Sce_flag_off(0x608);
                rec->step_2++;
            }
            else
            {
                pl->value_442 = (pl->value_442 - 0x30) & 0xFFF;
            }
            break;
        case 5:
            break;
    }
}

void st06_event_task_1(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = st06_objs_3;
    switch (rec->step_2)
    {
        case 0:
            obj->rotation.y = 0x200;
            rec->step_2++;
            break;
        case 1:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                Sce_flag_on(0x607);
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.b.byte_D          = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                Sce_flag_off(0x607);
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.b.byte_D          = 1;
                obj->rotation.y            = 0;
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                MojiTaskExec2(0, 0xB);
                rec->step_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x604);
                rec->step_2++;
            }
            break;
    }
}

void st06_event_task_2(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = st06_objs_4;
    switch (rec->step_2)
    {
        case 0:
            rec->timer_8 = 0x258;
            rec->step_2++;
            // fall through
        case 1:
            if (--rec->timer_8 == 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x609))
            {
                Sce_flag_off(0x609);
                rec->step_2++;
            }
            break;
    }
}

void st06_stcom36_script_run_2124(void)
{
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_objs_open(sint8 index)
{
    ST06_SPAWN_GROUP *group;
    sint16 i;
    uint32 slot;

    group = &st06_obj_group_tbl[index];
    for (i = 0; i < group->count_0; i++)
    {
        slot = group->list_4[i][0];
        Sce_slot_open(group->list_4[i]);
        st06_objs[slot] = STAGE_SCENE_OBJ(slot);
        st06_objs[slot]->flags_6 &= ~0x20;
        st06_obj_bits |= 0x80000000 >> slot;
    }
}

void st06_objs_end(void)
{
    sint8 var_s0;

    var_s0 = 0;
    if (st06_obj_bits != 0)
    {
        do
        {
            st06_obj_end(var_s0);
            var_s0++;
        } while (st06_obj_bits != 0);
    }
}

void st06_obj_end(sint8 index)
{
    STAGE_SPAWNED *obj;

    if (st06_obj_bits & (0x80000000 >> index))
    {
        obj = st06_objs[index];
        switch (Obj_id_class(obj->index_1))
        {
            case 0x20:
                obj->routine_0 = 2;
                STAGE_SPAWNED_TABLE_3C0[obj->kind_2][obj->handler_4](obj);
                break;
            case 0x60:
                obj->routine_0 = 2;
                STAGE_SPAWNED_TABLE_10C[obj->kind_2](obj);
                break;
        }
        st06_obj_bits &= ~(0x80000000 >> index);
    }
}

void st06_event_task_set(uint8 index, uint8 kind)
{
    STAGE_REC *rec;

    rec           = &st06_event_task_tbl[index];
    rec->active_0 = 1;
    rec->value_2  = 0;
    rec->value_3  = 0;
    rec->data_4   = st06_event_task_func_tbl[kind];
}

void st06_event_task_stop(uint8 index)
{
    st06_event_task_tbl[index].active_0 = 0;
}

void st06_event_task_clear(void)
{
    STAGE_REC *rec;
    sint32 i;

    for (i = 0, rec = st06_event_task_tbl; i < 8; i++)
    {
        rec->active_0 = 0;
        rec->index_1  = i;
        rec->value_2  = 0;
        rec->value_3  = 0;
        rec++;
    }
    rec->active_0 = 0;
}

void st06_event_0f_run(STAGE_ROOM *wp)
{
    st06_event_0f_tbl[wp->routine_4](wp);
}

void st06_event_0f_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st06_event_0f_camera_0;
            wp->tbl_A4             = st06_event_0f_script_0;
            wp->timer_C            = 0;
            wp->reserved09[1]      = 0;
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0  = 3;
                pl->routine_1  = 1;
                pl->pos_438.y  = -1;
                pl->pos_438.z  = -0x2580;
                pl->value_442  = 0x800;
                pl->pos_438.x  = 0;
                pl->value_440  = 0;
                pl->value_444  = 0;
                pl->value_448  = 0x30;
                Pl_demo_pad[0] = 0;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                Sce_slot_open(st06_event_0f_slots);
                wp->routine_5++;
            }
            break;
        case 2:
            pl->routine_1++;
            wp->routine_5++;
            break;
        case 3:
            Sound_work.volume_6 = 0x6E;
            pl->flags_bd |= 0x20;
            Cd_xa_play_id(0xB000A);
            wp->routine_5++;
            break;
        case 4:
            if (Sce_cd_reading())
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_0f_camera_1;
                wp->tbl_A4             = st06_event_0f_script_1;
                wp->routine_5          = 0;
                wp->routine_4++;
            }
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_0f_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        if (Sce_skip_check())
        {
            wp->reserved09[1] = 1;
            wp->routine_5     = 0;
            wp->routine_4++;
        }
        wp->tbl_A4[1](wp);
    }
    else
    {
        wp->routine_5 = 1;
        wp->routine_4++;
    }
    Sce_script_update();
}

void st06_event_0f_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Draw_dist_far();
            Player_work.routine_0 = 3;
            Player_work.routine_1 = 1;
            STAGE_PL.pos_438.x    = -0x72D;
            STAGE_PL.pos_438.y    = -0x301;
            STAGE_PL.pos_438.z    = 0x9D;
            STAGE_PL.fixed_428.x  = 0xF8D30000;
            STAGE_PL.fixed_428.y  = 0xFCFF0000;
            STAGE_PL.fixed_428.z  = 0x9D0000;
            STAGE_PL.value_440    = 0;
            STAGE_PL.value_442    = 0xA08;
            STAGE_PL.value_444    = 0;
            STAGE_PL.value_448    = 0;
            STAGE_PL.flags_bd |= 0x10;
            wp->routine_5++;
            break;
        case 1:
            Cd_subcmd(0, 1, 0);
            Close_EM_WORK(wp->child_24);
            Player_control_on(&Player_work);
            if (wp->reserved09[1] != 0)
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
            }
            wp->routine_5++;
            break;
        case 2:
            if (Sound_fade_flags == 0)
            {
                MojiTaskExec2(0, 0xB);
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Sound_call(9, 0, 0);
                wp->routine_5++;
            }
            break;
        case 4:
            wp->flags_0 = 0;
            break;
    }
}

void st06_event_0f_script_1_step_0(void)
{
    Sce_camera_script_exec();
}

void st06_event_0f_script_1_step_1(void)
{
    Sce_camera_script_exec();
}

void st06_event_0f_script_1_step_2(STAGE_ROOM *wp)
{
    Pl_demo_pad[0] = 0;
    if (wp->frame_10 >= 0x131)
    {
        Pl_demo_pad[0] = STAGE_PL.value_124;
    }
    Sce_camera_script_exec();
}

void st06_event_0f_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_PL_PAD *pad;
    uint16 held;

    pad = (STAGE_PL_PAD *)&Player_work;
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -0x804;
        STAGE_PL.pos_438.y   = -1;
        STAGE_PL.pos_438.z   = -0xE20;
        STAGE_PL.fixed_428.x = 0xF7FC0000;
        STAGE_PL.fixed_428.y = 0xFFFF0000;
        STAGE_PL.fixed_428.z = 0xF1E00000;
        STAGE_PL.value_440   = 0;
        STAGE_PL.value_442   = 0x800;
        STAGE_PL.value_444   = 0;
        STAGE_PL.flags_bd |= 0x10;
    }
    else if (wp->frame_10 == 1)
    {
        Camera_work.mode_4 = 1;
        Camera_reset();
    }
    Pl_demo_pad[0] = 0;
    if (wp->frame_10 < 0x78)
    {
        held           = pad->pad_124;
        Pl_demo_pad[0] = held;
        if ((uint32)(wp->frame_10 - 0x69) < 0xD)
        {
            Pl_demo_pad[0] = held | pad->pad_12A;
        }
    }
}

void st06_event_10_run(STAGE_ROOM *wp)
{
    st06_event_10_tbl[wp->routine_4](wp);
}

void st06_event_10_step_0(STAGE_ROOM *wp)
{
    if (Player_control_off(&Player_work))
    {
        if (Sce_flag_test(0x626))
        {
            wp->reserved09[2] = 4;
            wp->routine_4     = 4;
        }
        else
        {
            if (Sce_flag_test(0x622) && !Sce_flag_test(0x62A))
            {
                Sce_flag_on(0x62A);
                wp->reserved09[2] = 0;
            }
            else
            {
                if (Sce_flag_test(0x623))
                {
                    wp->reserved09[2] = 1;
                }
                if (Sce_flag_test(0x624))
                {
                    wp->reserved09[2] = 2;
                }
                if (Sce_flag_test(0x625))
                {
                    wp->reserved09[2] = 3;
                }
            }
            wp->routine_4 = 1;
        }
        wp->routine_5 = 0;
    }
}

void st06_event_10_step_1(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            Cd_xa_play_id(st06_event_10_xa_tbl[wp->reserved09[2]]);
            wp->routine_5++;
            break;
        case 1:
            if (Sce_cd_reading())
            {
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st06_event_10_camera[wp->reserved09[2]];
                wp->tbl_A4             = st06_event_10_script[wp->reserved09[2]];
                wp->timer_C            = 0;
                Player_work.routine_0  = 3;
                Player_work.routine_1  = 0;
                pl->flags_0 &= ~2;
                wp->reserved09[1] = 0;
                Sce_camera_script_exec();
                Sce_script_update();
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
}

void st06_event_10_step_2(ST06_OBJ *wp)
{
    uint8 temp_v1;

    if (Sce_skip_check() != 0)
    {
        wp->routine_2 |= 1;
    }
    if ((wp->routine_0 == 0xFF) ||
        ((temp_v1 = wp->routine_2, ((temp_v1 & 1) != 0)) && !(temp_v1 & 0x80)))
    {
        wp->value_5 = 0;
        wp->value_4++;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_10_step_3(sint8 *arg0)
{
    Cd_subcmd(0, 1, 0);
    Draw_dist_far();
    Player_control_on((STCOM_PL_WORK *)&Player_work);
    Camera_work.mode_4 = 1;
    Camera_reset();
    Sce_flag_off(0x621);
    *arg0 = 0;
}

void st06_event_10_step_4(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    Obj_work_flag_change(0x1A, 0x80);
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st06_event_10_camera[wp->reserved09[2]];
    pl                     = &Player_work;
    wp->tbl_A4             = st06_event_10_script[wp->reserved09[2]];
    wp->timer_C            = 0;
    Player_work.routine_0  = 3;
    Player_work.routine_1  = 1;
    STAGE_PL.pos_438.x     = 0x200;
    STAGE_PL.pos_438.y     = -1;
    STAGE_PL.fixed_428.x   = 0x2000000;
    STAGE_PL.fixed_428.y   = 0xFFFF0000;
    STAGE_PL.pos_438.z     = 0;
    STAGE_PL.fixed_428.z   = 0;
    STAGE_PL.value_440     = 0;
    STAGE_PL.value_442     = 0x800;
    STAGE_PL.value_444     = 0;
    STAGE_PL.value_448     = 0;
    pl->flags_0 &= ~2;
    STAGE_PL.flags_bd |= 0x10;
    Sce_slot_open(st06_event_10_slots);
    wp->reserved09[1] = 0x80;
    Sce_file_read(0x60, 0, 1);
    wp->routine_5 = 0;
    wp->routine_4++;
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_10_step_5(STAGE_ROOM *wp)
{
    if (Sce_skip_check() != 0)
    {
        wp->reserved09[1] |= 1;
    }
    if (wp->routine_8 == 0xFF)
    {
        wp->routine_5 = 0;
        wp->routine_4++;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if ((wp->reserved09[1] & 1) && !(wp->reserved09[1] & 0x80))
        {
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_10_step_6(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    ST06_CRAB *crab;

    crab = (ST06_CRAB *)wp->child_24;
    Cd_subcmd(0, 1, 0);
    Draw_dist_far();
    Camera_work.mode_4 = 1;
    if (wp->reserved09[1] & 1)
    {
        pl = &Player_work;
        pl->flags_0 |= 2;
        crab->position.x         = 0x200;
        crab->position.y         = -0x4B0;
        crab->position.z         = 0x800;
        crab->rotation.y         = 0;
        crab->position_fixed.v.x = crab->position.x << 16;
        crab->position_fixed.v.y = crab->position.y << 16;
        crab->position_fixed.v.z = crab->position.z << 16;
        Camera_reset();
    }
    else
    {
        Camera_return_set2();
    }
    Player_control_on(&Player_work);
    Sce_flag_off(0x621);
    st06_w5a4_0d_01_open(crab);
    Close_WORK_5A4(crab);
    wp->flags_0 = 0;
}

// Steps of the script D_801238A4 (sound, XA and placement). Not referenced.
void st06_script_38a4_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            if (Sound_fade_flags == 0)
            {
                Sound_call(0xA, 0, 0);
                wp->routine_6++;
            }
            break;
        case 1:
            if (Cd_read_sync2() == 0 && wp->frame_10 > 0x64)
            {
                Cd_xa_play_id(0x20000013);
                wp->routine_6++;
            }
            break;
        case 2:
            if (Sce_cd_reading())
            {
                wp->routine_6 = 0;
                Sce_script_next();
            }
            break;
    }
}

void st06_script_38a4_step_1(STAGE_OBJ *wp)
{
    if (wp->value_10 == 2)
    {
        wp->routine_2 &= 0x7F;
    }
}

void st06_script_38a4_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.x         = -0x6E0;
        child->position.y         = -0x640;
        child->position.z         = 0x20D0;
        child->rotation.y         = 0xF80;
        child->position_fixed.v.x = child->position.x << 16;
        child->position_fixed.v.y = child->position.y << 16;
        child->position_fixed.v.z = child->position.z << 16;
    }
}

void st06_script_38a4_step_3(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        pl = &Player_work;
        pl->flags_0 |= 2;
        child                     = wp->child_24;
        child->position.x         = 0x200;
        child->position.y         = -0x708;
        child->position.z         = 0x800;
        child->rotation.y         = 0;
        child->position_fixed.v.x = child->position.x << 16;
        child->position_fixed.v.y = child->position.y << 16;
        child->position_fixed.v.z = child->position.z << 16;
    }
}

void st06_script_nop(void)
{
}

void st06_event_11_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_0 = 2;
    }
    if (wp->frame_10 == 0x59)
    {
        child            = wp->child_24;
        child->routine_0 = 1;
    }
}

void st06_event_11_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0xF)
    {
        child            = wp->child_2C;
        child->routine_0 = 2;
    }
    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_28;
        child->routine_0 = 5;
    }
    if (wp->frame_10 == 0x37)
    {
        child            = wp->child_28;
        child->routine_0 = 3;
    }
    if (wp->frame_10 == 0x3B)
    {
        child            = wp->child_2C;
        child->routine_0 = 1;
        child            = wp->child_28;
        child->routine_0 = 4;
    }
}

void st06_event_11_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_0 = 4;
        child            = wp->child_28;
        child->routine_0 = 2;
    }
    if (wp->frame_10 == 0x3B)
    {
        Fade_start(0xA);
    }
    if (wp->frame_10 == 0x59)
    {
        child            = wp->child_24;
        child->routine_0 = 1;
    }
}

void st06_nop(void)
{
}

void st06_event_11_step_0(STAGE_ROOM *wp)
{
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st06_event_11_camera;
    wp->tbl_A4             = st06_event_11_script;
    wp->reserved09[2]      = 0;
    wp->reserved09[1]      = 0;
    wp->timer_C            = 0;
    wp->reserved09[1] = 0; // stored twice in retail
    Obj_work_flag_change(0x56, 0x80);
}

void st06_event_step_call_33f8(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st06_event_11_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            st06_event_11_step_0(wp);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(pl))
            {
                Player_work.routine_0 = 3;
                Player_work.routine_1 = 0;
                pl->value_448         = 0;
                Sce_slot_open(&st06_event_11_slots_0[0]);
                Sce_slot_open(&st06_event_11_slots_0[2]);
                Cd_xa_play_id(0x2000000B);
                wp->routine_4++;
            }
            break;
        case 2:
            if (Sce_cd_reading())
            {
                wp->reserved09[1] |= 1;
                Gauge_clear();
                wp->timer_C = 0;
                wp->routine_4++;
            }
            break;
        case 3:
            if (++wp->timer_C == 0x20)
            {
                wp->routine_4++;
                Player_work.flags_0 ^= 2;
                Sce_slot_open(st06_event_11_slots_1);
            }
            break;
        case 4:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
            }
            else if (Sce_skip_check() && wp->reserved09[1] == 1 && Fade_busy == 0 &&
                     Sound_fade_flags == 0)
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            else
            {
                st06_event_step_call_33f8((STAGE_ROOM_WORK *)wp);
                Sce_camera_script_exec();
                Sce_script_update();
            }
            break;
        case 5:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_4++;
                if (!Sce_flag_test(0x629))
                {
                    Sce_light_add(0x12);
                }
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                Cd_subcmd(0, 1, 0);
                Player_work.routine_1++;
                Camera_reset();
                Obj_work_flag_change(0x56, 0x80);
                Room_entry_mode     = -1;
                Room_entry_stage    = 6;
                Room_entry_room     = 5;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                Player_work.flags_0 &= ~3;
                Player_work.value_76 = 0;
                wp->flags_0          = 0;
            }
            break;
    }
}

void st06_event_12_run(STAGE_ROOM *wp)
{
    st06_event_12_tbl[wp->routine_4](wp);
}

void st06_event_12_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            wp->reserved09[1] = 0x80;
            // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
            *(uint32 *)&wp->timer_C = 0;
            Sce_camera_work.cmd_C0  = st06_event_12_camera_0;
            wp->tbl_A4              = st06_event_12_script_0;
            Sce_slot_open(st06_event_12_slots_0);
            Map_layer_tbl[0].flags_0  = st06_event_12_layer_0;
            Map_layer_tbl[0].value_20 = st06_event_12_layer_0_20;
            Map_layer_tbl[0].value_22 = st06_event_12_layer_0_22;
            wp->routine_5++;
            break;
        case 1:
            Fade_start(3);
            Cd_read_comb(0x62);
            wp->routine_5++;
            break;
        case 2:
            if (Fade_busy == 0 && Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x20000007);
                wp->routine_5++;
            }
            break;
        case 3:
            if (Sce_cd_reading())
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st06_event_12_camera_1;
                wp->tbl_A4             = st06_event_12_script_1;
                wp->routine_5          = 0;
                wp->reserved09[1] &= 1;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check())
    {
        wp->reserved09[1] |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_12_step_1(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 == 0xFF)
    {
        Fade_start(0x14);
        wp->routine_4++;
        wp->routine_5 = 0;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if (Sce_skip_check() != 0 || wp->reserved09[1] == 1)
        {
            Fade_start(8);
            wp->routine_4++;
            wp->routine_5 = 0;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st06_event_12_step_2(ST06_OBJ *wp)
{
    uint8 temp_v1;

    if (Fade_busy == 0)
    {
        temp_v1 = wp->value_5;
        switch (temp_v1)
        {
            case 0:
                Cd_subcmd(0, 1, 0);
                Obj_work_flag_change(0x7E, 0x80);
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                st06_entry_set(2);
                Room_entry_mode = 2;
                wp->value_5++;
                break;
            case 1:
                *(uint8 *)Map_layer_tbl |= 3;
                wp->flags_0 = 0;
                break;
        }
    }
    if (wp->routine_2 != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st06_script_nop_3a84(void)
{
}

void st06_event_12_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[0].flags_0 = 0;
        Close_EM_WORK(wp->child_24);
        Sce_slot_open(&st06_event_12_slots_1[0]);
        st06_entry_set(3);
    }
    if (wp->frame_10 == 1)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st06_event_12_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        wp->routine_5    = 0;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x32)
    {
        child               = wp->child_28;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x78)
    {
        child               = wp->child_28;
        child->routine_1    = 3;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x1C2)
    {
        child               = wp->child_28;
        child->routine_1    = 4;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_event_12_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x1E)
    {
        child               = wp->child_28;
        child->u_C.b.byte_D = 0;
    }
}

void st06_script_nop_3bdc(void)
{
}

void st06_event_12_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->routine_1    = 6;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x1E)
    {
        child               = wp->child_28;
        child->routine_1    = 7;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_event_12_script_1_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        Sce_slot_open(st06_event_12_slots_2);
        child            = wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 0;
        for (i = 1; i < 5; i++)
        {
            Map_layer_tbl[i].flags_0  = st06_event_12_layer_1[0].flags_0;
            Map_layer_tbl[i].value_20 = st06_event_12_layer_1[0].value_2;
            Map_layer_tbl[i].value_22 = st06_event_12_layer_1[0].value_4;
        }
    }
}

void st06_event_12_script_1_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 var_a0;
    sint32 var_v1;

    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_2C);
        var_a0 = 1;
        var_v1 = 0x38;
        do
        {
            ((uint8 *)Map_layer_tbl)[var_v1] = 0;
            var_a0++;
            var_v1 += 0x38;
        } while (var_a0 < 5);
        child            = wp->child_28;
        child->routine_1 = 9;
        child->routine_2 = 0;
        child->u_C.b.byte_D++;
    }
    if (wp->frame_10 == 0x6E)
    {
        child               = wp->child_28;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0xBE)
    {
        child               = wp->child_28;
        child->routine_1    = 0xA;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0xFA)
    {
        child               = wp->child_28;
        child->routine_1    = 0xB;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_script_nop_3dc0(void)
{
}

void st06_event_12_script_1_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->routine_1    = 0xC;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_event_12_script_1_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->routine_1    = 0xD;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_event_12_script_1_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 0:
            child               = wp->child_28;
            child->routine_1    = 0xE;
            child->routine_2    = 0;
            child->u_C.b.byte_D = 0;
            break;
        case 0x168:
            child               = wp->child_28;
            child->routine_1    = 0xF;
            child->routine_2    = 0;
            child->u_C.b.byte_D = 0;
            break;
        case 0x190:
            child               = wp->child_28;
            child->routine_1    = 0x10;
            child->routine_2    = 0;
            child->u_C.b.byte_D = 0;
            break;
        case 0x1E0:
            child               = wp->child_28;
            child->routine_1    = 0x11;
            child->routine_2    = 0;
            child->u_C.b.byte_D = 0;
            break;
    }
}

void st06_event_12_script_1_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0x50)
    {
        child               = wp->child_28;
        child->routine_1    = 0x12;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 0;
    }
}

void st06_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 6;
    Room_entry_room     = arg0;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st06_script_nop_3f34(void)
{
}

void st06_event_13_script_0_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        MojiTaskExec2(0, 1);
        Player_work.value_448 = 0x35;
    }
    if (!(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1F)
    {
        MojiTaskExec2(0, 5);
    }
    if (wp->frame_10 == 0x29)
    {
        Player_work.value_448 = 0x2D;
    }
    if (wp->frame_10 >= 0x34)
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        Sce_slot_open(st06_event_13_slots);
        wp->child_24->variant_3    = 0;
        wp->child_24->u_E.b.byte_E = 0;
        wp->child_24->u_C.b.byte_D = 1;
        wp->child_24->rotation.y   = 0x800;
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        wp->child_24->value_44.half[0] = 0x140;
        wp->child_24->u_E.b.byte_E     = 2;
        wp->child_24->u_C.b.byte_D     = 1;
        wp->child_24->routine_0        = 2;
    }
    if (wp->frame_10 == 0x5B)
    {
        wp->child_24->value_44.half[0] = 0;
    }
    if (wp->frame_10 >= 0x5B && !(Moji_flag & 0x08000000))
    {
        STAGE_PL.pos_438.x               = 0x329;
        STAGE_PL.pos_438.y               = -0x301;
        STAGE_PL.pos_438.z               = 0x498;
        STAGE_PL.fixed_428.x             = 0x3290000;
        STAGE_PL.fixed_428.y             = 0xFCFF0000;
        STAGE_PL.fixed_428.z             = 0x4980000;
        STAGE_PL.value_442               = 0x4F6;
        STAGE_PL.value_448               = 0x30;
        wp->child_24->position.x         = 0x2CE;
        wp->child_24->position.y         = -0x301;
        wp->child_24->position.z         = 0x4C0;
        wp->child_24->position_fixed.v.x = 0x2CE0000;
        wp->child_24->position_fixed.v.y = 0xFCFF0000;
        wp->child_24->position_fixed.v.z = 0x4C00000;
        wp->child_24->rotation.y         = 0xCF6;
        wp->child_24->u_E.b.byte_E       = 0;
        wp->child_24->u_C.b.byte_D       = 1;
        wp->child_24->value_44.half[0]   = 0;
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_5(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1F)
    {
        wp->child_24->u_E.b.byte_E = 8;
        wp->child_24->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 6);
    }
    if (wp->frame_10 >= 0x33 && !(Moji_flag & 0x08000000))
    {
        STAGE_PL.pos_438.x               = 0x269;
        STAGE_PL.pos_438.y               = -0x301;
        STAGE_PL.pos_438.z               = 0x382;
        STAGE_PL.fixed_428.x             = 0x2690000;
        STAGE_PL.fixed_428.y             = 0xFCFF0000;
        STAGE_PL.fixed_428.z             = 0x3820000;
        STAGE_PL.value_442               = 0x800;
        STAGE_PL.value_448               = 0xC;
        wp->child_24->position.x         = 0x1A1;
        wp->child_24->position.y         = -0x301;
        wp->child_24->position.z         = 0x385;
        wp->child_24->position_fixed.v.x = 0x1A10000;
        wp->child_24->position_fixed.v.y = 0xFCFF0000;
        wp->child_24->position_fixed.v.z = 0x3850000;
        wp->child_24->rotation.y         = 0x800;
        wp->child_24->u_E.b.byte_E       = 1;
        wp->child_24->u_C.b.byte_D       = 1;
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        wp->child_24->value_44.half[0] = 0x40;
    }
    STAGE_PL.fixed_428.z += 0x50000;
    STAGE_PL.pos_438.z = STAGE_PL.fixed_428.z >> 16;
    if (wp->frame_10 == 0x96)
    {
        Room_entry_mode     = 1;
        Room_entry_stage    = 6;
        Room_entry_room     = 1;
        Room_entry_flags    = 0;
        Room_entry_fade_out = 0xA;
        Room_entry_fade_in  = 0xFF;
        wp->reserved09[2]   = 1;
        wp->reserved09[1]   = 0;
        Sce_script_next();
    }
}

void st06_script_nop_43f4(void)
{
}

void st06_event_13_script_0_step_8(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -0x4E;
        STAGE_PL.pos_438.y   = -1;
        STAGE_PL.pos_438.z   = -0x51;
        STAGE_PL.fixed_428.x = 0xFFB20000;
        STAGE_PL.fixed_428.y = 0xFFFF0000;
        STAGE_PL.fixed_428.z = 0xFFAF0000;
        STAGE_PL.value_442   = 0x800;
        STAGE_PL.value_448   = 0x30;
        Sce_slot_open(&st06_event_13_slots[0]);
        wp->child_24->variant_3          = 0;
        wp->child_24->position.x         = 0x51;
        wp->child_24->position.y         = -1;
        wp->child_24->position.z         = -0x51;
        wp->child_24->position_fixed.v.x = 0x510000;
        wp->child_24->position_fixed.v.y = 0xFFFF0000;
        wp->child_24->position_fixed.v.z = 0xFFAF0000;
        wp->child_24->rotation.y         = 0x800;
        wp->child_24->u_E.b.byte_E       = 0;
        wp->child_24->u_C.b.byte_D       = 1;
        wp->child_24->value_44.half[0]   = 0;
        Sce_slot_open(&st06_event_13_slots[1]);
        Sce_slot_open(&st06_event_13_slots[2]);
        Sce_slot_open(&st06_event_13_slots[3]);
        wp->child_28->rotation.y       = 0;
        wp->child_28->value_44.half[0] = 0;
        wp->child_2C->rotation.y       = 0;
        wp->child_2C->value_44.half[0] = 0;
        wp->child_30->rotation.y       = 0x800;
        wp->child_30->value_44.half[0] = 0;
    }
}

void st06_script_nop_45ac(void)
{
}

void st06_event_13_script_0_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_28;
    if (child->routine_0 == 1)
    {
        child->routine_0        = 2;
        wp->child_2C->routine_0 = 2;
        wp->child_30->routine_0 = 2;
    }
    if (wp->frame_10 == 0x3D)
    {
        Sce_script_next();
        STAGE_PL_OBJ->flags_0 &= ~2;
        wp->child_24->flags_0 &= ~2;
    }
}

void st06_event_13_script_0_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x1F)
    {
        child               = wp->child_28;
        child->u_E.b.byte_E = 8;
        child               = wp->child_28;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x37);
    }
    if ((wp->frame_10 >= 0x33) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 1)
    {
        child = wp->child_24;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_24;
        child->u_E.b.byte_E = 8;
        child               = wp->child_24;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x38);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_13(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 1)
    {
        Player_work.flags_0 |= 2;
    }
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x39);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_14(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_28;
        child->u_E.b.byte_E = 8;
        child               = wp->child_28;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3AU);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_15(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3BU);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_16(STAGE_ROOM *wp)
{
    uint16 *spin;

    if (wp->frame_10 == 0x10)
    {
        Sound_call(0x18C, 0, 0);
    }
    if (wp->frame_10 == 0x1F)
    {
        Sound_call(0x18D, 0, 0);
        wp->child_30->u_E.b.byte_E = 8;
        wp->child_30->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3C);
        wp->child_24->u_E.b.byte_E = 1;
        wp->child_24->u_C.b.byte_D = 1;
        Player_work.value_448      = 0xC;
    }
    if (wp->frame_10 >= 0x20 && wp->frame_10 < 0x3F)
    {
        spin = &STAGE_PL.value_442;
        *spin += 0x40;
        wp->child_24->rotation.y -= 0x40;
    }
    if (wp->frame_10 == 0x3F)
    {
        wp->child_24->u_E.b.byte_E = 0;
        wp->child_24->u_C.b.byte_D = 1;
        Player_work.value_448      = 0x30;
    }
    if ((wp->frame_10 >= 0x4A) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_17(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x10)
    {
        wp->child_30->u_E.b.byte_E            = 1;
        wp->child_30->u_C.b.byte_D            = 1;
        wp->child_30->value_44.words.fraction = 0x3C;
        MojiTaskExec2(0, 0x3DU);
    }
    if (wp->frame_10 >= 0x56)
    {
        wp->child_30->u_E.b.byte_E            = 0;
        wp->child_30->u_C.b.byte_D            = 1;
        wp->child_30->value_44.words.fraction = 0;
    }
    if ((wp->frame_10 >= 0x57) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_18(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3EU);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_19(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x10)
    {
        wp->child_28->u_E.b.byte_E = 8;
        wp->child_28->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (wp->frame_10 >= 0x20 && !(Moji_flag & 0x08000000))
    {
        Player_work.flags_0 &= ~2;
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_20(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x40);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_script_nop_4d20(void)
{
}

void st06_event_13_script_1_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        Player_work.value_448 = 0x82;
        MojiTaskExec2(0, 2);
    }
    if (!(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1F)
    {
        MojiTaskExec2(0, 7);
    }
    if (wp->frame_10 == 0x29)
    {
        Player_work.value_448 = 0x2D;
    }
    if (wp->frame_10 >= 0x34)
    {
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        Sce_slot_open(st06_event_13_slots);
        wp->child_24->variant_3    = 0;
        wp->child_24->u_E.b.byte_E = 0;
        wp->child_24->u_C.b.byte_D = 1;
        wp->child_24->rotation.y   = 0x800;
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        wp->child_24->value_44.half[0] = 0x140;
        wp->child_24->u_E.b.byte_E     = 2;
        wp->child_24->u_C.b.byte_D     = 1;
        wp->child_24->routine_0        = 2;
    }
    if (wp->frame_10 == 0x5B)
    {
        wp->child_24->value_44.half[0] = 0;
    }
    if (wp->frame_10 >= 0x5B && !(Moji_flag & 0x08000000))
    {
        STAGE_PL.pos_438.x               = 0x329;
        STAGE_PL.pos_438.y               = -0x301;
        STAGE_PL.pos_438.z               = 0x498;
        STAGE_PL.fixed_428.x             = 0x3290000;
        STAGE_PL.fixed_428.y             = 0xFCFF0000;
        STAGE_PL.fixed_428.z             = 0x4980000;
        STAGE_PL.value_442               = 0x4F6;
        STAGE_PL.value_448               = 0x30;
        wp->child_24->position.x         = 0x2CE;
        wp->child_24->position.y         = -0x301;
        wp->child_24->position.z         = 0x4C0;
        wp->child_24->position_fixed.v.x = 0x2CE0000;
        wp->child_24->position_fixed.v.y = 0xFCFF0000;
        wp->child_24->position_fixed.v.z = 0x4C00000;
        wp->child_24->rotation.y         = 0xCF6;
        wp->child_24->u_E.b.byte_E       = 0;
        wp->child_24->u_C.b.byte_D       = 1;
        wp->child_24->value_44.half[0]   = 0;
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x1F)
    {
        child               = wp->child_24;
        child->u_E.b.byte_E = 8;
        child               = wp->child_24;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 8);
    }
    if ((wp->frame_10 >= 0x33) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1F)
    {
        Player_work.value_448 = 0x32;
        MojiTaskExec2(0, 9);
    }
    if (wp->frame_10 >= 0x33 && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_7(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1F)
    {
        wp->child_24->u_E.b.byte_E = 0x12;
        wp->child_24->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0xA);
    }
    if (wp->frame_10 >= 0x33 && !(Moji_flag & 0x08000000))
    {
        STAGE_PL.pos_438.x               = 0x269;
        STAGE_PL.pos_438.y               = -0x301;
        STAGE_PL.pos_438.z               = 0x382;
        STAGE_PL.fixed_428.x             = 0x2690000;
        STAGE_PL.fixed_428.y             = 0xFCFF0000;
        STAGE_PL.fixed_428.z             = 0x3820000;
        STAGE_PL.value_442               = 0x800;
        STAGE_PL.value_448               = 0xC;
        wp->child_24->position.x         = 0x1A1;
        wp->child_24->position.y         = -0x301;
        wp->child_24->position.z         = 0x385;
        wp->child_24->position_fixed.v.x = 0x1A10000;
        wp->child_24->position_fixed.v.y = 0xFCFF0000;
        wp->child_24->position_fixed.v.z = 0x3850000;
        wp->child_24->rotation.y         = 0x800;
        wp->child_24->u_E.b.byte_E       = 1;
        wp->child_24->u_C.b.byte_D       = 1;
        Sce_script_next();
    }
}

void st06_event_13_script_1_step_8(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        wp->child_24->value_44.half[0] = 0x40;
    }
    STAGE_PL.fixed_428.z += 0x50000;
    STAGE_PL.pos_438.z = STAGE_PL.fixed_428.z >> 16;
    if (wp->frame_10 == 0x96)
    {
        Room_entry_mode     = 1;
        Room_entry_stage    = 6;
        Room_entry_room     = 4;
        Room_entry_fade_out = 0xA;
        Room_entry_flags    = 0;
        Room_entry_fade_in  = 0xFF;
        wp->reserved09[2]   = 1;
        wp->reserved09[1]   = 0;
        Sce_script_next();
    }
}

void st06_script_nop_52e8(void)
{
}

void st06_event_13_script_1_step_10(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -0x4E;
        STAGE_PL.pos_438.y   = -1;
        STAGE_PL.pos_438.z   = -0x51;
        STAGE_PL.fixed_428.x = 0xFFB20000;
        STAGE_PL.fixed_428.y = 0xFFFF0000;
        STAGE_PL.fixed_428.z = 0xFFAF0000;
        STAGE_PL.value_442   = 0x800;
        STAGE_PL.value_448   = 0x30;
        Sce_slot_open(&st06_event_13_slots[0]);
        wp->child_24->variant_3          = 0;
        wp->child_24->position.x         = 0x51;
        wp->child_24->position.y         = -1;
        wp->child_24->position.z         = -0x51;
        wp->child_24->position_fixed.v.x = 0x510000;
        wp->child_24->position_fixed.v.y = 0xFFFF0000;
        wp->child_24->position_fixed.v.z = 0xFFAF0000;
        wp->child_24->rotation.y         = 0x800;
        wp->child_24->u_E.b.byte_E       = 0;
        wp->child_24->u_C.b.byte_D       = 1;
        wp->child_24->value_44.half[0]   = 0;
        Sce_slot_open(&st06_event_13_slots[1]);
        Sce_slot_open(&st06_event_13_slots[2]);
        Sce_slot_open(&st06_event_13_slots[3]);
        wp->child_28->rotation.y       = 0;
        wp->child_28->value_44.half[0] = 0;
        wp->child_2C->rotation.y       = 0;
        wp->child_2C->value_44.half[0] = 0;
        wp->child_30->rotation.y       = 0x800;
        wp->child_30->value_44.half[0] = 0;
    }
}

// From here to st06_nop_5c34: a copy of steps 10-20 of st06_event_13_script_0 (13-15 with
// other messages) that no table uses.
void st06_nop_54a0(void)
{
}

void st06_event_13_script_0_step_10_54a8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_28;
    if (child->routine_0 == 1)
    {
        child->routine_0        = 2;
        wp->child_2C->routine_0 = 2;
        wp->child_30->routine_0 = 2;
    }
    if (wp->frame_10 == 0x3D)
    {
        Sce_script_next();
        STAGE_PL_OBJ->flags_0 &= ~2;
        wp->child_24->flags_0 &= ~2;
    }
}

void st06_event_13_script_0_step_11_5548(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x1F)
    {
        child               = wp->child_28;
        child->u_E.b.byte_E = 8;
        child               = wp->child_28;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x37);
    }
    if ((wp->frame_10 >= 0x33) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_12_55d0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 1)
    {
        child = wp->child_24;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_24;
        child->u_E.b.byte_E = 8;
        child               = wp->child_24;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x38);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_13_5680(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 1)
    {
        Player_work.flags_0 |= 2;
    }
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x41);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_14_5730(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_28;
        child->u_E.b.byte_E = 8;
        child               = wp->child_28;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x42);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_15_57b8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x43);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_16_5840(STAGE_ROOM *wp)
{
    uint16 *spin;

    if (wp->frame_10 == 0x10)
    {
        Sound_call(0x18C, 0, 0);
    }
    if (wp->frame_10 == 0x1F)
    {
        Sound_call(0x18D, 0, 0);
        wp->child_30->u_E.b.byte_E = 8;
        wp->child_30->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3C);
        wp->child_24->u_E.b.byte_E = 1;
        wp->child_24->u_C.b.byte_D = 1;
        Player_work.value_448      = 0xC;
    }
    if (wp->frame_10 >= 0x20 && wp->frame_10 < 0x3F)
    {
        spin = &STAGE_PL.value_442;
        *spin += 0x40;
        wp->child_24->rotation.y -= 0x40;
    }
    if (wp->frame_10 == 0x3F)
    {
        wp->child_24->u_E.b.byte_E = 0;
        wp->child_24->u_C.b.byte_D = 1;
        Player_work.value_448      = 0x30;
    }
    if ((wp->frame_10 >= 0x4A) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_17_59a0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x10)
    {
        wp->child_30->u_E.b.byte_E            = 1;
        wp->child_30->u_C.b.byte_D            = 1;
        wp->child_30->value_44.words.fraction = 0x3C;
        MojiTaskExec2(0, 0x3DU);
    }
    if (wp->frame_10 >= 0x56)
    {
        wp->child_30->u_E.b.byte_E            = 0;
        wp->child_30->u_C.b.byte_D            = 1;
        wp->child_30->value_44.words.fraction = 0;
    }
    if ((wp->frame_10 >= 0x57) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_18_5a68(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3EU);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_19_5af0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x10)
    {
        wp->child_28->u_E.b.byte_E = 8;
        wp->child_28->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (wp->frame_10 >= 0x20 && !(Moji_flag & 0x08000000))
    {
        Player_work.flags_0 &= ~2;
        Sce_script_next();
    }
}

void st06_event_13_script_0_step_20_5b8c(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0x10)
    {
        child               = wp->child_2C;
        child->u_E.b.byte_E = 8;
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        MojiTaskExec2(0, 0x40);
    }
    if ((wp->frame_10 >= 0x20) && !(Moji_flag & 0x08000000))
    {
        Sce_script_next();
    }
}

// Not referenced.
void st06_script_next(void)
{
    Sce_script_next();
}

void st06_nop_5c34(void)
{
}

void st06_event_13_step_0(STAGE_ROOM *wp)
{
    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x629))
    {
        Sce_camera_work.cmd_C0 = st06_event_13_camera_1;
        wp->tbl_A4             = st06_event_13_script_1;
        Sce_flag_select(0x2E1);
    }
    else
    {
        Sce_camera_work.cmd_C0 = st06_event_13_camera_0;
        wp->tbl_A4             = st06_event_13_script_0;
    }
    wp->reserved09[2] = 0;
    wp->reserved09[1] = 0;
    wp->timer_C       = 0;
    wp->reserved09[2] = 0;
    wp->reserved09[1] = 0;
    Sce_flag_on(0x52C);
}

void st06_event_step_call_5ce0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st06_event_13_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    ST06_ENTRY *entry;
    STCOM_FIXED_VECTOR unused; // unused: reserves the frame's 16 extra bytes

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            Fade_start(2);
            st06_event_13_step_0(wp);
            wp->routine_4++;
            pl->flags_0 |= 3;
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0   = 3;
                pl->routine_1   = 1;
                pl->value_448   = 0x30;
                pl->pos_438.x   = 0x200;
                pl->pos_438.y   = -0x301;
                pl->pos_438.z   = 0x2E8;
                pl->fixed_428.x = 0x2000000;
                pl->fixed_428.y = 0xFCFF0000;
                pl->fixed_428.z = 0x2E80000;
                pl->value_440   = 0;
                pl->value_442   = 0x800;
                pl->value_444   = 0;
                pl->flags_bd |= 0x10;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 3:
            Pl_demo_pad[0] = 0;
            pl->flags_bd |= 0x20;
            wp->reserved09[1] = 1;
            Sce_script_next();
            wp->routine_4++;
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 4:
            if (wp->reserved09[2] != 0)
            {
                wp->routine_4++;
                break;
            }
            if (Sce_skip_check() != 0 && wp->reserved09[1] == 1)
            {
                Moji_task_kill(0);
                Cd_subcmd(0, 1, 0);
                wp->routine_4 = 0xC;
            }
            st06_event_step_call_5ce0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 5:
            if (Room_entry_mode_A[0] == 2)
            {
                Close_EM_WORK(wp->child_24);
                wp->routine_4++;
                Room_entry_mode_A[0]++;
            }
            st06_event_step_call_5ce0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 6:
            if (Room_entry_mode == 0)
            {
                Fade_start(2);
                Sce_camera_start(0, 0, 0);
                wp->routine_4++;
                Sce_script_next();
            }
            st06_event_step_call_5ce0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 7:
            wp->routine_4++;
            Sce_script_next();
            break;
        case 8:
            if (Fade_busy == 0)
            {
                wp->reserved09[1] = 1;
                wp->routine_4++;
                Sce_script_next();
            }
            st06_event_step_call_5ce0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 9:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
                break;
            }
            if (Sce_skip_check() != 0 && wp->reserved09[1] == 1)
            {
                Moji_task_kill(0);
                Cd_subcmd(0, 1, 0);
                wp->routine_4 = 0x10;
            }
            st06_event_step_call_5ce0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 10:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 11:
            if (!(Moji_flag & 0x08000000))
            {
                Player_work.flags_0 |= 2;
                Player_control_on(&Player_work);
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->child_24->variant_3 = wp->child_30->variant_3 = 1;
                wp->child_24->routine_0 = wp->child_30->routine_0 = 0;
                wp->child_24->u_C.b.byte_C                        = 0x46;
                wp->child_30->u_C.b.byte_C                        = 0x47;
                wp->child_24->position.x                          = 0x6F;
                wp->child_24->position.z -= 0x14;
                wp->child_30->position.x += 0xA;
                wp->child_30->position.z = -0x13D;
                Close_EM_WORK(wp->child_28);
                Close_EM_WORK(wp->child_2C);
                Close_EM_WORK(wp->child_30);
                Sce_slot_open(&st06_em_pair_spawn_2c[0]);
                Sce_slot_open(&st06_em_pair_spawn_2c[1]);
                Sce_flag_on(0x2C);
                Sce_flag_off(0x7E0);
                Sce_no_advance();
                wp->flags_0 = 0;
            }
            break;
        case 12:
            entry            = &Room_entry;
            Room_entry_mode  = 1;
            Room_entry_stage = 6;
            if (Sce_flag_test(0x629) != 0)
            {
                Room_entry_room = 4;
            }
            else
            {
                Room_entry_room = 1;
            }
            entry->fade_out = 9;
            entry->flags15  = 0;
            entry->fade_in  = 0xFF;
            wp->routine_4++;
            break;
        case 13:
            if (Room_entry_mode_A[0] == 2)
            {
                Close_EM_WORK(wp->child_24);
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_4++;
                Room_entry_mode_A[0]++;
            }
            break;
        case 14:
            if (Room_entry_mode == 0)
            {
                pl->pos_438.x        = -0x4E;
                pl->position.x       = -0x4E;
                pl->pos_438.y        = -1;
                pl->position.y       = -1;
                pl->pos_438.z        = -0x51;
                pl->position.z       = -0x51;
                pl->fixed_428.x      = 0xFFB20000;
                pl->position_fixed.x = 0xFFB20000;
                pl->fixed_428.y      = 0xFFFF0000;
                pl->position_fixed.y = 0xFFFF0000;
                pl->fixed_428.z      = 0xFFAF0000;
                pl->position_fixed.z = 0xFFAF0000;
                pl->value_442        = 0x800;
                pl->rotation.y       = 0x800;
                pl->value_448        = 0x30;
                Player_work.flags_0 |= 2;
                Sce_slot_open(&st06_event_13_slots[0]);
                wp->child_24->position.x         = 0x6F;
                wp->child_24->position.y         = -1;
                wp->child_24->position.z         = -0x65;
                wp->child_24->position_fixed.v.x = 0x6F0000;
                wp->child_24->position_fixed.v.y = 0xFFFF0000;
                wp->child_24->position_fixed.v.z = 0xFF9B0000;
                wp->child_24->rotation.y         = 0;
                wp->child_24->u_E.b.byte_E       = 0;
                wp->child_24->u_C.b.byte_D       = 1;
                wp->child_24->value_44.half[0]   = 0;
                Sce_slot_open(&st06_event_13_slots[4]);
                Sce_slot_open(&st06_event_13_slots[5]);
                Sce_slot_open(&st06_event_13_slots[3]);
                wp->child_24->variant_3 = wp->child_30->variant_3 = 1;
                wp->child_30->position.x += 0xA;
                wp->child_30->position.z = -0x13D;
                wp->child_24->routine_0 = wp->child_30->routine_0 = 0;
                wp->child_24->u_C.b.byte_C                        = 0x46;
                wp->child_30->u_C.b.byte_C                        = 0x47;
                wp->child_28->rotation.y                          = 0;
                wp->child_28->value_44.half[0]                    = 0;
                wp->child_2C->rotation.y                          = 0;
                wp->child_2C->value_44.half[0]                    = 0;
                wp->child_30->rotation.y                          = 0x800;
                wp->child_30->value_44.half[0]                    = 0;
                Fade_start(1);
                wp->routine_4++;
            }
            break;
        case 15:
            if (Fade_busy == 0)
            {
                Sce_flag_on(0x2C);
                Player_control_on(&Player_work);
                Close_EM_WORK(wp->child_34);
                Close_EM_WORK(wp->child_38);
                Close_EM_WORK(wp->child_30);
                Sce_slot_open(&st06_em_pair_spawn_2c[0]);
                Sce_slot_open(&st06_em_pair_spawn_2c[1]);
                Sce_flag_off(0x7E0);
                Sce_no_advance();
                wp->flags_0 = 0;
            }
            break;
        case 16:
            Player_work.flags_0 |= 2;
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            wp->child_24->position.x         = 0x6F;
            wp->child_24->position.y         = -1;
            wp->child_24->position.z         = -0x65;
            wp->child_24->position_fixed.v.x = 0x6F0000;
            wp->child_24->position_fixed.v.y = 0xFFFF0000;
            wp->child_24->position_fixed.v.z = 0xFF9B0000;
            wp->child_24->rotation.y         = 0;
            wp->child_24->u_E.b.byte_E       = 0;
            wp->child_24->u_C.b.byte_D       = 1;
            wp->child_24->value_44.half[0]   = 0;
            wp->child_24->variant_3 = wp->child_30->variant_3 = 1;
            wp->child_30->position.x += 0xA;
            wp->child_30->position.z = -0x13D;
            Close_EM_WORK(wp->child_28);
            Close_EM_WORK(wp->child_2C);
            Close_EM_WORK(wp->child_30);
            Sce_slot_open(&st06_em_pair_spawn_2c[0]);
            Sce_slot_open(&st06_em_pair_spawn_2c[1]);
            wp->child_24->routine_0 = wp->child_30->routine_0 = 0;
            wp->child_24->u_C.b.byte_C                        = 0x46;
            wp->child_30->u_C.b.byte_C                        = 0x47;
            wp->child_30->rotation.y                          = 0x800;
            wp->child_30->value_44.half[0]                    = 0;
            Sce_flag_on(0x2C);
            Player_control_on(&Player_work);
            Close_EM_WORK(wp->child_28);
            Close_EM_WORK(wp->child_2C);
            Close_EM_WORK(wp->child_30);
            Sce_flag_off(0x7E0);
            Sce_no_advance();
            wp->flags_0 = 0;
            break;
    }
}

void st06_event_1a_pl_pose_0(STAGE_PL_SCRIPT *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    switch (wp->routine_D)
    {
        case 0:
            wp->value_448 = 0x30;
            wp->routine_D++;
            break;
        case 1:
            if (scene->u_8.byte[1] == 1)
            {
                wp->routine_D++;
            }
            break;
        case 2:
            wp->value_448 = 0xC;
            wp->timer_E   = 0;
            wp->routine_D++;
            break;
        case 3:
            wp->timer_E++;
            wp->fixed_428.z += 0x50000;
            if (wp->timer_E == 0x3C)
            {
                wp->routine_D++;
            }
            break;
        case 4:
            wp->value_442 = 0x700;
            wp->value_448 = 0x30;
            wp->fixed_428.x += 0x64;
            wp->routine_D++;
            break;
        case 5:
            if (scene->u_8.byte[1] == 5)
            {
                wp->value_442 = 0x800;
                wp->routine_D++;
            }
            break;
        case 6:
            break;
    }
}

void st06_event_1a_pl_update(STAGE_PL_SCRIPT *wp)
{
    st06_event_1a_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st06_event_1a_script_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.fixed_428.z = -450 << 16;
        STAGE_PL.fixed_428.x = 0;
        STAGE_PL.fixed_428.y = 0;
        STAGE_PL.value_442   = 0x800;
    }
}

void st06_script_nop_67bc(void)
{
}

void st06_script_nop_67c4(void)
{
}

void st06_event_1a_step_0(STAGE_ROOM *wp)
{
    STAGE_SPAWNED *obj;
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st06_event_1a_camera;
    wp->tbl_A4             = st06_event_1a_script;
    for (i = 0; i < 2; i++)
    {
        // One-pass block preserves retail's register allocation and scheduling.
        do
        {
            obj = Sce_slot_open(st06_event_1a_slots[i]);
        } while (0);
        obj->flags_6 &= ~0x20;
    }
    Player_work.routine_0 = 3;
    Player_work.routine_1 = 1;
    STAGE_PL.value_C      = 0;
}

void st06_event_step_call_687c(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st06_event_1a_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                st06_event_1a_step_0(wp);
                Sce_camera_script_exec();
                wp->routine_4++;
            }
            break;
        case 1:
        case 2:
            wp->routine_4++;
            break;
        case 3:
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_4++;
            }
            if (Sce_skip_check() != 0)
            {
                wp->routine_4 = 10;
            }
            // fall through
        case 4:
            st06_event_step_call_687c((STAGE_ROOM_WORK *)wp);
            st06_event_1a_pl_update((STAGE_PL_SCRIPT *)&Player_work);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 4)
            {
                wp->routine_4 = 11;
            }
            break;
        case 10:
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
            Camera_work.mode_4 = 1;
            Camera_reset();
            Sce_flag_on(0x52B);
            wp->routine_4++;
            break;
        case 11:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            Camera_return_set2();
            Room_work.routine_5 = 1;
            wp->flags_0         = 0;
            Sce_light_add(0x16);
            Sce_no_advance();
            break;
    }
}

void st06_entry_set_6a44(sint16 arg0, sint16 arg1, sint16 arg2, sint16 arg3)
{
    Room_entry_mode     = 1;
    Room_entry_stage    = 6;
    Room_entry_fade_out = 0xA;
    Room_entry_room     = 0;
    Room_entry_dest_x   = arg0;
    Room_entry_dest_y   = arg1;
    Room_entry_dest_z   = arg2;
    Room_entry_rot      = arg3;
    Room_entry_flags    = 0;
    Room_entry_fade_in  = 2;
}

void st06_event_1b_step_0(STAGE_ROOM *wp)
{
    STAGE_ACTOR *slot;
    sint32 i;

    if (Player_control_off(&Player_work))
    {
        for (i = 0, slot = Em_work_tbl; i < 16; i++, slot++)
        {
            if (slot->flags_0 != 0 && slot->kind_2 == 5)
            {
                break;
            }
        }
        wp->child_24        = (STAGE_OBJ *)slot;
        STAGE_GAME.value_78 = 1;
        STAGE_GAME.value_79 = 6;
        STAGE_GAME.value_7A = 0;
        STAGE_PL.flags_bd   = (STAGE_PL.flags_bd | 0x20) & ~0x40;
        Sce_flag_on(0x318);
        Sce_flag_on(0x319);
        Sce_flag_on(0x31A);
        st06_event_1b_cam_moved = 0;
        wp->routine_5           = 0;
        wp->routine_6           = 0;
        wp->routine_7           = 0;
        wp->routine_4++;
    }
}

void st06_event_1b_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_CAM *cam;
    STAGE_OBJ *obj;
    STAGE_OBJ *piece;
    STCOM_FIXED_VECTOR vec;
    STCOM_SVECTOR *pos;
    STCOM_SVECTOR *target;
    sint32 i;
    sint16 turn;

    pl  = &STAGE_PL;
    cam = &Sce_camera_work;
    obj = wp->child_24;
    switch (wp->routine_5)
    {
        case 0:
            MojiTaskExec2(0, 0x15);
            wp->routine_5++;
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                vec.x = obj->position.x;
                vec.y = obj->position.y - 0x80;
                vec.z = obj->position.z - 0x102;
                Camera_move_set(&vec, 0, 0, 0);
                st06_event_1b_cam_moved = 1;
                wp->routine_5++;
            }
            break;
        case 2:
            if (Camera_moving() == 0)
            {
                obj->u_E.b.byte_E = 8;
                obj->u_C.b.byte_D = 1;
                MojiTaskExec2(0, 0x16);
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                st06_entry_set_6a44(0x200, -0x300, 0x9E1, 0);
                wp->routine_5++;
            }
            break;
        case 4:
            if (Room_entry_mode_A[0] == 2)
            {
                Room_entry_mode_A[0]++;
                Camera_return_set();
                st06_event_1b_cam_moved = 0;
                wp->routine_5++;
            }
            break;
        case 5:
            if (Room_entry_mode == 0)
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0            = 1;
                    obj->kind_2             = 5;
                    obj->value_4            = 5;
                    obj->position.x         = 0x2C2;
                    obj->position.y         = -0x301;
                    obj->position.z         = 0x7D0;
                    obj->variant_3          = 0;
                    obj->u_E.b.byte_E       = 0;
                    obj->rotation.y         = 0x800;
                    obj->position_fixed.v.x = obj->position.x << 16;
                    obj->position_fixed.v.y = obj->position.y << 16;
                    obj->position_fixed.v.z = obj->position.z << 16;
                    wp->child_24            = obj;
                }
                Sce_camera_start(0, 0, 0);
                cam->pos_10 = obj->position.x << 16;
                cam->pos_14 = (obj->position.y - 0x84) << 16;
                cam->pos_18 = (obj->position.z + 0x120) << 16;
                cam->rot_40 = 0x8000000;
                cam->rot_44 = 0;
                cam->rot_48 = 0xFFE00000;
                wp->routine_5++;
            }
            break;
        case 6:
            if (Fade_busy == 0)
            {
                obj->u_E.b.byte_E = 8;
                obj->u_C.b.byte_D = 1;
                MojiTaskExec2(0, 0x6C);
                wp->routine_5++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                cam->pos_10 = 0x9300000;
                cam->pos_14 = 0xF8EB0000;
                cam->pos_18 = 0x6DB0000;
                cam->rot_40 = 0x6100000;
                cam->rot_44 = 0x1540000;
                cam->rot_48 = 0xFFE00000;
                for (i = 0; i < 2; i++)
                {
                    piece = Open_SHL_WORK();
                    if (piece != NULL)
                    {
                        piece->position.x         = 0x1DDF + i * 0x35C;
                        piece->flags_0            = 1;
                        piece->kind_2             = 0x29;
                        piece->position.y         = -0x301;
                        piece->position.z         = -0x3E8;
                        piece->rotation.y         = 0x400;
                        piece->value_44.half[0]   = 0x500;
                        piece->position_fixed.v.x = piece->position.x << 16;
                        piece->position_fixed.v.y = piece->position.y << 16;
                        piece->position_fixed.v.z = piece->position.z << 16;
                        (&wp->child_28)[i]        = piece;
                    }
                }
                obj->u_E.b.byte_E = 0;
                obj->u_C.b.byte_D = 1;
                Sound_call(0x18E, 1, 0);
                wp->routine_5++;
            }
            break;
        case 8:
            if (wp->child_28->position.x < 0xBB8)
            {
                cam->pos_10   = 0x2FA0000;
                cam->pos_14   = 0xFC720000;
                cam->pos_18   = 0x8C60000;
                cam->rot_40   = 0x8D00000;
                cam->rot_44   = 0x340000;
                cam->rot_48   = 0xFFE00000;
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                pl->pos_438.x   = obj->position.x - 0x64;
                pl->pos_438.y   = pl->position.y;
                pl->pos_438.z   = obj->position.z + 0x64;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->value_440   = 0;
                pl->value_442   = Calc_degree2(&pl->pos_438, &obj->position);
                pl->value_444   = 0;
                pl->value_448   = 0x30;
                Sound_call(0x18F, 1, 0);
                wp->child_24->rotation.y = 0;
                wp->routine_5++;
            }
            break;
        case 9:
            pos    = &obj->position;
            target = &wp->child_28->position;
            Muku(pos, target, obj->rotation.y, 0x40);
            if (obj->rotation.y < 0x200)
            {
                turn = Muku(pos, target, obj->rotation.y, 0x40);
                if (turn > 0)
                {
                    obj->rotation.y += turn;
                }
            }
            else
            {
                MojiTaskExec2(0, 0x6D);
                wp->routine_5++;
            }
            break;
        case 10:
            if (!(Moji_flag & 0x08000000))
            {
                wp->frame_10 = 0x10;
                wp->routine_5++;
            }
            break;
        case 11:
            if (wp->frame_10 != 0)
            {
                wp->frame_10--;
                cam->pos_10 += 880640.0;
                cam->pos_18 += -802816.0;
                cam->rot_40 += 3223552.0;
                cam->rot_44 += 0x20000;
            }
            turn = Muku(&obj->position, &pl->position, obj->rotation.y, 0x40);
            obj->rotation.y += turn;
            if (wp->frame_10 == 0 && turn == 0)
            {
                MojiTaskExec2(0, 0x6E);
                pl->value_448 = 0x32;
                wp->routine_5++;
            }
            break;
        case 12:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0x6F);
                obj->u_E.b.byte_E = 8;
                obj->u_C.b.byte_D = 1;
                wp->routine_5++;
            }
            break;
        case 13:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0x70);
                pl->value_448 = 0x32;
                wp->routine_5++;
            }
            break;
        case 14:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0x71);
                obj->u_E.b.byte_E = 8;
                obj->u_C.b.byte_D = 1;
                wp->routine_5++;
            }
            break;
        case 15:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0x72);
                pl->value_448 = 0x32;
                wp->routine_5++;
            }
            break;
        case 16:
            if (!(Moji_flag & 0x08000000))
            {
                pl->value_448 = 0xD;
                wp->frame_10  = 0x10;
                wp->routine_5++;
            }
            break;
        case 17:
            if (wp->frame_10 != 0)
            {
                wp->frame_10--;
                pl->value_442 += 0x80;
            }
            else
            {
                pl->value_448 = 1;
                wp->frame_10  = 0x1E;
                wp->routine_5++;
            }
            break;
        case 18:
            if (wp->frame_10 != 0)
            {
                wp->frame_10--;
                pl->flags_bd |= 0x10;
                pl->pos_438.x -= 0x14;
                pl->pos_438.z += 0x14;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
            }
            else
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() != 0 && Room_entry_mode == 0 && Fade_busy == 0 && wp->routine_4 == 1)
    {
        Moji_task_kill(0);
        Cd_subcmd(0, 1, 0);
        wp->routine_5 = 0;
        wp->routine_4++;
    }
}

void st06_event_1b_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            st06_entry_set_6a44(0x1A9, -0x301, 0x1940, 0x800);
            wp->routine_5++;
            break;
        case 1:
            if (Room_entry_mode_A[0] == 2)
            {
                if (st06_event_1b_cam_moved != 0)
                {
                    Camera_return_set();
                }
                Room_entry_mode_A[0]++;
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->flags_0 = 0;
            }
            break;
    }
}

void st06_event_1b_run(STAGE_ROOM *wp)
{
    st06_event_1b_tbl[wp->routine_4](wp);
}

void st06_event_59_script_step_0(ST06_OBJ *wp)
{
    if (wp->value_10 == 0)
    {
        Sce_flag_off(wp->value_6 + 0x243);
        MojiTaskExec2(0, 0x49);
    }
    if (!(Moji_flag & 0x08000000))
    {
        Fade_start(9);
        wp->routine_2 = 0;
        Sce_script_next();
    }
}

void st06_event_59_script_step_1(ST06_OBJ *wp)
{
    if (Fade_busy == 0)
    {
        Sce_slot_open(&st06_event_59_slots[wp->value_6]);
        STAGE_PL.pos_438.x   = st06_event_59_pl_starts[wp->value_6].x;
        STAGE_PL.pos_438.y   = st06_event_59_pl_starts[wp->value_6].y;
        STAGE_PL.pos_438.z   = st06_event_59_pl_starts[wp->value_6].z;
        STAGE_PL.fixed_428.x = st06_event_59_pl_starts[wp->value_6].x << 16;
        STAGE_PL.fixed_428.y = st06_event_59_pl_starts[wp->value_6].y << 16;
        STAGE_PL.fixed_428.z = st06_event_59_pl_starts[wp->value_6].z << 16;
        STAGE_PL.value_442   = st06_event_59_pl_starts[wp->value_6].angle;
        wp->value_7          = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_work.cmd_C0 = st06_event_59_camera_tbl[wp->value_6];
        Fade_start(1);
        Sce_script_next();
    }
}

void st06_event_59_script_step_2(STAGE_OBJ *wp)
{
    if (Fade_busy == 0)
    {
        wp->routine_2 = 1;
        Sce_script_next();
    }
}

void st06_event_59_script_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        MojiTaskExec2(0, 0x4A);
        (&wp->child_24)[wp->routine_6]->u_E.b.byte_E = 8;
        (&wp->child_24)[wp->routine_6]->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x3D)
    {
        Sce_script_next();
    }
}

void st06_event_59_script_step_4(STAGE_OBJ *wp)
{
    if (!(Moji_flag & 0x08000000) && (wp->value_10 >= 0xB6))
    {
        Sce_script_next();
    }
}

void st06_event_59_script_step_5(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        if ((sint8)st06_event_59_flag_index() != -1)
        {
            MojiTaskExec2(0, 0x4B);
            (&wp->child_24)[wp->routine_6]->u_E.b.byte_E = 8;
            (&wp->child_24)[wp->routine_6]->u_C.b.byte_D = 1;
        }
        else
        {
            Fade_start(9);
            wp->reserved09[1] = 0;
            wp->routine_4     = 4;
        }
    }
    else if (!(Moji_flag & 0x08000000))
    {
        Fade_start(9);
        wp->reserved09[1] = 0;
        Sce_script_next();
    }
}

void st06_event_59_script_step_6(STAGE_ROOM *wp)
{
    if (Fade_busy == 0)
    {
        Close_EM_WORK((&wp->child_24)[wp->routine_6]);
        wp->routine_6 = st06_event_59_flag_index();
        Sce_slot_open(&st06_event_59_slots[wp->routine_6]);
        STAGE_PL.pos_438.x   = st06_event_59_pl_starts[wp->routine_6].x;
        STAGE_PL.pos_438.y   = st06_event_59_pl_starts[wp->routine_6].y;
        STAGE_PL.pos_438.z   = st06_event_59_pl_starts[wp->routine_6].z;
        STAGE_PL.fixed_428.x = st06_event_59_pl_starts[wp->routine_6].x << 16;
        STAGE_PL.fixed_428.y = st06_event_59_pl_starts[wp->routine_6].y << 16;
        STAGE_PL.fixed_428.z = st06_event_59_pl_starts[wp->routine_6].z << 16;
        STAGE_PL.value_442   = st06_event_59_pl_starts[wp->routine_6].angle;
        Sce_script_timer_clear();
        Sce_camera_start(0, 0, 0);
        Sce_camera_work.cmd_C0 = st06_event_59_camera_tbl[wp->routine_6];
        Fade_start(1);
        wp->routine_4     = 3;
        wp->routine_8     = 1;
        wp->frame_10      = 0;
        wp->reserved09[0] = 0;
        wp->tbl_A4        = st06_event_59_script_loop;
        Sce_flag_off(wp->routine_6 + 0x243);
    }
}

void st06_nop_7ae8(void)
{
}

void st06_event_59_step_0(STAGE_ROOM *wp)
{
    wp->tbl_A4        = st06_event_59_script;
    wp->reserved09[2] = 0;
    wp->reserved09[1] = 0;
    wp->timer_C       = 0;
    wp->routine_7     = 0;
    wp->reserved09[1] = 0; // stored twice in retail
    Obj_work_flag_change(0x56, 5);
    wp->routine_6 = st06_event_59_flag_index();
    st06_event_59_flag_mask(wp);
}

void st06_event_step_call_7b54(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st06_event_59_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            st06_event_59_step_0(wp);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(pl))
            {
                Player_work.routine_0 = 3;
                Player_work.routine_1 = 0;
                pl->value_448         = 0x30;
                wp->routine_4++;
                Fade_start(1);
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 3:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
            }
            else if (Sce_skip_check() && wp->reserved09[1] == 1 && Fade_busy == 0)
            {
                Moji_task_kill(0);
                Fade_start(9);
                wp->routine_4++;
            }
            else
            {
                st06_event_step_call_7b54((STAGE_ROOM_WORK *)wp);
                if (wp->routine_7 != 0)
                {
                    Sce_camera_script_exec();
                }
                Sce_script_update();
            }
            break;
        case 4:
            if (Fade_busy == 0)
            {
                Sce_flag_off(0x243);
                Sce_flag_off(0x244);
                Sce_flag_off(0x245);
                Fade_start(1);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_4++;
                Close_EM_WORK((&wp->child_24)[wp->routine_6]);
                Obj_work_flag_change(0x56, 0xA);
                st06_event_59_step_4(wp);
                Camera_reset();
            }
            break;
        case 5:
            if (Fade_busy == 0)
            {
                Player_control_on(&Player_work);
                wp->flags_0 = 0;
            }
            break;
    }
}

sint32 st06_event_59_flag_index(void)
{
    if (Sce_flag_test(0x243) != 0)
    {
        return 0;
    }
    if (Sce_flag_test(0x244) != 0)
    {
        return 1;
    }
    if (Sce_flag_test(0x245) != 0)
    {
        return 2;
    }
    return -1;
}

void st06_event_59_flag_mask(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x243) != 0)
    {
        wp->routine_5 |= 1;
    }
    if (Sce_flag_test(0x244) != 0)
    {
        wp->routine_5 |= 2;
    }
    if (Sce_flag_test(0x245) != 0)
    {
        wp->routine_5 |= 4;
    }
}

void st06_event_59_step_4(STAGE_ROOM *wp)
{
    if (wp->routine_5 & 1)
    {
        Sce_light_add((sint32)st06_event_59_light_0);
    }
    if (wp->routine_5 & 2)
    {
        Sce_light_add((sint32)st06_event_59_light_1);
    }
    if (wp->routine_5 & 4)
    {
        Sce_light_add((sint32)st06_event_59_light_2);
    }
}

void st06_script_nop_7f1c(void)
{
}

void st06_event_62_pl_pose_0(ST06_PL_SCRIPT *wp)
{
    ST06_SCENE *scene;

    scene = (ST06_SCENE *)&Scene_work;
    switch (wp->routine_D)
    {
        case 0:
            wp->pos_438.x   = 0x206;
            wp->pos_438.y   = -0x301;
            wp->pos_438.z   = 0x90F;
            wp->value_448   = 0x30;
            wp->value_440   = 0;
            wp->value_442   = 0;
            wp->value_444   = 0;
            wp->target_184  = NULL;
            wp->fixed_428.x = wp->pos_438.x << 16;
            wp->fixed_428.y = wp->pos_438.y << 16;
            wp->fixed_428.z = wp->pos_438.z << 16;
            wp->routine_D++;
            break;
        case 1:
            if (scene->flag_9 == 1)
            {
                wp->routine_D++;
            }
            break;
        case 2:
            MojiTaskExec2(0, 0x13);
            wp->value_448 = 0x32;
            wp->routine_D++;
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Cd_xa_seek_id(0x70003);
                wp->timer_E = 0xA;
                wp->routine_D++;
            }
            break;
        case 4:
            if (--wp->timer_E == 0)
            {
                Sce_script_next();
                wp->routine_D++;
            }
            break;
    }
}

void st06_event_62_pl_update(STAGE_PL_SCRIPT *wp)
{
    st06_event_62_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st06_event_62_step_0(STAGE_ROOM *wp)
{
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st06_event_62_camera;
    wp->tbl_A4             = st06_event_62_script;
    Sce_slot_open(&st06_event_62_slots[0]);
    Sce_slot_open(&st06_event_62_slots[1]);
    Sce_slot_open(&st06_event_62_slots[2]);
    Sce_slot_open(&st06_event_62_slots[3]);
    Player_work.routine_0 = 3;
    Player_work.routine_1 = 0;
    Player_work.value_C   = 0;
}

void st06_event_step_call_8170(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st06_event_62_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                st06_event_62_step_0(wp);
                Sce_camera_script_exec();
                wp->routine_4++;
            }
            break;
        case 1:
            if (*(uint8 *)wp->tbl_A4 == 0xFF)
            {
                wp->routine_4++;
            }
            if (Sce_skip_check())
            {
                wp->routine_4 = 0xA;
            }
            // fall through
        case 2:
            st06_event_step_call_8170((STAGE_ROOM_WORK *)wp);
            st06_event_62_pl_update((STAGE_PL_SCRIPT *)&Player_work);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 2)
            {
                wp->routine_4 = 0xB;
            }
            break;
        case 10:
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
            Draw_dist_far();
            wp->routine_4++;
            Close_EM_WORK(wp->child_24);
            Close_EM_WORK(wp->child_28);
            break;
        case 11:
            Close_EM_WORK(wp->child_2C);
            Close_EM_WORK(wp->child_30);
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            Camera_reset();
            wp->flags_0 = 0;
            D_800989FC  = 0;
            break;
    }
}
