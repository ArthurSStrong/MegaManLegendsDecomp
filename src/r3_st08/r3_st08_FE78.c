#include "common.h"
#include "st08.h"

#ifdef __wasm32__
void Close_WORK_50(void *wp);
#endif

// A shadow under its owner (value_44), scaled by the owner's variant.
void st08_w50_1f_variant_0(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR rot;
    STAGE_OBJ *owner;

    if (((STAGE_OBJ *)wp->value_44)->flags_0 == 0)
    {
        Close_WORK_50(wp);
        return;
    }
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 6;
            Model_work_init(wp, &wp->variant_3);
            wp->color_40 = 0x808080;
            wp->routine_0++;
            // fall through
        case 1:
            owner = (STAGE_OBJ *)wp->value_44;
            rot   = owner->rotation;
            rot.x = 0;
            rot.z = 0;
            RotMatrixYXZ(&rot, &wp->matrix.m);
            scale.x = 0x600;
            if (owner->variant_3 == 0)
            {
                scale.y = 0x200;
            }
            else
            {
                scale.y = 0x400;
            }
            scale.z = 0x600;
            ScaleMatrix(&wp->matrix.m, &scale);
            wp->pos_38   = owner->position;
            wp->pos_38.y = -1;
            break;
    }
}

// A fixed shadow (removed once the scene byte at +4 reaches 0xB).
void st08_w50_1f_variant_1(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR rot;
    STCOM_MATRIX *m;

    if (STAGE_SCENE_BYTE(4) == 0xB)
    {
        Close_WORK_50(wp);
        return;
    }
    if (wp->routine_0 == 0)
    {
        wp->flags_0 |= 6;
        Model_work_init(wp, &wp->variant_3);
        m            = &wp->matrix.m;
        wp->color_40 = 0x808080;
        rot.x        = 0;
        rot.y        = 0;
        rot.z        = 0;
        RotMatrixYXZ(&rot, m);
        scale.x = 0x200;
        scale.y = 0x200;
        scale.z = 0x200;
        ScaleMatrix(m, &scale);
        wp->pos_38.y = -1;
        wp->pos_38.x = 0;
        wp->pos_38.z = 0x200;
        wp->routine_0++;
    }
}

void st08_w50_1f_move(STAGE_FX *wp)
{
    st08_w50_1f_variant_tbl[wp->variant_3](wp);
}

// Same code as st08_pl_pos_set. Puts the player at (x, y, z) facing `angle`.
void st08_w50_33_pl_pos_set(sint16 x, sint16 y, sint16 z, sint16 angle)
{
    ST08_PL->routine_0   = 3;
    ST08_PL->routine_1   = 1;
    ST08_PL->pos_438.x   = x;
    ST08_PL->pos_438.y   = y;
    ST08_PL->pos_438.z   = z;
    ST08_PL->fixed_428.x = x << 16;
    ST08_PL->fixed_428.y = y << 16;
    ST08_PL->fixed_428.z = z << 16;
    ST08_PL->rot_440.x   = 0;
    ST08_PL->rot_440.y   = angle;
    ST08_PL->rot_440.z   = 0;
    ST08_PL->demo_seq_no = 0;
    ST08_PL->flags_bd |= 0x10;
}

void st08_w50_33_drops_open(STAGE_OBJ *wp)
{
    ST08_DROP_SET *set;
    ST08_DROP *drops;
    ST08_10C *ep;
    sint32 i;
    sint32 angle;

    set   = &st08_w50_33_drop_set_tbl[ST08_GAME_WORD(0x150)];
    drops = set->drops;
    for (i = 0; i < set->count_4; i++, drops++)
    {
        ep = (ST08_10C *)Open_SHL_WORK();
        if (ep != NULL)
        {
            ep->flags_0    = 1;
            ep->kind_2     = 0x26;
            ep->value_C    = drops->kind_4;
            ep->size_D     = drops->value_5;
            ep->hop_E      = 0;
            ep->value_F    = wp->work_id_1;
            ep->position.x = drops->x;
            ep->position.z = drops->z;
            if (ep->value_C != 0)
            {
                ep->position.y = -(((rand() & 0xF) + 1) * 7 + 0x78);
                ep->speed_CC   = (rand() & 3) * 10 + 100;
            }
            else
            {
                ep->position.y = -(((rand() & 0xF) + 1) * 5 + 0x78);
                ep->speed_CC   = (rand() & 3) * 10 + 50;
            }
            angle            = rand() & 0xF00;
            ep->velocity.v.x = (uint32)(rsin(angle) * ep->speed_CC) >> 12;
            ep->velocity.v.z = (uint32)(rcos(angle) * ep->speed_CC) >> 12;
        }
    }
}

// Inserts `score` into a three-entry ranking (lowest first); returns its place, or 3.
uint8 st08_rank_insert_low(ST08_RANK *tbl, uint32 score)
{
    sint32 i;
    sint32 j;
    sint32 k;

    for (i = 0; i < 3; i++)
    {
        if (tbl[i].score >= score)
        {
            if (i < 2)
            {
                for (j = 2; j > i; j--)
                {
                    tbl[j].score = tbl[j - 1].score;
                    for (k = 0; k < 4; k++)
                    {
                        tbl[j].value[k] = tbl[j - 1].value[k];
                    }
                }
            }
            tbl[i].score = score;
            return i;
        }
    }
    return 3;
}

void st08_prize_set(STAGE_OBJ50 *wp)
{
    uint32 t;
    sint32 value;

    if (ST08_GAME_WORD(0x150) == 3)
    {
        t     = (st08_w50_33_prize_tbl[3].score_4 - ((uint32)wp->value_48 & ~3)) / 15;
        value = st08_w50_33_prize_tbl[3].prize_0;
        value += t * t;
    }
    else
    {
        value = st08_w50_33_prize_tbl[ST08_GAME_WORD(0x150)].prize_0;
    }
    Moji_amount_set(value);
}

// Whether the time is up or no slot of kind 0x26 is still running.
uint8 st08_w50_33_end_check(STAGE_OBJ50 *wp)
{
    ST08_SLOT10C *p;
    sint32 i;

    if ((uint32)wp->value_48 >= st08_w50_33_prize_tbl[ST08_GAME_WORD(0x150)].score_4)
    {
        return 1;
    }
    for (i = 0, p = Shl_work_tbl; i < 0x20; i++, p++)
    {
        if (p->flags_0 != 0 && p->kind_2 == 0x26 && p->value_C != 0)
        {
            return 0;
        }
    }
    return 1;
}

void st08_w50_33_init(STAGE_OBJ *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_1;
    switch (temp_v1)
    {
        case 0:
            if (Player_control_off((STCOM_PL_WORK *)&Player_work) != 0)
            {
                st08_w50_33_drops_open(wp);
                Sound_fade_start(0x10);
                st08_w50_33_pl_pos_set(0, -1, 0x300, 0);
                wp->routine_1++;
                return;
            }
            return;
        case 1:
            if ((Fade_busy == 0) && (Sound_fade_flags == 0))
            {
                Sound_call(0x21, 1, 0);
                MojiTaskExec2(0, 0xDU);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
    }
}

void st08_w50_33_main(STAGE_OBJ50 *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            if (!(Moji_flag & 0x8000000))
            {
                Sound_fade_start(0x10);
                MojiTaskExec2(0, ST08_GAME_WORD(0x150) + 0x16);
                wp->routine_1++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000) && Sound_fade_flags == 0)
            {
                Player_control_on(&Player_work);
                Sound_call2(0x16D, &Player_work.position);
                Sound_work.volume_6 = 0x50;
                Cd_xa_play_id(0x2001000E);
                wp->value_48   = 0;
                wp->u_C.b.lo   = 0;
                MojiTaskExec2(2, 0x1A);
                MojiTaskExec2(3, ST08_GAME_WORD(0x150) + 0x28);
                wp->routine_1++;
            }
            break;
        case 2:
            if (st08_w50_33_end_check(wp))
            {
                wp->routine_1++;
            }
            else
            {
                wp->value_48++;
            }
            break;
        case 3:
            if (Player_control_off(&Player_work))
            {
                Sound_call2(0x16D, &Player_work.position);
                Sound_fade_start(0x40);
                Moji_task_kill(2);
                Moji_task_kill(3);
                if ((uint32)wp->value_48 >= st08_w50_33_prize_tbl[ST08_GAME_WORD(0x150)].score_4)
                {
                    MojiTaskExec2(0, 0x20);
                }
                else
                {
                    MojiTaskExec2(0, 0x1F);
                }
                wp->routine_1++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x8000000) && Sound_fade_flags == 0)
            {
                if ((uint32)wp->value_48 >= st08_w50_33_prize_tbl[ST08_GAME_WORD(0x150)].score_4)
                {
                    MojiTaskExec2(0, 0x10);
                    Sound_call(0x22, 1, 0);
                    st08_w50_33_rank = 0xFF;
                    wp->routine_1++;
                    break;
                }
                Sce_light_add(7);
                if (!Sce_flag_test(0x315))
                {
                    if (ST08_GAME_WORD(0x150) == 3)
                    {
                        Moji_item_set(0x5C);
                        MojiTaskExec2(0, 0x12);
                        Sce_flag_on(0x315);
                        Sound_call(0x23, 1, 0);
                        st08_w50_33_rank = 0xFF;
                    }
                    else
                    {
                        st08_prize_set(wp);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                        st08_w50_33_rank = 0xFF;
                    }
                }
                else
                {
                    st08_w50_33_rank = st08_rank_insert_low((ST08_RANK *)&ST08_GAME_WORD(0x144),
                                                      wp->value_48);
                    if (st08_w50_33_rank == 0)
                    {
                        st08_prize_set(wp);
                        MojiTaskExec2(0, 0x13);
                        Sound_call(0x24, 1, 0);
                        Sound_call2(0x16E, &Player_work.position);
                    }
                    else
                    {
                        st08_prize_set(wp);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                    }
                }
                if ((uint32)ST08_GAME_WORD(0x150) < 3)
                {
                    ST08_GAME_WORD(0x150)++;
                }
                wp->routine_1++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x8000000))
            {
                if (st08_w50_33_rank < 3)
                {
                    Moji_weapon_set(st08_w50_33_rank + 0xC);
                    MojiTaskExec2(0, 0x24);
                }
                else
                {
                    MojiTaskExec2(0, 0x1D);
                }
                wp->routine_1++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x8000000) && !Sound_seq_end_check(0))
            {
                if (Moji_flag & 0xFF)
                {
                    wp->routine_0++;
                    wp->routine_1 = 0;
                }
                else
                {
                    Fade_start(9);
                    wp->routine_1++;
                }
            }
            break;
        case 7:
            if (Fade_busy == 0)
            {
                Obj_work_flag_change(0x18, 0x80);
                wp->routine_1++;
            }
            break;
        case 8:
            st08_w50_33_drops_open((STAGE_OBJ *)wp);
            st08_w50_33_pl_pos_set(0, -1, 0x300, 0);
            Fade_start(1);
            wp->routine_1++;
            break;
        case 9:
            if (Fade_busy == 0)
            {
                wp->routine_1 = 0;
            }
            break;
    }
    Moji_time_set(wp->value_48);
}

void st08_w50_33_close(STAGE_OBJ50 *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            MojiTaskExec2(0, 0x15);
            wp->routine_1++;
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                Room_entry_mode     = 1;
                Room_entry_stage    = 8;
                Room_entry_room     = 2;
                Room_entry_dest_x   = -0xBE;
                Room_entry_dest_y   = -0x41;
                Room_entry_dest_z   = 0x296;
                Room_entry_rot      = 0x800;
                Room_entry_flags    = 0;
                Room_entry_fade_out = 0xA;
                Room_entry_fade_in  = 2;
                wp->routine_1++;
            }
            break;
        case 2:
            if (Room_entry_mode == wp->routine_1)
            {
                Room_entry_mode++;
                Player_control_on(&Player_work);
                Sound_work.volume_6 = 0x7F;
                Close_WORK_50(wp);
            }
            break;
    }
}

void st08_w50_33_move(STAGE_WORK *wp)
{
    st08_w50_33_tbl[wp->routine_0](wp);
}

void st08_w50_39_move(STAGE_OBJ *wp)
{
    st08_w50_39_tbl[wp->routine_0](wp);
    wp->vel_z_48.value = 0;
}

void st08_w50_39_init(STAGE_OBJ50 *wp)
{
    STCOM_FIXED_VECTOR unused; // never used; it reserves retail's frame

    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->matrix.words[0] = 0x1000;
    wp->matrix.words[1] = 0;
    wp->matrix.words[2] = 0x1000;
    wp->matrix.words[3] = 0;
    wp->matrix.words[4] = 0x1000;
    wp->matrix.words[5] = 0;
    wp->matrix.words[6] = 0;
    wp->matrix.words[7] = 0;
    RotMatrixY(wp->value_F << 10, &wp->matrix.m);
    wp->color_40 = 0x808080;
    wp->model_10 = st08_w50_39_model;
    wp->value_48 = 0;
    wp->value_4C = 0;
    wp->routine_0++;
}

void st08_w50_39_main(STAGE_OBJ50 *wp)
{
    Solid_set(wp, 7, 0, 0);
    if (STCOM_PLAYER_WORK_PTR->target_184 == wp)
    {
        STCOM_PLAYER_WORK_PTR->target_184 = NULL;
    }
    Set_Atari(&wp->pos_38, 0x28, 0, 0x8000, wp->index_1, &wp->value_48, 0x4000000, 0, 0x80);
}
