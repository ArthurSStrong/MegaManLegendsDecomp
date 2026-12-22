#include "common.h"
#include "st06.h"

#ifdef __wasm32__
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
#endif

void st06_w5a4_0b_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    st06_w5a4_0b_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        EM_Char_Move(wp);
    }
    st06_face_update(wp, face);
}

void st06_w5a4_0b_pose_0(STAGE_OBJ *wp)
{
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->position.z = -0x32;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    EM_Char_Set(wp, 1, 0);
    st06_face_set(wp, &wp->u_4E0.face16, 0);
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_1      = 1;
    wp->u_C.b.byte_D++;
    wp->routine_2++;
}

void st06_w5a4_0b_pose_1(ST06_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face16_4E0;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        st06_face_set(wp, face, 0);
        wp->mesh_10C = 0x14;
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_2(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        st06_face_set(wp, face, 1);
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_3(ST06_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face16_4E0;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->mesh_10C = 5;
        st06_face_set(wp, face, 2);
        wp->routine_2++;
    }
    switch (Scene_work.frame_10)
    {
        case 0x78:
            st06_face_set(wp, face, 4);
            break;
        case 0xF0:
            st06_face_set(wp, face, 5);
            break;
        case 0x73:
        case 0x91:
        case 0x172:
            st06_face_set(wp, face, 3);
            break;
    }
}

void st06_w5a4_0b_pose_4(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        st06_face_set(wp, face, 6);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x23A)
    {
        st06_face_set(wp, face, 7);
    }
}

void st06_w5a4_0b_pose_5(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        st06_face_set(wp, face, 8);
        wp->u_C.b.byte_D++;
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_6(ST06_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face16_4E0;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->mesh_118 = 0x16;
        st06_face_set(wp, face, 9);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x1E)
    {
        st06_face_set(wp, face, 0xA);
    }
}

void st06_w5a4_0b_pose_7(ST06_TALKER *wp)
{
    STAGE_FACE16 *face;

    face = &wp->face16_4E0;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->mesh_118 = 0x15;
        st06_face_set(wp, face, 0xB);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0xF2)
    {
        st06_face_set(wp, face, 0);
    }
}

void st06_w5a4_0b_pose_8(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        wp->position.x = -0x39;
        wp->position.y = 0x1D;
        wp->position.z = -0x352;
        st06_face_set(wp, face, 0xC);
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_9(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        wp->position.x = 0;
        wp->position.y = 0;
        wp->position.z = -0x32;
        EM_Char_Set(wp, 7, 0);
        st06_face_set(wp, face, 0xD);
        wp->routine_2++;
    }
    if (Scene_work.frame_10 == 0x78)
    {
        st06_face_set(wp, face, 0xE);
    }
}

void st06_w5a4_0b_pose_10(ST06_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 8, 0);
        wp->part_100[6].mesh_0 = 8;
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_11(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 9, 0);
        st06_face_set(wp, face, 0xF);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x4B)
    {
        wp->u_C.b.byte_D++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x5C)
    {
        st06_face_set(wp, face, 0x11);
    }
}

void st06_w5a4_0b_pose_12(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xA, 0);
        st06_face_set(wp, face, 6);
        st06_w5a4_0b_circle_angle = 0x400;
        wp->rotation.y            = 0x400;
        wp->routine_2++;
    }
    switch (STAGE_SCENE_PTR->frame_10)
    {
        case 0x10E:
            st06_face_set(wp, face, 0x13);
            break;
        case 0x15E:
            st06_face_set(wp, face, 7);
            break;
    }
    if (wp->rotation.y == 0)
    {
        wp->rotation.y = 0xFF0;
    }
    else
    {
        wp->rotation.y -= 0x10;
    }
    if (st06_w5a4_0b_circle_angle == 0x1000)
    {
        st06_w5a4_0b_circle_angle = 0;
    }
    else
    {
        st06_w5a4_0b_circle_angle += 0x10;
    }
    wp->position.x = ((rcos(st06_w5a4_0b_circle_angle) << 7) >> 12) + 0x32;
    wp->position.z = ((rsin(st06_w5a4_0b_circle_angle) << 7) >> 12) - 0xFA;
}

void st06_w5a4_0b_pose_13(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xB, 0);
        wp->position.x = 0x28;
        wp->position.z = -0x78;
        wp->position.y = 0;
        wp->rotation.y = 0x400;
        st06_face_set(wp, face, 0x15);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 < 0xA)
    {
        wp->position.x -= 4;
    }
}

void st06_w5a4_0b_pose_14(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xC, 0);
        wp->position.x = 0x14;
        wp->rotation.x = 0;
        wp->rotation.y = 0;
        wp->rotation.z = 0;
        wp->position.y = 0;
        wp->position.z = -0x46;
        st06_face_set(wp, face, 0x17);
        EM_Char_Move(wp);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x8E)
    {
        st06_face_set(wp, face, 0x1A);
    }
    if (STAGE_SCENE_PTR->frame_10 == 0xA5)
    {
        st06_face_set(wp, face, 0x17);
    }
}

void st06_actor_anim_d(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xDU, 0);
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_16(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        st06_face_set(wp, face, 0);
        wp->routine_2++;
    }
}

void st06_w5a4_0b_pose_17(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = &wp->u_4E0.face16;
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        st06_face_set(wp, face, 0x18);
        wp->routine_2++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x23A)
    {
        wp->u_C.b.byte_D++;
    }
    if (STAGE_SCENE_PTR->frame_10 == 0x258)
    {
        st06_face_set(wp, face, 0x19);
    }
}

void st06_actor_anim_f(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0xFU, 0);
        wp->routine_2++;
    }
}

void st06_face_set(void *wp, STAGE_FACE16 *face, sint32 index)
{
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->prev_2 = face->prev_8 = -1;
    face->eyes_C   = st06_face_eyes_tbl[index];
    face->mouth_10 = st06_face_mouth_tbl[index];
}

void st06_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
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
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_0, 0x2A, 0x40, 6));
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
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_6, 0x2A, 0x40, 6));
    }
    face->prev_8 = face->shape_6;
}

void st06_w5a4_0d_00_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    st06_w5a4_0d_00_tbl[wp->routine_0](wp, &Scene_work, (ST06_FLOAT *)&wp->ext_3C0[0x80]);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (wp->position.y >= -0x7FF)
    {
        Model_Shadow_Trans(wp, 0x100, 0x200, 0);
    }
}

void st06_w5a4_0d_00_init(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST06_FLOAT *fl)
{
    wp->flags_0 |= 2;
    Model_work_init2(wp, 0);
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0x4210;
    wp->box_78         = 0;
    wp->anim_AC        = 0;
    wp->anim_prev_AD   = 0xFF;
    fl->count_0        = 0;
    wp->position.y += Scr_height_check(wp);
    fl->base_2             = wp->position.y;
    wp->routine_1          = 0;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->routine_0++;
}

void st06_w5a4_0d_00_main(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, ST06_FLOAT *fl)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 0 && scene->frame_10 == 0x5B)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            wp->position.y         = ((Sin_tbl[fl->count_0 & 0x3F] * 16) >> 12) + fl->base_2;
            wp->position_fixed.v.y = wp->position.y << 16;
            fl->count_0++;
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 == 0x3C)
            {
                wp->vel_xy_44.words.integer = 4;
                fl->count_0                 = 0;
                wp->routine_1++;
            }
            break;
        case 2:
            wp->position.y -= wp->vel_xy_44.words.integer;
            wp->position_fixed.v.y = wp->position.y << 16;
            if (fl->count_0 < 6)
            {
                wp->vel_xy_44.words.integer += 2;
            }
            else if (fl->count_0 >= 0x55)
            {
                wp->vel_xy_44.words.integer -= 2;
            }
            fl->count_0++;
            if (scene->frame_10 == 0x78)
            {
                fl->count_0 = 0;
                wp->routine_1++;
            }
            break;
        case 3:
            if (scene->frame_10 == 0x96)
            {
                fl->count_0                  = 0;
                wp->vel_xy_44.words.fraction = 8;
                wp->routine_1++;
            }
            break;
        case 4:
            if (scene->u_8.b.sub_no == 1 && scene->frame_10 > 0)
            {
                Obj_pos_set(wp, (sint16)(wp->vel_xy_44.words.fraction * 16), 0, 0);
                if (fl->count_0 < 0xA)
                {
                    wp->vel_xy_44.words.fraction += 2;
                }
                fl->count_0++;
            }
            else if (scene->u_8.b.sub_no == 2 && scene->frame_10 == 1)
            {
                fl->count_0 = 0;
                wp->routine_1++;
            }
            break;
        case 5:
            if (scene->u_8.b.sub_no == 2)
            {
                if (scene->frame_10 > 0 && scene->frame_10 <= 0x14)
                {
                    Obj_pos_set(wp, 0x280, 0, 0);
                    wp->position.y -= 0x20;
                }
                else
                {
                    Obj_pos_set(wp, 0x380, 0, 0);
                    wp->position.y = -0x8C0;
                }
                wp->position_fixed.v.y = wp->position.y << 16;
            }
            else if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 1)
            {
                wp->vel_xy_44.words.integer = 0x10;
                wp->routine_1++;
            }
            break;
        case 6:
            wp->position.y += wp->vel_xy_44.words.integer;
            wp->position_fixed.v.y = wp->position.y << 16;
            if (wp->vel_xy_44.words.integer >= 9)
            {
                wp->vel_xy_44.words.integer -= 4;
            }
            if (wp->position.y >= -0x4B0)
            {
                wp->position.y = -0x4B0;
                wp->routine_1++;
            }
            break;
    }
}

void st06_w5a4_0d_01_move(ST06_OBJ *wp)
{
    st06_w5a4_0d_01_tbl[wp->routine_0](wp);
    wp->value_458 = 0;
    wp->value_4A0 = 0;
    wp->value_4B0 = 0;
}

void st06_w5a4_0d_01_init(ST06_CRAB *wp)
{
    sint16 life;

    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]  = 0x2000200;
    wp->scale.words[1]  = 0x200;
    wp->scale.v.pad     = 0x4210;
    wp->rotation.x      = 0;
    wp->rotation.z      = 0;
    wp->value_64        = 0;
    wp->vel_xy_44.value = 0;
    wp->vel_z_48.value  = 0;
    wp->body.flags_0    = 0x26;
    wp->body.u_4.word   = 0;
    wp->body.u_8.word   = 0;
    wp->body.hit_18     = 0;
    wp->body.value_1C   = 0;
    Search_Player_Init(wp->body.track_28, 0, -0x60);
    wp->body.hit_60           = 0;
    wp->body.value_64         = 0;
    wp->body.hit_70           = 0;
    wp->body.value_74         = 0;
    wp->body.ground_78        = 0;
    wp->body.timer_C          = 0;
    wp->body.timer_E          = 0;
    wp->body.timer_80         = 0;
    wp->body.timer_82         = 0;
    wp->body.count_88         = 0;
    wp->body.area_8C          = Scr_cell_get(&st06_w5a4_0d_01_target_pos);
    life                      = Work_5A4_param_tbl[wp->kind_2]->life_8 << 5;
    wp->box_78                = st06_w5a4_0d_01_box;
    wp->routine_0             = 1;
    wp->value_10              = 0;
    wp->routine_1             = 6;
    *(uint16 *)&wp->routine_2 = 0;
    wp->life_6E               = life;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    EM_Char_Set(wp, 0, wp->u_C.b.byte_C);
    st06_w5a4_0d_01_main(wp);
}

void st06_w5a4_0d_01_main(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    STAGE_OBJ *obj;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->body.random_2       = rand();
    Gauge_life_keep();
    body = &wp->body;
    if (wp->body.flags_0 & 4)
    {
        st06_w5a4_0d_01_damage(wp);
    }
    if (!(wp->body.flags_0 & 0x400) && st06_w5a4_0d_01_area_check(wp) != 0 &&
        Map_obj_state_alive(wp->body.area_8C) > 0)
    {
        wp->body.timer_E = 0xB4;
        wp->body.flags_0 |= 0x400;
    }
    st06_w5a4_0d_01_action_tbl[wp->routine_1](wp);
    if (body->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 4:
                Close_WORK_5A4(wp);
                Gauge_close(wp);
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0            = 1;
                    obj->kind_2             = 0x2F;
                    obj->variant_3          = 0;
                    obj->u_C.b.byte_C       = -1;
                    obj->position_fixed.v.x = wp->position_fixed.v.x;
                    obj->position_fixed.v.y = wp->position_fixed.v.y - 0x800000;
                    obj->position_fixed.v.z = wp->position_fixed.v.z;
                    Obj_pos_adj_round(&obj->position_fixed.v, &wp->position);
                    body->probe_38.v.x = -0xB39;
                    body->probe_38.v.y = -1;
                    body->probe_38.v.z = -0x198A;
                    obj->rotation.y    = Calc_degree2(&wp->position, &body->probe_38.v);
                }
                break;
            case 6:
                wp->routine_1 = wp->u_C.b.byte_D;
                break;
            case 0:
                wp->routine_1 = 0;
                break;
            case 1:
                wp->routine_1 = wp->u_C.b.byte_D;
                break;
            case 2:
            case 3:
            case 5:
            default:
                wp->routine_1 = 6;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        body->flags_0 &= ~1;
    }
    if (body->timer_C != 0)
    {
        body->timer_C--;
    }
    if (body->u_8.h.timer_A != 0)
    {
        body->u_8.h.timer_A--;
    }
    if (body->timer_E != 0)
    {
        body->timer_E--;
    }
    if (body->timer_82 != 0)
    {
        body->timer_82--;
    }
    if (body->flags_0 & 0x20)
    {
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move(wp);
        }
    }
    else
    {
        Model_key_unpack(wp);
        EM_World_Pos_Calc(wp);
    }
    wp->vel_xy_44.half[0] = (wp->position.x - wp->position_prev.x) << 4;
    wp->vel_xy_44.half[1] = (wp->position.y - wp->position_prev.y) << 4;
    wp->vel_z_48.half[0]  = (wp->position.z - wp->position_prev.z) << 4;
    if (wp->flags_0 & 2)
    {
        Pos_Shadow_Trans(&wp->position, 0x80, 0x200, wp->rotation.y);
    }
    if (wp->flags_0 & 1)
    {
        if (body->flags_0 & 2)
        {
            body->hit_pos_10 = wp->position;
            Set_Atari(&body->hit_pos_10, 0xA0, 0, 0x8000, wp->work_id_1, &body->hit_18, 0x4080000,
                          0, 0);
        }
        if (body->flags_0 & 0x40)
        {
            body->hit_pos_68 = wp->joint_180[10];
            Set_Atari(&body->hit_pos_68, 0x60, 0, 0x8000, wp->work_id_1, &body->hit_70,
                          Work_5A4_param_tbl[wp->kind_2]->power_A | 0x5000000, 0, 0x80);
        }
        if (body->flags_0 & 0x80)
        {
            body->hit_pos_58 = wp->joint_180[5];
            Set_Atari(&body->hit_pos_58, 0x60, 0, 0x8000, wp->work_id_1, &body->hit_60,
                          Work_5A4_param_tbl[wp->kind_2]->power_A | 0x5000000, 0, 0x80);
        }
    }
    body->ground_78 = Scr_collision_check(wp);
}

void st06_w5a4_0d_01_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st06_w5a4_0d_01_action_0(ST06_OBJ *wp)
{
    uint8 temp_v0;

    temp_v0 = wp->routine_2;
    if (temp_v0 == 0)
    {
        wp->routine_2 = temp_v0 + 1;
        wp->anim_AC   = 0;
        wp->value_440 |= 0x20;
    }
}

void st06_w5a4_0d_01_action_1(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    STCOM_PL_WORK *pl;

    body = &wp->body;
    pl   = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 7;
            wp->routine_2++;
            body->u_4.h.timer_4 = 0x1E;
            body->flags_0 |= 0x20;
            Sound_call2(0xFD, &wp->position);
            body->count_88 = 0;
            // fall through
        case 1:
            if (--body->u_4.h.timer_4 < 0)
            {
                wp->routine_2++;
                body->u_4.h.timer_4 = 0x10;
                body->flags_0 &= ~0x20;
            }
            break;
        case 2:
            wp->rotation.y   = (wp->rotation.y +
                                Muku(&wp->position, &pl->position, wp->rotation.y, 0x40)) &
                               0xFFF;
            body->probe_38.v     = pl->position;
            body->probe_fixed_40 = pl->position_fixed;
            Obj_pos_move(&body->probe_38.v, &body->probe_fixed_40,
                         Calc_degree2(&pl->position, &wp->position) & 0xFFF, 0x1100, 0, 0);
            wp->acc_xy_4C.half[0] =
                Calc_distance_xz(&wp->position.x, &body->probe_38.v.x) / (body->u_4.h.timer_4 + 1);
            wp->acc_xy_4C.half[0] = (wp->acc_xy_4C.half[0] > 0x40) ? 0x40 : wp->acc_xy_4C.half[0];
            wp->acc_xy_4C.half[1] = pl->position.y - (sint16)(wp->position.y + 0x40);
            Obj_pos_set(wp, wp->acc_xy_4C.half[0] << 4,
                          (Sin_tbl[body->u_4.h.timer_4] * wp->acc_xy_4C.half[1]) >> 12, 0);
            if (st06_w5a4_0d_01_obj_ahead_check(wp))
            {
                wp->routine_2 = 5;
                body->flags_0 |= 0x20;
            }
            else if (--body->u_4.h.timer_4 < 0)
            {
                wp->routine_2++;
                body->flags_0 |= 0x20;
                body->u_4.h.timer_4 = 0x10;
                body->flags_0 |= 0xC0;
            }
            break;
        case 3:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0xFE, &wp->position);
            }
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0;
                wp->routine_2++;
                body->u_4.h.timer_4 = 0x10;
                body->flags_0 &= ~0xC0;
            }
            break;
        case 4:
            if (body->flags_0 & 0x400)
            {
                body->target_50 = st06_w5a4_0d_01_target_pos;
            }
            else
            {
                body->target_50 = pl->position;
            }
            wp->rotation.y       = (wp->rotation.y + Muku(&wp->position, &body->target_50,
                                                                   wp->rotation.y, 0x20)) &
                                   0xFFF;
            wp->acc_xy_4C.half[1] = (sint16)(wp->position.y + 0x400) - Scr_height_check(wp);
            Obj_pos_set(wp, 0, (Sin_tbl[body->u_4.h.timer_4 + 32] * wp->acc_xy_4C.half[1]) >> 12,
                        0);
            if (--body->u_4.h.timer_4 < 0)
            {
                wp->u_C.b.byte_D = 6;
                body->timer_C    = 0x1E;
                body->flags_0 |= 1;
            }
            break;
        case 5:
            if (wp->step_ctl_A7 < 0)
            {
                wp->u_C.b.byte_D = 5;
                body->timer_C    = 0x1E;
                body->flags_0 |= 1;
            }
            break;
    }
}

void st06_w5a4_0d_01_action_2(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;
    sint16 turn;

    body = &wp->body;
    pl   = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 4;
            body->flags_0 |= 0x20;
            body->count_88++;
            Sound_call2(0x141, &wp->position);
            break;
        case 1:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0x154, &wp->position);
            }
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x40);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if ((turn < 0 ? -turn : turn) < 0x40 && wp->step_ctl_A7 < 0)
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    body->child_84    = obj;
                    obj->flags_0      = 1;
                    obj->kind_2       = 0x2E;
                    obj->value_4      = 0;
                    obj->position     = wp->joint_180[1];
                    obj->rotation     = wp->rotation;
                    obj->u_C.b.byte_C = 0;
                }
                wp->anim_AC = 5;
                wp->routine_2++;
            }
            break;
        case 2:
            if (body->child_84->u_C.b.byte_C != 0)
            {
                wp->anim_AC = 6;
                wp->routine_2++;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                body->timer_C = 0x3C;
                body->flags_0 |= 1;
            }
            break;
    }
}

void st06_w5a4_0d_01_action_3(ST06_CRAB *wp)
{
    STCOM_PL_WORK *pl;
    sint16 turn;

    pl = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC       = 1;
            wp->body.count_88 = 0;
            wp->body.flags_0 |= 0x20;
            break;
        case 1:
            turn           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x40);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if ((turn < 0 ? -turn : turn) < 0x40 && wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 2;
                wp->routine_2++;
            }
            break;
        case 2:
            if (wp->step_ctl_A7 < 0)
            {
                st06_w5a4_0d_01_homing_fire(wp);
                wp->anim_AC = 3;
                wp->routine_2++;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                wp->body.timer_C = 0x5A;
                wp->body.flags_0 |= 1;
            }
            break;
    }
}

void st06_w5a4_0d_01_action_4(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    STCOM_EFFECT *fx;

    body = &wp->body;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC           = 0xB;
            wp->acc_xy_4C.half[1] = 0x10;
            body->u_4.h.timer_4   = 0x10;
            wp->box_78            = NULL;
            body->flags_0 |= 0x20;
            break;
        case 1:
            wp->vel_xy_44.half[0] = wp->vel_xy_44.half[0] >> 1;
            wp->vel_xy_44.half[1] += wp->acc_xy_4C.half[1];
            wp->vel_z_48.half[0] = wp->vel_z_48.half[0] >> 1;
            wp->acc_xy_4C.half[1] += 0x10;
            if (--body->u_4.h.timer_4 < 0)
            {
                wp->routine_2++;
            }
            // fall through
        case 2:
            if (wp->anim_AC != 0xC && wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0xC;
            }
            if (body->ground_78 & 0x1000)
            {
                body->flags_0 |= 1;
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0         = 5;
                    fx->kind_2          = 0x80;
                    fx->variant_3       = 0x42;
                    fx->value_C         = 1;
                    fx->value_D         = 2;
                    fx->sprite.position = wp->position;
                }
            }
            else
            {
                Obj_pos_set(wp, wp->vel_xy_44.half[0], wp->vel_xy_44.half[1], wp->vel_z_48.half[0]);
            }
            break;
    }
}

void st06_w5a4_0d_01_action_5(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    STCOM_PL_WORK *pl;

    body = &wp->body;
    pl   = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 8;
            wp->routine_2++;
            body->flags_0 |= 0x20;
            break;
        case 1:
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 9;
                wp->routine_2++;
                break;
            }
            if (wp->step_flag_A6 != 0)
            {
                if ((body->flags_0 & 0x800) || st06_w5a4_0d_01_obj_ahead_check(wp) == 0)
                {
                    wp->anim_AC = 0xA;
                    wp->routine_2 += 2;
                }
                else
                {
                    Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
                    Map_obj_hit_damage(body->hit_7C, Work_5A4_param_tbl[wp->kind_2]->damage_B);
                    st06_w5a4_0d_01_explosion_set(wp);
                }
            }
            break;
        case 2:
            if (wp->step_flag_A6 != 0)
            {
                if ((body->flags_0 & 0x800) || st06_w5a4_0d_01_obj_ahead_check(wp) == 0)
                {
                    wp->anim_AC = 0xA;
                    wp->routine_2++;
                    body->u_4.h.timer_4 = 0x10;
                    body->flags_0 |= 0xC0;
                }
                else
                {
                    Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
                    Map_obj_hit_damage(body->hit_7C, Work_5A4_param_tbl[wp->kind_2]->damage_B);
                    st06_w5a4_0d_01_explosion_set(wp);
                }
            }
            break;
        case 3:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &pl->position, wp->rotation.y, 0x20)) &
                             0xFFF;
            wp->acc_xy_4C.half[1] = (sint16)(wp->position.y + 0x400) - Scr_height_check(wp);
            Obj_pos_set(wp, 0, (Sin_tbl[body->u_4.h.timer_4 + 32] * wp->acc_xy_4C.half[1]) >> 12,
                        0);
            if (--body->u_4.h.timer_4 < 0)
            {
                wp->routine_2++;
            }
            break;
        case 4:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &pl->position, wp->rotation.y, 0x20)) &
                             0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                body->flags_0 |= 1;
                body->flags_0 &= ~0x8C0;
                if (body->timer_E == 0)
                {
                    body->flags_0 &= ~0x400;
                }
            }
            break;
    }
}

void st06_w5a4_0d_01_action_6(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    sint16 turn;

    body = &wp->body;
    if (wp->body.flags_0 & 0x400)
    {
        wp->body.target_50 = st06_w5a4_0d_01_target_pos;
    }
    else
    {
        wp->body.target_50 = Player_work.position;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC           = 0;
            wp->acc_xy_4C.half[0] = 0;
            body->flags_0 |= 0x20;
            // fall through
        case 1:
            turn           = Muku(&wp->position, &body->target_50, wp->rotation.y, 0x60);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn < 0x60)
            {
                if ((body->random_2 & 1) && body->timer_C == 0)
                {
                    wp->u_C.b.byte_D = 3;
                    body->flags_0 |= 1;
                }
                else
                {
                    wp->routine_2++;
                    body->u_4.h.timer_4 = 0;
                }
            }
            break;
        case 2:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &body->target_50,
                                                             wp->rotation.y, 0x20)) &
                             0xFFF;
            if (body->timer_C == 0 && !(body->flags_0 & 0x400) && wp->dist_80 <= 0x7FFFF)
            {
                wp->u_C.b.byte_D = 1;
                body->flags_0 |= 1;
            }
            else if (body->timer_C == 0 && (body->flags_0 & 0x100) && !(body->flags_0 & 0x400))
            {
                if (wp->dist_80 <= 0x7FFFF)
                {
                    wp->u_C.b.byte_D = 1;
                }
                else if (body->count_88 == 2)
                {
                    wp->u_C.b.byte_D = 3;
                }
                else if (wp->dist_80 <= 0x1FFFFF)
                {
                    wp->u_C.b.byte_D = 2;
                }
                else
                {
                    wp->u_C.b.byte_D = 3;
                }
                body->flags_0 |= 1;
            }
            else if (st06_w5a4_0d_01_obj_ahead_check(wp))
            {
                wp->u_C.b.byte_D = 5;
                body->flags_0 |= 1;
            }
            else
            {
                if (body->ground_78 & 0xF00)
                {
                    body->flags_0 &= ~0x400;
                    body->timer_80++;
                }
                else
                {
                    body->timer_80 = 0;
                }
                wp->acc_xy_4C.half[1] =
                    (sint16)(Scr_height_check(wp) - 0x200) - body->timer_80 * 8 - wp->position.y;
                if ((wp->acc_xy_4C.half[1] < 0 ? -wp->acc_xy_4C.half[1] : wp->acc_xy_4C.half[1]) >
                    0x40)
                {
                    if (wp->acc_xy_4C.half[1] < 0)
                    {
                        if (wp->acc_xy_4C.half[1] < -8)
                        {
                            wp->acc_xy_4C.half[1] = -0x80;
                        }
                        else
                        {
                            wp->acc_xy_4C.half[1] <<= 4;
                        }
                    }
                    else
                    {
                        wp->acc_xy_4C.half[1] =
                            (wp->acc_xy_4C.half[1] > 8) ? 0x80 : wp->acc_xy_4C.half[1] << 4;
                    }
                }
                Obj_pos_set(wp, wp->acc_xy_4C.half[0] + 0x100,
                              ((Sin_tbl[body->u_4.h.timer_4] * 5) >> 7) + wp->acc_xy_4C.half[1],
                              0);
                body->u_4.h.timer_4 = (body->u_4.h.timer_4 + 1) & 0x3F;
                if (wp->acc_xy_4C.half[0] < 0x80)
                {
                    wp->acc_xy_4C.half[0] += 0x10;
                }
            }
            break;
    }
}

sint32 st06_w5a4_0d_01_obj_ahead_check(ST06_CRAB *wp)
{
    if (wp->body.timer_82 != 0)
    {
        return 0;
    }
    wp->body.probe_38.v     = wp->position;
    wp->body.probe_fixed_40 = wp->position_fixed.v;
    Obj_pos_move(&wp->body.probe_38.v, &wp->body.probe_fixed_40, wp->rotation.y, 0x800, 0, 0);
    wp->body.hit_7C = Scr_line_calc(&wp->body.probe_38.v, &wp->position, wp->box_78, wp->work_id_1);
    if (wp->body.hit_7C != 0 && Map_obj_hit_life((void *)wp->body.hit_7C) > 0)
    {
        return 1;
    }
    return 0;
}

sint32 st06_w5a4_0d_01_explosion_set(ST06_CRAB *wp)
{
    STCOM_EFFECT *fx;

    fx = Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 5;
        fx->kind_2    = 0x80;
        fx->variant_3 = 0x42;
        fx->value_C   = 1;
        fx->value_D   = 1;
        if (wp->step_flag_A6 == 1)
        {
            fx->sprite.position = wp->joint_180[5];
            return 0;
        }
        fx->sprite.position = wp->joint_180[10];
    }
    return 0;
}

sint32 st06_w5a4_0d_01_area_check(ST06_CRAB *wp)
{
    sint32 dx;
    sint32 dz;

    dx = (wp->position.x >> 9) - st06_w5a4_0d_01_area;
    dz = (wp->position.z >> 9) - st06_w5a4_0d_01_area_z;
    if ((uint32)dx < st06_w5a4_0d_01_area_w && (uint32)dz < st06_w5a4_0d_01_area_d)
    {
        return 0;
    }
    return 1;
}

sint32 st06_w5a4_0d_01_open(ST06_CRAB *wp)
{
    STAGE_OBJ *obj;

    obj = Open_WORK_5A4();
    if (obj != NULL)
    {
        obj->flags_0            = 1;
        obj->kind_2             = 0xD;
        obj->value_4            = 1;
        obj->variant_3          = 0;
        obj->u_C.b.byte_C       = wp->frame_A4;
        obj->u_E.b.byte_F       = 1;
        obj->position_fixed.v.x = wp->position.x << 16;
        obj->position_fixed.v.y = wp->position.y << 16;
        obj->position_fixed.v.z = wp->position.z << 16;
        obj->rotation.y         = wp->rotation.y;
        Obj_pos_adj_round(&obj->position_fixed.v, &obj->position);
        obj->life_max_B0 = 0;
        obj->life_6E     = 0;
        Gauge_open(obj, 0, 0, 0x50, 0x305880);
        return 0;
    }
    return 1;
}

sint32 st06_w5a4_0d_01_homing_fire(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    ST06_HOMER *shot;
    sint32 i;

    body = &wp->body;
    for (i = 0; i < 6; i++)
    {
        shot = (ST06_HOMER *)Open_SHL_WORK();
        if (shot != NULL)
        {
            shot->flags_0           = 1;
            shot->variant_3         = 3;
            shot->kind_2            = 0;
            shot->target_B8         = &STAGE_PL_BYTE(0x3A8);
            shot->position.x        = wp->joint_180[st06_w5a4_0d_01_homing_fire_joint_tbl[i]].x;
            shot->position.y        = wp->joint_180[st06_w5a4_0d_01_homing_fire_joint_tbl[i]].y;
            shot->position.z        = wp->joint_180[st06_w5a4_0d_01_homing_fire_joint_tbl[i]].z;
            body->probe_38.words[0] = 0;
            body->probe_38.words[1] = 0;
            body->probe_38.v.x      = (wp->rotation.x + st06_w5a4_0d_01_pitch_tbl[i]) & 0xFFF;
            if (i < 3)
            {
                body->probe_38.v.y = (wp->rotation.y + 0x400) & 0xFFF;
            }
            else
            {
                body->probe_38.v.y = (wp->rotation.y - 0x400) & 0xFFF;
            }
            RotMatrixYXZ(&body->probe_38.v, &shot->matrix_8C.m);
            body->probe_fixed_40.x   = 0x200;
            body->probe_fixed_40.y   = 0x200;
            body->probe_fixed_40.z   = 0x200;
            body->probe_fixed_40.pad = 0;
            ScaleMatrix(&shot->matrix_8C.m, &body->probe_fixed_40);
        }
    }
    return 0;
}

sint32 st06_w5a4_0d_01_damage(ST06_CRAB *wp)
{
    ST06_CRAB_BODY *body;
    uint32 hit;
    sint32 damage;

    body   = &wp->body;
    hit    = wp->body.hit_18;
    damage = hit & 0xFFFFFF;
    wp->body.flags_0 &= ~0x900;
    if (damage != 0)
    {
        if (hit & 0x38000000)
        {
            wp->body.timer_C = 0;
            if (wp->body.timer_E == 0)
            {
                wp->body.flags_0 &= ~0x400;
            }
            wp->body.flags_0 |= 0x900;
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                if (wp->routine_1 != 2 && Player_atari_off() != 0)
                {
                    wp->body.flags_0 &= ~0xC;
                    wp->life_prev_B2          = 0;
                    wp->life_6E               = 0;
                    damage                    = Work_5A4_param_tbl[wp->kind_2]->limit_9;
                    wp->routine_1             = 4;
                    *(uint16 *)&wp->routine_2 = 0;
                }
                else
                {
                    wp->life_6E = 1;
                }
            }
            if (body->flags_0 & 8)
            {
                body->u_8.h.timer_A += damage;
                if ((body->hit_18 & 0x20000000) ||
                    body->u_8.h.timer_A >= Work_5A4_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA2, &wp->position);
                    body->u_8.h.timer_A = 0;
                }
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
            }
            wp->scale.v.pad = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

void st06_w50_0a_move(STAGE_OBJ *wp)
{
    st06_w50_0a_tbl[wp->routine_0](wp);
}

void st06_w50_0a_init(ST06_MATRIX_OBJ *wp)
{
    STAGE_MATRIX_IDENTITY(wp->matrix_18.w);
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->color_40 = 0x02808080;
    wp->index_C  = 0;
    wp->value_D  = 0;
    wp->routine_0++;
}

void st06_w50_0a_main(ST06_MATRIX_OBJ *wp)
{
    uint8 *uv;
    sint32 i;
    sint32 wrap;

    wrap = 0;
    wp->index_C++;
    wp->value_D += 4;
    for (i = 0; i < 0x20; i++)
    {
        uv = Model_face_get(wp->model_14, i + 0x10000);
        if (wrap != 0 || (i == 0 && uv[0] >= 0xA0))
        {
            wrap = 1;
            uv[0] -= 0x1C;
            uv[2] -= 0x1C;
            uv[4] -= 0x1C;
            uv[6] -= 0x1C;
        }
        else
        {
            uv[0] += 4;
            uv[2] += 4;
            uv[4] += 4;
            uv[6] += 4;
        }
    }
}

void st06_w50_0a_close(STAGE_50 *wp)
{
    Close_WORK_50(wp);
}
