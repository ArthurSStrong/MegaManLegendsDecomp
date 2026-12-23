#include "common.h"
#include "st1a.h"

void st1a_script_nop_cbc(void)
{
}

void st1a_script_nop_cc4(void)
{
}

void st1a_script_nop_ccc(void)
{
}

void st1a_room15_script_0(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0x58) == 0)
            {
                wp->routine_4 = 1;
            }
            else if (Sce_flag_test(0x6C) == 0)
            {
                wp->routine_4 = 2;
            }
            else
            {
                wp->routine_4 = 0xFF;
            }
            break;
        case 1:
            if (Sce_flag_test(0x58) != 0)
            {
                Sce_flag_on(0x58);
                Sce_event_start(0x45);
                wp->routine_4 = 0xFF;
            }
            break;
        case 2:
            if (Sce_flag_test(0x6C) != 0)
            {
                Sce_flag_on(0x6C);
                Sound_fade_start(0x10);
                Fade_start(0xE);
                Sce_event_start(0x46);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1a_script_nop_db8(void)
{
}

void st1a_event_43_run(STAGE_ROOM *wp)
{
    st1a_event_43_tbl[wp->routine_4](wp);
}

void st1a_event_43_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                Obj_work_flag_change(0x15E, 0x80);
                wp->work_A           = 0x80;
                st1a_event_43_cell   = Scr_cell_get(&st1a_event_43_cell_pos);
                st1a_event_43_cell_y = STAGE_CELL_TBL[st1a_event_43_cell].pos.y;
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 0;
                wp->routine_5++;
            }
            break;
        case 1:
            Sce_file_read(0xBC, 1, 1);
            wp->routine_5++;
            // fall through
        case 2:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st1a_event_43_camera;
            wp->script_A4          = st1a_event_43_script;
            wp->timer_C            = 0;
            pl->routine_0          = 3;
            pl->routine_1          = 1;
            pl->pos_438.y          = -1;
            pl->fixed_428.y        = -1 << 16;
            pl->rot_saved_y        = 0x800;
            pl->pos_438.x          = 0;
            pl->pos_438.z          = 0;
            pl->fixed_428.x        = 0;
            pl->fixed_428.z        = 0;
            pl->rot_saved_x        = 0;
            pl->rot_saved_z        = 0;
            pl->demo_seq_no        = 0x30;
            pl->flags_bd |= 0x10;
            Sce_slot_open(st1a_event_43_slots_0);
            wp->routine_4 = 1;
            wp->routine_5 = 0;
            wp->routine_6 = 0;
            wp->routine_7 = 0;
            Sce_camera_script_exec();
            Sce_script_update();
            break;
    }
}

void st1a_event_43_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
        case 2:
            wp->script_A4[1](wp);
            Sce_camera_script_exec();
            break;
        case 1:
        run:
            wp->script_A4[1](wp);
            if (!(wp->work_A & 0x80) && (wp->work_A & 1))
            {
                Fade_start(8);
                wp->routine_4 = 2;
                wp->routine_5 = 0;
            }
            Sce_camera_script_exec();
            break;
        case 3:
            if (wp->cut_no_8 != 0xFF)
            {
                goto run;
            }
            wp->routine_5 = 0;
            wp->routine_4++;
            Sce_camera_script_exec();
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
    Sce_script_update();
}

// Stores match; retail loads the shared constant 0x800 (and case 1's 1) earlier than GCC, which
// puts each right before its first use.
void st1a_event_43_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x156, 0x80);
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 1;
                STAGE_PL.pos_438.x   = 0;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.pos_438.z   = 0x800;
                STAGE_PL.fixed_428.x = 0;
                STAGE_PL.fixed_428.y = -1 << 16;
                STAGE_PL.fixed_428.z = 0x800 << 16;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_y = 0x800;
                STAGE_PL.demo_seq_no = 0;
                STAGE_PL.eyes_168    = 0;
                STAGE_PL.mouth_169   = 0;
                pl->flags_0 |= 2;
                STAGE_PL.flags_bd |= 0x10;
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                Cd_subcmd(0, 1, 0);
                if (wp->work_A & 1)
                {
                    STAGE_CELL_TBL[st1a_event_43_cell].pos.y = st1a_event_43_cell_y;
                    Map_obj_model_swap(st1a_event_43_cell, 0x31500);
                }
                Player_control_on(pl);
                wp->routine_5++;
            }
            break;
        case 1:
            Room_entry_mode     = 2;
            Room_entry_stage    = 0x1A;
            Room_entry_room     = 1;
            Room_entry_dest_y   = -1;
            Room_entry_dest_z   = 0x800;
            Room_entry_rot      = 0x800;
            Room_entry_dest_x   = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 1;
            Sound_call(0x2D, 0, 0);
            wp->flags_0 = 0;
            break;
    }
}

void st1a_event_43_script_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_6++;
            }
            break;
        case 1:
            if (wp->frame_10 >= 0x96)
            {
                Cd_xa_play_id(0x20000017);
                wp->routine_6++;
            }
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->routine_5 = 1;
                wp->routine_6 = 0;
                wp->work_A &= 0x7F;
                Sce_script_next();
            }
            break;
    }
}

void st1a_script_nop_13d4(void)
{
}

void st1a_event_43_script_step_2(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        Map_obj_model_swap(st1a_event_43_cell, 0x70000);
        for (i = 1; i < 11; i++)
        {
            Sce_slot_open(&st1a_event_43_slots_0[i]);
        }
    }
}

void st1a_event_43_script_step_3(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (wp->frame_10 == 0)
    {
        pl = &Player_work;
        pl->flags_0 &= ~2;
    }
}

void st1a_script_nop_1494(void)
{
}

void st1a_script_nop_149c(void)
{
}

void st1a_event_43_script_step_6(ST1A_ROOM *wp)
{
    STCOM_EFFECT *fx;
    sint8 i;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 0x20; i++)
        {
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0   = 1;
                fx->kind_2    = 0x1C;
                fx->variant_3 = 1;
                fx->value_C   = 0;
                fx->value_D   = i;
            }
        }
        wp->child[3]->flags_0 &= ~2;
        for (i = 0xB; i < 0xE; i++)
        {
            Sce_slot_open(&st1a_event_43_slots_0[i]);
        }
    }
}

void st1a_event_43_script_step_7(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        for (i = 4; i < 10; i++)
        {
            wp->child[i]->flags_0 &= ~2;
        }
    }
}

void st1a_script_nop_15e4(void)
{
}

void st1a_script_nop_15ec(void)
{
}

void st1a_script_nop_15f4(void)
{
}

void st1a_script_nop_15fc(void)
{
}

void st1a_script_nop_1604(void)
{
}

void st1a_event_43_script_step_13(ST1A_ROOM_LIFT *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        obj                     = wp->child_50;
        obj->position.y         = -1;
        obj->position.z         = -0xC0;
        obj->position_fixed.v.y = -1 << 16;
        obj->position.x         = 0;
        obj->position_fixed.v.x = 0;
        obj->position_fixed.v.z = -0xC0 << 16;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0;
        wp->routine_6           = 0;
    }
    switch (wp->routine_6)
    {
        case 0:
            if (wp->frame_10 == 0x96)
            {
                wp->routine_6++;
            }
            break;
        case 1:
            STAGE_CELL_TBL[st1a_event_43_cell].pos.y += 4;
            wp->slot_28->pos_38.y += 4;
            wp->slot_2C->pos_38.y += 4;
            wp->slot_4C->pos_38.y += 4;
            if (wp->frame_10 == 0x116)
            {
                wp->routine_6++;
            }
            break;
        case 2:
            wp->slot_28->flags_0 &= ~2;
            wp->slot_2C->flags_0 &= ~2;
            wp->slot_4C->flags_0 &= ~2;
            STAGE_CELL_TBL[st1a_event_43_cell].pos.y = st1a_event_43_cell_y;
            Map_obj_model_swap(st1a_event_43_cell, 0x31500);
            wp->routine_6++;
            break;
    }
}

void st1a_script_nop_17f4(void)
{
}

void st1a_script_nop_17fc(void)
{
}

void st1a_script_nop_1804(void)
{
}

void st1a_script_nop_180c(void)
{
}

void st1a_script_nop_1814(void)
{
}

void st1a_script_nop_181c(void)
{
}

void st1a_script_nop_1824(void)
{
}

void st1a_event_43_script_step_21(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.y         = -1;
        child->position.z         = -0x200;
        child->position_fixed.v.y = -0x10000;
        child->position_fixed.v.z = -0x02000000;
        child->position.x         = 0;
        child->position_fixed.v.x = 0;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x800;
        wp->routine_6             = 0;
    }
}

void st1a_script_nop_1884(void)
{
}

void st1a_script_nop_188c(void)
{
}

void st1a_script_nop_1894(void)
{
}

void st1a_event_43_script_step_25(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;
    sint8 i;

    if (wp->frame_10 == 0)
    {
        obj                     = wp->child_50;
        obj->position.y         = -1;
        obj->position.z         = 0x400;
        obj->position_fixed.v.y = 0xFFFF0000;
        obj->position.x         = 0;
        obj->position_fixed.v.x = 0;
        obj->position_fixed.v.z = 0x04000000;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0;
        for (i = 0xE; i < 0x12; i++)
        {
            Sce_slot_open(&st1a_event_43_slots_0[i]);
        }
    }
}

void st1a_script_nop_194c(void)
{
}

void st1a_event_43_script_step_27(ST1A_ROOM *wp)
{
    uint8 i;
    STAGE_OBJ *obj;
    STCOM_EFFECT *ep;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 4; i++)
        {
            obj = wp->child[i + 14];
            ep  = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 3;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = 0;
            }
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 4;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = i;
                ep->timer_E   = 0;
            }
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 4;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = i;
                ep->timer_E   = 1;
            }
        }
    }
    if (wp->frame_10 >= 5)
    {
        st1a_event_43_flicker(wp, 0);
    }
}

void st1a_event_43_script_step_28(STAGE_ROOM *wp)
{
    if (wp->frame_10 >= 5)
    {
        st1a_event_43_flicker(wp, 0);
    }
}

void st1a_event_43_script_step_29(STAGE_ROOM *wp)
{
    STCOM_EFFECT *ep;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            child         = wp->child_24;
            ep->flags_0   = 1;
            ep->kind_2    = 0x1C;
            ep->variant_3 = 2;
            ep->value_C   = child->work_id_1;
            ep->value_D   = 0;
        }
    }
    st1a_event_43_flicker(wp, 0);
}

void st1a_event_43_script_step_30(STAGE_ROOM *wp)
{
    st1a_event_43_flicker(wp, 1);
}

void st1a_event_43_script_step_31(STAGE_ROOM *wp)
{
    st1a_event_43_flicker(wp, 2);
}

void st1a_event_43_script_step_32(STAGE_ROOM *wp)
{
    STCOM_EFFECT *ep;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            child         = wp->child_24;
            ep->flags_0   = 1;
            ep->kind_2    = 0x1C;
            ep->variant_3 = 2;
            ep->value_C   = child->work_id_1;
            ep->value_D   = 1;
        }
    }
    st1a_event_43_flicker(wp, 0);
}

void st1a_event_43_script_step_33(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint16 temp_v0;

    child                     = wp->child_50;
    temp_v0                   = (uint16)child->position.z + 3;
    child->position.z         = temp_v0;
    child->position_fixed.v.z = temp_v0 << 0x10;
}

void st1a_event_43_script_step_34(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->routine_6 = 0;
    }
    switch (wp->routine_6)
    {
        case 0:
            Obj_work_flag_change(0x156, 0x80);
            Cd_subcmd(0, 1, 0);
            wp->work_A |= 0x80;
            wp->routine_6++;
            break;
        case 1:
            Sce_file_read(0xBD, 1, 1);
            wp->routine_5 = 2;
            wp->routine_6++;
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_6++;
            }
            break;
        case 3:
            if (wp->frame_10 >= 0x78)
            {
                Cd_xa_play_id(0x20000018);
                wp->routine_6++;
            }
            break;
        case 4:
            if (Sce_cd_reading() != 0)
            {
                wp->routine_5 = 3;
                wp->routine_6 = 0;
                wp->work_A &= 0x7F;
                Sce_script_next();
            }
            break;
    }
}

void st1a_event_43_script_step_35(STAGE_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 1)
    {
        for (i = 0; i < 7; i++)
        {
            Sce_slot_open(&st1a_event_43_slots_1[i]);
        }
    }
}

void st1a_script_nop_1db8(void)
{
}

void st1a_event_43_script_step_37(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position.x         = -0x1EA;
        child->position.z         = -0x99C;
        child->position_fixed.v.x = -0x01EA0000;
        child->position_fixed.v.z = -0x099C0000;
        child->position.y         = -1;
        child->position_fixed.v.y = -0x10000;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x9C8;
        child                     = wp->child_2C;
        child->position.x         = -0x19E;
        child->position.z         = -0x950;
        child->position_fixed.v.x = -0x019E0000;
        child->position.y         = -1;
        child->position_fixed.v.y = -0x10000;
        child->position_fixed.v.z = -0x09500000;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0;
    }
}

void st1a_event_43_script_step_38(ST1A_ROOM *wp)
{
    uint8 i;
    STAGE_OBJ *obj;
    STCOM_EFFECT *ep;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 4; i++)
        {
            obj = wp->child[i + 3];
            ep  = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 3;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = 0;
            }
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 4;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = i;
                ep->timer_E   = 0;
            }
            ep = Open_EFFECT_WORK();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->kind_2    = 0x1C;
                ep->variant_3 = 4;
                ep->value_C   = obj->work_id_1;
                ep->value_D   = i;
                ep->timer_E   = 1;
            }
        }
        child                     = wp->child[1];
        child->position.x         = 0x227;
        child->position.z         = -0x15A;
        child->position_fixed.v.x = 0x227 << 16;
        child->position_fixed.v.z = -0x15A << 16;
        child->position.y         = -1;
        child->position_fixed.v.y = -1 << 16;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x4AA;
        child                     = wp->child[2];
        child->position.x         = 0x182;
        child->position.z         = -0x300;
        child->position_fixed.v.x = 0x182 << 16;
        child->position_fixed.v.z = -0x300 << 16;
        child->position.y         = -1;
        child->position_fixed.v.y = -1 << 16;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x400;
    }
    st1a_event_43_flicker(wp, 1);
}

void st1a_event_43_script_step_39(STAGE_ROOM *wp)
{
    if (wp->frame_10 < 0x55)
    {
        st1a_event_43_flicker(wp, 1);
    }
}

void st1a_event_43_script_step_40(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        obj                     = wp->child_28;
        obj->position.x         = 0x300;
        obj->position.y         = -1;
        obj->position.z         = -0x100;
        obj->position_fixed.v.x = 0x03000000;
        obj->position_fixed.v.y = 0xFFFF0000;
        obj->position_fixed.v.z = 0xFF000000;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0x300;
        obj                     = wp->child_2C;
        obj->position.x         = 0x200;
        obj->position.y         = -1;
        obj->position.z         = -0x2C0;
        obj->position_fixed.v.x = 0x02000000;
        obj->position_fixed.v.y = 0xFFFF0000;
        obj->position_fixed.v.z = 0xFD400000;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0x500;
    }
}

void st1a_event_43_script_step_41(ST1A_ROOM *wp)
{
    sint8 i;
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        obj                     = wp->child[1];
        obj->position.x         = -0xC0;
        obj->position.z         = -0x140;
        obj->position_fixed.v.x = -0xC0 << 16;
        obj->position_fixed.v.z = -0x140 << 16;
        obj->position.y         = -1;
        obj->position_fixed.v.y = -1 << 16;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0xE00;
        obj                     = wp->child[2];
        obj->position.x         = 0x3C;
        obj->position.z         = -0x200;
        obj->position_fixed.v.x = 0x3C << 16;
        obj->position_fixed.v.z = -0x200 << 16;
        obj->position.y         = -1;
        obj->position_fixed.v.y = -1 << 16;
        obj->rotation.z         = 0;
        obj->rotation.x         = 0;
        obj->rotation.y         = 0x800;
        for (i = 3; i < 7; i++)
        {
            wp->child[i]->flags_0 &= ~2;
        }
    }
}

void st1a_script_nop_2198(void)
{
}

void st1a_script_nop_21a0(void)
{
}

void st1a_event_43_script_step_44(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->position.y         = -1;
        child->position.z         = 0x200;
        child->position_fixed.v.y = -0x10000;
        child->position_fixed.v.z = 0x02000000;
        child->position.x         = 0;
        child->position_fixed.v.x = 0;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x800;
    }
}

void st1a_event_43_script_step_45(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position.x         = -0x1F;
        child->position.y         = -1;
        child->position.z         = -0x200;
        child->position_fixed.v.x = -0x1F0000;
        child->position_fixed.v.y = -0x10000;
        child->position_fixed.v.z = -0x02000000;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x800;
        child                     = wp->child_2C;
        child->position.x         = 0x1F;
        child->position.y         = -1;
        child->position.z         = -0x200;
        child->position_fixed.v.x = 0x1F0000;
        child->position_fixed.v.y = -0x10000;
        child->position_fixed.v.z = -0x02000000;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x800;
    }
}

void st1a_script_nop_2288(void)
{
}

void st1a_event_43_script_step_47(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0xDC)
    {
        Fade_start(0xA);
        wp->work_A |= 0x80;
    }
}

void st1a_event_43_flicker(void *wp, sint32 arg)
{
    ST1A_TILE *tile;
    DR_MODE *mode;
    uint32 v;

    v = st1a_event_43_flicker_tbl[arg][rand() & 7];
    if (v != 0)
    {
        tile = (ST1A_TILE *)*STAGE_PACKET_PTR;
        setlen(tile, 3);
        tile->code = 0x60;
        tile->w    = 0x140;
        tile->y0   = 0;
        tile->x0   = 0;
        tile->h    = 0xF0;
        tile->r0 = tile->g0 = tile->b0 = v & 0x7F;
        tile->code |= 2;
        mode = (DR_MODE *)++*STAGE_PACKET_PTR;
        SetDrawMode(mode, 0, 0, (((v >> 7) + 1) << 5) | 0xF, NULL);
        ++*STAGE_PACKET_PTR;
        addPrim(&Disp_env_ptr->ot_74, tile);
        addPrim(&Disp_env_ptr->ot_74, mode);
    }
}

void st1a_event_44_face_eyes_set(sint32 index)
{
    st1a_event_44_pl_face.shape_0 = st1a_event_44_pl_face.prev_1 =
        st1a_event_44_pl_face.index_2 = 0;
    st1a_event_44_pl_face.eyes_8 = st1a_event_44_pl_eyes_tbl[index];
}

void st1a_event_44_face_mouth_set(sint32 index)
{
    st1a_event_44_pl_face.shape_3 = st1a_event_44_pl_face.prev_4 =
        st1a_event_44_pl_face.index_5 = 0;
    st1a_event_44_pl_face.mouth_C = st1a_event_44_pl_mouth_tbl[index];
}

void st1a_event_44_face_update(void)
{
    ST1A_PL_FACE *pl;
    ST1A_FACE2 *face;

    pl   = (ST1A_PL_FACE *)&Player_work;
    face = &st1a_event_44_pl_face;
    if (face->eyes_8[face->index_2 + 1] != 0x7E)
    {
        if (face->eyes_8[face->index_2 + 1] == 0x7F)
        {
            face->index_2 = 0;
        }
        else
        {
            face->index_2++;
        }
    }
    face->prev_1 = face->shape_0 = face->eyes_8[face->index_2];
    if (face->mouth_C[face->index_5 + 1] != 0x7E)
    {
        if (face->mouth_C[face->index_5 + 1] == 0x7F)
        {
            face->index_5 = 0;
        }
        else
        {
            face->index_5++;
        }
    }
    face->prev_4 = face->shape_3 = face->mouth_C[face->index_5];
    pl->eyes_168  = face->shape_0;
    pl->mouth_169 = face->shape_3;
}

void st1a_event_44_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x1A;
    Room_entry_room     = arg0;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st1a_event_44_glow_draw(sint32 x, sint32 y, sint16 radius, sint16 shade)
{
    ST1A_POLY_G3 *p;
    DR_MODE *mode;
    sint32 i;

    for (i = 0; i < 24; i++)
    {
        p = *ST1A_POLY_G3_PTR;
        setlen(p, 6);
        p->code = 0x30;
        SetSemiTrans(p, 1);
        p->x0 = x;
        p->y0 = y;
        p->x1 = x + (radius * rcos(i * 0xAA) >> 12);
        p->y1 = y + (radius * rsin(i * 0xAA) >> 12);
        p->x2 = x + (radius * rcos((i + 1) * 0xAA) >> 12);
        p->y2 = y + (radius * rsin((i + 1) * 0xAA) >> 12);
        p->r0 = shade;
        p->r1 = 0;
        p->r2 = 0;
        p->g0 = 0;
        p->g1 = 0;
        p->g2 = 0;
        p->b0 = 0;
        p->b1 = 0;
        p->b2 = 0;
        ++*ST1A_POLY_G3_PTR;
        addPrim(&Disp_env_ptr->ot_74, p);
    }
    mode = *ST1A_MODE_PTR;
    SetDrawMode(mode, 0, 0, 0x2F, NULL);
    ++*ST1A_MODE_PTR;
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st1a_wall_shards_open(ST1A_ROOM_FX *wp, uint8 variant)
{
    STAGE_FX *ep;

    ep = (STAGE_FX *)Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0x20;
        ep->variant_3 = variant;
        ep->flags_6 |= 0x20;
        wp->fx_A0 = ep;
    }
}

void st1a_event_44_script_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            Cd_read_comb(0x13);
            st1a_event_44_skip |= 0x80;
            wp->routine_5++;
            wp->routine_6++;
            break;
        case 1:
            if (Cd_read_sync2() == 0)
            {
                st1a_event_44_skip &= ~0x80;
                wp->routine_5++;
                wp->routine_6++;
            }
            break;
        case 2:
            if (wp->frame_10 >= 0xB4)
            {
                Cd_xa_play_id(0x2001001F);
                st1a_event_44_skip |= 0x80;
                wp->routine_5--;
                wp->routine_6++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                st1a_event_44_skip &= ~0x80;
                wp->routine_6 = 0;
                wp->routine_5++;
                Sce_script_next();
            }
            break;
    }
}

void st1a_event_44_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;
    sint32 temp_v1;

    temp_v1 = wp->frame_10;
    switch (temp_v1)
    {
        case 0:
            child            = wp->child_24;
            child->routine_1 = 0;
            return;
        case 30:
        case 40:
            other = wp->child_24;
            other->routine_1++;
            return;
    }
}

void st1a_event_44_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;
    sint32 temp_v1;

    temp_v1 = wp->frame_10;
    switch (temp_v1)
    {
        case 0x0:
            child            = wp->child_24;
            child->routine_1 = 0;
            return;
        case 0x78:
            other = wp->child_24;
            other->routine_1++;
            return;
    }
}

void st1a_event_44_script_step_3(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_50 *obj;
    sint32 i;

    pl = &STAGE_PL;
    switch (wp->frame_10)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                obj = Open_WORK_50();
                if (obj != NULL)
                {
                    obj->kind_2    = 0x37;
                    obj->variant_3 = i + 4;
                    obj->pos_38.x  = i * 0x400 - 0x200;
                    obj->pos_38.y  = -0xC0;
                    obj->pos_38.z  = -0x300;
                    obj->flags_0 |= 1;
                }
            }
            pl->routine_0   = 3;
            pl->routine_1   = 1;
            pl->pos_438.y   = -0xC1;
            pl->pos_438.z   = 0x898;
            pl->rot_saved_y = 0x800;
            pl->demo_seq_no = 0x84;
            pl->pos_438.x   = 0;
            pl->rot_saved_x = 0;
            pl->rot_saved_z = 0;
            pl->ride_flag   = 0;
            pl->air_flag    = 0;
            pl->flags_0 |= 3;
            pl->flags_bd |= 0x10;
            pl->fixed_428.x = pl->pos_438.x << 16;
            pl->fixed_428.y = pl->pos_438.y << 16;
            pl->fixed_428.z = pl->pos_438.z << 16;
            st1a_event_44_face_mouth_set(0);
            st1a_event_44_face_eyes_set(0);
            break;
        case 0x50:
            st1a_event_44_face_eyes_set(3);
            STAGE_PL.demo_seq_no = 0x85;
            break;
    }
    st1a_event_44_face_update();
}

void st1a_event_44_script_step_4(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            wp->child_24->routine_1 = 0;
            st1a_event_44_face_mouth_set(1);
            st1a_event_44_face_eyes_set(1);
            break;
        case 0x3C:
            wp->child_24->routine_1++;
            break;
        case 0x64:
            st1a_event_44_face_eyes_set(4);
            break;
    }
    st1a_event_44_face_update();
}

void st1a_event_44_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
    }
}

void st1a_event_44_script_step_6(ST1A_ROOM_FX *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        st1a_event_44_entry_set(0xE);
        Map_layer_tbl[0].flags_0  = 3;
        Map_layer_tbl[0].pos_C.y  = 0xE0;
        Map_layer_tbl[0].pos_C.x  = 0;
        Map_layer_tbl[0].fpos_4.x = 0;
        Map_layer_tbl[0].fpos_4.y = 0xE00000;
        st1a_wall_shards_open(wp, 0);
        obj             = Sce_slot_open(&st1a_event_44_slots_1);
        obj->rotation.z = 0x140;
        wp->child_24->flags_0 &= ~2;
        STAGE_PL_OBJ->flags_0 &= ~2;
    }
    else if (wp->frame_10 < 0x168)
    {
        STAGE_MODEL_TBL[0].fpos_4.y += -43690.88512;
    }
}

void st1a_event_44_script_step_7(ST1A_ROOM_FX *wp)
{
    sint16 alpha;

    if (wp->frame_10 == 0)
    {
        Close_EFFECT_WORK(wp->fx_A0);
        st1a_wall_shards_open(wp, 1);
        wp->child_28->rotation.y = 0x80;
        Map_layer_tbl[0].flags_0 = 0;
        alpha                    = 0;
    }
    else if (wp->frame_10 < 0x20)
    {
        alpha = wp->frame_10 * 8;
    }
    else if (wp->frame_10 < 0x40)
    {
        alpha = 0xFF;
    }
    else if (wp->frame_10 < 0x60)
    {
        alpha = 0xFF - (wp->frame_10 - 0x40) * 8;
    }
    else
    {
        alpha = 0;
    }
    st1a_event_44_glow_draw(0xAA, 0x6C, 0x1E, alpha);
}

void st1a_event_44_script_step_8(ST1A_ROOM_FX *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        Close_EFFECT_WORK(wp->fx_A0);
        st1a_wall_shards_open(wp, 2);
        wp->child_28->rotation.y = 0x800;
        obj                      = Sce_slot_open(&st1a_event_44_slots_2);
        obj->u_C.b.byte_C        = wp->child_28->work_id_1;
        obj->vel_z_48.value      = 0;
    }
    else
    {
        wp->child_2C->vel_z_48.value += 0x10;
    }
}

void st1a_event_44_script_step_9(ST1A_ROOM_FX *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_28);
        Close_WORK_50(wp->child_2C);
        Close_EFFECT_WORK(wp->fx_A0);
        st1a_wall_shards_open(wp, 3);
        obj                       = Sce_slot_open(&st1a_event_44_slots_3);
        obj->routine_1            = 1;
        obj->vel_z_48.value       = 0;
        Map_layer_tbl[1].flags_0  = 3;
        Map_layer_tbl[1].pos_C.x  = 0;
        Map_layer_tbl[1].pos_C.y  = 0;
        Map_layer_tbl[1].fpos_4.x = 0;
        Map_layer_tbl[1].fpos_4.y = 0;
    }
    else
    {
        wp->child_28->vel_z_48.value += 0x30;
    }
}

void st1a_event_44_script_step_10(ST1A_ROOM_FX *wp)
{
    STAGE_OBJ *obj;

    if (wp->frame_10 == 0)
    {
        Close_WORK_50(wp->child_28);
        Close_EFFECT_WORK(wp->fx_A0);
        obj                       = Sce_slot_open(&st1a_event_44_slots_4);
        obj->routine_1            = 2;
        obj->vel_z_48.value       = 0;
        Map_layer_tbl[1].flags_0  = 0;
        Map_layer_tbl[2].flags_0  = 3;
        Map_layer_tbl[2].pos_C.x  = 0;
        Map_layer_tbl[2].pos_C.y  = 0;
        Map_layer_tbl[2].fpos_4.x = 0;
        Map_layer_tbl[2].fpos_4.y = 0;
    }
    else
    {
        wp->child_28->vel_z_48.value += 8;
    }
}

void st1a_event_44_script_step_11(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_50(wp->child_28);
        Map_layer_tbl[2].flags_0 = 0;
        st1a_event_44_entry_set(10);
    }
}

void st1a_event_44_script_step_12(ST1A_ROOM *wp)
{
    STAGE_OBJ *slot;

    if (wp->frame_10 == 0)
    {
        st1a_event_44_entry_set(0xD);
        Map_layer_tbl[3].flags_0 = 3;
        Sce_slot_open(&st1a_event_44_slots_5[0]);
        Sce_slot_open(&st1a_event_44_slots_5[1]);
        Sce_slot_open(&st1a_event_44_slots_5[2]);
        Sce_slot_open(&st1a_event_44_slots_5[3]);
        Sce_slot_open(&st1a_event_44_slots_5[4]);
        Sce_slot_open(&st1a_event_44_slots_5[5]);
        slot            = Sce_slot_open(&st1a_event_44_slots_5[6]);
        slot->routine_1 = 3;
    }
}

void st1a_event_44_script_step_13(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_50(wp->child_40);
    }
    else if (wp->frame_10 == 0x78)
    {
        Fade_start(8);
    }
}

void st1a_event_44_script_step_14(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            Map_layer_tbl[3].flags_0 = 0;
            Close_EM_WORK(wp->child_28);
            Close_EM_WORK(wp->child_2C);
            Close_EM_WORK(wp->child_30);
            Close_EM_WORK(wp->child_34);
            Close_EM_WORK(wp->child_38);
            Close_EM_WORK(wp->child_3C);
            st1a_event_44_entry_set(0xF);
            wp->child_24->flags_0 |= 2;
            wp->child_24->routine_1  = 0;
            wp->child_24->position.y = -0x15;
            Fade_start(2);
            break;
        case 1:
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.y   = -1;
            STAGE_PL.pos_438.z   = 0x898;
            STAGE_PL.fixed_428.y = -1 << 16;
            STAGE_PL.fixed_428.z = 0x898 << 16;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.pos_438.x   = 0;
            STAGE_PL.fixed_428.x = 0;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.demo_seq_no = 0x30;
            STAGE_PL.flags_bd |= 0x10;
            break;
    }
}

void st1a_event_44_script_step_15(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 0:
            pl->flags_0 |= 2;
            st1a_event_44_face_mouth_set(2);
            st1a_event_44_face_eyes_set(2);
            wp->child_24->routine_1 = 0;
            break;
        case 0x78:
            st1a_event_44_face_eyes_set(5);
            break;
        case 0xF0:
            st1a_event_44_face_mouth_set(3);
            break;
        case 0x127:
            st1a_event_44_face_eyes_set(5);
            st1a_event_44_face_mouth_set(2);
            break;
    }
    st1a_event_44_face_update();
}

void st1a_event_44_script_step_16(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;
    sint32 temp_v1;

    temp_v1 = wp->frame_10;
    switch (temp_v1)
    {
        case 0:
            child            = wp->child_24;
            child->routine_1 = 0;
            return;
        case 30:
            other = wp->child_24;
            other->routine_1++;
            return;
    }
}

void st1a_event_44_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            Sound_call(0x2E, 1, 0);
            pl->flags_0 &= ~2;
            Obj_work_flag_change(0x17E, 0x80);
            Sce_camera_start(0, 0, 0);
            st1a_event_44_entry_set(2);
            Sce_script_timer_clear();
            Sce_camera_work.cmd_C0 = st1a_event_44_camera;
            wp->script_A4          = st1a_event_44_script;
            wp->timer_C            = 0;
            Sce_slot_open(&st1a_event_44_slots_0);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                Obj_work_flag_change(0x100, 0x80);
                wp->routine_5++;
            }
            break;
        case 2:
            st1a_event_44_skip = 0;
            wp->routine_5      = 0;
            wp->routine_6      = 0;
            wp->routine_7      = 0;
            wp->routine_4++;
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st1a_event_44_step_1(STAGE_ROOM *wp)
{
    sint32 flags;

    switch (wp->routine_5)
    {
        case 0:
            wp->script_A4[1](wp);
            flags = st1a_event_44_skip;
            flags &= 0x81;
            if (flags == 1)
            {
                st1a_event_44_skip |= 2;
                Fade_start(8);
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            break;
        case 1:
            wp->script_A4[1](wp);
            Sce_camera_script_exec();
            break;
        case 2:
            if (wp->cut_no_8 == 0xFF)
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            else
            {
                wp->script_A4[1](wp);
                if ((st1a_event_44_skip & 0x81) == 1)
                {
                    Fade_start(8);
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            Sce_camera_script_exec();
            break;
    }
    if (Sce_skip_check() != 0)
    {
        st1a_event_44_skip |= 1;
    }
    Sce_script_update();
}

void st1a_event_44_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                STAGE_PL.routine_0       = 3;
                STAGE_PL.routine_1       = 1;
                STAGE_PL.pos_438.y       = -1;
                STAGE_PL.fixed_428.y     = -1 << 16;
                Map_layer_tbl[0].flags_0 = 0;
                Map_layer_tbl[1].flags_0 = 0;
                Map_layer_tbl[2].flags_0 = 0;
                Map_layer_tbl[3].flags_0 = 0;
                STAGE_PL.pos_438.x       = 0;
                STAGE_PL.pos_438.z       = 0;
                STAGE_PL.fixed_428.x     = 0;
                STAGE_PL.fixed_428.z     = 0;
                STAGE_PL.rot_saved_z     = 0;
                STAGE_PL.rot_saved_x     = 0;
                STAGE_PL.rot_saved_y     = 0x800;
                STAGE_PL.demo_seq_no     = 0;
                STAGE_PL.eyes_168        = 0;
                STAGE_PL.mouth_169       = 0;
                STAGE_PL.flags_bd |= 0x10;
                Cd_subcmd(0, 1, 0);
                if (st1a_event_44_skip & 2)
                {
                    Obj_work_flag_change(0x17E, 0x80);
                    Cd_read_comb(0x13);
                }
                wp->routine_5++;
            }
            break;
        case 1:
            if (st1a_event_44_skip & 2)
            {
                wp->routine_5 = 2;
            }
            else
            {
                wp->routine_5 = 3;
            }
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_5++;
            }
            break;
        case 3:
            pl->flags_0 |= 3;
            if (!(st1a_event_44_skip & 2))
            {
                Obj_work_flag_change(0x17E, 0x80);
            }
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            if (st1a_event_44_skip != 0)
            {
                Fade_start(0);
            }
            Room_entry_mode     = -1;
            Room_entry_fade_in  = 0xFF;
            Room_entry_stage    = 0x1A;
            Room_entry_room     = 0xF;
            Room_entry_dest_y   = -1;
            Room_entry_dest_x   = 0;
            Room_entry_dest_z   = 0;
            Room_entry_rot      = 0x800;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            st1a_w5a4_13_02_open();
            Player_control_on(pl);
            wp->flags_0 = 0;
            break;
    }
}

void st1a_event_44_run(STAGE_ROOM *wp)
{
    st1a_event_44_tbl[wp->routine_4](wp);
}

void st1a_event_45_face_eyes_set(sint32 index)
{
    st1a_event_45_pl_face.shape_0 = st1a_event_45_pl_face.prev_1 =
        st1a_event_45_pl_face.index_2 = 0;
    st1a_event_45_pl_face.eyes_8 = st1a_event_45_pl_eyes_tbl[index];
}

void st1a_event_45_face_mouth_set(sint32 index)
{
    st1a_event_45_pl_face.shape_3 = st1a_event_45_pl_face.prev_4 =
        st1a_event_45_pl_face.index_5 = 0;
    st1a_event_45_pl_face.mouth_C = st1a_event_45_pl_mouth_tbl[index];
}

void st1a_event_45_face_update(void)
{
    ST1A_PL_FACE *pl;
    ST1A_FACE2 *face;

    pl   = (ST1A_PL_FACE *)&Player_work;
    face = &st1a_event_45_pl_face;
    if (face->eyes_8[face->index_2 + 1] != 0x7E)
    {
        if (face->eyes_8[face->index_2 + 1] == 0x7F)
        {
            face->index_2 = 0;
        }
        else
        {
            face->index_2++;
        }
    }
    face->prev_1 = face->shape_0 = face->eyes_8[face->index_2];
    if (face->mouth_C[face->index_5 + 1] != 0x7E)
    {
        if (face->mouth_C[face->index_5 + 1] == 0x7F)
        {
            face->index_5 = 0;
        }
        else
        {
            face->index_5++;
        }
    }
    face->prev_4 = face->shape_3 = face->mouth_C[face->index_5];
    pl->eyes_168  = face->shape_0;
    pl->mouth_169 = face->shape_3;
}

void st1a_event_45_entry_set(uint8 arg0, sint16 arg1, sint16 arg2, sint16 arg3, uint16 arg4)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x1A;
    Room_entry_room     = arg0;
    Room_entry_dest_x   = arg1;
    Room_entry_dest_y   = arg2;
    Room_entry_dest_z   = arg3;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    Room_entry_rot      = (sint16)arg4;
}

void st1a_event_45_darken(uint8 shade)
{
    ST1A_TILE *tile;
    DR_MODE *mode;

    tile = *ST1A_TILE_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->r0   = shade;
    tile->g0   = shade;
    tile->b0   = shade;
    tile->code |= 2;
    mode = (DR_MODE *)++*ST1A_TILE_PTR;
    SetDrawMode(mode, 0, 0, 0x4F, NULL);
    ++*ST1A_MODE_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st1a_event_45_script_1_step_0(STAGE_ROOM *wp)
{
    ST1A_JOINTS_OBJ *obj;
    STCOM_EFFECT *ep;
    uint16 rnd;
    uint8 joint;

    switch (wp->routine_6)
    {
        case 1:
            Fade_start(0xF);
            st1a_event_45_skip |= 0x80;
            wp->routine_6++;
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Close_WORK_5A4(wp->child_24);
                Obj_work_flag_change(0x60, 0x80);
                wp->work_A = 0x3C;
                wp->routine_6++;
                break;
            }
            // fall through
        case 0:
            if (wp->frame_10 >= 0xC9)
            {
                rnd = *(uint16 *)0x1F800002;
                if (!(rnd & 3))
                {
                    obj   = (ST1A_JOINTS_OBJ *)wp->child_24;
                    joint = (rnd >> 2) % 14;
                    ep    = Open_EFFECT_WORK();
                    if (ep != NULL)
                    {
                        ep->flags_0         = 5;
                        ep->kind_2          = 0x80;
                        ep->variant_3       = 2;
                        ep->value_D         = 3;
                        ep->value_C         = 0;
                        ep->timer_E         = 0;
                        ep->sprite.position = obj->joints_180[joint];
                    }
                }
            }
            break;
        case 3:
            if (--wp->work_A == 0)
            {
                wp->routine_6++;
            }
            break;
        case 4:
            Cd_read_comb(0xBF);
            wp->routine_5++;
            wp->routine_6++;
            break;
        case 5:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x20010022);
                wp->routine_6++;
            }
            break;
        case 6:
            if (Sce_cd_reading() != 0)
            {
                Fade_start(7);
                Sce_script_next();
                wp->routine_6 = 0;
            }
            break;
    }
}

void st1a_event_45_script_1_step_1(ST1A_ROOM_FX *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_SVECTOR pos;

    pl = &Player_work;
    switch (wp->routine_6)
    {
        case 0:
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.x   = 0;
            STAGE_PL.pos_438.y   = -0xC1;
            STAGE_PL.pos_438.z   = 0x5DC;
            STAGE_PL.fixed_428.x = 0;
            STAGE_PL.fixed_428.y = -0xC1 << 16;
            STAGE_PL.fixed_428.z = 0x5DC << 16;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.demo_seq_no = 0x80;
            STAGE_PL.ride_flag   = 0;
            STAGE_PL.air_flag    = 0;
            pl->flags_0 |= 3;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_45_face_mouth_set(0);
            st1a_event_45_face_eyes_set(0);
            pos.x     = 0x96;
            pos.y     = -0xC1;
            pos.z     = 0x5DC;
            wp->fx_A0 = st1a_smoke_column_open(&pos, 0xA, 1, 0x14, -3, 1, 1);
            pos.x     = 0;
            pos.y     = -0xC1;
            pos.z     = 0x898;
            wp->fx_9C = st1a_smoke_column_open(&pos, 4, 2, 0x14, -3, 1, 0);
            pos.x     = -0x96;
            pos.y     = -0xC1;
            pos.z     = 0x960;
            wp->fx_98 = st1a_smoke_column_open(&pos, 0xA, 1, 0x14, -3, 1, 0);
            wp->routine_6++;
            break;
        case 1:
            pl->flags_0 &= ~1;
            wp->routine_6++;
            break;
        case 2:
            if (Fade_busy == 0)
            {
                st1a_event_45_face_eyes_set(4);
                wp->routine_5++;
                st1a_event_45_skip &= ~0x80;
                wp->routine_6++;
            }
            break;
    }
    st1a_event_45_face_update();
    switch (wp->frame_10)
    {
        case 0x1E:
            st1a_smoke_column_spark_open(0, 0x50, 0, 0xF, 0x80, 3);
            break;
        case 0x28:
            st1a_smoke_column_spark_open(0, 0x28, 3, 0x14, 0x60, 4);
            break;
        case 0x2D:
            st1a_smoke_column_spark_open(0, 0x50, 2, 0x14, 0x80, 4);
            // fall through
        case 0x41:
            st1a_smoke_column_spark_open(0, 0x32, 1, 0x14, 0x80, 6);
            break;
    }
    if (wp->frame_10 > 0x1E && wp->frame_10 < 0x5A)
    {
        wp->fx_A0->timer_D++;
    }
    else if (wp->frame_10 == 0x5A)
    {
        Close_EFFECT_WORK(wp->fx_A0);
    }
}

void st1a_event_45_script_1_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    switch (wp->frame_10)
    {
        case 0:
            pl            = &Player_work;
            wp->routine_6 = 0;
            pl->flags_0 |= 1;
            st1a_event_45_face_mouth_set(4);
            st1a_event_45_face_eyes_set(1);
            break;
        case 15:
            st1a_event_45_face_mouth_set(1);
            break;
    }
    st1a_event_45_face_update();
}

void st1a_event_45_script_1_step_3(ST1A_ROOM_FX *wp)
{
    if (wp->frame_10 == 0)
    {
        st1a_event_45_entry_set(2, 0, 0, 0, 0);
        Sce_slot_open(&st1a_event_45_slots_1);
    }
    else if (wp->frame_10 < 0x40)
    {
        wp->fx_9C->timer_D++;
        wp->fx_98->timer_D++;
    }
    else if (wp->frame_10 == 0x40)
    {
        Close_EFFECT_WORK(wp->fx_9C);
        Close_EFFECT_WORK(wp->fx_98);
    }
}

void st1a_script_nop_4370(void)
{
}

void st1a_event_45_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;

    obj = wp->child_24;
    if (wp->frame_10 == 0)
    {
        st1a_event_45_entry_set(0xB, 0, 0, 0, 0);
        Player_work.flags_0 &= ~2;
        Sce_slot_open(st1a_event_45_slots_2);
        obj->position.y         = -0x64;
        obj->position.x         = 0;
        obj->position.z         = -0xC8;
        obj->vel_xy_44.half[1]  = -0x18;
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
    }
}

void st1a_event_45_script_1_step_6(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_6)
    {
        case 0:
            wp->child_28->flags_0 &= ~2;
            wp->child_24->flags_0 &= ~2;
            wp->child_24->vel_xy_44.half[1] = 0;
            st1a_event_45_entry_set(2, 0, -0xC1, 0x780, 0x800);
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.y   = -0xC1;
            STAGE_PL.pos_438.z   = 0x780;
            STAGE_PL.fixed_428.y = -0xC1 << 16;
            STAGE_PL.fixed_428.z = 0x780 << 16;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.pos_438.x   = 0;
            STAGE_PL.fixed_428.x = 0;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.demo_seq_no = 0x81;
            STAGE_PL.ride_flag   = 0;
            STAGE_PL.air_flag    = 0;
            pl->flags_0 |= 3;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_45_face_mouth_set(2);
            st1a_event_45_face_eyes_set(2);
            wp->routine_6++;
            break;
        case 1:
            STAGE_PL.flags_bd |= 0x10;
            STAGE_PL.pos_438.z += 0xA;
            STAGE_PL.fixed_428.z = STAGE_PL.pos_438.z << 16;
            if (wp->frame_10 == 0x10)
            {
                STAGE_PL.demo_seq_no = 0x82;
            }
            else if (wp->frame_10 == 0x1C)
            {
                wp->routine_6++;
            }
            break;
        case 2:
            if (wp->frame_10 == 0x28)
            {
                st1a_event_45_face_eyes_set(5);
            }
            break;
    }
    st1a_event_45_face_update();
}

void st1a_event_45_script_1_step_7(STAGE_ROOM *wp)
{
    ST1A_OBJ *obj;

    obj = (ST1A_OBJ *)wp->child_24;
    switch (wp->frame_10)
    {
        case 0:
            wp->routine_6 = 0;
            st1a_event_45_entry_set(0xB, 0, 0, 0, 0);
            Player_work.flags_0 &= ~2;
            wp->child_28->flags_0 |= 2;
            obj->position.y        = -0x12C;
            obj->position.z        = -0x96;
            obj->vel_xy_44.half[1] = -0x18;
            obj->position.x        = 0;
            obj->vel_xy_44.half[0] = 0;
            obj->flags_0 |= 2;
            obj->position_fixed.v.x = obj->position.x << 16;
            obj->position_fixed.v.y = obj->position.y << 16;
            obj->position_fixed.v.z = obj->position.z << 16;
            break;
        case 0x6E:
            obj->vel_xy_44.half[0] = -0x18;
            // fall through
        case 0x50:
            obj->vel_xy_44.half[1] = 0;
            break;
    }
}

void st1a_event_45_script_1_step_8(STAGE_ROOM *wp)
{
    ST1A_OBJ *obj;

    obj = (ST1A_OBJ *)wp->child_24;
    switch (wp->frame_10)
    {
        case 0:
            obj->position.y          = -0x190;
            obj->position.z          = -0x50;
            obj->u_F8.part[0].hide_3 = -1;
            obj->u_F8.part[2].hide_3 = -1;
            obj->u_F8.part[3].hide_3 = -1;
            obj->vel_xy_44.half[1]   = 4;
            obj->position.x          = 0;
            obj->vel_xy_44.half[0]   = 0;
            obj->flags_0 |= 2;
            obj->position_fixed.v.x = obj->position.x << 16;
            obj->position_fixed.v.y = obj->position.y << 16;
            obj->position_fixed.v.z = obj->position.z << 16;
            break;
        case 30:
            obj->vel_xy_44.half[1] = 0;
            break;
    }
}

void st1a_event_45_script_1_step_9(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;

    switch (wp->routine_6)
    {
        case 0:
            Close_WORK_50(wp->child_28);
            Close_EM_WORK(wp->child_24);
            Sce_slot_open(&st1a_event_45_slots_3);
            wp->routine_6++;
            break;
        case 1:
            if (wp->frame_10 < 0x96)
            {
                pos.x = -0xF9;
                pos.y = -1;
                pos.z = -0x12;
                STAGE_CELL_TBL[Scr_cell_get(&pos)].pos.x -= 2;
                pos.x = 0xF9;
                pos.y = -1;
                pos.z = -0x12;
                STAGE_CELL_TBL[Scr_cell_get(&pos)].pos.x += 2;
            }
            else
            {
                wp->routine_6++;
            }
            break;
    }
}

void st1a_event_45_script_1_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 temp_a1;

    temp_a1 = wp->frame_10;
    child   = wp->child_24;
    switch (temp_a1)
    {
        case 0x0:
            wp->routine_6 = 0;
            return;
        case 0x96:
            child->vel_xy_44.words.fraction = 0x50;
            child->u_C.b.byte_C             = 1;
            child->u_C.b.byte_D             = 0x15;
            return;
    }
}

void st1a_event_45_script_1_step_11(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 0:
            wp->child_24->flags_0 &= ~2;
            st1a_event_45_entry_set(2, 0, -0xC1, 0x898, 0x800);
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.y   = -0xC1;
            STAGE_PL.pos_438.z   = 0x898;
            STAGE_PL.fixed_428.y = -0xC1 << 16;
            STAGE_PL.fixed_428.z = 0x898 << 16;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.pos_438.x   = 0;
            STAGE_PL.fixed_428.x = 0;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.demo_seq_no = 0x83;
            STAGE_PL.ride_flag   = 0;
            STAGE_PL.air_flag    = 0;
            pl->flags_0 |= 3;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_45_face_mouth_set(3);
            st1a_event_45_face_eyes_set(3);
            break;
        case 0x3C:
            st1a_event_45_face_eyes_set(6);
            break;
    }
    st1a_event_45_face_update();
    st1a_event_45_darken(0x50);
}

void st1a_event_45_script_1_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;
    STCOM_SVECTOR pos;

    obj = wp->child_24;
    if (wp->frame_10 == 0)
    {
        st1a_event_45_entry_set(0xB, 0, 0, 0, 0);
        obj->position.y        = -1;
        obj->position.z        = -0x15E;
        obj->u_C.b.byte_C      = 1;
        obj->u_C.b.byte_D      = 0x14;
        obj->position.x        = 0;
        obj->vel_xy_44.half[0] = 0;
        obj->flags_0 |= 2;
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
    }
    pos.x = -0xF9;
    pos.y = -1;
    pos.z = -0x12;
    STAGE_CELL_TBL[Scr_cell_get(&pos)].pos.x += 3;
    pos.x = 0xF9;
    pos.y = -1;
    pos.z = -0x12;
    STAGE_CELL_TBL[Scr_cell_get(&pos)].pos.x -= 3;
}

void st1a_event_45_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            STAGE_PL.weapon_right_no = 0;
            pl->flags_0 &= ~2;
            Obj_work_flag_change(0x7E, 0x80);
            Sce_camera_start(0, 0, 0);
            st1a_event_45_entry_set(0xF, 0, 0, 0, 0);
            Sce_camera_work.cmd_C0 = st1a_event_45_camera_0;
            wp->script_A4          = st1a_event_45_script_0;
            wp->timer_C            = 0;
            Sce_slot_open(&st1a_event_45_slots_0);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                wp->routine_5++;
            }
            break;
        case 2:
            st1a_event_45_skip = 0;
            Cd_xa_play_id(0x20010021);
            wp->routine_5 = 0;
            wp->routine_6 = 0;
            wp->routine_7 = 0;
            wp->routine_4++;
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st1a_event_45_step_1(STAGE_ROOM *wp)
{
    sint32 flags;

    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_script_exec();
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st1a_event_45_camera_1;
                st1a_event_45_skip &= ~0x80;
                wp->script_A4 = st1a_event_45_script_1;
                wp->routine_5++;
            }
            break;
        case 1:
            wp->script_A4[1](wp);
            flags = st1a_event_45_skip;
            flags &= 0x81;
            if (flags == 1)
            {
                st1a_event_45_skip |= 2;
                Fade_start(8);
                Obj_work_flag_change(0x17E, 0x80);
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            break;
        case 2:
            wp->script_A4[1](wp);
            Sce_camera_script_exec();
            break;
        case 3:
            if (wp->cut_no_8 == 0xFF)
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            else
            {
                wp->script_A4[1](wp);
                if ((st1a_event_45_skip & 0x81) == 1)
                {
                    Fade_start(8);
                    Obj_work_flag_change(0x17E, 0x80);
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            Sce_camera_script_exec();
            break;
    }
    if (Sce_skip_check() != 0)
    {
        st1a_event_45_skip |= 1;
    }
    Sce_script_update();
}

void st1a_event_45_step_2(ST1A_ROOM_A0 *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_SVECTOR pos;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                STAGE_PL.routine_0   = 3;
                STAGE_PL.routine_1   = 1;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.fixed_428.y = -1 << 16;
                STAGE_PL.pos_438.x   = 0;
                STAGE_PL.pos_438.z   = 0;
                STAGE_PL.fixed_428.x = 0;
                STAGE_PL.fixed_428.z = 0;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_y = 0x800;
                STAGE_PL.demo_seq_no = 0;
                STAGE_PL.eyes_168    = 0;
                STAGE_PL.mouth_169   = 0;
                pl->flags_0 |= 3;
                STAGE_PL.flags_bd |= 0x10;
                Cd_subcmd(0, 1, 0);
                if (st1a_event_45_skip & 2)
                {
                    Cd_read_comb(0xBF);
                }
                wp->routine_5++;
            }
            break;
        case 1:
            if (st1a_event_45_skip & 2)
            {
                wp->routine_5 = 2;
            }
            else
            {
                wp->routine_5 = 3;
            }
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(st1a_event_45_skip & 2))
            {
                Obj_work_flag_change(0x17E, 0x80);
            }
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            if (st1a_event_45_skip != 0)
            {
                Fade_start(0);
            }
            pos.x = -0x100;
            pos.y = 0;
            pos.z = 0xB00;
            Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x40A00);
            Map_obj_model_swap(Scr_map_cell_get(0xF, &pos), 0x40A00);
            pos.x = 0x100;
            pos.y = 0;
            pos.z = 0xB00;
            Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x40B00);
            Map_obj_model_swap(Scr_map_cell_get(0xF, &pos), 0x40B00);
            Room_entry_mode     = -1;
            Room_entry_stage    = 0x1A;
            Room_entry_room     = 0xF;
            Room_entry_dest_y   = -1;
            Room_entry_rot      = 0x800;
            Room_entry_dest_x   = 0;
            Room_entry_dest_z   = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 0xFF;
            wp->obj_A0          = st1a_w5a4_16_open();
            Sound_call(0x2F, 1, 0);
            Player_control_on(pl);
            wp->flags_0 = 0;
            break;
    }
}

void st1a_event_45_run(STAGE_ROOM *wp)
{
    st1a_event_45_tbl[wp->routine_4](wp);
}

void st1a_event_46_run(STAGE_ROOM *wp)
{
    st1a_event_46_tbl[wp->routine_4](wp);
}

void st1a_event_46_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                wp->routine_5++;
            }
            break;
        case 1:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Sce_file_read(0xC0, 1, 1);
                Gauge_clear();
                wp->work_A = 0x80;
                wp->routine_5++;
            }
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x2000001F);
                wp->routine_5++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st1a_event_46_camera;
                wp->script_A4          = st1a_event_46_script;
                wp->timer_C            = 0;
                pl->routine_0          = 3;
                pl->routine_1          = 1;
                pl->pos_438.x          = 0x80;
                pl->pos_438.y          = -1;
                pl->pos_438.z          = 0x580;
                pl->fixed_428.x        = 0x80 << 16;
                pl->fixed_428.y        = -1 << 16;
                pl->fixed_428.z        = 0x580 << 16;
                pl->rot_saved_y        = 0x800;
                pl->rot_saved_x        = 0;
                pl->rot_saved_z        = 0;
                pl->demo_seq_no        = 0x30;
                pl->weapon_right_no    = 0;
                pl->flags_bd |= 0x10;
                st1a_event_46_face_eyes_set(0);
                st1a_event_46_face_mouth_set(0);
                Sce_camera_script_exec();
                Sce_script_update();
                wp->routine_5++;
            }
            break;
        case 4:
            Fade_start(6);
            st1a_event_46_face_update();
            Sce_camera_script_exec();
            Sce_script_update();
            wp->routine_4 = 1;
            wp->routine_5 = 0;
            wp->routine_6 = 0;
            wp->routine_7 = 0;
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
}

void st1a_event_46_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 1:
            wp->script_A4[1](wp);
            break;
        case 2:
            if (wp->cut_no_8 == 0xFF)
            {
                wp->routine_4 = 2;
                wp->routine_5 = 0;
                break;
            }
            // fall through
        case 0:
            wp->script_A4[1](wp);
            if (!(wp->work_A & 0x80) && (wp->work_A & 1))
            {
                Fade_start(8);
                wp->routine_4 = 2;
                wp->routine_5 = 0;
            }
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->work_A |= 1;
    }
    st1a_event_46_face_update();
    Sce_camera_script_exec();
    Sce_script_update();
}

void st1a_event_46_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x156, 0x80);
                Player_control_on(&Player_work);
                STAGE_PL.seq_no    = 0;
                STAGE_PL.eyes_168  = 0;
                STAGE_PL.mouth_169 = 0;
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                Cd_subcmd(0, 1, 0);
                Sound_work_view.volume_4 = 0x7F;
                wp->routine_5++;
            }
            break;
        case 1:
            Room_entry_mode     = 2;
            Room_entry_stage    = 0x1B;
            Room_entry_room     = 1;
            Room_entry_dest_x   = 0;
            Room_entry_dest_y   = 0;
            Room_entry_dest_z   = 0;
            Room_entry_rot      = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 0xFF;
            Sce_no_advance();
            wp->flags_0 = 0;
            break;
    }
}

void st1a_event_46_script_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            if (Fade_busy == 0)
            {
                wp->work_A &= 0x7F;
                wp->routine_6++;
            }
            break;
        case 1:
            if (wp->frame_10 == 0x5A)
            {
                st1a_event_46_face_eyes_set(0xD);
            }
            if (wp->frame_10 >= 0x78)
            {
                Sce_slot_open(st1a_event_46_slots_0);
                wp->routine_6 = 0;
                Sce_script_next();
            }
            break;
    }
}

void st1a_script_nop_578c(void)
{
}

void st1a_script_nop_5794(void)
{
}

void st1a_event_46_script_step_3(STAGE_ROOM *wp)
{
    sint32 mask;

    mask = ~2; // retail ands with -3 held in a register
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 &= mask;
        wp->child_24->flags_0 &= mask;
        Sce_slot_open(&st1a_event_46_slots_1[0]);
        Map_layer_tbl[3].flags_0 = 3;
        st1a_event_46_entry_set(0xD);
    }
    st1a_event_46_fade(3);
}

void st1a_event_46_script_step_4(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        wp->child[1]->flags_0 &= ~2;
        for (i = 2; i < 11; i++)
        {
            Sce_slot_open(&st1a_event_46_slots_0[i]);
        }
        st1a_event_46_fade_timer = 0;
        wp->routine_6            = 0;
    }
    if (wp->routine_6 == 0)
    {
        if (st1a_event_46_fade(0) != 0)
        {
            wp->routine_6++;
        }
    }
    else
    {
        st1a_event_46_fade(1);
    }
}

void st1a_event_46_script_step_5(void)
{
    st1a_event_46_fade(1);
}

void st1a_event_46_script_step_6(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        for (i = 2; i < 11; i++)
        {
            wp->child[i]->flags_0 &= ~2;
        }
        Map_layer_tbl[3].flags_0 = 0;
        Sce_slot_open(&st1a_event_46_slots_2[0]);
        st1a_event_46_entry_set(0xC);
    }
}

void st1a_event_46_script_step_7(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_50;
        child->flags_0 &= ~2;
        pl = &Player_work;
        pl->flags_0 |= 2;
        child = wp->child_24;
        child->flags_0 |= 2;
        st1a_event_46_entry_set(0xF);
    }
}

void st1a_event_46_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;

    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.x   = 0x80;
            STAGE_PL.pos_438.y   = -1;
            STAGE_PL.pos_438.z   = 0x6C0;
            STAGE_PL.fixed_428.x = 0x80 << 16;
            STAGE_PL.fixed_428.y = -1 << 16;
            STAGE_PL.fixed_428.z = 0x6C0 << 16;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_46_face_eyes_set(0);
            st1a_event_46_face_mouth_set(1);
            obj                     = wp->child_24;
            obj->position.y         = 8;
            obj->position.z         = 0x740;
            obj->position_fixed.v.y = 8 << 16;
            obj->position_fixed.v.z = 0x740 << 16;
            obj->position.x         = 0x80;
            obj->position_fixed.v.x = 0x80 << 16;
            obj->rotation.z         = 0;
            obj->rotation.x         = 0;
            obj->rotation.y         = 0xCE0;
            break;
        case 10:
            STAGE_PL.demo_seq_no = 0x80;
            st1a_event_46_face_eyes_set(1);
            st1a_event_46_face_mouth_set(0xB);
            break;
        case 25:
            st1a_event_46_face_mouth_set(1);
            break;
        case 30:
            STAGE_PL.demo_seq_no = 0x81;
            st1a_event_46_face_mouth_set(0xB);
            break;
        case 60:
            st1a_event_46_face_mouth_set(1);
            break;
    }
}

void st1a_script_nop_5ba8(void)
{
}

void st1a_event_46_script_step_10(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (wp->frame_10 == 0)
    {
        pl = &Player_work;
        pl->flags_0 &= ~2;
    }
}

void st1a_event_46_script_step_11(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (wp->frame_10 == 0)
    {
        pl = &Player_work;
        pl->flags_0 |= 2;
    }
}

void st1a_event_46_script_step_12(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            st1a_event_46_face_eyes_set(0);
            st1a_event_46_face_mouth_set(0);
            STAGE_PL.demo_seq_no = 0x82;
            break;
        case 0x32:
            STAGE_PL.demo_seq_no = 0x83;
            st1a_event_46_face_eyes_set(0xE);
            st1a_event_46_face_mouth_set(0xC);
            break;
        case 0xBE:
        case 0x15E:
            st1a_event_46_face_eyes_set(0xF);
            break;
        case 0x1F4:
            STAGE_PL.demo_seq_no = 0x84;
            st1a_event_46_face_eyes_set(3);
            st1a_event_46_face_mouth_set(0xD);
            break;
        case 0x1FE:
            st1a_event_46_face_mouth_set(3);
            break;
        case 0x208:
            st1a_event_46_face_mouth_set(0xD);
            break;
        case 0x21E:
            st1a_event_46_face_mouth_set(3);
            break;
    }
}

void st1a_event_46_script_step_13(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0x32:
            Player_work.demo_seq_no = 0x85;
            st1a_event_46_face_eyes_set(0x16);
            st1a_event_46_face_mouth_set(0xE);
            break;
        case 0x78:
            Player_work.demo_seq_no = 0x86;
            st1a_event_46_face_eyes_set(0x17);
            st1a_event_46_face_mouth_set(0x14);
            break;
    }
}

void st1a_event_46_script_step_14(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Sce_slot_open(st1a_event_46_slot);
    }
}

void st1a_event_46_script_step_15(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    sint32 mask;

    if (wp->frame_10 == 0)
    {
        pl                   = &Player_work;
        STAGE_PL.demo_seq_no = 0x30;
        mask                 = ~2;
        pl->flags_0 &= mask;
        wp->child_54->flags_0 &= mask;
        wp->child_28->flags_0 |= 2;
        Map_layer_tbl[3].flags_0 = 3;
        st1a_event_46_entry_set(0xD);
    }
    st1a_event_46_fade(3);
}

void st1a_event_46_script_step_16(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        for (i = 2; i < 11; i++)
        {
            wp->child[i]->flags_0 |= 2;
        }
        st1a_event_46_fade_timer = 0;
        wp->routine_6            = 0;
    }
    if (wp->routine_6 == 0 && st1a_event_46_fade(2) != 0)
    {
        wp->routine_6++;
    }
}

void st1a_event_46_script_step_17(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st1a_event_46_fade_timer = 0;
        wp->routine_6            = 0;
    }
    if ((wp->routine_6 == 0) && (st1a_event_46_fade(2) != 0))
    {
        wp->routine_6++;
    }
}

void st1a_event_46_script_step_18(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        for (i = 1; i < 11; i++)
        {
            wp->child[i]->flags_0 &= ~2;
        }
        Map_layer_tbl[3].flags_0 = 0;
        wp->child[11]->flags_0 |= 2;
        st1a_event_46_entry_set(0xC);
    }
}

void st1a_script_nop_6010(void)
{
}

void st1a_event_46_script_step_20(ST1A_ROOM *wp)
{
    sint8 i;

    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child[0]);
        Close_WORK_50(wp->child[1]);
        Close_EM_WORK(wp->child[2]);
        Close_EM_WORK(wp->child[3]);
        for (i = 4; i < 10; i++)
        {
            Close_SHL_WORK(wp->child[i]);
        }
        Close_EM_WORK(wp->child[10]);
        Close_EM_WORK(wp->child[11]);
        Close_EM_WORK(wp->child[12]);
        for (i = 0; i < 13; i++)
        {
            wp->child[i] = NULL;
        }
        Sce_slot_open(&st1a_event_46_slots_3);
        wp->child[0]->routine_1      = 2;
        wp->child[0]->vel_z_48.value = 0x500;
        Map_layer_tbl[2].flags_0     = 3;
        Map_layer_tbl[2].pos_C.x     = 0;
        Map_layer_tbl[2].pos_C.y     = 0;
        Map_layer_tbl[2].fpos_4.x    = 0;
        Map_layer_tbl[2].fpos_4.y    = 0;
        Cd_subcmd(0, 1, 0);
        wp->routine_6 = 0;
        wp->work_A |= 0x80;
        st1a_event_46_entry_set(0xE);
    }
    else
    {
        wp->child[0]->vel_z_48.value -= 8;
    }
    switch (wp->routine_6)
    {
        case 0:
            if (wp->frame_10 == 0xA)
            {
                Cd_read_comb(0xC1);
                wp->routine_5 = 1;
                wp->routine_6++;
            }
            break;
        case 1:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_6++;
            }
            break;
        case 2:
            if (wp->frame_10 >= 0xA0)
            {
                Cd_xa_play_id(0x20000021);
                wp->routine_6++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                wp->routine_5 = 2;
                wp->routine_6 = 0;
                Sce_script_next();
            }
            break;
    }
}

void st1a_event_46_script_step_21(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 1:
            wp->work_A &= 0x7F;
            Close_WORK_50(wp->child_24);
            STAGE_PL.routine_0       = 3;
            STAGE_PL.routine_1       = 1;
            STAGE_PL.pos_438.x       = 0x80;
            STAGE_PL.pos_438.y       = -1;
            STAGE_PL.pos_438.z       = 0x640;
            STAGE_PL.fixed_428.x     = 0x80 << 16;
            STAGE_PL.fixed_428.y     = -1 << 16;
            Map_layer_tbl[2].flags_0 = 0;
            STAGE_PL.fixed_428.z     = 0x640 << 16;
            STAGE_PL.rot_saved_x     = 0;
            STAGE_PL.rot_saved_y     = 0;
            STAGE_PL.rot_saved_z     = 0;
            pl->flags_0 |= 2;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_46_face_eyes_set(4);
            st1a_event_46_face_mouth_set(4);
            STAGE_PL.demo_seq_no = 0x87;
            Sce_slot_open(&st1a_event_46_slots_4);
            st1a_event_46_entry_set(0xF);
            break;
        case 0x2D:
            st1a_event_46_face_mouth_set(0xF);
            break;
        case 0x37:
            st1a_event_46_face_mouth_set(4);
            break;
        case 0x78:
            st1a_event_46_face_eyes_set(0x10);
            break;
    }
}

void st1a_event_46_script_step_22(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            st1a_event_46_face_eyes_set(4);
            st1a_event_46_face_mouth_set(4);
            break;
        case 0x1E:
            st1a_event_46_face_eyes_set(0x10);
            break;
        case 0x2D:
            st1a_event_46_face_mouth_set(0xF);
            break;
        case 0x46:
            STAGE_PL.demo_seq_no = 0x88;
            break;
        case 0x5F:
            st1a_event_46_face_mouth_set(4);
            break;
    }
}

void st1a_event_46_script_step_23(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (wp->frame_10 == 0)
    {
        pl = &Player_work;
        pl->flags_0 &= ~2;
    }
}

void st1a_event_46_script_step_24(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 0:
            pl->flags_0 |= 2;
            st1a_event_46_face_eyes_set(4);
            st1a_event_46_face_mouth_set(4);
            break;
        case 0x78:
        case 0x136:
        case 0x1EA:
            st1a_event_46_face_eyes_set(0x10);
            break;
        case 0x262:
            Player_work.demo_seq_no = 0x89;
            st1a_event_46_face_eyes_set(0x11);
            st1a_event_46_face_mouth_set(0x10);
            break;
    }
}

void st1a_event_46_script_step_25(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            st1a_event_46_face_eyes_set(5);
            st1a_event_46_face_mouth_set(5);
            break;
        case 15:
            STAGE_PL.demo_seq_no = 0x8A;
            st1a_event_46_face_eyes_set(0x12);
            break;
        case 20:
            st1a_event_46_face_eyes_set(0xC);
            st1a_event_46_face_mouth_set(6);
            break;
    }
}

void st1a_script_nop_6620(void)
{
}

void st1a_event_46_script_step_27(STAGE_ROOM *wp)
{
    sint32 mask;

    mask = ~2; // retail ands with -3 held in a register
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 &= mask;
        wp->child_24->flags_0 &= mask;
        Sce_slot_open(&st1a_event_46_slots_5[0]);
        Sce_slot_open(&st1a_event_46_slots_5[1]);
        st1a_event_46_entry_set(0x10);
    }
}

void st1a_event_46_script_step_28(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 0:
            wp->child_28->flags_0 &= ~2;
            wp->child_2C->flags_0 &= ~2;
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.z   = 0x640;
            STAGE_PL.pos_438.x   = 0x80;
            STAGE_PL.pos_438.y   = -0xC1;
            STAGE_PL.fixed_428.x = 0x80 << 16;
            STAGE_PL.fixed_428.y = -0xC1 << 16;
            STAGE_PL.fixed_428.z = 0x640 << 16;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_y = 0;
            STAGE_PL.rot_saved_z = 0;
            pl->flags_0 |= 2;
            STAGE_PL.flags_bd |= 0x10;
            st1a_event_46_face_eyes_set(6);
            st1a_event_46_face_mouth_set(7);
            STAGE_PL.demo_seq_no    = 0x80;
            obj                     = wp->child_24;
            obj->position.x         = 0x80;
            obj->position.y         = -0xC1;
            obj->position_fixed.v.x = 0x80 << 16;
            obj->position_fixed.v.y = -0xC1 << 16;
            obj->rotation.z         = 0;
            obj->position.z         = 0x5C0;
            obj->flags_0 |= 2;
            obj->rotation.x         = 0;
            obj->position_fixed.v.z = 0x5C0 << 16;
            obj->rotation.y         = 0x800;
            st1a_event_46_entry_set(2);
            break;
        case 0x46:
        case 0xB4:
            st1a_event_46_face_eyes_set(0x13);
            break;
        case 0xFA:
            STAGE_PL.demo_seq_no = 0x8B;
            break;
        case 0xFE:
            st1a_event_46_face_eyes_set(7);
            break;
        case 0x104:
            st1a_event_46_face_eyes_set(8);
            break;
        case 0x124:
            st1a_event_46_face_mouth_set(0x11);
            break;
        case 0x13B:
            st1a_event_46_face_mouth_set(7);
            break;
        case 0x14A:
            st1a_event_46_face_eyes_set(0x14);
            st1a_event_46_face_mouth_set(0x11);
            break;
        case 0x159:
            st1a_event_46_face_mouth_set(7);
            break;
        case 0x168:
            st1a_event_46_face_mouth_set(0x11);
            break;
        case 0x186:
            st1a_event_46_face_mouth_set(7);
            break;
    }
}

void st1a_event_46_script_step_29(ST1A_ROOM *wp)
{
    sint32 mask;

    mask = ~2; // retail ands with -3 held in a register
    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 &= mask;
        wp->child[0]->flags_0 &= mask;
        wp->child[1]->flags_0 |= 2;
        wp->child[2]->flags_0 |= 2;
        st1a_event_46_entry_set(0x10);
    }
}

void st1a_event_46_script_step_30(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->frame_10)
    {
        case 0:
            Close_WORK_5A4(wp->child_28);
            Close_EM_WORK(wp->child_2C);
            wp->child_28 = NULL;
            wp->child_2C = NULL;
            pl->flags_0 |= 2;
            st1a_event_46_face_eyes_set(6);
            st1a_event_46_face_mouth_set(8);
            STAGE_PL.demo_seq_no = 0x80;
            wp->child_24->flags_0 |= 2;
            st1a_event_46_entry_set(2);
            break;
        case 0x2D:
        case 0x4B:
            st1a_event_46_face_mouth_set(0x11);
            break;
        case 0x3C:
        case 0x5F:
            st1a_event_46_face_mouth_set(8);
            break;
        case 0x69:
            st1a_event_46_face_eyes_set(0x13);
            break;
    }
}

void st1a_event_46_script_step_31(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 1:
            st1a_event_46_face_eyes_set(9);
            st1a_event_46_face_mouth_set(9);
            STAGE_PL.demo_seq_no = 0x80;
            break;
        case 0x14:
            STAGE_PL.demo_seq_no = 0x8C;
            break;
    }
}

void st1a_event_46_script_step_32(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        STAGE_PL.flags_0 &= ~2;
        child                     = wp->child_24;
        child->position.y         = -0xC1;
        child->position.z         = 0x620;
        child->position_fixed.v.y = 0xFF3F0000;
        child->position_fixed.v.z = 0x06200000;
        child->position.x         = 0;
        child->position_fixed.v.x = 0;
        child->rotation.z         = 0;
        child->rotation.x         = 0;
        child->rotation.y         = 0x800;
        child->flags_0 |= 2;
    }
}

void st1a_event_46_script_step_33(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *obj;

    pl = &STAGE_PL;
    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.y   = -0xC1;
            STAGE_PL.pos_438.z   = 0x640;
            STAGE_PL.fixed_428.y = -0xC1 << 16;
            STAGE_PL.pos_438.x   = 0;
            STAGE_PL.fixed_428.x = 0;
            STAGE_PL.fixed_428.z = 0x640 << 16;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_y = 0;
            STAGE_PL.rot_saved_z = 0;
            pl->flags_0 |= 2;
            STAGE_PL.flags_bd |= 0x10;
            wp->routine_6 = 0;
            break;
        case 0xB:
            STAGE_PL.demo_seq_no = 0x8D;
            break;
        case 0x14:
            st1a_event_46_face_eyes_set(0x14);
            st1a_event_46_face_mouth_set(0x12);
            break;
        case 0x1E:
            st1a_event_46_face_eyes_set(0xA);
            st1a_event_46_face_mouth_set(0xA);
            break;
        case 0x3E:
            STAGE_PL.demo_seq_no = 0x8E;
            break;
        case 0x50:
            st1a_event_46_face_eyes_set(0x15);
            break;
        case 0x8C:
            st1a_event_46_face_eyes_set(0x15);
            st1a_event_46_face_mouth_set(0x13);
            break;
        case 0x98:
            st1a_event_46_face_mouth_set(0xA);
            break;
        case 0xA4:
            st1a_event_46_face_eyes_set(0xB);
            STAGE_PL.demo_seq_no = 0x8F;
            break;
        case 0xA9:
            wp->routine_6 = 1;
            break;
    }
    if (wp->routine_6 == 1)
    {
        pl->pos_438.z -= 0x10;
        pl->fixed_428.z = pl->pos_438.z << 16;
        obj             = wp->child_24;
        obj->position.z -= 0x10;
        obj->position_fixed.v.z = obj->position.z << 16;
    }
}

void st1a_event_46_script_step_34(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *obj;

    pl  = &STAGE_PL;
    obj = wp->child_24;
    if (wp->frame_10 == 2)
    {
        STAGE_PL.demo_seq_no = 1;
    }
    if (wp->frame_10 == 0x5A)
    {
        Fade_start(0xA);
        wp->work_A |= 0x80;
    }
    if (wp->frame_10 >= 0x5A && Sound_work_view.volume_4 > 0)
    {
        Sound_work_view.volume_4 -= 5;
        if (Sound_work_view.volume_4 < 0)
        {
            Sound_work_view.volume_4 = 0;
        }
    }
    pl->pos_438.z -= 0x10;
    pl->fixed_428.z         = pl->pos_438.z << 16;
    obj->position.y         = st1a_event_46_bob_tbl[(wp->frame_10 - 2) & 0xF] - 0xC1;
    obj->position_fixed.v.y = obj->position.y << 16;
    obj->position.z -= 0x10;
    obj->position_fixed.v.z = obj->position.z << 16;
}

void st1a_event_46_entry_set(sint32 index)
{
    Room_entry_room     = index;
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x17;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    Room_entry_dest_x   = STAGE_PL.pos_438.x;
    Room_entry_dest_y   = STAGE_PL.pos_438.y;
    Room_entry_dest_z   = STAGE_PL.pos_438.z;
    Room_entry_rot      = STAGE_PL.rot_saved_y;
}

void st1a_event_46_face_eyes_set(sint32 index)
{
    st1a_event_46_pl_face.shape_8 = st1a_event_46_pl_face.prev_9 =
        st1a_event_46_pl_face.index_A = 0;
    st1a_event_46_pl_face.eyes_0 = st1a_event_46_pl_eyes_tbl[index];
}

void st1a_event_46_face_mouth_set(sint32 index)
{
    st1a_event_46_pl_face.shape_B = st1a_event_46_pl_face.prev_C =
        st1a_event_46_pl_face.index_D = 0;
    st1a_event_46_pl_face.mouth_4 = st1a_event_46_pl_mouth_tbl[index];
}

void st1a_event_46_face_update(void)
{
    STAGE_FACE2 *face;

    face = &st1a_event_46_pl_face;
    if (face->eyes_0[face->index_A + 1] != 0x7E)
    {
        if (face->eyes_0[face->index_A + 1] == 0x7F)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_8 = face->eyes_0[face->index_A];
    face->prev_9  = face->shape_8;
    if (face->mouth_4[face->index_D + 1] != 0x7E)
    {
        if (face->mouth_4[face->index_D + 1] == 0x7F)
        {
            face->index_D = 0;
        }
        else
        {
            face->index_D++;
        }
    }
    face->shape_B = face->prev_C = face->mouth_4[face->index_D];
    STAGE_PL.eyes_168  = face->shape_8;
    STAGE_PL.mouth_169 = face->shape_B;
}

sint32 st1a_event_46_fade(sint32 arg)
{
    ST1A_TILE *tile;
    DR_MODE *mode;
    sint32 done;

    tile = (ST1A_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->code |= 2;
    done = 0;
    switch (arg)
    {
        case 0:
            if (st1a_event_46_fade_timer < 25)
            {
                tile->r0 = tile->g0 = tile->b0 = st1a_event_46_fade_timer * 2;
            }
            else
            {
                done     = 1;
                tile->r0 = tile->g0 = tile->b0 = 0x32;
            }
            if (st1a_event_46_fade_timer < 0xFF)
            {
                st1a_event_46_fade_timer++;
            }
            break;
        case 1:
            tile->r0 = tile->g0 = tile->b0 = 0x32;
            break;
        case 2:
            if (st1a_event_46_fade_timer < 25)
            {
                tile->r0 = tile->g0 = tile->b0 = 0x32 - st1a_event_46_fade_timer * 2;
            }
            else
            {
                done     = 1;
                tile->r0 = tile->g0 = tile->b0 = 0;
            }
            if (st1a_event_46_fade_timer < 0xFF)
            {
                st1a_event_46_fade_timer++;
            }
            break;
        case 3:
            tile->r0 = tile->g0 = tile->b0 = 0x30;
            break;
    }
    mode = (DR_MODE *)++*STAGE_PACKET_PTR;
    if (arg != 3)
    {
        SetDrawMode(mode, 0, 0, 0x4F, NULL);
    }
    else
    {
        SetDrawMode(mode, 0, 0, 0x2F, NULL);
    }
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
    return done;
}
