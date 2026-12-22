#include "common.h"
#include "st08.h"

// Installs the stage's slot routine tables.
void st08_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st08_em_kind_tbl;
    STAGE_TABLE_5A4 = st08_w5a4_kind_tbl;
    STAGE_TABLE_10C = st08_shl_kind_tbl;
    STAGE_TABLE_48  = st08_w48_kind_tbl;
    STAGE_TABLE_24  = st08_eve_kind_tbl;
    STAGE_TABLE_50  = st08_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st08_room_init(void)
{
    ST08_PL_WORK *pl;
    void *spawn;
    sint16 *cells;

    Map_layer_set(st08_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    pl                        = ST08_PL;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    switch (Game_work.area_no)
    {
        case 0:
            Sce_flag_on(0x31B);
            pl->weapon_mode = 0;
            if (STAGE_GAME_SCE_NO >= 5)
            {
                Map_obj_model_swap(Scr_cell_get(&st08_room_swap_cell), 0x93300);
            }
            break;
        case 4:
            pl->weapon_left_no  = 1;
            pl->weapon_right_no = 0;
            pl->weapon_mode     = -1;
            break;
        default:
            pl->weapon_mode = 0;
            break;
    }
    spawn                     = st08_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st08_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st08_room_shade_tbl[st08_room_shade_idx[Game_work.area_no]],
                 st08_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st08_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.sce_no and resets the room script's
// routines.
void st08_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_flag_off(0x604);
    Sce_flag_off(0x605);
    Sce_exit_lock_list(st08_exit_lock_ids, st08_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    if (Sce_flag_test(0x37))
    {
        Sce_exit_lock(4, 0, 0);
    }
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st08_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st08_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st08_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st08_room0_script_1(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room1_script_1(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        wp->routine_4 = 0xFF;
    }
}

void st08_entry_set_0724(uint8 arg0, uint8 arg1, sint16 arg2, sint16 arg3, uint16 arg4)
{
    Room_entry_mode     = 2;
    Room_entry_stage    = arg0;
    Room_entry_room     = arg1;
    Room_entry_dest_x   = arg2;
    Room_entry_dest_y   = arg3;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xA;
    Room_entry_fade_in  = 2;
    Room_entry_dest_z   = (sint16)arg4;
}

void st08_room2_script(STAGE_ROOM *wp)
{
    ST08_PL_WORK *pl;

    pl = ST08_PL;
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room2_script_list);
            wp->routine_4++;
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                if (Sce_flag_test(0x604))
                {
                    st08_entry_set_0724(8, 3, 0, 0, 0);
                }
                else if (Sce_flag_test(0x605))
                {
                    st08_entry_set_0724(8, 4, 0, 0, 0);
                }
                else if (Sce_flag_test(0x606))
                {
                    Game_work.warp_flag = 0;
                    Sce_flag_on(0x200);
                    st08_entry_set_0724(5, 0, 0x426, -1, 0x239F);
                }
                Sce_flag_off(0x604);
                Sce_flag_off(0x605);
            }
            if (pl->flags_16B & 2)
            {
                Sce_flag_on(0x607);
            }
            else
            {
                Sce_flag_off(0x607);
            }
            break;
    }
}

void st08_room3_script(STAGE_ROOM *wp)
{
    ST08_FLAG_EVENT *p;

    for (p = st08_flag_event_tbl; p->flag != 0xFFFF; p++)
    {
        if (Sce_flag_test(p->flag))
        {
            Sce_event_start(p->id);
            return;
        }
    }
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x51);
        wp->routine_4 = 0xFF;
    }
}

void st08_room4_script(STAGE_ROOM *wp)
{
    ST08_FLAG_EVENT *p;
    STAGE_50 *obj;

    for (p = st08_flag_event_tbl; p->flag != 0xFFFF; p++)
    {
        if (Sce_flag_test(p->flag))
        {
            Sce_event_start(p->id);
            return;
        }
    }
    if (wp->routine_4 == 0)
    {
        obj = Open_WORK_50();
        if (obj != NULL)
        {
            obj->flags_0 = 1;
            obj->kind_2  = 0x33;
        }
        wp->routine_4 = 0xFF;
    }
}

void st08_room_list_open_a48(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st08_room_list_a48);
        wp->routine_4 = 0xFF;
    }
}

void st08_room0_script_2(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(2);
                Sce_slot_close(3);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room_list_open_b48(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st08_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st08_room0_script_3(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(2);
                Sce_slot_close(3);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room_list_open_c48(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st08_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st08_room0_script_4(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(2);
                Sce_slot_close(3);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room_list_open_d48(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st08_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st08_room0_script_5(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(2);
                Sce_slot_close(3);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room_list_open_e48(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st08_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st08_room0_script_6(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_script_6_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(5);
                Sce_slot_close(6);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room0_script_7(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_script_6_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(5);
                Sce_slot_close(6);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room0_script_8(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Sce_slot_open_list(st08_room0_script_8_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(5);
                Sce_slot_close(6);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room0_script_9(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            st08_room_map_obj_swap();
            Sce_slot_open_list(st08_room0_script_9_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(5);
                Sce_slot_close(6);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st08_room0_script_10(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            st08_room_map_obj_swap();
            Sce_slot_open_list(st08_room0_script_10_list);
            if (Sce_flag_test(0x37))
            {
                Sce_slot_close(5);
                Sce_slot_close(6);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x225) || Sce_flag_test(0x37))
            {
                Sce_exit_lock(4, 0, 0);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

sint32 st08_room0_first_script(STAGE_ROOM *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) == 0))
    {
        Sce_flag_on(0x22F);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st08_room1_first_script(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        if (STAGE_GAME_SCE_NO < 8)
        {
            Sce_flag_off(0x22D);
        }
        if (Sce_flag_test(0x22D) && !Sce_flag_test(0x22E))
        {
            Sce_event_start(0x55);
        }
        if (Sce_flag_test(0x22E) && Sce_flag_test(0x22F))
        {
            Sce_slot_open_keep(st08_room1_slots_0);
        }
        if (Sce_flag_test(0x55) && !Sce_flag_test(0x233))
        {
            Sce_slot_open_keep(st08_room1_slots_1);
        }
        Sce_flag_on(0x7E6);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st08_room5_first_script(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0 && Sce_flag_test(0x233))
    {
        if (!Sce_flag_test(0x234))
        {
            Sce_slot_open_keep(st08_room5_slots_0);
            Sce_light_add(0xB);
        }
        else
        {
            Sce_slot_open_keep(st08_room5_slots_1);
        }
        Sce_slot_open_keep(&st08_room5_slots_2[0]);
        Sce_slot_open_keep(&st08_room5_slots_2[1]);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st08_room2_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st08_room_map_obj_swap(void)
{
    STCOM_SVECTOR pos = {0x1900, 0, 0x300, 0};

    Map_obj_model_swap(Scr_cell_get(&pos), 0x80100000);
}

// Puts the player at (x, y, z) facing `angle`.
void st08_pl_pos_set(sint16 x, sint16 y, sint16 z, sint16 angle)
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

// Inserts `score` into a three-entry ranking (highest first); returns its place, or 3.
uint8 st08_rank_insert(ST08_RANK *tbl, uint32 score)
{
    sint32 i;
    sint32 j;
    sint32 k;

    for (i = 0; i < 3; i++)
    {
        if (score >= tbl[i].score)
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

void st08_entry_set_159c(sint16 arg0, sint16 arg1, sint16 arg2, sint16 arg3)
{
    Room_entry_mode     = 1;
    Room_entry_stage    = 8;
    Room_entry_room     = 2;
    Room_entry_dest_x   = arg0;
    Room_entry_dest_y   = arg1;
    Room_entry_dest_z   = arg2;
    Room_entry_rot      = arg3;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xA;
    Room_entry_fade_in  = 2;
}

void st08_event_51_play(STAGE_ROOM *wp)
{
    ST08_PL_WORK *pl;
    STAGE_OBJ *obj;
    uint16 *mask;

    pl = ST08_PL;
    if (++STAGE_SCENE_WORD(0xC) >= 900)
    {
        wp->routine_4 = 6;
        return;
    }
    if (STAGE_SCENE_WORD(0xC) % 300 == 0)
    {
        obj = Open_EM_WORK();
        if (obj != NULL)
        {
            obj->flags_0   = 1;
            obj->kind_2    = 8;
            obj->routine_0 = 2;
        }
    }
    mask = &Joy1.pressed;
    *mask &= pl->key_run_l | pl->key_run_r | (pl->key_shot_l | pl->key_shot_r) | 9;
    Joy1.held &=
        pl->key_dash | (pl->key_run_l | pl->key_run_r | (pl->key_shot_l | pl->key_shot_r)) | 9;
    if (Player_work.position.x < -200)
    {
        Joy1.held &= ~pl->key_run_l;
        *mask &= ~pl->key_run_l;
    }
    if (Player_work.position.x > 200)
    {
        Joy1.held &= ~pl->key_run_r;
        *mask &= ~pl->key_run_r;
    }
}

void st08_event_51_objs_open(void)
{
    STAGE_OBJ *obj;
    STAGE_10C *shot;
    STAGE_50 *item;
    sint32 i;

    for (i = 0; i < 2; i++)
    {
        obj = Open_EM_WORK();
        if (obj != NULL)
        {
            obj->flags_0   = 1;
            obj->kind_2    = 8;
            obj->variant_3 = i;
        }
    }
    shot = Open_SHL_WORK();
    if (shot != NULL)
    {
        shot->flags_0 = 1;
        shot->kind_2  = 0x21;
    }
    item = Open_WORK_50();
    if (item != NULL)
    {
        item->flags_0   = 1;
        item->kind_2    = 0x1F;
        item->variant_3 = 1;
    }
    st08_pl_pos_set(0, -1, -0xE0, 0x800);
}

void st08_event_51_prize_set(STAGE_ROOM *wp)
{
    if (ST08_GAME_WORD(0x120) == 3)
    {
        Moji_amount_set(st08_event_51_prize_base +
                        (Scene_work.work_A - st08_event_51_prize_ofs) *
                            (Scene_work.work_A - st08_event_51_prize_ofs) * 2);
    }
    else
    {
        Moji_amount_set(st08_event_51_prize_tbl[ST08_GAME_WORD(0x120)].prize_0);
    }
}

void st08_event_51_main(STAGE_ROOM *wp)
{
    STAGE_CAM *cam;

    cam = &Sce_camera_work;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                Sound_fade_start(0x10);
                st08_event_51_objs_open();
                STAGE_GAME.aim_lock = 2;
                Pl_key_type_set(&Player_work, 0);
                ST08_PL->super_dash_off = 1;
                Sce_camera_start(0, 0, 0);
                cam->pos_10   = 0;
                cam->pos_14   = -0x100 << 16;
                cam->pos_18   = 0x490 << 16;
                cam->rot_40   = 0x800 << 16;
                cam->rot_44   = 0x70 << 16;
                cam->rot_48   = 0x200 << 16;
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                Sound_call(0x19, 1, 0);
                wp->routine_4 = 2;
            }
            break;
        case 2:
            if (wp->routine_5 == 0)
            {
                cam->pos_18 += -0x12 << 16;
                if (cam->pos_18 <= -0x20E << 16)
                {
                    cam->pos_18 = -0x20E << 16;
                    wp->routine_5++;
                }
            }
            else
            {
                cam->rot_40 += -0x2D << 16;
                if (cam->rot_40 <= 0)
                {
                    cam->rot_40 = 0;
                    MojiTaskExec2(0, 0);
                    wp->routine_4 = 3;
                    wp->routine_5 = 0;
                }
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Sound_fade_start(0x10);
                MojiTaskExec2(0, ST08_GAME_WORD(0x120) + 9);
                wp->routine_4 = 4;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x8000000) && Sound_fade_flags == 0)
            {
                Sound_call2(0x163, &Player_work.position);
                Sound_work.volume_6 = 0x1E;
                Cd_xa_play_id(0x2001000F);
                Scene_work.work_A     = 0;
                Scene_work.frame_10   = 0;
                STAGE_SCENE_WORD(0xC) = 0;
                Player_control_on(&Player_work);
                MojiTaskExec2(2, 0x1A);
                MojiTaskExec2(1, 0x23);
                MojiTaskExec2(3, ST08_GAME_WORD(0x120) + 0x2D);
                wp->routine_4 = 5;
            }
            break;
        case 5:
            st08_event_51_play(wp);
            break;
        case 6:
            if (Player_control_off(&Player_work))
            {
                Sound_call2(0x163, &Player_work.position);
                Sound_fade_start(0x40);
                Moji_task_kill(2);
                Moji_task_kill(3);
                Moji_task_kill(1);
                MojiTaskExec2(0, 0x1F);
                wp->routine_4 = 7;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x8000000) && Sound_fade_flags == 0)
            {
                if (Scene_work.work_A <
                    (uint8)st08_event_51_prize_tbl[ST08_GAME_WORD(0x120)].score_4)
                {
                    Sound_call(0x1A, 1, 0);
                    MojiTaskExec2(0, 3);
                    st08_event_51_rank = 0xFF;
                    wp->routine_4      = 8;
                    break;
                }
                st08_event_51_rank =
                    st08_rank_insert((ST08_RANK *)&ST08_GAME_WORD(0x114), Scene_work.work_A);
                Sce_light_add(7);
                if (!Sce_flag_test(0x314))
                {
                    if (st08_event_51_rank == 0)
                    {
                        if (ST08_GAME_WORD(0x120) == 3)
                        {
                            Moji_item_set(0x64);
                            MojiTaskExec2(0, 7);
                            Sce_flag_on(0x314);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, &Player_work.position);
                        }
                        else
                        {
                            st08_event_51_prize_set(wp);
                            MojiTaskExec2(0, 6);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, &Player_work.position);
                        }
                    }
                    else if (ST08_GAME_WORD(0x120) == 3)
                    {
                        Moji_item_set(0x64);
                        Sce_flag_on(0x314);
                        MojiTaskExec2(0, 5);
                        Sound_call(0x1B, 1, 0);
                    }
                    else
                    {
                        st08_event_51_prize_set(wp);
                        MojiTaskExec2(0, 4);
                        Sound_call(0x1B, 1, 0);
                    }
                }
                else if (st08_event_51_rank == 0)
                {
                    st08_event_51_prize_set(wp);
                    MojiTaskExec2(0, 6);
                    Sound_call(0x1C, 1, 0);
                    Sound_call2(0x164, &Player_work.position);
                }
                else
                {
                    st08_event_51_prize_set(wp);
                    MojiTaskExec2(0, 4);
                    Sound_call(0x1B, 1, 0);
                }
                if ((uint32)ST08_GAME_WORD(0x120) < 3)
                {
                    ST08_GAME_WORD(0x120)++;
                }
                wp->routine_4 = 8;
            }
            break;
        case 8:
            if (!(Moji_flag & 0x8000000))
            {
                if (st08_event_51_rank < 3)
                {
                    Moji_weapon_set(st08_event_51_rank + 9);
                    MojiTaskExec2(0, 0x1C);
                }
                else
                {
                    MojiTaskExec2(0, 0x1D);
                }
                wp->routine_4 = 9;
            }
            break;
        case 9:
            if (!(Moji_flag & 0x8000000) && !Sound_seq_end_check(0))
            {
                if (!(Moji_flag & 0xFF))
                {
                    Fade_start(9);
                    wp->routine_4 = 10;
                }
                else
                {
                    MojiTaskExec2(0, 8);
                    wp->routine_4 = 0xD;
                }
            }
            break;
        case 10:
            if (Fade_busy == 0)
            {
                wp->routine_4 = 0xB;
            }
            break;
        case 11:
            st08_event_51_objs_open();
            Fade_start(1);
            wp->routine_4 = 0xC;
            break;
        case 12:
            if (Fade_busy == 0)
            {
                wp->routine_4 = 3;
            }
            break;
        case 13:
            if (!(Moji_flag & 0x8000000))
            {
                st08_entry_set_159c(-0xBE, -0x41, 0x296, 0x800);
                wp->routine_4 = 0xE;
            }
            break;
        case 14:
            if (Room_entry_mode_A[0] == 2)
            {
                Sound_fade_start(0xA0);
                STAGE_GAME.aim_lock = 0;
                Room_entry_mode_A[0]++;
                Player_control_on(&Player_work);
                Camera_work.mode_4      = 1;
                ST08_PL->super_dash_off = 0;
                Camera_reset();
                Sound_work.volume_6 = 0x7F;
                Pl_key_type_set(&Player_work, (sint8)STAGE_GAME_BYTE(0x54));
                wp->flags_0 = 0;
            }
            break;
    }
    Moji_time_set(STAGE_SCENE_WORD(0xC));
    Moji_num2_set(Scene_work.work_A);
}

void st08_event_51_run(STAGE_ROOM *wp)
{
    st08_event_51_main(wp);
}

void st08_event_55_run(STAGE_ROOM *wp)
{
    st08_event_55_tbl[wp->routine_4](wp);
}

void st08_event_55_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_EV *slot;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            slot = Sce_slot_open(st08_event_55_slots);
            slot->flags_6 &= ~0x20;
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st08_event_55_camera;
            wp->script_A4          = (STAGE_ROOM2_FUNC *)st08_event_55_script;
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->flags_0 &= ~2;
                wp->routine_5 = 0;
                wp->routine_6 = 0;
                wp->routine_7 = 0;
                wp->routine_4++;
                Sce_script_next();
            }
            break;
    }
}

void st08_event_55_step_1(STAGE_ROOM *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
        if (Sce_skip_check())
        {
            Fade_start(0xA);
            wp->routine_5 = 0;
            wp->routine_4++;
        }
    }
    else
    {
        wp->routine_5 = 0;
        wp->routine_4 += 2;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st08_event_55_step_2(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
    if (Fade_busy == 0)
    {
        wp->routine_4++;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st08_event_55_step_3(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            wp->routine_5++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                Draw_dist_far();
                Player_control_on(pl);
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_5++;
            }
            break;
        case 2:
            Room_entry_mode     = 2;
            Room_entry_stage    = 8;
            Room_entry_room     = 1;
            Room_entry_dest_x   = -0x100;
            Room_entry_dest_y   = -1;
            Room_entry_dest_z   = 0x80;
            Room_entry_rot      = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 2;
            pl->flags_0 |= 3;
            Sce_flag_on(0x22E);
            wp->flags_0 = 0;
            break;
    }
}

void st08_script_nop(void)
{
}

void st08_event_55_script_step_2(STAGE_ROOM *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_6;
    switch (temp_v1)
    {
        case 0:
            Fade_start(0xA);
            wp->routine_6++;
            return;
        case 1:
            if (Fade_busy == 0)
            {
                Sce_script_next();
            }
            return;
    }
}

void st08_event_57_step_0(STAGE_ROOM *wp)
{
    if (Player_control_off(&Player_work))
    {
        ST08_PL->routine_1 = 0x10;
        ST08_PL->flags_bd |= 0x10;
        ST08_PL->rot_440.x   = 0;
        ST08_PL->rot_440.z   = 0;
        ST08_PL->value_A     = 0;
        st08_event_57_skip   = 0;
        ST08_PL->pos_438.x   = ST08_PL->position.x;
        ST08_PL->pos_438.y   = ST08_PL->position.y;
        ST08_PL->pos_438.z   = ST08_PL->position.z;
        ST08_PL->fixed_428.x = ST08_PL->pos_438.x << 16;
        ST08_PL->fixed_428.y = ST08_PL->pos_438.y << 16;
        ST08_PL->fixed_428.z = ST08_PL->pos_438.z << 16;
        ST08_PL->rot_440.y   = ST08_PL->rotation.y;
        wp->routine_5        = 0;
        wp->routine_6        = 0;
        wp->routine_7        = 0;
        wp->routine_4++;
    }
}

void st08_event_57_step_1(STAGE_ROOM *wp)
{
    STCOM_FIXED_VECTOR vec;
    STCOM_SVECTOR pos;
    ST08_PL_WORK *pl;
    STAGE_CAM *cam;
    ST08_ACTOR *actor;
    STAGE_OBJ *other;
    sint16 turn;

    pl    = ST08_PL;
    cam   = &Sce_camera_work;
    actor = (ST08_ACTOR *)wp->child_24;
    other = wp->child_28;
    switch (wp->routine_5)
    {
        case 0:
            pos   = actor->position;
            vec.x = actor->position.x;
            vec.y = actor->position.y - 0x92;
            vec.z = actor->position.z;
            Camera_move_set(&vec, 0xD4, Calc_degree2(&pos, &pl->position), 0);
            pl->flags_0 &= ~2;
            wp->routine_5++;
            break;
        case 1:
            turn = Muku(&actor->position, &pl->pos_438, actor->rotation.v.y, 0x80);
            actor->rotation.v.y += turn;
            if (!Camera_moving() && turn == 0)
            {
                actor->value_D = 9;
                actor->value_E = 1;
                wp->frame_10   = 0x10;
                wp->routine_5++;
            }
            break;
        case 2:
            if (--wp->frame_10 == 0)
            {
                MojiTaskExec2(0, 0x1B);
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                actor->value_D = 5;
                actor->value_E = 1;
                wp->frame_10   = 0x22;
                wp->routine_5++;
            }
            break;
        case 4:
            if (--wp->frame_10 == 0)
            {
                Camera_return_set();
                actor->rotation.v.y     = 0xA78;
                actor->value_D          = 6;
                actor->value_E          = 1;
                actor->position.x       = -0x4CE;
                actor->position.z       = 0x71C;
                actor->position_fixed.x = actor->position_fixed_prev.x = actor->position.x << 16;
                actor->position_fixed.z = actor->position_fixed_prev.z = actor->position.z << 16;
                pl->pos_438.x                                          = -0x514;
                pl->pos_438.z                                          = 0x692;
                pl->flags_0 |= 2;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                pl->rot_440.y   = Calc_degree2(&pl->pos_438, &actor->position);
                Sce_camera_start(0, 0, 0);
                cam->pos_10  = -0x365 << 16;
                cam->pos_14  = -0x2D1 << 16;
                cam->pos_18  = 0x73C << 16;
                cam->rot_40  = 0xBA9 << 16;
                cam->rot_44  = 0xF0 << 16;
                cam->rot_48  = 0;
                wp->frame_10 = 0x3C;
                wp->routine_5++;
            }
            break;
        case 5:
            if (--wp->frame_10 == 0)
            {
                actor->value_D = 7;
                actor->value_E = 1;
                wp->frame_10   = 0x2D;
                wp->routine_5++;
            }
            break;
        case 6:
            if (--wp->frame_10 == 0)
            {
                actor->value_D = 9;
                actor->value_E = 1;
                wp->frame_10   = 0x14;
                wp->routine_5++;
            }
            break;
        case 7:
            if (--wp->frame_10 == 0)
            {
                MojiTaskExec2(0, 0x1C);
                actor->value_D = 10;
                actor->value_E = 1;
                wp->routine_5++;
            }
            break;
        case 8:
            if (!(Moji_flag & 0x8000000))
            {
                actor->value_D = 0xD;
                actor->value_E = 1;
                wp->frame_10   = 10;
                wp->routine_5++;
            }
            break;
        case 9:
            turn = Muku(&actor->position, &pl->pos_438, actor->rotation.v.y, 0x80);
            actor->rotation.v.y += turn;
            if (turn == 0)
            {
                MojiTaskExec2(0, 0x24);
                actor->value_D = 8;
                actor->value_E = 1;
                wp->routine_5++;
            }
            break;
        case 10:
            if (!(Moji_flag & 0x8000000))
            {
                Close_EM_WORK(other);
                cam->pos_10             = -0x52E << 16;
                cam->pos_14             = -0x271 << 16;
                cam->pos_18             = 0x6A1 << 16;
                cam->rot_40             = 0x9F9 << 16;
                cam->rot_44             = 0x40 << 16;
                cam->rot_48             = 0x150 << 16;
                actor->position.x       = -0x4B0;
                actor->position.z       = 0x5DC;
                actor->position_fixed.x = actor->position.x << 16;
                actor->position_fixed.z = actor->position.z << 16;
                pos.x                   = -0xF9E;
                pos.y                   = -0x2F0;
                pos.z                   = -0x1E0;
                actor->rotation.v.y     = Calc_degree2(&actor->position, &pos);
                actor->velocity.v.x     = 0x320;
                actor->value_D          = 2;
                actor->value_E          = 1;
                pl->flags_bd |= 0x10;
                pl->rot_440.y = Calc_degree2(&pl->pos_438, &actor->position);
                wp->routine_5++;
            }
            break;
        case 11:
            if (actor->position.x < -0xC1C)
            {
                actor->rotation.v.y = 0;
                wp->routine_5++;
            }
            else
            {
                pl->flags_bd |= 0x10;
                pl->rot_440.y = Calc_degree2(&pl->pos_438, &actor->position);
            }
            break;
        case 12:
            if (actor->position.z < -0x190)
            {
                actor->rotation.v.y = 0xC00;
                wp->routine_5++;
            }
            break;
        case 13:
            if (actor->position.x >= -0x7CF)
            {
                Close_EM_WORK(actor);
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() && wp->routine_4 == 1)
    {
        if (wp->routine_5 < 5)
        {
            Camera_return_set();
        }
        Moji_task_kill(0);
        st08_event_57_skip = 1;
        wp->routine_5      = 0;
        wp->routine_4++;
    }
}

void st08_event_57_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            ST08_PL->flags_bd |= 0x10;
            if (st08_event_57_skip != 0)
            {
                ST08_PL->pos_438.x   = -0x514;
                ST08_PL->pos_438.z   = 0x692;
                ST08_PL->fixed_428.x = -0x514 << 16;
                ST08_PL->fixed_428.z = 0x692 << 16;
                Close_EM_WORK(wp->child_24);
                Close_EM_WORK(wp->child_28);
            }
            ST08_PL->rot_440.y = 0x400;
            wp->routine_5++;
            break;
        case 1:
            Cd_subcmd(0, 1, 0);
            Sce_flag_off(0x549);
            Sce_flag_on(0x37);
            Sce_light_add(0x18);
            Sce_flag_select(0x2E8);
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            ST08_PL->value_A++;
            Camera_reset();
            wp->flags_0 = 0;
            break;
    }
}

void st08_event_57_run(STAGE_ROOM *wp)
{
    st08_event_57_tbl[wp->routine_4](wp);
}
