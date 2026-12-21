#include "common.h"
#include "st00.h"

// Installs the stage's slot routine tables.
void st00_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st00_em_kind_tbl;
    STAGE_TABLE_5A4 = st00_w5a4_kind_tbl;
    STAGE_TABLE_10C = st00_shl_kind_tbl;
    STAGE_TABLE_48  = st00_w48_kind_tbl;
    STAGE_TABLE_24  = st00_eve_kind_tbl;
    STAGE_TABLE_50  = st00_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st00_room_init(void)
{
    STAGE_PL_VIEW *pl;
    void *spawns;
    sint32 room;

    Map_layer_set(st00_room_layer_tbl[Game_work.value_51]);
    room                      = Game_work.value_51;
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[room].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[room].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[room].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[room].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    STAGE_MAP_WORK_PTR->cells = STAGE_MAP_TBL[room].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    pl                        = &STAGE_PL;
    switch (room)
    {
        case 0:
            Player_work_used          = 0x80000000;
            *(uint32 *)&pl->routine_0 = 0;
            pl->flags_0 &= ~3;
            Sce_flag_on(0x604);
            break;
        case 1:
            pl->value_44E = 1;
            pl->flags_0 |= 3;
            break;
        case 2:
        case 3:
            pl->value_44E = 1;
            break;
        case 4:
            *(uint32 *)&pl->routine_0 = 0;
            pl->flags_0 &= ~3;
            Sce_flag_on(0x605);
            break;
    }
    spawns                    = st00_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st00_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st00_room_shade_tbl[st00_room_shade_idx[Game_work.value_51]],
                 st00_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(st00_room_automap_tbl[Game_work.value_51]);
}

// Starts the event of the first set flag in st00_flag_event_tbl. Not referenced.
void st00_flag_event_start(void)
{
    ST00_FLAG_EVENT *p;

    for (p = st00_flag_event_tbl; p->flag_0 != 0xFFFF; p++)
    {
        if (Sce_flag_test(p->flag_0))
        {
            Sce_event_start(p->id_2);
            return;
        }
    }
}

// Draws a translucent full-screen rectangle (abr: the blend mode).
void st00_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr)
{
    ST00_TILE *tile;
    DR_MODE *mode;

    tile = (ST00_TILE *)*STAGE_PACKET_PTR;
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
    mode = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st00_event_01_script_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st00_event_01_tint_on                 = 1;
        st00_event_01_tint_b                  = 0x40;
        st00_event_01_tint_g                  = 0x40;
        st00_event_01_tint_r                  = 0x40;
        wp->child_24->scale.v.pad             = 0x4210;
        st00_event_01_tint_abr                = 2;
        wp->child_30->position_fixed_prev.pad = 0x808080;
    }
    if (wp->frame_10 == 0x1A9)
    {
        wp->child_24->routine_1 = 6;
        wp->child_24->routine_2 = 0;
    }
    if (wp->frame_10 == 0x1D1)
    {
        wp->child_30->routine_1 = 2;
        wp->child_30->routine_2 = 0;
    }
}

void st00_event_01_script_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st00_event_01_tint_on                        = 0;
        wp->child_24->position_fixed.v.x             = 0;
        wp->child_24->rotation.y                     = 0x800;
        wp->child_24->routine_1                      = 1;
        wp->child_24->routine_2                      = 0;
        wp->child_30->routine_1                      = 0;
        wp->child_30->routine_2                      = 0;
        ((STAGE_MATRIX_OBJ *)wp->child_30)->pos_38.x = 0;
        ((STAGE_MATRIX_OBJ *)wp->child_30)->color_40 = 0x808080;
    }
}

void st00_event_01_script_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        wp->child_24->routine_1 = 2;
        wp->child_24->routine_2 = 0;
    }
}

void st00_script_nop(void)
{
}

void st00_event_01_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
        child            = wp->child_24;
        child->routine_2 = 0;
    }
}

void st00_event_01_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->routine_1          = 2;
        child->position_fixed.v.y = -0x01100000;
        child->routine_2          = 0;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.z = 0x0D590000;
    }
    if (wp->frame_10 == 0x14)
    {
        child->routine_2 = 0;
        child->routine_1 = 0;
    }
}

void st00_event_01_script_step_6(STAGE_ROOM *wp)
{
    STAGE_FX *ep;

    if (wp->frame_10 == 0x1E)
    {
        wp->child_24->routine_1 = 3;
        wp->child_24->routine_2 = 0;
    }
    if (wp->frame_10 == 0x60)
    {
        ep            = (STAGE_FX *)Open_EFFECT_WORK();
        ep->flags_0   = 1;
        ep->kind_2    = 2;
        ep->value_C   = 2;
        ep->x_1C      = 0x10;
        ep->variant_3 = 1;
        ep->y_1E      = -0x194;
        ep->timer_D   = 0;
        ep->frame_E   = 0;
        ep->z_20      = 0xDF0;
    }
}

void st00_event_01_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x78)
    {
        Eve_work_tbl[3] = 1;
    }
    if (wp->frame_10 == 0xD2)
    {
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x136)
    {
        child->routine_1 = 7;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x172)
    {
        other            = wp->child_2C;
        other->routine_1 = 1;
    }
}

void st00_event_01_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0x32)
    {
        child->routine_1 = 8;
        child->routine_2 = 0;
        child->position_fixed.v.y += 0x500000;
    }
}

void st00_event_01_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_2C;
    if (wp->frame_10 == 0x3C)
    {
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st00_event_01_script_step_10(STAGE_ROOM *wp)
{
    ST00_EVENT *ev;

    if (wp->frame_10 == 0)
    {
        ev            = Open_EVE_WORK();
        ev->flags_0   = 1;
        ev->kind_2    = 3;
        ev->value_4   = 0;
        ev->variant_3 = 2;
        ev->value_5   = 0;
        ev            = Open_EVE_WORK();
        ev->flags_0   = 1;
        ev->kind_2    = 3;
        ev->value_4   = 0;
        ev->variant_3 = 3;
        ev->value_5   = 0;
        ev            = Open_EVE_WORK();
        ev->flags_0   = 1;
        ev->kind_2    = 4;
        ev->value_4   = 0;
        ev->variant_3 = 0;
        ev->value_5   = 0;
    }
    if (wp->frame_10 == 0x1A)
    {
        wp->child_44->routine_1 = 1;
        wp->child_44->routine_2 = 0;
    }
    if (wp->frame_10 == 0x21)
    {
        wp->child_48->routine_1 = 1;
        wp->child_48->routine_2 = 0;
    }
    if (wp->frame_10 == 0x28)
    {
        wp->child_40->routine_1 = 1;
        wp->child_40->routine_2 = 0;
    }
    if (wp->frame_10 == 0x31)
    {
        wp->child_24->routine_1 = 9;
        wp->child_24->routine_2 = 0;
        st00_event_01_shake     = 1;
    }
}

void st00_event_01_script_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child = wp->child_2C;
        child->flags_0 &= 0xFD;
        child            = wp->child_24;
        child->routine_1 = 0xA;
        other            = wp->child_24;
        other->routine_2 = 0;
    }
}

void st00_event_01_script_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v0;

    if (wp->frame_10 == 0)
    {
        temp_v0                     = wp->child_24;
        temp_v0->routine_1          = 0xB;
        temp_v0->routine_2          = 0;
        temp_v0->position_fixed.v.x = 0;
        temp_v0->position_fixed.v.y = 0;
        temp_v0->rotation.y         = 0;
    }
    if (wp->frame_10 == 1)
    {
        wp->child_34->routine_1 = 1;
        wp->child_34->routine_2 = 0;
    }
    if (wp->frame_10 == 0xD)
    {
        wp->child_38->routine_1 = 1;
        wp->child_38->routine_2 = 0;
    }
    if (wp->frame_10 == 0x19)
    {
        wp->child_3C->routine_1 = 1;
        wp->child_3C->routine_2 = 0;
    }
    if (wp->frame_10 == 0x44)
    {
        wp->child_30->routine_1 = 3;
        wp->child_30->routine_2 = 0;
    }
}

// Script step: on its first frame, sends child_30 to routine 3. Not referenced.
void st00_script_step_0d04(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_30->routine_1 = 3;
        wp->child_30->routine_2 = 0;
    }
}

void st00_event_01_script_step_13(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_a0;

    if (wp->frame_10 == 0)
    {
        temp_a0            = wp->child_24;
        temp_a0->routine_1 = 0xC;
        temp_a0->routine_2 = 0;
        temp_a0->position_fixed.v.z += 0xC80000;
    }
}

void st00_event_01_script_step_14(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;
    STAGE_FX *ep;

    if (wp->frame_10 == 6)
    {
        st00_event_01_shake = 0;
    }
    if (wp->frame_10 < 0x1F)
    {
        obj = wp->child_24;
        ep  = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->kind_2    = 0x83;
            ep->variant_3 = 0;
            ep->x_1C      = obj->position.x + (rand() & 0x3F) - 0x1F;
            ep->y_1E      = obj->position.y + (rand() & 0x1F) - 0xF;
            ep->z_20      = obj->position.z + (rand() & 0x3F) - 0x1F;
        }
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->kind_2    = 0x83;
            ep->variant_3 = 0;
            ep->x_1C      = obj->position.x + (rand() & 0x3F) - 0x1F;
            ep->y_1E      = obj->position.y + (rand() & 0x1F) - 0xF;
            ep->z_20      = obj->position.z + (rand() & 0x3F) - 0x1F;
        }
    }
}

void st00_event_01_script_step_15(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
        child            = wp->child_24;
        child->routine_2 = 0;
    }
}

void st00_event_01_script_step_16(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 0xB;
        wp->child_24->routine_2 = 0;
    }
}

void st00_event_01_step_5(ST00_ROOM_FX *wp)
{
    STAGE_OBJ *obj;
    sint32 i;
    STAGE_FX *ep;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st00_event_01_camera;
    for (i = 0; i < 16; i++)
    {
        obj = Sce_slot_open(&st00_event_01_slots[i]);
        if (i != 0)
        {
            Model_work_init(obj, &st00_event_01_variant_tbl[i]);
            obj->position_fixed_prev.pad = 0x808080;
        }
    }
    wp->child_28->position_fixed_prev.pad = 0x808080;
    wp->child_60->position_fixed_prev.pad = 0x02808080;
    wp->child_30->position_fixed_prev.pad = 0;
    ep                                    = (STAGE_FX *)Open_EFFECT_WORK();
    ep->flags_0                           = 1;
    ep->kind_2                            = 2;
    ep->value_C                           = 2;
    ep->y_1E                              = -0x194;
    ep->variant_3                         = 0;
    ep->timer_D                           = 0;
    ep->frame_E                           = 0;
    ep->x_1C                              = 0;
    ep->z_20                              = 0xE00;
    wp->fx_64                             = ep;
    st00_event_01_tint_on                 = 0;
    wp->tbl_A4                            = st00_event_01_script;
}

void st00_event_step_call_102c(STAGE_ROOM_WORK *wp)
{
    if (st00_event_01_shake == 1)
    {
        if (STAGE_FRAME & 2)
        {
            Sce_camera_work.pos_14 += 0x20000;
        }
        else
        {
            Sce_camera_work.pos_14 -= 0x20000;
        }
    }
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st00_event_01_run(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 1:
            if (Player_control_off(&Player_work) != 0)
            {
                Player_work.flags_0 &= ~3;
                wp->routine_4++;
            }
            break;
        case 2:
            Sound_seq_stop_all();
            Cd_xa_play_id(0x20000003);
            wp->routine_4++;
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x37;
                wp->routine_4++;
            }
            break;
        case 4:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
                Fade_start(2);
            }
            break;
        case 5:
            st00_event_01_step_5((ST00_ROOM_FX *)wp);
            wp->routine_4++;
            break;
        case 6:
            st00_event_step_call_102c(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (Fade_busy == 0 &&
                ((wp->reserved09[0] == 0x13 && wp->frame_10 == 0x2C) || Sce_skip_check() != 0))
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            if (st00_event_01_tint_on != 0)
            {
                st00_screen_tile_draw(st00_event_01_tint_r, st00_event_01_tint_g,
                                      st00_event_01_tint_b, st00_event_01_tint_abr);
            }
            break;
        case 7:
            st00_event_step_call_102c(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0;
                Room_entry_room     = 1;
                Room_entry_dest_x   = 0xB06;
                Room_entry_dest_y   = -1;
                Room_entry_dest_z   = -0x12E1;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                Sce_flag_off(0x604);
                Player_work.flags_0 |= 1;
                Player_control_on(&Player_work);
                wp->flags_0 = 0;
                Cd_subcmd(0, 1, 0);
            }
            if (st00_event_01_tint_on != 0)
            {
                st00_screen_tile_draw(st00_event_01_tint_r, st00_event_01_tint_g,
                                      st00_event_01_tint_b, st00_event_01_tint_abr);
            }
            break;
    }
}

void st00_event_02_script_step_0(STAGE_ROOM *wp)
{
    STCOM_SVECTOR unused;
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->scale.v.pad = 0x2108;
    }
    if (wp->frame_10 == 0x14A)
    {
        wp->child_2C->u_C.b.byte_C = wp->child_30->u_C.b.byte_C = 1;
    }
    if (wp->frame_10 == 0x1AE)
    {
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x1B8)
    {
        child->routine_3 = 1;
    }
    if (wp->frame_10 == 0x1EF)
    {
        wp->child_2C->u_C.b.byte_C = wp->child_30->u_C.b.byte_C = 2;
    }
    if (wp->frame_10 == 0x219)
    {
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st00_event_02_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 |= 2;
        wp->child_24->routine_1 = 3;
        wp->child_24->routine_2 = 0;
    }
    if (wp->frame_10 == 0x82)
    {
        wp->child_2C->u_C.b.byte_C = wp->child_30->u_C.b.byte_C = 1;
    }
}

void st00_event_02_script_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 4;
        wp->child_24->routine_2 = 0;
    }
}

void st00_event_02_script_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 5;
        wp->child_24->routine_2 = 0;
    }
}

void st00_event_02_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position_fixed.v.x = 0x01F40000;
        child->position_fixed.v.y = -0x1C010000;
        child->position_fixed.v.z = 0x01800000;
        child->scale.v.pad        = 0x4210;
    }
}

void st00_event_02_script_step_5(STAGE_ROOM *wp)
{
    STAGE_FX *fx;

    if (wp->frame_10 == 0)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0 = 1;
            fx->kind_2  = 5;
            fx->value_C = 5;
            fx->frame_E = 2;
            fx->x_1C    = 0x1F4;
            fx->y_1E    = -0x1D50;
            fx->timer_D = 0;
            fx->z_20    = 0xEC;
        }
    }
}

void st00_event_02_script_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 6;
        wp->child_24->routine_2 = 0;
    }
}

void st00_event_02_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child             = wp->child_24;
        child->rotation.y = 0x800;
        child->routine_1  = 7;
        child->routine_2  = 0;
    }
    if (wp->frame_10 == 0x2D)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st00_script_nop_1618(void)
{
}

void st00_event_02_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->routine_1          = 8;
        child->routine_2          = 0;
        child->position_fixed.v.z = -0x03E00000;
        child                     = wp->child_28;
        child->routine_1          = 0;
        child->routine_2          = 0;
    }
}

void st00_script_nop_1660(void)
{
}

void st00_script_nop_1668(void)
{
}

void st00_script_nop_1670(void)
{
}

void st00_nop(void)
{
}

void st00_event_02_script_step_13(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        wp->child_24->routine_1 = 9;
        wp->child_24->routine_2 = 0;
    }
}

void st00_event_02_script_step_14(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_28;
    if (wp->frame_10 == 0)
    {
        child->routine_1          = 3;
        child->routine_2          = 0;
        child->position_fixed.v.z = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        child->routine_1 = 0;
        child->routine_2 = 0;
    }
}

void st00_event_02_script_step_15(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;

    if (wp->frame_10 == 0)
    {
        pos.x = 0x260;
        pos.y = -0x1D70;
        pos.z = -0xF0;
        st00_w48_09_open(&pos, 0x250, 0x50);
        pos.x = 0x1D0;
        pos.y = -0x1D70;
        pos.z = -0xB0;
        st00_w48_09_open(&pos, 0x250, 0x8E0);
    }
}

void st00_event_02_script_step_16(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->position_fixed.v.z = -0x03C80000;
        child->routine_1          = 0xA;
        child->routine_2          = 0;
    }
}

void st00_script_nop_178c(void)
{
}

void st00_event_02_script_step_18(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0x3C)
    {
        child            = wp->child_24;
        child->routine_1 = 0xB;
        other            = wp->child_24;
        other->routine_2 = 0;
        child            = wp->child_34;
        child->flags_0 |= 2;
        child            = wp->child_34;
        child->routine_1 = 1;
    }
}

void st00_event_02_script_step_19(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position_fixed.v.z = -0x01C00000;
    }
}

void st00_event_02_script_step_20(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_28->routine_1 = 2;
        wp->child_28->routine_2 = 0;
    }
}

void st00_script_nop_183c(void)
{
}

void st00_event_02_script_step_22(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0;
        child            = wp->child_28;
        child->routine_2 = 0;
        other            = wp->child_34;
        other->routine_2 = 2;
    }
}

void st00_script_nop_1880(void)
{
}

void st00_event_02_step_5(STAGE_ROOM *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st00_event_02_camera;
    for (i = 0; i < 14; i++)
    {
        Sce_slot_open(&st00_event_02_slots[i]);
    }
    wp->tbl_A4 = st00_event_02_script;
}

void st00_event_step_call_190c(STAGE_ROOM *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st00_event_02_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
            }
            break;
        case 1:
            if (Player_control_off(&Player_work) != 0)
            {
                Player_work.flags_0 &= ~3;
                wp->routine_4++;
            }
            break;
        case 2:
            Sound_seq_stop_all();
            Cd_xa_play_id(0x20000002);
            wp->routine_4++;
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x1E;
                wp->routine_4++;
            }
            break;
        case 4:
            if (--wp->timer_C == 0)
            {
                Fade_start(2);
                wp->routine_4++;
            }
            break;
        case 5:
            st00_event_02_step_5(wp);
            wp->routine_4++;
            break;
        case 6:
            if (Fade_busy == 0 && (Sce_skip_check() != 0 || wp->routine_8 == 0xFF))
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            // fall through
        case 7:
            st00_event_step_call_190c(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 7 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 2;
                Room_entry_room     = 0;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                Sce_flag_off(0x605);
                wp->flags_0 = 0;
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
            }
            break;
    }
}

void st00_event_03_script_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0xF)
    {
        wp->child_28->routine_1 = 1;
        wp->child_28->routine_2 = 0;
    }
}

void st00_event_03_script_step_1(STAGE_ROOM *wp)
{
    STCOM_SVECTOR pos;
    sint16 x;
    sint16 y;
    sint16 z;

    x = wp->child_28->position.x;
    y = wp->child_28->position.y;
    z = wp->child_28->position.z;
    if (wp->frame_10 == 0)
    {
        wp->child_28->routine_1 = 3;
        wp->child_28->routine_2 = 0;
    }
    if (wp->frame_10 == 0xE6)
    {
        pos.x                 = x - 0x40;
        pos.y                 = y - 0x174;
        pos.z                 = z + 0x58;
        st00_event_03_smoke_0 = st00_smoke_column_open(&pos, 1, 1, 0, -2, 0);
        pos.x                 = -0x15E;
        pos.y                 = -0x226;
        pos.z                 = -0x384;
        st00_event_03_smoke_4 = st00_smoke_column_open(&pos, 1, 1, 0, -2, 0);
    }
    if (wp->frame_10 == 0xF0)
    {
        pos.x                 = x + 0x7E;
        pos.y                 = y - 0x180;
        pos.z                 = z + 0x28;
        st00_event_03_smoke_1 = st00_smoke_column_open(&pos, 1, 1, 0, -2, 0);
    }
    if (wp->frame_10 == 0xF5)
    {
        pos.x                 = x + 0x38;
        pos.y                 = y - 0xE8;
        pos.z                 = z + 0x78;
        st00_event_03_smoke_2 = st00_smoke_column_open(&pos, 1, 1, 0, -2, 0);
    }
    if (wp->frame_10 == 0x104)
    {
        pos.x                 = x - 0x28;
        pos.y                 = y - 0x128;
        pos.z                 = z + 0xC4;
        st00_event_03_smoke_3 = st00_smoke_column_open(&pos, 1, 1, 0, -2, 0);
    }
}

void st00_script_nop_1d80(void)
{
}

void st00_event_03_script_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x23)
    {
        ((ST00_OBJ *)wp->child_28)->part_100[10].value_0 = 0xC;
    }
}

void st00_event_03_script_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 1;
        wp->child_24->routine_2 = 0;
    }
}

void st00_script_nop_1ddc(void)
{
}

void st00_event_03_script_step_7(STAGE_ROOM *wp)
{
    STAGE_FX *ep;

    if (wp->frame_10 == 0)
    {
        wp->child_28->routine_1 = 0;
        wp->child_28->routine_2 = 0;
        wp->child_24->routine_1 = 0;
        wp->child_24->routine_2 = 0;
        Close_EFFECT_WORK(st00_event_03_smoke_0);
        Close_EFFECT_WORK(st00_event_03_smoke_1);
        Close_EFFECT_WORK(st00_event_03_smoke_2);
        Close_EFFECT_WORK(st00_event_03_smoke_3);
        Close_EFFECT_WORK(st00_event_03_smoke_4);
    }
    if (wp->frame_10 == 0x3C)
    {
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0 = 1;
            ep->kind_2  = 5;
            ep->value_C = 5;
            ep->frame_E = 2;
            ep->x_1C    = -0x100;
            ep->y_1E    = -0x2D8;
            ep->timer_D = 0;
            ep->z_20    = -0x370;
        }
    }
}

void st00_event_03_script_step_8(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_28->routine_1                          = 2;
        wp->child_28->routine_2                          = 0;
        ((ST00_OBJ *)wp->child_28)->part_100[10].value_0 = 0xD;
        Obj_work_flag_change(0x40, 0x80);
    }
}

void st00_event_03_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 0;
        child            = wp->child_24;
        child->routine_2 = 0;
    }
}

void st00_script_nop_1f74(void)
{
}

void st00_event_03_step_4(STAGE_ROOM *wp)
{
    STCOM_SVECTOR unused;

    Player_work.flags_0 &= ~3;
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st00_event_03_camera;
    D_800C3588             = 2;
    Sce_slot_open(&st00_event_03_slots[0]);
    Sce_slot_open(&st00_event_03_slots[1]);
    wp->tbl_A4        = st00_event_03_script;
    wp->reserved09[2] = 0;
    wp->reserved09[1] = 0;
    wp->timer_C       = 0;
}

void st00_event_step_call_2018(STAGE_ROOM *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st00_event_03_run(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    switch (wp->routine_4)
    {
        case 0:
            Gauge_clear();
            if (Player_control_off(&Player_work) != 0)
            {
                wp->routine_4++;
            }
            break;
        case 1:
            Sound_seq_stop_all();
            Cd_xa_play_id(0x20000001);
            wp->routine_4++;
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 0x1E;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 4:
            st00_event_03_step_4(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (Fade_busy == 0 && (wp->routine_8 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(0xA);
                wp->routine_4++;
            }
            // fall through
        case 6:
            st00_event_step_call_2018(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 6 && Fade_busy == 0)
            {
                Pl_life_full();
                Room_entry_mode     = 2;
                Room_entry_room     = 4;
                Room_entry_stage    = 0;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 0xFF;
                Sce_flag_off(0x606);
                wp->flags_0 = 0;
                Cd_subcmd(0, 1, 0);
                pl = &Player_work;
                pl->flags_0 |= 1;
                Player_control_on(pl);
            }
            break;
    }
}
