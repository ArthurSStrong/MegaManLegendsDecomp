#include "common.h"
#include "st15.h"

// Installs the stage's slot routine tables.
void st15_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st15_em_kind_tbl;
    STAGE_TABLE_5A4 = st15_w5a4_kind_tbl;
    STAGE_TABLE_10C = st15_shl_kind_tbl;
    STAGE_TABLE_48  = st15_w48_kind_tbl;
    STAGE_TABLE_24  = st15_eve_kind_tbl;
    STAGE_TABLE_50  = st15_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st15_room_init(void)
{
    void *spawn;
    sint16 *cells;

    Map_layer_set(st15_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_PL_BYTE(0x44E)      = 0;
    spawn                     = st15_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st15_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st15_room_shade_tbl[st15_room_shade_idx[Game_work.area_no]],
                 st15_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st15_room_reset();
}

// Resets the room script's routines.
void st15_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st15_room_script(void)
{
    st15_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st15_room0_script_11(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x4A);
        wp->routine_4++;
    }
}

void st15_script_nop(void)
{
}

// Sets the room-entry request (Room_entry): this stage's room `mode`, at the origin.
void st15_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x15;
    Room_entry_room     = mode;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st15_event_script_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st15_entry_set(1);
        child = wp->child_34;
        child->flags_0 |= 2;
        child = wp->child_2C;
        child->flags_0 |= 2;
        child = wp->child_38;
        child->flags_0 |= 2;
    }
}

void st15_event_script_step_1(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;
    STAGE_WORK *object;

    if (wp->frame_10 == 0)
    {
        st15_entry_set(0);
        child = wp->child_34;
        child->flags_0 &= ~2;
        child = wp->child_2C;
        child->flags_0 &= ~2;
        child            = wp->child_38;
        child->routine_1 = 1;
        child->flags_0 &= ~2;
        object                     = wp->child_24;
        object->position_fixed.v.x = 0xFF380000;
        object->routine_1          = 0;
        object->routine_2          = 0;
        object->position_fixed.v.z = 0xFF9C0000;
        object->flags_0 |= 2;
        object = wp->child_28;
        object->flags_0 |= 2;
        child = wp->child_30;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x96)
    {
        object            = wp->child_24;
        object->routine_1 = 1;
        object->routine_2 = 0;
    }
}

void st15_event_script_step_2(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;
    STAGE_WORK *other;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 0;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0xD2)
    {
        other            = wp->child_30;
        other->routine_1 = 0;
        other->routine_2 = 0;
        other->value_110 = 9;
    }
}

void st15_event_script_step_3(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
    if (wp->frame_10 == 0x29)
    {
        child            = wp->child_24;
        child->routine_1 = 3;
        child->routine_2 = 0;
    }
}

void st15_event_script_step_4(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 4;
        child->routine_2 = 0;
    }
}

void st15_event_script_step_5(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st15_entry_set(1);
        child = wp->child_24;
        child->flags_0 &= ~2;
        child = wp->child_28;
        child->flags_0 &= ~2;
        child = wp->child_30;
        child->flags_0 &= ~2;
        child = wp->child_34;
        child->flags_0 |= 2;
        child = wp->child_2C;
        child->flags_0 |= 2;
    }
}

void st15_event_script_step_6(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st15_entry_set(0);
        child            = wp->child_24;
        child->routine_1 = 5;
        child->routine_2 = 0;
        child->rot_y_56  = 0xA28;
        child->flags_0 |= 2;
        child = wp->child_28;
        child->flags_0 |= 2;
        child = wp->child_30;
        child->flags_0 |= 2;
        child = wp->child_34;
        child->flags_0 &= ~2;
        child = wp->child_2C;
        child->flags_0 &= ~2;
    }
    if (wp->frame_10 == 0x46)
    {
        child            = wp->child_24;
        child->routine_1 = 6;
        child->routine_2 = 0;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0x73)
    {
        child            = wp->child_24;
        child->routine_1 = 7;
        child->routine_2 = 0;
        child->flags_0 |= 2;
    }
    if (wp->frame_10 == 0xAA)
    {
        child            = wp->child_24;
        child->routine_1 = 8;
        child->routine_2 = 0;
        child->flags_0 |= 2;
    }
}

void st15_event_script_step_7(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child->value_D   = 1;
        child            = wp->child_30;
        child->flags_0 &= 0xFD;
    }
    if (wp->frame_10 == 0xA)
    {
        child          = wp->child_28;
        child->value_D = 0;
    }
}

void st15_event_script_step_8(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_28;
        child->routine_1 = 2;
        child->routine_2 = 0;
    }
}

void st15_event_script_step_9(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st15_entry_set(1);
        child = wp->child_24;
        child->flags_0 &= ~2;
        child = wp->child_28;
        child->flags_0 &= ~2;
        child = wp->child_30;
        child->flags_0 &= ~2;
        child = wp->child_34;
        child->flags_0 |= 2;
        child->routine_2++;
        child = wp->child_2C;
        child->flags_0 |= 2;
        child->routine_2++;
    }
    if (wp->frame_10 == 0x352)
    {
        Fade_start(0xB);
    }
}

void st15_event_script_step_10(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Map_layer_tbl[0].flags_0 &= 0xFC;
                Map_layer_tbl[1].flags_0 |= 3;
                Obj_work_flag_change(0x56, 0x80);
                Fade_start(2);
                wp->timer_C = 0;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->timer_C == 0x12C)
            {
                Fade_start(10);
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Map_layer_tbl[1].flags_0 &= 0xFC; // model 1's flags
                Map_layer_tbl[2].flags_0 |= 3;
                Fade_start(2);
                wp->timer_C = 0;
                wp->routine_5++;
                Clear_time_label_set();
                MojiTaskExec(0, Moji_mes_clear_time, -1);
            }
            break;
        case 3:
            if (wp->timer_C == 0x12C)
            {
                wp->routine_5++;
            }
            break;
        case 4:
            if (wp->timer_C == 0x5DC || (Joy1.pressed & 8))
            {
                Fade_start(11);
                wp->routine_5++;
            }
            break;
        case 5:
            if (Fade_busy == 0)
            {
                wp->routine_4++;
                MojiTaskKill();
            }
            break;
    }
    wp->timer_C++;
}

void st15_event_init(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(st15_event_script, st15_event_camera);
    for (i = 0; i < 7; i++)
    {
        Sce_slot_open(&st15_event_slot_tbl[i]);
    }
}

void st15_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st15_event_run(STAGE_ROOM_WORK *wp)
{
    STCOM_PL_WORK *pl;

    switch (wp->routine_4)
    {
        case 0:
            pl = &Player_work;
            if (Player_control_off(pl) != 0)
            {
                pl->flags_0 &= 0xFC;
                Cd_xa_play_id(0x2001000A);
                wp->routine_4++;
            }
            break;
        case 1:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 1;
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
            st15_event_init(wp);
            wp->routine_4++;
            // fall through
        case 4:
        case 5:
            st15_event_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 5 && Fade_busy == 0)
            {
                Cd_subcmd(0, 1, 0);
                wp->flags_0 = 0;
                Player_work.flags_0 |= 1;
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                *(uint32 *)&Code800133D8_work[0] = 0;
                STAGE_GAME_FLAGS_82 &= 0x7F;
                Thread_change(Title_task);
            }
            break;
    }
}

void st15_w5a4_09_lips_part0_show(STAGE_WORK *wp)
{
    st15_w5a4_09_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(st15_w5a4_09_eyes[0]->id, 0x33, 0x37, 5));
}

void st15_w5a4_09_lips_part1_show(STAGE_WORK *wp)
{
    st15_w5a4_09_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(st15_w5a4_09_mouth[0]->id, 0x33, 0x37, 5));
}

void st15_w5a4_09_lips_update(STAGE_WORK *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st15_w5a4_09_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st15_w5a4_09_eyes[0] += count;
            st15_w5a4_09_lips_part0_show(wp);
        }
        else if (++st15_w5a4_09_eyes_timer[0] == p->count)
        {
            st15_w5a4_09_eyes_S = p + 1;
            st15_w5a4_09_lips_part0_show(wp);
        }
    }
    p     = st15_w5a4_09_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st15_w5a4_09_mouth[0] += count;
            st15_w5a4_09_lips_part1_show(wp);
        }
        else if (++st15_w5a4_09_mouth_timer[0] == p->count)
        {
            st15_w5a4_09_mouth_S = p + 1;
            st15_w5a4_09_lips_part1_show(wp);
        }
    }
}

void st15_w5a4_09_lips_cue(STAGE_WORK *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st15_w5a4_09_lip_cues.cue_0->u.end != 0xFF &&
        st15_w5a4_09_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st15_w5a4_09_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st15_w5a4_09_eyes[0] = st15_w5a4_09_eyes_tbl[st15_w5a4_09_lip_cues.cue_0->index];
        st15_w5a4_09_lips_part0_show(wp);
        st15_w5a4_09_lip_cues.cue_0++;
    }
    if (st15_w5a4_09_lip_cues.cue_4->u.end != 0xFF &&
        st15_w5a4_09_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st15_w5a4_09_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st15_w5a4_09_mouth[0] = st15_w5a4_09_mouth_tbl[st15_w5a4_09_lip_cues.cue_4->index];
        st15_w5a4_09_lips_part1_show(wp);
        st15_w5a4_09_lip_cues.cue_4++;
    }
    st15_w5a4_09_lips_update(wp);
}

void st15_w5a4_09_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x42100200;
    st15_w5a4_09_lip_cues.cue_0 = st15_w5a4_09_eyes_cues;
    st15_w5a4_09_lip_cues.cue_4 = st15_w5a4_09_mouth_cues;
    wp->routine_0++;
}

void st15_actor_anim_1_1064(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_2_10b0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_3(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st15_w5a4_09_main(STAGE_WORK *wp)
{
    st15_w5a4_09_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st15_w5a4_09_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x09.
void st15_w5a4_09_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st15_w5a4_09_init(wp);
    }
    st15_w5a4_09_main(wp);
}

void st15_w5a4_0b_lips_part0_show(STAGE_WORK *wp)
{
    st15_w5a4_0b_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st15_w5a4_0b_eyes[0]->id, 0x2A, 0x40, 6));
}

void st15_w5a4_0b_lips_part1_show(STAGE_WORK *wp)
{
    st15_w5a4_0b_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st15_w5a4_0b_mouth[0]->id, 0x2A, 0x40, 6));
}

void st15_w5a4_0b_lips_update(STAGE_WORK *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st15_w5a4_0b_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st15_w5a4_0b_eyes[0] += count;
            st15_w5a4_0b_lips_part0_show(wp);
        }
        else if (++st15_w5a4_0b_eyes_timer[0] == p->count)
        {
            st15_w5a4_0b_eyes_S = p + 1;
            st15_w5a4_0b_lips_part0_show(wp);
        }
    }
    p     = st15_w5a4_0b_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st15_w5a4_0b_mouth[0] += count;
            st15_w5a4_0b_lips_part1_show(wp);
        }
        else if (++st15_w5a4_0b_mouth_timer[0] == p->count)
        {
            st15_w5a4_0b_mouth_S = p + 1;
            st15_w5a4_0b_lips_part1_show(wp);
        }
    }
}

void st15_w5a4_0b_lips_cue(STAGE_WORK *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st15_w5a4_0b_lip_cues.cue_0->u.end != 0xFF &&
        st15_w5a4_0b_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st15_w5a4_0b_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st15_w5a4_0b_eyes[0] = st15_w5a4_0b_eyes_tbl[st15_w5a4_0b_lip_cues.cue_0->index];
        st15_w5a4_0b_lips_part0_show(wp);
        st15_w5a4_0b_lip_cues.cue_0++;
    }
    if (st15_w5a4_0b_lip_cues.cue_4->u.end != 0xFF &&
        st15_w5a4_0b_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st15_w5a4_0b_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st15_w5a4_0b_mouth[0] = st15_w5a4_0b_eyes_tbl[st15_w5a4_0b_lip_cues.cue_4->index];
        st15_w5a4_0b_lips_part1_show(wp);
        st15_w5a4_0b_lip_cues.cue_4++;
    }
    st15_w5a4_0b_lips_update(wp);
}

void st15_w5a4_0b_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x42100200;
    st15_w5a4_0b_lip_cues.cue_0 = st15_w5a4_0b_cues;
    st15_w5a4_0b_lip_cues.cue_4 = st15_w5a4_0b_cues;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st15_actor_anim_1_15a0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_2_15ec(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st15_w5a4_0b_pose_2(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->timer_C = 0;
            EM_Char_Set(wp, 3, 0);
            wp->routine_2++;
            break;
        case 1:
            if (++wp->timer_C == 0x18)
            {
                wp->routine_2++;
            }
            Obj_pos_set(wp, 0x1A, 0, 0);
            break;
    }
}

void st15_actor_anim_4(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_5(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_6(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_7(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st15_w5a4_0b_pose_7(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 8, 0);
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 4)
            {
                EM_Char_Set(wp, 9, 0);
                wp->routine_2++;
            }
            break;
    }
}

void st15_w5a4_0b_pose_8(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0xA, 0);
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 0x1F)
            {
                EM_Char_Set(wp, 0xB, 0);
                wp->routine_2++;
            }
            break;
    }
}

void st15_w5a4_0b_main(STAGE_WORK *wp)
{
    st15_w5a4_0b_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st15_w5a4_0b_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x0B.
void st15_w5a4_0b_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st15_w5a4_0b_init(wp);
    }
    st15_w5a4_0b_main(wp);
}

void st15_em00_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st15_actor_anim_10(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        wp->routine_2++;
    }
}

void st15_actor_anim_0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0, 0);
        wp->routine_2++;
    }
}

void st15_em00_main(STAGE_WORK *wp)
{
    st15_em00_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x00.
void st15_em00_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st15_em00_init(wp);
    }
    st15_em00_main(wp);
}

void st15_em0a_pose_0(STAGE_WORK *wp)
{
    Obj_pos_set(wp, 0x100, 0, 0);
}

void st15_obj_nop(void)
{
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A.
void st15_em0a_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0xC800C8;
        wp->scale.words[1] = 0x421000C8;
        EM_Char_Set(wp, 0, 0);
        wp->routine_0++;
    }
    st15_em0a_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move(wp);
}

void st15_em5f_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st15_em5f_pose_0(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 1, 0);
            wp->routine_2++;
            break;
        case 1:
            break;
        case 2:
            wp->position_fixed.v.z += -0x10000;
            break;
    }
    wp->position_fixed.v.y = rsin(++wp->timer_C << 5) * 0xA0;
}

void st15_em5f_main(STAGE_WORK *wp)
{
    st15_em5f_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x5F.
void st15_em5f_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st15_em5f_init(wp);
    }
    st15_em5f_main(wp);
}

void st15_em60_init(STAGE_WORK *wp)
{
    sint32 i;
    sint32 color;

    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x200;
    EM_Char_Set(wp, 0, 0);
    color = 0x4210;
    for (i = 5; i >= 0; i--)
    {
        wp->pal[i].color = color;
    }
    wp->u_E.angle = 0;
    wp->pal[3].color |= 0x8000;
    wp->routine_0++;
}

void st15_em60_pose_0(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0, 0);
            wp->routine_2++;
            break;
        case 1:
            break;
        case 2:
            wp->position_fixed.v.z += -0x10000;
            break;
    }
    wp->position_fixed.v.y = rsin(++wp->timer_C << 5) * 0xA0;
}

void st15_em60_main(STAGE_WORK *wp)
{
    st15_em60_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x60.
void st15_em60_move(STAGE_WORK *wp)
{
    STAGE_MATRIX m;
    STAGE_MATRIX copy;

    if (wp->routine_0 == 0)
    {
        st15_em60_init(wp);
    }
    st15_em60_main(wp);
    wp->u_E.angle += 4;
    STAGE_MATRIX_IDENTITY(m.w);
    RotMatrixY(wp->u_E.angle, &m.m);
    copy = m;
    MulMatrix(&wp->matrix_248.m, &copy.m);
    MulMatrix(&wp->matrix_288.m, &m.m);
}
