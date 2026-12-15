#include "common.h"
#include "st19.h"

void st19_room_list_open_a38(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room_list_a38);
        wp->routine_4 = 0xFF;
    }
}

void st19_room_list_open_a84(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room_list_a84);
        wp->routine_4 = 0xFF;
    }
}

void st19_room3_script_8(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room3_list);
        Sce_slot_close(0xA);
        Sce_slot_close(0xB);
        wp->routine_4 = 0xFF;
    }
}

void st19_room0_script_9(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x52))
            {
                wp->routine_4 = 0xFF;
            }
            else if (Sce_flag_test(0x34))
            {
                Sce_slot_close_all();
                Sce_exit_lock(0, 1, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x52))
            {
                Player_work.flags_bd |= 0x40;
                wp->routine_4++;
            }
            break;
        case 2:
            Sound_fade_start(0x10);
            Fade_start(0xD);
            MojiTaskKill();
            wp->routine_4++;
            break;
        case 3:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Sce_event_start(0x42);
                Sce_exit_lock(0, 0, 0);
                wp->routine_4++;
            }
            break;
        case 4:
            wp->routine_4 = 0xFF;
            break;
    }
}

void st19_room1_script_9(STAGE_ROOM *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x34) == 0))
    {
        Sce_flag_on(0x34);
        Sce_event_start(0x41);
        wp->routine_4++;
    }
}

void st19_room2_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (Sce_flag_test(0x52))
        {
            Sce_slot_open_list(st19_room2_script_9_list);
        }
        else
        {
            Sce_slot_open_list(st19_room_list_a84);
        }
        wp->routine_4 = 0xFF;
    }
}

void st19_room3_script_9(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room3_list);
        if (Sce_flag_test(0x52))
        {
            Sce_slot_close(0);
            Sce_slot_close(1);
            Sce_slot_close(6);
            Sce_slot_close(7);
            Sce_slot_close(8);
            Sce_slot_close(9);
        }
        else
        {
            Sce_slot_close(10);
            Sce_slot_close(11);
            Sce_slot_close(6);
        }
        wp->routine_4 = 0xFF;
    }
}

void st19_room_list_open_ddc(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room_list_ddc);
        wp->routine_4 = 0xFF;
    }
}

void st19_room_list_open_e28(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st19_room_list_e28);
        wp->routine_4 = 0xFF;
    }
}
