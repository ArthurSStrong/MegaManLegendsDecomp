#include "common.h"
#include "st04.h"

void st04_eve15_move(STAGE_WORK *wp)
{
    st04_eve15_tbl[wp->routine_0](wp);
}

void st04_eve15_init(STAGE_OBJ *wp)
{
    wp->routine_0 = 1;
}

void st04_eve15_main(STAGE_OBJ50 *wp)
{
    if (Message_event[0] != 0 && Message_event_mes < 0x10 &&
        (wp->u_C.b.lo = st04_eve15_msg_event_tbl[Message_event_mes]) != 0)
    {
        wp->routine_0 = 2;
        wp->routine_1 = 0;
        wp->value_F   = 0;
    }
}

void st04_eve15_close(STAGE_OBJ50 *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_1)
    {
        case 0:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->value_C   = 0;
                wp->routine_1++;
            }
            break;
        case 1:
            pl->demo_seq_no = 0x30;
            wp->routine_1++;
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                if (Moji_flag & 0xFF)
                {
                    wp->routine_1 = 10;
                }
                else
                {
                    Sound_fade_start(0x10);
                    wp->routine_1++;
                }
            }
            break;
        case 3:
            if (Sound_fade_flags == 0)
            {
                MojiTaskExec2(0, 0xB);
                Sound_work.volume_6 = st04_eve15_volume_tbl[wp->u_C.b.lo];
                Cd_xa_play_id(st04_eve15_xa_tbl[wp->u_C.b.lo]);
                wp->routine_1++;
            }
            break;
        case 4:
            if (Sce_cd_reading())
            {
                wp->routine_1++;
            }
            break;
        case 5:
            if (Joy1.held != 0 || !(Moji_flag & 0x8000000) || !Sce_cd_reading())
            {
                pl->demo_seq_no = 0x31;
                Moji_task_kill(0);
                Sound_fade_start(0x40);
                wp->routine_1++;
            }
            break;
        case 6:
            if (Sound_fade_flags == 0)
            {
                Sound_work.volume_6 = 0x7F;
                wp->routine_1++;
            }
            break;
        case 7:
            Sound_fade_start(0x20);
            wp->routine_1 = 10;
            break;
        case 10:
            if (!Camera_moving())
            {
                Player_control_on(&Player_work);
                pl->target_184 = NULL;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
                wp->routine_1 = 0;
            }
            break;
    }
}

void st04_eve16_move(STAGE_WORK *wp)
{
    st04_eve16_tbl[wp->routine_0](wp);
}

void st04_eve16_init(ST04_EV *wp)
{
    ST04_SLOT *slot;

    slot = Sce_slot_open(st04_eve16_slot);
    slot->flags_6 &= ~0x20;
    wp->slot_1C   = slot;
    wp->routine_0 = 1;
}

void st04_eve16_main(ST04_EV *wp)
{
    if (wp->slot_1C->routine_2 == 0 && st04_eve16_area_check(wp->slot_1C))
    {
        wp->routine_0 = 2;
        wp->routine_1 = 0;
    }
}

void st04_eve16_close(ST04_EV *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_1)
    {
        case 0:
            if (!(Moji_flag & 0x0F800000))
            {
                wp->routine_1++;
            }
            break;
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->value_C   = 0;
                wp->routine_1++;
            }
            break;
        case 2:
            pl->demo_seq_no = 0x30;
            wp->routine_1++;
            break;
        case 3:
            pl->demo_seq_no = 0x35;
            MojiTaskExec2(0, 0xD2);
            wp->routine_1++;
            break;
        case 4:
            if (pl->step_ctl < 0 && !(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, 0xD3);
                wp->routine_1++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_1++;
            }
            break;
        case 6:
            if (!Camera_moving())
            {
                Player_control_on(pl);
                pl->flags_0 |= 2;
                Sce_light_add(0x1A);
                wp->routine_1++;
            }
            break;
        case 7:
        case 8:
            break;
    }
}

uint8 st04_eve16_area_check(ST04_SLOT *slot)
{
    if ((st04_eve16_area_max.x >= slot->position.x && slot->position.x >= st04_eve16_area_min.x) &&
        (st04_eve16_area_max.y >= slot->position.y && slot->position.y >= st04_eve16_area_min.y) &&
        (st04_eve16_area_max.z >= slot->position.z && slot->position.z >= st04_eve16_area_min.z))
    {
        return 1;
    }
    return 0;
}
