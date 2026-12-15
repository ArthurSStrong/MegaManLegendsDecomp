#include "common.h"
#include "st1e.h"

// Installs the stage's slot routine tables.
void st1e_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st1e_em_kind_tbl;
    STAGE_TABLE_5A4      = st1e_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st1e_shl_kind_tbl;
    STAGE_TABLE_48       = st1e_w48_kind_tbl;
    STAGE_TABLE_24       = st1e_eve_kind_tbl;
    STAGE_TABLE_50       = st1e_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st1e_room_init(void)
{
    STAGE_MAP *map;
    sint16 *cells;
    void *spawn;

    map = &STAGE_MAP_TBL[Game_work.value_51];
    Map_layer_set(st1e_room_layer_tbl[Game_work.value_51]);
    STAGE_MAP_WORK_PTR->w     = map->w;
    STAGE_MAP_WORK_PTR->h     = map->h;
    STAGE_MAP_WORK_PTR->x0    = map->x0;
    STAGE_MAP_WORK_PTR->z0    = map->z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = map->cells;
    STAGE_PL_BYTE(0x44E)      = 0;
    spawn                     = st1e_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st1e_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st1e_room_shade_tbl[st1e_room_shade_idx[Game_work.value_51]],
                 st1e_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st1e_room_reset();
}

// Resets the room script's routines.
void st1e_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st1e_room_script(void)
{
    st1e_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
}

void st1e_room0_script_11(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x4C);
        wp->routine_4++;
    }
}

// Sets the script camera.
void st1e_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x1E;
    Room_entry_room     = mode;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st1e_event_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(3);
        child                     = wp->child_24;
        child->position_fixed.v.z = 0x6500000;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.y = 0;
        child->routine_1          = 4;
        child->routine_2          = 0;
        child->flags_0 |= 2;
        other = wp->child_28;
        other->flags_0 &= ~2;
        other = wp->child_2C;
        other->flags_0 &= ~2;
    }
}

void st1e_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(1);
        child            = wp->child_28;
        child->routine_1 = 0;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        child            = wp->child_2C;
        child->routine_1 = 0;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        other            = wp->child_30;
        other->routine_1 = 2;
        other->routine_2 = 0;
        other->flags_0 |= 2;
    }
    if (wp->frame_10 == 0xBA)
    {
        child = wp->child_2C;
        child->routine_2++;
    }
}

void st1e_event_script_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 1;
        child_2C->routine_2 = 0;
        child_30            = wp->child_30;
        child_30->routine_1 = 2;
        child_30->routine_2 = 0;
    }
}

void st1e_event_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 2;
        child_2C->routine_2 = 0;
        child_30            = wp->child_30;
        child_30->routine_1 = 0;
        child_30->routine_2 = 0;
    }
}

void st1e_event_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_28;

    if (wp->frame_10 == 0)
    {
        child_2C = wp->child_2C;
        child_2C->flags_0 &= ~2;
        child_28 = wp->child_28;
        child_28->routine_2++;
    }
}

void st1e_event_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 0;
        child_2C->routine_2 = 0;
        child_2C->flags_0 |= 2;
        child_30            = wp->child_30;
        child_30->routine_1 = 2;
        child_30->routine_2 = 0;
    }
    if (wp->frame_10 == 0x8C)
    {
        child_2C = wp->child_2C;
        child_2C->routine_2++;
    }
}

void st1e_event_script_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_28;
    STAGE_OBJ *child_2C;

    if (wp->frame_10 == 0)
    {
        child_28 = wp->child_28;
        child_28->routine_2++;
        child_2C = wp->child_2C;
        child_2C->flags_0 &= ~2;
    }
}

void st1e_event_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
        other            = wp->child_30;
        other->routine_1 = 2;
        other->routine_2 = 0;
    }
    if (wp->frame_10 == 0xBE)
    {
        child = wp->child_28;
        child->routine_2++;
    }
}

void st1e_event_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_28;

    if (wp->frame_10 == 0)
    {
        child_28                     = wp->child_28;
        child_28->routine_1          = 2;
        child_28->position_fixed.v.x = 0xFF8D0000;
        child_28->position_fixed.v.z = 0xFEE50000;
        child_28->routine_2          = 0;
        child_28->rotation.y         = 0xCE4;
    }
}

void st1e_event_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;
    STAGE_OBJ *child_28;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 1;
        child_2C->routine_2 = 0;
        child_30            = wp->child_30;
        child_30->routine_1 = 2;
        child_30->routine_2 = 0;
    }
    if (wp->frame_10 == 0x23)
    {
        child_28 = wp->child_28;
        child_28->routine_2++;
    }
}

void st1e_event_script_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 3;
        child_2C->routine_2 = 0;
        child_30            = wp->child_30;
        child_30->routine_1 = 1;
        child_30->routine_2 = 0;
    }
}

void st1e_event_script_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    STAGE_50 *ep;
    sint32 i;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(2);
        child                     = wp->child_24;
        child->routine_1          = 1;
        child->position_fixed.v.x = 0xEC780000;
        child->routine_2          = 0;
        child->position_fixed.v.y = 0xF98E0000;
        child->position_fixed.v.z = 0;
        child->rotation.y         = 0;
        child->flags_0 |= 2;
        child = wp->child_30;
        child->flags_0 &= ~2;
        other = wp->child_28;
        other->flags_0 &= ~2;
        other = wp->child_2C;
        other->flags_0 &= ~2;
        for (i = 0; i < 0xB; i++)
        {
            ep = Open_WORK_50();
            if (ep != NULL)
            {
                ep->flags_0   = 1;
                ep->variant_3 = i;
                ep->kind_2    = 0x2A;
                ep->flags_6 |= 0x20;
            }
        }
    }
    if (wp->frame_10 == 0xBD)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
        child->routine_2 = 0;
        Obj_work_flag_change(0x100, 0x80);
    }
}

void st1e_event_script_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_34;
    STAGE_OBJ *child_38;
    STAGE_OBJ *child_3C;
    STAGE_OBJ *child_40;
    STAGE_OBJ *child_48;
    STAGE_OBJ *child_4C;

    if (wp->frame_10 == 0)
    {
        child_34 = wp->child_34;
        child_34->flags_0 |= 2;
        child_38 = wp->child_38;
        child_38->flags_0 |= 2;
        child_3C = wp->child_3C;
        child_3C->flags_0 |= 2;
        child_40 = wp->child_40;
        child_40->flags_0 |= 2;
        child_48 = wp->child_48;
        child_48->flags_0 |= 2;
        child_4C = wp->child_4C;
        child_4C->flags_0 |= 2;
    }
}

void st1e_event_script_step_13(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_50;
        child->flags_0 |= 2;
        child                     = wp->child_44;
        child->rotation.y         = 0x800;
        child->position_fixed.v.x = 0xF4480000;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0xD2)
    {
        child            = wp->child_50;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_44;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st1e_event_script_step_14(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_44;
    STAGE_OBJ *child_24;

    if (wp->frame_10 == 0)
    {
        child_44                     = wp->child_44;
        child_44->rotation.y         = 0x4B0;
        child_44->position_fixed.v.x = 0xF1DC0000;
        child_24                     = wp->child_24;
        child_24->routine_1          = 2;
        child_24->position_fixed.v.x = 0xFC180000;
        child_24->position_fixed.v.y = 0xE8900000;
        child_24->position_fixed.v.z = 0xD5080000;
        child_24->routine_2          = 0;
        child_24->rotation.y         = 0xF0A;
    }
    if (wp->frame_10 == 0x59)
    {
        child_24            = wp->child_24;
        child_24->routine_1 = 0;
        child_24->routine_2 = 0;
    }
}

void st1e_event_script_step_15(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *child_34;
    STAGE_OBJ *child_38;
    STAGE_OBJ *child_3C;
    STAGE_OBJ *child_40;
    STAGE_OBJ *child_48;
    STAGE_OBJ *child_4C;
    STAGE_OBJ *child_44;
    STAGE_OBJ *child_50;
    STAGE_OBJ *child_24;
    STAGE_OBJ *child_28;
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(1);
        child_34 = wp->child_34;
        child_34->flags_0 &= ~2;
        child_38 = wp->child_38;
        child_38->flags_0 &= ~2;
        child_3C = wp->child_3C;
        child_3C->flags_0 &= ~2;
        child_40 = wp->child_40;
        child_40->flags_0 &= ~2;
        child_48 = wp->child_48;
        child_48->flags_0 &= ~2;
        child_4C = wp->child_4C;
        child_4C->flags_0 &= ~2;
        child_44 = wp->child_44;
        child_44->flags_0 &= ~2;
        child_50 = wp->child_50;
        child_50->flags_0 &= ~2;
        child_24 = wp->child_24;
        child_24->flags_0 &= ~2;
        child                     = wp->child_28;
        child->routine_1          = 3;
        child->routine_2          = 0;
        child->position_fixed.v.x = 0xFFA10000;
        child->flags_0 |= 2;
        child->position_fixed.v.y = 0xFFA40000;
        child                     = wp->child_2C;
        child->routine_1          = 1;
        child->routine_2          = 0;
        child->flags_0 |= 2;
        child_28            = wp->child_30;
        child_28->routine_1 = 2;
        child_28->routine_2 = 0;
        child_28->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x78)
    {
        child            = wp->child_28;
        child->routine_2 = 3;
    }
}

void st1e_event_script_step_16(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_2C;
    STAGE_OBJ *child_30;

    if (wp->frame_10 == 0)
    {
        child_2C            = wp->child_2C;
        child_2C->routine_1 = 4;
        child_2C->routine_2 = 0;
        child_30            = wp->child_30;
        child_30->routine_1 = 2;
        child_30->routine_2 = 0;
    }
}

void st1e_event_script_step_17(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_28;

    if (wp->frame_10 == 0)
    {
        child_28                     = wp->child_28;
        child_28->routine_1          = 4;
        child_28->position_fixed.v.x = 0xFFB90000;
        child_28->routine_2          = 0;
        child_28->position_fixed.v.y = 0xFF9F0000;
    }
}

void st1e_event_script_step_18(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child               = wp->child_2C;
        child->routine_1    = 5;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 1;
        child               = wp->child_30;
        child->routine_1    = 3;
        child->routine_2    = 0;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x3C)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_D = 0;
        child               = wp->child_30;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x55)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_D = 1;
        child               = wp->child_30;
        child->u_C.b.byte_D = 1;
    }
    if (wp->frame_10 == 0x67)
    {
        child               = wp->child_30;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x69)
    {
        child               = wp->child_2C;
        child->u_C.b.byte_D = 0;
    }
    if (wp->frame_10 == 0x71)
    {
        child               = wp->child_30;
        child->u_E.b.byte_E = 0;
        child->routine_1    = 4;
    }
}

void st1e_event_script_step_19(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(5);
        child = wp->child_2C;
        child->flags_0 &= ~2;
        child = wp->child_28;
        child->flags_0 &= ~2;
        child = wp->child_30;
        child->flags_0 &= ~2;
        child                     = wp->child_24;
        child->routine_1          = 3;
        child->scale.v.z          = 0x20;
        child->scale.v.y          = 0x20;
        child->scale.v.x          = 0x20;
        child->position_fixed.v.x = 0xFED40000;
        child->position_fixed.v.y = 0xFE700000;
        child->routine_2          = 0;
        child->position_fixed.v.z = 0;
        child->rotation.y         = 0xDAC;
        child->flags_0 |= 2;
        // Set but never used.
        pos.z = 0;
        pos.x = 0;
        pos.y = -0xC8;
    }
}

void st1e_event_script_step_20(STAGE_ROOM *wp)
{
    STAGE_OBJ *child_24;

    if (wp->frame_10 == 0)
    {
        st1e_entry_set(3);
        child_24                     = wp->child_24;
        child_24->routine_1          = 2;
        child_24->scale.v.z          = 0x200;
        child_24->scale.v.y          = 0x200;
        child_24->scale.v.x          = 0x200;
        child_24->position_fixed.v.y = 0xFEA20000;
        child_24->routine_2          = 0;
        child_24->position_fixed.v.x = 0;
        child_24->position_fixed.v.z = 0xFA00000;
        child_24->rotation.y         = 0;
    }
}

void st1e_event_script_step_21(STAGE_ROOM *wp)
{
    STAGE_EFFECT *ep;

    switch (wp->routine_5)
    {
        case 0:
            Fade_start(0xB);
            wp->routine_5++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                wp->child_24->flags_0 &= ~2;
                Map_layer_tbl[0].flags_0 &= ~3;
                Cd_read_comb(0xCB);
                wp->routine_5++;
            }
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x20010000);
                Sound_work.volume_6 = 0x64;
                wp->routine_5++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                ep = (STAGE_EFFECT *)Open_EFFECT_WORK();
                if (ep != NULL)
                {
                    ep->flags_0   = 1;
                    ep->kind_2    = 0x22;
                    ep->variant_3 = 0;
                    ep->flags_6 |= 0x20;
                }
                Fade_start(2);
                wp->routine_5++;
            }
            break;
        case 4:
            break;
        case 5:
            Sound_fade_speed = 1;
            Sound_fade_start(0x40);
            wp->routine_5++;
            break;
        case 6:
            if (Sound_fade_flags == 0)
            {
                Sound_fade_speed    = 4;
                Sound_work.volume_6 = 0x7F;
                Fade_start(0xB);
                wp->routine_5++;
            }
            break;
        case 7:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
    }
}

void st1e_event_init(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *entry;
    STAGE_EV *ep;
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(st1e_event_script, st1e_event_camera);
    for (i = 0, entry = st1e_event_slot_tbl; i < 0xC; i++, entry++)
    {
        Sce_slot_open(entry);
    }
    ep = Open_EVE_WORK();
    if (ep != NULL)
    {
        ep->flags_0 = 1;
        ep->kind_2  = 6;
        ep->value_F = 0;
        ep->flags_6 |= 0x20;
    }
}

void st1e_event_step_call(STAGE_ROOM *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st1e_event_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Player_work.flags_0 &= ~3;
                Cd_xa_play_id(0x2000001D);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x1E;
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
            st1e_event_init(wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && *(uint8 *)wp->tbl_A4 == 0xFF)
            {
                Fade_start(0xB);
                wp->routine_4++;
            }
            // fall through
        case 5:
            st1e_event_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x15;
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

// Capcom's EM09_49.C (see notes/overlays.md): the EM table's kind 0x09; the file is named after it.
void StXX_em09_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

// EM09_49.C: the EM table's kind 0x13 (same code as StXX_em09_49_move).
void StXX_em13_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

// EM09_49.C: the EM table's kind 0x17 (same code as StXX_em09_49_move).
void StXX_em17_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

void StXX_em26_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

void StXX_em2d_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        wp->routine_0++;
    }
    if (wp->routine_1 == 0)
    {
        if (wp->routine_2 == 0)
        {
            EM_Char_Set(wp, 0, 0);
            wp->routine_2++;
        }
    }
    else if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

void StXX_em34_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

void StXX_em38_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        EM_Char_Set(wp, 1, 0);
        wp->routine_0++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

void StXX_em5c_49_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x42100200;
        wp->routine_0++;
    }
    if (wp->routine_1 == 0)
    {
        if (wp->routine_2 == 0)
        {
            EM_Char_Set(wp, 0, 0);
            wp->routine_2++;
        }
    }
    else if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

STAGE_10C *StXX_set_shl38(sint32 *pos, sint16 angle, sint16 speed, uint8 variant)
{
    STAGE_10C *op;

    op = Open_SHL_WORK();
    if (op != NULL)
    {
        op->kind_2    = 0x38;
        op->variant_3 = variant;
        op->flags_0 |= 1;
        op->x_CC      = pos[0];
        op->z_D4      = pos[1];
        op->radius_DC = 0;
        op->angle_DE  = angle;
        op->speed_E0  = speed;
    }
    return op;
}

void StXX_shl38_move(STAGE_10C *wp)
{
    STCOM_FIXED_VECTOR scale;

    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 6;
        Model_work_init(wp, &wp->variant_3);
        wp->color_B4 = 0x808080;
        wp->routine_1++;
    }
    wp->radius_DC += wp->speed_E0;
    wp->position_fixed.v.x = (wp->x_CC << 16) + wp->radius_DC * rsin(wp->angle_DE) * 16;
    wp->position_fixed.v.z = (wp->z_D4 << 16) + wp->radius_DC * rcos(wp->angle_DE) * 16;
    wp->position_fixed.v.y = wp->y_D0 << 16;
    wp->position_AC.x = wp->position.x = wp->position_fixed.f.x.words.integer;
    wp->position_AC.y = wp->position.y = wp->position_fixed.f.y.words.integer;
    wp->position_AC.z = wp->position.z = wp->position_fixed.f.z.words.integer;
    STAGE_MATRIX_IDENTITY(wp->matrix_8C.w);
    scale.z = 0x1000;
    scale.y = 0x1000;
    scale.x = 0x1000;
    ScaleMatrix(&wp->matrix_8C.m, &scale);
}

void st1e_em0a_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st1e_em0a_pose_0(void)
{
}

void st1e_em0a_pose_1(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x80, 0, 0);
}

void st1e_em0a_pose_2(STAGE_OBJ *wp)
{
    Obj_pos_set(wp, 0x100, 0, 0);
}

void st1e_em0a_pose_3(STAGE_OBJ *wp)
{
    wp->position_fixed.v.y += -0x2C71C;
    wp->rotation.y += 0xA;
    Obj_pos_set(wp, 0x80, 0, 0);
}

void st1e_em0a_pose_4(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += -0xC977A;
}

void st1e_em0a_main(STAGE_OBJ *wp)
{
    st1e_em0a_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A.
void st1e_em0a_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1e_em0a_init(wp);
    }
    st1e_em0a_main(wp);
}

void st1e_em27_init(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
    st1e_em27_main(wp);
}

void st1e_actor_anim_2_1cf8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0x3B);
        wp->routine_2++;
    }
}

void st1e_actor_anim_1_1d44(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st1e_actor_anim_2_1d90(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st1e_actor_anim_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st1e_em27_pose_4(STAGE_OBJ *wp)
{
    wp->rotation.z += 0x11C;
}

void st1e_em27_main(STAGE_OBJ *wp)
{
    if (wp->u_E.b.byte_E != wp->u_E.b.byte_F)
    {
        Model_work_init(wp, &wp->u_E.b.byte_E);
    }
    wp->u_E.b.byte_F = wp->u_E.b.byte_E;
    st1e_em27_pose_tbl[wp->routine_1](wp);
}

void st1e_em27_close(STAGE_EFFECT *wp)
{
    Close_EM_WORK(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x27.
void st1e_em27_move(STAGE_OBJ *wp)
{
    st1e_em27_tbl[wp->routine_0](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        if (wp->routine_1 == 4)
        {
            EM_Char_Move2(wp);
            EM_World_Pos_Calc_YXZ(wp);
        }
        else
        {
            EM_Char_Move(wp);
        }
    }
}

void st1e_w5a4_05_lips_part0_show(STAGE_OBJ *wp)
{
    st1e_w5a4_05_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st1e_w5a4_05_eyes[0]->id, 0x2A, 0x33, 6));
}

void st1e_w5a4_05_lips_part1_show(STAGE_OBJ *wp)
{
    st1e_w5a4_05_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st1e_w5a4_05_mouth[0]->id, 0x2A, 0x33, 6));
}

void st1e_w5a4_05_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st1e_w5a4_05_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1e_w5a4_05_eyes[0] += count;
            st1e_w5a4_05_lips_part0_show(wp);
        }
        else if (++st1e_w5a4_05_eyes_timer[0] == p->count)
        {
            st1e_w5a4_05_eyes_S = p + 1;
            st1e_w5a4_05_lips_part0_show(wp);
        }
    }
    p     = st1e_w5a4_05_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1e_w5a4_05_mouth[0] += count;
            st1e_w5a4_05_lips_part1_show(wp);
        }
        else if (++st1e_w5a4_05_mouth_timer[0] == p->count)
        {
            st1e_w5a4_05_mouth_S = p + 1;
            st1e_w5a4_05_lips_part1_show(wp);
        }
    }
}

void st1e_w5a4_05_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st1e_w5a4_05_lip_cues.cue_0->u.end != 0xFF &&
        st1e_w5a4_05_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st1e_w5a4_05_lip_cues.cue_0->line == scene->value_1C)
    {
        st1e_w5a4_05_eyes[0] = st1e_w5a4_05_eyes_tbl[st1e_w5a4_05_lip_cues.cue_0->index];
        st1e_w5a4_05_lips_part0_show(wp);
        st1e_w5a4_05_lip_cues.cue_0++;
    }
    if (st1e_w5a4_05_lip_cues.cue_4->u.end != 0xFF &&
        st1e_w5a4_05_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st1e_w5a4_05_lip_cues.cue_4->line == scene->value_1C)
    {
        st1e_w5a4_05_mouth[0] = st1e_w5a4_05_mouth_tbl[st1e_w5a4_05_lip_cues.cue_4->index];
        st1e_w5a4_05_lips_part1_show(wp);
        st1e_w5a4_05_lip_cues.cue_4++;
    }
    st1e_w5a4_05_lips_update(wp);
}

void st1e_w5a4_05_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x42100200;
    st1e_w5a4_05_lip_cues.cue_0 = st1e_w5a4_05_eyes_cues;
    st1e_w5a4_05_lip_cues.cue_4 = st1e_w5a4_05_mouth_cues;
    wp->routine_0++;
}

void st1e_w5a4_05_pose_0(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x10, 0);
            wp->u_C.b.byte_D = 1;
            wp->routine_2++;
            break;
        case 1:
            break;
        case 2:
            wp->u_C.b.byte_D = 0;
            if (*wp->anim_98 == 9)
            {
                wp->u_C.b.byte_D = 1;
                wp->routine_2++;
            }
            break;
        case 3:
            break;
        case 4:
            wp->u_C.b.byte_D = 0;
            break;
    }
}

void st1e_w5a4_05_pose_1(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x11, 0);
            wp->u_C.b.byte_D = 0;
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 9)
            {
                wp->u_C.b.byte_D = 1;
                wp->routine_2++;
            }
            break;
        case 2:
            break;
        case 3:
            wp->u_C.b.byte_D = 0;
            if (*wp->anim_98 == 0x14)
            {
                wp->routine_2++;
            }
            break;
        case 4:
            wp->position_fixed.v.x += 0x28000;
            if (*wp->anim_98 == 0x3D)
            {
                wp->routine_2++;
            }
            break;
        case 5:
            break;
    }
}

void st1e_w5a4_05_pose_2(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x12, 0);
            wp->u_C.b.byte_D = 0;
            wp->routine_2++;
            break;
        case 1:
            wp->position_fixed.v.x += 0x1B102;
            wp->position_fixed.v.z += -0x9D9A;
            if (*wp->anim_98 == 0x13)
            {
                wp->routine_2++;
            }
            break;
        case 2:
            wp->position_fixed.v.x += 0x12CB3;
            wp->position_fixed.v.z -= 0x6D72;
            if (*wp->anim_98 == 0x1D)
            {
                wp->routine_2++;
            }
            break;
        case 3:
            if (*wp->anim_98 == 0x31)
            {
                wp->u_C.b.byte_D = 1;
                wp->routine_2++;
            }
            break;
        case 4:
            break;
        case 5:
            wp->u_C.b.byte_D = 0;
            break;
    }
}

void st1e_w5a4_05_pose_3(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x13, 0);
            wp->u_C.b.byte_D = 0;
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 0x18)
            {
                EM_Char_Set(wp, 0x14, 0);
                wp->routine_2++;
            }
            break;
        case 2:
            break;
        case 3:
            if (*wp->anim_98 == 0xB)
            {
                EM_Char_Set(wp, 0x15, 0);
                wp->routine_2++;
            }
            break;
        case 4:
            break;
    }
}

void st1e_actor_anim_16(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st1e_w5a4_05_main(STAGE_OBJ *wp)
{
    st1e_w5a4_05_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st1e_w5a4_05_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x05.
void st1e_w5a4_05_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1e_w5a4_05_init(wp);
    }
    st1e_w5a4_05_main(wp);
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}
