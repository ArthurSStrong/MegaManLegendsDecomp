#include "common.h"
#include "st02.h"

// Installs the stage's slot routine tables.
void st02_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st02_em_kind_tbl;
    STAGE_TABLE_5A4 = st02_w5a4_kind_tbl;
    STAGE_TABLE_10C = st02_shl_kind_tbl;
    STAGE_TABLE_48  = st02_w48_kind_tbl;
    STAGE_TABLE_24  = st02_eve_kind_tbl;
    STAGE_TABLE_50  = st02_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st02_room_init(void)
{
    STAGE_MAP_WORK *mw;
    void *spawns;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st02_room_layer_tbl[Game_work.area_no]);
    spawns    = st02_room_spawn_tbl[Game_work.area_no];
    mw->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    mw->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    mw->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    mw->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[Game_work.area_no].cells;
    mw->info  = STAGE_CELL_INFO;
    mw->exits = st02_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st02_room_shade_tbl[st02_room_shade_idx[Game_work.area_no]],
                 st02_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
}

// The first call of st02_flag_event_start: sets flag 0x600 and marks the room work.
void st02_flag_event_init(void)
{
    Sce_flag_on(0x600);
    Room_work_1[0]++;
}

// Starts the event of the first set flag in st02_flag_event_tbl. Not referenced.
void st02_flag_event_start(void)
{
    ST02_FLAG_EVENT *p;

    if (Room_work_1[0] == 0)
    {
        st02_flag_event_init();
    }
    for (p = st02_flag_event_tbl; p->flag != 0xFFFF; p++)
    {
        if (Sce_flag_test(p->flag) != 0)
        {
            Sce_event_start(p->id);
            return;
        }
    }
}

// Sets the room-entry request (Room_entry): this stage's room `mode`, at the origin.
void st02_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 2;
    Room_entry_room     = mode;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

// Draws a translucent full-screen rectangle (abr: the blend mode).
void st02_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr)
{
    ST02_TILE *tile;
    DR_MODE *mode;

    tile = (ST02_TILE *)*STAGE_PACKET_PTR;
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

void st02_event_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[2].flags_0 = 3;
        st02_event_tint_b        = 0x60;
        st02_event_tint_g        = 0x60;
        st02_event_tint_r        = 0x60;
        Map_layer_tbl[1].flags_0 = 0;
        Map_layer_tbl[0].flags_0 = 0;
        st02_event_tint_on       = 1;
        st02_event_tint_abr      = 1;
    }
    if (wp->frame_10 == 0xBF)
    {
        child                     = wp->child_30;
        child->position_fixed.v.z = 0x6500000;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.y = 0;
        child->routine_1          = 2;
        child->routine_2          = 0;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x15D)
    {
        st02_event_fx->u_C.b.byte_D = 0;
        st02_event_tint_on          = 0;
        child                       = wp->child_30;
        child->scale.v.pad          = 0x1884;
    }
}

void st02_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    uint8 level;

    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[0].flags_0    = 3;
        Map_layer_tbl[1].flags_0    = 3;
        Map_layer_tbl[2].flags_0    = 0;
        Map_layer_tbl[0].fpos_4.y   = 0xF00000;
        Map_layer_tbl[1].fpos_4.y   = 0xF00000;
        D_8010A5D8                  = 0x500000;
        st02_event_fx_fixed_x       = 0xFF060000;
        child                       = wp->child_30;
        child->routine_1            = 6;
        child->position_fixed.v.x   = 0;
        child->position_fixed.v.y   = 0;
        child->position_fixed.v.z   = 0;
        child->routine_2            = 0;
        child->scale.v.pad          = 0x4210;
        st02_event_fx->u_C.b.byte_D = 1;
        st02_event_tint_on          = 1;
    }
    if (wp->frame_10 < 0xB4)
    {
        // Model 0 through its symbol (its address kept in a register), model 1 through the
        // fixed address (ordered before the store through st02_event_fx).
        Map_layer_tbl[0].fpos_4.y -= 0x15555;
        ST02_MODEL_TBL[1].y_8     -= 0x15555;
        st02_event_fx_fixed_x += 0x15555;
        st02_event_fx->position_fixed.f.x.words.integer = st02_event_fx_fixed_x >> 16;
        st02_event_tint_on                              = 1;
        st02_event_tint_abr                             = 1;
        level                                           = wp->frame_10 * 0x60 / 180;
        st02_event_tint_r = st02_event_tint_g = st02_event_tint_b = level;
    }
}

void st02_nop(void)
{
}

void st02_event_script_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st02_event_tint_on          = 0;
        st02_event_fx->u_C.b.byte_D = 0;
        ST02_MODEL_TBL[7].spd_y_22  = 0x80;
        ST02_MODEL_TBL[1].flags_0   = 0;
        ST02_MODEL_TBL[0].flags_0   = 0;
        ST02_MODEL_TBL[7].flags_0   = 3;
        ST02_MODEL_TBL[10].spd_y_22 = 0x100;
        ST02_MODEL_TBL[10].flags_0  = 3;
        ST02_MODEL_TBL[10].value_30 = 1;
        st02_puff_follow_open(wp->child_30, 1000, 0, -500);
    }
}

void st02_event_script_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;
    STAGE_OBJ *temp_v1_2;
    STAGE_OBJ *temp_v1_3;
    STAGE_OBJ *temp_v1_4;
    STAGE_OBJ *temp_v1_5;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        Obj_work_flag_change(0x40, 0x80);
        temp_v1                   = wp->child_24;
        temp_v1->flags_0          = (uint8)temp_v1->flags_0 | 2;
        temp_v1_2                 = wp->child_28;
        temp_v1_2->flags_0        = (uint8)temp_v1_2->flags_0 | 2;
        temp_v1_3                 = wp->child_2C;
        temp_v1_3->flags_0        = (uint8)temp_v1_3->flags_0 | 2;
        temp_v1_4                 = wp->child_30;
        temp_v1_4->flags_0        = (uint8)temp_v1_4->flags_0 & 0xFD;
        temp_v1_5                 = wp->child_34;
        temp_v1_5->flags_0        = (uint8)temp_v1_5->flags_0 | 2;
        Map_layer_tbl[0].flags_0  = 3;
        Map_layer_tbl[1].fpos_4.y = 0;
        Map_layer_tbl[0].fpos_4.y = 0;
        Map_layer_tbl[0].spd_x_20 = -0x50;
        Map_layer_tbl[1].flags_0  = 3;
        Map_layer_tbl[7].flags_0  = 0;
        Map_layer_tbl[10].flags_0 = 0;
    }
}

void st02_script_nop(void)
{
}

void st02_event_script_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    if (wp->frame_10 == 0)
    {
        temp_v1                     = wp->child_24;
        temp_v1->position_fixed.v.z = -0x09000000;
        temp_v1->position_fixed.v.y = -0x01730000;
        temp_v1->position_fixed.v.z = -0x580000;
        temp_v1->routine_1          = 0;
        temp_v1->routine_2          = 0;
    }
}

void st02_script_nop_86c(void)
{
}

void st02_event_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *var_a1;

    var_a1 = wp->child_24;
    if (wp->frame_10 == 0)
    {
        var_a1->position_fixed.v.x = -0x093F0000;
        var_a1->position_fixed.v.y = -0x610000;
        var_a1->position_fixed.v.z = -0x01600000;
        var_a1->routine_1          = 1;
        var_a1->routine_2          = 0;
        var_a1->rotation.y         = 0;
        var_a1                     = wp->child_28;
        var_a1->routine_1          = 3;
        var_a1->routine_2          = 0;
    }
    if (wp->frame_10 == 0x6C)
    {
        var_a1->routine_1 = 2;
        var_a1->routine_2 = 0;
    }
}

void st02_event_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0x32)
    {
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
    child = wp->child_28;
    if (wp->frame_10 == 0)
    {
        child->routine_1 = 0;
        child->routine_2 = 0;
    }
}

void st02_event_script_step_9(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_a1;

    temp_a1 = wp->child_28;
    if (wp->frame_10 == 0x1E)
    {
        temp_a1->routine_1 = 3;
        temp_a1->routine_2 = 0;
    }
    if (wp->frame_10 == 0xB4)
    {
        temp_a1->routine_1 = 4;
        temp_a1->routine_2 = 0;
    }
}

// Script step: on its first frame, sends child_24 to routine 4. Not referenced.
void st02_event_script_step_unused_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    temp_v1 = wp->child_24;
    if (wp->frame_10 == 0)
    {
        temp_v1->routine_1 = 4;
        temp_v1->routine_2 = 0;
    }
}

void st02_event_script_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_24;
        child->routine_1          = 5;
        child->routine_2          = 0;
        child->u_C.b.byte_D       = 1;
        child                     = wp->child_28;
        child->routine_1          = 3;
        child->routine_2          = 0;
        Map_layer_tbl[0].spd_x_20 = 0;
    }
    if (wp->frame_10 == 0x4F)
    {
        child               = wp->child_24;
        child->u_C.b.byte_D = 0;
    }
}

void st02_event_script_step_11(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[0].spd_x_20 = -0x50;
    }
}

void st02_event_script_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v0;

    if (wp->frame_10 == 0)
    {
        temp_v0                   = wp->child_28;
        temp_v0->routine_1        = 5;
        temp_v0->routine_2        = 0;
        Map_layer_tbl[0].spd_x_20 = 0x50;
    }
}

void st02_event_script_step_13(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st02_entry_set(0);
        ST02_MODEL_TBL[7].flags_0   = 3;
        ST02_MODEL_TBL[10].flags_0  = 3;
        ST02_MODEL_TBL[1].flags_0   = 0;
        ST02_MODEL_TBL[0].flags_0   = 0;
        ST02_MODEL_TBL[10].x_4      = 0;
        ST02_MODEL_TBL[10].y_8      = 0;
        ST02_MODEL_TBL[10].spd_x_20 = 0;
        ST02_MODEL_TBL[10].spd_y_22 = 0x100;
        wp->child_24->flags_0 &= ~2;
        wp->child_28->flags_0 &= ~2;
        wp->child_2C->flags_0 &= ~2;
        wp->child_30->flags_0 |= 2;
        wp->child_34->flags_0 &= ~2;
        Obj_work_flag_change(0x40, 0x80);
        st02_puff_follow_open(wp->child_30, 1000, 0, -500);
    }
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_14(STAGE_ROOM *wp)
{
    STAGE_XYZ pos;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        ST02_MODEL_TBL[10].flags_0 = 0;
        child                      = wp->child_2C;
        child->flags_0 |= 2;
        child = wp->child_30;
        // Signed here: the and takes -3, not 0xFD (shared with the rise below).
        *(sint8 *)&child->flags_0 &= ~2;
        st02_event_tint_on = 1;
        st02_event_tint_r = st02_event_tint_g = st02_event_tint_b = 0x20;
        st02_event_tint_abr                                       = 2;
        Obj_work_flag_change(0x40, 0x80);
        pos.x = -0x7DA;
        pos.y = -0x17;
        pos.z = 0x82A;
        st02_smoke_column_open(&pos, 0x18, 0, 0x1E, -3, 1);
        pos.x = -0x7BC;
        pos.y = -0x64;
        pos.z = 0x88E;
        st02_smoke_column_open(&pos, 0x18, 0, 0x1E, -3, 1);
    }
}

void st02_event_script_step_15(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(0);
        child              = wp->child_2C;
        st02_event_tint_on = 0;
        child->flags_0 &= 0xFD;
        child = wp->child_30;
        child->flags_0 |= 2;
        Obj_work_flag_change(0x40, 0x80);
        ST02_MODEL_TBL[10].flags_0  = 3;
        ST02_MODEL_TBL[10].x_4      = 0;
        ST02_MODEL_TBL[10].y_8      = 0;
        ST02_MODEL_TBL[10].spd_x_20 = 0;
        ST02_MODEL_TBL[10].spd_y_22 = 0x100;
        st02_puff_follow_open(wp->child_30, 1000, 0, -500);
    }
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_16(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        STAGE_MODEL_TBL[1].flags_0  = 3;
        STAGE_MODEL_TBL[0].flags_0  = 3;
        STAGE_MODEL_TBL[10].flags_0 = 0;
        STAGE_MODEL_TBL[7].flags_0  = 0;
        child                       = wp->child_24;
        child->position_fixed.v.x   = -0x09B00000;
        child->position_fixed.v.y   = -0x610000;
        child->position_fixed.v.z   = -0x900000;
        child->flags_0 |= 2;
        child               = wp->child_28;
        child->routine_1    = 6;
        child->routine_2    = 0;
        child->u_C.b.byte_C = 1;
        child->flags_0 |= 2;
        other = wp->child_30;
        other->flags_0 &= 0xFD;
        other = wp->child_34;
        other->flags_0 |= 2;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (wp->frame_10 == 0xC8)
    {
        child               = wp->child_28;
        child->u_C.b.byte_C = 0;
    }
}

void st02_event_script_step_17(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v0;

    if (wp->frame_10 == 0)
    {
        temp_v0             = wp->child_24;
        temp_v0->rotation.y = 0x400;
        temp_v0->routine_1  = 6;
        temp_v0->routine_2  = 0;
    }
}

void st02_event_script_step_18(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[7].flags_0 = 0;
        Map_layer_tbl[2].flags_0 = 0;
        Map_layer_tbl[1].flags_0 = 0;
        Map_layer_tbl[0].flags_0 = 0;
        Map_layer_tbl[3].flags_0 = 3;
    }
}

void st02_event_script_step_19(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_24;
        child->flags_0 &= 0xFD;
        child                    = wp->child_28;
        child->routine_1         = 2;
        child->routine_2         = 0;
        Map_layer_tbl[3].flags_0 = 0;
        Map_layer_tbl[1].flags_0 = 3;
        Map_layer_tbl[0].flags_0 = 3;
    }
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_script_nop_f80(void)
{
}

void st02_event_script_step_21(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(0);
        child                      = wp->child_30;
        child->routine_1           = 1;
        child->position_fixed.v.x  = 0;
        child->position_fixed.v.y  = 0;
        child->position_fixed.v.z  = 0;
        child->routine_2           = 0;
        ST02_MODEL_TBL[6].flags_0  = 3;
        ST02_MODEL_TBL[1].flags_0  = 0;
        ST02_MODEL_TBL[0].flags_0  = 0;
        ST02_MODEL_TBL[6].y_8      = 0;
        ST02_MODEL_TBL[6].x_4      = 0;
        ST02_MODEL_TBL[6].spd_y_22 = -0x200;
        child                      = wp->child_24;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_28;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_2C;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_34;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_30;
        child->flags_0 |= 2;
    }
    Map_layer_tbl[6].spd_y_22 -= 6;
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

// Script step: stops child_30 and sends it to routine 3, with puffs every 8 frames.
// Not referenced.
void st02_event_script_step_unused_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_30;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.y = 0;
        child->position_fixed.v.z = 0;
        child->routine_1          = 3;
        child->routine_2          = 0;
        Map_layer_tbl[6].spd_y_22 = -0x80;
    }
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_22(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        ST02_MODEL_TBL[6].y_8      = 0;
        ST02_MODEL_TBL[6].x_4      = 0;
        ST02_MODEL_TBL[6].spd_y_22 = 0;
        ST02_MODEL_TBL[6].spd_x_20 = -0x400;
        child                      = wp->child_30;
        child->position_fixed.v.x  = 0;
        child->position_fixed.v.y  = 0;
        child->position_fixed.v.z  = 0;
        child->routine_1           = 0;
        child->routine_2           = 0;
        child->rotation.y          = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (wp->frame_10 >= 115)
    {
        Map_layer_tbl[6].spd_x_20 += 11;
        Map_layer_tbl[6].spd_y_22 += 33;
    }
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_23(STAGE_ROOM *wp)
{
    Map_layer_tbl[6].spd_x_20 += 0x16;
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_24(STAGE_ROOM *wp)
{
    if ((ST02_FRAME & 7) == 7)
    {
        st02_puff_open(wp->child_30, 400, -100, 300, 1);
    }
}

void st02_event_script_step_25(STAGE_ROOM *wp)
{
    STAGE_XYZ pos;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        wp->child_2C->flags_0 |= 2;
        Obj_work_flag_change(0x40, 0x80);
        pos.x = -0x7DA;
        pos.y = -0x17;
        pos.z = 0x82A;
        st02_smoke_column_open(&pos, 0x18, 0, 0x1E, -3, 1);
        pos.x = -0x7BC;
        pos.y = -0x64;
        pos.z = 0x88E;
        st02_smoke_column_open(&pos, 0x18, 0, 0x1E, -3, 1);
        pos.x = -0x794;
        pos.y = -0x14;
        pos.z = 0x834;
        st02_smoke_column_open(&pos, 0x18, 0, 0x1E, -3, 1);
    }
    st02_event_tint_on = 1;
    st02_event_tint_r = st02_event_tint_g = st02_event_tint_b = 0x20;
    st02_event_tint_abr                                       = 2;
}

void st02_event_script_step_26(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        child = wp->child_24;
        child->flags_0 |= 2;
        child = wp->child_28;
        child->flags_0 |= 2;
        other = wp->child_34;
        other->flags_0 |= 2;
        child->routine_1          = 0;
        child->routine_2          = 0;
        Map_layer_tbl[6].spd_x_20 = -0x50;
        Map_layer_tbl[6].spd_y_22 = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    st02_event_tint_on = 0;
}

void st02_event_script_step_27(STAGE_ROOM *wp)
{
    STAGE_OBJ *temp_v1;

    if (wp->frame_10 == 0)
    {
        temp_v1                     = wp->child_24;
        temp_v1->routine_1          = 7;
        temp_v1->position_fixed.v.x = -0x09400000;
        temp_v1->position_fixed.v.y = -0x610000;
        temp_v1->routine_2          = 0;
        temp_v1->position_fixed.v.z = -0x019E0000;
        temp_v1->rotation.y         = 0;
    }
}

void st02_event_script_step_28(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Map_layer_tbl[6].flags_0  = 0;
        Map_layer_tbl[8].flags_0  = 3;
        Map_layer_tbl[8].fpos_4.x = 0;
        Map_layer_tbl[8].fpos_4.y = 0xAE0000;
        Map_layer_tbl[8].spd_y_22 = 0x18;
        Map_layer_tbl[9].flags_0  = 3;
        Map_layer_tbl[9].fpos_4.x = 0;
        Map_layer_tbl[9].fpos_4.y = 0xAE0000;
        Map_layer_tbl[9].spd_y_22 = 0x10;
    }
    if (wp->frame_10 == 0x28)
    {
        st02_event_shake = 2;
    }
}

void st02_event_script_step_29(STAGE_ROOM *wp)
{
    if (wp->timer_C == 0)
    {
        Map_layer_tbl[9].flags_0 = 0;
        Map_layer_tbl[8].flags_0 = 0;
    }
}

void st02_event_script_step_30(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(0);
        ST02_MODEL_TBL[4].flags_0  = 3;
        ST02_MODEL_TBL[4].x_4      = 0x01400000;
        ST02_MODEL_TBL[5].x_4      = 0x01400000;
        ST02_MODEL_TBL[4].y_8      = 0;
        ST02_MODEL_TBL[5].flags_0  = 3;
        ST02_MODEL_TBL[5].y_8      = 0;
        ST02_MODEL_TBL[5].spd_x_20 = -0xE8B;
        ST02_MODEL_TBL[4].spd_x_20 = -0xE8B;
        ST02_MODEL_TBL[5].spd_y_22 = 0;
        ST02_MODEL_TBL[4].spd_y_22 = 0;
        child                      = wp->child_30;
        child->position_fixed.v.x  = 0;
        child->position_fixed.v.y  = 0;
        child->position_fixed.v.z  = 0;
        child->routine_1           = 4;
        child->routine_2           = 0;
        child->flags_0 |= 2;
        child = wp->child_24;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_28;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_2C;
        *(sint8 *)&child->flags_0 &= ~2;
        child = wp->child_34;
        *(sint8 *)&child->flags_0 &= ~2;
        st02_event_shake = 0;
    }
    if (wp->frame_10 < 0x16)
    {
        Map_layer_tbl[4].spd_y_22 += 0xFE;
        ST02_MODEL_TBL[5].spd_y_22 += 0xFE;
    }
    if (wp->frame_10 == 0x16)
    {
        ST02_MODEL_TBL[5].spd_x_20 = 0xE8B;
        ST02_MODEL_TBL[4].spd_x_20 = 0xE8B;
    }
    if (wp->frame_10 == 0x2C)
    {
        ST02_MODEL_TBL[5].spd_x_20 = 0;
        ST02_MODEL_TBL[4].spd_x_20 = 0;
        ST02_MODEL_TBL[5].spd_y_22 = 0;
        ST02_MODEL_TBL[4].spd_y_22 = 0;
    }
}

void st02_event_script_step_31(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(2);
        Map_layer_tbl[6].flags_0  = 3;
        Map_layer_tbl[4].flags_0  = 0;
        Map_layer_tbl[5].flags_0  = 0;
        Map_layer_tbl[6].spd_y_22 = 0;
        child                     = wp->child_30;
        child->position_fixed.v.x = 0x7D00000;
        child->position_fixed.v.y = -0x5780000;
        child->position_fixed.v.z = -0x17700000;
        child->routine_1          = 5;
        child->routine_2          = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
}

void st02_event_script_step_32(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        child            = wp->child_24;
        child->routine_1 = 8;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        child            = wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        other = wp->child_34;
        other->flags_0 |= 2;
        st02_event_shake = 1;
    }
}

void st02_event_script_step_33(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 9;
        child->routine_2 = 0;
        child            = wp->child_28;
        child->routine_1 = 9;
        child->routine_2 = 0;
        st02_event_shake = 0;
    }
}

void st02_event_script_step_34(STAGE_ROOM *wp)
{
    STAGE_XYZ pos;

    if (wp->frame_10 == 0)
    {
        // The same object three times (retail).
        wp->child_28->flags_0 &= ~2;
        wp->child_28->flags_0 &= ~2;
        wp->child_28->flags_0 &= ~2;
        pos.x = 300;
        pos.y = -500;
        pos.z = 0x1900;
        st02_smoke_column_open(&pos, 0x30, 1, 0x1E, -3, 1);
        pos.x = -300;
        pos.y = -400;
        pos.z = 0x1900;
        st02_smoke_column_open(&pos, 0x30, 1, 0x1E, -2, 1);
        st02_entry_set(3);
    }
    if (wp->frame_10 == 0x3B)
    {
        Obj_work_flag_change(0x40, 0x80);
    }
}

void st02_event_script_step_35(STAGE_ROOM *wp)
{
    STAGE_XYZ pos;
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st02_entry_set(1);
        child                     = wp->child_2C;
        child->routine_1          = 2;
        child->position_fixed.v.x = -0x07980000;
        child->position_fixed.v.z = 0x08000000;
        child->routine_2          = 0;
        child->position_fixed.v.y = 0;
        child->rotation.y         = 0x130;
        child->flags_0 |= 2;
        pos.x = -0x7EE;
        pos.y = -0x17;
        pos.z = 0x802;
        st02_smoke_column_open(&pos, 0x10, 0, 0x1E, -2, 1);
        pos.x = -0x76C;
        pos.y = -0xA;
        pos.z = 0x7EE;
        st02_smoke_column_open(&pos, 0x10, 0, 0x1E, -2, 1);
        pos.x = -0x7C6;
        pos.y = 0;
        pos.z = 0x866;
        st02_smoke_column_open(&pos, 0x10, 0, 0x1E, -2, 1);
    }
    st02_event_tint_on = 1;
    st02_event_tint_r = st02_event_tint_g = st02_event_tint_b = 0x20;
    st02_event_tint_abr                                       = 2;
}

void st02_event_init(STAGE_ROOM *wp)
{
    // Never used; it reserves retail's frame.
    STAGE_XYZ unused;
    STAGE_FX *fx;
    STAGE_EV *ev;
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st02_event_camera;
    Sce_slot_open(&st02_event_slot_tbl[0]);
    Sce_slot_open(&st02_event_slot_tbl[1]);
    Sce_slot_open(&st02_event_slot_tbl[2]);
    Sce_slot_open(&st02_event_slot_tbl[3]);
    Sce_slot_open(&st02_event_slot_tbl[4]);
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        st02_event_fx = (STAGE_OBJ *)fx;
        fx->flags_0   = 1;
        fx->kind_2    = 1;
        fx->value_C   = 1;
        fx->timer_D   = 1;
        fx->x_1C      = 0x50;
        fx->y_1E      = 0x40;
    }
    ev = Open_EVE_WORK();
    if (ev != NULL)
    {
        ev->flags_0 = 1;
        ev->kind_2  = 6;
        ev->value_F = 0;
        ev->flags_6 |= 0x20;
    }
    for (i = 0; i < 4; i++)
    {
        ev = Open_EVE_WORK();
        if (ev != NULL)
        {
            ev->flags_0   = 1;
            ev->kind_2    = 4;
            ev->variant_3 = i + 10;
            ev->flags_6 |= 0x20;
        }
    }
    st02_event_shake = 0;
    wp->script_A4    = st02_event_script;
}

void st02_event_step_call(STAGE_ROOM *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st02_event_run(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    switch (wp->routine_4)
    {
        case 0:
            pl = &Player_work;
            if (Player_control_off(pl) != 0)
            {
                pl->flags_0 &= ~3;
                wp->routine_4++;
            }
            break;
        case 1:
            Cd_xa_play_id(0x20000004);
            wp->routine_4++;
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
            st02_event_init(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4++;
            }
            // fall through
        case 6:
            st02_event_step_call(wp);
            Sce_camera_script_exec();
            if (st02_event_tint_on != 0)
            {
                st02_screen_tile_draw(st02_event_tint_r, st02_event_tint_g, st02_event_tint_b,
                                      st02_event_tint_abr);
            }
            switch (st02_event_shake)
            {
                case 0:
                    Sce_camera_work.off_A4 = 0;
                    break;
                case 1:
                    Sce_camera_work.off_A4 = st02_event_shake_y_tbl[ST02_FRAME & 3] << 16;
                    break;
                case 2:
                    Sce_camera_work.off_A0 = st02_event_shake_x_tbl[ST02_FRAME & 1] << 16;
                    break;
            }
            Sce_script_update();
            if (wp->routine_4 == 6 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 3;
                Room_entry_room     = 1;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                Sce_flag_off(0x600);
                Sce_flag_off(0);
                wp->flags_0 = 0;
                func_8001D494_2(0, 1);
                Player_work.flags_0 |= 1;
                Player_control_on(&Player_work);
            }
            break;
    }
}

void st02_em0a_04_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x21080200;
    wp->box_78         = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st02_em0a_04_pose_0(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st02_em0a_04_pose_1_0(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0xFF9C0000;
    wp->vel_z_48.value  = 0xF4000000;
    wp->acc_xy_4C.value = 0x1000000;
    wp->u_C.b.byte_C    = -0x4C;
    wp->routine_2++;
}

void st02_em0a_04_pose_1_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.x += -3.555555556 * 0x10000;
    wp->vel_xy_44.value += 0.55555556 * 0x10000;
    wp->vel_z_48.value  += 4.26666666 * 0x10000;
    wp->acc_xy_4C.value += -1.422222222 * 0x10000;
    if (--wp->u_C.b.byte_C == 0)
    {
        wp->routine_2++;
    }
}

void st02_obj_nop(void)
{
}

void st02_em0a_04_pose_1(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_1_tbl[wp->routine_2](wp);
    wp->rotation.x = wp->vel_xy_44.value >> 16;
    wp->rotation.y = wp->vel_z_48.value >> 16;
    wp->rotation.z = wp->acc_xy_4C.value >> 16;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st02_em0a_04_pose_2_0(STAGE_OBJ *wp)
{
    wp->routine_2++;
}

void st02_em0a_04_pose_2_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += -0xC977A;
}

void st02_obj_nop_2270(void)
{
}

void st02_em0a_04_pose_2(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_2_tbl[wp->routine_2](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st02_em0a_04_pose_3_0(STAGE_OBJ *wp)
{
    wp->u_C.b.byte_C = 0x4B;
    wp->rotation.z   = 0;
    wp->rotation.x   = 0;
    wp->rotation.y   = 0;
    wp->routine_2++;
}

void st02_em0a_04_pose_3_1(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    temp_v0          = (uint8)wp->u_C.b.byte_C - 1;
    wp->u_C.b.byte_C = temp_v0;
    if ((temp_v0 << 0x18) == 0)
    {
        wp->routine_2++;
    }
    wp->rotation.y = (uint16)wp->rotation.y + 5;
}

void st02_obj_nop_2330(void)
{
}

void st02_em0a_04_pose_3(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_3_tbl[wp->routine_2](wp);
    Obj_pos_set(wp, 0x100, 0, 0);
}

void st02_em0a_04_pose_4_0(STAGE_OBJ *wp)
{
    wp->vel_z_48.value  = 0x4000000;
    wp->acc_xy_4C.value = 0xFF000000;
    wp->vel_xy_44.value = 0;
    wp->u_C.b.byte_C    = 1;
    wp->routine_2++;
}

void st02_em0a_04_pose_4_1(STAGE_OBJ *wp)
{
    if (--wp->u_C.b.byte_C == 0)
    {
        wp->u_C.b.byte_C = 0x2D;
        wp->routine_2++;
    }
}

void st02_em0a_04_pose_4_2(STAGE_OBJ *wp)
{
    if (--wp->u_C.b.byte_C == 0)
    {
        wp->u_C.b.byte_C = 0x2D;
        wp->routine_2++;
    }
    wp->vel_z_48.value  += -0x17DDDD;
    wp->acc_xy_4C.value += 0x111111;
}

void st02_obj_nop_2450(void)
{
}

void st02_em0a_04_pose_4(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_4_tbl[wp->routine_2](wp);
    wp->rotation.x = wp->vel_xy_44.value >> 16;
    wp->rotation.y = wp->vel_z_48.value >> 16;
    wp->rotation.z = wp->acc_xy_4C.value >> 16;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if ((ST02_FRAME & 3) == 3)
    {
        st02_puff_open(wp, 400, -100, 0, 1);
        st02_puff_open(wp, -400, -100, 200, 1);
    }
}

void st02_em0a_04_pose_5_0(STAGE_OBJ *wp)
{
    wp->vel_xy_44.value = 0;
    wp->vel_z_48.value  = 0x8000000;
    wp->acc_xy_4C.value = 0;
    wp->u_C.b.byte_C    = 0;
    wp->routine_2++;
}

void st02_em0a_04_pose_5_1(STAGE_OBJ *wp)
{
    sint8 count;

    count = ++wp->u_C.b.byte_C;
    if (count >= 70 && (count & 1))
    {
        st02_puff_open(wp, 0, 500, 400, 0);
        st02_puff_open(wp, -100, 500, 400, 0);
        st02_puff_open(wp, 100, 500, 400, 0);
    }
    if (wp->u_C.b.byte_C == 90)
    {
        st02_spinner_open(wp, 0, 500, 600);
    }
    if (wp->u_C.b.byte_C == 100)
    {
        wp->u_C.b.byte_C = 50;
        wp->routine_2++;
    }
    wp->position_fixed.v.z += 0xA00000;
    wp->position_fixed.v.y += 0xA0000;
}

void st02_em0a_04_pose_5_2(STAGE_OBJ *wp)
{
    if (--wp->u_C.b.byte_C == 0)
    {
        wp->routine_2++;
    }
    wp->position_fixed.v.z += 0xA00000;
    if (wp->u_C.b.byte_C & 1)
    {
        st02_puff_open(wp, 0, 500, 300, 0);
        st02_puff_open(wp, -100, 500, 300, 0);
        st02_puff_open(wp, 100, 500, 300, 0);
    }
}

void st02_obj_nop_26e0(void)
{
}

void st02_em0a_04_pose_5(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_5_tbl[wp->routine_2](wp);
    if ((ST02_FRAME & 3) == 3)
    {
        st02_puff_open(wp, 400, -100, 0, 1);
        st02_puff_open(wp, -400, -100, 200, 1);
    }
    wp->rotation.x = wp->vel_xy_44.value >> 16;
    wp->rotation.y = wp->vel_z_48.value >> 16;
    wp->rotation.z = wp->acc_xy_4C.value >> 16;
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st02_em0a_04_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->u_C.b.byte_C = 0;
        wp->routine_2++;
    }
    else
    {
        wp->position_fixed.v.y = rsin(++wp->u_C.b.byte_C << 6) * 0x320;
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

// Poses with steps of their own run a second table on routine_2: st02_em0a_04_pose_N_tbl,
// whose step M is st02_em0a_04_pose_N_M (the empty last step is left unnamed).
void st02_em0a_04_main(STAGE_OBJ *wp)
{
    st02_em0a_04_pose_tbl[wp->routine_1](wp);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A, id2 0x04.
void st02_em0a_04_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st02_em0a_04_init(wp);
        return;
    }
    st02_em0a_04_main(wp);
}

void st02_em27_04_init(STAGE_OBJ *wp)
{
    wp->rotation.z     = 0;
    wp->rotation.x     = 0;
    wp->rotation.y     = 0;
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
    st02_em27_04_main(wp);
}

void st02_em27_04_main(STAGE_OBJ *wp)
{
    if (wp->u_C.b.byte_C != wp->u_C.b.byte_D)
    {
        Model_work_init(wp, &wp->u_C);
        EM_Char_Set(wp, 0, 0);
    }
    wp->u_C.b.byte_D = (sint8)(uint8)wp->u_C.b.byte_C;
}

void st02_em27_04_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x27, id2 0x04.
void st02_em27_04_move(STAGE_OBJ *wp)
{
    st02_em27_04_tbl[wp->routine_0](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st02_w5a4_05_04_lips_eyes_show(STAGE_OBJ *wp, sint32 index)
{
    st02_w5a4_05_04_eyes[0]       = st02_w5a4_05_04_eyes_tbl[index];
    st02_w5a4_05_04_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st02_w5a4_05_04_eyes[0]->id, 0x2A, 0x33, 6));
}

void st02_w5a4_05_04_lips_mouth_show(STAGE_OBJ *wp, sint32 index)
{
    st02_w5a4_05_04_mouth[0]       = st02_w5a4_05_04_mouth_tbl[index];
    st02_w5a4_05_04_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st02_w5a4_05_04_mouth[0]->id, 0x2A, 0x33, 6));
}

void st02_w5a4_05_04_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;
    sint16 *cnt;

    count = st02_w5a4_05_04_eyes_S->count;
    if (count <= 0)
    {
        st02_w5a4_05_04_eyes_timer[0] = 0;
        st02_w5a4_05_04_eyes[0] += count;
    }
    cnt = st02_w5a4_05_04_eyes_timer;
    (*cnt)++;
    p = st02_w5a4_05_04_eyes[0];
    if (*cnt == p->count)
    {
        st02_w5a4_05_04_eyes_S = p + 1;
        *cnt                   = 0;
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(p[1].id, 0x2A, 0x33, 6));
    }
    count = st02_w5a4_05_04_mouth_S->count;
    if (count <= 0)
    {
        st02_w5a4_05_04_mouth_timer[0] = 0;
        st02_w5a4_05_04_mouth[0] += count;
    }
    cnt = st02_w5a4_05_04_mouth_timer;
    (*cnt)++;
    p = st02_w5a4_05_04_mouth[0];
    if (*cnt == p->count)
    {
        st02_w5a4_05_04_mouth_S = p + 1;
        *cnt                    = 0;
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(p[1].id, 0x2A, 0x33, 6));
    }
}

void st02_w5a4_05_04_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st02_w5a4_05_04_lip_cues.cue_0->u.end != 0xFF &&
        st02_w5a4_05_04_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st02_w5a4_05_04_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st02_w5a4_05_04_lips_eyes_show(wp, st02_w5a4_05_04_lip_cues.cue_0->index);
        st02_w5a4_05_04_lip_cues.cue_0++;
    }
    if (st02_w5a4_05_04_lip_cues.cue_4->u.end != 0xFF &&
        st02_w5a4_05_04_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st02_w5a4_05_04_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st02_w5a4_05_04_lips_mouth_show(wp, st02_w5a4_05_04_lip_cues.cue_4->index);
        st02_w5a4_05_04_lip_cues.cue_4++;
    }
    st02_w5a4_05_04_lips_update(wp);
}

void st02_w5a4_05_04_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0x10, 0);
    wp->scale.words[0]             = 0x2000200;
    wp->scale.words[1]             = 0x42100200;
    st02_w5a4_05_04_lip_cues.cue_0 = st02_w5a4_05_04_eyes_cues;
    st02_w5a4_05_04_lip_cues.cue_4 = st02_w5a4_05_04_mouth_cues;
    wp->rotation.y                 = 0x800;
    wp->routine_0++;
}

void st02_w5a4_05_04_pose_0_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 0x10, 0);
    wp->routine_3 = 0;
    wp->routine_2++;
}

void st02_w5a4_05_04_pose_0_1(STAGE_OBJ *wp)
{
    wp->position_fixed.v.y += 0x23333;
    if (*wp->anim_98 == 0x1B)
    {
        wp->routine_3++;
    }
    if (wp->routine_3 == 4)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_0_2(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 7)
    {
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_0_3(STAGE_OBJ *wp)
{
    wp->position_fixed.v.y += 0x30000;
    if (*wp->anim_98 == 0x11)
    {
        wp->routine_2++;
    }
}

void st02_obj_nop_2f14(void)
{
}

void st02_w5a4_05_04_pose_0(STAGE_OBJ *wp)
{
    st02_w5a4_05_04_pose_0_tbl[wp->routine_2](wp);
}

void st02_w5a4_05_04_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x12, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x14, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x15, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x17, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x18, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x19, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_9_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 0x1AU, 0);
    wp->u_C.b.byte_C = 0;
    wp->routine_2++;
}

void st02_w5a4_05_04_pose_9_1(STAGE_OBJ *wp)
{
    wp->u_C.b.byte_C = (uint8)wp->u_C.b.byte_C + 1;
    if (*wp->anim_98 == 0x10)
    {
        wp->routine_2++;
    }
}

void st02_w5a4_05_04_pose_9_2(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x268000;
    if (*wp->anim_98 == 0x18)
    {
        wp->routine_2++;
    }
}

void st02_obj_nop_3274(void)
{
}

void st02_w5a4_05_04_pose_9(STAGE_OBJ *wp)
{
    st02_w5a4_05_04_pose_9_tbl[wp->routine_2](wp);
}

void st02_w5a4_05_04_main(STAGE_OBJ *wp)
{
    st02_w5a4_05_04_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The actor proper (init on the first frame, then main); st02_w5a4_05_04_move runs it, and
// the lips, only for variant 0.
void st02_w5a4_05_04_run(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st02_w5a4_05_04_init(wp);
        return;
    }
    st02_w5a4_05_04_main(wp);
}

// The stage's WORK_5A4 table: kind 0x05, id2 0x04.
void st02_w5a4_05_04_move(STAGE_OBJ *wp)
{
    if (wp->variant_3 == 0)
    {
        st02_w5a4_05_04_run(wp);
        st02_w5a4_05_04_lips_cue(wp);
    }
}

void st02_w5a4_06_04_lips_eyes_show(STAGE_OBJ *wp, sint32 index)
{
    st02_w5a4_06_04_eyes[0]       = st02_w5a4_06_04_eyes_tbl[index];
    st02_w5a4_06_04_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st02_w5a4_06_04_eyes[0]->id, 0x33, 0x37, 5));
}

void st02_w5a4_06_04_lips_mouth_show(STAGE_OBJ *wp, sint32 index)
{
    st02_w5a4_06_04_mouth[0]       = st02_w5a4_06_04_mouth_tbl[index];
    st02_w5a4_06_04_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st02_w5a4_06_04_mouth[0]->id, 0x33, 0x37, 5));
}

// cnt serves both timers in turn: this keeps their address in t0 for both.
void st02_w5a4_06_04_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;
    sint16 *cnt;

    count = st02_w5a4_06_04_eyes_S->count;
    if (count <= 0)
    {
        st02_w5a4_06_04_eyes_timer[0] = 0;
        st02_w5a4_06_04_eyes[0] += count;
    }
    cnt = st02_w5a4_06_04_eyes_timer;
    (*cnt)++;
    p = st02_w5a4_06_04_eyes[0];
    if (*cnt == p->count)
    {
        st02_w5a4_06_04_eyes_S = p + 1;
        *cnt                   = 0;
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(p[1].id, 0x33, 0x37, 5));
    }
    count = st02_w5a4_06_04_mouth_S->count;
    if (count <= 0)
    {
        st02_w5a4_06_04_mouth_timer[0] = 0;
        st02_w5a4_06_04_mouth[0] += count;
    }
    cnt = st02_w5a4_06_04_mouth_timer;
    (*cnt)++;
    p = st02_w5a4_06_04_mouth[0];
    if (*cnt == p->count)
    {
        st02_w5a4_06_04_mouth_S = p + 1;
        *cnt                    = 0;
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(p[1].id, 0x33, 0x37, 5));
    }
}

void st02_w5a4_06_04_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st02_w5a4_06_04_lip_cues.cue_0->u.end != 0xFF &&
        st02_w5a4_06_04_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st02_w5a4_06_04_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st02_w5a4_06_04_lips_eyes_show(wp, st02_w5a4_06_04_lip_cues.cue_0->index);
        st02_w5a4_06_04_lip_cues.cue_0++;
    }
    if (st02_w5a4_06_04_lip_cues.cue_4->u.end != 0xFF &&
        st02_w5a4_06_04_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st02_w5a4_06_04_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st02_w5a4_06_04_lips_mouth_show(wp, st02_w5a4_06_04_lip_cues.cue_4->index);
        st02_w5a4_06_04_lip_cues.cue_4++;
    }
    st02_w5a4_06_04_lips_update(wp);
}

void st02_w5a4_06_04_init(STAGE_OBJ *wp)
{
    ((ST02_INIT3_FUNC)Model_work_init)(wp, NULL, 0);
    wp->scale.words[0]               = 0x2000200;
    wp->scale.words[1]               = 0x42100200;
    ((ST02_FACE_PREV *)wp)->prev_147 = -1;
    ((ST02_FACE_PREV *)wp)->prev_143 = -1;
    st02_w5a4_06_04_lip_cues.cue_0   = st02_w5a4_06_04_eyes_cues;
    st02_w5a4_06_04_lip_cues.cue_4   = st02_w5a4_06_04_mouth_cues;
    wp->routine_0++;
}

void st02_w5a4_06_04_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

// Steps of the pose table at the end of st02_w5a4_06_04_mouth_cues (0x80107984). Not referenced.
void st02_pose_7984_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 7, 0);
    wp->u_C.b.byte_C = 0x5A;
    wp->routine_2++;
}

void st02_pose_7984_1(STAGE_OBJ *wp)
{
    wp->u_C.b.byte_C = (uint8)wp->u_C.b.byte_C - 1;
    if (*wp->anim_98 == 0x1C)
    {
        wp->routine_2++;
    }
}

void st02_pose_7984_2(ST02_CHILD *wp)
{
    if (--wp->timer_C == 0)
    {
        wp->parent_44->routine_0++;
    }
}

void st02_obj_nop_388c(void)
{
}

void st02_w5a4_06_04_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_3_0(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_3_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x22)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st02_obj_nop_3988(void)
{
}

void st02_w5a4_06_04_pose_3(STAGE_OBJ *wp)
{
    st02_w5a4_06_04_pose_3_tbl[wp->routine_2](wp);
}

void st02_w5a4_06_04_pose_4_0(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_4_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st02_obj_nop_3a74(void)
{
}

void st02_w5a4_06_04_pose_4(STAGE_OBJ *wp)
{
    st02_w5a4_06_04_pose_4_tbl[wp->routine_2](wp);
}

void st02_w5a4_06_04_pose_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_9_0(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 9, 0);
    wp->routine_2++;
}

void st02_w5a4_06_04_pose_9_1(STAGE_OBJ *wp)
{
    if (*wp->anim_98 == 0x12)
    {
        wp->routine_2++;
    }
}

void st02_w5a4_06_04_pose_9_2(STAGE_OBJ *wp)
{
    wp->position_fixed.v.z += 0x2C0000;
    if (*wp->anim_98 == 0x17)
    {
        wp->routine_2++;
    }
}

void st02_obj_nop_3c98(void)
{
}

void st02_w5a4_06_04_pose_9(STAGE_OBJ *wp)
{
    st02_w5a4_06_04_pose_9_tbl[wp->routine_2](wp);
}

void st02_w5a4_06_04_main(STAGE_OBJ *wp)
{
    st02_w5a4_06_04_pose_tbl[wp->routine_1](wp);
}

// The stage's WORK_5A4 table: kind 0x06, id2 0x04.
void st02_w5a4_06_04_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st02_w5a4_06_04_init(wp);
    }
    st02_w5a4_06_04_main(wp);
    if (wp->u_C.b.byte_C == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st02_w5a4_06_04_lips_cue(wp);
    st02_w5a4_06_04_obj_tilt(wp);
}

// Tilts the scene object (ST02_SCENE_OBJ) about z to follow this actor's animation frame.
// One tbl variable for every case: case 7 sets it in one block and indexes it in the next,
// so it stays a register while the other cases fold to lui/%lo.
void st02_w5a4_06_04_obj_tilt(STAGE_OBJ *wp)
{
    STAGE_OBJ *obj;
    sint16 *tbl;
    sint32 rot;

    obj               = ST02_SCENE_OBJ;
    obj->u_C.b.byte_C = 1;
    switch (wp->anim_AC)
    {
        case 0:
            break;
        case 1:
            tbl             = st02_w5a4_06_04_tilt_tbl;
            rot             = -tbl[*wp->anim_98];
            obj->rotation.z = rot;
            break;
        case 2:
            tbl             = st02_w5a4_06_04_tilt_tbl;
            rot             = -tbl[*wp->anim_98];
            obj->rotation.z = rot;
            break;
        case 3:
            tbl             = st02_w5a4_06_04_tilt_tbl;
            rot             = -tbl[*wp->anim_98];
            obj->rotation.z = rot;
            break;
        case 4:
            tbl             = st02_w5a4_06_04_tilt_tbl_4;
            rot             = -tbl[*wp->anim_98];
            obj->rotation.z = rot;
            break;
        case 5:
            obj->rotation.z = 0x13E;
            break;
        case 6:
            obj->rotation.z = -0x3F;
            break;
        case 7:
            tbl = st02_w5a4_06_04_tilt_tbl_7;
            if (*wp->anim_98 < 0x1F)
            {
                rot             = -tbl[*wp->anim_98];
                obj->rotation.z = rot;
            }
            else
            {
                obj->u_C.b.byte_C = 0;
                obj->rotation.z -= 0x11C;
            }
            break;
        case 8:
            obj->rotation.z = -0x13E;
            break;
        case 9:
            obj->rotation.z = -0x13E;
            if (*wp->anim_98 >= 0x12)
            {
                obj->u_C.b.byte_C = 0;
            }
            break;
    }
}

void st02_w5a4_07_04_init(STAGE_OBJ *wp)
{
    ((ST02_INIT3_FUNC)Model_work_init)(wp, NULL, 0);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st02_w5a4_07_04_pose_0(STAGE_OBJ *wp)
{
    sint8 temp_v0;

    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->u_C.b.byte_C = 0;
        wp->routine_2++;
    }
    else
    {
        temp_v0          = (uint8)wp->u_C.b.byte_C + 1;
        wp->u_C.b.byte_C = temp_v0;
        if (temp_v0 == 0x1E)
        {
            wp->routine_1 = 1;
            wp->routine_2 = 0;
        }
        EM_Char_Move(wp);
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st02_w5a4_07_04_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
    else
    {
        EM_Char_Move(wp);
        if (*wp->anim_98 == 0x47)
        {
            wp->routine_1 = 0;
            wp->routine_2 = 0;
        }
    }
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
}

void st02_w5a4_07_04_pose_2(STAGE_OBJ *wp)
{
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->u_C.b.byte_C = 0;
        wp->routine_2++;
        return;
    }
    EM_Char_Move(wp);
}

void st02_w5a4_07_04_main(STAGE_OBJ *wp)
{
    st02_w5a4_07_04_pose_tbl[wp->routine_1](wp);
}

void st02_w5a4_07_04_run(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st02_w5a4_07_04_init(wp);
        return;
    }
    st02_w5a4_07_04_main(wp);
}

// The stage's WORK_5A4 table: kind 0x07, id2 0x04.
void st02_w5a4_07_04_move(STAGE_OBJ *wp)
{
    if (wp->variant_3 == 0)
    {
        st02_w5a4_07_04_run(wp);
    }
}

void st02_smoke_column_puff_main(ST02_SPARK *wp)
{
    ST02_SPARK *owner;

    owner = wp->owner_2C;
    if (--wp->timer_D == 0 || owner->routine_0 == 2)
    {
        wp->timer_D = 0;
        wp->routine_0++;
    }
    wp->color_18 = wp->timer_D + (wp->timer_D << 8) + (wp->timer_D << 16) + 0x2E000000;
    wp->w_24 += wp->type_F;
    wp->y_1E += wp->rise_28;
}

void st02_smoke_column_puff_init(ST02_SPARK *wp)
{
    wp->flags_0 |= 2;
    wp->routine_0++;
    st02_smoke_column_puff_main(wp);
}

void st02_smoke_column_puff_close(STAGE_FX *wp)
{
    Close_EFFECT_WORK(wp);
}

void st02_smoke_column_puff_move(ST02_SPARK *wp)
{
    st02_smoke_column_puff_tbl[wp->routine_0](wp);
}

void st02_smoke_column_emit(ST02_SPARK *wp)
{
    ST02_SPARK *ep;
    sint32 i;

    if (++wp->routine_3 == 8)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->variant_3 = 1;
            ep->flags_6   = wp->flags_6;
            ep->value_C   = 0;
            ep->timer_D   = (rand() & 7) * 2 + 0x40;
            ep->x_1C      = wp->x_1C + (rand() & 0xF);
            ep->y_1E      = wp->y_1E;
            ep->z_20      = wp->z_20 + (rand() & 0xF);
            ep->mode_14   = 0x3D48004E;
            ep->u_22      = ((rand() & 3) << 5) + 0x20;
            ep->v_23      = 0;
            ep->w_24      = wp->width_E;
            ep->type_F    = wp->type_F;
            ep->rise_28   = wp->rise_28;
            ep->owner_2C  = wp;
            for (i = 0; i < wp->count_26; i++)
            {
                st02_smoke_column_puff_move(ep);
            }
            wp->count_26  = 0;
            wp->routine_3 = rand() & 3;
        }
    }
}

// Smoke column (effect kind 0; also in ST00/03/0A/0B/17/19, apart from the stages' other
// smoke): an emitter (variant 0, st02_smoke_column_open) that opens grey puffs (variant 1)
// every few frames; each puff grows, rises and fades, and ends with its emitter.
void st02_smoke_column_move(ST02_SPARK *wp)
{
    if (wp->variant_3 == 1)
    {
        st02_smoke_column_puff_move(wp);
    }
    else if (wp->routine_0 != 2)
    {
        st02_smoke_column_emit(wp);
    }
    else
    {
        Close_EFFECT_WORK(wp);
    }
}

ST02_SPARK *st02_smoke_column_open(STAGE_XYZ *pos, sint32 width, sint32 growth, sint16 count,
                                   sint32 rise, uint8 flag)
{
    ST02_SPARK *ep;
    sint32 i;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0;
        ep->variant_3 = 0;
        ep->value_C   = 0;
        ep->width_E   = width;
        ep->type_F    = growth;
        ep->x_1C      = pos->x;
        ep->y_1E      = pos->y;
        ep->z_20      = pos->z;
        ep->count_26  = count;
        if (flag)
        {
            ep->flags_6 |= 0x20;
        }
        else
        {
            ep->flags_6 &= ~0x20;
        }
        ep->rise_28 = rise;
        for (i = 0; i < count; i++)
        {
            st02_smoke_column_emit(ep);
        }
    }
    return ep;
}

void st02_lens_flare_init(STAGE_OBJ *wp)
{
    sint32 i;

    for (i = 9; i >= 0; i--)
    {
        st02_lens_flare_rec[i].b[0] = 0;
    }
    st02_lens_flare_rec[0].w[0] = 0x500201;
    st02_lens_flare_rec[0].w[1] = 0x20204028;
    st02_lens_flare_rec[1].w[0] = 0x1E0101;
    st02_lens_flare_rec[1].w[1] = 0x28283808;
    st02_lens_flare_rec[2].w[0] = -0x13FEFF;
    st02_lens_flare_rec[2].w[1] = 0x10101004;
    st02_lens_flare_rec[3].w[0] = -0x1DFDFF;
    st02_lens_flare_rec[3].w[1] = 0x38383808;
    st02_lens_flare_rec[4].w[0] = -0x31FEFF;
    st02_lens_flare_rec[4].w[1] = 0x4040400A;
    st02_lens_flare_rec[5].w[0] = -0x63FDFF;
    st02_lens_flare_rec[5].w[1] = 0x20203012;
    st02_lens_flare_rec[6].w[0] = -0x81FEFF;
    st02_lens_flare_rec[6].w[1] = 0x1010101A;
    st02_lens_flare_rec[7].w[0] = -0x95FDFF;
    st02_lens_flare_rec[7].w[1] = 0x28282824;
    wp->routine_0++;
}

// The cell offset is read once into u; writing v2 and v3 together keeps 0xFF inside the loop.
void st02_lens_flare_draw(STAGE_OBJ *wp)
{
    POLY_FT4 *p;
    ST02_FLARE *rec;
    sint32 i;
    sint32 x;
    sint32 y;
    sint32 x0;
    sint32 y0;
    sint32 u;

    if (wp->u_C.b.byte_D != 0)
    {
        for (i = 0, rec = st02_lens_flare_rec; i < 10; rec++, i++)
        {
            if (rec->f.on != 0)
            {
                x = ((sint16)wp->position_fixed.f.x.words.fraction - 0xA0) * rec->f.scale / 100 +
                    0xA0;
                y = (wp->position_fixed.f.x.words.integer - 0x78) * rec->f.scale / 100 + 0x78;
                p = (*STAGE_PACKET_PTR)++;
                setlen(p, 9);
                p->code = 0x2E;
                p->r0   = rec->f.r;
                p->g0   = rec->f.g;
                p->b0   = rec->f.b;
                x0      = x - rec->f.size;
                p->x0 = p->x2 = x0;
                x0 += rec->f.size * 2;
                p->x1 = p->x3 = x0;
                y0            = y - rec->f.size;
                p->y0 = p->y1 = y0;
                y0 += rec->f.size * 2;
                p->y2 = p->y3 = y0;
                u             = rec->f.cell * 64;
                p->v0 = p->v1 = 0xC0;
                p->u0 = p->u2 = u + 0x40;
                p->u1 = p->u3 = u + 0x7F;
                p->v2 = p->v3 = 0xFF;
                p->clut       = 0x7F48;
                p->tpage      = 0x3B;
                addPrim(&Disp_env_ptr->ot_78, p);
            }
        }
    }
}

// Lens flare (effect kind 1, opened by st02_event_init): up to ten glows on the line from the
// screen centre through the light's screen position, scaled by st02_lens_flare_rec.
void st02_lens_flare_move(STAGE_OBJ *wp)
{
    if (wp->u_C.b.byte_D != 0)
    {
        if (wp->routine_0 == 0)
        {
            st02_lens_flare_init(wp);
            return;
        }
        st02_lens_flare_draw(wp);
    }
}

void st02_jet_flame_spark_main(STAGE_FX *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;

    wp->z_34.value += 0x8000;
    wp->x_2C.half[1] += (wp->value_38.value -= 0x147A) >> 16;
    wp->x_2C.half[0] = (wp->x_2C.half[0] + (wp->z_34.value >> 16)) & 0xFFF;
    if (wp->x_2C.half[1] < 0)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    v.x = (rcos(wp->x_2C.half[0]) * wp->x_2C.half[1]) >> 12;
    v.y = (rsin(wp->x_2C.half[0]) * wp->x_2C.half[1]) >> 12;
    v.z = 0;
    STAGE_MATRIX_IDENTITY_SCALAR(m.w);
    RotMatrixY(wp->y_30.half[0], &m.m);
    ApplyMatrixSV(&m.m, &v, &out);
    wp->x_1C = wp->u_28.parent->x_1C + out.x;
    wp->y_1E = wp->u_28.parent->y_1E + out.y;
    wp->z_20 = wp->u_28.parent->z_20 + out.z;
}

void st02_jet_flame_spark(STAGE_FX *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->routine_0++;
    }
    st02_jet_flame_spark_main(wp);
}

void st02_jet_flame_charge_init(STAGE_FX *wp)
{

    wp->frame_E = 0;
    wp->flags_0 |= 2;
    if (Game_work.stage_no == 0x16)
    {
        wp->mode_14 = 0x3CC80027;
    }
    else
    {
        wp->mode_14 = 0x3C880026;
    }
    wp->color_18       = 0x2E808080;
    wp->value_38.value = 0xA0000;
    wp->h_26           = 0;
    wp->z_34.value     = 0;
    wp->value_3C.value = -0x10000;
    wp->routine_0++;
}

void st02_jet_flame_charge_main(STAGE_FX *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;
    STAGE_OBJ *parent;
    STAGE_FX *ep;
    sint16 angle;
    sint16 radius;
    uint16 rot;

    parent = wp->u_28.object;
    rot    = parent->rotation.y;
    v.x    = wp->x_2C.words.fraction;
    v.y    = wp->x_2C.words.integer;
    v.z    = wp->y_30.words.fraction;
    STAGE_MATRIX_IDENTITY_SCALAR(m.w);
    RotMatrixY((sint16)rot, &m.m);
    ApplyMatrixSV(&m.m, &v, &out);
    wp->x_1C = out.x + (parent->position_fixed.v.x >> 16);
    wp->y_1E = out.y + (parent->position_fixed.v.y >> 16);
    wp->z_20 = out.z + (parent->position_fixed.v.z >> 16);
    if (wp->z_34.value < 0x900000)
    {
        wp->z_34.value += 0x170A3;
        wp->value_38.value += 0x8000;
        wp->value_3C.value -= 0x147A;
    }
    wp->h_26 = (wp->h_26 + 1) & 3;
    wp->w_24 = wp->z_34.value >> 16;
    wp->u_22 = st02_jet_flame_charge_uv_tbl[wp->h_26].u;
    wp->v_23 = st02_jet_flame_charge_uv_tbl[wp->h_26].v;
    if (++wp->frame_E == 4)
    {
        ep = (STAGE_FX *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0        = 1;
            ep->kind_2         = 6;
            ep->variant_3      = 0;
            ep->value_C        = 6;
            ep->timer_D        = 1;
            angle              = rand() & 0xFFF;
            radius             = (rand() & 0x1F) + 0x64;
            ep->mode_14        = 0x3C48002E;
            ep->w_24           = 0x12;
            ep->u_22           = 0x80;
            ep->color_18       = 0x2E202020;
            ep->v_23           = 0xA0;
            ep->u_28.parent    = wp;
            ep->x_2C.half[0]   = angle;
            ep->x_2C.half[1]   = radius;
            ep->y_30.half[0]   = rot;
            ep->z_34.value     = wp->value_38.value;
            ep->value_38.value = wp->value_3C.value;
        }
        wp->frame_E = 0;
    }
}

void st02_jet_flame_charge(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st02_jet_flame_charge_init(wp);
        }
        st02_jet_flame_charge_main(wp);
    }
    else
    {
        st02_jet_flame_spark(wp);
    }
}

void st02_jet_flame_burn_init(STAGE_FX *wp)
{
    wp->flags_0 |= 2;
    if (Game_work.stage_no == 0x16)
    {
        wp->mode_14 = 0x3CC80027;
    }
    else
    {
        wp->mode_14 = 0x3C880026;
    }
    wp->color_18 = 0x2E808080;
    wp->h_26     = 0;
    wp->routine_0++;
}

void st02_jet_flame_burn_main(STAGE_FX *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;
    STAGE_OBJ *parent;
    uint16 rot;

    parent = wp->u_28.object;
    rot    = parent->rotation.y;
    v.x    = wp->x_2C.words.fraction;
    v.y    = wp->x_2C.words.integer;
    v.z    = wp->y_30.words.fraction;
    STAGE_MATRIX_IDENTITY_SCALAR(m.w);
    RotMatrixY((sint16)rot, &m.m);
    ApplyMatrixSV(&m.m, &v, &out);
    wp->x_1C = out.x + (parent->position_fixed.v.x >> 16);
    wp->y_1E = out.y + (parent->position_fixed.v.y >> 16);
    wp->z_20 = out.z + (parent->position_fixed.v.z >> 16);
    if (++wp->h_26 == 4)
    {
        wp->h_26 = 0;
    }
    wp->u_22 = st02_jet_flame_burn_uv_tbl[wp->h_26].u;
    wp->v_23 = st02_jet_flame_burn_uv_tbl[wp->h_26].v;
    wp->w_24 = st02_jet_flame_burn_uv_tbl[wp->h_26].w;
}

void st02_jet_flame_burn(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st02_jet_flame_burn_init(wp);
        }
        st02_jet_flame_burn_main(wp);
    }
}

void st02_jet_flame_puff_main(STAGE_FX *wp)
{
    sint8 frame;

    frame = ++wp->type_F;
    if (frame == 8)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    wp->color_18 = st02_jet_flame_puff_color_tbl[frame];
    wp->w_24 += 0x10;
    if (wp->w_24 > 0x120)
    {
        wp->w_24 = 0x120;
    }
}

void st02_jet_flame_puff(STAGE_FX *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->routine_0++;
    }
    st02_jet_flame_puff_main(wp);
}

void st02_jet_flame_blast_init(STAGE_FX *wp)
{
    wp->routine_0++;
}

void st02_jet_flame_blast_main(STAGE_FX *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;
    STAGE_OBJ *parent;
    STAGE_FX *ep;
    uint16 rot;

    parent = wp->u_28.object;
    rot    = parent->rotation.y;
    v.x    = wp->x_2C.words.fraction;
    v.y    = wp->x_2C.words.integer;
    v.z    = wp->y_30.words.fraction;
    STAGE_MATRIX_IDENTITY_SCALAR(m.w);
    RotMatrixY((sint16)rot, &m.m);
    ApplyMatrixSV(&m.m, &v, &out);
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 6;
        ep->variant_3 = 2;
        ep->value_C   = 6;
        ep->timer_D   = 1;
        ep->frame_E   = 0;
        ep->type_F    = 0;
        if (Game_work.stage_no == 0x16)
        {
            ep->mode_14 = 0x3CC80027;
        }
        else
        {
            ep->mode_14 = 0x3C880026;
        }
        ep->w_24     = 0x90;
        ep->u_22     = 0xA0;
        ep->v_23     = 0x20;
        ep->x_1C     = out.x + (parent->position_fixed.v.x >> 16);
        ep->y_1E     = out.y + (parent->position_fixed.v.y >> 16);
        ep->z_20     = out.z + (parent->position_fixed.v.z >> 16);
        ep->color_18 = 0x2E808080;
    }
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 6;
        ep->variant_3 = 2;
        ep->value_C   = 6;
        ep->timer_D   = 1;
        ep->frame_E   = 1;
        ep->type_F    = 0;
        if (Game_work.stage_no == 0x16)
        {
            ep->mode_14 = 0x3CC80027;
        }
        else
        {
            ep->mode_14 = 0x3C880026;
        }
        ep->w_24     = 0x24;
        ep->u_22     = 0xA0;
        ep->v_23     = 0x20;
        ep->x_1C     = out.x + (parent->position_fixed.v.x >> 16);
        ep->y_1E     = out.y + (parent->position_fixed.v.y >> 16);
        ep->z_20     = out.z + (parent->position_fixed.v.z >> 16);
        ep->color_18 = 0x2E808080;
    }
}

void st02_jet_flame_blast(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st02_jet_flame_blast_init(wp);
        }
        st02_jet_flame_blast_main(wp);
    }
    else
    {
        st02_jet_flame_puff(wp);
    }
}

void st02_nop_5250(STAGE_FX *wp)
{
}

void st02_jet_flame_puffs(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        st02_nop_5250(wp);
    }
    else
    {
        st02_jet_flame_puff(wp);
    }
}

// The jet flame (effect kind 6, also in ST00 and ST16): an engine flame attached to its parent
// at an offset (st02_jet_flame_open), as the ship that takes off in ST00
// (st00_em0a_02_pose_1_1) uses two. Variants: 0 charges (sparks spiral in,
// st02_jet_flame_spark), 1 burns, 2 blasts (two puffs, st02_jet_flame_puff), 3 only runs puffs.
void st02_jet_flame_move(STAGE_FX *wp)
{
    if (wp->routine_0 == 2)
    {
        Close_EFFECT_WORK(wp);
    }
    else
    {
        st02_jet_flame_tbl[wp->variant_3](wp);
    }
}

STAGE_FX *st02_jet_flame_open(STAGE_FX *parent, sint32 x, sint32 y, sint32 z, uint8 variant)
{
    STAGE_FX *fx;

    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0      = 1;
        fx->kind_2       = 6;
        fx->variant_3    = variant;
        fx->timer_D      = 0;
        fx->u_28.parent  = parent;
        fx->x_2C.half[0] = x;
        fx->x_2C.half[1] = y;
        fx->y_30.half[0] = z;
        return fx;
    }
    return NULL;
}

void st02_puff_drift(STAGE_FX *wp)
{
    sint16 h;

    if (wp->routine_0 == 0)
    {
        wp->mode_14 = 0x3D08002E;
        wp->u_22    = 0x40;
        wp->v_23    = 0;
        wp->w_24    = 0x40;
        wp->flags_0 |= 2;
        wp->h_26 = ((rand() & 0xF) + 0x30) << 8;
        wp->y_1E = 0;
        wp->routine_0++;
    }
    h = wp->h_26;
    h -= 0x80;
    if (h == 0)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    wp->color_18 = ((h >> 8) * 0x10101) | 0x2E000000;
    wp->h_26     = h;
    wp->y_1E--;
    wp->w_24 += 6;
}

void st02_puff_rise(STAGE_FX *wp)
{
    sint16 h;

    if (wp->routine_0 == 0)
    {
        wp->mode_14 = 0x3D48004E;
        wp->flags_0 |= 2;
        wp->u_22 = ((rand() & 3) << 5) + 0x20;
        wp->v_23 = 0;
        wp->w_24 = 0x10;
        wp->h_26 = ((rand() & 0xF) + 0x20) << 8;
        wp->routine_0++;
    }
    h = wp->h_26;
    h -= 0x80;
    wp->w_24 += 8;
    wp->y_1E -= 8;
    if (h == 0)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    wp->h_26     = h;
    wp->color_18 = ((h >> 8) * 0x10101) | 0x2E000000;
}

void st02_puff_follow(STAGE_FX *wp)
{
    STAGE_OBJ *parent;

    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->w_24 = 0x64;
        wp->routine_0++;
        wp->mode_14  = 0x3C80000F;
        wp->u_22     = 0;
        wp->v_23     = 0xA0;
        wp->color_18 = 0x2E808080;
    }
    if (wp->routine_0 == 2)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    parent   = wp->u_28.object;
    wp->x_1C = (parent->position_fixed.v.x >> 16) + wp->x_2C.value;
    wp->y_1E = (parent->position_fixed.v.y >> 16) + wp->y_30.value;
    wp->z_20 = (parent->position_fixed.v.z >> 16) + wp->z_34.value;
}

void st02_puff_pieces(STAGE_FX *wp)
{
    ST02_PIECE piece;
    ST02_PIECE *p;
    sint32 i;

    if (--wp->y_1E <= 0)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    p = st02_puff_piece_tbl;
    for (i = 0; i < 4; i++)
    {
        piece.id = p->id;
        piece.x  = wp->x_1C + p->x;
        piece.y  = wp->y_1E + p->y;
        piece.h  = p->h;
        piece.w  = p->w;
        st02_puff_piece_draw(&piece);
        p++;
    }
}

// Puffs (effect kind 7), by variant: 0 drifts and grows, 1 rises fast (both opened by
// st02_puff_open at an offset turned with the object), 2 is a glow that follows an object
// (st02_puff_follow_open), 3 draws four screen pieces (st02_puff_pieces_open, never called).
void st02_puff_move(STAGE_FX *wp)
{
    st02_puff_variant_tbl[wp->variant_3](wp);
}

STAGE_FX *st02_puff_open(STAGE_OBJ *wp, sint16 x, sint16 y, sint16 z, uint8 mode)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;
    STAGE_FX *fx;

    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 7;
        fx->variant_3 = mode;
        fx->value_C   = 7;
        fx->timer_D   = 0;
        if (wp != NULL)
        {
            v.x = x + (rand() & 0x7F);
            v.y = y;
            v.z = z + (rand() & 0x7F);
            STAGE_MATRIX_IDENTITY_SCALAR(m.w);
            RotMatrixY(wp->rotation.y, &m.m);
            ApplyMatrixSV(&m.m, &v, &out);
            fx->x_1C = out.x + (wp->position_fixed.v.x >> 16);
            fx->y_1E = out.y + (wp->position_fixed.v.y >> 16);
            fx->z_20 = out.z + (wp->position_fixed.v.z >> 16);
        }
        else
        {
            fx->x_1C = x;
            fx->y_1E = y;
            fx->z_20 = z;
        }
        return fx;
    }
    return NULL;
}

STAGE_FX *st02_puff_follow_open(STAGE_OBJ *wp, sint32 x, sint32 y, sint32 z)
{
    STAGE_FX *fx;

    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->u_28.object = wp;
        fx->flags_0     = 1;
        fx->kind_2      = 7;
        fx->variant_3   = 2;
        fx->value_C     = 7;
        fx->flags_6 |= 0x20;
        fx->x_2C.value = (sint16)x;
        fx->y_30.value = (sint16)y;
        fx->z_34.value = (sint16)z;
    }
    return fx;
}

void st02_puff_piece_draw(ST02_PIECE *piece)
{
    POLY_FT4 *p;
    sint16 pos;
    sint32 u;

    p = (*STAGE_PACKET_PTR)++;
    setlen(p, 9);
    p->code = 0x2E;
    p->r0 = p->g0 = p->b0 = 0x20;
    pos                   = piece->x - (piece->w >> 1);
    p->x0 = p->x2 = pos;
    p->x1 = p->x3 = pos + piece->w;
    pos           = piece->y - (piece->h >> 1);
    p->y0 = p->y1 = pos;
    p->y2 = p->y3 = pos + piece->h;
    u             = piece->id << 5;
    p->v2 = p->v3 = 0x1F;
    p->clut       = 0x3C48;
    p->v0 = p->v1 = 0;
    p->tpage      = 0x2E;

    p->u0 = p->u2 = u + 0x20;
    p->u1 = p->u3 = u + 0x3F;
    addPrim(&Disp_env_ptr->ot_78, p);
}

void st02_puff_pieces_open(sint16 x, sint16 y, sint16 h)
{
    STAGE_FX *ep;

    ep = (STAGE_FX *)Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 7;
        ep->variant_3 = 3;
        ep->value_C   = 7;
        ep->x_1C      = x;
        ep->y_1E      = y;
        ep->h_26      = h;
    }
}

// WORK_50 kind 0x0D (st02_spinner_open): a model that tumbles and falls away, with a shadow.
void st02_spinner_move(ST02_SPINNER *wp)
{
    STCOM_FIXED_VECTOR scale;
    // Never used; they reserve retail's frame.
    STCOM_SVECTOR unused;
    STAGE_MATRIX m;
    STCOM_MATRIX unused2[2];
    uint8 variant;
    sint32 fall;

    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 6;
        variant = 0;
        Model_work_init(wp, &variant);
        wp->angle_E = 0x800;
        wp->roll_10 = 0;
        wp->fall_44 = -0x100000;
        wp->routine_0++;
    }
    STAGE_MATRIX_IDENTITY(m.w);
    RotMatrixZ(wp->roll_10, &m.m);
    RotMatrixY(wp->angle_E, &m.m);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(&m.m, &scale);
    wp->matrix = m.m;
    fall       = wp->fall_44 += 0x53A0;
    wp->pos_38.x -= 0x17;
    wp->pos_38.y += fall >> 16;
    wp->pos_38.z -= 0x34;
    wp->angle_E += 0x40;
    wp->roll_10 -= 0x28;
    Pos_Shadow_Trans(&wp->pos_38, 0x1F4, 0x200, 0);
}

void st02_spinner_open(STAGE_OBJ *wp, sint32 x, sint32 y, sint32 z)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STAGE_50 *ep;

    ep = Open_WORK_50();
    if (ep != NULL)
    {
        ep->flags_0 = 1;
        ep->kind_2  = 0xD;
        v.x         = x;
        v.y         = y;
        v.z         = z;
        STAGE_MATRIX_IDENTITY_SCALAR(m.w);
        RotMatrixY(wp->rotation.y, &m.m);
        ApplyMatrixSV(&m.m, &v, &ep->pos_38);
        ep->pos_38.x += wp->position_fixed.v.x >> 16;
        ep->pos_38.y += wp->position_fixed.v.y >> 16;
        ep->pos_38.z += wp->position_fixed.v.z >> 16;
        ep->color_40 = 0x808080;
    }
}
