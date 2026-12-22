#include "common.h"
#include "st1b.h"

void st1b_obj_nop(void)
{
}

void st1b_nop(void)
{
}

void st1b_event_step_call_22c(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st1b_event_54_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Fade_start(0xA);
            wp->routine_4++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                Sce_flag_on(0x22D);
                wp->routine_4++;
            }
            break;
        case 2:
            Room_entry_mode     = 2;
            Room_entry_stage    = 8;
            Room_entry_room     = 1;
            Room_entry_dest_x   = -0x100;
            Room_entry_dest_y   = -1;
            Room_entry_rot      = 0;
            Room_entry_dest_z   = 0x80;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 2;
            wp->flags_0         = 0;
            break;
    }
}

void st1b_event_56_step_0(STAGE_ROOM *wp)
{
    if (Player_control_off(&Player_work) != 0)
    {
        STAGE_PL.routine_0 = 3;
        STAGE_PL.routine_1 = 1;
        STAGE_PL.flags_bd |= 0x10;
        STAGE_PL.pos_438.x   = STAGE_PL.position.x;
        STAGE_PL.pos_438.y   = STAGE_PL.position.y;
        STAGE_PL.pos_438.z   = STAGE_PL.position.z;
        STAGE_PL.rot_saved_x = 0;
        STAGE_PL.fixed_428.x = STAGE_PL.position.x << 16;
        STAGE_PL.fixed_428.y = STAGE_PL.position.y << 16;
        STAGE_PL.fixed_428.z = STAGE_PL.position.z << 16;
        STAGE_PL.rot_saved_z = 0;
        STAGE_PL.rot_saved_y = 0xB2C;
        Sce_camera_start(0, 0, 0);
        Sce_camera_work.pos_10 = -0x120000;
        Sce_camera_work.pos_14 = -0x970000;
        Sce_camera_work.pos_18 = -0x340000;
        Sce_camera_work.rot_40 = 0x10000000;
        Sce_camera_work.rot_44 = 0;
        Sce_camera_work.rot_48 = 0;
        wp->routine_5          = 0;
        wp->routine_6          = 0;
        wp->routine_7          = 0;
        wp->routine_4++;
    }
}

void st1b_event_56_step_1(STAGE_ROOM *wp)
{
    STAGE_CAM *cam;
    ST1B_ENTRY *req;
    STAGE_PL_VIEW *pl;
    cam = &Sce_camera_work;
    req = &Room_entry;
    pl  = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                MojiTaskExec2(0, 0xA);
                wp->routine_5++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                pl->routine_0   = 3;
                pl->routine_1   = 1;
                pl->demo_seq_no = 0x30;
                pl->eyes_168    = 0xC;
                pl->mouth_169   = 0xC;
                pl->flags_bd   |= 0x10;
                wp->frame_10 = 8;
                wp->routine_5++;
            }
            break;
        case 2:
            cam->rot_40 += -0x9A8000;
            cam->pos_10 += -0x18C000;
            cam->pos_14 += 0x52000;
            cam->pos_18 += -0x86000;
            if (--wp->frame_10 == 0)
            {
                cam->pos_10 = -0xD80000;
                cam->pos_14 = -0x6E0000;
                cam->pos_18 = -0x770000;
                cam->rot_40 = 0xB2C0000;
                MojiTaskExec2(0, 0xB);
                wp->routine_5++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                req->mode     = 1;
                req->stage    = 0x1B;
                req->room     = 7;
                req->dest_x   = 0xC1;
                req->dest_y   = -1;
                req->rot      = 0;
                req->dest_z   = -0x101;
                req->flags15  = 0;
                req->fade_out = 9;
                req->fade_in  = 1;
                wp->routine_5++;
            }
            break;
        case 4:
            if (req->mode == 2)
            {
                req->mode++;
                Camera_work.mode_4 = 1;
                Camera_reset();
                wp->routine_5++;
            }
            break;
        case 5:
            if (req->mode == 0)
            {
                MojiTaskExec2(0, 0x2D);
                pl->demo_seq_no = 0;
                pl->eyes_168    = 0;
                pl->mouth_169   = 0;
                wp->routine_5++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_5++;
            }
            break;
        case 7:
            wp->routine_5 = 0;
            wp->routine_4++;
            break;
    }
}

void st1b_event_56_step_2(STAGE_ROOM *wp)
{
    Player_control_on((STCOM_PL_WORK *)&Player_work);
    Cd_subcmd(0, 1, 0);
    wp->flags_0 = 0;
}

void st1b_event_56_run(STAGE_ROOM *wp)
{
    st1b_event_56_tbl[wp->routine_4](wp);
}

void st1b_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st1b_em_kind_tbl;
    STAGE_TABLE_5A4      = st1b_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st1b_shl_kind_tbl;
    STAGE_TABLE_48       = st1b_w48_kind_tbl;
    STAGE_TABLE_24       = st1b_eve_kind_tbl;
    STAGE_TABLE_50       = st1b_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: map, spawns.
void st1b_room_init(void)
{
    STAGE_PL_VIEW *pl;
    sint16 *cells;
    void *spawn;
    Map_layer_set(st1b_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    pl                        = &STAGE_PL;
    if (STAGE_GAME_SCE_NO != 0xB)
    {
        switch (Game_work.area_no)
        {
            case 1:
                Game_work.warp_stage_no = 0x1B;
                Game_work.warp_area_no  = 1;
                STAGE_GAME_BYTE(0x7B)   = 0;
                // fall through
            case 0:
            case 2:
                pl->weapon_mode = 1;
                break;
            default:
                pl->weapon_mode = 0;
                break;
        }
    }
    else
    {
        Game_work.warp_flag   = 0;
        STAGE_GAME_BYTE(0x7B) = 0;
        STAGE_PL_BYTE(0x44E)  = 0;
        STAGE_PL_BYTE(0x44F)  = 0;
    }
    spawn                     = st1b_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st1b_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st1b_room_shade_tbl[st1b_room_shade_idx[Game_work.area_no]],
                 st1b_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st1b_room_reset();
}

// Clears the room's slot list, locks the exits for Game_work.sce_no and resets the room script's
// routines.
void st1b_room_reset(void)
{
    Sce_slot_list_clear();
    Sce_exit_lock_list(st1b_exit_lock_ids, st1b_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st1b_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        if (STAGE_GAME_SCE_NO != 0xB)
        {
            st1b_first_script_tbl[Game_work.area_no](&Room_work);
        }
        else
        {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF))
    {
        st1b_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st1b_room0_script_4(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st1b_room0_script_4_list);
        wp->routine_4++;
    }
}

void st1b_room1_script_4(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (!Sce_flag_test(0x4D))
            {
                Sce_flag_on(0x4D);
                Sce_event_start(0x48);
                break;
            }
            Sce_slot_open_list(st1b_room1_script_4_list);
            if (!Sce_flag_test(0x70))
            {
                Sce_flag_on(0x70);
                Fade_start(2);
            }
            wp->routine_4 = 1;
            break;
        case 1:
            if (Sce_flag_test(0x4E) && !(Moji_flag & 0x8000000))
            {
                Sce_flag_on(0x4E);
                Sce_event_start(0x49);
                wp->routine_4 = 0xFF;
            }
            break;
    }
}

void st1b_room2_script_4(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st1b_room2_script_4_list);
        if (Sce_flag_test(0x6F) == 0)
        {
            Sce_slot_close(0);
            Sce_slot_close(1);
            Sce_slot_close(2);
        }
        wp->routine_4++;
    }
}

void st1b_script_nop(void)
{
}

void st1b_script_nop_cec(void)
{
}

void st1b_script_nop_cf4(void)
{
}

void st1b_room6_script_4(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0))
        {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        }
        wp->routine_4 = 0xFF;
    }
}

void st1b_script_nop_d68(void)
{
}
