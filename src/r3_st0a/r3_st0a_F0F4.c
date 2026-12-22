#include "common.h"
#include "st0a.h"

void st0a_w5a4_0b_move(STAGE_OBJ *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    wp->anim_prev_AD        = wp->anim_AC;
    st0a_w5a4_0b_variant_tbl[wp->variant_3](wp, &Scene_work, (STAGE_FACE *)&wp->ext_3C0[0xC0]);
    st0a_face_update(wp, (STAGE_FACE *)&wp->ext_3C0[0xC0]);
    if (wp->anim_AC != wp->anim_prev_AD)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

#ifdef __wasm32__
void st0a_face_set(ST0A_VIEW *wp, STAGE_FACE *face, sint32 index);
#endif

void st0a_w5a4_0b_variant_0(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0] = 0x01400140;
            wp->scale.words[1] = 0x140;
            wp->scale.v.pad    = 0x4210;
            wp->anim_AC        = 1;
            wp->box_78         = 0;
            wp->anim_prev_AD   = 0xFF;
            st0a_face_set(wp, face, 0);
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            wp->routine_3 = 0;
            wp->routine_0++;
            break;
        case 1:
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 2)
            {
                switch (scene->frame_10)
                {
                    case 10:
                        st0a_face_set(wp, face, 1);
                        break;
                    case 40:
                        st0a_face_set(wp, face, 2);
                        break;
                    case 45:
                        wp->routine_0++;
                        break;
                }
            }
            break;
        case 2:
            if (wp->step_ctl_A7 != -1 && wp->frame_A4 >= 0x25)
            {
                Obj_pos_set(wp, 0x48, 0, 0);
            }
            if (scene->u_8.b.sub_no == 3 && scene->frame_10 == 1)
            {
                st0a_face_set(wp, face, 4);
                wp->routine_0++;
            }
            break;
        case 3:
            wp->anim_AC = 2;
            wp->routine_0++;
            break;
        case 4:
            Obj_pos_set(wp, 0x40, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_0++;
            }
            break;
        case 5:
            wp->anim_AC = 7;
            wp->routine_0++;
            break;
        case 6:
            if (scene->u_8.b.sub_no == 4)
            {
                switch (scene->frame_10)
                {
                    case 0x3C:
                        st0a_face_set(wp, face, 3);
                        break;
                    case 0x82:
                        st0a_face_set(wp, face, 4);
                        break;
                    case 0x8C:
                        wp->routine_0++;
                        break;
                }
            }
            break;
        case 7:
            wp->anim_AC = 3;
            st0a_face_set(wp, face, 5);
            wp->routine_0++;
            break;
        case 8:
            if (scene->u_8.b.sub_no == 4 && scene->frame_10 == 0x96)
            {
                st0a_face_set(wp, face, 6);
            }
            else if (scene->u_8.b.sub_no == 5 && scene->frame_10 == 1)
            {
                st0a_face_set(wp, face, 8);
                wp->routine_0++;
            }
            break;
        case 9:
            wp->anim_AC      = 4;
            wp->anim_prev_AD = 0xFF;
            if (scene->u_8.b.sub_no == 5 && scene->frame_10 == 0x6E)
            {
                wp->routine_0++;
            }
            break;
        case 10:
            if (scene->frame_10 == 0x78)
            {
                st0a_face_set(wp, face, 7);
            }
            Obj_pos_set(wp, 0xA0, 0, 0);
            if (wp->step_ctl_A7 == -1)
            {
                st0a_face_set(wp, face, 8);
                wp->routine_0++;
            }
            break;
        case 11:
            wp->anim_AC = 8;
            wp->routine_0++;
            break;
        case 12:
            if (scene->u_8.b.sub_no == 6 && scene->frame_10 == 1)
            {
                wp->anim_AC = 5;
                st0a_face_set(wp, face, 0xA);
                wp->routine_0++;
            }
            break;
        case 13:
            wp->anim_prev_AD = 0xFF;
            switch (scene->frame_10)
            {
                case 0xA:
                case 0x6E:
                case 0xC8:
                case 0x104:
                    st0a_face_set(wp, face, 9);
                    break;
                case 0x15E:
                    st0a_face_set(wp, face, 9);
                    wp->routine_0++;
                    break;
                case 0x64:
                case 0xAA:
                case 0xF0:
                case 0x136:
                    st0a_face_set(wp, face, 0xA);
                    break;
            }
            break;
        case 14:
            if (scene->u_8.b.sub_no == 6 && scene->frame_10 == 0x168)
            {
                st0a_face_set(wp, face, 0xA);
            }
            else if (scene->u_8.b.sub_no == 7 && scene->frame_10 == 0xA)
            {
                wp->routine_0++;
            }
            break;
        case 15:
            wp->anim_AC = 6;
            wp->routine_0++;
            break;
        case 16:
            if (wp->frame_A4 >= 0x12)
            {
                wp->rotation.y += 0x14;
                Obj_pos_set(wp, -0xA0, 0, 0);
            }
            break;
    }
}

#ifdef __wasm32__
void st0a_w5a4_0b_smoke_open(STAGE_OBJ *wp, ST0A_GRID_HOLDER *holder);
#endif

void st0a_w5a4_0b_variant_1(STAGE_OBJ *wp, STAGE_SCENE_WORK *scene, STAGE_FACE *face)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0] = 0x02000200;
            wp->scale.words[1] = 0x200;
            wp->scale.v.pad    = 0x4210;
            wp->anim_AC        = 0x10;
            wp->box_78         = 0;
            wp->anim_prev_AD   = 0xFF;
            st0a_face_set(wp, face, 1);
            st0a_w5a4_0b_smoke_open(wp, (ST0A_GRID_HOLDER *)face);
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            wp->routine_3 = 0;
            wp->routine_0++;
            break;
        case 1:
            if (scene->u_8.b.sub_no == 0)
            {
                switch (scene->frame_10)
                {
                    case 0x2D:
                    case 0x5F:
                        st0a_face_set(wp, face, 0);
                        break;
                    case 0x41:
                    case 0xEB:
                        st0a_face_set(wp, face, 1);
                        break;
                }
            }
            else if (scene->u_8.b.sub_no == 1 && scene->routine_7 == 1)
            {
                st0a_face_set(wp, face, 0);
                face->timer_0 = 0;
                wp->routine_0++;
            }
            break;
        case 2:
            wp->anim_AC = 0x11;
            wp->routine_0++;
            // fall through
        case 3:
            if (scene->routine_7 == 2)
            {
                wp->routine_0++;
            }
            break;
        case 4:
            face->timer_0 = 0;
            wp->anim_AC   = 0x12;
            wp->routine_0++;
            break;
        case 5:
            if (face->timer_0 >= 0x1F)
            {
                scene->routine_7 = 3;
            }
            face->timer_0++;
            if (wp->step_ctl_A7 == -1)
            {
                wp->routine_0++;
            }
            if (wp->frame_A4 >= 0x10)
            {
                Obj_pos_set(wp, -0x37, 0, 0);
            }
            break;
        case 6:
            wp->anim_AC = 0x13;
            st0a_face_set(wp, face, 2);
            wp->routine_0++;
            break;
        case 7:
            Close_EM_WORK(((ST0A_GRID_HOLDER *)face)->grid_14);
            wp->routine_0++;
            break;
        case 8: // done (retail's jump table has the entry)
            break;
    }
    if (wp->routine_0 < 6)
    {
        Model_Shadow_Trans(wp, 0x40, 0x200, 0);
    }
}

void st0a_face_set(ST0A_VIEW *wp, STAGE_FACE *face, sint32 index)
{
    face->shape_C = face->index_E = 0;
    face->shape_F = face->index_11 = 0;
    face->prev_D = face->prev_10 = -1;
    if (wp->variant_3 == 0)
    {
        face->eyes_4  = st0a_face_eyes_tbl_0[index];
        face->mouth_8 = st0a_face_mouth_tbl_0[index];
    }
    else
    {
        face->eyes_4  = st0a_face_eyes_tbl_1[index];
        face->mouth_8 = st0a_face_mouth_tbl_1[index];
    }
}

void st0a_face_update(STAGE_OBJ *wp, STAGE_FACE *face)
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

void st0a_w5a4_0b_smoke_open(STAGE_OBJ *wp, ST0A_GRID_HOLDER *holder)
{
    sint8 i;

    i                                   = 0;
    holder->grid_14                     = st0a_smoke_open_variant(wp, 3, holder->origin_18);
    *(uint8 *)&holder->grid_14->value_C = 0x3F;
    for (; i < 6; i++)
    {
        holder->origin_18[i] = wp->position;
        holder->origin_18[i].x += st0a_w5a4_0b_smoke_offset_tbl[i].x;
        holder->origin_18[i].y += st0a_w5a4_0b_smoke_offset_tbl[i].y;
        holder->origin_18[i].z += st0a_w5a4_0b_smoke_offset_tbl[i].z;
    }
}
