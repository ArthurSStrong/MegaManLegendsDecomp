#include "common.h"
#include "st13.h"

void st13_eve18_move(STAGE_OBJ *wp)
{
    st13_eve18_tbl[wp->routine_0](wp);
}

void st13_eve18_init(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;
    uint32 i;
    if (Sce_flag_test(0x53))
    {
        wp->routine_0 = 2;
        return;
    }
    st13_eve18_obj[0] = NULL;
    st13_eve18_obj[1] = NULL;
    st13_eve18_obj[2] = NULL;
    for (i = 0; i < 3; i++)
    {
        obj = Open_WORK_5A4();
        if (obj != NULL)
        {
            obj->flags_0            = 1;
            obj->kind_2             = 0x11;
            obj->variant_3          = i;
            obj->u_C.b.byte_C       = 0;
            obj->u_C.b.byte_D       = 0;
            obj->position.x         = st13_eve18_pos_tbl[i].x;
            obj->position.y         = -1;
            obj->position.z         = st13_eve18_pos_tbl[i].z;
            obj->rotation.x         = 0;
            obj->position_fixed.v.z = obj->position.z << 16;
            obj->position_fixed.v.y = obj->position.y << 16;
            obj->rotation.y         = 0;
            obj->rotation.z         = 0;
            obj->position_fixed.v.x = obj->position.x << 16;
            st13_eve18_obj[i]       = obj;
        }
    }
    Sce_exit_lock(0xC, 1, 3);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
}

void st13_eve18_main(STAGE_OBJ *wp)
{
    st13_eve18_action_tbl[wp->routine_1](wp);
}

void st13_eve18_action_0(STAGE_OBJ *wp)
{
    if ((uint16)STAGE_PL.position.y > 0xFFD7 && !(STAGE_PL_BYTE(6) & 0x40) &&
        Sound_fade_flags == 0 && Player_control_off(&Player_work))
    {
        Sound_call(0x32, 0, 0);
        Sce_flag_on(0x64B);
        Gauge_life_alert();
        STAGE_PL.routine_0 = 3;
        STAGE_PL.routine_1 = 1;
        STAGE_PL.flags_bd |= 0x10;
        STAGE_PL.pos_438.x   = STAGE_PL.position.x;
        STAGE_PL.pos_438.y   = STAGE_PL.position.y;
        STAGE_PL.pos_438.z   = STAGE_PL.position.z;
        STAGE_PL.fixed_428.x = STAGE_PL.position.x << 16;
        STAGE_PL.fixed_428.y = STAGE_PL.position.y << 16;
        STAGE_PL.demo_seq_no = 0;
        STAGE_PL.fixed_428.z = STAGE_PL.position.z << 16;
        STAGE_PL.rot_saved_x = STAGE_PL.rotation.x;
        STAGE_PL.rot_saved_y = STAGE_PL.rotation.y;
        STAGE_PL.rot_saved_z = STAGE_PL.rotation.z;
        MojiTaskExec2(0, 0x14);
        wp->routine_1++;
    }
}

void st13_eve18_action_1(STAGE_OBJ *wp)
{
    if (!(Moji_flag & 0x8000000))
    {
        Player_control_on(&Player_work);
        STAGE_PL.flags_bd &= ~0x40;
        st13_eve18_obj[0]->u_C.b.byte_D = 1;
        st13_eve18_obj[1]->u_C.b.byte_D = 1;
        st13_eve18_obj[2]->u_C.b.byte_D = 1;
        Gauge_open(st13_eve18_obj[0], 0, 0, 0x51, st13_eve18_gauge_color_0);
        Gauge_open(st13_eve18_obj[1], 0, 0x14, 0x51, st13_eve18_gauge_color_1);
        Gauge_open(st13_eve18_obj[2], 0, 0x28, 0x51, st13_eve18_gauge_color_2);
        wp->routine_1++;
    }
}

void st13_eve18_action_2(STAGE_OBJ *wp)
{
    sint16 life;
    uint32 i;
    life = 0;
    for (i = 0; i < 3; i++)
    {
        life |= st13_eve18_obj[i]->life_6E;
    }
    if (life == 0 && Sound_fade_flags == 0)
    {
        Sound_fade_start(0x10);
        Sce_flag_off(0x64B);
        Sce_flag_on(0x53);
        Gauge_life_auto_hide();
        MojiTaskExec2(0, 0x15);
        Sce_exit_lock(0xC, 0, 3);
        Gauge_clear();
        wp->routine_1++;
    }
}

void st13_eve18_action_3(STAGE_OBJ *wp)
{
    if (Sound_fade_flags == 0)
    {
        Sound_call(0x31, 0, 0);
        wp->routine_1++;
    }
}

void st13_eve18_action_4(STAGE_OBJ *wp)
{
    if (!(Moji_flag & 0x08000000))
    {
        wp->routine_0 = 2;
    }
}

void st13_eve18_close(STAGE_OBJ *wp)
{
    Close_EVE_WORK(wp);
}

void st13_eve1c_move(STAGE_EV *wp)
{
    switch (wp->routine_0)
    {
        case 0:
            if (Sce_flag_test(st13_eve1c_flag_tbl[wp->variant_3]))
            {
                STAGE_PL_BYTE(0xBD) |= 0x40;
                wp->routine_0++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                Fade_start(0xA);
                Sound_fade_start(0x10);
                wp->routine_0++;
            }
            break;
        case 2:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x16;
                Room_entry_room     = (wp->variant_3 == 0) * 2;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                Close_EVE_WORK(wp);
            }
            break;
    }
}

void st13_eve21_move(STAGE_EV *wp)
{
    STAGE_EV *ev;
    sint32 i;

    for (i = 0x1F; i >= 0; i--)
    {
        ev = Open_WORK_50_index(i);
        if (ev != NULL)
        {
            ev->flags_0 = 1;
            ev->kind_2  = 0;
            break;
        }
    }
    Close_EVE_WORK(wp);
}
