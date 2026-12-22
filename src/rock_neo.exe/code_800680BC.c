#include "common.h"
#include "code_800680bc.h"

void event_room_set(sint32 arg)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x18;
    Room_entry_room     = arg;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void screen_tile_draw(sint32 r, sint32 g, sint32 b, uint16 tpage)
{
    CODE68_TILE *tile;
    POLY_FT4 *packet;
    POLY_FT4 *mode;

    tile = (CODE68_TILE *)*CODE68_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->g0   = g;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->r0   = r;
    tile->b0   = b;
    tile->code |= 2;
    packet             = *CODE68_PACKET_PTR;
    mode               = packet + 1;
    *CODE68_PACKET_PTR = mode;
    SetDrawMode((DR_MODE *)mode, 0, 0, (tpage << 5) | 0xF, NULL);
    (*CODE68_PACKET_PTR)++;
    addPrim(&Disp_env_ptr->tag74, tile);
    addPrim(&Disp_env_ptr->tag74, mode);
}

void Event_scene_step_0(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_9 = 0;
        child->routine_a = 0;
        child->flags_0 |= 2;
        event_room_set(0);
    }
}

void Event_scene_step_1(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(1);
        wp->child_24->flags_0 &= ~2;
        child            = wp->child_28;
        child->routine_9 = 0xB;
        child->x_1c      = 0xFE480000;
        child->routine_a = 0;
        child->z_24      = 0xFE700000;
        child->flags_0 |= 2;
        child            = wp->child_2c;
        child->routine_9 = 0;
        child->routine_a = 0;
        child->flags_0 |= 2;
        wp->child_30->flags_0 |= 2;
    }
}

void Event_scene_step_2(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2c;
        child->routine_9 = 1;
        child->angle_56  = 0x800;
        child->routine_a = 0;
        child->x_1c      = 0xFEA20000;
        child->flags_0 |= 2;
    }
}

// The 0xD2 colours are set in field order; that keeps 0x2108 and 0x2D6B live together.
void Event_scene_step_3(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_9 = 1;
        child->x_1c      = 0xFE5C0000;
        child->z_24      = 0xFF380000;
        child->routine_a = 0;
        child->angle_56  = 0xC00;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x3E)
    {
        child            = wp->child_28;
        child->routine_9 = 2;
        child->routine_a = 0;
    }
    if (wp->frame_10 == 0x52)
    {
        child            = wp->child_28;
        child->z_24      = 0xFF420000;
        child->value_14b = -1;
        child->value_14f = -1;
    }
    if (wp->frame_10 == 0x79)
    {
        child            = wp->child_28;
        child->routine_9 = 3;
        child->routine_a = 0;
    }
    if (wp->frame_10 == 0xD2)
    {
        child            = wp->child_28;
        child->routine_9 = 4;
        child->routine_a = 0;
        child->color_18e = 0x2108;
        child->color_19e = 0x2D6B;
        child->color_1a6 = 0x2108;
        child->color_1b6 = 0x2D6B;
        child->color_1be = 0x2108;
        child->color_1fe = 0x2108;
        child->color_206 = 0x2108;
        child->color_20e = 0x2108;
        child->color_216 = 0x2108;
        child->color_21e = 0x2108;
        child->hide_10b  = -1;
        child->hide_117  = -1;
        child->hide_143  = 0;
        child->hide_147  = 0;
    }
}

void Event_scene_step_4(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->timer_c == 0)
    {
        event_room_set(2);
        child = wp->child_28;
        child->flags_0 &= ~2;
        child = wp->child_2c;
        child->flags_0 &= ~2;
    }
}

void part_col_step(CODE68_CHILD *child, sint32 index)
{
    CODE68_PAL *pal = (CODE68_PAL *)((uint8 *)child + index * 8);

    if (pal->color_186 != 0x4210)
    {
        pal->color_186 += 0x421;
        if (pal->color_186 == 0x4210)
        {
            pal->color_186 = 0x4210;
        }
    }
}

void Event_scene_step_5(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(1);
        child            = wp->child_28;
        child->routine_9 = 5;
        child->x_1c      = 0xFE590000;
        child->z_24      = 0xFF3D0000;
        child->routine_a = 0;
        child->hide_10b  = 0;
        child->hide_117  = 0;
        child->hide_143  = -1;
        child->hide_147  = -1;
        child->flags_0 |= 2;
        child = wp->child_2c;
        child->flags_0 |= 2;
        wp->fade_on_64  = 1;
        wp->fade_abr_74 = 2;
        wp->fade_b_70   = 0;
        wp->fade_g_6c   = 0;
        wp->fade_r_68   = 0;
    }
    if (wp->frame_10 >= 0xE && wp->frame_10 < 0x15)
    {
        child = wp->child_28;
        part_col_step(child, 1);
        part_col_step(child, 3);
        part_col_step(child, 6);
        part_col_step(child, 7);
        part_col_step(child, 4);
        part_col_step(child, 0xF);
        part_col_step(child, 0x10);
        part_col_step(child, 0x11);
        part_col_step(child, 0x12);
        part_col_step(child, 0x13);
    }
    if (wp->frame_10 == 0x39)
    {
        child          = wp->child_28;
        child->value_d = 1;
    }
    if (wp->frame_10 == 0x57)
    {
        child          = wp->child_28;
        child->value_d = 0;
    }
    if (wp->frame_10 >= 0x5A && wp->frame_10 < 0x79)
    {
        wp->fade_r_68 += 9;
        wp->fade_g_6c += 9;
        wp->fade_b_70 += 9;
        if (wp->fade_r_68 >= 0xFF)
        {
            wp->fade_r_68 = wp->fade_g_6c = wp->fade_b_70 = 0xFF;
        }
    }
}

void Event_scene_step_6(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child                 = wp->child_2c;
        child->routine_9      = 1;
        child->routine_a      = 0;
        wp->fade_on_64        = 0;
        wp->child_30->value_e = -0x80;
    }
}

void Event_scene_step_7(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2c;
        child->routine_9 = 2;
        child->x_1c      = 0xFECC0000;
        child->routine_a = 0;
        child->z_24      = 0xFE840000;
        child            = wp->child_28;
        child->routine_9 = 0xC;
        child->routine_a = 0;
        child->x_1c      = 0xFE5C0000;
        child->angle_56  = 0;
    }
    if (wp->frame_10 == 0x11)
    {
        child            = wp->child_2c;
        child->routine_9 = 0;
        child->routine_a = 0;
        child->angle_56  = 0;
    }
}

void Event_scene_step_8(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_9 = 6;
        child->value_d   = 1;
        child->routine_a = 0;
        child->x_1c      = 0xFF380000;
        child->z_24      = 0xFF380000;
        child->angle_56  = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        child          = wp->child_28;
        child->value_d = 0;
    }
    if (wp->frame_10 == 0x66)
    {
        child            = wp->child_2c;
        child->routine_9 = 3;
        child->routine_a = 0;
        child->angle_56  = 0x800;
    }
}

void Event_scene_step_9(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2c;
        child->routine_9 = 4;
        child->routine_a = 0;
        child->angle_56  = 0x800;
    }
}

void Event_scene_step_10(CODE68_WORK *wp)
{
    if (wp->frame_10 == 0xA)
    {
        func_80101D94();
    }
}

void Event_scene_step_11(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2c;
        child->routine_9 = 5;
        child->routine_a = 0;
    }
}

void Event_scene_step_12(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_9 = 7;
        child->routine_a = 0;
    }
}

void Event_scene_step_13(CODE68_WORK *wp)
{
    CODE68_CHILD *child;
    CODE68_CHILD *other;

    if (wp->frame_10 == 0)
    {
        event_room_set(0);
        child            = wp->child_24;
        child->routine_9 = 1;
        child->routine_a = 0;
        child->flags_0 |= 2;
        other = wp->child_28;
        other->flags_0 &= ~2;
        other = wp->child_2c;
        other->flags_0 &= ~2;
    }
}

void Event_scene_step_14(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(1);
        wp->child_24->flags_0 &= ~2;
        child = wp->child_28;
        child->flags_0 |= 2;
        child            = wp->child_2c;
        child->routine_9 = 6;
        child->routine_a = 0;
        child->flags_0 |= 2;
    }
}

void Event_scene_step_15(CODE68_WORK *wp)
{
    CODE68_CHILD *child;
    CODE68_CHILD *other;

    if (wp->frame_10 == 0)
    {
        event_room_set(0);
        child            = wp->child_24;
        child->routine_9 = 1;
        child->routine_a = 0;
        child->flags_0 |= 2;
        other = wp->child_28;
        other->flags_0 &= ~2;
        other = wp->child_2c;
        other->flags_0 &= ~2;
    }
}

void Event_scene_step_16(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(1);
        wp->child_24->flags_0 &= ~3;
        child            = wp->child_28;
        child->routine_9 = 8;
        child->routine_a = 0;
        child->flags_0 |= 2;
        child = wp->child_2c;
        child->flags_0 |= 2;
    }
}

void Event_scene_step_17(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(0);
        wp->child_24->flags_0 |= 3;
        child = wp->child_28;
        child->flags_0 &= ~2;
        child = wp->child_2c;
        child->flags_0 &= ~2;
    }
}

void Event_scene_step_18(CODE68_WORK *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_a = 2;
    }
}

void Event_scene_step_19(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        event_room_set(1);
        wp->child_24->flags_0 &= ~2;
        child            = wp->child_28;
        child->routine_9 = 9;
        child->x_1c      = 0xFF1F0000;
        child->y_20      = 0xFFFB0000;
        child->z_24      = 0xFE700000;
        child->routine_a = 0;
        child->angle_56  = 0x400;
        child->flags_0 |= 2;
        child = wp->child_2c;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x32)
    {
        child            = wp->child_28;
        child->routine_9 = 0xA;
        child->routine_a = 0;
        child->flags_0 |= 2;
    }
}

void Event_scene_step_20(CODE68_WORK *wp)
{
    CODE68_CHILD *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2c;
        child->routine_9 = 7;
        child->routine_a = 0;
    }
}

// Starts the scene: camera, the event table Event_scene_script and the four objects.
void event_scene_init(CODE68_WORK *wp)
{
    CODE68_ENTRY *entry;

    Sce_camera_start(0, 0, 0);
    entry                  = Event_scene_slots;
    Sce_camera_work.cmd_C0 = Event_scene_camera;
    wp->script_a4          = Event_scene_script;
    Sce_slot_open(entry);
    Sce_slot_open(entry + 1);
    Sce_slot_open(entry + 2);
    Sce_slot_open(entry + 3);
    wp->fade_on_64 = 0;
}

void event_step_call(CODE68_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_a4[1](wp);
    }
}

void event_scene_nop(void)
{
}

void Event_scene_main(CODE68_WORK *wp)
{
    PL_WORK *pl;

    switch (wp->routine_4)
    {
        case 0:
            pl = &Player_work;
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0 &= 0xFC;
                wp->routine_4++;
                Cd_xa_play_id(0x2001000B);
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_c = 0x1E;
                wp->routine_4++;
            }
            break;
        case 2:
            if (--wp->timer_c == 0)
            {
                wp->routine_4++;
                Fade_start(2);
            }
            break;
        case 3:
            event_scene_init(wp);
            wp->routine_4++;
            // fall through
        case 4:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_a4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4++;
            }
            // fall through
        case 5:
            event_step_call(wp);
            if (wp->fade_on_64 != 0)
            {
                screen_tile_draw((uint8)wp->fade_r_68, (uint8)wp->fade_g_6c, (uint8)wp->fade_b_70,
                                 wp->fade_abr_74);
            }
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->frame_total_14 == 0x4680)
            {
                event_scene_nop();
            }
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x1B;
                Room_entry_room     = 6;
                Room_entry_dest_x   = -0x40;
                Room_entry_dest_y   = -1;
                Room_entry_dest_z   = 0xC0;
                Room_entry_rot      = 0x800;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                wp->flags_0         = 0;
                Cd_subcmd(0, 1, 0);
                Player_work.routine_0 |= 1;
                Player_control_on(&Player_work);
                Sce_flag_select(0x2EB);
                Sce_flag_on(0x55);
                Sce_no_advance();
            }
            break;
    }
}
