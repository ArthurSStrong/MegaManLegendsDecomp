#include "common.h"
#include "st05.h"

void st05_w50_1e_move(STAGE_OBJ *wp)
{
    st05_w50_1e_tbl[wp->routine_0](wp);
    wp->vel_z_48.value = 0;
}

void st05_w50_1e_init(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale;
    sint32 y;

    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[3] = 0;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    scale.x = scale.y = scale.z = 0x400;
    ScaleMatrix(&wp->matrix.m, &scale);
    y             = Scr_height_calc(&wp->pos_38, NULL, 0, wp->index_1);
    wp->color_40  = 0x808080;
    wp->pos_38.y  = y - 0xA;
    wp->model_10  = st05_w50_1e_model;
    wp->value_48  = 0;
    wp->value_4C  = 0;
    wp->routine_1 = 0;
    wp->routine_0++;
}

void st05_w50_1e_main(STAGE_OBJ50 *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (!Sce_flag_test(0x670))
    {
        if (wp->u_C.b.hi != 0)
        {
            wp->u_C.b.hi--;
        }
        else if (wp->u_C.b.lo == 0)
        {
            wp->routine_1 = 0;
            wp->routine_0++;
            Sce_flag_on(0x670);
            return;
        }
        else
        {
            wp->u_C.b.lo--;
            wp->u_C.b.hi = 0x3C;
        }
    }
    if (pl->target_184 == wp)
    {
        wp->routine_1 = 0xA;
        wp->routine_0++;
        Sce_flag_on(0x670);
        return;
    }
    Set_Atari(&wp->pos_38, 0x28, 0, 0x8000, wp->index_1, &wp->value_48, 0x4000000, 0, 0x80);
}

void st05_w50_1e_close(ST05_PRIZE *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_CAM *cam;
    STCOM_EFFECT *fx;

    cam = &Sce_camera_work;
    pl  = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            if (Player_control_off(pl) != 0 && Camera_moving() == 0)
            {
                wp->routine_1++;
            }
            break;
        case 1:
            Sce_camera_start(0, 0, 0);
            cam->pos_10 = wp->pos_38.x << 16;
            cam->pos_14 = wp->pos_38.y << 16;
            cam->pos_18 = wp->pos_38.z << 16;
            cam->rot_40 = st05_w50_1e_cam_rot_tbl[wp->variant_3][wp->value_E].x << 16;
            cam->rot_44 = st05_w50_1e_cam_rot_tbl[wp->variant_3][wp->value_E].y << 16;
            cam->rot_48 = st05_w50_1e_cam_rot_tbl[wp->variant_3][wp->value_E].z << 16;
            wp->routine_1++;
            break;
        case 2:
            if (Camera_moving() == 0)
            {
                wp->timer_C = 0x1E;
                wp->routine_1++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_1++;
            }
            break;
        case 4:
            fx = Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0           = 5;
                fx->kind_2            = 0x80;
                fx->variant_3         = 0x41;
                fx->sprite.position   = wp->pos_38;
                fx->sprite.position.y = wp->pos_38.y - 0x32;
                Sound_call(0xA4, 0, 0);
                if (wp->variant_3 == 0)
                {
                    Map_obj_hit_damage(Scr_cell_get(&wp->pos_38) | 0xF0000, 10000);
                }
                else if (wp->variant_3 == 1)
                {
                    Map_obj_hit_damage(Scr_cell_get(&wp->pos_38) | 0xF0000, 10000);
                    Sce_flag_on(0x671);
                }
                else if (wp->variant_3 == 2)
                {
                    Map_obj_hit_damage(
                        Scr_cell_get(&st05_w50_1e_cell_pos_tbl[wp->value_E]) | 0xF0000, 10000);
                    Sce_flag_on(0x672);
                }
                st05_w50_1e_clear_check();
                wp->fx_44 = fx;
                wp->flags_0 &= ~2;
                wp->routine_1++;
            }
            break;
        case 5:
            fx = wp->fx_44;
            if ((sint8)fx->flags_0 == 0) // a signed byte test (lb)
            {
                Message_event_set(&wp->pos_38, 2, 0, wp->variant_3 != 0 ? 0x41 : 0x3E);
                wp->routine_1++;
            }
            break;
        case 6:
            if (Message_event[0] == 0)
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_1++;
            }
            break;
        case 10:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0   = 3;
                pl->routine_1   = 0;
                pl->demo_seq_no = 0x30;
                pl->value_C     = 0;
                wp->routine_1++;
            }
            break;
        case 11:
            pl->demo_seq_no = 0x34;
            wp->timer_C     = 0x10;
            wp->routine_1++;
            break;
        case 12:
            if (wp->timer_C != 0)
            {
                wp->timer_C--;
            }
            else
            {
                wp->flags_0 &= ~2;
            }
            if (pl->step_ctl < 0)
            {
                wp->routine_1++;
            }
            break;
        case 13:
            Message_event_set(&wp->pos_38, 2, 0,
                              (Sce_flag_test(0x671) || Sce_flag_test(0x672)) ? 0x40 : 0x3F);
            wp->routine_1++;
            break;
        case 14:
            if (!(Moji_flag & 0x08000000))
            {
                if (wp->variant_3 == 1)
                {
                    Sce_flag_on(0x671);
                }
                else if (wp->variant_3 == 2)
                {
                    Sce_flag_on(0x672);
                }
                st05_w50_1e_clear_check();
                wp->routine_1++;
            }
            break;
        case 7:
        case 15:
            if (Camera_moving() == 0)
            {
                Player_control_on(pl);
                pl->flags_0 |= 2;
                Close_WORK_50(wp);
                Sce_flag_off(0x670);
            }
            break;
        case 20:
            break;
    }
}

// Once both targets (flags 0x671 and 0x672) are broken, sets the result flags and lights.
sint32 st05_w50_1e_clear_check(void)
{
    if (Sce_flag_test(0x671) && Sce_flag_test(0x672))
    {
        if (!Sce_flag_test(0x575) || !Sce_flag_test(0x576))
        {
            if (Sce_flag_test(0x575))
            {
                Sce_light_add(4);
            }
            else if (!Sce_flag_test(0x576))
            {
                Sce_light_add(5);
            }
            else
            {
                Sce_light_add(4);
            }
            Sce_flag_on(0x205);
            Sce_flag_select(0x2E6);
        }
        else
        {
            Sce_light_add(8);
            Sce_flag_select(0x2E5);
        }
        Sce_flag_off(0x7E0);
        Sce_flag_off(0x236);
        Sce_flag_on(0x206);
        Game_work.warp_flag = 1;
        return 1;
    }
    return 0;
}

void st05_w50_23_move(STAGE_OBJ *wp)
{
    st05_w50_23_tbl[wp->routine_0](wp);
}

void st05_w50_23_init(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR unused; // unused: reserves the frame's 0x10 extra bytes

    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    STAGE_MATRIX_IDENTITY(wp->matrix.words);
    RotMatrixY(wp->value_F << 10, &wp->matrix.m);
    st05_w50_23_matrix_set(wp);
    wp->color_40  = 0x808080;
    wp->model_10  = st05_w50_23_model;
    wp->value_48  = 0;
    wp->value_4C  = 0;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_0++;
}

void st05_w50_23_main(STAGE_OBJ50 *wp)
{
    sint16 floor;
    sint16 y;

    STAGE_MATRIX_IDENTITY(wp->matrix.words);
    switch (wp->routine_1)
    {
        case 0:
            wp->value_4C = 0x400000;
            wp->value_48 = wp->pos_38.y << 16;
            wp->routine_1++;
            // fall through
        case 1:
            floor = Scr_point_height(&wp->pos_38) - 0x14;
            wp->value_48 -= wp->value_4C;
            wp->pos_38.y = y = ((STAGE_FIXED *)&wp->value_48)->words.integer;
            wp->value_4C -= 0x40000;
            if (floor < y)
            {
                RotMatrixX(0x400, &wp->matrix.m);
                wp->pos_38.y  = floor;
                wp->routine_2 = 0;
                wp->routine_0++;
            }
            else
            {
                RotMatrixX(wp->routine_2 << 4, &wp->matrix.m);
                RotMatrixY(wp->routine_2 << 4, &wp->matrix.m);
                wp->routine_2 += 0xD;
            }
            break;
    }
    st05_w50_23_matrix_set(wp);
}

void st05_w50_23_state_2(STAGE_OBJ50 *wp)
{
    if (STAGE_PL.target_184 == wp)
    {
        wp->routine_1 = 0;
        wp->routine_0++;
    }
    Set_Atari(&wp->pos_38, 0x28, 0, 0x8000, wp->index_1, &wp->value_48, 0x4000000, 0, 0x80);
    wp->value_48 = 0;
}

void st05_w50_23_close(STAGE_OBJ50 *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->value_C   = 0;
                wp->routine_2 = 0;
                wp->routine_1++;
            }
            break;
        case 1:
            pl->demo_seq_no = 0x34;
            wp->routine_2   = 0;
            wp->routine_1++;
            break;
        case 2:
            if (wp->routine_2 > 0x10)
            {
                wp->routine_2 = 0;
                wp->flags_0 &= ~2;
                wp->routine_1++;
            }
            else
            {
                wp->routine_2++;
            }
            break;
        case 3:
            if (pl->step_ctl < 0)
            {
                Message_event_set(&wp->pos_38, 2, 0, 0x45);
                Sce_flag_on(0x546);
                wp->routine_1++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                Player_control_on(pl);
                Close_WORK_50(wp);
            }
            break;
    }
}

void st05_w50_23_matrix_set(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale;

    scale.x = scale.y = scale.z = 0x200;
    scale.pad                   = 0;
    ScaleMatrix(&wp->matrix.m, &scale);
}

void st05_shl1f_open(ST05_RACE *wp, sint32 x, sint32 z, uint8 variant, uint8 flag, uint8 value)
{
    ST05_PROP *obj;

    obj = (ST05_PROP *)Open_SHL_WORK();
    if (obj != NULL)
    {
        obj->flags_0    = 1;
        obj->kind_2     = 0x1F;
        obj->position.y = -1;
        obj->variant_3  = variant;
        obj->value_C    = 0;
        obj->position.x = x;
        obj->position.z = z;
        if (variant < 4 && flag == 0)
        {
            obj->rotation.y = 0x400;
        }
        else
        {
            obj->rotation.y = 0;
        }
        obj->value_E = wp->index_1;
        obj->value_F = value;
    }
}

void st05_w50_32_props_open(ST05_RACE *wp)
{
    ST05_ITEM *item;
    ST05_SPOT_POS *pos;
    sint32 i;

    item = st05_w50_32_course_tbl[wp->course_no_F].items_0;
    for (i = 0; item->x_0 != 0; i++, item++)
    {
        if (item->flag_5 == 0)
        {
            st05_shl1f_open(wp, item->x_0, item->z_2, item->variant_4, 0, i);
        }
        else
        {
            st05_shl1f_open(wp, item->x_0, item->z_2, item->variant_4, item->flag_5, i);
        }
    }
    pos = st05_w50_32_course_tbl[wp->course_no_F].spots_4;
    while (pos->x_0 != 0)
    {
        st05_shl1f_open(wp, pos->x_0, pos->z_2, 4, 0, 0);
        pos++;
    }
}

void st05_w50_32_pl_set(ST05_RACE *wp)
{
    sint16 x;
    sint16 z;

    Player_work.routine_0 = 3;
    Player_work.routine_1 = 1;
    Player_work.flags_bd |= 0x10;
    x                    = st05_w50_32_prize_tbl[wp->course_no_F].x_18;
    STAGE_PL.pos_438.y   = -1;
    STAGE_PL.pos_438.x   = x;
    z                    = st05_w50_32_prize_tbl[wp->course_no_F].z_1A;
    STAGE_PL.fixed_428.x = x << 16;
    STAGE_PL.fixed_428.y = 0xFFFF0000;
    STAGE_PL.rot_saved_x = 0;
    STAGE_PL.pos_438.z   = z;
    STAGE_PL.fixed_428.z = z << 16;
    STAGE_PL.rot_saved_y = st05_w50_32_prize_tbl[wp->course_no_F].angle_1C;
    STAGE_PL.rot_saved_z = 0;
    STAGE_PL.demo_seq_no = 0;
}

// A for (;;) loop that returns 0 at the end marker and breaks out to the gate check gives
// retail's unrotated loop and its item+2 induction pointer; pos = &wp->pos_14 gives the hoisted
// wp+20. A shift variable per arm (d1, d2) keeps w = variant + 1 in a3. a's sign extension is
// written into the cross-block `ext` (used by both tests), so global alloc gives the shifts a's
// register; a block-local extension would take v0 ahead of b.
sint32 st05_w50_32_gate_check(ST05_RACE *wp)
{
    STAGE_PL_VIEW *pl;
    ST05_ITEM *item;
    sint32 i;
    sint32 w;
    sint32 d1;
    sint32 d2;
    STCOM_SVECTOR *pos;
    sint32 mid;
    sint32 mid2;
    sint16 x;
    sint16 a;
    sint16 b;
    sint32 ext;

    i    = 0;
    pl   = &STAGE_PL;
    item = st05_w50_32_course_tbl[wp->course_no_F].items_0;
    pos  = &wp->pos_14;
    for (;;)
    {
        x = item->x_0;
        if (x == 0)
        {
            return 0;
        }
        w = item->variant_4 + 1;
        if (item->flag_5 == 0)
        {
            mid = (pl->position.z + pl->pos_prev_z) >> 1;
            d1  = w << 6;
            if (item->z_2 + d1 < mid || mid < item->z_2 - d1)
            {
                goto next;
            }
            a = pl->pos_prev_x; // set twice: puts a in v1
            a = x - a;
            b = x - pos->x;
        }
        else
        {
            mid2 = (pl->position.x + pl->pos_prev_x) >> 1;
            d2   = w << 6;
            if (x + d2 < mid2 || mid2 < x - d2)
            {
                goto next;
            }
            a = item->z_2 - pl->pos_prev_z;
            b = item->z_2 - pos->z;
        }
        ext = a << 16;
        ext >>= 16;
        if (ext * b < 0 || ext == 0)
        {
            break;
        }
    next:
        i++;
        item++;
    }
    if (i != wp->gate_C)
    {
        return 1;
    }
    wp->gate_C++;
    if (item[1].x_0 == 0)
    {
        return 2;
    }
    return 3;
}

void st05_w50_32_main_2_next(ST05_RACE *wp)
{
    Sound_call(0x1D, 1, 0);
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
    wp->menu_no_E = (uint8)wp->course_no_F + 1;
}

void st05_prize_set(ST05_RACE *wp)
{
    sint32 kind;
    uint32 d;
    STCOM_SVECTOR unused; // unused: retail's frame has room for it

    kind = Game_work_90[wp->course_no_F].kind_0;
    if (kind == 3)
    {
        d = (uint32)(st05_w50_32_prize_tbl[wp->course_no_F].limit_0 - (wp->time_48 & ~3)) / 15;
        Moji_amount_set(st05_w50_32_prize_tbl[wp->course_no_F].prize_10 + d * d);
    }
    else
    {
        Moji_amount_set(st05_w50_32_prize_tbl[wp->course_no_F].prize_4[kind]);
    }
}

uint8 st05_rank_insert_low(ST05_RACE *wp)
{
    sint32 i;
    sint32 j;
    sint32 k;

    for (i = 0; i < 3; i++)
    {
        if (wp->time_48 <= Game_work_84[wp->course_no_F * 3 + i].score_0)
        {
            for (j = 2; i < j; j--)
            {
                Game_work_84[wp->course_no_F * 3 + j].score_0 =
                    Game_work_84[wp->course_no_F * 3 + j - 1].score_0;
                for (k = 0; k < 4; k++)
                {
                    Game_work_84[wp->course_no_F * 3 + j].name_4[k] =
                        Game_work_84[wp->course_no_F * 3 + j - 1].name_4[k];
                }
            }
            Game_work_84[wp->course_no_F * 3 + i].score_0 = wp->time_48;
            return i;
        }
    }
    return 3;
}

void st05_w50_32_rides_close(void)
{
    STAGE_50 *slot;
    uint32 mask;
    sint32 i;

    mask = Work_50_used;
    slot = Work_50_tbl;
    for (i = 0; i < 32; i++, slot++)
    {
        if ((sint32)(mask << i) < 0)
        {
            switch (slot->kind_2)
            {
                case 0xE:
                case 0x18:
                case 0x19:
                case 0x21:
                    Ride_clear(slot);
                    Close_WORK_50(slot);
                    break;
            }
        }
    }
}

void st05_w50_32_init(ST05_RACE *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            Sound_fade_start(0x10);
            Sce_flag_on(0x7E0);
            st05_w50_32_rides_close();
            wp->routine_1++;
            break;
        case 1:
            if (Player_control_off(&Player_work))
            {
                wp->routine_1++;
            }
            break;
        case 2:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Sound_work.volume_6 = 0x50;
                Sound_call(0x1D, 1, 0);
                MojiTaskExec2(0, 0x2F);
                wp->routine_1++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                wp->menu_no_E = 0;
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
    }
}

void st05_w50_32_main_0(ST05_RACE *wp)
{
    uint8 next;
    uint8 *row;
    sint32 choice;
    sint32 msg;
    sint32 msg2;

    switch (wp->routine_2)
    {
        case 0:
            MojiTaskExec2(0, st05_w50_32_msg_tbl[wp->menu_no_E * 5]);
            wp->routine_2++;
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                choice = Moji_flag & 0xFF;
                row    = &st05_w50_32_choice_tbl[wp->menu_no_E * 5];
                next   = row[choice];
                if (next == 0xFF)
                {
                    wp->routine_1 = 0;
                    wp->routine_2 = 0;
                    wp->routine_0++;
                    break;
                }
                wp->course_no_F = next;
                Fade_start(9);
                wp->routine_2++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x18, 0x80);
                st05_w50_32_pl_set(wp);
                wp->routine_2++;
            }
            break;
        case 3:
            Fade_start(1);
            st05_w50_32_props_open(wp);
            wp->gate_C       = 0;
            wp->time_48      = 0;
            wp->stop_timer_D = 0;
            wp->routine_2++;
            break;
        case 4:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                msg = Game_work_90[wp->course_no_F].kind_0 + 0x4E;
                MojiTaskExec2(0, wp->course_no_F * 4 + msg);
                Sound_fade_start(0x10);
                wp->routine_2++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000) && Sound_fade_flags == 0)
            {
                Player_control_on(&Player_work);
                MojiTaskExec2(2, 0x39);
                msg2 = Game_work_90[wp->course_no_F].kind_0 + 0x64;
                MojiTaskExec2(3, wp->course_no_F * 4 + msg2);
                Cd_xa_play_id(0x2001000D);
                wp->routine_2 = 0;
                wp->routine_1++;
            }
            break;
    }
}

void st05_w50_32_main_1(ST05_RACE *wp)
{
    if (wp->stop_timer_D == 0)
    {
        wp->time_48++;
    }
    else
    {
        if ((sint8)(wp->stop_timer_D % 7) == 0)
        {
            Sound_call2(0x169, &Player_work.position);
        }
        wp->stop_timer_D--;
    }
    switch (st05_w50_32_gate_check(wp) & 0xFF)
    {
        case 1:
            wp->routine_2 = 0;
            wp->routine_1++;
            break;
        case 2:
            Sound_call2(0x16A, &Player_work.position);
            st05_w50_32_rank = st05_rank_insert_low(wp);
            wp->routine_1++;
            if (st05_w50_32_rank != 0)
            {
                if (Game_work_90[wp->course_no_F].kind_0 == 3 &&
                    Sce_flag_test(wp->course_no_F + 0x201) == 0)
                {
                    wp->routine_2 = 3;
                }
                else
                {
                    wp->routine_2 = 2;
                }
            }
            else
            {
                if (Game_work_90[wp->course_no_F].kind_0 == 3 &&
                    Sce_flag_test(wp->course_no_F + 0x201) == 0)
                {
                    wp->routine_2 = 5;
                }
                else
                {
                    wp->routine_2 = 4;
                }
            }
            break;
        case 3:
            Sound_call2(0x167, &Player_work.position);
            // fall through
        case 0:
            if (wp->time_48 >=
                st05_w50_32_limit_tbl[wp->course_no_F]
                    .limit_0[Game_work_90[wp->course_no_F].kind_0])
            {
                wp->routine_2 = 1;
                wp->routine_1++;
            }
            break;
    }
    if (wp->routine_1 == 2)
    {
        Moji_task_kill(2);
        Moji_task_kill(3);
        Sound_fade_start(0x40);
    }
}

void st05_w50_32_main_2_0(ST05_RACE *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_3;
    switch (temp_v1)
    {
        case 0:
            if (Player_control_off((STCOM_PL_WORK *)&Player_work) != 0)
            {
                MojiTaskExec2(0, 0x32);
                wp->routine_3++;
                return;
            }
            return;
        case 1:
            if (!(Moji_flag & 0x08000000) && (Sound_seq_end_check(0) == 0))
            {
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2_1(ST05_RACE *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_3;
    switch (temp_v1)
    {
        case 0:
            if (Player_control_off((STCOM_PL_WORK *)&Player_work) != 0)
            {
                MojiTaskExec2(0, 0x34);
                wp->routine_3++;
                return;
            }
            return;
        case 1:
            if (!(Moji_flag & 0x08000000) && (Sound_seq_end_check(0) == 0))
            {
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2_2(ST05_RACE *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                st05_prize_set(wp);
                Sce_light_add(7);
                MojiTaskExec2(0, 0x35);
                if (Game_work_90[wp->course_no_F].kind_0 < 3)
                {
                    Game_work_90[wp->course_no_F].kind_0++;
                }
                wp->routine_3++;
            }
            break;
        case 1:
            if (st05_w50_32_rank < 3)
            {
                if (!(Moji_flag & 0x08000000))
                {
                    Moji_weapon_set(wp->course_no_F * 3 + st05_w50_32_rank);
                    MojiTaskExec2(0, 2);
                    wp->routine_3++;
                }
            }
            else
            {
                wp->routine_3 = 3;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, wp->course_no_F + 3);
                wp->routine_3++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000) && Sound_seq_end_check(0) == 0)
            {
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2_3(ST05_RACE *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                Sce_flag_on(wp->course_no_F + 0x201);
                Moji_item_set(st05_w50_32_prize_tbl[wp->course_no_F].item_14[0]);
                Sce_light_add(7);
                MojiTaskExec2(0, 0x36);
                wp->routine_3++;
            }
            break;
        case 1:
            if (st05_w50_32_rank < 3)
            {
                if (!(Moji_flag & 0x08000000))
                {
                    Moji_weapon_set(wp->course_no_F * 3 + st05_w50_32_rank);
                    MojiTaskExec2(0, 2);
                    wp->routine_3++;
                }
            }
            else
            {
                wp->routine_3 = 3;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, wp->course_no_F + 3);
                wp->routine_3++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000) && Sound_seq_end_check(0) == 0)
            {
                Sce_flag_on(wp->course_no_F + 0x201);
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2_4(ST05_RACE *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                st05_prize_set(wp);
                Sce_light_add(7);
                MojiTaskExec2(0, 0x37);
                if (Game_work_90[wp->course_no_F].kind_0 < 3)
                {
                    Game_work_90[wp->course_no_F].kind_0++;
                }
                wp->routine_3++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Moji_weapon_set(wp->course_no_F * 3 + st05_w50_32_rank);
                MojiTaskExec2(0, 2);
                wp->routine_3++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, wp->course_no_F + 3);
                wp->routine_3++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000) && Sound_seq_end_check(0) == 0)
            {
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2_5(ST05_RACE *wp)
{
    switch (wp->routine_3)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                Sce_flag_on(wp->course_no_F + 0x201);
                Moji_item_set(st05_w50_32_prize_tbl[wp->course_no_F].item_14[0]);
                Sce_light_add(7);
                MojiTaskExec2(0, 0x4D);
                wp->routine_3++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Moji_weapon_set(wp->course_no_F * 3 + st05_w50_32_rank);
                MojiTaskExec2(0, 2);
                wp->routine_3++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                MojiTaskExec2(0, wp->course_no_F + 3);
                wp->routine_3++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x08000000) && Sound_seq_end_check(0) == 0)
            {
                st05_w50_32_main_2_next(wp);
            }
            break;
    }
}

void st05_w50_32_main_2(ST05_RACE *wp)
{
    st05_w50_32_main_2_tbl[wp->routine_2](wp);
}

void st05_w50_32_main(ST05_RACE *wp)
{
    st05_w50_32_main_tbl[wp->routine_1](wp);
    Moji_time_set(wp->time_48);
}

void st05_w50_32_close(ST05_RACE *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            MojiTaskExec2(0, 0x38);
            wp->routine_1++;
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                Room_entry_mode     = 1;
                Room_entry_stage    = 8;
                Room_entry_room     = 2;
                Room_entry_dest_x   = 0x35F;
                Room_entry_dest_y   = -0x41;
                Room_entry_dest_z   = 0x160;
                Room_entry_rot      = 0xC00;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xA;
                Room_entry_fade_in  = 2;
                wp->routine_1++;
            }
            break;
        case 2:
            if (Room_entry_mode == 2)
            {
                Room_entry_mode++;
                Sound_work.volume_6 = 0x7F;
                Sce_flag_off(0x7E0);
                Sce_flag_off(0x200);
                STAGE_GAME.warp_flag = 1;
                Player_control_on(&Player_work);
                Close_WORK_50(wp);
            }
            break;
    }
}

void st05_w50_32_move(ST05_RACE *wp)
{
    st05_w50_32_tbl[wp->routine_0](wp);
    wp->pos_14 = STAGE_PL_OBJ->position_prev;
}
