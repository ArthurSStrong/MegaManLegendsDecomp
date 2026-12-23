#include "common.h"
#include "st07.h"

// Installs the stage's slot routine tables.
void st07_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st07_em_kind_tbl;
    STAGE_TABLE_5A4 = st07_w5a4_kind_tbl;
    STAGE_TABLE_10C = st07_shl_kind_tbl;
    STAGE_TABLE_48  = st07_w48_kind_tbl;
    STAGE_TABLE_24  = st07_eve_kind_tbl;
    STAGE_TABLE_50  = st07_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st07_room_init(void)
{
    STAGE_MAP_WORK *mw;
    void *spawns;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st07_room_layer_tbl[Game_work.area_no]);
    spawns    = st07_room_spawn_tbl[Game_work.area_no];
    mw->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    mw->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    mw->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    mw->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[Game_work.area_no].cells;
    mw->info  = STAGE_CELL_INFO;
    mw->exits = st07_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st07_room_shade_tbl[st07_room_shade_idx[Game_work.area_no]],
                 st07_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st07_room_reset();
}

// Resets the room script's routines.
void st07_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st07_room_script(void)
{
    st07_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st07_room0_script_0(STAGE_ROOM *wp)
{
    if ((*((sint8 *)&Game_work + 0x82) & 0x80) && wp->routine_4 == 0)
    {
        Sce_event_start(0xA);
        wp->routine_4++;
    }
}

void st07_room5_script_0(STAGE_ROOM *wp)
{
    sint32 id;

    if (wp->routine_4 == 0)
    {
        id = 0x16;
        if (STAGE_GAME_SCE_NO == 6)
        {
            id = 0x24;
        }
        Sce_event_start(id);
        wp->routine_4++;
    }
}

void st07_event_0a_run(STAGE_ROOM *wp)
{
    st07_event_0a_tbl[wp->routine_4](wp);
}

void st07_event_0a_step_0(STAGE_ROOM *wp)
{
    sint32 i;

    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st07_event_0a_camera_0;
            wp->script_A4          = st07_event_0a_script_0;
            wp->work_A             = 0x80;
            wp->work_B             = 0;
            wp->timer_C            = 0;
            Sce_slot_open(&st07_event_0a_slots);
            for (i = 0; i < 8; i++)
            {
                Map_layer_tbl[i].flags_0  = st07_event_0a_layer_tbl[i].flags_0;
                Map_layer_tbl[i].spd_x_20 = st07_event_0a_layer_tbl[i].value_4;
                Map_layer_tbl[i].spd_y_22 = st07_event_0a_layer_tbl[i].value_6;
            }
            Map_layer_tbl[7].pos_C.y  = 0xF0;
            Map_layer_tbl[7].fpos_4.y = 0xF00000;
            st07_event_0a_timer       = 0;
            Cd_xa_play_id(0x20000005);
            wp->routine_5++;
            break;
        case 1:
            wp->script_A4[1](wp);
            if (Sce_cd_reading() != 0)
            {
                wp->routine_5++;
            }
            break;
        case 2:
            wp->script_A4[1](wp);
            if (wp->work_B == 10)
            {
                Fade_start(2);
            }
            if (wp->work_B == 0x1E)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st07_event_0a_camera_1;
                wp->script_A4          = st07_event_0a_script_1;
                wp->routine_4          = 1;
                wp->routine_5          = 0;
            }
            wp->work_B++;
            break;
    }
    if (Joy1.pressed & 8)
    {
        wp->work_A |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st07_event_0a_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            wp->script_A4[1](wp);
            if (Fade_busy == 0)
            {
                wp->work_A &= 0x7F;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->cut_no_8 == 0xFF)
            {
                Fade_start(0x14);
                wp->routine_4 = 2;
                wp->routine_5 = 0;
                wp->work_A |= 0x80;
            }
            else
            {
                wp->script_A4[1](wp);
                if ((wp->work_A & 1) && !(wp->work_A & 0x80))
                {
                    Fade_start(0xA);
                    wp->routine_4 = 2;
                    wp->routine_5 = 0;
                }
            }
            break;
    }
    if (Joy1.pressed & 8)
    {
        wp->work_A |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st07_event_0a_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x56, 0x80);
                Draw_dist_far();
                Cd_subcmd(0, 1, 0);
                wp->routine_5++;
            }
            if ((wp->work_A & 1) && !(wp->work_A & 0x80))
            {
                Sce_camera_script_exec();
            }
            break;
        case 1:
            Camera_work.mode_4 = 1;
            Camera_reset();
            STAGE_GAME_FLAGS_82 &= 0x7F;
            wp->flags_0 = 0;
            Code800133D8_work[0].routine_0++;
            Code800133D8_work[0].routine_1 = 0;
            Thread_change(Title_task);
            break;
    }
}

void st07_event_0a_script_0_step_0(void)
{
    if (st07_event_0a_timer == 0xDE)
    {
        Map_layer_tbl[2].flags_0 = 0;
        Map_layer_tbl[4].flags_0 = 0;
        Map_layer_tbl[5].flags_0 = 0;
        Map_layer_tbl[6].flags_0 = 0;
    }
    st07_event_0a_timer++;
}

void st07_event_0a_script_1_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[0].flags_0 = 0;
        Map_layer_1_flags        = 3;
        Map_layer_3_flags        = 3;
        Map_layer_7_flags        = 3;
    }
}

void st07_event_0a_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_FX *ep;
    sint16 i;

    i = 0;
    if (wp->frame_10 == 0)
    {
        Map_layer_3_flags = 0;
        Map_layer_7_flags = 0;
    }
    if (wp->frame_10 == 0x82)
    {
        do
        {
            ep            = (STAGE_FX *)Open_EFFECT_WORK();
            ep->flags_0   = 1;
            ep->kind_2    = 8;
            ep->x_1C      = -0x100;
            ep->y_1E      = -0x2A0 - i * 32;
            ep->z_20      = i * 0x3F + 0x118;
            ep->variant_3 = 0;
            ep->value_C   = 0;
            ep->timer_D   = 0;
            ep->routine_1 = 6 - i * 2;
            ep->flags_6 |= 0x20;
            i++;
        } while (i < 4);
    }
}

void st07_event_0a_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        i     = 1;
        entry = st07_event_0a_slots_3;
        Close_EM_WORK(wp->child_24);
        Map_layer_1_flags = 0;
        do
        {
            Sce_slot_open(entry);
            i++;
            entry++;
        } while (i < 4);
        st07_event_0a_entry_set(1);
    }
}

void st07_event_0a_script_1_step_4(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    STAGE_FX *ep;
    STAGE_FX *fx;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 3; i++)
        {
            Close_EM_WORK((&wp->child_24)[i]);
        }
        for (i = 0, ep = Effect_work_tbl; i < 0x40; i++, ep++)
        {
            Close_EFFECT_WORK(ep);
        }
        i     = 4;
        entry = st07_event_0a_slots_4;
        do
        {
            Sce_slot_open(entry);
            i++;
            entry++;
        } while (i < 7);
        st07_event_0a_entry_set(2);
    }
    if (wp->frame_10 == 0x82)
    {
        fx            = (STAGE_FX *)Open_EFFECT_WORK();
        fx->flags_0   = 1;
        fx->kind_2    = 8;
        fx->variant_3 = 1;
        fx->value_C   = 0;
        fx->timer_D   = 0;
        fx->x_1C      = -18;
        fx->y_1E      = -79;
        fx->z_20      = 200;
        fx->routine_1 = 8;
        fx->flags_6 |= 0x20;
        fx            = (STAGE_FX *)Open_EFFECT_WORK();
        fx->flags_0   = 1;
        fx->kind_2    = 8;
        fx->variant_3 = 1;
        fx->value_C   = 0;
        fx->timer_D   = 0;
        fx->x_1C      = 28;
        fx->y_1E      = -79;
        fx->z_20      = 200;
        fx->routine_1 = 4;
        fx->flags_6 |= 0x20;
    }
}

void st07_event_0a_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 3; i++)
        {
            Close_EM_WORK((&wp->child_24)[i]);
        }
        i     = 7;
        entry = st07_event_0a_slots_5;
        do
        {
            Sce_slot_open(entry);
            i++;
            entry++;
        } while (i < 0xC);
        st07_event_0a_entry_set(3);
    }
}

void st07_event_0a_script_1_step_6(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    STAGE_FX *ep;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 5; i++)
        {
            Close_EM_WORK((&wp->child_24)[i]);
        }
        for (i = 0, ep = Effect_work_tbl; i < 0x40; i++, ep++)
        {
            Close_EFFECT_WORK(ep);
        }
        Map_layer_tbl[0].flags_0 = 3;
        i                        = 0xC;
        entry                    = st07_event_0a_slots_6;
        do
        {
            Sce_slot_open(entry);
            i++;
            entry++;
        } while (i < 0xF);
        st07_event_0a_entry_set(4);
    }
}

void st07_event_0a_script_1_step_7(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        i = 0xF;
        Close_EM_WORK(wp->child_24);
        Close_EM_WORK(wp->child_28);
        entry = st07_event_0a_slots_7;
        Close_EM_WORK(wp->child_2C);
        do
        {
            Sce_slot_open(entry);
            i++;
            entry++;
        } while (i < 0x1D);
    }
}

void st07_script_nop(void)
{
}

// Sets the room-entry request (Room_entry): this stage's room `mode`, at the origin.
void st07_event_0a_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 7;
    Room_entry_room     = mode;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

// Sets the room-entry request (Room_entry): this stage's room `mode`, at the origin.
void st07_event_16_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 7;
    Room_entry_room     = mode;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st07_event_16_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;
    STAGE_OBJ *temp_v1_2;
    STAGE_OBJ *temp_v1_3;
    STAGE_OBJ *temp_v1_4;
    STAGE_OBJ *temp_v1_5;
    STAGE_OBJ *temp_v1_6;

    if (wp->frame_10 == 0)
    {
        st07_event_16_entry_set(7);
        temp_v1              = wp->child_24;
        temp_v1->flags_0     = (uint8)temp_v1->flags_0 | 2;
        temp_v1_2            = wp->child_34;
        temp_v1_2->routine_1 = 1;
        temp_v1_2->routine_2 = 0;
        temp_v1_3            = wp->child_38;
        temp_v1_3->routine_1 = 2;
        temp_v1_3->routine_2 = 0;
        temp_v1_4            = wp->child_3C;
        temp_v1_4->routine_1 = 3;
        temp_v1_4->routine_2 = 0;
        temp_v1_5            = wp->child_40;
        temp_v1_5->routine_1 = 4;
        temp_v1_5->routine_2 = 0;
        temp_v1_6            = wp->child_44;
        temp_v1_6->routine_1 = 8;
        temp_v1_6->routine_2 = 0;
        Map_layer_0_vel_x    = -0x80;
        Map_layer_2_vel_x    = -0x168;
        Map_layer_4_vel_x    = -0x168;
        Map_layer_5_vel_x    = -0x168;
        Map_layer_6_vel_x    = -0x168;
        Map_layer_tbl[0].flags_0 |= 3;
        Map_layer_2_flags |= 3;
        Map_layer_4_flags |= 3;
        Map_layer_5_flags |= 3;
        Map_layer_6_flags |= 3;
    }
}

void st07_event_16_script_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st07_event_16_entry_set(5);
        wp->child_24->flags_0 &= 0xFD;
        // Signed here: the and takes -4, not 0xFC.
        *(sint8 *)&Map_layer_tbl[0].flags_0 &= ~3;
        *(sint8 *)&Map_layer_2_flags &= ~3;
        Map_layer_4_flags &= ~3;
        Map_layer_5_flags &= ~3;
        Map_layer_6_flags &= ~3;
    }
}

void st07_event_16_script_step_2(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;
    STAGE_OBJ *child;
    STAGE_OBJ *obj;
    ST07_MOVER *mover;

    if (wp->frame_10 == 0)
    {
        st07_event_16_entry_set(6);
        child               = wp->child_28;
        child->routine_1    = 1;
        child->routine_2    = 0;
        child->u_C.b.byte_C = 1;
        child->flags_0 |= 2;
        child            = wp->child_2C;
        child->routine_2 = 0;
        child->routine_1 = 0;
        child->flags_0 |= 2;
        obj            = wp->child_30;
        obj->routine_2 = 0;
        obj->routine_1 = 0;
        obj->flags_0 |= 2;
        wp->child_34->flags_0 |= 2;
        obj            = wp->child_38;
        obj->routine_1 = 2;
        obj->routine_2 = 0;
        obj->flags_0 |= 2;
        wp->child_3C->flags_0 |= 2;
        wp->child_40->flags_0 |= 2;
        wp->child_44->flags_0 |= 2;
        pos.x = 0xB8;
        pos.y = -0x6E;
        pos.z = 0x12C;
        st07_smoke_open(&pos);
        pos.x = 0x46;
        pos.z = 0x10E;
        st07_smoke_open(&pos);
        pos.x = 0x3F;
        pos.z = 0xB4;
        st07_smoke_open(&pos);
        pos.z = 0x28;
        st07_smoke_open(&pos);
        pos.x = 0xC8;
        pos.z = 0x8C;
        st07_smoke_open(&pos);
        mover            = (ST07_MOVER *)wp->child_48;
        mover->pos_38.x  = 0xF0;
        mover->pos_38.y  = -0x46;
        mover->routine_1 = 2;
        mover->pos_38.z  = 0x7C;
    }
    if (wp->frame_10 == 0x1E)
    {
        child               = wp->child_28;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0x5A)
    {
        obj            = wp->child_40;
        obj->routine_1 = 4;
        obj->routine_2 = 0;
    }
}

void st07_event_16_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;
    STAGE_OBJ *temp_v1_2;

    if (wp->frame_10 == 0)
    {
        temp_v1            = wp->child_28;
        temp_v1->routine_1 = 2;
        temp_v1->routine_2 = 0;
    }
    if (wp->frame_10 == 0x96)
    {
        temp_v1_2            = wp->child_28;
        temp_v1_2->routine_1 = 3;
        temp_v1_2->routine_2 = 0;
    }
}

void st07_event_16_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child->flags_0   = (uint8)child->flags_0 | 2;
    }
    if (wp->frame_10 == 0xA)
    {
        other            = wp->child_38;
        other->routine_2 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        other            = wp->child_40;
        other->routine_1 = 4;
        other->routine_2 = 0;
    }
    if (wp->frame_10 == 0x41)
    {
        other            = wp->child_34;
        other->routine_1 = 1;
        other->routine_2 = 0;
    }
}

void st07_event_16_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;
    STAGE_OBJ *temp_v1_2;

    if (wp->frame_10 == 0)
    {
        temp_v1            = wp->child_28;
        temp_v1->routine_1 = 4;
        temp_v1->routine_2 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        temp_v1_2            = wp->child_28;
        temp_v1_2->routine_1 = 5;
        temp_v1_2->routine_2 = 0;
    }
}

void st07_event_16_script_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    ST07_MOVER *mover;

    if (wp->frame_10 == 0)
    {
        wp->child_3C->mesh_110 = 10;
        child                  = wp->child_44;
        child->u_C.b.byte_C    = 1;
        child->routine_1       = 6;
        child->routine_2       = 0;
        mover                  = (ST07_MOVER *)wp->child_48;
        mover->pos_38.x        = 0x180;
        mover->pos_38.y        = -200;
        mover->pos_38.z        = 0;
        mover->routine_1       = 0;
    }
    if (wp->frame_10 == 30)
    {
        mover            = (ST07_MOVER *)wp->child_48;
        mover->pos_38.x  = -0x80;
        mover->pos_38.y  = -200;
        mover->pos_38.z  = 0;
        mover->routine_1 = 1;
        mover->routine_2 = 0;
    }
    if (wp->frame_10 == 40)
    {
        child               = wp->child_44;
        child->mesh_110     = 9;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 60)
    {
        child            = wp->child_38;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st07_event_16_step_3(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    sint32 i;

    Sce_camera_start(0, 0, 0);
    i                      = 0;
    entry                  = st07_event_16_slots;
    Sce_camera_work.cmd_C0 = st07_event_16_camera;
    wp->script_A4          = st07_event_16_script;
    do
    {
        Sce_slot_open(entry);
        i++;
        entry++;
    } while (i < 0xA);
}

void st07_event_16_step_call(STAGE_ROOM *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st07_event_16_run(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                pl->flags_0 &= 0xFC;
                Cd_xa_play_id(0x20000008);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x19;
                wp->routine_4++;
            }
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                Fade_start(2);
                wp->routine_4++;
            }
            break;
        case 3:
            st07_event_16_step_3(wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4++;
            }
            // fall through
        case 5:
            st07_event_16_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Room_entry_mode  = 2;
                Room_entry_stage = 6;
                if (Map_obj_state_get(6, 0x205) == 3)
                {
                    Room_entry_room = 1;
                }
                else
                {
                    Room_entry_room = 4;
                }
                Room_entry_dest_z   = -0x1C2;
                Room_entry_rot      = 0x800;
                Room_entry_fade_out = 0xFF;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_in  = 2;
                wp->flags_0         = 0;
                Cd_subcmd(0, 1, 0);
                pl->flags_0 |= 1;
                Player_control_on(pl);
                Sce_flag_on(0x19);
            }
            break;
    }
}

// Sets the room-entry request (Room_entry): this stage's room `mode`, at the origin.
void st07_event_24_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 7;
    Room_entry_room     = mode;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st07_event_24_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st07_event_24_entry_set(7);
        child             = wp->child_24;
        child->flags_0    = (uint8)child->flags_0 | 2;
        child             = wp->child_34;
        child->routine_1  = 1;
        child->routine_2  = 0;
        child             = wp->child_38;
        child->routine_1  = 1;
        child->routine_2  = 0;
        child             = wp->child_3C;
        child->routine_1  = 1;
        child->routine_2  = 0;
        child             = wp->child_40;
        child->routine_1  = 1;
        child->routine_2  = 0;
        child             = wp->child_44;
        child->routine_1  = 1;
        child->routine_2  = 0;
        Map_layer_0_vel_x = -0x80;
        Map_layer_2_vel_x = -0x168;
        Map_layer_4_vel_x = -0x168;
        Map_layer_5_vel_x = -0x168;
        Map_layer_6_vel_x = -0x168;
        Map_layer_tbl[0].flags_0 |= 3;
        Map_layer_2_flags |= 3;
        Map_layer_4_flags |= 3;
        Map_layer_5_flags |= 3;
        Map_layer_6_flags |= 3;
    }
}

void st07_event_24_script_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st07_event_24_entry_set(5);
        wp->child_24->flags_0 &= 0xFD;
        // Signed here: the and takes -4, not 0xFC.
        *(sint8 *)&Map_layer_tbl[0].flags_0 &= ~3;
        *(sint8 *)&Map_layer_2_flags &= ~3;
        Map_layer_4_flags &= ~3;
        Map_layer_5_flags &= ~3;
        Map_layer_6_flags &= ~3;
    }
}

void st07_event_24_script_step_2(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st07_event_24_entry_set(6);
        child               = wp->child_28;
        child->routine_1    = 6;
        child->routine_2    = 0;
        child->u_C.b.byte_C = 1;
        child->flags_0 |= 2;
        child               = wp->child_2C;
        child->routine_1    = 2;
        child->routine_2    = 0;
        child->u_C.b.byte_C = 1;
        child->flags_0 |= 2;
        wp->child_30->flags_0 |= 2;
        wp->child_34->flags_0 |= 2;
        wp->child_38->flags_0 |= 2;
        wp->child_3C->flags_0 |= 2;
        wp->child_40->flags_0 |= 2;
        wp->child_44->flags_0 |= 2;
        pos.x = 0xB8;
        pos.y = -0x6E;
        pos.z = 0x12C;
        st07_smoke_open(&pos);
        pos.x = 0x46;
        pos.z = 0x10E;
        st07_smoke_open(&pos);
        pos.x = 0x3F;
        pos.z = 0xB4;
        st07_smoke_open(&pos);
        pos.z = 0x28;
        st07_smoke_open(&pos);
        pos.x = 0xC8;
        pos.z = 0x8C;
        st07_smoke_open(&pos);
    }
}

void st07_event_24_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_28;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0x50)
    {
        child            = wp->child_28;
        child->routine_1 = 7;
        child->routine_2 = 0;
    }
}

void st07_event_24_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_2C;
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x140)
    {
        child            = wp->child_2C;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st07_event_24_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_30;
        child->flags_0 &= 0xFD;
        child               = wp->child_28;
        child->routine_1    = 8;
        child->routine_2    = 0;
        child->u_C.b.byte_C = 1;
        child               = wp->child_2C;
        child->routine_1    = 5;
        child->routine_2    = 0;
    }
    child = wp->child_2C;
    if (*child->anim_98 == 9)
    {
        child               = wp->child_28;
        child->u_C.b.byte_C = 0;
    }
    if (wp->frame_10 == 0xA)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0xC1)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_C = 0;
    }
}

void st07_event_24_script_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    if (wp->frame_10 == 0)
    {
        temp_v1            = wp->child_2C;
        temp_v1->routine_1 = 6;
        temp_v1->routine_2 = 0;
    }
}

void st07_event_24_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    if (wp->frame_10 == 0)
    {
        temp_v1            = wp->child_28;
        temp_v1->routine_1 = 9;
        temp_v1->routine_2 = 0;
    }
}

void st07_event_24_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    if (wp->frame_10 == 0)
    {
        temp_v1            = wp->child_28;
        temp_v1->routine_1 = 0xA;
        temp_v1->routine_2 = 0;
    }
}

void st07_event_24_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0xB;
        child->routine_2 = 0;
        other            = wp->child_30;
        other->flags_0 |= 2;
        other               = wp->child_38;
        other->rotation.y   = 0x955;
        other               = wp->child_3C;
        other->rotation.y   = 0x555;
        child               = wp->child_2C;
        child->u_C.b.byte_C = 1;
        child->routine_1    = 7;
        child->routine_2    = 0;
    }
    if (wp->frame_10 == 0x78)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_C = 0;
        other               = wp->child_34;
        other->mesh_110     = 9;
        other->routine_1    = 7;
        other->routine_2    = 0;
    }
    if (wp->frame_10 == 0x7B)
    {
        other            = wp->child_38;
        other->mesh_110  = 9;
        other->routine_1 = 7;
        other->routine_2 = 0;
        other            = wp->child_3C;
        other->mesh_110  = 9;
        other->routine_1 = 7;
        other->routine_2 = 0;
    }
    if (wp->frame_10 == 0x81)
    {
        other            = wp->child_40;
        other->mesh_110  = 9;
        other->routine_1 = 7;
        other->routine_2 = 0;
    }
    if (wp->frame_10 == 0x83)
    {
        other            = wp->child_44;
        other->mesh_110  = 9;
        other->routine_1 = 7;
        other->routine_2 = 0;
    }
}

void st07_event_24_step_3(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    sint32 i;

    Sce_camera_start(0, 0, 0);
    i                      = 0;
    entry                  = st07_event_24_slots;
    Sce_camera_work.cmd_C0 = st07_event_24_camera;
    wp->script_A4          = st07_event_24_script;
    do
    {
        Sce_slot_open(entry);
        i++;
        entry++;
    } while (i < 0xA);
}

void st07_event_24_step_call(STAGE_ROOM *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st07_event_24_run(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                pl->flags_0 &= 0xFC;
                Cd_xa_play_id(0x20000011);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x19;
                wp->routine_4++;
            }
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                Fade_start(2);
                wp->routine_4++;
            }
            break;
        case 3:
            st07_event_24_step_3(wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4++;
            }
            // fall through
        case 5:
            st07_event_24_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0xD;
                Room_entry_dest_x   = 0x708;
                Room_entry_dest_y   = -0x81;
                Room_entry_dest_z   = 0x50;
                Room_entry_rot      = 0x800;
                Room_entry_room     = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                wp->flags_0         = 0;
                Cd_subcmd(0, 1, 0);
                pl->flags_0 |= 1;
                Player_control_on(&Player_work);
                Sce_flag_on(0x54);
            }
            break;
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x00, id2 0x04.
void st07_em00_04_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st07_em00_04_init(wp);
        wp->routine_0++;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    st07_em00_04_action_tbl[wp->u_C.b.byte_C](wp);
}

void st07_em00_04_init(STAGE_OBJ *wp)
{
    sint16 y;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    if (wp->u_E.b.byte_E == 1)
    {
        wp->scale.words[0] = 0x4000400;
        wp->scale.words[1] = 0x400;
    }
    else
    {
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
    }
    if (wp->u_E.b.byte_F == 1)
    {
        wp->scale.v.pad = 0x318C;
    }
    else
    {
        wp->scale.v.pad = 0x4210;
    }
    wp->box_78             = 0;
    y                      = wp->position.y + Scr_height_check(wp);
    wp->position.y         = y;
    wp->routine_1          = 0;
    wp->position_fixed.v.y = y << 16;
}

void st07_em00_04_action_6(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
        return;
    }
    EM_Char_Move(wp);
}

void st07_em00_04_action_0(STAGE_OBJ *wp)
{
    sint32 size;

    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    size = 0x28;
    if (wp->scale.v.x == 0x400)
    {
        size = 0x50;
    }
    Model_Shadow_Trans(wp, size, 0x200, 0);
}

void st07_em00_04_action_1(STAGE_OBJ *wp)
{
    if (STAGE_SCENE_WORD(0x10) < 0x14)
    {
        wp->position.z -= 3;
        wp->position_fixed.v.z += -0x39581;
    }
    else if (STAGE_SCENE_WORD(0x10) < 0x28)
    {
        wp->position.x++;
        wp->position.z--;
        wp->position_fixed.v.x += 0x19581;
        wp->position_fixed.v.z -= 0x19581;
    }
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x28, 0x200, 0);
}

void st07_em00_04_action_2(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x80, 0, 0);
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x28, 0x200, 0);
}

void st07_em00_04_action_4(STAGE_OBJ *wp)
{
    if (STAGE_SCENE_WORD(0x10) < 0x14)
    {
        wp->position.z -= 3;
        wp->position_fixed.v.z += -0x39581;
        wp->position.x -= 3;
        wp->position_fixed.v.x += -0x39581;
    }
    else if (STAGE_SCENE_WORD(0x10) < 0x28)
    {
        wp->position.z--;
        wp->position_fixed.v.z += -0x19581;
    }
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x50, 0x200, 0);
}

void st07_em00_04_action_5(STAGE_OBJ *wp)
{
    if (STAGE_SCENE_WORD(0x10) >= 0x4C)
    {
        Obj_pos_set(wp, 0x100, 0, 0);
    }
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x50, 0x200, 0);
}

void st07_em00_04_action_10(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else if (STAGE_SCENE_PTR->frame_10 > 0x50)
    {
        if (STAGE_SCENE_PTR->frame_10 < 0x7D)
        {
            Obj_pos_set(wp, 0x80, 0, 0);
            EM_Char_Move(wp);
        }
        else if (STAGE_SCENE_PTR->frame_10 < 0x8B)
        {
            Obj_pos_set(wp, 0x80, 0, 0);
            if (STAGE_SCENE_PTR->frame_10 == 0x7D)
            {
                EM_Char_Set(wp, 0x13, 0);
            }
            else
            {
                EM_Char_Move(wp);
            }
        }
        else
        {
            EM_Char_Move(wp);
        }
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x28, 0x200, 0);
}

void st07_em00_04_action_24(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x40, 0, 0);
    if (wp->routine_1 == 0)
    {
        EM_Char_Set(wp, wp->u_C.b.byte_D, 0);
        wp->routine_1++;
    }
    else
    {
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x28, 0x200, 0);
}

void st07_em00_16_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
    st07_em00_16_main(wp);
}

void st07_em00_16_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->mesh_110  = 9;
        wp->value_100 = 0xC;
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->mesh_110 = 9;
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_pose_8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        wp->routine_2++;
    }
}

void st07_em00_16_main(STAGE_OBJ *wp)
{
    st07_em00_16_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if (wp->u_C.b.byte_C == 0)
    {
        EM_Char_Move(wp);
    }
}

void st07_em00_16_close(STAGE_EFFECT *wp)
{
    Close_EM_WORK(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x00, id2 0x16.
void st07_em00_16_move(STAGE_OBJ *wp)
{
    st07_em00_16_tbl[wp->routine_0](wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0B, id2 0x0A.
void st07_em0b_0a_move(STAGE_OBJ *wp)
{
    st07_em0b_0a_variant_tbl[wp->variant_3](wp);
}

void st07_em0b_0a_run(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        EM_Char_Set(wp, 0, 0);
        wp->routine_0++;
        return;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    EM_Char_Move(wp);
}

void st07_em0b_16_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
    st07_em0b_16_main(wp);
}

void st07_em0b_16_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st07_em0b_16_main(STAGE_OBJ *wp)
{
    st07_em0b_16_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st07_em0b_16_close(STAGE_EFFECT *wp)
{
    Close_WORK_5A4(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0B, id2 0x16.
void st07_em0b_16_move(STAGE_OBJ *wp)
{
    st07_em0b_16_tbl[wp->routine_0](wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x28, id2 0x0A.
void st07_em28_0a_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = 0;
        wp->position.y += Scr_height_check(wp);
        wp->position_fixed.v.y = wp->position.y << 16;
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_0++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x2B, id2 0x0A.
void st07_em2b_0a_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = 0;
        wp->position.y += Scr_height_check(wp);
        wp->position_fixed.v.y = wp->position.y << 16;
        EM_Char_Set(wp, 0, 0);
        wp->routine_0++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        EM_Char_Move(wp);
    }
    Model_Shadow_Trans(wp, 0x30, 0x200, 0);
}

void st07_em2b_16_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
    st07_em2b_16_main(wp);
}

void st07_em2b_16_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st07_em2b_16_main(STAGE_OBJ *wp)
{
    st07_em2b_16_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st07_em2b_16_close(STAGE_EFFECT *wp)
{
    Close_WORK_5A4(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x2B, id2 0x16.
void st07_em2b_16_move(STAGE_OBJ *wp)
{
    st07_em2b_16_tbl[wp->routine_0](wp);
}

void st07_w5a4_09_16_lips_eyes_show(STAGE_OBJ *wp)
{
    st07_w5a4_09_16_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x10000F,
                  Uv_cell_offset(st07_w5a4_09_16_eyes[0]->id, 0x33, 0x37, 5));
}

void st07_w5a4_09_16_lips_mouth_show(STAGE_OBJ *wp)
{
    st07_w5a4_09_16_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x120011,
                  Uv_cell_offset(st07_w5a4_09_16_mouth[0]->id, 0x33, 0x37, 5));
}

void st07_w5a4_09_16_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st07_w5a4_09_16_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st07_w5a4_09_16_eyes[0] += count;
            st07_w5a4_09_16_lips_eyes_show(wp);
        }
        else if (++st07_w5a4_09_16_eyes_timer[0] == p->count)
        {
            st07_w5a4_09_16_eyes_S = p + 1;
            st07_w5a4_09_16_lips_eyes_show(wp);
        }
    }
    p     = st07_w5a4_09_16_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st07_w5a4_09_16_mouth[0] += count;
            st07_w5a4_09_16_lips_mouth_show(wp);
        }
        else if (++st07_w5a4_09_16_mouth_timer[0] == p->count)
        {
            st07_w5a4_09_16_mouth_S = p + 1;
            st07_w5a4_09_16_lips_mouth_show(wp);
        }
    }
}

void st07_w5a4_09_16_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st07_w5a4_09_16_lip_cues.cue_0->u.end != 0xFF &&
        st07_w5a4_09_16_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st07_w5a4_09_16_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st07_w5a4_09_16_eyes[0] = st07_w5a4_09_16_eyes_tbl[st07_w5a4_09_16_lip_cues.cue_0->index];
        st07_w5a4_09_16_lips_eyes_show(wp);
        st07_w5a4_09_16_lip_cues.cue_0++;
    }
    if (st07_w5a4_09_16_lip_cues.cue_4->u.end != 0xFF &&
        st07_w5a4_09_16_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st07_w5a4_09_16_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st07_w5a4_09_16_mouth[0] = st07_w5a4_09_16_mouth_tbl[st07_w5a4_09_16_lip_cues.cue_4->index];
        st07_w5a4_09_16_lips_mouth_show(wp);
        st07_w5a4_09_16_lip_cues.cue_4++;
    }
    st07_w5a4_09_16_lips_update(wp);
}

void st07_w5a4_09_16_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    if (STAGE_GAME_SCE_NO == 6)
    {
        st07_w5a4_09_16_lip_cues.cue_0 = st07_w5a4_09_16_eyes_cues_6;
        st07_w5a4_09_16_lip_cues.cue_4 = st07_w5a4_09_16_mouth_cues_6;
    }
    else
    {
        st07_w5a4_09_16_lip_cues.cue_0 = st07_w5a4_09_16_eyes_cues;
        st07_w5a4_09_16_lip_cues.cue_4 = st07_w5a4_09_16_mouth_cues;
    }
    wp->routine_0++;
    st07_w5a4_09_16_main(wp);
}

void st07_w5a4_09_16_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_pose_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_09_16_main(STAGE_OBJ *wp)
{
    st07_w5a4_09_16_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if (wp->u_C.b.byte_C == 0)
    {
        EM_Char_Move(wp);
    }
    st07_w5a4_09_16_lips_cue(wp);
}

void st07_w5a4_09_16_close(STAGE_EFFECT *wp)
{
    Close_WORK_5A4(wp);
}

// The stage's WORK_5A4 table: kind 0x09, id2 0x16.
void st07_w5a4_09_16_move(STAGE_OBJ *wp)
{
    st07_w5a4_09_16_tbl[wp->routine_0](wp);
}

// The stage's WORK_5A4 table: kind 0x0B, id2 0x0A.
void st07_w5a4_0b_0a_move(STAGE_OBJ *wp)
{
    ST07_FACE *face;

    face = (ST07_FACE *)&wp->u_4E0.face;
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = 0;
        wp->position.y += Scr_height_check(wp);
        wp->position_fixed.v.y = wp->position.y << 16;
        EM_Char_Set(wp, 0, 0);
        st07_w5a4_0b_0a_face_start(wp, face, 0);
        wp->routine_0++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed.v;
        wp->rotation_prev       = wp->rotation;
        if (STAGE_SCENE_BYTE(8) == 4)
        {
            if (STAGE_SCENE_BYTE(9) == 1)
            {
                if (STAGE_SCENE_WORD(0x10) == 0xA)
                {
                    st07_w5a4_0b_0a_face_start(wp, face, 2);
                }
                else if (STAGE_SCENE_WORD(0x10) == 0x5A)
                {
                    st07_w5a4_0b_0a_face_start(wp, face, 0);
                }
            }
            else if (STAGE_SCENE_BYTE(9) == 2)
            {
                if (STAGE_SCENE_WORD(0x10) == 1)
                {
                    st07_w5a4_0b_0a_face_start(wp, face, 2);
                }
                else if (STAGE_SCENE_WORD(0x10) == 0x32)
                {
                    st07_w5a4_0b_0a_face_start(wp, face, 1);
                }
            }
        }
        EM_Char_Move(wp);
    }
    st07_w5a4_0b_0a_face_update(wp, face);
}

void st07_w5a4_0b_0a_face_start(STAGE_OBJ *wp, ST07_FACE *face, sint32 index)
{
    face->index_A = 0;
    face->shape_8 = 0;
    face->index_D = 0;
    face->shape_B = 0;
    face->prev_C  = -1;
    face->prev_9  = -1;
    face->eyes_0  = st07_w5a4_0b_0a_eyes_tbl[index];
    face->mouth_4 = st07_w5a4_0b_0a_mouth_tbl[index];
}

void st07_w5a4_0b_0a_face_update(STAGE_OBJ *wp, ST07_FACE *face)
{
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
    if (face->shape_8 != face->prev_9)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_8, 0x2A, 0x40, 6));
    }
    face->prev_9 = face->shape_8;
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
    face->shape_B = face->mouth_4[face->index_D];
    if (face->shape_B != face->prev_C)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_B, 0x2A, 0x40, 6));
    }
    face->prev_C = face->shape_B;
}

void st07_w5a4_0b_16_lips_eyes_show(STAGE_OBJ *wp)
{
    st07_w5a4_0b_16_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st07_w5a4_0b_16_eyes[0]->id, 0x2A, 0x40, 6));
}

void st07_w5a4_0b_16_lips_mouth_show(STAGE_OBJ *wp)
{
    st07_w5a4_0b_16_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st07_w5a4_0b_16_mouth[0]->id, 0x2A, 0x40, 6));
}

void st07_w5a4_0b_16_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st07_w5a4_0b_16_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st07_w5a4_0b_16_eyes[0] += count;
            st07_w5a4_0b_16_lips_eyes_show(wp);
        }
        else if (++st07_w5a4_0b_16_eyes_timer[0] == p->count)
        {
            st07_w5a4_0b_16_eyes_S = p + 1;
            st07_w5a4_0b_16_lips_eyes_show(wp);
        }
    }
    p     = st07_w5a4_0b_16_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st07_w5a4_0b_16_mouth[0] += count;
            st07_w5a4_0b_16_lips_mouth_show(wp);
        }
        else if (++st07_w5a4_0b_16_mouth_timer[0] == p->count)
        {
            st07_w5a4_0b_16_mouth_S = p + 1;
            st07_w5a4_0b_16_lips_mouth_show(wp);
        }
    }
}

void st07_w5a4_0b_16_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st07_w5a4_0b_16_lip_cues.cue_0->u.end != 0xFF &&
        st07_w5a4_0b_16_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st07_w5a4_0b_16_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st07_w5a4_0b_16_eyes[0] = st07_w5a4_0b_16_eyes_tbl[st07_w5a4_0b_16_lip_cues.cue_0->index];
        st07_w5a4_0b_16_lips_eyes_show(wp);
        st07_w5a4_0b_16_lip_cues.cue_0++;
    }
    if (st07_w5a4_0b_16_lip_cues.cue_4->u.end != 0xFF &&
        st07_w5a4_0b_16_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st07_w5a4_0b_16_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st07_w5a4_0b_16_mouth[0] = st07_w5a4_0b_16_mouth_tbl[st07_w5a4_0b_16_lip_cues.cue_4->index];
        st07_w5a4_0b_16_lips_mouth_show(wp);
        st07_w5a4_0b_16_lip_cues.cue_4++;
    }
    st07_w5a4_0b_16_lips_update(wp);
}

void st07_w5a4_0b_16_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    if (STAGE_GAME_SCE_NO == 6)
    {
        st07_w5a4_0b_16_lip_cues.cue_0 = st07_w5a4_0b_16_cues_6;
        st07_w5a4_0b_16_lip_cues.cue_4 = st07_w5a4_0b_16_cues_6;
    }
    else
    {
        st07_w5a4_0b_16_lip_cues.cue_0 = st07_w5a4_0b_16_eyes_cues;
        st07_w5a4_0b_16_lip_cues.cue_4 = st07_w5a4_0b_16_mouth_cues;
    }
    wp->routine_0++;
    st07_w5a4_0b_16_main(wp);
}

void st07_w5a4_0b_16_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_9(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_10(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_pose_11(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st07_w5a4_0b_16_main(STAGE_OBJ *wp)
{
    st07_w5a4_0b_16_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if (wp->u_C.b.byte_C == 0)
    {
        EM_Char_Move(wp);
    }
    st07_w5a4_0b_16_lips_cue(wp);
}

void st07_w5a4_0b_16_close(STAGE_EFFECT *wp)
{
    Close_WORK_5A4(wp);
}

// The stage's WORK_5A4 table: kind 0x0B, id2 0x16.
void st07_w5a4_0b_16_move(STAGE_OBJ *wp)
{
    st07_w5a4_0b_16_tbl[wp->routine_0](wp);
}

void st07_floater_idle(void)
{
}

void st07_floater_drift(ST07_MOVER *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->rot_z_44 = 0;
            wp->timer_C  = 0;
            wp->angle_E  = 0xC00;
            wp->routine_2++;
            // fall through
        case 1:
            if ((wp->rot_z_44 += 0x40) >= 0xC0)
            {
                wp->routine_3 = 5;
                wp->routine_2++;
            }
            break;
        case 2:
            if (--wp->routine_3 == 0)
            {
                wp->routine_2++;
            }
            break;
        case 3:
            if ((wp->rot_z_44 -= 0x40) < -0xBF)
            {
                wp->routine_2 = 0;
                wp->routine_3 = 5;
            }
            break;
        case 4:
            if (--wp->routine_3 == 0)
            {
                wp->routine_2 = 1;
            }
            break;
    }
    wp->pos_38.x += 5;
    wp->pos_38.y++;
    if (wp->pos_38.x > 0x180)
    {
        wp->routine_1 = 0;
    }
}

void st07_floater_spin(STAGE_OBJ *wp)
{
    wp->u_C.timer += 0x18;
    wp->u_E.angle += 0x14;
}

// WORK_50 kind 0x14: a model that drifts across rocking (routine_1 1) or spins at half size (2).
void st07_floater_move(ST07_MOVER *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR rot;
    STAGE_MATRIX m;
    uint8 variant;

    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 6;
        variant = 0;
        Model_work_init(wp, &variant);
        wp->color_40 = 0x808080;
        wp->value_10 = 0;
        wp->timer_C  = 0;
        wp->angle_E  = 0xC00;
        wp->rot_z_44 = 0;
        wp->value_46 = 0;
        wp->routine_0++;
    }
    else
    {
        st07_floater_action_tbl[wp->routine_1](wp);
    }
    STAGE_MATRIX_IDENTITY(wp->matrix.words);
    if (wp->routine_1 == 2)
    {
        scale.x = scale.y = scale.z = 0x100;
    }
    else
    {
        scale.x = scale.y = scale.z = 0x200;
    }
    ScaleMatrix(&wp->matrix.m, &scale);
    rot.x = wp->timer_C;
    rot.y = wp->angle_E;
    rot.z = wp->rot_z_44;
    STAGE_MATRIX_IDENTITY(m.w);
    RotMatrix(&rot, &m.m);
    MulMatrix(&wp->matrix.m, &m.m);
}

// Effect kind 8: emitters (timer_D 0) open a puff every 8 frames; the puffs rise and fade.
void st07_puff_move(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        st07_puff_emitter_tbl[wp->variant_3](wp);
    }
    else
    {
        st07_puff_rise_tbl[wp->variant_3](wp);
    }
}

void st07_puff_emitter_0(STAGE_OBJ *wp)
{
    STAGE_FX *ep;

    if (!(wp->routine_1 & 7))
    {
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 3;
            ep->kind_2    = 8;
            ep->timer_D   = 1;
            ep->variant_3 = 0;
            ep->value_C   = 0;
            ep->frame_E   = 0x14;
            ep->z_20      = wp->position_fixed.f.y.words.fraction;
            ep->x_1C      = wp->position_fixed.f.x.words.fraction;
            ep->y_1E      = wp->position_fixed.f.x.words.integer;
            ep->mode_14   = 0x3D48000E;
            ep->color_18  = 0x2E808080;
            ep->u_22      = 0x20;
            ep->v_23      = 0;
            ep->w_24      = (rand() & 7) + 0x10;
        }
    }
    wp->routine_1++;
}

void st07_puff_rise_0(STAGE_FX *wp)
{
    if (STAGE_SCENE_BYTE(8) == 1)
    {
        wp->flags_0 |= 2;
    }
    else
    {
        wp->flags_0 &= ~2;
    }
    if (wp->frame_E > 0)
    {
        switch (wp->frame_E)
        {
            case 5:
            case 10:
            case 15:
                wp->u_22 += 0x20;
                break;
        }
        wp->y_1E -= 1 + (sint8)(wp->frame_E / 3);
        wp->w_24 += (sint8)(wp->frame_E / 6) + 1;
        wp->frame_E--;
        return;
    }
    Close_EFFECT_WORK(wp);
}

void st07_puff_emitter_1(STAGE_OBJ *wp)
{
    STAGE_FX *ep;

    if (!(wp->routine_1 & 7))
    {
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 3;
            ep->kind_2    = 8;
            ep->variant_3 = 1;
            ep->value_C   = 0;
            ep->timer_D   = 1;
            ep->frame_E   = 0x20;
            ep->z_20      = wp->position_fixed.f.y.words.fraction + (rand() & 3);
            ep->x_1C      = wp->position_fixed.f.x.words.fraction + (rand() & 3);
            ep->y_1E      = wp->position_fixed.f.x.words.integer;
            ep->mode_14   = 0x3D4E002E;
            ep->color_18  = 0x2E404040;
            ep->u_22      = 0x20;
            ep->v_23      = 0;
            ep->w_24      = (rand() & 3) + 0x12;
        }
    }
    wp->routine_1++;
}

void st07_puff_rise_1(STAGE_FX *wp)
{
    if (STAGE_SCENE_BYTE(8) == 3 && STAGE_SCENE_WORD(0x10) > 0)
    {
        wp->flags_0 |= 2;
    }
    else
    {
        wp->flags_0 &= ~2;
    }
    if (wp->frame_E > 0)
    {
        wp->color_18 += -0x20202;
        if (wp->frame_E > 0x10)
        {
            wp->y_1E--;
        }
        else
        {
            wp->y_1E -= 2;
        }
        wp->frame_E--;
        return;
    }
    Close_EFFECT_WORK(wp);
}

void st07_smoke_puff_init(STAGE_FX *wp)
{
    wp->timer_D = 0;
    wp->mode_14 = 0x3D48002E;
    wp->flags_0 |= 0x22;
    wp->u_22             = ((rand() & 3) << 5) + 0x20;
    wp->v_23             = 0;
    wp->h_26             = 0;
    wp->value_38.value   = 0x80000;
    wp->value_3C.half[1] = 0;
    wp->value_3C.half[0] = 0;
    wp->routine_0++;
    st07_smoke_puff_main(wp);
}

void st07_smoke_puff_main(STAGE_FX *wp)
{
    if (wp->routine_1 == 0)
    {
        if (++wp->timer_D == 0x20)
        {
            wp->routine_1++;
        }
    }
    else if (--wp->timer_D == 0)
    {
        wp->routine_0++;
    }
    wp->y_30.value -= 9830.4;
    wp->value_38.value += 6553.6;
    wp->value_3C.half[0] += 128.0;
    wp->value_3C.words.integer += 0x89;
    wp->x_1C     = (wp->x_2C.value + rsin(wp->value_3C.words.integer) * 16) >> 16;
    wp->y_1E     = wp->y_30.value >> 16;
    wp->z_20     = wp->z_34.value >> 16;
    wp->w_24     = wp->value_38.value >> 16;
    wp->color_18 = wp->timer_D * 0x10101 + 0x2E000000;
    wp->h_26     = wp->value_3C.half[0] >> 8;
}

void st07_smoke_puff_close(STAGE_EFFECT *wp)
{
    Close_EFFECT_WORK(wp);
}

void st07_smoke_emitter_init(STAGE_OBJ *wp)
{
    wp->u_C.b.byte_D = (rand() & 7) + 0x1E;
    wp->routine_0++;
}

void st07_smoke_emitter_main(STAGE_OBJ *wp)
{
    STAGE_FX *ep;

    if (--wp->u_C.b.byte_D == 0)
    {
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0     = 1;
            ep->kind_2      = 0xD;
            ep->variant_3   = 1;
            ep->value_C     = 0xD;
            ep->u_28.object = wp;
            ep->flags_6 |= 0x20;
            ep->x_2C.value = (sint16)wp->position_fixed.f.x.words.fraction << 16;
            ep->y_30.value = wp->position_fixed.f.x.words.integer << 16;
            ep->z_34.value = (sint16)wp->position_fixed.f.y.words.fraction << 16;
        }
        wp->u_C.b.byte_D = (rand() & 7) + 0x1E;
    }
}

void st07_smoke_emitter_close(STAGE_EFFECT *wp)
{
    Close_EFFECT_WORK(wp);
}

// Effect kind 0xD: an emitter (variant 0) and the puffs it opens, which rise in a spiral.
void st07_smoke_move(STAGE_FX *wp)
{
    if (wp->variant_3 == 0)
    {
        st07_smoke_emitter_tbl[wp->routine_0](wp);
    }
    else
    {
        st07_smoke_puff_tbl[wp->routine_0](wp);
    }
}

STAGE_FX *st07_smoke_open(STCOM_SVECTOR *pos)
{
    STAGE_FX *ep;

    ep = (STAGE_FX *)Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0xD;
        ep->value_C   = 0xD;
        ep->x_1C      = pos->x;
        ep->y_1E      = pos->y;
        ep->z_20      = pos->z;
        ep->variant_3 = 0;
        ep->flags_6 |= 0x20;
        return ep;
    }
    return NULL;
}
