#include "common.h"
#include "st1b.h"

void st1b_w5a4_05_lips_eyes_show(STAGE_WORK *wp)
{
    st1b_w5a4_05_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st1b_w5a4_05_eyes[0]->id, 0x2A, 0x33, 6));
}

void st1b_w5a4_05_lips_mouth_show(STAGE_WORK *wp)
{
    st1b_w5a4_05_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st1b_w5a4_05_mouth[0]->id, 0x2A, 0x33, 6));
}

void st1b_w5a4_05_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st1b_w5a4_05_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1b_w5a4_05_eyes[0] += count;
            st1b_w5a4_05_lips_eyes_show(wp);
        }
        else if (++st1b_w5a4_05_eyes_timer[0] == p->count)
        {
            st1b_w5a4_05_eyes_S = p + 1;
            st1b_w5a4_05_lips_eyes_show(wp);
        }
    }
    p     = st1b_w5a4_05_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1b_w5a4_05_mouth[0] += count;
            st1b_w5a4_05_lips_mouth_show(wp);
        }
        else if (++st1b_w5a4_05_mouth_timer[0] == p->count)
        {
            st1b_w5a4_05_mouth_S = p + 1;
            st1b_w5a4_05_lips_mouth_show(wp);
        }
    }
}

void st1b_w5a4_05_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st1b_w5a4_05_lip_cues.cue_0->u.end != 0xFF &&
        st1b_w5a4_05_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st1b_w5a4_05_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st1b_w5a4_05_eyes[0] = st1b_w5a4_05_eyes_tbl[st1b_w5a4_05_lip_cues.cue_0->index];
        st1b_w5a4_05_lips_eyes_show(wp);
        st1b_w5a4_05_lip_cues.cue_0++;
    }
    if (st1b_w5a4_05_lip_cues.cue_4->u.end != 0xFF &&
        st1b_w5a4_05_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st1b_w5a4_05_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st1b_w5a4_05_mouth[0] = st1b_w5a4_05_mouth_tbl[st1b_w5a4_05_lip_cues.cue_4->index];
        st1b_w5a4_05_lips_mouth_show(wp);
        st1b_w5a4_05_lip_cues.cue_4++;
    }
    st1b_w5a4_05_lips_update(wp);
}

void st1b_w5a4_05_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    if (Scene_work.event_no_1 == 0x48)
    {
        st1b_w5a4_05_lip_cues.cue_0 = st1b_w5a4_05_eyes_cues_48;
        st1b_w5a4_05_lip_cues.cue_4 = st1b_w5a4_05_mouth_cues_48;
    }
    else
    {
        st1b_w5a4_05_lip_cues.cue_0 = st1b_w5a4_05_eyes_cues;
        st1b_w5a4_05_lip_cues.cue_4 = st1b_w5a4_05_mouth_cues;
    }
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st1b_w5a4_05_pose_0(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x10, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_05_pose_1(STAGE_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x11, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_05_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x12, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_05_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 0x13, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_05_main(STAGE_WORK *wp)
{
    st1b_w5a4_05_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st1b_w5a4_05_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x05.
void st1b_w5a4_05_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_w5a4_05_init(wp);
    }
    st1b_w5a4_05_main(wp);
    Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
}

// The stage's WORK_5A4 table: kind 0x06, id2 0x01.
void st1b_w5a4_06_01_move(STAGE_OBJ *wp)
{
    st1b_w5a4_06_01_tbl[wp->routine_0](wp);
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(0, 0x33, 0x37, 5));
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(0, 0x33, 0x37, 5));
}

void st1b_w5a4_06_01_init(ST1B_VIEW *wp)
{
    wp->value_4E0  = 2;
    wp->value_10   = (sint32)st1b_w5a4_06_01_box;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->vel_x_44   = 0;
    wp->vel_z_48   = 0;
    wp->life_6E    = 0;
    wp->vec_AC.z   = 0;
    wp->vec_AC.pad = 0;
    wp->box_78     = 0;
    wp->routine_1  = 0;
    wp->flags_0 |= 2;
    wp->value_4EA = (sint16)(uint16)wp->rotation.y;
    Model_work_init(wp, NULL);
    wp->value_158  = 0x02000200;
    wp->u_15C.w[0] = 0x42100200;
    EM_Char_Set(wp, 0, 0);
    wp->routine_0++;
}

#ifdef __wasm32__
void st1b_w5a4_06_01_talk_check(ST1B_TALKER *wp);
#endif

// Two actions on routine_1: 0 idles (random waits between animations), 1 talks (turns to the
// player until the message closes, then back); st1b_w5a4_06_01_talk_check starts a talk when
// the player targets this actor.
void st1b_w5a4_06_01_main(ST1B_TALKER *wp)
{
    ST1B_TALK *talk;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    talk                    = &wp->talk;
    if (wp->talk.flags_0 & 2)
    {
        st1b_w5a4_06_01_talk_check(wp);
    }
    st1b_w5a4_06_01_action_tbl[wp->routine_1](wp);
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
    if (!(talk->flags_0 & 4))
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st1b_w5a4_06_01_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

void st1b_w5a4_06_01_idle(STAGE_OBJ *wp)
{
    st1b_w5a4_06_01_idle_tbl[wp->routine_2](wp);
}

void st1b_w5a4_06_01_idle_0(STAGE_OBJ *wp)
{
    wp->anim_AC             = 0;
    wp->u_4E0.face16.prev_8 = (sint16)st1b_w5a4_06_01_wait_tbl[rand() & 0xF];
    wp->routine_2++;
}

void st1b_w5a4_06_01_idle_1(STAGE_OBJ *wp)
{
    sint16 temp_v0;

    temp_v0                 = (uint16)wp->u_4E0.face16.prev_8 - 1;
    wp->u_4E0.face16.prev_8 = temp_v0;
    if ((temp_v0 << 0x10) == 0)
    {
        wp->anim_AC = 9;
        wp->routine_2++;
    }
}

void st1b_w5a4_06_01_idle_2(ST1B_STCOM01_WORK *wp)
{
    if (wp->step_ctl_A7 < 0)
    {
        wp->routine_2 = 0;
    }
}

void st1b_w5a4_06_01_talk(ST1B_TALKER *wp)
{
    st1b_w5a4_06_01_talk_tbl[wp->talk.routine_3](wp);
}

void st1b_w5a4_06_01_talk_0(ST1B_TALKER *wp)
{
    ST1B_TALK *talk;
    uint32 turn;
    uint8 anim;
    talk        = &wp->talk;
    anim        = wp->anim_AC;
    wp->anim_AC = 0;
    wp->talk.routine_3++;
    wp->talk.angle_4 = wp->rotation.y;
    wp->talk.anim_2  = anim;
    if (Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800) < 0)
    {
        turn = -Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800);
    }
    else
    {
        turn = Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800);
    }
    turn >>= 3;
    talk->turn_6 = turn;
    Message_event_set(&wp->position, 0, 0, wp->value_C);
}

void st1b_w5a4_06_01_talk_1(ST1B_TALKER *wp)
{
    wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                     wp->rotation.y, wp->talk.turn_6)) &
                     0xFFF;
    if (Moji_flag & 0x200000)
    {
        wp->anim_AC = 9;
        wp->talk.routine_3++;
    }
    if (Message_event[0] == 0)
    {
        wp->talk.routine_3 = 3;
        wp->anim_AC        = 0;
        wp->talk.flags_0 &= ~4;
    }
}

void st1b_w5a4_06_01_talk_2(ST1B_TALKER *wp)
{
    wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                     wp->rotation.y, wp->talk.turn_6)) &
                     0xFFF;
    if (wp->step_ctl_A7 < 0)
    {
        wp->anim_AC = 0;
        wp->talk.routine_3--;
    }
    if (Message_event[0] == 0)
    {
        wp->talk.routine_3 = 3;
        wp->anim_AC        = 0;
        wp->talk.flags_0 &= ~4;
    }
}

void st1b_w5a4_06_01_talk_3(ST1B_TALKER *wp)
{
    sint16 turn;
    turn = Muku_angle(wp->talk.angle_4, wp->rotation.y, wp->talk.turn_6);
    if (turn == 0 || Sce_flag_test(0x4E))
    {
        wp->routine_1 = 1;
        wp->anim_AC   = wp->talk.anim_2;
        wp->talk.flags_0 |= 2;
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
    }
}

void st1b_w5a4_06_01_talk_check(ST1B_TALKER *wp)
{
    ST1B_TALKER *target;

    target = STAGE_PL.target_184;
    if (target == wp)
    {
        target->routine_1      = 1;
        target->talk.routine_3 = 0;
        target->talk.flags_0 |= 4;
        target->talk.flags_0 &= ~2;
    }
}

void st1b_w5a4_06_00_lips_eyes_show(STAGE_WORK *wp)
{
    st1b_w5a4_06_00_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010,
                  Uv_cell_offset(st1b_w5a4_06_00_eyes[0]->id, 0x33, 0x37, 5));
}

void st1b_w5a4_06_00_lips_mouth_show(STAGE_WORK *wp)
{
    st1b_w5a4_06_00_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012,
                  Uv_cell_offset(st1b_w5a4_06_00_mouth[0]->id, 0x33, 0x37, 5));
}

void st1b_w5a4_06_00_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st1b_w5a4_06_00_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1b_w5a4_06_00_eyes[0] += count;
            st1b_w5a4_06_00_lips_eyes_show(wp);
        }
        else if (++st1b_w5a4_06_00_eyes_timer[0] == p->count)
        {
            st1b_w5a4_06_00_eyes_S = p + 1;
            st1b_w5a4_06_00_lips_eyes_show(wp);
        }
    }
    p     = st1b_w5a4_06_00_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1b_w5a4_06_00_mouth[0] += count;
            st1b_w5a4_06_00_lips_mouth_show(wp);
        }
        else if (++st1b_w5a4_06_00_mouth_timer[0] == p->count)
        {
            st1b_w5a4_06_00_mouth_S = p + 1;
            st1b_w5a4_06_00_lips_mouth_show(wp);
        }
    }
}

void st1b_w5a4_06_00_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st1b_w5a4_06_00_lip_cues.cue_0->u.end != 0xFF &&
        st1b_w5a4_06_00_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st1b_w5a4_06_00_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st1b_w5a4_06_00_eyes[0] = st1b_w5a4_06_00_eyes_tbl[st1b_w5a4_06_00_lip_cues.cue_0->index];
        st1b_w5a4_06_00_lips_eyes_show(wp);
        st1b_w5a4_06_00_lip_cues.cue_0++;
    }
    if (st1b_w5a4_06_00_lip_cues.cue_4->u.end != 0xFF &&
        st1b_w5a4_06_00_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st1b_w5a4_06_00_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st1b_w5a4_06_00_mouth[0] = st1b_w5a4_06_00_mouth_tbl[st1b_w5a4_06_00_lip_cues.cue_4->index];
        st1b_w5a4_06_00_lips_mouth_show(wp);
        st1b_w5a4_06_00_lip_cues.cue_4++;
    }
    st1b_w5a4_06_00_lips_update(wp);
}

void st1b_w5a4_06_00_init(STAGE_OBJ *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    if (Scene_work.event_no_1 == 0x48)
    {
        st1b_w5a4_06_00_lip_cues.cue_0 = st1b_w5a4_06_00_eyes_cues_48;
        st1b_w5a4_06_00_lip_cues.cue_4 = st1b_w5a4_06_00_mouth_cues_48;
    }
    else
    {
        st1b_w5a4_06_00_lip_cues.cue_0 = st1b_w5a4_06_00_eyes_cues;
        st1b_w5a4_06_00_lip_cues.cue_4 = st1b_w5a4_06_00_mouth_cues;
    }
    wp->scale.words[0] = 0x02000200;
    wp->scale.words[1] = 0x42100200;
    wp->routine_0++;
}

void st1b_w5a4_06_00_pose_0(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_06_00_pose_1(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
    }
    Obj_pos_set(wp, 0x3D, 0, 0);
}

void st1b_w5a4_06_00_pose_2(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 3, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_06_00_pose_3(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_06_00_pose_4(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_06_00_pose_5(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 7, 0);
            wp->timer_C = 0x50;
            wp->routine_2++;
            break;
        case 2:
            wp->position_fixed.v.x += 0x3AEE;
            wp->position_fixed.v.y += 0x39DCC;
            if (--wp->timer_C == 0)
            {
                wp->routine_2++;
            }
            break;
        case 3:
            EM_Char_Set(wp, 8, 0);
            wp->rot_y_56 -= 0x400;
            wp->routine_2++;
            break;
        case 4:
            if (*wp->anim_98 == 0x11)
            {
                wp->timer_C = 0x16;
                wp->routine_2++;
            }
            break;
        case 5:
            if (--wp->timer_C == 0)
            {
                wp->routine_2++;
            }
            wp->position_fixed.v.z -= 0x32000;
            break;
        case 1:
        case 6:
            break;
    }
}

void st1b_w5a4_06_00_pose_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st1b_w5a4_06_00_main(STAGE_WORK *wp)
{
    st1b_w5a4_06_00_pose_tbl[wp->routine_1](wp);
    if (wp->value_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st1b_w5a4_06_00_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x06, id2 0x00.
void st1b_w5a4_06_00_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1b_w5a4_06_00_init(wp);
    }
    st1b_w5a4_06_00_main(wp);
    if (wp->routine_1 != 0 && wp->routine_1 != 5)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}
