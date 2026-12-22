#include "common.h"
#include "st1b.h"

#ifdef __wasm32__
void Sce_flag_off(sint32 flag);
#endif

void st1b_script_nop_e5c(void)
{
}

void st1b_room6_script(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0))
        {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        }
        else
        {
            Sce_slot_open_list(&st1b_room6_script_list);
        }
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_ee8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_ee8);
        wp->routine_4 = 0xFF;
    }
}

void st1b_script_nop_f34(void)
{
}

void st1b_room_list_open_f3c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_f3c);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_f88(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_f88);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_fd4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_fd4);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_1020(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_1020);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_106c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_106c);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_10b8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_10b8);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room5_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_1120(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_ee8);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_116c(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_116c);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_11b8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_11b8);
        wp->routine_4 = 0xFF;
    }
}

void st1b_room_list_open_1204(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room_list_1204);
        wp->routine_4 = 0xFF;
    }
}

sint32 st1b_room0_first_script(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x235) != 0)
        {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
        else if (Sce_flag_test(0x22D) == 0)
        {
            if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0))
            {
                Sce_slot_open_keep(st1b_level_slots);
            }
        }
        else if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0))
        {
            Sce_event_start(0x54);
            wp->routine_4 = 0xFF;
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st1b_room1_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x235) != 0))
    {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E8);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st1b_room2_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x235) != 0))
    {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E8);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st1b_room7_first_script(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x239))
            {
                st1b_level_slots_open();
            }
            if (Sce_flag_test(0x2A) && !Sce_flag_test(0x249))
            {
                Sce_slot_open_keep(st1b_room7_slots_1);
                Sce_flag_on(0x249);
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x238) && !Sce_flag_test(0x239))
            {
                Sce_flag_on(0x239);
                Sce_slot_open_keep(st1b_room7_slots_0);
            }
            break;
        case 0xFF:
            return 1;
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st1b_room8_first_script(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        if ((Sce_flag_test(0x2A) != 0) && (Sce_flag_test(0x249) == 0))
        {
            Sce_flag_off(0x22D);
        }
        else if (Sce_flag_test(0x239) != 0)
        {
            st1b_level_slots_open();
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st1b_room3_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st1b_level_slots_open(void)
{
    uint8 state;
    uint8 *count;
    uint8 base;
    uint8 i;
    state = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch (state)
    {
        case 0:
            if (STAGE_GAME_COUNT_62 >= 11)
            {
                Sce_flag_on(0x23A);
                Sce_flag_off(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 1:
            if (STAGE_GAME_COUNT_62 >= 21)
            {
                Sce_flag_off(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 2:
            if (STAGE_GAME_COUNT_62 >= 31)
            {
                Sce_flag_on(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
    }
    if (Game_work.area_no == 8)
    {
        count = &st1b_level_slot_counts_room8[state];
        base  = 0xA;
    }
    else
    {
        count = &st1b_level_slot_counts[state];
        base  = 2;
    }
    for (i = 0; i < *count; i++)
    {
        Sce_slot_open_keep(&st1b_level_slots[base + i]);
    }
}

void st1b_event_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 5;
        child->routine_2 = 0;
        child            = wp->child_38;
        child->flags_0 &= 0xFD;
    }
    if (wp->frame_10 == 0xC8)
    {
        child = wp->child_2C;
        child->routine_2++;
    }
    if (wp->frame_10 == 0x15F)
    {
        child                     = wp->child_2C;
        child->routine_1          = 0;
        child->routine_2          = 0;
        child->position_fixed.v.y = 0;
    }
}

void st1b_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_2C;
        child->routine_1          = 1;
        child->position_fixed.v.x = -0x0FBE0000;
        child->routine_2          = 0;
        child->position_fixed.v.z = -0xC80000;
    }
}

void st1b_event_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_2C;
        child->routine_1          = 2;
        child->position_fixed.v.x = -0x0F6E0000;
        child->routine_2          = 0;
        child->position_fixed.v.z = -0x02EE0000;
    }
    if (wp->frame_10 == 0x64)
    {
        child               = wp->child_30;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x19)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0x82)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0x8C)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0x13B)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
}

void st1b_event_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_34;
        child->rotation.y         = 0xA8C;
        child->position_fixed.v.x = -0x10680000;
        child->routine_1          = 0;
        child->routine_2          = 0;
        child->position_fixed.v.z = -0x03520000;
    }
}

void st1b_event_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0x78)
    {
        child            = wp->child_34;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st1b_event_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position_fixed.v.x = -0x0F6E0000;
        child->position_fixed.v.z = -0x02EE0000;
        child->routine_1          = 0;
        child->routine_2          = 0;
        child->rotation.y         = 0x320;
        child                     = wp->child_2C;
        child->routine_1          = 2;
        child->position_fixed.v.x = -0x0FA00000;
        child->position_fixed.v.z = -0x02BC0000;
        child->routine_2          = 0;
        child->rotation.y         = 0x258;
    }
}

void st1b_event_script_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_30;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x22)
    {
        child               = wp->child_30;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x3C)
    {
        child               = wp->child_30;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0xF)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0x9F)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
}

void st1b_event_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_34;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x19)
    {
        child               = wp->child_34;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x37)
    {
        child               = wp->child_34;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0xC8)
    {
        child            = wp->child_34;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st1b_event_script_step_8(STAGE_ROOM *wp)
{
    ST1B_VIEW *child;
    if (wp->frame_10 == 0)
    {
        child            = (ST1B_VIEW *)wp->child_30;
        child->routine_1 = 3;
        child->routine_2 = 0;
        child->value_FC  = 0xC;
        child            = (ST1B_VIEW *)wp->child_30;
        child->u_C.b[0]  = 1;
        child->u_C.b[2]  = 1;
    }
    if (wp->frame_10 == 0x55)
    {
        child           = (ST1B_VIEW *)wp->child_30;
        child->u_C.b[0] = 0;
    }
}

void st1b_event_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_2C;
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
}

void st1b_event_script_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->routine_1          = 2;
        child->position_fixed.v.x = -0x0F6E0000;
        child->position_fixed.v.z = -0x03200000;
        child->routine_2          = 0;
        child->rotation.y         = 0x514;
        child                     = wp->child_2C;
        child->position_fixed.v.x = -0x0F3C0000;
        child->position_fixed.v.z = -0x02BC0000;
        child->rotation.y         = 0x258;
        child                     = wp->child_34;
        child->u_C.b.byte_D       = 1;
        child->routine_1          = 3;
        child->routine_2          = 0;
    }
    if (wp->frame_10 == 5)
    {
        child            = wp->child_2C;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        child               = wp->child_34;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x41)
    {
        child            = wp->child_30;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

// Same code as st15_event_init.
void st1b_event_init(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(st1b_event_script, st1b_event_camera);
    for (i = 0; i < 7; i++)
    {
        Sce_slot_open(&st1b_event_slot_tbl[i]);
    }
}

void st1b_event_step_call_1c70(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st1b_event_48_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 1;
                STAGE_PL.fixed_428.x = -0xE400000;
                STAGE_PL.fixed_428.y = -0x10000;
                STAGE_PL.fixed_428.z = -0x870000;
                STAGE_PL.pos_438.x   = -0xE40;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.pos_438.z   = -0x87;
                STAGE_PL.rot_saved_y = 0x800;
                STAGE_PL.flags_0 &= ~2;
                Cd_xa_play_id(0x20010009);
                wp->routine_4++;
            }
            break;
        case 1:
            wp->timer_C = 0x32;
            wp->routine_4++;
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                Fade_start(2);
                wp->routine_4++;
            }
            break;
        case 3:
            st1b_event_init((STAGE_ROOM_WORK *)wp);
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
            st1b_event_step_call_1c70(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Cd_subcmd(0, 1, 0);
                Camera_work.mode_4 = 1;
                Camera_reset();
                STAGE_PL.flags_0 |= 2;
                Player_control_on(&Player_work);
                STAGE_PL.life = STAGE_PL.life_max;
                Gauge_show_release();
                Obj_work_flag_change(0x56, 0x80);
                wp->routine_4++;
            }
            break;
        case 6:
            wp->flags_0 = 0;
            break;
    }
}

void st1b_event_49_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_30;
        child->routine_1    = 6;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x64)
    {
        child               = wp->child_30;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0xA)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0x5A)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0x69)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
        child->u_E.b.byte_E = 1;
    }
    if (wp->frame_10 == 0xA3)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
}

void st1b_event_49_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->routine_1    = 3;
        child->routine_2    = 0;
        child               = wp->child_2C;
        child->routine_1    = 6;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 1;
        child               = wp->child_34;
        child->routine_1    = 5;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x20)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x34)
    {
        child               = wp->child_34;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x6E)
    {
        child            = wp->child_38;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xAF)
    {
        Fade_start(0xA);
    }
}

void st1b_event_49_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        Fade_start(2);
        Close_WORK_5A4(wp->child_28);
        Close_WORK_5A4(wp->child_2C);
        Close_EM_WORK(wp->child_34);
        Close_EM_WORK(wp->child_38);
        child             = wp->child_30;
        child->rotation.y = 0x65E;
        child->routine_1  = 7;
        child->routine_2  = 0;
        child             = wp->child_24;
        child->routine_1  = 1;
        child->routine_2  = 0;
    }
    if (wp->frame_10 == 0x4B)
    {
        child = wp->child_24;
        child->routine_2++;
    }
}

void st1b_event_49_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 5)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 1;
        child->u_E.b.byte_E = 0;
    }
    if (wp->frame_10 == 0x32)
    {
        child               = wp->child_30;
        child->u_C.b.byte_C = 0;
    }
}

void st1b_event_49_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_24;
        child->routine_2++;
    }
}

void st1b_event_49_step_4(STAGE_ROOM *wp)
{
    sint32 i;
    Sce_slot_close_all();
    Sce_camera_start(0, 0, 0);
    Sce_script_set(st1b_event_49_script, st1b_event_49_camera);
    for (i = 0; i < 6; i++)
    {
        Sce_slot_open(&st1b_event_49_slots[i]);
    }
    if (ST1B_GAME_COUNT_18 != 0xFFFF)
    {
        ST1B_GAME_COUNT_18++;
    }
    ST1B_GAME_TIME_14 = ST1B_GAME_TIME_C;
    if (ST1B_GAME_TIME_C <= 0x4F19F || ST1B_GAME_VALUE_5B == 2)
    {
        ST1B_GAME_FLAG_1A = 1;
    }
}

void st1b_event_step_call_2294(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st1b_event_49_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Fade_start(0xA);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(&Player_work) != 0)
            {
                Player_work.flags_0 &= ~3;
                Obj_work_flag_change(0x56, 0x80);
                Cd_xa_play_id(0x20000020);
                wp->routine_4++;
            }
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x14;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                Fade_start(2);
                wp->routine_4++;
            }
            break;
        case 4:
            st1b_event_49_step_4(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (Fade_busy == 0 && *(uint8 *)wp->script_A4 == 0xFF)
            {
                Fade_start(0xB);
                wp->routine_4++;
            }
            // fall through
        case 6:
            st1b_event_step_call_2294(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 6 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x1E;
                Room_entry_room     = 0;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                wp->flags_0         = 0;
                Cd_subcmd(0, 1, 0);
                Player_work.flags_0 |= 1;
                Player_control_on(&Player_work);
            }
            break;
    }
}
