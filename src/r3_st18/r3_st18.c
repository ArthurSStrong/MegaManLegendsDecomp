#include "common.h"
#include "st18.h"

// Installs the stage's slot routine tables.
void st18_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st18_em_kind_tbl;
    STAGE_TABLE_5A4      = st18_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st18_shl_kind_tbl;
    STAGE_TABLE_48       = st18_w48_kind_tbl;
    STAGE_TABLE_24       = st18_eve_kind_tbl;
    STAGE_TABLE_50       = st18_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st18_room_init(void)
{
    void *spawn;
    sint16 *cells;

    Map_layer_set(st18_room_layer_tbl[Game_work.value_51]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.value_51].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.value_51].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.value_51].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.value_51].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.value_51].cells;
    STAGE_PL_BYTE(0x44E)      = 0;
    spawn                     = st18_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st18_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st18_room_shade_tbl[st18_room_shade_idx[Game_work.value_51]],
                 st18_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st18_room_reset();
}

// Resets the room script's routines.
void st18_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st18_room_script(void)
{
    st18_room_script_tbl[STAGE_GAME_VALUE_52][Game_work.value_51](&Room_work);
}

void st18_room0_script_0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x30);
        wp->routine_4++;
    }
}

void st18_script_nop(void)
{
}

void st18_script_nop_290(void)
{
}

void st18_smoke_puff_init(STAGE_EFFECT *wp)
{
    wp->frame_E = 0;
    wp->timer_D = 0;
    wp->flags_0 |= 0x22;
    wp->type_F   = rand() & 3;
    wp->mode_14  = 0x3CC00028;
    wp->w_24     = 0x20;
    wp->color_18 = 0x2C808080;
    wp->h_26     = 0;
    wp->size_3C  = 0;
    wp->routine_0++;
    st18_smoke_puff_main(wp);
}

void st18_smoke_puff_rise(STAGE_EFFECT *wp)
{
    STAGE_MATRIX m;
    STCOM_FIXED_VECTOR v;
    STCOM_FIXED_VECTOR out;

    switch (wp->routine_2)
    {
        case 0:
            if (++wp->timer_D == 0x10)
            {
                wp->routine_2++;
            }
            wp->size_3C += 128.0;
            v.z = wp->value_40 + rsin(wp->timer_D << 6) * 8000;
            v.y = 0;
            v.x = 0;
            STAGE_MATRIX_IDENTITY_SCALAR(m.w);
            RotMatrixY(wp->angle_3E, &m.m);
            ApplyMatrixLV(&m.m, &v, &out);
            wp->x_2C.value = out.x + (wp->u_28.parent->x_1C << 16);
            wp->z_34.value = out.z + (wp->u_28.parent->z_20 << 16);
            wp->y_30.value -= 2621440.0;
            break;
        case 1:
            if (++wp->timer_D == 0x20)
            {
                wp->routine_0++;
            }
            wp->y_30.value -= 2621440.0;
            break;
    }
}

void st18_smoke_puff_main(STAGE_EFFECT *wp)
{
    uint8 *uv;

    st18_smoke_puff_action_tbl[wp->routine_1](wp);
    wp->x_1C = wp->x_2C.value >> 16;
    wp->y_1E = wp->y_30.value >> 16;
    wp->z_20 = wp->z_34.value >> 16;
    wp->h_26 = wp->size_3C >> 8;
    if (++wp->frame_E >= st18_smoke_puff_frames_tbl[wp->type_F])
    {
        wp->frame_E = 0;
    }
    uv       = st18_smoke_puff_uv_tbl[wp->type_F];
    wp->u_22 = uv[wp->frame_E * 2];
    wp->v_23 = uv[wp->frame_E * 2 + 1];
}

void st18_smoke_puff_close(STAGE_EFFECT *wp)
{
    Close_EFFECT_WORK(wp);
}

void st18_smoke_emitter_init(STAGE_EFFECT *wp)
{
    wp->timer_D = 5;
    wp->routine_0++;
}

void st18_smoke_emitter_main(STAGE_EFFECT *wp)
{
    STAGE_EFFECT *ep;

    if (--wp->timer_D == 0)
    {
        ep = (STAGE_EFFECT *)Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0     = 1;
            ep->kind_2      = 0xE;
            ep->variant_3   = wp->variant_3;
            ep->value_C     = 1;
            ep->u_28.parent = wp;
            ep->flags_6 |= 0x20;
            ep->angle_3E   = rand() & 0xFFF;
            ep->value_40   = wp->u_28.value << 16;
            ep->y_30.value = wp->y_1E << 16;
        }
        wp->timer_D = 5;
    }
}

void st18_smoke_emitter_close(STAGE_EFFECT *wp)
{
    Close_EFFECT_WORK(wp);
}

// Effect kind 0x0E, smoke. value_C 0: an emitter that opens a puff every 5 frames;
// value_C 1: a puff that spirals out around the emitter as it rises.
void st18_smoke_move(STAGE_EFFECT *wp)
{
    if (wp->value_C == 0)
    {
        st18_smoke_emitter_tbl[wp->routine_0](wp);
    }
    else
    {
        st18_smoke_puff_tbl[wp->routine_0](wp);
    }
}

// Opens a smoke emitter at `pos` (puffs spiral out to `value`).
STAGE_EFFECT *st18_smoke_open(STCOM_SVECTOR *pos, sint16 value, uint8 variant)
{
    STAGE_EFFECT *ep;

    ep = (STAGE_EFFECT *)Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0xE;
        ep->x_1C      = pos->x;
        ep->y_1E      = pos->y;
        ep->z_20      = pos->z;
        ep->value_C   = 0;
        ep->variant_3 = variant;
        ep->flags_6 |= 0x20;
        ep->u_28.value = value;
        return ep;
    }
    return NULL;
}

void st18_w5a4_05_lips_part0_show(STAGE_WORK *wp)
{
    st18_w5a4_05_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st18_w5a4_05_eyes[0]->id, 0x2A, 0x33, 6));
}

void st18_w5a4_05_lips_part1_show(STAGE_WORK *wp)
{
    st18_w5a4_05_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st18_w5a4_05_mouth[0]->id, 0x2A, 0x33, 6));
}

void st18_w5a4_05_lips_update(STAGE_WORK *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st18_w5a4_05_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st18_w5a4_05_eyes[0] += count;
            st18_w5a4_05_lips_part0_show(wp);
        }
        else if (++st18_w5a4_05_eyes_timer[0] == p->count)
        {
            st18_w5a4_05_eyes_S = p + 1;
            st18_w5a4_05_lips_part0_show(wp);
        }
    }
    p     = st18_w5a4_05_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st18_w5a4_05_mouth[0] += count;
            st18_w5a4_05_lips_part1_show(wp);
        }
        else if (++st18_w5a4_05_mouth_timer[0] == p->count)
        {
            st18_w5a4_05_mouth_S = p + 1;
            st18_w5a4_05_lips_part1_show(wp);
        }
    }
}

void st18_w5a4_05_lips_cue(STAGE_WORK *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st18_w5a4_05_lip_cues.cue_0->u.end != 0xFF &&
        st18_w5a4_05_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st18_w5a4_05_lip_cues.cue_0->line == scene->value_1C)
    {
        st18_w5a4_05_eyes[0] = st18_w5a4_05_eyes_tbl[st18_w5a4_05_lip_cues.cue_0->index];
        st18_w5a4_05_lips_part0_show(wp);
        st18_w5a4_05_lip_cues.cue_0++;
    }
    if (st18_w5a4_05_lip_cues.cue_4->u.end != 0xFF &&
        st18_w5a4_05_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st18_w5a4_05_lip_cues.cue_4->line == scene->value_1C)
    {
        st18_w5a4_05_mouth[0] = st18_w5a4_05_mouth_tbl[st18_w5a4_05_lip_cues.cue_4->index];
        st18_w5a4_05_lips_part1_show(wp);
        st18_w5a4_05_lip_cues.cue_4++;
    }
    st18_w5a4_05_lips_update(wp);
}

void st18_w5a4_05_init(STAGE_WORK *wp)
{
    sint32 i;

    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x200;
    st18_w5a4_05_lip_cues.cue_0 = st18_w5a4_05_eyes_cues;
    st18_w5a4_05_lip_cues.cue_4 = st18_w5a4_05_mouth_cues;
    for (i = 0; i < 0x18; i++)
    {
        wp->pal[i].color = 0x4210;
    }
    wp->u_E.angle = 0;
    wp->routine_0++;
}

void st18_actor_anim_10(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_11(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_12(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x12, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_13(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_14(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x14, 0);
        wp->routine_2++;
    }
}

void st18_w5a4_05_pose_5(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x1B, 0);
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 0x35)
            {
                EM_Char_Set(wp, 0x15, 0);
                wp->routine_2++;
            }
            break;
        case 2:
            break;
    }
}

void st18_w5a4_05_pose_6(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Set(wp, 0x16, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_17(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x17, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_18(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x18, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_19(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x19, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_1a(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x1A, 0);
        wp->routine_2++;
    }
}

void st18_w5a4_05_pose_11(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 0x10, 0);
            wp->timer_C            = 0x14;
            wp->rot_y_56           = 0x5DC;
            wp->position_fixed.v.x = 0xFEB60000;
            wp->position_fixed.v.z = 0xFE520000;
            wp->routine_2++;
            break;
        case 1:
            if (--wp->timer_C == 0)
            {
                wp->timer_C = 0x1C;
                wp->routine_2++;
            }
            break;
        case 2:
            if (--wp->timer_C == 0)
            {
                wp->routine_2++;
            }
            wp->rot_y_56 += 0x14;
            break;
    }
    Obj_pos_set(wp, 0x50, 0, 0);
}

void st18_w5a4_05_pose_12(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 2, 0);
            wp->timer_C            = 0x14;
            wp->position_fixed.v.x = 0xFE5C0000;
            wp->rot_y_56           = 0;
            wp->position_fixed.v.z = 0xFF3D0000;
            wp->routine_2++;
            break;
        case 1:
            if (--wp->timer_C == 0)
            {
                wp->timer_C = 0x1C;
                wp->routine_2++;
            }
            break;
        case 2:
            wp->rot_y_56 -= 0x14;
            break;
    }
    Obj_pos_set(wp, 0x50, 0, 0);
}

void st18_w5a4_05_main(STAGE_WORK *wp)
{
    STAGE_SCENE_FACE *face;

    st18_w5a4_05_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st18_w5a4_05_lips_cue(wp);
    face = Scene_work.face;
    switch (wp->routine_1)
    {
        case 1:
            if (*wp->anim_98 >= 0x22)
            {
                face->value_C = D_8010214C[*wp->anim_98];
            }
            break;
        case 2:
            if (*wp->anim_98 < 5)
            {
                face->value_C = D_801021C8[*wp->anim_98];
            }
            break;
        case 5:
            if (wp->anim_AC == 0x15 && *wp->anim_98 >= 0x1B)
            {
                face->value_C = D_8010219E[*wp->anim_98];
            }
            break;
    }
    if (wp->value_148[3] != -1)
    {
        if (wp->u_E.blink.direction == 0)
        {
            if (++wp->u_E.blink.level == 0xF)
            {
                wp->u_E.blink.direction = 1;
            }
        }
        else if (--wp->u_E.blink.level == 0)
        {
            wp->u_E.blink.direction = 0;
        }
        wp->pal[20].color = (uint8)wp->u_E.blink.level * 0x421 + 0x4210;
    }
}

// The stage's WORK_5A4 table: kind 0x05.
void st18_w5a4_05_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st18_w5a4_05_init(wp);
    }
    st18_w5a4_05_main(wp);
}

void st18_w5a4_06_lips_part0_show(STAGE_WORK *wp)
{
    st18_w5a4_06_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st18_w5a4_06_eyes[0]->id, 0x33, 0x37, 5));
}

void st18_w5a4_06_lips_part1_show(STAGE_WORK *wp)
{
    st18_w5a4_06_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st18_w5a4_06_mouth[0]->id, 0x33, 0x37, 5));
}

void st18_w5a4_06_lips_update(STAGE_WORK *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st18_w5a4_06_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st18_w5a4_06_eyes[0] += count;
            st18_w5a4_06_lips_part0_show(wp);
        }
        else if (++st18_w5a4_06_eyes_timer[0] == p->count)
        {
            st18_w5a4_06_eyes_S = p + 1;
            st18_w5a4_06_lips_part0_show(wp);
        }
    }
    p     = st18_w5a4_06_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st18_w5a4_06_mouth[0] += count;
            st18_w5a4_06_lips_part1_show(wp);
        }
        else if (++st18_w5a4_06_mouth_timer[0] == p->count)
        {
            st18_w5a4_06_mouth_S = p + 1;
            st18_w5a4_06_lips_part1_show(wp);
        }
    }
}

void st18_w5a4_06_lips_cue(STAGE_WORK *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st18_w5a4_06_lip_cues.cue_0->u.end != 0xFF &&
        st18_w5a4_06_lip_cues.cue_0->u.scene == scene->u_8.value_8 &&
        st18_w5a4_06_lip_cues.cue_0->line == scene->value_1C)
    {
        st18_w5a4_06_eyes[0] = st18_w5a4_06_eyes_tbl[st18_w5a4_06_lip_cues.cue_0->index];
        st18_w5a4_06_lips_part0_show(wp);
        st18_w5a4_06_lip_cues.cue_0++;
    }
    if (st18_w5a4_06_lip_cues.cue_4->u.end != 0xFF &&
        st18_w5a4_06_lip_cues.cue_4->u.scene == scene->u_8.value_8 &&
        st18_w5a4_06_lip_cues.cue_4->line == scene->value_1C)
    {
        st18_w5a4_06_mouth[0] = st18_w5a4_06_mouth_tbl[st18_w5a4_06_lip_cues.cue_4->index];
        st18_w5a4_06_lips_part1_show(wp);
        st18_w5a4_06_lip_cues.cue_4++;
    }
    st18_w5a4_06_lips_update(wp);
}

void st18_w5a4_06_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x42100200;
    st18_w5a4_06_lip_cues.cue_0 = st18_w5a4_06_eyes_cues;
    st18_w5a4_06_lip_cues.cue_4 = st18_w5a4_06_mouth_cues;
    wp->routine_0++;
}

void st18_actor_anim_1(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_2(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_3(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_4(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_5(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_6(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_7(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st18_actor_anim_8(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        wp->routine_2++;
    }
}

void st18_w5a4_06_main(STAGE_WORK *wp)
{
    st18_w5a4_06_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st18_w5a4_06_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x06.
void st18_w5a4_06_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st18_w5a4_06_init(wp);
    }
    st18_w5a4_06_main(wp);
}

void st18_em0a_init(STAGE_WORK *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]     = 0x2000200;
    wp->scale.words[1]     = 0x42100200;
    wp->position_fixed.v.y = 0xFE700000;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

void st18_obj_nop(void)
{
}

void st18_em0a_pose_1(STAGE_WORK *wp)
{
    STCOM_SVECTOR pos;

    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            pos.x = wp->position_fixed.v.x >> 16;
            pos.y = 0;
            pos.z = wp->position_fixed.v.z >> 16;
            st18_smoke_open(&pos, 0x1F4, 0);
            break;
        case 1:
            wp->position_fixed.v.y += -0x10000;
            break;
        case 2:
            wp->position_fixed.v.y += -0x20000;
            break;
    }
}

void st18_em0a_pose_2(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->timer_C = 0;
        wp->routine_2++;
    }
    else
    {
        wp->position_fixed.v.y = rsin(++wp->timer_C << 6) * 0x140 + 0xFC180000;
    }
}

void st18_em0a_main(STAGE_WORK *wp)
{
    st18_em0a_pose_tbl[wp->routine_1](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A.
void st18_em0a_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        st18_em0a_init(wp);
    }
    st18_em0a_main(wp);
}

// The stage's WORK_50 table: kind 0x1B, a light model turned about z by angle_C, lit by level_E.
void st18_light_move(STAGE_LIGHT *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR rot;

    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 4;
        Model_work_init(wp, NULL);
        wp->angle_C = 0;
        wp->routine_0++;
    }
    wp->color_40 = wp->level_E * 0x10101;
    rot.x        = 0;
    rot.y        = 0x800;
    rot.z        = wp->angle_C;
    STAGE_MATRIX_IDENTITY(wp->matrix.w);
    STAGE_MATRIX_IDENTITY(m.w);
    RotMatrix(&rot, &m.m);
    MulMatrix(&wp->matrix.m, &m.m);
}

// The stage's EVE table: kind 0x0B.
void st18_eve0b_move(STAGE_EVENT *wp)
{
    STAGE_UNPACK u;
    STAGE_UV4 unused;

    if (++wp->timer_C == 4)
    {
        wp->timer_C = 0;
        if (++wp->step_D == 4)
        {
            Close_EVE_WORK(wp);
            return;
        }
    }
    u = Model_poly_group_get((void *)wp->key_1C, 0, 5);
    Quad_uv_set(u.c, 0, st18_eve0b_uv_tbl[wp->step_D]);
}

// Opens the EVE kind 0x0B (st18_eve0b_move) on stage model 0xC0000.
void st18_eve0b_open(void)
{
    STAGE_EVENT *ep;

    ep = Open_EVE_WORK();
    if (ep != NULL)
    {
        ep->flags_0 = 1;
        ep->kind_2  = 0xB;
        ep->step_D  = 0;
        ep->timer_C = 0;
        ep->key_1C  = Stage_hed_model_get(0xC0000);
    }
}
