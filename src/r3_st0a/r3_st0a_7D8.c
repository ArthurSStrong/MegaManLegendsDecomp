#include "common.h"
#include "st0a.h"

void st0a_room_list_open(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st0a_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st0a_event_14_run(STAGE_ROOM *wp)
{
    st0a_event_14_tbl[wp->routine_4](wp);
}

void st0a_event_14_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_SCRIPT_ENTRY *tbl;
    sint8 i;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st0a_event_14_camera_0;
            wp->tbl_A4             = st0a_event_14_script_0;
            wp->timer_C            = 0;
            Obj_work_flag_change(0xA, 0x80);
            tbl = st0a_event_14_slots;
            Sce_slot_open(&tbl[0]);
            Sce_slot_open(&tbl[1]);
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->pos_438.x = -0xD00;
                pl->pos_438.y = -0x601;
                pl->pos_438.z = 0x2600;
                pl->value_440 = 0;
                pl->value_442 = 0;
                pl->value_444 = 0;
                pl->value_448 = 0;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->routine_5++;
            }
            break;
        case 2:
            for (i = 2; i < 7; i++)
            {
                Sce_slot_open(&st0a_event_14_slots[i]);
            }
            pl->routine_1++;
            wp->routine_5++;
            break;
        case 3:
            Pl_demo_pad[0] = 0;
            STAGE_PL.flags_bd |= 0x20;
            wp->reserved09[1] = 0x80;
            wp->reserved09[2] = 0;
            wp->routine_6     = 0;
            Cd_xa_play_id(0x2000000A);
            wp->routine_5 = 0;
            wp->routine_4++;
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0a_event_14_step_1(STAGE_ROOM *wp)
{
    if (Sce_skip_check() != 0)
    {
        wp->reserved09[1] |= 1;
    }
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_script_exec();
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0a_event_14_camera_1;
                wp->tbl_A4             = st0a_event_14_script_1;
                wp->reserved09[1] &= 0x7F;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->routine_8 != 0xFF)
            {
                wp->tbl_A4[1](wp);
                if ((wp->reserved09[1] & 1) && !(wp->reserved09[1] & 0x80))
                {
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

void st0a_event_14_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if ((wp->reserved09[1] & 1) && wp->reserved09[2] == 0)
            {
                Close_WORK_5A4(wp->child_28);
                Close_EM_WORK(wp->child_2C);
                Close_EM_WORK(wp->child_30);
            }
            Draw_dist_far();
            Cd_subcmd(0, 1, 0);
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.x   = -0xD00;
            STAGE_PL.pos_438.y   = -1;
            STAGE_PL.pos_438.z   = 0x1A00;
            STAGE_PL.fixed_428.x = -0xD00 << 16;
            STAGE_PL.fixed_428.y = -1 << 16;
            STAGE_PL.fixed_428.z = 0x1A00 << 16;
            STAGE_PL.value_440   = 0;
            STAGE_PL.value_442   = 0x400;
            STAGE_PL.value_444   = 0;
            STAGE_PL.value_448   = 0;
            STAGE_PL.flags_bd |= 0x10;
            wp->routine_5++;
            break;
        case 1:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            if (wp->reserved09[1] & 1)
            {
                Camera_reset();
            }
            else
            {
                Camera_return_set2();
            }
            st0a_w5a4_01_01_open();
            Close_WORK_5A4(wp->child_24);
            MojiTaskExec2(0, 0xA);
            wp->routine_5++;
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_5++;
            }
            break;
        case 3:
            if (Sound_fade_flags == 0)
            {
                Sound_call(0xC, 0, 0);
                Sound_work.volume_6 = 0x73;
                wp->flags_0         = 0;
            }
            break;
    }
}
