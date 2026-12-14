#include "common.h"
#include "st0e.h"

void st0e_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st0e_em_kind_tbl;
    STAGE_TABLE_5A4 = st0e_w5a4_kind_tbl;
    STAGE_TABLE_10C = st0e_shl_kind_tbl;
    STAGE_TABLE_48  = st0e_w48_kind_tbl;
    STAGE_TABLE_24  = st0e_eve_kind_tbl;
    STAGE_TABLE_50  = st0e_w50_kind_tbl;
}

#ifdef __wasm32__
void st0e_room_reset(void);
#endif

// Sets up the current room: map, spawns.
void st0e_room_init(void)
{
    void *spawn;

    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->cells = STAGE_MAP_TBL[Game_work.value_51].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_PL_BYTE(0x44E)      = 1;
    if (STAGE_GAME.value_78 != 0 && !Sce_flag_test(0x1E))
    {
        STAGE_GAME.value_79 = 0xC;
        STAGE_GAME.value_7A = 0;
    }
    spawn                     = st0e_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st0e_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st0e_room_shade_tbl[st0e_room_shade_idx[Game_work.value_51]],
                 st0e_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(st0e_room_automap_tbl[Game_work.value_51]);
    st0e_room_reset();
}

// Resets the room script's routines.
void st0e_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st0e_room_script(void)
{
    st0e_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
}

void st0e_room0_script_3(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            STAGE_GAME.value_194 = 0;
            wp->routine_4        = 1;
            break;
        case 1:
            if (!Sce_flag_test(0x43))
            {
                Sce_exit_lock(3, 1, 0);
                wp->routine_4 = 2;
            }
            else
            {
                wp->routine_4 = 3;
            }
            break;
        case 2:
            if (Sce_flag_test(0x43))
            {
                Sce_exit_lock(3, 0, 0);
                wp->routine_4 = 3;
            }
            break;
        case 3:
            if (Sce_flag_test(0x1E))
            {
                Sce_event_start(0x19);
                wp->routine_4 = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

void st0e_room1_script_3(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st0e_room2_script_3(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st0e_room0_script_4(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st0e_room1_script_4(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st0e_room2_script_4(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st0e_event_19_run(STAGE_ROOM *wp)
{
    st0e_event_19_tbl[wp->routine_4](wp);
}

void st0e_event_19_step_0(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Sound_fade_start(0x10);
                wp->routine_5++;
            }
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                Player_work.flags_0 &= ~3;
                Obj_work_flag_change(0x56, 5);
                Obj_work_flag_change(0x28, 0x80);
                Sce_camera_start(0, 0, 0);
                wp->reserved09[1] = 2;
                // A plain (non-struct) store: retail keeps it before Sce_camera_work.cmd_C0's.
                *(uint32 *)&wp->timer_C = 0;
                Sce_camera_work.cmd_C0  = st0e_event_19_camera_0;
                wp->tbl_A4              = st0e_event_19_script_0;
                Sce_slot_open(&st0e_event_19_slots[0]);
                Sce_slot_open(&st0e_event_19_slots[1]);
                Sce_camera_script_exec();
                Sce_script_update();
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                wp->routine_5++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 3:
            Cd_xa_play_id(0x20000016);
            Fade_start(1);
            Sce_camera_script_exec();
            Sce_script_update();
            wp->routine_5++;
            break;
        case 4:
            if (Sce_cd_reading() != 0 && Fade_busy == 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0e_event_19_camera_1;
                wp->tbl_A4             = st0e_event_19_script_1;
                wp->routine_5          = 0;
                wp->reserved09[1] &= 3;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            Sce_script_update();
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->reserved09[1] |= 1;
    }
}

void st0e_event_19_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 == 0xFF)
    {
        Fade_start(20);
        wp->routine_5 = 0;
        wp->routine_4++;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if (wp->reserved09[1] == 3)
        {
            wp->child_28->routine_0 = 2;
            Fade_start(8);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
        else if (Sce_skip_check())
        {
            if (wp->reserved09[1] & 2)
            {
                wp->child_28->routine_0 = 2;
            }
            Fade_start(8);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0e_event_19_step_2(STAGE_ROOM *wp)
{
    if (Fade_busy == 0)
    {
        switch (wp->routine_5)
        {
            case 0:
                Close_WORK_5A4(wp->child_24);
                wp->routine_5++;
                break;
            case 1:
                Cd_subcmd(0, 1, 0);
                Draw_dist_far();
                Camera_work.mode_4 = 1;
                Camera_reset();
                Player_control_on(&Player_work);
                Player_work.flags_0 |= 3;
                wp->routine_5++;
                break;
            case 2:
                Obj_work_flag_change(0x56, 0xA);
                Sce_flag_on(0x528);
                Sce_light_add(0xD);
                Sce_no_advance();
                Sound_fade_start(0x20);
                wp->flags_0 = 0;
                Fade_start(2);
                break;
        }
    }
    if (wp->reserved09[1] != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st0e_event_19_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    switch (wp->frame_10)
    {
        case 5:
            child            = wp->child_24;
            child->routine_1 = 1;
            child->routine_2 = 0;
            break;
        case 0x43:
            child            = wp->child_24;
            child->routine_1 = 2;
            child->routine_2 = 0;
            break;
        case 0x8D:
            child            = wp->child_24;
            child->routine_1 = 3;
            child->routine_2 = 0;
            break;
        case 0xCD:
            wp->reserved09[1] &= 1;
            wp->child_28->routine_0 = 2;
            break;
        case 0x9:
        case 0x19:
        case 0x29:
        case 0x39:
        case 0x48:
        case 0x55:
            child = wp->child_24;
            Sound_call2(0x90, &child->position);
            break;
    }
}

void st0e_script_nop(void)
{
}

void st0e_event_19_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0x1E)
    {
        child            = wp->child_24;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st0e_event_19_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 5;
        child->routine_2 = 0;
        child->u_C.b.byte_D++;
    }
    if (wp->frame_10 == 0x32)
    {
        child               = wp->child_24;
        child->u_C.b.byte_D = 0;
    }
}

void st0e_w5a4_05_06_move(ST0E_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    st0e_w5a4_05_06_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        EM_Char_Move(wp);
    }
    st0e_face_update((STAGE_OBJ *)wp, face);
}

void st0e_w5a4_05_06_pose_0(ST0E_TALKER *wp)
{
    STAGE_FACE16 *face;
    uint32 i;

    face = &wp->face_500;
    wp->flags_0 |= 2;
    wp->rotation.x = 0;
    if (wp->variant_3 == 0)
    {
        wp->rotation.y = 0xC00;
    }
    else
    {
        wp->rotation.y = 0x800;
    }
    wp->scale.words[0] = 0x02000200;
    wp->rotation.z     = 0;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0;
    for (i = 0; i < 24; i++)
    {
        wp->pal[i].color = 0x4210;
    }
    wp->pal[21].color |= 0x8000;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 0, 0);
    st0e_face_set(wp, face, 0);
    wp->part_100[2].value_3  = 0;
    wp->part_100[5].value_3  = 0;
    wp->part_100[16].value_3 = -1;
    wp->part_100[17].value_3 = -1;
    wp->part_100[18].value_3 = -1;
    wp->part_100[19].value_3 = -1;
    wp->routine_2            = 0;
    wp->value_D++;
}

void st0e_w5a4_05_06_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->u_C.b.byte_D = 0;
        wp->routine_2++;
    }
    if (wp->variant_3 == 0)
    {
        wp->position.x += 3;
    }
    else
    {
        wp->position.z += 3;
    }
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
}

void st0e_w5a4_05_06_pose_2(ST0E_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        wp->routine_2++;
    }
    if (Scene_work.value_10 == 0x4B)
    {
        st0e_face_set(wp, face, 1);
    }
}

void st0e_w5a4_05_06_pose_3(ST0E_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->part_100[2].value_3  = -1;
        wp->part_100[5].value_3  = -1;
        wp->part_100[16].value_3 = 0;
        wp->part_100[17].value_3 = 0;
        wp->routine_2++;
    }
    switch (Scene_work.value_10)
    {
        case 0xBF:
            st0e_face_set(wp, face, 2);
            break;
        case 0xC9:
            st0e_face_set(wp, face, 3);
            break;
        case 0xCD:
            st0e_face_set(wp, face, 4);
            wp->part_100[18].value_3 = 0;
            wp->part_100[19].value_3 = 0;
            break;
    }
}

void st0e_w5a4_05_06_pose_4(ST0E_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x12, 0);
        st0e_face_set(wp, face, 5);
        wp->routine_2++;
    }
}

void st0e_w5a4_05_06_pose_5(ST0E_TALKER *wp)
{
    STAGE_SCENE_WORK *scene;
    STAGE_FACE16 *face;

    scene = &Scene_work;
    face  = &wp->face_500;
    if (wp->routine_2 == 0)
    {
        if (wp->variant_3 == 0)
        {
            wp->rotation.y = 0x100;
        }
        else
        {
            wp->rotation.y = 0x400;
        }
        EM_Char_Set(wp, 0x14, 0);
        wp->part_100[5].value_3  = 0;
        wp->part_100[2].value_3  = 0;
        wp->part_100[18].value_3 = -1;
        wp->part_100[17].value_3 = -1;
        wp->part_100[16].value_3 = -1;
        wp->part_100[19].value_3 = -1;
        st0e_face_set(wp, face, 8);
        wp->routine_2++;
    }
    switch (scene->value_10)
    {
        case 0x1E:
        case 0xA0:
            st0e_face_set(wp, face, 6);
            break;
        case 0x46:
        case 0x7C:
            st0e_face_set(wp, face, 7);
            break;
        case 0x5A:
        case 0x8C:
            st0e_face_set(wp, face, 8);
            break;
    }
}

void st0e_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->mouth_C               = D_8011024C[index];
    face->eyes_10               = D_80110270[index];
}

void st0e_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
{
    if (face->mouth_C[face->index_4 + 1] != 0x3FFF)
    {
        if (face->mouth_C[face->index_4 + 1] == 0x7FFF)
        {
            face->index_4 = 0;
        }
        else
        {
            face->index_4++;
        }
    }
    face->shape_0 = face->mouth_C[face->index_4];
    if (face->shape_0 != face->prev_2)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_0, 0x2A, 0x33, 6));
    }
    face->prev_2 = face->shape_0;
    if (face->eyes_10[face->index_A + 1] != 0x3FFF)
    {
        if (face->eyes_10[face->index_A + 1] == 0x7FFF)
        {
            face->index_A = 0;
        }
        else
        {
            face->index_A++;
        }
    }
    face->shape_6 = face->eyes_10[face->index_A];
    if (face->shape_6 != face->prev_8)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_6, 0x2A, 0x33, 6));
    }
    face->prev_8 = face->shape_6;
}
