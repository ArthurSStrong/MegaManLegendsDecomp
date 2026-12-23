#include "common.h"
#include "st16.h"

// The stage id word (0x29): the first object's rodata starts with it, which sets its jump tables'
// 8-byte alignment. Top-level asm, so that cc1 emits it before the jump tables.
INCLUDE_RODATA("asm/r3_st16/nonmatchings/r3_st16", D_80100000);

// Installs the stage's slot routine tables.
void st16_slot_tbl_set(void)
{
    STAGE_TABLE_3C0      = st16_em_kind_tbl;
    STAGE_TABLE_5A4      = st16_w5a4_kind_tbl;
    STAGE_TABLE_10C      = st16_shl_kind_tbl;
    STAGE_TABLE_48       = st16_w48_kind_tbl;
    STAGE_TABLE_24       = st16_eve_kind_tbl;
    STAGE_TABLE_50       = st16_w50_kind_tbl;
    STAGE_PL_BYTE(0x170) = 0;
}

// Sets up the current room: models, map, spawns.
void st16_room_init(void)
{
    void *spawn;
    sint16 *cells;

    Map_layer_set(st16_room_layer_tbl[Game_work.area_no]);
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_PL_BYTE(0x44E)      = 0;
    spawn                     = st16_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    STAGE_MAP_WORK_PTR->exits = st16_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st16_room_shade_tbl[st16_room_shade_idx[Game_work.area_no]],
                 st16_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
    st16_room_reset();
}

// Resets the room script's routines.
void st16_room_reset(void)
{
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st16_room_script(void)
{
    st16_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st16_room0_script_0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x31);
        wp->routine_4++;
    }
}

void st16_script_nop(void)
{
}

void st16_room2_script_0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_event_start(0x32);
        wp->routine_4++;
    }
}

// Sets the room-entry request (Room_entry): stage 0x10, room `mode`, at the origin.
void st16_event_31_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0x10;
    Room_entry_room     = mode;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st16_event_31_script_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;
    STAGE_WORK *other;
    sint32 mask = ~2;

    if (wp->frame_10 == 0)
    {
        child = wp->child_28;
        child->flags_0 &= mask;
        other = wp->child_24;
        child->flags_0 &= mask; // repeated in retail after loading child_24
        other->routine_1 = 1;
        other->routine_2 = 0;
    }
}

void st16_event_31_script_step_1(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st16_event_31_entry_set(1);
        wp->child_24->flags_0 &= 0xFC;
        child            = wp->child_28;
        child->routine_1 = 1;
        child->routine_2 = 1;
        child->flags_0 |= 2;
    }
}

void st16_event_31_script_step_2(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 8)
    {
        child            = wp->child_28;
        child->routine_1 = 2;
        child->routine_2 = 1;
        child->flags_0 |= 2;
    }
}

void st16_event_31_script_step_3(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st16_event_31_entry_set(0);
        wp->child_28->flags_0 &= 0xFC;
        child = wp->child_2C;
        child->flags_0 &= 0xFD;
        child            = wp->child_24;
        child->routine_0 = 2;
        child->routine_1 = 1;
        child->routine_2 = 2;
        child->flags_0 |= 3;
    }
}

void st16_event_31_script_step_4(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->routine_5 == 0 && Fade_busy == 0)
    {
        Fade_start(3);
        st16_event_31_entry_set(2);
        child            = wp->child_24;
        child->routine_0 = 2;
        child->routine_1 = 1;
        child->routine_2 = 5;
        wp->routine_5++;
    }
}

void st16_event_31_step_5(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st16_event_31_camera;
    wp->script_A4          = st16_event_31_script;
    for (i = 0; i < 3; i++)
    {
        Sce_slot_open(&st16_event_31_slots[i]);
    }
}

void st16_event_31_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st16_event_31_run(STAGE_ROOM_WORK *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Sce_camera_start(0, 0, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            Sound_seq_stop_all();
            st16_event_31_voice = (rand() >> 8) & 3;
            scene->work_A       = 0;
            switch (st16_event_31_voice)
            {
                case 0:
                    Cd_xa_play_id(0x20010010);
                    break;
                case 2:
                    scene->work_A = 0xFF;
                    Cd_xa_play_id(0x20010012);
                    break;
                case 1:
                case 3:
                    Cd_xa_play_id(0x20010011);
                    break;
            }
            wp->routine_4++;
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 2;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 4:
            Fade_start(2);
            wp->routine_4++;
            // fall through
        case 5:
            st16_event_31_step_5(wp);
            wp->routine_4++;
            // fall through
        case 6:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4 = 10;
                Sce_flag_on(0x25);
            }
            // fall through
        case 10:
            st16_event_31_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                Room_entry_mode       = 2;
                Room_entry_stage      = 0x13;
                Room_entry_room       = 0xB;
                Room_entry_dest_x     = -0x40;
                Room_entry_dest_y     = -1;
                Room_entry_dest_z     = 0xC0;
                Room_entry_rot        = 0x800;
                Room_entry_fade_out   = 0xFF;
                Room_entry_flags      = 0;
                Room_entry_fade_in    = 2;
                wp->flags_0           = 0;
                STAGE_GAME_BYTE(0x7B) = 1;
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
            }
            break;
    }
}

// Sets the room-entry request (Room_entry): stage 0xA, room `mode`, at the origin.
void st16_event_32_entry_set(uint8 mode)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 0xA;
    Room_entry_room     = mode;
    Room_entry_dest_z   = 0;
    Room_entry_dest_y   = 0;
    Room_entry_dest_x   = 0;
    Room_entry_rot      = 0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

void st16_event_32_script_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        child            = wp->child_24;
        child->routine_1 = 1;
        child->routine_2 = 0;
        child->flags_0 |= 3;
    }
}

void st16_event_32_script_step_1(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        st16_event_32_entry_set(1);
        child = wp->child_24;
        child->flags_0 &= 0xFC;
        child = wp->child_28;
        child->flags_0 |= 2;
    }
}

void st16_script_nop_a74(void)
{
}

void st16_event_32_script_step_3(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (wp->frame_10 == 0)
    {
        st16_event_32_entry_set(2);
        child            = wp->child_24;
        child->routine_1 = 2;
        child->routine_2 = 0;
        child->flags_0 |= 3;
        wp->child_28->flags_0 &= ~2;
        child = wp->child_2C;
        child->flags_0 &= ~2;
        pl->flags_0 &= 0xFE;
    }
}

void st16_event_32_script_step_4(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->routine_5 == 0)
    {
        if (STAGE_GAME_SCE_NO == 7 && Sce_flag_test(0x21) != 0)
        {
            *(uint8 *)wp->script_A4 = 0xFF;
            return;
        }
        if (Fade_busy == 0)
        {
            Fade_start(3);
            st16_event_32_entry_set(0);
            child            = wp->child_24;
            child->routine_1 = 3;
            child->routine_2 = 0;
            child->flags_0 |= 3;
            wp->routine_5++;
        }
    }
}

void st16_event_32_step_5(STAGE_ROOM_WORK *wp)
{
    sint32 i;

    Sce_camera_work.cmd_C0 = st16_event_32_camera;
    wp->script_A4          = st16_event_32_script;
    for (i = 0; i < 3; i++)
    {
        Sce_slot_open(&st16_event_32_slots[i]);
    }
}

void st16_event_32_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st16_event_32_run(STAGE_ROOM_WORK *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                Sce_camera_start(0, 0, 0);
                wp->routine_4++;
            }
            break;
        case 1:
            Sound_seq_stop_all();
            switch ((rand() >> 8) & 1)
            {
                case 0:
                    Cd_xa_play_id(0x2001001C);
                    break;
                case 1:
                    Cd_xa_play_id(0x2001001D);
                    break;
            }
            wp->routine_4++;
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 2;
                wp->routine_4++;
            }
            break;
        case 3:
            if (--wp->timer_C == 0)
            {
                wp->routine_4++;
            }
            break;
        case 4:
            Fade_start(2);
            wp->routine_4++;
            // fall through
        case 5:
            st16_event_32_step_5(wp);
            wp->routine_4++;
            // fall through
        case 6:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4 = 10;
            }
            // fall through
        case 10:
            st16_event_32_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                if (STAGE_GAME_SCE_NO == 7 && Sce_flag_test(0x21) != 0)
                {
                    Room_entry_stage  = 0x17;
                    Room_entry_room   = 3;
                    Room_entry_dest_x = 0;
                    Room_entry_dest_y = 0;
                    Room_entry_dest_z = 0;
                    Room_entry_rot    = 0;
                }
                else
                {
                    Room_entry_stage  = 0x1B;
                    Room_entry_room   = 6;
                    Room_entry_dest_x = -0x40;
                    Room_entry_dest_y = -1;
                    Room_entry_dest_z = 0xC0;
                    Room_entry_rot    = 0x800;
                }
                Room_entry_mode       = 2;
                Room_entry_flags      = 0;
                Room_entry_fade_out   = 0xFF;
                Room_entry_fade_in    = 2;
                wp->flags_0           = 0;
                STAGE_GAME_BYTE(0x7B) = 0;
                pl->flags_0 |= 1;
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
            }
            break;
    }
}

void st16_em0a_31_pose_0(void)
{
}
