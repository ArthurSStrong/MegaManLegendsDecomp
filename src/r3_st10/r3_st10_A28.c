#include "common.h"
#include "st10.h"

void st10_room4_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        wp->routine_4 = 0xFF;
    }
}

void st10_room_list_open_a44(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room_list_a44);
        wp->routine_4 = 0xFF;
    }
}

void st10_room_list_open_a90(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st10_room_list_a90);
        wp->routine_4 = 0xFF;
    }
}

sint32 st10_room0_first_script(void)
{
    if (Room_work.routine_4 == 0 && Sce_flag_test(0x21B) && !Sce_flag_test(0x229))
    {
        Sce_slot_open_keep(st10_room0_slots_1);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st10_room1_first_script(void)
{
    if (Sce_flag_test(0x1E))
    {
        Sce_slot_open_keep(&st10_room1_slots[0]);
        Sce_slot_open_keep(&st10_room1_slots[1]);
        Sce_slot_open_keep(&st10_room1_slots[2]);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st10_room2_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st10_room4_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st10_event_1d_run(STAGE_ROOM *wp)
{
    st10_event_1d_tbl[wp->routine_4](wp);
}

void st10_event_1d_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    pl = &STAGE_PL;
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st10_event_1d_camera;
                wp->script_A4          = st10_event_1d_script;
                STAGE_PL.routine_0     = 3;
                STAGE_PL.routine_1     = 1;
                STAGE_PL.fixed_428.x   = -0x1000000;
                STAGE_PL.fixed_428.y   = -0x10000;
                STAGE_PL.fixed_428.z   = -0x1230000;
                STAGE_PL.flags_bd |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                STAGE_PL.rot_saved_y = 0x800;
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.demo_seq_no = 0x30;
                wp->timer_C          = 0xA;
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
            if ((sint32)Moji_flag >= 0)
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
            if ((sint32)Moji_flag >= 0)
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

void st10_stcom36_script_run(void)
{
    Sce_camera_script_exec();
    Sce_script_update();
}

void st10_script_nop_e60(void)
{
}

void st10_event_pl_pose_0(ST10_PL *wp)
{
    STAGE_OBJ *obj;
    STCOM_EFFECT *effect;
    obj = ST10_SCENE_OBJ_24;
    switch (wp->routine_D)
    {
        case 0:
            wp->pos_438.x   = -0x220C;
            wp->pos_438.y   = -0x201;
            wp->pos_438.z   = -0x15B0;
            wp->rot_440.y   = 0x800;
            wp->demo_seq_no = 0x30;
            wp->rot_440.x   = 0;
            wp->rot_440.z   = 0;
            wp->target_184  = NULL;
            wp->flags_0 &= ~2;
            wp->fixed_428.x = wp->pos_438.x << 16;
            wp->routine_D++;
            wp->fixed_428.y = wp->pos_438.y << 16;
            wp->fixed_428.z = wp->pos_438.z << 16;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                MojiTaskExec2(0, 6);
                wp->routine_D++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_D++;
            }
            break;
        case 3:
            MojiTaskExec2(0, 7);
            wp->routine_D++;
            break;
        case 4:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_D++;
            }
            break;
        case 5:
            MojiTaskExec2(0, 8);
            wp->routine_D++;
            break;
        case 6:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_D++;
            }
            break;
        case 7:
            effect = Open_EFFECT_WORK();
            if (effect != NULL)
            {
                effect->flags_0           = 5;
                effect->kind_2            = 0x80;
                effect->variant_3         = 0x41;
                effect->sprite.position   = obj->position;
                effect->sprite.position.y = obj->position.y - 0x64;
                Close_SHL_WORK(obj);
                wp->routine_D++;
            }
            break;
        case 8:
            wp->routine_D++;
            Sce_script_next();
            break;
    }
}

void st10_event_pl_update(ST10_PL *wp)
{
    st10_event_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st10_event_init(STAGE_ROOM *wp)
{
    STAGE_OBJ *slot;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st10_event_camera;
    wp->script_A4          = st10_event_script;
    slot                   = Sce_slot_open(&st10_event_slot_tbl[0]);
    slot->flags_6 &= ~0x20;
    slot = Sce_slot_open(&st10_event_slot_tbl[1]);
    slot->flags_6 &= ~0x20;
    STAGE_PL.routine_0 = 3;
    STAGE_PL.routine_1 = 0;
    STAGE_PL.value_C   = 0;
}

void st10_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st10_event_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                st10_event_init(wp);
                Sce_camera_script_exec();
                wp->routine_4++;
            }
            break;
        case 1:
            if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                wp->routine_4++;
            }
            if (Sce_skip_check() != 0)
            {
                wp->routine_4 = 10;
            }
            // fall through
        case 2:
            st10_event_step_call((STAGE_ROOM_WORK *)wp);
            st10_event_pl_update((ST10_PL *)&Player_work);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 2)
            {
                wp->routine_4 = 11;
            }
            break;
        case 10:
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
            Camera_work.mode_4 = 1;
            Camera_reset();
            Close_SHL_WORK(wp->child_24);
            wp->routine_4++;
            break;
        case 11:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            STAGE_PL.flags_0 |= 2;
            Camera_return_set2();
            wp->flags_0 = 0;
            break;
    }
}
