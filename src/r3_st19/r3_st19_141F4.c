#include "common.h"
#include "st19.h"

void st19_w5a4_09_42_move(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;
    STAGE_FACE *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    scene                   = &Scene_work;
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0]  = 0x02000200;
        wp->scale.words[1]  = 0x200;
        wp->scale.v.pad     = 0x4210;
        wp->box_78          = 0;
        wp->anim_AC         = 0;
        wp->anim_prev_AD    = 0xFF;
        face->start_frame_2 = 0;
        face->timer_0       = 0;
        st19_w5a4_09_42_face_eyes_set(wp, face, 0);
        st19_w5a4_09_42_face_mouth_set(wp, face, 0);
        wp->routine_0++;
    }
    st19_w5a4_09_42_main(wp);
    switch (Scene_work.u_8.b.cut_no)
    {
        case 0:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_mouth_set(wp, face, 0);
                st19_w5a4_09_42_face_eyes_set(wp, face, 0);
            }
            break;
        case 7:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 1);
            }
            if (scene->frame_10 == 0x14)
            {
                st19_w5a4_09_42_face_mouth_set(wp, face, 1);
                st19_w5a4_09_42_face_eyes_set(wp, face, 2);
            }
            break;
        case 9:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 3);
            }
            if (scene->frame_10 == 0x18)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 4);
            }
            if (scene->frame_10 == 0x20)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xC);
            }
            break;
        case 11:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_mouth_set(wp, face, 3);
                st19_w5a4_09_42_face_eyes_set(wp, face, 5);
            }
            if (scene->frame_10 == 0x14)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 5);
            }
            if (scene->frame_10 == 0x32)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 5);
            }
            break;
        case 12:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 5);
                st19_w5a4_09_42_face_mouth_set(wp, face, 3);
            }
            if (scene->frame_10 == 0x32)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 5);
            }
            if (scene->frame_10 == 0x8C)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 7);
            }
            break;
        case 14:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 8);
                st19_w5a4_09_42_face_mouth_set(wp, face, 4);
            }
            if (scene->frame_10 == 0xA)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 9);
                st19_w5a4_09_42_face_mouth_set(wp, face, 5);
            }
            break;
        case 16:
            if (scene->frame_10 == 0xA)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xA);
                st19_w5a4_09_42_face_mouth_set(wp, face, 2);
            }
            if (scene->frame_10 == 0x29)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xA);
                st19_w5a4_09_42_face_mouth_set(wp, face, 2);
            }
            if (scene->frame_10 == 0x32)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xA);
            }
            if (scene->frame_10 == 0x46)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xA);
                st19_w5a4_09_42_face_mouth_set(wp, face, 7);
            }
            break;
        case 17:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_09_42_face_eyes_set(wp, face, 0xB);
                st19_w5a4_09_42_face_mouth_set(wp, face, 6);
            }
            break;
    }
    st19_w5a4_09_42_face_update(wp, face);
    face->timer_0++;
}

void st19_w5a4_09_42_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st19_w5a4_09_42_face_eyes_tbl[index];
}

void st19_w5a4_09_42_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st19_w5a4_09_42_face_mouth_tbl[index];
}

void st19_w5a4_09_42_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
{
    if (face->eyes_4[face->index_E + 1] != 0x7E)
    {
        if (face->eyes_4[face->index_E + 1] == 0x7F)
        {
            face->index_E = 0;
        }
        else
        {
            face->index_E++;
        }
    }
    face->shape_C = face->eyes_4[face->index_E];
    if (face->shape_C != face->prev_D)
    {
        Model_uv_copy(wp->model_88, 0x10000F, Uv_cell_offset(face->shape_C, 0x33, 0x37, 5));
    }
    face->prev_D = face->shape_C;
    if (face->mouth_8[face->index_11 + 1] != 0x7E)
    {
        if (face->mouth_8[face->index_11 + 1] == 0x7F)
        {
            face->index_11 = 0;
        }
        else
        {
            face->index_11++;
        }
    }
    face->shape_F = face->mouth_8[face->index_11];
    if (face->shape_F != face->prev_10)
    {
        Model_uv_copy(wp->model_88, 0x120011, Uv_cell_offset(face->shape_F, 0x33, 0x37, 5));
    }
    face->prev_10 = face->shape_F;
}

void st19_w5a4_0a_42_action_0(STAGE_OBJ *wp)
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

void st19_w5a4_0a_42_action_1(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x50;
            wp->position.y = -1;
            wp->position.z = 0x258;
            wp->rotation.y = -0x300;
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

void st19_w5a4_0a_42_action_2(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x50;
            wp->position.y = -1;
            wp->position.z = 0x258;
            wp->rotation.y = 0x480;
            EM_Char_Set(wp, 3, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x -= 2;
            return;
    }
}

void st19_w5a4_0a_42_action_3(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x514;
            EM_Char_Move(wp);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x--;
            return;
    }
}

void st19_w5a4_0a_42_action_4(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x672;
            wp->position.y = -0xA;
            wp->position.z = 0x28A;
            EM_Char_Set(wp, 4, 0);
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

void st19_w5a4_0a_42_action_5(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x9F6;
            wp->position.z = 0x186;
            wp->rotation.y = 0x200;
            EM_Char_Set(wp, 5, 0);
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

void st19_w5a4_0a_42_main(STAGE_OBJ *wp)
{
    st19_w5a4_0a_42_action_tbl[wp->routine_1](wp);
}

void st19_w5a4_0a_42_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x200;
        wp->scale.v.pad    = 0x4210;
        wp->box_78         = 0;
        wp->anim_AC        = 0;
        wp->anim_prev_AD   = 0xFF;
        wp->routine_0++;
    }
    st19_w5a4_0a_42_main(wp);
}

void st19_w5a4_0b_07_move(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    st19_w5a4_0b_07_pose_tbl[wp->routine_1](wp);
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
    st19_w5a4_0b_07_face_update(wp, face);
}

void st19_w5a4_0b_07_pose_0(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    if (wp->routine_2 == 0)
    {
        wp->rotation.x     = 0;
        wp->rotation.y     = 0x400;
        wp->rotation.z     = 0;
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x42100200;
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        EM_Char_Set(wp, 1, 0);
        st19_w5a4_0b_07_face_set(wp, face, 1);
        wp->u_C.b.byte_D = 0;
        wp->routine_1++;
        wp->routine_2++;
    }
}

void st19_w5a4_0b_07_pose_1(STAGE_OBJ *wp)
{
    STAGE_FACE16 *face;

    face = (STAGE_FACE16 *)&wp->u_4E0.face;
    switch (STAGE_SCENE_WORD(0x10))
    {
        case 0xBA:
            EM_Char_Set(wp, 2, 0);
            st19_w5a4_0b_07_face_set(wp, face, 4);
            break;
        case 0xEB:
            st19_w5a4_0b_07_face_set(wp, face, 5);
            break;
        case 0x104:
            EM_Char_Set(wp, 3, 0);
            st19_w5a4_0b_07_face_set(wp, face, 6);
            break;
        case 0x17C:
            st19_w5a4_0b_07_face_set(wp, face, 7);
            break;
        case 0x1F4:
            EM_Char_Set(wp, 4, 0);
            break;
        case 0x168:
        case 0x214:
            st19_w5a4_0b_07_face_set(wp, face, 8);
            break;
        case 0x258:
            EM_Char_Set(wp, 5, 0);
            break;
    }
}

void st19_w5a4_0b_07_face_set(STAGE_OBJ *wp, STAGE_FACE16 *face, sint32 index)
{
    face->prev_2 = face->prev_8 = -1;
    face->shape_0 = face->index_4 = 0;
    face->shape_6 = face->index_A = 0;
    face->eyes_C   = st19_w5a4_0b_07_face_tbl[index];
    face->mouth_10 = st19_w5a4_0b_07_face_tbl[index];
}

void st19_w5a4_0b_07_face_update(STAGE_OBJ *wp, STAGE_FACE16 *face)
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

void st19_w5a4_0b_42_action_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->rotation.y = -0x380;
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    Model_key_unpack(wp);
    EM_World_Pos_Calc(wp);
}

void st19_w5a4_0b_42_action_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st19_w5a4_0b_42_action_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st19_w5a4_0b_42_action_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->rotation.y = -0x400;
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st19_w5a4_0b_42_action_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st19_obj_nop_15310(void)
{
}

void st19_obj_nop_15318(void)
{
}

void st19_obj_nop_15320(void)
{
}

void st19_w5a4_0b_42_action_8(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 5, 0);
            wp->routine_2 = 1;
            break;
        case 2:
            EM_Char_Set(wp, 6, 0);
            wp->routine_2 = 1;
            break;
        case 3:
            EM_Char_Set(wp, 7, 0);
            wp->routine_2 = 1;
            break;
        case 4:
            EM_Char_Set(wp, 8, 0);
            wp->routine_2 = 1;
            break;
        case 5:
            EM_Char_Set(wp, 9, 0);
            wp->routine_2 = 1;
            break;
        case 6:
            EM_Char_Set(wp, 10, 0);
            wp->routine_2 = 1;
            break;
    }
    EM_Char_Move(wp);
}

void st19_obj_nop_153d4(void)
{
}

void st19_w5a4_0b_42_action_10(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->rotation.y = -0x200;
            EM_Char_Set(wp, 0xBU, 0);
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

void st19_w5a4_0b_42_action_11(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 0xCU, 0);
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

void st19_w5a4_0b_42_action_12(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->rotation.y = -0x300;
            EM_Char_Set(wp, 0xDU, 0);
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

void st19_w5a4_0b_42_action_13(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->rotation.y = -0x300;
            EM_Char_Set(wp, 0xEU, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_0b_42_action_14(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->rotation.y = 0x480;
            EM_Char_Set(wp, 0xFU, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x -= 2;
            return;
    }
}

void st19_w5a4_0b_42_action_15(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            wp->position.x = -0x4E2;
            EM_Char_Move(wp);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            wp->position.x--;
            return;
    }
}

void st19_w5a4_0b_42_action_16(STAGE_OBJ *wp)
{
    Model_key_unpack(wp);
    EM_World_Pos_Calc(wp);
}

void st19_w5a4_0b_42_action_17(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_2;
    switch (temp_v1)
    {
        case 0:
            EM_Char_Set(wp, 0x10, 0);
            wp->routine_2++;
        case 1:
            EM_Char_Move(wp);
            return;
    }
}

void st19_w5a4_0b_42_action_18(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->position.x = -0xAF0;
            wp->rotation.y = -0x400;
            EM_Char_Set(wp, 0x11, 0);
            wp->routine_2 = 3;
            break;
        case 1:
            EM_Char_Set(wp, 0x12, 0);
            wp->routine_2 = 3;
            break;
        case 2:
            EM_Char_Set(wp, 0x13, 0);
            wp->routine_2 = 3;
            break;
        case 3:
            EM_Char_Move(wp);
            break;
    }
}

void st19_w5a4_0b_42_main(STAGE_OBJ *wp)
{
    st19_w5a4_0b_42_action_tbl[wp->routine_1](wp);
}

void st19_w5a4_0b_42_move(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;
    STAGE_FACE *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    scene                   = &Scene_work;
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0]  = 0x02000200;
        wp->scale.words[1]  = 0x200;
        wp->scale.v.pad     = 0x4210;
        wp->box_78          = 0;
        wp->anim_AC         = 0;
        wp->anim_prev_AD    = 0xFF;
        face->start_frame_2 = 0;
        face->timer_0       = 0;
        st19_w5a4_0b_42_face_eyes_set(wp, face, 0);
        st19_w5a4_0b_42_face_mouth_set(wp, face, 0x1B);
        wp->routine_0++;
    }
    st19_w5a4_0b_42_main(wp);
    switch (Scene_work.u_8.b.cut_no)
    {
        case 0:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_eyes_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x32)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x46)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x5A)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x6E)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x82)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x96)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0xD2)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0xE6)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0xFA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            break;
        case 1:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0xA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0);
            }
            if (scene->frame_10 == 0x1E)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 1);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 2);
            }
            break;
        case 3:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_eyes_set(wp, face, 3);
                st19_w5a4_0b_42_face_mouth_set(wp, face, 2);
            }
            break;
        case 4:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 2);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 3);
            }
            if (scene->frame_10 == 0xA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 3);
            }
            if (scene->frame_10 == 0x14)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 4);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 4);
            }
            break;
        case 6:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_eyes_set(wp, face, 5);
            }
            if (scene->frame_10 == 0x14)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 6);
            }
            if (scene->frame_10 == 0x3C)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x11);
            }
            if (scene->frame_10 == 0x5A)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x11);
            }
            if (scene->frame_10 == 0xC8)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x12);
            }
            if (scene->frame_10 == 0x118)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x12);
            }
            if (scene->frame_10 == 0x145)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x13);
            }
            if (scene->frame_10 == 0x186)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x14);
            }
            break;
        case 7:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_eyes_set(wp, face, 3);
            }
            if (scene->frame_10 == 5)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 2);
            }
            break;
        case 8:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_eyes_set(wp, face, 6);
            }
            if (scene->frame_10 == 5)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 7);
            }
            if (scene->frame_10 == 0x14)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 8);
            }
            if (scene->frame_10 == 0x46)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x15);
            }
            if (scene->frame_10 == 0xAA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x16);
            }
            if (scene->frame_10 == 0xFA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x17);
            }
            if (scene->frame_10 == 0x12C)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x17);
            }
            if (scene->frame_10 == 0x17C)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x18);
            }
            break;
        case 9:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 9);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 7);
            }
            if (scene->frame_10 == 0xA)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xA);
            }
            if (scene->frame_10 == 0x20)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xC);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 8);
            }
            if (scene->frame_10 == 0x32)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xD);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 9);
            }
            break;
        case 15:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xC);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 7);
            }
            if (scene->frame_10 == 0x28)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xE);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 0xA);
            }
            if (scene->frame_10 == 0x46)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xE);
            }
            if (scene->frame_10 == 0x6E)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0x1A);
            }
            break;
        case 17:
            if (scene->frame_10 == 1)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 0xF);
                st19_w5a4_0b_42_face_eyes_set(wp, face, 0xB);
            }
            if (scene->frame_10 == 0xE6)
            {
                st19_w5a4_0b_42_face_mouth_set(wp, face, 5);
            }
            break;
    }
    st19_w5a4_0b_42_face_update(wp, face);
    face->timer_0++;
}

void st19_w5a4_0b_42_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st19_w5a4_0b_42_face_mouth_tbl[index];
}

void st19_w5a4_0b_42_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st19_w5a4_0b_42_face_eyes_tbl[index];
}

void st19_w5a4_0b_42_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
{
    if (face->eyes_4[face->index_E + 1] != 0x7E)
    {
        if (face->eyes_4[face->index_E + 1] == 0x7F)
        {
            face->index_E = 0;
        }
        else
        {
            face->index_E++;
        }
    }
    face->shape_C = face->eyes_4[face->index_E];
    if (face->shape_C != face->prev_D)
    {
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_C, 0x2A, 0x40, 6));
    }
    face->prev_D = face->shape_C;
    if (face->mouth_8[face->index_11 + 1] != 0x7E)
    {
        if (face->mouth_8[face->index_11 + 1] == 0x7F)
        {
            face->index_11 = 0;
        }
        else
        {
            face->index_11++;
        }
    }
    face->shape_F = face->mouth_8[face->index_11];
    if (face->shape_F != face->prev_10)
    {
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_F, 0x2A, 0x40, 6));
    }
    face->prev_10 = face->shape_F;
}
