#include "common.h"
#include "st0c.h"

void st0c_event_1e_run(STAGE_ROOM *wp)
{
    st0c_event_1e_tbl[wp->routine_4](wp);
}

void st0c_event_1e_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    ST0C_VIEW *owner;
    ST0C_VIEW *obj;
    ST0C_VIEW **child;
    sint8 i;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st0c_event_1e_camera_0;
            wp->script_A4          = (STAGE_ROOM2_FUNC *)st0c_event_1e_script_0;
            wp->timer_C            = 0;
            if (Player_control_off(pl) != 0)
            {
                owner                   = (ST0C_VIEW *)Open_SHL_WORK();
                st0c_event_1e_owner     = owner;
                owner->kind_2           = 0x11;
                owner->position.x       = -0x1AFF;
                i                       = 3;
                owner->flags_0          = 1;
                owner->position.y       = -1;
                owner->variant_3        = 0;
                owner->position_fixed.x = owner->position.x << 16;
                owner->value_4          = 0;
                owner->position.z       = 0x21DF;
                owner->value_5          = 0;
                owner->u_C.b[0]         = 1;
                owner->u_C.b[1]         = 0;
                owner->u_C.b[2]         = 0;
                owner->position_fixed.y = owner->position.y << 16;
                owner->u_C.b[3]         = 0;
                owner->position_fixed.z = owner->position.z << 16;
                child                   = owner->child_CC;
                for (; i >= 0; i--)
                {
                    obj = (ST0C_VIEW *)Open_EM_WORK();
                    if (obj != NULL)
                    {
                        obj->flags_0          = st0c_event_1e_spawns_0[i].flags_0;
                        obj->kind_2           = st0c_event_1e_spawns_0[i].kind_2;
                        obj->variant_3        = st0c_event_1e_spawns_0[i].variant_3;
                        obj->value_4          = st0c_event_1e_spawns_0[i].value_4;
                        obj->value_5          = st0c_event_1e_spawns_0[i].value_5;
                        obj->rotation.y       = st0c_event_1e_spawns_0[i].dir_7 * 16;
                        obj->u_C.b[0]         = st0c_event_1e_spawns_0[i].value_8[0];
                        obj->u_C.b[1]         = st0c_event_1e_spawns_0[i].value_8[1];
                        obj->u_C.b[2]         = st0c_event_1e_spawns_0[i].value_8[2];
                        obj->u_C.b[3]         = st0c_event_1e_spawns_0[i].value_8[3];
                        obj->position.x       = st0c_event_1e_spawns_0[i].x_C;
                        obj->position.y       = st0c_event_1e_spawns_0[i].y_E;
                        obj->position.z       = st0c_event_1e_spawns_0[i].z_10;
                        obj->position_fixed.x = obj->position.x << 16;
                        obj->position_fixed.y = obj->position.y << 16;
                        obj->position_fixed.z = obj->position.z << 16;
                        *child                = obj;
                    }
                    child++;
                }
                i = 3;
                do
                {
                    obj = (ST0C_VIEW *)Open_EM_WORK();
                    if (obj != NULL)
                    {
                        obj->flags_0          = st0c_event_1e_spawns_1[i].flags_0;
                        obj->kind_2           = st0c_event_1e_spawns_1[i].kind_2;
                        obj->variant_3        = st0c_event_1e_spawns_1[i].variant_3;
                        obj->value_4          = st0c_event_1e_spawns_1[i].value_4;
                        obj->value_5          = st0c_event_1e_spawns_1[i].value_5;
                        obj->rotation.y       = st0c_event_1e_spawns_1[i].dir_7 * 16;
                        obj->u_C.b[0]         = st0c_event_1e_spawns_1[i].value_8[0];
                        obj->u_C.b[1]         = st0c_event_1e_spawns_1[i].value_8[1];
                        obj->u_C.b[2]         = st0c_event_1e_spawns_1[i].value_8[2];
                        obj->u_C.b[3]         = st0c_event_1e_spawns_1[i].value_8[3];
                        obj->position.x       = st0c_event_1e_spawns_1[i].x_C;
                        obj->position.y       = st0c_event_1e_spawns_1[i].y_E;
                        obj->position.z       = st0c_event_1e_spawns_1[i].z_10;
                        obj->position_fixed.x = obj->position.x << 16;
                        obj->position_fixed.y = obj->position.y << 16;
                        obj->position_fixed.z = obj->position.z << 16;
                    }
                } while (--i >= 0);
                wp->routine_5++;
            }
            break;
        case 1:
            Obj_work_flag_change(8, 1);
            wp->routine_5++;
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 6);
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
                MojiTaskExec2(0, 9);
                wp->routine_5++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x8000000))
            {
                if (!(Moji_flag & 0xFF))
                {
                    wp->routine_5++;
                    pl->routine_0 = 3;
                    pl->routine_1 = 1;
                    pl->pos_438.x = pl->position.x;
                    pl->flags_bd |= 0x10;
                    pl->pos_438.y   = pl->position.y;
                    pl->rot_saved_x = 0;
                    pl->rot_saved_y = 0;
                    pl->rot_saved_z = 0;
                    pl->demo_seq_no = 0;
                    pl->pos_438.z   = pl->position.z;
                    pl->fixed_428.x = pl->pos_438.x << 16;
                    pl->fixed_428.y = pl->pos_438.y << 16;
                    pl->fixed_428.z = pl->pos_438.z << 16;
                }
                else
                {
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            break;
        case 5:
            wp->routine_5++;
            pl->routine_1++;
            break;
        case 6:
            pl->flags_bd |= 0x20;
            Pl_demo_pad = pl->key_forward;
            wp->routine_5++;
            break;
        case 7:
            if (pl->position.z < 0x1C20)
            {
                Pl_demo_pad = 0;
                st0c_event_1e_owner->flags_0 |= 6;
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st0c_event_1e_camera_1;
                wp->script_A4          = (STAGE_ROOM2_FUNC *)st0c_event_1e_script_1;
                wp->timer_C            = 0;
                wp->routine_6          = 0xF0;
                wp->routine_5++;
            }
            break;
        case 8:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0xA);
                wp->routine_5++;
                pl->pos_438.x   = -0x188C;
                pl->position.x  = -0x188C;
                pl->position.y  = -1;
                pl->pos_438.y   = -1;
                pl->position.z  = 0x18C0;
                pl->pos_438.z   = 0x18C0;
                pl->rot_saved_x = 0x400;
                pl->rot_saved_y = 0;
                pl->rot_saved_z = 0;
                pl->fixed_428.x = pl->position_fixed.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->position_fixed.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->position_fixed.z = pl->pos_438.z << 16;
            }
            break;
        case 9:
            if (!(Moji_flag & 0x8000000))
            {
                st0c_event_1e_owner->u_C.b[0] = 0;
                Sound_call2(0x17B, &st0c_event_1e_owner->position);
                wp->routine_5++;
                Sce_script_next();
            }
            break;
        case 10:
            if (wp->routine_6 == 0)
            {
                wp->routine_5++;
            }
            else
            {
                wp->routine_6--;
            }
            break;
        case 11:
            Sound_call2(0x17D, &st0c_event_1e_owner->position);
            Player_control_on(&Player_work);
            Obj_work_flag_change(8, 2);
            Camera_work.mode_4 = 1;
            Camera_return_set2();
            wp->flags_0 = 0;
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
    if (Sce_skip_check() != 0 && wp->routine_5 >= 2)
    {
        Sound_call2(0x188, &st0c_event_1e_owner->position);
        Moji_task_kill(0);
        Camera_work.mode_4 = 1;
        Camera_reset();
        wp->routine_4 = 2;
        wp->routine_5 = 0;
    }
}

void st0c_event_1e_step_1(STAGE_ROOM *wp)
{
    if (!(Moji_flag & 0x8000000))
    {
        if (wp->routine_5 == 0)
        {
            Fade_start(10);
            wp->routine_5++;
        }
        else if (wp->routine_5 == 1)
        {
            Room_entry_mode         = 1;
            Room_entry_stage        = 3;
            Room_entry_dest_x       = -0xCA0;
            Room_entry_dest_y       = -1;
            Room_entry_dest_z       = 0x600;
            Room_entry_rot          = 0xC00;
            Room_entry_fade_out     = 0xFF;
            Room_entry_room         = 1;
            Room_entry_flags        = 0;
            Room_entry_fade_in      = 2;
            Game_work.warp_stage_no = 3;
            Game_work.warp_area_no  = 1;
            wp->routine_5++;
        }
        else if (Room_entry_mode == 2 && Fade_busy == 0)
        {
            Room_entry_mode++;
            wp->flags_0 = 0;
            Player_control_on(&Player_work);
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0c_event_1e_step_2(STAGE_ROOM *wp)
{
    ST0C_VIEW *obj;
    obj                       = st0c_event_1e_owner;
    STAGE_PL.position.x       = -0x188C;
    STAGE_PL.position.y       = -1;
    STAGE_PL.pos_438.y        = -1;
    STAGE_PL.pos_438.x        = -0x188C;
    STAGE_PL.position.z       = 0x18C0;
    STAGE_PL.pos_438.z        = 0x18C0;
    STAGE_PL.position_fixed.x = -0x188C0000;
    STAGE_PL.fixed_428.x      = -0x188C0000;
    STAGE_PL.position_fixed.y = -0x10000;
    STAGE_PL.fixed_428.y      = -0x10000;
    STAGE_PL.position_fixed.z = 0x18C00000;
    STAGE_PL.fixed_428.z      = 0x18C00000;
    STAGE_PL.rot_saved_x      = 0x400;
    STAGE_PL.rot_saved_y      = 0;
    STAGE_PL.rot_saved_z      = 0;
    obj->flags_0 |= 6;
    st0c_event_1e_owner->routine_1        = 3;
    st0c_event_1e_owner->u_C.b[0]         = 0;
    st0c_event_1e_owner->position.x       = -0x1ADA;
    st0c_event_1e_owner->position.y       = -1;
    st0c_event_1e_owner->position.z       = 0x149B;
    st0c_event_1e_owner->rotation.x       = 0;
    st0c_event_1e_owner->position_fixed.x = st0c_event_1e_owner->position.x << 16;
    st0c_event_1e_owner->position_fixed.y = st0c_event_1e_owner->position.y << 16;
    st0c_event_1e_owner->position_fixed.z = st0c_event_1e_owner->position.z << 16;
    st0c_event_1e_owner->rotation.y       = 0x5B;
    st0c_event_1e_owner->rotation.z       = 0;
    obj->value_EC                         = 2;
    st0c_event_1e_owner->vel_x_44         = 0x140;
    Player_control_on(&Player_work);
    Obj_work_flag_change(8, 2);
    wp->flags_0 = 0;
}

void st0c_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st0c_em_kind_tbl;
    STAGE_TABLE_5A4 = st0c_w5a4_kind_tbl;
    STAGE_TABLE_10C = st0c_shl_kind_tbl;
    STAGE_TABLE_48  = st0c_w48_kind_tbl;
    STAGE_TABLE_24  = st0c_eve_kind_tbl;
    STAGE_TABLE_50  = st0c_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st0c_room_init(void)
{
    STAGE_PL_VIEW *pl;
    void *spawn;
    Map_layer_set(st0c_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    STAGE_MAP_WORK_PTR->cells = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    pl                        = &STAGE_PL;
    if (STAGE_GAME_SCE_NO == 0)
    {
        if (!Sce_flag_test(0x1A))
        {
            pl->weapon_mode = 0;
        }
        else
        {
            pl->weapon_mode = 1;
        }
    }
    else
    {
        if (STAGE_GAME_SCE_NO < 7)
        {
            st0c_room0_exit0_stage = 3;
        }
        else
        {
            st0c_room0_exit0_stage = 0x1B;
        }
        pl->weapon_mode = 1;
    }
    spawn                     = st0c_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st0c_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st0c_room_shade_tbl[st0c_room_shade_idx[Game_work.area_no]],
                 st0c_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st0c_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.sce_no and resets the room script's
// routines.
void st0c_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st0c_exit_lock_ids, st0c_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st0c_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st0c_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st0c_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st0c_room0_script_0(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;
    STAGE_OBJ *slot;

    if (wp->routine_4 == 0)
    {
        slot = Sce_slot_open(st0c_room0_slots_0);
        slot->flags_6 &= ~0x20;
        pos.x = 0xB00;
        pos.y = 0;
        pos.z = 0x900;
        Map_obj_model_swap(Scr_cell_get(&pos), 0xE0100);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room_list_open_f58(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0c_room_list_f58);
        wp->routine_4 = 0xFF;
    }
}

void st0c_script_nop(void)
{
}

void st0c_room_list_open_fac(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0c_room_list_f58);
        wp->routine_4 = 0xFF;
    }
}

void st0c_script_nop_ff8(void)
{
}

void st0c_room0_script_3(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (!Sce_flag_test(0x30))
            {
                Sce_event_start(0x1E);
                wp->routine_4++;
            }
            else
            {
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x30))
            {
                Map_obj_remove(0x19D);
                Sce_exit_lock_list(st0c_exit_lock_ids, st0c_room0_script_3_locks);
                wp->routine_4 = 0xFF;
            }
            break;
        case 2:
            break;
    }
}

void st0c_room1_script_3(void)
{
    if (Sce_flag_test(0x28) != 0)
    {
        Sce_event_start(0x18);
    }
}

void st0c_room0_script_4(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room0_script_5(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room0_script_6(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_script_6_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room0_script_8(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_script_8_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room0_script_9(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_script_9_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

void st0c_room0_script_10(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st0c_room0_script_10_list);
        Map_obj_remove(0x19D);
        wp->routine_4 = 0xFF;
    }
}

sint32 st0c_room0_first_script(void)
{
    if (Room_work.routine_4 == 0 && Sce_flag_test(0x21B) && !Sce_flag_test(0x22A))
    {
        Sce_slot_open_keep(st0c_room0_slots_1);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st0c_room1_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st0c_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_room     = arg0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    Room_entry_stage    = (uint8)Game_work.stage_no;
}

void st0c_event_pl_pose_0(ST0C_OBJ *wp)
{
    if (wp->u_C.b.byte_D == 0)
    {
        wp->demo_seq_no = 0;
        wp->u_C.b.byte_D++;
    }
}

void st0c_event_pl_pose_1(ST0C_OBJ *wp)
{
    sint8 temp_v1;

    temp_v1 = wp->u_C.b.byte_D;
    switch (temp_v1)
    {
        case 0:
            wp->demo_seq_no  = 0xD;
            wp->u_E.b.byte_E = 0;
            wp->u_C.b.byte_D++;
            return;
        case 1:
            wp->u_E.b.byte_E++;
            wp->value_430 += 0xFFFB0000;
            if (wp->u_E.b.byte_E == 0x1E)
            {
                wp->u_C.b.byte_C = 0;
                wp->u_C.b.byte_D = 0;
            }
            return;
    }
}

void st0c_event_pl_pose_2(ST0C_OBJ *wp)
{
    sint8 temp_v1;

    temp_v1 = wp->u_C.b.byte_D;
    switch (temp_v1)
    {
        case 0:
            wp->demo_seq_no = 0xC;
            wp->u_C.b.byte_D++;
            return;
        case 1:
            wp->value_430 += 0x50000;
            return;
    }
}

void st0c_event_pl_pose_3(ST0C_OBJ *wp)
{
    if (wp->u_C.b.byte_D == 0)
    {
        wp->demo_seq_no = 0x80;
        wp->eyes_168    = 0;
        wp->mouth_169   = 0;
        wp->u_C.b.byte_D++;
    }
}

void st0c_event_pl_update(ST0C_PL *wp)
{
    st0c_event_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st0c_event_script_step_0(STAGE_ROOM *wp)
{
    ST0C_PL *pl;

    pl = (ST0C_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0c_entry_set(2);
            STAGE_PL.fixed_428.x = 0xFE000000;
            STAGE_PL.fixed_428.z = 0xFE000000;
            STAGE_PL.fixed_428.y = 0xFEFF0000;
        }
        else
        {
            st0c_entry_set(0);
            STAGE_PL.fixed_428.x = 0xC000000;
            STAGE_PL.fixed_428.z = 0x14000000;
            STAGE_PL.fixed_428.y = 0xFFFF0000;
        }
        pl->demo_rot_y = 0x800;
    }
    if (wp->frame_10 == 0xA)
    {
        pl->routine_C = 1;
        pl->value_D   = 0;
    }
}

void st0c_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_FX *fx;

    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0c_entry_set(6);
        }
        else
        {
            st0c_entry_set(1);
        }
        child          = wp->child_24;
        child->flags_0 = (uint8)child->flags_0 | 2;
    }
    if (wp->frame_10 == 5)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->x_1C    = 0x85;
            fx->y_1E    = -0x16E;
            fx->timer_D = 0;
            fx->z_20    = -0xC8;
        }
    }
    if (wp->frame_10 == 0x72)
    {
        child            = wp->child_24;
        child->routine_1 = 1;
    }
    if (wp->frame_10 == 0xAC)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
    }
}

void st0c_event_script_step_2(STAGE_ROOM *wp)
{
    ST0C_PL *pl;

    pl = (ST0C_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0c_entry_set(2);
        }
        else
        {
            st0c_entry_set(0);
        }
        wp->child_24->flags_0 &= ~2;
        pl->routine_C = 3;
        pl->value_D   = 0;
    }
    if (wp->frame_10 == 1)
    {
        pl->flags_0 &= ~1;
    }
    if (wp->frame_10 == 0x14)
    {
        pl->flags_0 |= 1;
    }
}

void st0c_event_script_step_3(STAGE_ROOM *wp)
{
    ST0C_PL *pl;

    pl = (ST0C_PL *)&Player_work;
    if (wp->frame_10 == 0)
    {
        wp->child_28->flags_0 = (uint8)wp->child_28->flags_0 | 2;
        wp->child_2C->flags_0 = (uint8)wp->child_2C->flags_0 | 2;
        if (STAGE_GAME.stage_no == 0xB)
        {
            st0c_entry_set(7);
        }
        else
        {
            st0c_entry_set(2);
        }
        pl->fixed_428.x = 0;
        pl->fixed_428.z = 0;
        pl->fixed_428.y = 0;
        pl->value_D     = 0;
        pl->routine_C   = 0;
    }
    if (wp->frame_10 == 0xF)
    {
        wp->child_28->routine_1++;
        wp->child_2C->routine_1++;
    }
    if (wp->frame_10 == 0x46)
    {
        pl->routine_C = 2;
        pl->value_D   = 0;
    }
}

void st0c_event_init(STAGE_ROOM *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Obj_work_flag_change(0x56, 0x80);
    if (STAGE_GAME.stage_no == 0xB)
    {
        Sce_camera_work.cmd_C0 = st0c_event_camera_1;
    }
    else
    {
        Sce_camera_work.cmd_C0 = st0c_event_camera_0;
    }
    wp->script_A4 = st0c_event_script;
    for (i = 0; i < 10; i++)
    {
        Sce_slot_open(&st0c_event_slot_tbl[i]);
    }
    STAGE_PL.routine_0 = 3;
    STAGE_PL.routine_1 = 1;
    STAGE_PL.value_C   = 0;
}

void st0c_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st0c_event_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Sound_fade_start(0x10);
                Sound_se_stop_all();
                if (Game_work.stage_no == 0xB)
                {
                    Cd_xa_play_id(0x20010013);
                }
                else
                {
                    Cd_xa_play_id(0x2000000E);
                }
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x17;
                wp->routine_4++;
            }
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 3:
            st0c_event_init(wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            // fall through
        case 5:
            st0c_event_step_call(wp);
            st0c_event_pl_update(&Player_work);
            if (Room_entry_mode_A[0] == -1)
            {
                Room_entry_dest_x = STAGE_PL.fixed_428.x >> 16;
                Room_entry_dest_y = STAGE_PL.fixed_428.y >> 16;
                Room_entry_dest_z = STAGE_PL.fixed_428.z >> 16;
                Room_entry_rot    = STAGE_PL.rot_saved_y;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0 && Sound_fade_flags == 0)
            {
                if (Game_work.stage_no == 0xB)
                {
                    Room_entry_mode_A[0] = 2;
                    Room_entry_stage     = 0x14;
                    Room_entry_dest_x    = 0x100;
                    Room_entry_dest_y    = -1;
                    Room_entry_dest_z    = -0x7300;
                    Room_entry_room      = 0;
                    Room_entry_rot       = 0;
                    Room_entry_flags     = 0;
                    Room_entry_fade_out  = 0xFF;
                    Room_entry_fade_in   = 2;
                }
                else
                {
                    Room_entry_mode_A[0] = 2;
                    Room_entry_stage     = 0xE;
                    Room_entry_dest_x    = -0xC6B;
                    Room_entry_dest_y    = -0x181;
                    Room_entry_dest_z    = 0xB00;
                    Room_entry_rot       = 0x400;
                    Room_entry_room      = 0;
                    Room_entry_flags     = 0;
                    Room_entry_fade_out  = 0xFF;
                    Room_entry_fade_in   = 2;
                }
                wp->flags_0 = 0;
                Cd_subcmd(0, 1, 0);
                STAGE_PL.flags_0 |= 1;
                Player_control_on(&Player_work);
            }
            break;
    }
}
