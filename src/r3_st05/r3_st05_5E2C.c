#include "common.h"
#include "st05.h"

#ifdef __wasm32__
void st05_w5a4_09_05_open(void);
#endif

// Ends scene object `index`: the one-object form of stcom36_objs_end.
void st05_obj_end(sint8 index)
{
    STAGE_SPAWNED *obj;

    if (stcom36_obj_bits & (0x80000000 >> index))
    {
        obj = stcom36_E2_0000[index];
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
        stcom36_obj_bits &= ~(0x80000000 >> index);
    }
}

// Same code as st05_obj_end.
void st05_event_0e_obj_end(sint8 index)
{
    STAGE_SPAWNED *obj;

    if (stcom36_obj_bits & (0x80000000 >> index))
    {
        obj = stcom36_E2_0000[index];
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
        stcom36_obj_bits &= ~(0x80000000 >> index);
    }
}

void st05_event_task_set(uint8 index, uint8 kind)
{
    STAGE_REC *rec;

    rec           = &st05_event_task_tbl[index];
    rec->active_0 = 1;
    rec->value_2  = 0;
    rec->value_3  = 0;
    rec->func_4   = st05_event_task_func_tbl[kind];
}

void st05_event_task_stop(uint8 index)
{
    st05_event_task_tbl[index].active_0 = 0;
}

void st05_event_task_clear(void)
{
    STAGE_REC *rec;
    sint32 i;

    for (i = 0, rec = st05_event_task_tbl; i < 8; i++)
    {
        rec->active_0 = 0;
        rec->index_1  = i;
        rec->value_2  = 0;
        rec->value_3  = 0;
        rec++;
    }
    rec->active_0 = 0;
}

void st05_event_50_run(STAGE_ROOM *wp)
{
    STAGE_CAM *cam;
    sint32 angle;

    cam = &Sce_camera_work;
    switch (wp->routine_4)
    {
        case 0:
            Sce_flag_on(0x7E0);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(&Player_work) != 0)
            {
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 1;
                STAGE_PL.pos_438.x   = 0x400;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.pos_438.z   = 0x1D1F;
                STAGE_PL.fixed_428.x = 0x4000000;
                STAGE_PL.fixed_428.y = 0xFFFF0000;
                STAGE_PL.fixed_428.z = 0x1D1F0000;
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_y = 0;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.demo_seq_no = 0;
                STAGE_PL.flags_bd |= 0x10;
                Sce_camera_start(0, 0, 0);
                cam->rot_40 = (STAGE_PL.rotation.y + 0x800) << 16;
                angle       = (uint16)STAGE_PL.rotation.y;
                angle += 0x800;
                angle &= 0xFFF;
                cam->pos_10 = STAGE_PL.fixed_428.x - rsin(angle) * 0x3840;
                cam->pos_18 = STAGE_PL.fixed_428.z - rcos(angle) * 0x3840;
                cam->rot_44 = 0x800000;
                cam->rot_48 = 0x2000000;
                cam->pos_14 = STAGE_PL.fixed_428.y - 0x2BC0000;
                wp->routine_4++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 3:
            MojiTaskExec2(0, 0x2F);
            wp->routine_4++;
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0x31);
                wp->routine_4++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                Player_control_on(&Player_work);
                D_80137E78 = rand() % 24;
                wp->routine_4++;
            }
            break;
        case 6:
            cam->rot_40 = (Player_work.rotation.y + 0x800) << 16;
            angle       = (uint16)Player_work.rotation.y;
            angle += 0x800;
            angle &= 0xFFF;
            cam->pos_10 = Player_work.position_fixed.x - rsin(angle) * 0x3840;
            cam->pos_18 = Player_work.position_fixed.z - rcos(angle) * 0x3840;
            cam->pos_14 = Player_work.position_fixed.y - 0x2BC0000;
            break;
        case 7:
            if (Player_control_off(&Player_work) != 0)
            {
                MojiTaskExec2(0, 0x35);
                wp->routine_4++;
            }
            break;
        case 8:
            if (!(Moji_flag & 0x08000000))
            {
                Room_entry_mode     = 1;
                Room_entry_stage    = 8;
                Room_entry_room     = 2;
                Room_entry_dest_x   = -0x21;
                Room_entry_dest_y   = -0x41;
                Room_entry_dest_z   = 0x20F;
                Room_entry_rot      = 0x800;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xA;
                Room_entry_fade_in  = 2;
                wp->routine_4++;
            }
            break;
        case 9:
            if (Room_entry_mode_A[0] == 2)
            {
                Room_entry_mode_A[0]++;
                Sce_flag_off(0x7E0);
                Sce_flag_off(0x208);
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->flags_0 = 0;
            }
            break;
    }
}

void st05_obj_nop(void)
{
}

void st05_nop(void)
{
}

void st05_event_52_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st05_event_52_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Fade_start(0xA);
            wp->routine_4++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 2:
            Room_entry_mode     = 2;
            Room_entry_stage    = 0xF;
            Room_entry_room     = 1;
            Room_entry_dest_x   = -0x40;
            Room_entry_dest_y   = -1;
            Room_entry_dest_z   = 0xD0;
            Room_entry_rot      = 0x400;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 2;
            wp->flags_0         = 0;
            break;
    }
}

void st05_event_58_script_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        MojiTaskExec2(0, 0x78);
    }
    if (!(Moji_flag & 0x08000000))
    {
        Fade_start(9);
        wp->work_A = 0;
        Sce_script_next();
    }
}

void st05_event_58_script_step_1(STAGE_ROOM *wp)
{
    if (Fade_busy == 0)
    {
        Sce_slot_open(st05_event_58_slots);
        STAGE_PL.pos_438.x   = -0x100;
        STAGE_PL.pos_438.y   = -1;
        STAGE_PL.pos_438.z   = 0xB00;
        STAGE_PL.fixed_428.x = 0xFF000000;
        STAGE_PL.fixed_428.y = 0xFFFF0000;
        STAGE_PL.fixed_428.z = 0x0B000000;
        STAGE_PL.rot_saved_y = 0x200;
        wp->routine_7        = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_work.cmd_C0 = st05_event_58_camera;
        Fade_start(1);
        Sce_script_next();
    }
}

void st05_event_58_script_step_2(STAGE_ROOM *wp)
{
    if (Fade_busy == 0)
    {
        wp->work_A = 1;
        Sce_script_next();
    }
}

void st05_event_58_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 1)
    {
        MojiTaskExec2(0, 0x79);
        child               = wp->child_24;
        child->u_E.b.byte_E = 8;
        child               = wp->child_24;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x3D)
    {
        Sce_script_next();
    }
}

void st05_event_58_script_step_4(STAGE_ROOM *wp)
{
    if (!(Moji_flag & 0x08000000) && (wp->frame_10 >= 0xB6))
    {
        Fade_start(9);
        wp->work_A = 0;
        Sce_script_next();
    }
}

void st05_nop_689c(void)
{
}

void st05_event_58_step_0(STAGE_ROOM *wp)
{
    wp->script_A4 = st05_event_58_script;
    wp->work_B    = 0;
    wp->work_A    = 0;
    wp->timer_C   = 0;
    wp->routine_7 = 0;
    wp->work_A    = 0; // stored twice in retail
    Obj_work_flag_change(0x56, 5);
    Sce_flag_off(0x246);
}

void st05_event_58_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st05_event_58_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            st05_event_58_step_0(wp);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(pl))
            {
                STAGE_PL.routine_0 = 3;
                STAGE_PL.routine_1 = 0;
                pl->demo_seq_no    = 0x30;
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
            if (wp->cut_no_8 == 0xFF)
            {
                goto next;
            }
            if (Sce_skip_check() && wp->work_A == 1 && Fade_busy == 0)
            {
                Moji_task_kill(0);
                Fade_start(9);
            next:
                wp->routine_4++;
                break;
            }
            st05_event_58_step_call((STAGE_ROOM_WORK *)wp);
            if (wp->routine_7 != 0)
            {
                Sce_camera_script_exec();
            }
            Sce_script_update();
            break;
        case 4:
            if (Fade_busy == 0)
            {
                Fade_start(1);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_4++;
                Close_EM_WORK(wp->child_24);
                Obj_work_flag_change(0x56, 0xA);
                Sce_light_add(0xF);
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

#ifdef __wasm32__
void st05_room_map_obj_swap(void);
#endif

// Locks the exits for Game_work.sce_no and resets the room script's routines.
void st05_room_reset(void)
{
    Sce_exit_lock_list(st05_exit_lock_ids, st05_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    if (STAGE_GAME_SCE_NO == 0)
    {
        if (Sce_flag_test(1))
        {
            Sce_exit_lock_list(st05_exit_lock_ids, st05_exit_lock_tbl[13]);
        }
        else if (Sce_flag_test(2))
        {
            Sce_exit_lock_list(st05_exit_lock_ids, st05_exit_lock_tbl[12]);
        }
    }
    if ((uint8)(STAGE_GAME_SCE_NO - 9) < 2 && Game_work.area_no == 0)
    {
        st05_room_map_obj_swap();
    }
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st05_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        if (STAGE_GAME_SCE_NO != 0xB)
        {
            st05_first_script_tbl[Game_work.area_no](&Room_work);
        }
        else
        {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF))
    {
        st05_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st05_room0_script_0(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (st05_w50_32_open() != 0)
            {
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x208))
            {
                Sce_event_start(0x50);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(2))
            {
                stcom36_objs_open(2);
                if (Sce_flag_test(1))
                {
                    st05_obj_end(1);
                    st05_obj_end(2);
                    wp->routine_4 = 0xFF;
                }
                else
                {
                    st05_w5a4_09_05_open();
                    wp->routine_4 = 1;
                }
            }
            else if (Sce_flag_test(5))
            {
                stcom36_objs_open(1);
                wp->routine_4 = 0xFF;
            }
            else
            {
                Sce_event_start(0xC);
                STAGE_SCENE_BYTE(4) = 0;
                wp->routine_4       = 0xFF;
            }
            break;
        case 1:
            if (Sce_flag_test(0x641) || Sce_flag_test(0x642))
            {
                Sce_event_start(5);
                Sce_flag_on(1);
                Sce_exit_lock_list(st05_exit_lock_ids, st05_room0_exit_locks);
                wp->routine_4 = 0xFF;
                st05_obj_end(1);
                st05_obj_end(2);
            }
            break;
        case 2:
            break;
    }
}

void st05_room1_script_0(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Map_obj_model_swap(Scr_cell_get(&st05_room1_cell_pos), 0xB0E00);
            if (Sce_flag_test(0x59))
            {
                wp->routine_4 = 5;
            }
            else if (Sce_flag_test(9))
            {
                wp->routine_4 = 3;
            }
            else
            {
                Sce_event_start(0xE);
                Sce_exit_lock_list(st05_exit_lock_ids, st05_room1_exit_locks_0);
                Scene_work.routine_4 = 1;
                st05_em32_open();
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x611))
            {
                Sce_event_start(0xE);
                Scene_work.routine_4 = 2;
                wp->routine_4++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x620))
            {
                Sce_flag_on(0x621);
                Sce_event_start(6);
                wp->routine_4++;
            }
            break;
        case 3:
            Sce_exit_lock_list(st05_exit_lock_ids, st05_room1_exit_locks_0);
            wp->routine_4++;
            break;
        case 4:
            if (Sce_flag_test(0x660))
            {
                Sce_flag_on(0x59);
                Sce_event_start(7);
                wp->routine_4++;
            }
            break;
        case 5:
            stcom36_objs_open(6);
            Sce_exit_lock_list(st05_exit_lock_ids, st05_room1_exit_locks_1);
            wp->routine_4 = 0xFF;
            break;
        case 0xFF:
            break;
    }
}

void st05_room_objs_open_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(7);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(8);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(3);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_7_and_18(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(7);
        stcom36_objs_open(0x18);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(9);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(7);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_b_script_2(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xB);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(9);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(7);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_b_script_3(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xB);
        wp->routine_4 = 0xFF;
    }
}

void st05_script_nop_729c(void)
{
}

void st05_room0_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0xA);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(8);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xC);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_5(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(10);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(8);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_c_and_19(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xC);
        stcom36_objs_open(0x19);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_6(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0xD);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(0);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_e_and_19(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xE);
        stcom36_objs_open(0x19);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_7(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0xD);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(0);
            }
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_e(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0xE);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0xF);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(0);
            }
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211))
        {
            st05_obj_end(5);
            st05_obj_end(6);
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x10);
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_1a_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1A);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0x11);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(0);
            }
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211))
        {
            st05_obj_end(5);
            st05_obj_end(6);
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_12(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x12);
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_1a_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1A);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_10(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (st05_w50_32_open() == 0)
        {
            stcom36_objs_open(0x13);
            if (Scr_cell_attr(st05_room0_cell_pos) == 0x100)
            {
                st05_obj_end(0);
            }
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211))
        {
            st05_obj_end(5);
            st05_obj_end(6);
        }
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_14(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x14);
        wp->routine_4 = 0xFF;
    }
}

void st05_room_objs_open_1b(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x1B);
        wp->routine_4 = 0xFF;
    }
}

void st05_room0_script_11(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        stcom36_objs_open(0x15);
        if (Sce_flag_test(0x234))
        {
            st05_obj_end(5);
            st05_obj_end(7);
        }
        else
        {
            st05_obj_end(4);
            st05_obj_end(6);
        }
        Sce_flag_on(0x6F);
        wp->routine_4 = 0xFF;
    }
}

sint32 st05_room0_first_script(STAGE_ROOM *wp)
{
    ST05_OBJ *obj;

    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x200) != 0)
            {
                break;
            }
            if (Sce_flag_test(0x204) != 0 && Sce_flag_test(0x206) == 0)
            {
                Sce_slot_open_keep(st05_room0_slots_2);
                Sce_slot_open_keep(&st05_room0_slots_3[STAGE_FRAME & 3]);
                Sce_slot_open_keep(&st05_room0_slots_4[(STAGE_FRAME & 0x30) >> 4]);
                stcom36_objs_open(0x16);
                Sce_flag_on(0x7E0);
                wp->routine_4 = 0xFE;
                return 1;
            }
            if (Sce_flag_test(0x212) != 0 && Sce_flag_test(0x213) == 0)
            {
                obj            = Sce_slot_open_keep(&st05_room0_slots_1[0]);
                obj->u_B8.part = Sce_slot_open_keep(&st05_room0_slots_1[1]);
                stcom36_objs_open(0x17);
                Sce_flag_on(0x235);
                Sce_flag_on(0x7E0);
                wp->routine_4 = 0xA;
                return 1;
            }
            if (Sce_flag_test(0x209) != 0 && Sce_flag_test(0x211) == 0)
            {
                Sce_slot_open_keep(&st05_room0_slots_0[0]);
                if (Sce_flag_test(0x20D) != 0)
                {
                    Sce_slot_open_keep(&st05_room0_slots_0[1]);
                }
                wp->routine_4 = 0xFF;
                break;
            }
            if (Sce_flag_test(0x246) != 0 && Sce_flag_test(0x200) == 0 && STAGE_GAME.sce_no < 0xB)
            {
                Sce_event_start(0x58);
                return 1;
            }
            break;
        case 0xA:
            if (Sce_flag_test(0x679) != 0)
            {
                if (Moji_flag & 0x08000000)
                {
                    return 1;
                }
                if (!(Moji_flag & 0xFF))
                {
                    Sce_flag_off(0x7E0);
                    Sce_flag_off(0x235);
                    Sce_flag_on(0x24A);
                    Sce_flag_on(0x213);
                    Sce_flag_on(0x214);
                    Sce_flag_select(0x2E4);
                    Sce_light_add(6);
                    STAGE_GAME.warp_flag = 1;
                }
                else
                {
                    Sce_flag_off(0x679);
                    return 1;
                }
            }
            else
            {
                if (Sce_flag_test(0x213) == 0)
                {
                    return 1;
                }
                Sce_event_start(0x52);
            }
            wp->routine_4 = 0xFE;
            return 1;
        case 0xFE:
            return 1;
        case 0xFF:
            Sce_flag_on(0x1FF);
            break;
    }
    wp->routine_4 = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st05_room1_first_script(STAGE_ROOM *wp)
{
    wp->routine_4 = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

void st05_em32_open(void)
{
    STAGE_OBJ *op;
    sint8 i;

    for (i = 0; i < 2; i++)
    {
        op = Open_EM_WORK();
        if (op != NULL)
        {
            op->flags_0      = 1;
            op->kind_2       = 0x32;
            op->value_4      = 0;
            op->variant_3    = 0;
            op->u_C.b.byte_C = i;
        }
    }
}

uint8 st05_w50_32_open(void)
{
    STAGE_50 *slot;

    if (!Sce_flag_test(0x200))
    {
        return 0;
    }
    slot = Open_WORK_50();
    if (slot != NULL)
    {
        slot->flags_0 = 1;
        slot->kind_2  = 0x32;
    }
    return 1;
}

void st05_room_map_obj_swap(void)
{
    STCOM_SVECTOR pos = {-0x100, 0, 0x1B00, 0};

    Map_obj_model_swap(Scr_cell_get(&pos), 0x80100000);
}

// An enemy (EM slot) that carries a bomb (SHL kind 6) above its head: it wanders, turns away
// from the player while unarmed, closes in and throws the bomb or leaps at the player, and can
// hide in the ground and pop up to throw (actions in st05_bomber_action_tbl). Built like
// stcom15's enemy (same work slot); in room 5 it runs another object's routine instead.
void st05_bomber_move(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    if (STCOM_STAGE_ROOM == 5)
    {
        stcom01_move((ST05_ACTOR_B *)wp);
        return;
    }
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st05_bomber_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if ((wp->flags_0 & 2) && !(ctl->flags_0 & 0x20))
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 2))
    {
        ctl->pos_C = wp->position;
        ctl->pos_C.y -= 0x28;
        Set_Atari(&ctl->pos_C, 0x28, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                  ctl->power_8 | 0x4000000,
                  0x800000, 0x80);
    }
    ctl->hit_14 = 0;
}

void st05_bomber_init(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint16 life;

    ctl = &wp->ctl;
    wp->flags_0 |= 2;
    if ((wp->variant_3 & 0xF0) != 0x50)
    {
        wp->rotation.x = 0;
        wp->rotation.z = 0;
        wp->rotation.y = (wp->timer_C << 9) & 0xE00;
    }
    *(uint32 *)&wp->turn_64 = 0;
    wp->timer_C &= 0xF0;
    Model_work_init(wp, NULL);
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    ctl->flags_0             = 0xE;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->power_8 = 0;
    ctl->hit_14              = 0;
    ctl->value_18            = 0;
    Search_Player_Init(ctl->track_24, 0, -0x60);
    ctl->range_34    = 0x7FFFFFFF;
    life             = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78       = 0;
    wp->life_6E      = life;
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    if ((wp->variant_3 & 0xF0) != 0x50)
    {
        wp->position.y       = Scr_height_check(wp);
        wp->position_fixed.y = wp->position.y << 16;
    }
    wp->routine_0 = 1;
    switch (wp->variant_3 & 0xF0)
    {
        case 0:
            wp->routine_1 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 0x10:
            wp->routine_1 = 0xE;
            EM_Char_Set(wp, 1, 0);
            break;
        case 0x20:
            wp->routine_1 = 0xD;
            EM_Char_Set(wp, 0xC, 0);
            break;
        case 0x30:
            wp->routine_1 = 0x10;
            wp->flags_0 &= ~2;
            ctl->flags_0 = (ctl->flags_0 & ~6) | 0x20;
            EM_Char_Set(wp, 0xA, 0);
            break;
        case 0x40:
            wp->routine_1 = 0xF;
            wp->value_D   = 0;
            wp->flags_0 &= ~2;
            ctl->flags_0 = (ctl->flags_0 & ~6) | 0x20;
            EM_Char_Set(wp, 0, 0);
            break;
        case 0x50:
            wp->routine_1 = 0xB;
            EM_Char_Set(wp, 0x25, 0);
            break;
    }
    *(uint16 *)&wp->routine_2 = 0;
    wp->variant_3 &= 0xF;
    if (wp->timer_C != 0)
    {
        ctl->other_38 = (ST05_HELD *)Open_SHL_WORK();
        if (ctl->other_38 != NULL)
        {
            ctl->other_38->flags_0          = 1;
            ctl->other_38->kind_2           = 6;
            ctl->other_38->variant_3        = 0x80;
            ctl->other_38->position.x       = wp->position.x;
            ctl->other_38->position.y       = wp->position.y - 0x64;
            ctl->other_38->position.z       = wp->position.z;
            ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
            ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
            ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
            ctl->other_38->routine_0        = 4;
            ctl->other_38->value_9C         = 0x20;
            ctl->other_38->value_A0         = 0x10;
        }
    }
    wp->scale.v.pad = 0x4210;
}

void st05_bomber_main(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;

    ctl = &wp->ctl;
    if (ctl->flags_0 & 4)
    {
        st05_bomber_damage(wp);
    }
    st05_bomber_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 8:
                Close_EM_WORK(wp);
                break;
            case 5:
            case 6:
            case 7:
                if (wp->variant_3 < 2 && wp->timer_C == 0)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1 = 2;
                }
                break;
            case 9:
            case 10:
            case 11:
                if (wp->life_6E > 0)
                {
                    wp->spin_66   = 0x80;
                    wp->routine_1 = 5;
                }
                else
                {
                    ctl->flags_0 &= ~4;
                    wp->routine_1 = 8;
                }
                break;
            case 13:
            case 14:
                if (wp->value_D != 0)
                {
                    wp->value_D--;
                    break;
                }
                // fall through
            default:
                if (ctl->flags_0 & 0x10)
                {
                    if (wp->variant_3 < 2 && wp->timer_C == 0)
                    {
                        wp->routine_1 = 3;
                    }
                    else
                    {
                        wp->routine_1 = 2;
                    }
                }
                else if (wp->variant_3 & 1)
                {
                    wp->routine_1 = 0;
                }
                else
                {
                    wp->routine_1 = 1;
                    st05_bomber_walk_choose(wp);
                }
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (wp->timer_C != 0)
    {
        ctl->other_38->position.x       = wp->position.x;
        ctl->other_38->position.y       = wp->position.y - 0x64;
        ctl->other_38->position.z       = wp->position.z;
        ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
        ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
        ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
}

void st05_bomber_close(ST05_OBJ *wp)
{
    if (wp->u_C.b.byte_C != 0)
    {
        wp->value_380->routine_0 = 0;
    }
    Close_EM_WORK(wp);
}

void st05_bomber_dying(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    ST05_SPARK *ep;
    sint16 i;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->ctl.timer_4 = 0x40;
            wp->accel_4C.y  = 0x40;
            wp->ctl.blink_6 = 0;
            wp->timer_C     = 0;
            wp->anim_AC     = 0;
            wp->accel_4C.x  = 0x30;
            wp->ctl.flags_0 &= ~2;
            for (i = 0; i < 6; i++)
            {
                ep = Open_EFFECT_WORK();
                if (ep == NULL)
                {
                    break;
                }
                ep->flags_0 = 3;
                ep->kind_2  = 0x83;
                ep->x_1C    = wp->joint_180[i].x;
                ep->y_1E    = wp->joint_180[i].y;
                ep->z_20    = wp->joint_180[i].z;
            }
            wp->value_FB  = -1;
            wp->value_103 = -1;
            wp->value_107 = -1;
            wp->hide_10B  = -1;
            wp->hide_10F  = -1;
            Obj_item_drop(wp, wp->joint_180);
            // fall through
        case 1:
            t            = (uint16)ctl->timer_4 - 1;
            ctl->timer_4 = t;
            if ((sint16)t <= 0)
            {
                wp->routine_2 = 2;
            }
            else
            {
                wp->velocity.v.y = ((uint16)wp->accel_4C.x - t) * 2;
            }
            // fall through
        case 2:
            wp->flags_0 |= 2;
            ctl->blink_6 = (ctl->blink_6 + 1) & 3;
            if (wp->life_6E <= 0 && ctl->blink_6 == 0)
            {
                wp->flags_0 &= ~2;
            }
            Obj_pos_set(wp, 0, wp->velocity.v.y << 4, 0);
            wp->position.y -= 0x34;
            wp->position_fixed.y = wp->position.y << 16;
            if (Scr_collision_check(wp) & 0x1000)
            {
                if (++wp->routine_3 == 3)
                {
                    ctl->timer_4  = 0x16;
                    wp->routine_2 = 3;
                }
                else
                {
                    wp->routine_2 = 1;
                    wp->flags_0 |= 2;
                    wp->accel_4C.x >>= 1;
                    wp->accel_4C.y >>= 1;
                    ctl->timer_4 = wp->accel_4C.y;
                }
            }
            wp->position.y += 0x34;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 3:
            wp->flags_0 ^= 2;
            if (--wp->ctl.timer_4 < 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

void st05_bomber_wait(ST05_ACTOR *wp)
{
    ST05_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 0x78;
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st05_bomber_walk(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.timer_4 = 0x5A;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                break;
            }
            wp->rotation.y = (wp->rotation.y + wp->spin_66) & 0xFFF;
            Obj_pos_set(wp, 0x30, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st05_bomber_dash(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0xA;
            wp->ctl.timer_4 = 0xF;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                break;
            }
            Obj_pos_set(wp, 0x80, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st05_bomber_approach(ST05_VILLAGER *wp)
{
    STCOM_PL_WORK *pl;
    ST05_VILLAGER_CTL *ctl;
    sint16 turn;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->velocity.v.x = 8;
            wp->spin_66      = 0x10;
            if (wp->timer_C != 0)
            {
                ctl->range_34 = 0x80000;
                wp->anim_AC   = 9;
            }
            else
            {
                ctl->range_34 = 0x8000;
                wp->anim_AC   = 2;
            }
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                ctl->flags_0 |= 1;
                break;
            }
            if (Angle_range_check(&pl->position_fixed, pl->rotation.y, 0x800, &wp->position_fixed,
                                  wp->rotation.y, 0x400))
            {
                wp->spin_66               = 0x80;
                wp->routine_1             = 5;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            turn = Muku(&wp->position, &pl->position, wp->rotation.y, wp->spin_66);
            if (STCOM_ABS(turn) < 0x10 && wp->dist_80 < ctl->range_34)
            {
                if (wp->timer_C != 0)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 7;
                }
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x * 16, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st05_bomber_chase(ST05_VILLAGER *wp)
{
    STCOM_PL_WORK *pl;
    ST05_VILLAGER_CTL *ctl;
    sint16 turn;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->velocity.v.x = 0xC;
            wp->spin_66      = 0x18;
            wp->anim_AC      = 9;
            if (wp->timer_C != 0)
            {
                ctl->range_34 = 0x80000;
            }
            else
            {
                ctl->range_34 = 0x8000;
            }
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                ctl->flags_0 |= 1;
                break;
            }
            turn = Muku(&wp->position, &pl->position, wp->rotation.y, wp->spin_66);
            turn = STCOM_ABS(turn);
            if (turn < 0x10 && wp->dist_80 < ctl->range_34)
            {
                if (wp->timer_C != 0)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 7;
                }
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&pl->position, &wp->position, wp->rotation.y, wp->spin_66)) &
                0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x << 4, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            else if (!(ctl->random_2 & 0x1FF))
            {
                wp->routine_1             = 0xA;
                *(uint16 *)&wp->routine_2 = 0;
            }
            break;
    }
}

void st05_bomber_spin(ST05_ACTOR *wp)
{
    ST05_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.value_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            else
            {
                wp->rotation.y = (wp->rotation.y + wp->spin_66) & 0xFFF;
            }
            break;
    }
}

void st05_bomber_turn(ST05_ACTOR *wp)
{
    ST05_ACTOR_CTL *ctl;
    sint32 turn;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC     = 1;
            wp->routine_2   = 1;
            wp->ctl.value_8 = 0;
            // fall through
        case 1:
            if (wp->variant_3 < 2 && wp->timer_C == 0)
            {
                turn = Muku(&STAGE_PL.position, &wp->position, wp->rotation.y, wp->spin_66);
            }
            else
            {
                turn = Muku(&wp->position, &STAGE_PL.position, wp->rotation.y, wp->spin_66);
            }
            if ((sint16)turn == 0)
            {
                ctl->flags_0 |= 1;
            }
            else
            {
                wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            }
            break;
    }
}

void st05_bomber_throw(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 15;
            wp->anim_AC     = 0x30;
            wp->routine_2   = 1;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->other_38->routine_0 = 0;
            ctl->other_38->turn_64   = wp->rotation.y;
            ctl->other_38->value_9C  = 0x20;
            ctl->other_38->value_A0  = 0x10;
            wp->timer_C              = 0;
            ctl->timer_4             = 8;
            wp->routine_2            = 2;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st05_bomber_leap(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    if (wp->ctl.hit_14 & 0x2000000)
    {
        wp->ctl.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4  = 0xF;
            wp->anim_AC   = 0x15;
            wp->routine_2 = 1;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2    = 2;
            wp->anim_AC      = 0x18;
            wp->velocity.v.x = 0xF;
            ctl->timer_4     = 0xF;
            ctl->power_8     = Em_param_tbl[wp->kind_2]->life_A[0];
            // fall through
        case 2:
            ctl->timer_4--;
            if (ctl->hit_14 & 0x2000000)
            {
                wp->velocity.v.x = 0;
            }
            t                = 8 - (uint16)ctl->timer_4;
            wp->velocity.v.y = t * 4;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if (hit & 0x1000)
                {
                    ctl->timer_4  = 0xF;
                    ctl->power_8  = 0;
                    wp->anim_AC   = 0x17;
                    wp->routine_2 = 3;
                }
            }
            break;
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 4;
                ctl->timer_4  = 0x12;
                wp->anim_AC   = 0x23;
            }
            else if (wp->velocity.v.x != 0)
            {
                wp->velocity.v.x--;
            }
            Obj_pos_set(wp, wp->velocity.v.x << 4, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            break;
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st05_bomber_flinch(ST05_ACTOR *wp)
{
    ST05_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 10;
            wp->routine_2   = 1;
            wp->anim_AC     = 0x20;
            wp->ctl.value_8 = 0;
            wp->frame_110   = 7;
            wp->ctl.flags_0 &= ~8;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->timer_4  = 10;
                wp->anim_AC   = 8;
                wp->frame_110 = 6;
            }
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st05_bomber_knock_fwd(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.power_8  = 0;
            wp->ctl.timer_4  = 4;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x21;
            wp->velocity.v.x = 0xD;
            wp->velocity.v.y = -0x18;
            wp->mesh_110     = 7;
            wp->ctl.flags_0 &= ~8;
            wp->rotation.y &= 0xFFF;
            if (wp->timer_C != 0)
            {
                wp->ctl.other_38->routine_0 = 0;
                wp->ctl.other_38->turn_64   = wp->rotation.y;
                wp->ctl.other_38->value_9C  = 0x20;
                wp->ctl.other_38->value_A0  = 0x10;
                wp->timer_C                 = 0;
            }
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                if (ctl->timer_4 < 2)
                {
                    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
                    Scr_collision_check(wp);
                }
                break;
            }
            ctl->timer_4  = 7;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x22;
            // fall through
        case 2:
            t = (uint16)ctl->timer_4;
            t--;
            ctl->timer_4     = t;
            wp->velocity.v.y = (4 - t) * 8;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if ((hit & 0x1000) && ctl->timer_4 <= 0)
                {
                    ctl->timer_4  = 0x12;
                    wp->routine_2 = 3;
                    wp->anim_AC   = 0x23;
                }
            }
            break;
        case 3:
            if (--wp->ctl.timer_4 < 0)
            {
                wp->ctl.flags_0 |= 1;
                wp->mesh_110 = 6;
                wp->ctl.flags_0 |= 8;
            }
            break;
    }
    wp->flags_0 |= 2;
    ctl->blink_6 = (ctl->blink_6 + 1) & 3;
    if (wp->life_6E <= 0 && ctl->blink_6 == 0)
    {
        wp->flags_0 &= ~2;
    }
}

void st05_bomber_knock_back(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4 = 4;
            ctl->blink_6 = 0;
            ctl->power_8 = 0;
            ctl->flags_0 &= ~8;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x25;
            wp->velocity.v.x = -0xB;
            wp->velocity.v.y = -0x18;
            wp->mesh_110     = 7;
            wp->rotation.y &= 0xFFF;
            if (wp->timer_C != 0)
            {
                ctl->other_38->routine_0 = 0;
                ctl->other_38->turn_64   = (wp->rotation.y + 0x800) & 0xFFF;
                ctl->other_38->value_9C  = 0x20;
                ctl->other_38->value_A0  = 0x10;
                wp->timer_C              = 0;
            }
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                if (ctl->timer_4 < 2)
                {
                    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
                    Scr_collision_check(wp);
                }
                break;
            }
            ctl->timer_4  = 0xB;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x26;
            // fall through
        case 2:
            t = (uint16)ctl->timer_4;
            t--;
            ctl->timer_4     = t;
            wp->velocity.v.y = (8 - t) * 8;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if ((hit & 0x1000) && ctl->timer_4 <= 0)
                {
                    ctl->timer_4  = 0x26;
                    wp->routine_2 = 3;
                    wp->anim_AC   = 0x27;
                }
            }
            break;
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 0x11;
            wp->routine_2 = 4;
            wp->anim_AC   = 0x28;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                wp->mesh_110  = 6;
                ctl->flags_0 |= 8;
            }
            break;
    }
    wp->flags_0 |= 2;
    ctl->blink_6 = (ctl->blink_6 + 1) & 3;
    if (wp->life_6E <= 0 && ctl->blink_6 == 0)
    {
        wp->flags_0 &= ~2;
    }
}

void st05_bomber_fall(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4     = 5;
            ctl->power_8     = 0;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x10;
            wp->velocity.v.x = 8;
            wp->velocity.v.y = -0xE;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 0xE;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            // fall through
        case 2:
            t            = (uint16)ctl->timer_4 - 1;
            ctl->timer_4 = t;
            if ((sint16)t < 0)
            {
                wp->routine_2    = 3;
                wp->velocity.v.x = 0;
            }
            else
            {
                wp->velocity.v.y = (7 - t) * 2;
            }
            // fall through
        case 3:
            if (wp->routine_2 == 3)
            {
                t = (uint16)ctl->timer_4;
                t--;
                ctl->timer_4     = t;
                wp->velocity.v.y = (7 - t) * 2;
            }
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if (hit & 0x1000)
                {
                    if (!(ctl->random_2 & 0xF))
                    {
                        ctl->timer_4  = 0xE;
                        wp->routine_2 = 4;
                        wp->anim_AC += 3;
                        if (wp->timer_C != 0)
                        {
                            ctl->other_38->routine_0 = 0;
                            ctl->other_38->turn_64   = (wp->rotation.y + 0x800) & 0xFFF;
                            ctl->other_38->value_9C  = 0x20;
                            ctl->other_38->value_A0  = 0x10;
                            wp->timer_C              = 0;
                        }
                        wp->mesh_110 = 7;
                    }
                    else
                    {
                        ctl->timer_4  = 7;
                        wp->routine_2 = 5;
                        wp->anim_AC += 2;
                    }
                }
            }
            break;
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->mesh_110  = 6;
            ctl->timer_4  = 0x26;
            wp->routine_2 = 5;
            wp->anim_AC   = 0x28;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st05_bomber_idle(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 14;
            wp->routine_2   = 1;
            wp->ctl.power_8 = 0;
            wp->anim_AC     = 0xC;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = (ctl->random_2 & 0x1F) + 8;
            wp->routine_2 = 2;
            wp->anim_AC   = 0xD;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 7;
            wp->routine_2 = 3;
            wp->anim_AC   = 0xE;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
    if (ctl->flags_0 & 0x10)
    {
        wp->value_D = 0;
        ctl->flags_0 |= 1;
    }
}

void st05_bomber_hidden(uint8 *arg0)
{
    *arg0 &= 0xFD;
}

void st05_bomber_pop(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            break;
        case 1:
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            wp->flags_0 |= 2;
            ctl->timer_4 = 8;
            ctl->power_8 = 0;
            wp->hide_10B = -1;
            wp->hide_10F = -1;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 3;
                wp->anim_AC   = 0xA;
            }
            else
            {
                wp->position.y -= 4;
            }
            break;
        case 3:
            break;
        case 4:
            wp->routine_2 = 5;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 6;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
            }
            break;
    }
}

void st05_bomber_pop_throw(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->value_D      = 0;
            wp->ctl.other_38 = (ST05_HELD *)Open_SHL_WORK();
            if (wp->ctl.other_38 == NULL)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                break;
            }
            wp->ctl.other_38->flags_0   = 1;
            wp->ctl.other_38->routine_0 = 4;
            wp->ctl.other_38->kind_2    = 6;
            wp->ctl.other_38->variant_3 = 0x80;
            wp->anim_AC                 = 0x30;
            wp->ctl.timer_4             = 0xF;
            wp->routine_2               = 1;
            wp->ctl.power_8             = 0;
            wp->hide_10B                = -1;
            wp->hide_10F                = -1;
            wp->flags_0 |= 2;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                        wp->rotation.y, 0x40)) &
                                 0xFFF;
                wp->position.y -= 4;
                wp->position_fixed.y            = wp->position.y << 16;
                ctl->other_38->position.x       = wp->position.x;
                ctl->other_38->position.y       = wp->position.y - 0x64;
                ctl->other_38->position.z       = wp->position.z;
                ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
                ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
                ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
                break;
            }
            ctl->other_38->routine_0 = 0;
            ctl->other_38->turn_64   = wp->rotation.y;
            ctl->other_38->value_9C  = 0x18;
            ctl->other_38->value_A0  = 8;
            wp->timer_C              = 0;
            ctl->timer_4             = 8;
            wp->routine_2            = 2;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
                wp->position_fixed.y = wp->position.y << 16;
            }
            break;
    }
}

void st05_bomber_pop_pass(ST05_VILLAGER *wp)
{
    ST05_VILLAGER *held;
    ST05_VILLAGER_CTL *ctl;

    held = (ST05_VILLAGER *)Mixer_key;
    ctl  = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0x30;
            wp->hide_10B    = -1;
            wp->hide_10F    = -1;
            wp->ctl.timer_4 = 0xF;
            wp->value_D     = 0;
            wp->ctl.power_8 = 0;
            wp->flags_0 |= 2;
            held->routine_1             = 5;
            *(uint16 *)&held->routine_2 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y =
                    (wp->rotation.y + Muku(&wp->position, &ST05_VILLAGERS[wp->value_E]->position,
                                           wp->rotation.y, 0x40)) &
                    0xFFF;
                wp->position.y -= 4;
                wp->position_fixed.y   = wp->position.y << 16;
                held->position.x       = wp->position.x;
                held->position.y       = wp->position.y - 0x50;
                held->position.z       = wp->position.z;
                held->position_fixed.x = held->position.x << 16;
                held->position_fixed.y = held->position.y << 16;
                held->position_fixed.z = held->position.z << 16;
                held->rotation.y       = wp->rotation.y;
                break;
            }
            wp->routine_2                            = 2;
            wp->timer_C                              = 0;
            ctl->timer_4                             = 8;
            held->routine_1                          = 2;
            *(uint16 *)&held->routine_2              = 0;
            ST05_VILLAGERS[wp->value_E]->view_pos_C4 = ST05_VILLAGERS[wp->value_E]->joint_180[0];
            ST05_VILLAGERS[wp->value_E]->view_pos_C4.y -= 0x140;
            Obj_arc_vel_set_std(held, ST05_VILLAGERS[wp->value_E], 0x18, 0);
            ST05_VILLAGERS[ST05_VILLAGERS[wp->value_E]->value_D]->value_F &= ~0x40;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
                wp->position_fixed.y = wp->position.y << 16;
            }
            break;
    }
}

sint32 st05_bomber_walk_choose(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
    uint8 *tbl;
    sint16 sum;
    sint16 i;

    ctl = &wp->ctl;
    tbl = st05_bomber_walk_odds_tbl;
    if (wp->variant_3 & 1)
    {
        tbl = st05_bomber_stay_odds_tbl;
    }
    sum = 0;
    for (i = 0; i < 6; i++)
    {
        sum += *tbl;
        if ((wp->ctl.random_2 & 0xF) < sum)
        {
            break;
        }
        tbl++;
    }
    switch (i)
    {
        case 0:
            wp->spin_66 = 0;
            break;
        case 1:
            wp->spin_66 = 6;
            break;
        case 2:
            wp->spin_66 = -6;
            break;
        case 3:
            wp->routine_1             = 4;
            wp->spin_66               = 0x10;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->timer_4              = 0x40;
            break;
        case 4:
            wp->routine_1             = 4;
            wp->spin_66               = -0x10;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->timer_4              = 0x40;
            break;
        default:
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            break;
    }
    return 1;
}

sint32 st05_bomber_damage(ST05_VILLAGER *wp)
{
    STCOM_SVECTOR origin = {0, 0, 0, 0};
    ST05_VILLAGER_CTL *ctl;
    uint32 damage;
    sint16 turn;

    damage = wp->ctl.hit_14 & 0xFFFFFF;
    ctl    = &wp->ctl;
    if (damage == 0)
    {
        return 1;
    }
    if (!(wp->ctl.hit_14 & 0x38000000))
    {
        return 1;
    }
    if (wp->life_6E <= 0)
    {
        wp->ctl.flags_0 = (wp->ctl.flags_0 & ~4) | 8;
        damage          = Em_param_tbl[wp->kind_2]->limit_9;
    }
    if (wp->ctl.flags_0 & 8)
    {
        wp->ctl.timer_A += damage;
        if ((wp->ctl.hit_14 & 0x20000000) || wp->ctl.timer_A >= Em_param_tbl[wp->kind_2]->limit_9 ||
            wp->position.y != Scr_height_check(wp))
        {
            if (ctl->from_1C.pad & 1)
            {
                turn = Calc_degree2(&wp->position, &ctl->from_1C);
                if (((wp->rotation.y - turn + 0x400) & 0xFFF) < 0x800)
                {
                    wp->routine_1  = 0xB;
                    wp->rotation.y = turn;
                }
                else
                {
                    wp->routine_1  = 0xA;
                    wp->rotation.y = (turn + 0x800) & 0xFFF;
                }
            }
            else
            {
                turn = Calc_degree2(&origin, &ctl->from_1C);
                if (((turn - wp->rotation.y + 0x400) & 0xFFF) < 0x800)
                {
                    wp->routine_1  = 0xA;
                    wp->rotation.y = turn;
                }
                else
                {
                    wp->routine_1  = 0xB;
                    wp->rotation.y = (turn + 0x800) & 0xFFF;
                }
            }
            ctl->timer_A = 0;
        }
        else
        {
            wp->routine_1 = 9;
        }
        *(uint16 *)&wp->routine_2 = 0;
    }
    wp->scale.v.pad = 0x7FFF;
    return 1;
}
