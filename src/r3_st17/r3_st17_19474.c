#include "common.h"
#include "st17.h"

void st17_event_36_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *obj;
    sint32 mask;

    switch (wp->routine_6)
    {
        case 0:
            mask = ~2; // one register for both clears (retail ands with -3)
            Player_work.flags_0 &= mask;
            wp->child_24->flags_0 &= mask;
            wp->child_24->routine_0++;
            obj                     = wp->child_28;
            obj->position.x         = -0x1000;
            obj->position.y         = -0x2800;
            obj->position.z         = 0x400;
            obj->position_fixed.v.x = -0x10000000;
            obj->position_fixed.v.y = -0x28000000;
            obj->position_fixed.v.z = 0x04000000;
            wp->routine_6++;
            break;
        case 1:
            if (wp->frame_10 == 80)
            {
                wp->work_A |= 0x80;
                Fade_start(0xE);
                wp->routine_5 = 2;
                wp->routine_6++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(4, 0x80);
                wp->child_28 = NULL;
                wp->routine_6++;
            }
            break;
        case 3:
            if (wp->frame_10 >= 180)
            {
                wp->routine_6++;
            }
            break;
        case 4:
            Cd_read_comb(0xB1);
            wp->routine_6++;
            break;
        case 5:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x20010007);
                wp->routine_6++;
            }
            break;
        case 6:
            if (Sce_cd_reading() != 0)
            {
                wp->routine_6 = 0;
                Fade_start(7);
                Sce_script_next();
            }
            break;
    }
}

void st17_event_36_script_1_step_6(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            Sce_slot_open(st17_event_36_slots_3);
            wp->routine_6++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                wp->routine_5 = 3;
                wp->work_A &= 0x7F;
            }
            break;
        case 2: // empty, but it shapes the compare chain
            break;
    }
}

void st17_event_36_script_1_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 &= 0xFD;
        Sce_slot_open(st17_event_36_slots_4);
        st17_event_36_entry_set(Room_entry, 0);
    }
}

void st17_event_36_script_1_step_8(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Sce_slot_open(st17_event_36_slot_8);
    }
}

void st17_event_36_script_1_step_9(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Sce_slot_open(st17_event_36_slot_9);
    }
}

void st17_script_nop_19770(void)
{
}

void st17_event_36_script_1_step_11(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_2C);
        wp->child_2C = NULL;
        Close_WORK_5A4(wp->child_30);
        wp->child_30 = NULL;
        Close_WORK_5A4(wp->child_34);
        child                     = wp->child_28;
        wp->child_34              = NULL;
        child->position.y         = -0x100;
        child->position.x         = 0;
        child->position.z         = 0;
        child->position_fixed.v.x = 0;
        child->position_fixed.v.y = -0x1000000;
        child->position_fixed.v.z = 0;
        child->flags_0 |= 2;
        st17_event_36_entry_set(Room_entry, 3);
    }
    if (wp->frame_10 == 0xC8)
    {
        wp->work_A |= 0x80;
        Fade_start(0xA);
    }
}

// Sets the room-entry request (Room_entry): stage 0x17, room `mode`, at the player's position.
void st17_event_36_entry_set(void *camera, uint8 mode)
{
    Room_entry_room     = mode;
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x17;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
    Room_entry_dest_x   = STAGE_PL_S16(0x438);
    Room_entry_dest_y   = STAGE_PL_S16(0x43A);
    Room_entry_dest_z   = STAGE_PL_S16(0x43C);
    Room_entry_rot      = STAGE_PL_S16(0x442);
}

void st17_event_37_face_eyes_set(sint32 index)
{
    st17_event_37_face.shape_0 = st17_event_37_face.prev_1 = st17_event_37_face.index_2 = 0;
    st17_event_37_face.eyes_8 = st17_event_37_face_eyes_tbl[index];
}

void st17_event_37_face_mouth_set(sint32 index)
{
    st17_event_37_face.shape_3 = st17_event_37_face.prev_4 = st17_event_37_face.index_5 = 0;
    st17_event_37_face.mouth_C = st17_event_37_face_mouth_tbl[index];
}

void st17_event_37_face_update(void)
{
    ST17_PL_FACE *pl;
    ST17_FACE2 *face;

    pl   = (ST17_PL_FACE *)&Player_work;
    face = &st17_event_37_face;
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

void st17_event_37_entry_set(uint8 value)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x17;
    Room_entry_room     = value;
    Room_entry_dest_x   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_z   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

// Draws a translucent full-screen rectangle whose red flickers with the frame count.
void st17_event_37_flash(void)
{
    ST17_TILE *tile;
    DR_MODE *mode;

    tile = (ST17_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    if (ST17_FRAME & 0x10)
    {
        if (ST17_FRAME & 7)
        {
            tile->r0 = 0;
        }
        else
        {
            tile->r0 = 100;
        }
    }
    else if (ST17_FRAME & 3)
    {
        tile->r0 = 0;
    }
    else
    {
        tile->r0 = 100;
    }
    tile->g0 = 100;
    tile->b0 = 100;
    tile->code |= 2;
    mode = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(mode, 0, 0, 0x4F, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st17_script_nop_19bd4(void)
{
}

void st17_event_37_script_1_step_1(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            st17_event_37_entry_set(0);
            wp->child_24->flags_0 &= ~2;
            wp->child_24->routine_0++;
            Sce_slot_open(st17_event_37_slots_1);
            Obj_work_flag_change(0x60, 0x80);
            break;
        case 1:
            st17_smoke_column_open(&st17_event_37_smoke_pos_1[0], 4, 1, 0x14, -3, 0);
            st17_smoke_column_open(&st17_event_37_smoke_pos_1[1], 5, 2, 0x14, -4, 0);
            st17_smoke_column_open(&st17_event_37_smoke_pos_1[2], 0xA, 3, 0x14, -6, 0);
            break;
        case 21:
        case 31:
            wp->child_28->routine_0++;
            break;
    }
    st17_event_37_flash();
}

void st17_event_37_script_1_step_2(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            Close_WORK_5A4(wp->child_28);
            Sce_slot_open(st17_event_37_slots_2);
            Obj_work_flag_change(0x60, 0x80);
            break;
        case 1:
            st17_smoke_column_open(&st17_event_37_smoke_pos_2[0], 0xA, 3, 0x14, -5, 0);
            st17_smoke_column_open(&st17_event_37_smoke_pos_2[1], 5, 1, 0x14, -6, 0);
            break;
        case 2: // empty, but it shapes the compare chain
            break;
    }
    st17_event_37_flash();
}

void st17_event_37_script_1_step_3(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            Close_WORK_5A4(wp->child_2C);
            Sce_slot_open(st17_event_37_slots_3);
            Obj_work_flag_change(0x60, 0x80);
            break;
        case 1:
            st17_smoke_column_open(st17_event_37_smoke_pos_3, 0xA, 3, 0x14, -5, 0);
            break;
        case 20:
            wp->child_30->routine_0++;
            break;
    }
    st17_event_37_flash();
}

void st17_event_37_script_1_step_4(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            Close_WORK_5A4(wp->child_30);
            st17_event_37_entry_set(3);
            wp->child_24->flags_0 |= 2;
            wp->child_24->routine_0++;
            Obj_work_flag_change(0x60, 0x80);
            wp->routine_6++;
            break;
        case 1:
            if (wp->frame_10 == 170)
            {
                st17_event_37_skip |= 0x80;
                Fade_start(0xF);
                wp->routine_6++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Close_WORK_5A4(wp->child_24);
                wp->work_A = 30;
                wp->routine_6++;
            }
            break;
        case 3:
            if (wp->work_A != 0)
            {
                wp->work_A--;
            }
            else
            {
                Sce_slot_open(&st17_event_37_slots_4[0]);
                Sce_slot_open(&st17_event_37_slots_4[1]);
                Fade_start(7);
                wp->routine_6 = 0;
                Sce_script_next();
            }
            break;
    }
}

void st17_event_37_script_1_step_5(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_FX *fx;
    sint32 i;

    switch (wp->routine_6)
    {
        case 0:
            pl                   = &Player_work;
            STAGE_PL.routine_0   = 3;
            STAGE_PL.routine_1   = 1;
            STAGE_PL.pos_438.x   = 0xA40;
            STAGE_PL.pos_438.y   = -0x186B;
            STAGE_PL.pos_438.z   = -0xB3C;
            STAGE_PL.fixed_428.x = 0x0A400000;
            STAGE_PL.fixed_428.y = 0xE7950000;
            STAGE_PL.fixed_428.z = 0xF4C40000;
            STAGE_PL.rot_saved_y = 0x800;
            STAGE_PL.rot_saved_x = 0;
            STAGE_PL.rot_saved_z = 0;
            STAGE_PL.demo_seq_no = 0x84;
            STAGE_PL.ride_flag   = 1;
            STAGE_PL.air_flag    = 0;
            pl->flags_0 |= 3;
            STAGE_PL.flags_bd |= 0x10;
            STAGE_PL.ride_obj    = wp->child_28;
            STAGE_PL_BYTE(0x170) = 0;
            st17_event_37_face_eyes_set(0);
            st17_event_37_face_mouth_set(0);
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0 = 1;
                fx->kind_2  = 0x12;
            }
            for (i = 0; i < 9; i++)
            {
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0 = 1;
                    fx->kind_2  = 0x16;
                    fx->value_C = i;
                }
            }
            wp->routine_6++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                st17_event_37_skip &= ~0x80;
                wp->routine_6++;
            }
            break;
        case 2:
            break;
    }
    st17_event_37_face_update();
}

void st17_event_37_script_1_step_6(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            wp->child_28->routine_0++;
            wp->child_2C->routine_0++;
            break;
        case 10:
            st17_event_37_face_eyes_set(3);
            break;
        case 30:
            wp->child_2C->routine_0++;
            break;
        case 160:
            STAGE_PL_BYTE(0x448) = 0x83;
            st17_event_37_face_eyes_set(1);
            st17_event_37_face_mouth_set(1);
            break;
        case 210:
            st17_event_37_face_eyes_set(2);
            st17_event_37_face_mouth_set(2);
            break;
    }
    st17_event_37_face_update();
}

void st17_script_nop_1a2f4(void)
{
}

void st17_event_37_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            pl->flags_0 &= ~2;
            st17_event_37_weapon_save = STAGE_PL_BYTE(0x170);
            STAGE_PL_BYTE(0x170)      = 0;
            Obj_work_flag_change(0x7E, 0x80);
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st17_event_37_camera_0;
            wp->script_A4          = st17_event_37_script_0;
            wp->timer_C            = 0;
            Sce_slot_open(st17_event_37_slots_0);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                Fade_start(1);
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                st17_event_37_skip = 0;
                Cd_xa_play_id(0x20010005);
                wp->routine_5 = 0;
                wp->routine_6 = 0;
                wp->routine_7 = 0;
                wp->routine_4++;
            }
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st17_event_37_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_script_exec();
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st17_event_37_camera_1;
                wp->script_A4          = st17_event_37_script_1;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->cut_no_8 != 0xFF)
            {
                if (Sce_skip_check() != 0 && !(st17_event_37_skip & 0x80))
                {
                    st17_event_37_skip = 1;
                    wp->routine_5      = 0;
                    wp->routine_4++;
                }
                wp->script_A4[1](wp);
            }
            else
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            break;
    }
    Sce_script_update();
}

void st17_event_37_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    switch (wp->routine_5)
    {
        case 0:
            Cd_subcmd(0, 1, 0);
            wp->routine_5++;
            break;
        case 1:
            Room_entry_mode     = 1;
            Room_entry_stage    = 0x1B;
            Room_entry_room     = 8;
            Room_entry_dest_x   = 0x70;
            Room_entry_dest_y   = -1;
            Room_entry_dest_z   = 0xD8;
            Room_entry_rot      = 0xC00;
            Room_entry_fade_out = 0xA;
            Room_entry_flags    = 0;
            Room_entry_fade_in  = 2;
            wp->routine_5++;
            break;
        case 2:
            if (Room_entry_mode_A[0] == 2)
            {
                Draw_dist_far();
                pl = &Player_work;
                Player_control_on(pl);
                STAGE_PL_BYTE(0x168) = 0;
                STAGE_PL_BYTE(0x169) = 0;
                Camera_work.mode_4   = 1;
                pl->flags_0 |= 3;
                STAGE_PL_BYTE(0x170) = st17_event_37_weapon_save;
                Camera_reset();
                Room_entry_mode_A[0]++;
                Sce_no_advance();
                Sce_flag_on(0x2A);
                wp->flags_0 = 0;
            }
            break;
    }
}

void st17_event_37_run(STAGE_ROOM *wp)
{
    st17_event_37_tbl[wp->routine_4](wp);
}
