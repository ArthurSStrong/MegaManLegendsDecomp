#include "common.h"
#include "st19.h"

#ifdef __wasm32__
void Sce_light_add(sint32 arg);
#endif

// Sets the room-entry request: ST19 room `arg1`, walking in at spot `index`, no fades.
void st19_event_41_entry_set(sint32 index, uint8 arg1)
{
    STCOM_SVECTOR pos[3] = {{0, 0, 0, 0}, {-340, 0, 200, 0x800}, {-3200, 0, -2200, 0x800}};

    ST19_ENTRY_REQ_PTR->mode     = -1;
    ST19_ENTRY_REQ_PTR->stage    = 0x19;
    ST19_ENTRY_REQ_PTR->room     = arg1;
    ST19_ENTRY_REQ_PTR->flags15  = 0;
    ST19_ENTRY_REQ_PTR->fade_out = 0xFF;
    ST19_ENTRY_REQ_PTR->fade_in  = 0xFF;
    ST19_ENTRY_REQ_PTR->dest_x   = pos[index].x;
    ST19_ENTRY_REQ_PTR->dest_y   = pos[index].y;
    ST19_ENTRY_REQ_PTR->dest_z   = pos[index].z;
    ST19_ENTRY_REQ_PTR->rot      = pos[index].pad;
}

// Starts the player's mouth and eye scripts number `index` (st19_pl_eyes_tbl, st19_pl_mouth_tbl).
void st19_pl_face_set(sint32 index)
{
    st19_pl_face.shape_0 = st19_pl_face.prev_1 = st19_pl_face.index_2 = 0;
    st19_pl_face.eyes_8 = st19_pl_eyes_tbl[index];
    st19_pl_face.shape_3 = st19_pl_face.prev_4 = st19_pl_face.index_5 = 0;
    st19_pl_face.mouth_C = st19_pl_mouth_tbl[index];
}

// Steps the stage face's mouth and eye scripts and shows the shapes on the player.
void st19_pl_face_update(STAGE_PL_VIEW *pl)
{
    STAGE_FACE8 *face;

    face = &st19_pl_face;
    switch (face->eyes_8[face->index_2 + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_2 = 0;
            break;
        default:
            face->index_2++;
            break;
    }
    face->prev_1 = face->shape_0 = face->eyes_8[face->index_2];
    switch (face->mouth_C[face->index_5 + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_5 = 0;
            break;
        default:
            face->index_5++;
            break;
    }
    face->prev_4 = face->shape_3 = face->mouth_C[face->index_5];
    pl->eyes_168  = face->shape_0;
    pl->mouth_169 = face->shape_3;
}

// Spawns object kind 0x41.
void st19_em41_00_open(void)
{
    STAGE_OBJ *wp;

    wp = Open_EM_WORK();
    if (wp != NULL)
    {
        wp->flags_0            = 1;
        wp->kind_2             = 0x41;
        wp->position.x         = -1000;
        wp->position.y         = -1;
        wp->position.z         = -0x99C;
        wp->rotation.y         = 0x400;
        wp->value_4            = 0;
        wp->variant_3          = 0;
        wp->u_C.b.byte_C       = 0;
        wp->u_C.b.byte_D       = 0;
        wp->u_E.b.byte_E       = 0;
        wp->u_E.b.byte_F       = 0;
        wp->position_fixed.v.x = wp->position.x << 16;
        wp->position_fixed.v.y = wp->position.y << 16;
        wp->position_fixed.v.z = wp->position.z << 16;
    }
}

// Spawns the two kind 0x1F effects (variant `variant`).
void st19_w48_1f_emitters_open(sint32 variant)
{
    STAGE_FX *fx;
    sint32 i;

    for (i = 0; i < 2; i++)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            st19_w48_1f_emitters[i] = fx;
            fx->flags_0             = 1;
            fx->kind_2              = 0x1F;
            fx->variant_3           = variant;
            fx->value_C             = i;
            fx->timer_D             = 0;
            fx->frame_E             = 0;
            fx->type_F              = 1;
            fx->routine_1           = i;
            fx->routine_2           = 0;
        }
    }
}

void st19_pl_face2_eyes_set(sint32 index)
{
    st19_pl_face2.index_E = 0;
    st19_pl_face2.shape_C = 0;
    st19_pl_face2.prev_D  = -1;
    st19_pl_face2.eyes_4  = st19_pl_face2_eyes_tbl[index];
}

void st19_pl_face2_mouth_set(sint32 index)
{
    st19_pl_face2.index_11 = 0;
    st19_pl_face2.shape_F  = 0;
    st19_pl_face2.prev_10  = -1;
    st19_pl_face2.mouth_8  = st19_pl_face2_mouth_tbl[index];
}

// Steps the stage face's mouth and eye scripts and shows the shapes on the player.
void st19_pl_face2_update(void)
{
    STAGE_PL_VIEW *pl;
    STAGE_FACE *face;

    pl   = &STAGE_PL;
    face = &st19_pl_face2;
    switch (face->eyes_4[face->index_E + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_E = 0;
            break;
        default:
            face->index_E++;
            break;
    }
    face->prev_D = face->shape_C = face->eyes_4[face->index_E];
    switch (face->mouth_8[face->index_11 + 1])
    {
        case 0x7E:
            break;
        case 0x7F:
            face->index_11 = 0;
            break;
        default:
            face->index_11++;
            break;
    }
    face->prev_10 = face->shape_F = face->mouth_8[face->index_11];
    pl->eyes_168  = face->shape_C;
    pl->mouth_169 = face->shape_F;
}

// Not referenced.
void st19_st07_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 7;
    Room_entry_room     = arg0;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st19_event_script_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0;
        child->flags_0 |= 2;
        child            = wp->child_2C;
        child->routine_1 = 0;
        child->flags_0 |= 2;
        child            = wp->child_30;
        child->routine_1 = 0;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x28)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x32)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x46)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x50)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x5A)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x64)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x6E)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x78)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x82)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x8C)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x96)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xA0)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xB4)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xC8)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xD2)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xDC)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xE6)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xF0)
    {
        child            = wp->child_2C;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xFA)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;

    pl = &STAGE_PL;
    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child            = wp->child_2C;
        child->flags_0 &= ~2;
        child = wp->child_30;
        child->flags_0 &= ~2;
        STAGE_PL.fixed_428.x = 0x104 << 16;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
    }
    if (wp->frame_10 == 10)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_28;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st19_pl_face2_eyes_set(0);
        st19_pl_face2_mouth_set(0);
    }
    if (wp->frame_10 == 0x1E)
    {
        st19_pl_face2_eyes_set(0);
        st19_pl_face2_mouth_set(0);
    }
    st19_pl_face2_update();
}

void st19_event_script_step_3(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;

    pl = &STAGE_PL;
    if (wp->frame_10 == 0)
    {
        child                = wp->child_28;
        child->routine_1     = 3;
        child->routine_2     = 0;
        STAGE_PL.demo_seq_no = 0x81;
    }
    if (wp->frame_10 < 12)
    {
        STAGE_PL.fixed_428.x += -3 << 16;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
    }
    if (wp->frame_10 == 12)
    {
        st19_pl_face2_eyes_set(1);
        STAGE_PL.demo_seq_no = 0x82;
    }
    st19_pl_face2_update();
}

void st19_event_script_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_5(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 10)
    {
        st19_pl_face2_eyes_set(2);
    }
    if (wp->frame_10 == 25)
    {
        st19_pl_face2_mouth_set(2);
        STAGE_PL.demo_seq_no = 0x83;
    }
    st19_pl_face2_update();
}

void st19_event_script_step_6(STAGE_ROOM *wp)
{
    ST19_OBJ *child;

    if (wp->frame_10 == 10)
    {
        st19_pl_face2_eyes_set(1);
        st19_pl_face2_mouth_set(0);
    }
    if (wp->frame_10 == 0x19)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xAA)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 2;
    }
    if (wp->frame_10 == 0xB6)
    {
        child                     = (ST19_OBJ *)wp->child_28;
        child->part_100[3].mesh_0 = 0x14;
        child->part_100[6].mesh_0 = 0x15;
    }
    if (wp->frame_10 == 0xDC)
    {
        child                     = (ST19_OBJ *)wp->child_28;
        child->part_100[3].mesh_0 = 5;
        child->part_100[6].mesh_0 = 8;
    }
    if (wp->frame_10 == 0x15E)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 3;
    }
    if (wp->frame_10 == 0x1B8)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 8;
        child->routine_2 = 4;
    }
    st19_pl_face2_update();
}

void st19_event_script_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 2;
        child->routine_2 = 0;
        child->flags_0 |= 2;
        child            = wp->child_28;
        child->routine_1 = 0xA;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 5)
    {
        child            = wp->child_28;
        child->routine_2 = 2;
        child            = wp->child_2C;
        child->routine_2 = 2;
    }
}

void st19_event_script_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0xB;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xA)
    {
        child            = wp->child_28;
        child->routine_2 = 2;
    }
}

void st19_event_script_step_9(STAGE_ROOM *wp)
{
    ST19_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 0xC;
        child->routine_2 = 0;
        child            = (ST19_OBJ *)wp->child_2C;
        child->routine_1 = 3;
        child->routine_2 = 0;
        child            = (ST19_OBJ *)wp->child_30;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 8)
    {
        child                     = (ST19_OBJ *)wp->child_28;
        child->part_100[3].mesh_0 = 0x14;
        child->part_100[6].mesh_0 = 0x15;
    }
    if (wp->frame_10 == 0x50)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 0xD;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x55)
    {
        child            = (ST19_OBJ *)wp->child_2C;
        child->routine_1 = 4;
        child->routine_2 = 0;
        child            = (ST19_OBJ *)wp->child_30;
        child->routine_2 = 2;
    }
    if (wp->frame_10 == 0x58)
    {
        child                     = (ST19_OBJ *)wp->child_28;
        child->part_100[3].mesh_0 = 5;
        child->part_100[6].mesh_0 = 8;
    }
    if (wp->frame_10 == 0x62)
    {
        child            = (ST19_OBJ *)wp->child_2C;
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x6D)
    {
        child            = (ST19_OBJ *)wp->child_28;
        child->routine_1 = 0xE;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x82)
    {
        child            = (ST19_OBJ *)wp->child_2C;
        child->routine_1 = 6;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x98)
    {
        child            = (ST19_OBJ *)wp->child_30;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        STAGE_PL.demo_seq_no = 0x80;
    }
    if (wp->frame_10 == 1)
    {
        st19_pl_face2_eyes_set(3);
        st19_pl_face2_mouth_set(0);
    }
    if (wp->frame_10 == 10)
    {
        st19_pl_face2_eyes_set(4);
    }
    if (wp->frame_10 == 0x28)
    {
        st19_pl_face2_mouth_set(4);
        STAGE_PL.demo_seq_no = 0x84;
    }
    if (wp->frame_10 == 0x190)
    {
        child            = wp->child_28;
        child->routine_1 = 0xF;
        child->routine_2 = 0;
        child            = wp->child_2C;
        child->routine_1 = 7;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
    st19_pl_face2_update();
}

void st19_event_script_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0xF;
        child->routine_2 = 0;
        child            = wp->child_2C;
        child->routine_1 = 7;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_12(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 8;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_13(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0x10;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_14(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 9;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_15(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0x11;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x6E)
    {
        child            = wp->child_30;
        child->routine_2 = 2;
    }
}

void st19_event_script_step_16(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_2C;
        child->routine_1 = 0xA;
        child->routine_2 = 0;
    }
}

void st19_event_script_step_17(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0x12;
        child->routine_2 = 0;
        child            = wp->child_2C;
        child->routine_1 = 0xB;
        child->routine_2 = 0;
        child            = wp->child_30;
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xA0)
    {
        child            = wp->child_28;
        child->routine_2 = 1;
        child            = wp->child_2C;
        child->routine_2 = 3;
    }
    if (wp->frame_10 == 0xB9)
    {
        child            = wp->child_28;
        child->routine_2 = 2;
        child            = wp->child_2C;
        child->routine_2 = 1;
    }
    if (wp->frame_10 == 0xC8)
    {
        child            = wp->child_30;
        child->routine_2 = 2;
    }
    if (wp->frame_10 == 0xE6)
    {
        child            = wp->child_30;
        child->routine_1 = 5;
        child->routine_2 = 0;
    }
}

void st19_event_init(STAGE_ROOM *wp)
{
    STAGE_FX *fx;
    sint32 i;

    Sce_camera_work.cmd_C0 = st19_event_camera;
    wp->script_A4          = st19_event_script;
    for (i = 0; i < 9; i++)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0   = 1;
            fx->kind_2    = 0x1B;
            fx->variant_3 = 0;
            fx->value_C   = i;
        }
    }
    for (i = 0; i < 12; i++)
    {
        fx = (STAGE_FX *)Open_EFFECT_WORK();
        if (fx != NULL)
        {
            fx->flags_0   = 1;
            fx->kind_2    = 0x1B;
            fx->variant_3 = 1;
            fx->value_C   = i;
        }
    }
    for (i = 0; i < 3; i++)
    {
        Sce_slot_open(&st19_event_slot_tbl[i]);
    }
}

void st19_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st19_event_run(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            if (Sound_fade_flags == 0 && Player_control_off(&Player_work) != 0)
            {
                pl->routine_0   = 3;
                pl->routine_1   = 1;
                pl->fixed_428.x = 0x230 << 16;
                pl->fixed_428.y = -1 << 16;
                pl->fixed_428.z = 0x17C << 16;
                pl->flags_bd |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_saved_y             = 0x400;
                pl->rot_saved_x             = 0;
                pl->rot_saved_z             = 0;
                pl->demo_seq_no             = 0x30;
                st19_event_weapon_save      = pl->weapon_right_no;
                st19_event_weapon_left_save = pl->weapon_left_no;
                pl->weapon_left_no          = 0;
                pl->weapon_right_no         = 0;
                Sce_light_add(0xF);
                Sce_camera_start(0, 0, 0);
                Obj_work_flag_change(0x56, 0x80);
                MojiTaskKill();
                wp->routine_4++;
            }
            break;
        case 1:
            Sce_file_read(0xB6, 1, 1);
            wp->routine_4++;
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x20010014);
                wp->routine_4++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 5;
                wp->routine_4++;
            }
            break;
        case 4:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 5:
            Fade_start(5);
            pl->flags_0 |= 2;
            wp->routine_4++;
            // fall through
        case 6:
            st19_event_init(wp);
            wp->routine_4++;
            // fall through
        case 7:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(0xB);
                wp->routine_4 = 10;
            }
            // fall through
        case 10:
            st19_event_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                Room_entry_mode     = 2;
                Room_entry_stage    = 0x19;
                Room_entry_room     = 3;
                Room_entry_dest_x   = 0;
                Room_entry_dest_y   = 0;
                Room_entry_dest_z   = 0;
                Room_entry_rot      = 0;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xFF;
                Room_entry_fade_in  = 2;
                wp->flags_0         = 0;
                pl->fixed_428.x     = 0x104 << 16;
                pl->fixed_428.y     = -1 << 16;
                pl->fixed_428.z     = 0x17C << 16;
                pl->weapon_right_no = st19_event_weapon_save;
                pl->weapon_left_no  = st19_event_weapon_left_save;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->rot_saved_x = 0;
                pl->rot_saved_z = 0;
                pl->rot_saved_y = 0;
                Obj_work_flag_change(0x56, 0x80);
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
            }
            break;
    }
}

void st19_w5a4_09_0c_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    st19_w5a4_09_0c_pose_tbl[wp->routine_1](wp);
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
    st19_w5a4_09_0c_face_update(wp, face);
}

void st19_w5a4_09_0c_pose_0(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        wp->rotation.x     = 0;
        wp->rotation.y     = 0;
        wp->rotation.z     = 0;
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x42100200;
        wp->flags_0 |= 2;
        Model_work_init(wp, &wp->variant_3);
        EM_Char_Set(wp, 2, 0);
        st19_w5a4_09_0c_face_set(wp, face, 0);
        wp->u_C.b.byte_D = 0;
        wp->u_E.b.byte_E++;
        wp->routine_1++;
        wp->routine_2++;
    }
}

void st19_w5a4_09_0c_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0x5A:
            st19_w5a4_09_0c_face_set(wp, face, 1);
            wp->u_E.b.byte_E = 0;
            break;
        case 0x9B:
            EM_Char_Set(wp, 3, 0);
            break;
    }
    if (wp->u_E.b.byte_E != 0)
    {
        wp->position.z -= 3;
    }
}

void st19_w5a4_09_0c_pose_2(ST19_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        st19_w5a4_09_0c_face_set(wp, face, 4);
        wp->part_100[2].mesh_0 = 0x13;
        wp->position.x         = -100;
        wp->position.z         = 100;
        wp->rotation.y         = 0x400;
        wp->u_C.b.byte_D       = 0;
        wp->routine_2++;
    }
    if (STAGE_SCENE_WORD(0x10) == 10)
    {
        st19_w5a4_09_0c_face_set(wp, face, 8);
    }
    if (STAGE_SCENE_WORD(0x10) == 0x16)
    {
        st19_w5a4_09_0c_face_set(wp, face, 7);
    }
}

void st19_w5a4_09_0c_pose_3(ST19_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->part_100[2].mesh_0 = 4;
        st19_w5a4_09_0c_face_set(wp, face, 7);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (STAGE_SCENE_WORD(0x10) == 10)
    {
        st19_w5a4_09_0c_face_set(wp, face, 8);
    }
}

void st19_w5a4_09_0c_pose_4(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 5:
        case 0x28:
            st19_w5a4_09_0c_face_set(wp, face, 0xB);
            break;
        case 0x14:
            st19_w5a4_09_0c_face_set(wp, face, 0xC);
            break;
        case 0x5A:
            st19_w5a4_09_0c_face_set(wp, face, 0xD);
            break;
        case 0x69:
            st19_w5a4_09_0c_face_set(wp, face, 0xE);
            break;
    }
}

void st19_w5a4_09_0c_pose_5(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 10:
        case 0x1E:
            st19_w5a4_09_0c_face_set(wp, face, 0xF);
            break;
    }
}

void st19_w5a4_09_0c_pose_6(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 1:
        case 0x1E:
        case 0x32:
        case 0x50:
            st19_w5a4_09_0c_face_set(wp, face, 0x11);
            break;
    }
}

void st19_w5a4_09_0c_pose_7(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        st19_w5a4_09_0c_face_set(wp, face, 0x12);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (STAGE_SCENE_WORD(0x10) == 5)
    {
        st19_w5a4_09_0c_face_set(wp, face, 0x13);
    }
    if (STAGE_SCENE_WORD(0x10) == 0x3C)
    {
        st19_w5a4_09_0c_face_set(wp, face, 0x12);
    }
}

void st19_w5a4_09_0c_pose_8(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        st19_w5a4_09_0c_face_set(wp, face, 0x14);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0x1E:
            st19_w5a4_09_0c_face_set(wp, face, 0x15);
            break;
        case 0x87:
            st19_w5a4_09_0c_face_set(wp, face, 0x16);
            break;
        case 0x8C:
        case 0x96:
            st19_w5a4_09_0c_face_set(wp, face, 0x17);
            break;
    }
}

void st19_w5a4_09_0c_pose_9(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->position.z   = 0x12C;
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
}

void st19_w5a4_09_0c_pose_10(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 9, 0);
        st19_w5a4_09_0c_face_set(wp, face, 0x18);
        wp->position.z   = 100;
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 10:
        case 0x69:
            st19_w5a4_09_0c_face_set(wp, face, 0x19);
            break;
        case 0x50:
            st19_w5a4_09_0c_face_set(wp, face, 0x1A);
            break;
        case 0xAA:
            st19_w5a4_09_0c_face_set(wp, face, 0x18);
            break;
    }
}

void st19_w5a4_09_0c_pose_11(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 10:
            EM_Char_Set(wp, 10, 0);
            st19_w5a4_09_0c_face_set(wp, face, 0x19);
            break;
        case 0x69:
            st19_w5a4_09_0c_face_set(wp, face, 0x18);
            break;
    }
}

void st19_w5a4_09_0c_pose_12(ST19_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0x9B:
            EM_Char_Set(wp, 0xB, 0);
            wp->part_100[5].mesh_0 = 0x14;
            st19_w5a4_09_0c_face_set(wp, face, 0x1B);
            wp->u_C.b.byte_D = 0;
            break;
        case 0xAA:
            st19_w5a4_09_0c_face_set(wp, face, 0x1C);
            break;
        case 0xC8:
            st19_w5a4_09_0c_face_set(wp, face, 0x1D);
            break;
    }
}

void st19_w5a4_09_0c_pose_13(ST19_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->face;
    if (wp->routine_2 == 0)
    {
        wp->position.x = 0x3C;
        wp->position.y = 0;
        wp->position.z = 0x96;
        wp->rotation.y = 0;
        EM_Char_Set(wp, 1, 0);
        wp->part_100[5].mesh_0 = 7;
        st19_w5a4_09_0c_face_set(wp, face, 0x1F);
        wp->u_C.b.byte_D = 0;
        wp->u_E.b.byte_E++;
        wp->routine_2++;
    }
    if (wp->u_E.b.byte_E != 0)
    {
        wp->position.z -= 8;
    }
}

void st19_w5a4_09_0c_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st19_w5a4_09_0c_face_eyes_tbl[index];
    face->mouth_10 = st19_w5a4_09_0c_face_mouth_tbl[index];
}

void st19_w5a4_09_0c_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->eyes_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->eyes_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(face->shape_0, 0x33, 0x37, 5));
    }
    face->prev_2 = face->shape_0;
    if (face->mouth_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->mouth_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->mouth_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(face->shape_6, 0x33, 0x37, 5));
    }
    face->prev_8 = face->shape_6;
}

void st19_w5a4_09_42_action_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->rotation.y = -0x600;
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    Model_key_unpack(wp);
    EM_World_Pos_Calc(wp);
}

void st19_w5a4_09_42_action_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st19_w5a4_09_42_action_2(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x5A;
            wp->position.y = -0x23;
            wp->position.z = 0x154;
            wp->rotation.y = -0x1C0;
            EM_Char_Set(wp, 2, 0);
            wp->routine_2++;
        case 1:
            Model_key_unpack(wp);
            EM_World_Pos_Calc(wp);
            return;
        case 2:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_3(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x1E;
            wp->position.y = -1;
            wp->position.z = 0x122;
            wp->rotation.y = -0x200;
            EM_Char_Set(wp, 3, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_4(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x1E;
            wp->position.y = -1;
            wp->position.z = 0x122;
            wp->rotation.y = -0x3C0;
            EM_Char_Set(wp, 4, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_5(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x1E;
            wp->position.y = -1;
            wp->position.z = 0x122;
            wp->rotation.y = 0x400;
            EM_Char_Set(wp, 5, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_6(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x1E;
            wp->position.y = -1;
            wp->position.z = 0x122;
            EM_Char_Set(wp, 6, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x -= 2;
            return;
    }
}

void st19_w5a4_09_42_action_7(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x4B0;
            EM_Char_Move(wp);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x--;
            return;
    }
}

void st19_w5a4_09_42_action_8(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 7, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_9(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 8, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_10(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 9, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_action_11(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0xA5A;
            wp->rotation.y = 0x4FC;
            wp->position.z = 0x15E;
            EM_Char_Set(wp, 0xAU, 0);
            wp->routine_2 = 2;
            return;
        case 1:
            EM_Char_Set(wp, 0xBU, 0);
            wp->routine_2 = 3;
            return;
        case 2:
            Model_key_unpack(wp);
            EM_World_Pos_Calc(wp);
            return;
        case 3:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_09_42_main(STAGE_OBJ *wp)
{
    st19_w5a4_09_42_action_tbl[wp->routine_1](wp);
}
