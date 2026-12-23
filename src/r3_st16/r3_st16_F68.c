#include "common.h"
#include "st16.h"

void st16_em0a_31_pose_1(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            if (--wp->u_E.angle < -0x31F)
            {
                wp->routine_2++;
            }
            break;
        case 1:
            if (++wp->u_E.angle >= -0x30C)
            {
                wp->routine_2--;
            }
            break;
        case 2:
            wp->u_E.angle = -0x44C;
            wp->routine_2++;
            break;
        case 3:
            wp->u_E.angle -= 6;
            if (wp->u_E.angle < -0x12BF)
            {
                Fade_start(0xB);
                wp->routine_2++;
            }
            break;
        case 4:
            wp->u_E.angle -= 6;
            if (wp->u_E.angle < -0x176F)
            {
                wp->routine_2 = 7;
            }
            break;
        case 5:
            wp->u_E.angle  = -0x4E2;
            wp->position.x = 0x3E8;
            wp->position.z = 0xAF0;
            wp->routine_2++;
            break;
        case 6:
            wp->position.z -= 8;
            if (wp->position.z < -0x12B)
            {
                wp->routine_2++;
            }
            break;
        case 7:
            break;
    }
}

void st16_em0a_31_pose_2(void)
{
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A, id2 0x31.
void st16_em0a_31_move(STAGE_WORK *wp)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0] = 0x2000200;
            wp->scale.words[1] = 0x200;
            wp->box_78         = 0;
            wp->value_10       = 0;
            wp->scale.v.pad    = 0x4210;
            wp->routine_0++;
            break;
        case 1:
            break;
        case 2:
            wp->position.y = wp->u_E.angle;
            st16_em0a_31_pose_tbl[wp->routine_1](wp);
            break;
    }
    EM_Char_Set(wp, 0, 0);
}

void st16_w5a4_06_31_pose_0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    Model_key_unpack(wp);
    EM_World_Pos_Calc(wp);
}

void st16_w5a4_06_31_pose_2(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    EM_Char_Move(wp);
}

void st16_w5a4_06_31_main(STAGE_OBJ *wp)
{
    st16_w5a4_06_31_pose_tbl[wp->routine_1](wp);
}

// The stage's WORK_5A4 table: kind 0x06, id2 0x31.
void st16_w5a4_06_31_move(STAGE_OBJ *wp)
{
    STAGE_FACE *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0]  = 0x2000200;
        wp->scale.words[1]  = 0x200;
        wp->scale.v.pad     = 0x4210;
        wp->box_78          = 0;
        wp->anim_AC         = 0;
        wp->anim_prev_AD    = 0xFF;
        face->start_frame_2 = 0;
        face->timer_0       = 0;
        st16_w5a4_06_31_face_eyes_set(wp, face, 0);
        st16_w5a4_06_31_face_mouth_set(wp, face, 0);
        wp->routine_0++;
    }
    st16_w5a4_06_31_main(wp);
    if (STAGE_SCENE_BYTE(8) == 1)
    {
        switch (STAGE_SCENE_BYTE(9))
        {
            case 0:
                if (face->timer_0 == 0xA)
                {
                    if (STAGE_SCENE_BYTE(0xA) == 0)
                    {
                        st16_w5a4_06_31_face_mouth_set(wp, face, 1);
                        st16_w5a4_06_31_face_eyes_set(wp, face, 1);
                    }
                    else
                    {
                        st16_w5a4_06_31_face_mouth_set(wp, face, 3);
                        st16_w5a4_06_31_face_eyes_set(wp, face, 1);
                    }
                }
                break;
            case 1:
                switch (face->timer_0)
                {
                    case 0x32:
                        st16_w5a4_06_31_face_mouth_set(wp, face, 0);
                        break;
                    case 0x3C:
                        st16_w5a4_06_31_face_eyes_set(wp, face, 1);
                        break;
                }
                break;
        }
        st16_w5a4_06_31_face_update(wp, face);
        face->timer_0++;
    }
}

void st16_w5a4_06_31_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st16_w5a4_06_31_face_eyes_tbl[index];
}

void st16_w5a4_06_31_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st16_w5a4_06_31_face_mouth_tbl[index];
}

void st16_w5a4_06_31_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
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
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_C, 0x33, 0x37, 5));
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
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_F, 0x33, 0x37, 5));
    }
    face->prev_10 = face->shape_F;
}

void st16_em27_31_init(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0x4210;
    wp->rotation.z     = 0;
    wp->rotation.x     = 0;
    wp->rotation.y     = 0;
    wp->box_78         = 0;
    wp->flags_0 |= 3;
    wp->routine_0++;
    st16_em27_31_main(wp);
    wp->rotation.z = 0xB4;
}

void st16_em27_31_main(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        if (STAGE_SCENE_BYTE(8) == 1)
        {
            if (STAGE_SCENE_BYTE(9) == STAGE_SCENE_BYTE(8) && STAGE_SCENE_WORD(0x10) == 8)
            {
                wp->u_C.b.byte_C = 1;
                Model_work_init(wp, &wp->u_C.b.byte_C);
                EM_Char_Set(wp, 1, 0);
                wp->rotation.z = 0;
                wp->routine_1++;
            }
        }
        else
        {
            wp->u_C.b.byte_C = 0;
            Model_work_init(wp, &wp->u_C.b.byte_C);
            EM_Char_Set(wp, 0, 0);
        }
    }
}

void st16_em27_31_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x27, id2 0x31.
void st16_em27_31_move(STAGE_WORK *wp)
{
    st16_em27_31_tbl[wp->routine_0](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st16_em0a_32_pose_0(void)
{
}

void st16_em0a_32_pose_1(void)
{
}

void st16_em0a_32_pose_2(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->rotation.y += 4;
            if (wp->rotation.y >= 0xC42)
            {
                wp->routine_2++;
            }
            break;
        case 1:
            wp->rotation.x--;
            wp->rotation.y += 4;
            if (wp->rotation.x < -0x1D)
            {
                wp->routine_2++;
            }
            break;
        case 2:
            wp->u_C.timer = 0x46;
            wp->routine_2++;
            break;
        case 3:
            if (--wp->u_C.timer == 0)
            {
                wp->u_C.timer        = 0x40;
                st16_em0a_32_flame_0 = st16_jet_flame_open(wp, 0x14A, 0xA, 0x244, 0);
                st16_em0a_32_flame_1 = st16_jet_flame_open(wp, -0x14A, 0xA, 0x244, 0);
                wp->routine_2++;
            }
            break;
        case 4:
            if (--wp->u_C.timer == 0)
            {
                st16_em0a_32_flame_0->routine_0 = 2;
                st16_em0a_32_flame_1->routine_0 = 2;
                st16_em0a_32_flame_0            = st16_jet_flame_open(wp, 0x14A, 0xA, 0x244, 1);
                st16_em0a_32_flame_1            = st16_jet_flame_open(wp, -0x14A, 0xA, 0x244, 1);
                wp->u_C.timer                   = 0x20;
                wp->routine_2++;
            }
            break;
        case 5:
            if (--wp->u_C.timer == 0)
            {
                wp->u_C.timer                   = 0x28;
                st16_em0a_32_flame_0->routine_0 = 2;
                st16_em0a_32_flame_1->routine_0 = 2;
                st16_em0a_32_flame_0            = st16_jet_flame_open(wp, 0x14A, 0xA, 0x244, 2);
                st16_em0a_32_flame_1            = st16_jet_flame_open(wp, -0x14A, 0xA, 0x244, 2);
                wp->routine_2++;
                if (STAGE_GAME_SCE_NO != 7 || Sce_flag_test(0x21) == 0)
                {
                    Fade_start(0xB);
                }
            }
            break;
        case 6:
            wp->position.y -= 2;
            wp->position.x += 0x18;
            wp->rotation.z -= 0x10;
            Obj_pos_set(wp, 0x900, -0xFA, 0);
            if (--wp->u_C.timer == 0)
            {
                st16_em0a_32_flame_0->routine_0 = 2;
                st16_em0a_32_flame_1->routine_0 = 2;
                wp->position.x                  = -0x12AC;
                wp->position.y                  = -0x76C;
                wp->position.z                  = 0x118;
                wp->routine_2++;
            }
            break;
        case 7:
            break;
    }
}

void st16_em0a_32_pose_3(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->position.x  = -0x12AC;
            wp->position.y  = -0x76C;
            wp->rotation_54 = 0;
            wp->rot_y_56    = 0;
            wp->position.z  = 0x118;
            wp->routine_2++;
            break;
        case 1:
            wp->position.y += 3;
            break;
    }
}

// The stage's EM (0x3C0-byte slot) table: kind 0x0A, id2 0x32.
void st16_em0a_32_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->scale.words[0] = 0x2000200;
        wp->scale.words[1] = 0x200;
        wp->rotation.z     = 0;
        wp->rotation.x     = 0;
        wp->rotation.y     = 0;
        wp->box_78         = 0;
        wp->value_10       = 0;
        wp->scale.v.pad    = 0x4210;
        wp->flags_0 |= 2;
        Model_work_init(wp, NULL);
        EM_Char_Set(wp, 0, 0);
        wp->rotation.y = 0x800;
        wp->routine_0++;
    }
    st16_em0a_32_pose_tbl[wp->routine_1](wp);
    EM_Char_Move(wp);
}

void st16_w5a4_06_32_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
    if (STAGE_SCENE_BYTE(8) == 1)
    {
        if (STAGE_SCENE_BYTE(9) == STAGE_SCENE_BYTE(8))
        {
            EM_Char_Move(wp);
        }
        else
        {
            Model_key_unpack(wp);
            EM_World_Pos_Calc(wp);
        }
    }
}

void st16_nop(void)
{
}

void st16_w5a4_06_32_main(STAGE_OBJ *wp)
{
    st16_w5a4_06_32_pose_tbl[wp->routine_1](wp);
}

// The stage's WORK_5A4 table: kind 0x06, id2 0x32.
void st16_w5a4_06_32_move(STAGE_OBJ *wp)
{
    STAGE_FACE *face;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    face                    = &wp->u_4E0.face;
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, NULL);
        wp->scale.words[0]  = 0x2000200;
        wp->scale.words[1]  = 0x200;
        wp->scale.v.pad     = 0x4210;
        wp->box_78          = 0;
        wp->anim_AC         = 0;
        wp->anim_prev_AD    = 0xFF;
        face->start_frame_2 = 0;
        face->timer_0       = 0;
        st16_w5a4_06_32_face_eyes_set(wp, face, 0);
        st16_w5a4_06_32_face_mouth_set(wp, face, 0);
        wp->routine_0++;
    }
    st16_w5a4_06_32_main(wp);
    if (STAGE_SCENE_BYTE(8) == 1)
    {
        switch (STAGE_SCENE_BYTE(9))
        {
            case 0:
                switch (face->timer_0)
                {
                    case 0x28:
                        st16_w5a4_06_32_face_mouth_set(wp, face, 1);
                        st16_w5a4_06_32_face_eyes_set(wp, face, 1);
                        break;
                    case 0x78:
                        st16_w5a4_06_32_face_mouth_set(wp, face, 0);
                        break;
                }
                break;
            case 1:
                switch (face->timer_0)
                {
                    case 0xAA:
                        st16_w5a4_06_32_cut_1_face_mouth_set(wp, face, 1);
                        st16_w5a4_06_32_cut_1_face_eyes_set(wp, face, 1);
                        break;
                    case 0xDC:
                        st16_w5a4_06_32_face_mouth_set(wp, face, 0);
                        break;
                }
                break;
        }
        st16_w5a4_06_32_face_update(wp, face);
        face->timer_0++;
    }
}

void st16_w5a4_06_32_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st16_w5a4_06_32_face_eyes_tbl[index];
}

void st16_w5a4_06_32_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st16_w5a4_06_32_face_mouth_tbl[index];
}

void st16_w5a4_06_32_cut_1_face_eyes_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_E = 0;
    face->shape_C = 0;
    face->prev_D  = -1;
    face->eyes_4  = st16_w5a4_06_32_cut_1_face_eyes_tbl[index];
}

void st16_w5a4_06_32_cut_1_face_mouth_set(STAGE_OBJ *wp, STAGE_FACE *face, sint32 index)
{
    face->index_11 = 0;
    face->shape_F  = 0;
    face->prev_10  = -1;
    face->mouth_8  = st16_w5a4_06_32_cut_1_face_mouth_tbl[index];
}

void st16_w5a4_06_32_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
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
        Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(face->shape_C, 0x33, 0x37, 5));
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
        Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(face->shape_F, 0x33, 0x37, 5));
    }
    face->prev_10 = face->shape_F;
}

void st16_em27_32_init(STAGE_OBJ *wp)
{
    wp->scale.words[0] = 0x2000200;
    wp->scale.words[1] = 0x200;
    wp->scale.v.pad    = 0x4210;
    wp->rotation.z     = 0;
    wp->rotation.x     = 0;
    wp->rotation.y     = 0;
    wp->box_78         = 0;
    wp->flags_0 |= 3;
    wp->routine_0++;
    st16_em27_32_main(wp);
    wp->rotation.z = 0xB4;
}

void st16_em27_32_main(STAGE_OBJ *wp)
{
    if (wp->routine_1 == 0)
    {
        if (STAGE_SCENE_BYTE(8) == 1)
        {
            if (STAGE_SCENE_BYTE(9) == STAGE_SCENE_BYTE(8))
            {
                wp->u_C.b.byte_C = 1;
                Model_work_init(wp, &wp->u_C.b.byte_C);
                EM_Char_Set(wp, 1, 0);
                wp->rotation.z = 0;
                wp->routine_1++;
            }
        }
        else
        {
            wp->u_C.b.byte_C = 0;
            Model_work_init(wp, &wp->u_C.b.byte_C);
            EM_Char_Set(wp, 0, 0);
        }
    }
}

void st16_em27_32_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

// The stage's EM (0x3C0-byte slot) table: kind 0x27, id2 0x32.
void st16_em27_32_move(STAGE_WORK *wp)
{
    st16_em27_32_tbl[wp->routine_0](wp);
    Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void st16_jet_flame_spark_main(STAGE_FX *wp)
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

void st16_jet_flame_spark(STAGE_FX *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->routine_0++;
    }
    st16_jet_flame_spark_main(wp);
}

void st16_jet_flame_charge_init(STAGE_FX *wp)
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
    wp->value_3C.value = 0xFFFF0000;
    wp->routine_0++;
}

void st16_jet_flame_charge_main(STAGE_FX *wp)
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
    wp->u_22 = st16_jet_flame_charge_uv_tbl[wp->h_26].u;
    wp->v_23 = st16_jet_flame_charge_uv_tbl[wp->h_26].v;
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

void st16_jet_flame_charge(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st16_jet_flame_charge_init(wp);
        }
        st16_jet_flame_charge_main(wp);
    }
    else
    {
        st16_jet_flame_spark(wp);
    }
}

void st16_jet_flame_burn_init(STAGE_FX *wp)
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

void st16_jet_flame_burn_main(STAGE_FX *wp)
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
    wp->u_22 = st16_jet_flame_burn_uv_tbl[wp->h_26].u;
    wp->v_23 = st16_jet_flame_burn_uv_tbl[wp->h_26].v;
    wp->w_24 = st16_jet_flame_burn_uv_tbl[wp->h_26].w;
}

void st16_jet_flame_burn(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st16_jet_flame_burn_init(wp);
        }
        st16_jet_flame_burn_main(wp);
    }
}

void st16_jet_flame_puff_main(STAGE_FX *wp)
{
    sint8 frame;

    frame = ++wp->type_F;
    if (frame == 8)
    {
        Close_EFFECT_WORK(wp);
        return;
    }
    wp->color_18 = st16_jet_flame_puff_color_tbl[frame];
    wp->w_24 += 0x10;
    if (wp->w_24 > 0x120)
    {
        wp->w_24 = 0x120;
    }
}

void st16_jet_flame_puff(STAGE_FX *wp)
{
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 2;
        wp->routine_0++;
    }
    st16_jet_flame_puff_main(wp);
}

void st16_jet_flame_blast_init(STAGE_FX *wp)
{
    wp->routine_0++;
}

void st16_jet_flame_blast_main(STAGE_FX *wp)
{
    STAGE_MATRIX m;
    STCOM_SVECTOR v;
    STCOM_SVECTOR out;
    STAGE_OBJ *parent;
    uint16 rot;
    STAGE_FX *ep;

    parent = wp->u_28.object;
    rot    = parent->rotation.y;
    v.x    = wp->x_2C.words.fraction;
    v.y    = wp->x_2C.words.integer;
    v.z    = wp->y_30.words.fraction;
    STAGE_MATRIX_IDENTITY_SCALAR(m.w);
    RotMatrixY((sint16)rot, &m.m);
    ApplyMatrixSV(&m.m, &v, &out);
    ep = (STAGE_FX *)Open_EFFECT_WORK();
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
    ep = (STAGE_FX *)Open_EFFECT_WORK();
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

void st16_jet_flame_blast(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        if (wp->routine_0 == 0)
        {
            st16_jet_flame_blast_init(wp);
        }
        st16_jet_flame_blast_main(wp);
    }
    else
    {
        st16_jet_flame_puff(wp);
    }
}

void st16_nop_2c50(void)
{
}

void st16_jet_flame_puffs(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        st16_nop_2c50();
    }
    else
    {
        st16_jet_flame_puff(wp);
    }
}

void st16_jet_flame_move(STAGE_FX *wp)
{
    if (wp->routine_0 == 2)
    {
        Close_EFFECT_WORK(wp);
    }
    else
    {
        st16_jet_flame_tbl[wp->variant_3](wp);
    }
}

STAGE_FX *st16_jet_flame_open(STAGE_OBJ *parent, sint16 angle, sint16 radius, sint16 height,
                        uint8 variant)
{
    STAGE_FX *ep;

    ep = (STAGE_FX *)Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0             = 1;
        ep->kind_2              = 6;
        ep->variant_3           = variant;
        ep->timer_D             = 0;
        ep->u_28.object         = parent;
        ep->x_2C.words.fraction = angle;
        ep->x_2C.words.integer  = radius;
        ep->y_30.words.fraction = height;
        return ep;
    }
    return NULL;
}
