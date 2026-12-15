#include "common.h"
#include "st05.h"

#ifdef __wasm32__
void stcom36_objs_end(void);
#endif

// Installs the stage's slot routine tables.
void st05_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st05_em_kind_tbl;
    STAGE_TABLE_5A4 = st05_w5a4_kind_tbl;
    STAGE_TABLE_10C = st05_shl_kind_tbl;
    STAGE_TABLE_48  = st05_w48_kind_tbl;
    STAGE_TABLE_24  = st05_eve_kind_tbl;
    STAGE_TABLE_50  = st05_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st05_room_init(void)
{
    STAGE_MAP_WORK *mw;
    sint32 room;
    void *spawns;
    STCOM_SVECTOR *pos;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st05_room_layer_tbl[Game_work.value_51]);
    room      = Game_work.value_51;
    mw->w     = STAGE_MAP_TBL[room].w;
    mw->h     = STAGE_MAP_TBL[room].h;
    mw->x0    = STAGE_MAP_TBL[room].x0;
    mw->z0    = STAGE_MAP_TBL[room].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[room].cells;
    mw->info  = STAGE_CELL_INFO;
    switch (room)
    {
        case 0:
            if (Sce_flag_test(0x208))
            {
                STAGE_PL.value_170 = 4;
                STAGE_PL.value_171 = 0;
                STAGE_PL.value_44E = -1;
            }
            else if (Sce_flag_test(0x235))
            {
                STAGE_PL.value_171 = 1;
                STAGE_PL.value_170 = 0;
                STAGE_PL.value_44E = -1;
            }
            else
            {
                STAGE_PL.value_44E = 0;
            }
            if (Sce_flag_test(0x214) && !Sce_flag_test(0x24A))
            {
                pos = st05_room_swap_cells;
                Map_obj_model_swap(Scr_cell_get(&pos[0]), 0xF0000);
                Map_obj_model_swap(Scr_cell_get(&pos[1]), 0xF0100);
            }
            break;
        case 1:
            if (!Sce_flag_test(9))
            {
                STAGE_PL.value_44E = 1;
            }
            break;
    }
    spawns                    = st05_room_spawn_tbl[Game_work.value_51];
    STAGE_MAP_WORK_PTR->exits = st05_room_exit_tbl[Game_work.value_51];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st05_room_shade_tbl[st05_room_shade_idx[Game_work.value_51]],
                 st05_room_fog_tbl[Game_work.value_51]);
    Automap_room_set(0);
    st05_room_reset();
}

void st05_event_05_script_0_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_28->routine_0 = 5;
        wp->child_28->routine_1 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        wp->child_28->routine_0 = 9;
        wp->child_28->routine_1 = 0;
    }
    if (wp->frame_10 == 0x5A)
    {
        wp->child_28->routine_0 = 6;
        wp->child_28->routine_1 = 0;
    }
}

void st05_event_05_script_0_step_1(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_28);
        wp->reserved09[1] |= 0x20;
        st05_event_05_pl->fixed_428.x = 0x072C0000;
        st05_event_05_pl->fixed_428.y = 0xFFFF0000;
        st05_event_05_pl->fixed_428.z = 0x137B0000;
        st05_event_05_pl->pos_438.x   = 0x72C;
        st05_event_05_pl->pos_438.y   = -1;
        st05_event_05_pl->pos_438.z   = 0x137B;
        st05_event_05_pl->value_442   = 0xC00;
        st05_event_05_pl->value_448   = 0x30;
    }
    if (wp->frame_10 == 0xF)
    {
        st05_event_05_pl->value_448 = 0x80;
        MojiTaskExec2(0, 7);
    }
}

void st05_event_05_script_0_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0x1E)
    {
        st05_event_05_pl->value_442 = 0x800;
        st05_event_05_pl->flags_0 ^= 2;
        st05_event_05_pl->value_448 = 0x30;
        wp->child_24->routine_0     = 2;
        wp->child_24->u_C.b.byte_D  = 9;
        wp->child_24->u_E.b.byte_E  = 0xF;
    }
    if (wp->frame_10 == 0xAC)
    {
        Model_uv_copy(wp->child_24->model_88, 0x10000F,
                      Uv_cell_offset(st05_event_05_eyes_1, 0x33, 0x37, 5));
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth_1, 0x33, 0x37, 5));
    }
}

void st05_event_05_script_0_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->position.z -= 0x40;
        st05_event_05_pl->flags_0 |= 2;
    }
    if (((ST05_OBJ *)wp->child_24)->value_A6 == 1)
    {
        Sound_call2(0x111, &wp->child_24->position);
    }
}

void st05_event_05_script_0_step_5(STAGE_ROOM *wp)
{
    sint32 i;

    if (wp->frame_10 == 0)
    {
        st05_event_05_pl->flags_0 ^= 2;
        wp->reserved09[1] = 0;
    }
    if (wp->frame_10 >= 3 && wp->frame_10 < 6)
    {
        Model_uv_copy(wp->child_24->model_88, 0x10000F,
                      Uv_cell_offset(st05_event_05_eyes[(wp->frame_10 - 1) << 1], 0x33, 0x37, 5));
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth[(wp->frame_10 - 1) << 1], 0x33, 0x37, 5));
    }
    if (wp->frame_10 == 0xF)
    {
        Model_uv_copy(wp->child_24->model_88, 0x10000F,
                      Uv_cell_offset(st05_event_05_eyes_5, 0x33, 0x37, 5));
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth_5, 0x33, 0x37, 5));
    }
    if (wp->frame_10 == 0x1E)
    {
        MojiTaskExec2(0, 9);
    }
    if (wp->frame_10 >= 0x2D && wp->frame_10 < 0x89)
    {
        i = wp->reserved09[1];
        if (st05_event_05_mouth_script[i] == -1)
        {
            wp->reserved09[1] = 0;
        }
        else if (st05_event_05_mouth_script[i] == 0)
        {
            wp->reserved09[1] = i - st05_event_05_mouth_script[i + 1];
        }
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth_script[wp->reserved09[1]], 0x33, 0x37, 5));
        wp->reserved09[1]++;
    }
    if (wp->frame_10 == 0x89)
    {
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth_5, 0x33, 0x37, 5));
    }
}

void st05_event_05_script_0_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st05_event_05_pl->flags_0 |= 2;
        st05_event_05_pl->value_448 = 0x30;
        wp->child_24->position.x -= 0x80;
        wp->child_24->position_fixed.v.x = wp->child_24->position.x << 16;
        wp->child_24->position_fixed.v.y = wp->child_24->position.y << 16;
        wp->child_24->position_fixed.v.z = wp->child_24->position.z << 16;
    }
    if (wp->frame_10 < 0xA)
    {
        wp->child_24->rotation.y += 0xB4;
    }
    if (wp->frame_10 == 0xA)
    {
        wp->child_24->rotation.y   = 0x708;
        wp->child_24->routine_0    = 3;
        wp->child_24->u_C.b.byte_D = 0;
        wp->child_24->u_E.b.byte_F = 0;
    }
    st05_event_05_pl->value_442 = Calc_degree2(&st05_event_05_pl->position,
                                               &wp->child_24->position);
}

void st05_event_05_script_0_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        st05_event_05_pl->value_448 = 0x81;
        MojiTaskExec2(0, 5);
        child = wp->child_24;
        if (child->flags_0 & 1)
        {
            Close_WORK_5A4(child);
            wp->reserved09[1] |= 0x10;
        }
    }
}

void st05_script_nop(void)
{
}

void st05_event_05_script_1_step_0(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        MojiTaskExec2(0, 0xEU);
        wp->child_28->routine_0    = 8;
        wp->child_28->u_E.b.byte_F = 0;
    }
}

void st05_event_05_script_0_step_2(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Model_uv_copy(wp->child_24->model_88, 0x10000FU,
                      Uv_cell_offset(st05_event_05_eyes[0], 0x33, 0x37, 5));
        Model_uv_copy(wp->child_24->model_88, 0x120011,
                      Uv_cell_offset(st05_event_05_mouth[0], 0x33, 0x37, 5));
        MojiTaskExec2(0, 8);
        wp->child_24->u_E.b.byte_F = 0;
        wp->child_24->routine_0    = 4;
    }
}

void st05_event_05_step_0(STAGE_ROOM *wp)
{
    STCOM_SVECTOR unused; // unused: reserves the frame's 8 extra bytes

    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x641) != 0)
    {
        Sce_camera_work.cmd_C0 = st05_event_05_camera_0;
        wp->tbl_A4             = st05_event_05_script_0;
    }
    else
    {
        Sce_camera_work.cmd_C0 = st05_event_05_camera_1;
        wp->tbl_A4             = st05_event_05_script_1;
    }
    wp->child_24      = st05_event_05_actors[0];
    wp->child_28      = st05_event_05_actors[1];
    wp->reserved09[2] = 0;
    wp->reserved09[1] = 0;
    wp->timer_C       = 0;
    wp->reserved09[1] = 1;
}

void st05_event_step_call_13e0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st05_event_05_run(STAGE_ROOM *wp)
{
    STCOM_FIXED_VECTOR cam;

    st05_event_05_pl = &STAGE_PL;
    switch (wp->routine_4)
    {
        case 0:
            st05_event_05_step_0(wp);
            wp->routine_4++;
            break;
        case 1:
            if (Player_control_off(st05_event_05_pl) != 0)
            {
                st05_event_05_pl->routine_0 = 3;
                st05_event_05_pl->routine_1 = 0;
                st05_event_05_pl->value_448 = 0x30;
                wp->routine_4++;
            }
            break;
        case 2:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
                break;
            }
            if (Sce_skip_check() != 0 && (wp->reserved09[1] & 1))
            {
                Moji_task_kill(0);
                Cd_subcmd(0, 1, 0);
                wp->routine_4++;
                break;
            }
            st05_event_step_call_13e0((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 3:
            if (!(Moji_flag & 0x08000000))
            {
                Sound_fade_start(0x10);
                wp->routine_4++;
            }
            break;
        case 4:
            if (Sound_fade_flags == 0)
            {
                Sound_call(7, 0, 0);
                wp->routine_4++;
            }
            break;
        case 5:
            Camera_work.mode_4                 = 1;
            st05_event_05_pl->fixed_428.x      = 0x7380000;
            st05_event_05_pl->fixed_428.y      = 0xFFFF0000;
            st05_event_05_pl->fixed_428.z      = 0x12E30000;
            st05_event_05_pl->value_442        = 0x64;
            st05_event_05_pl->position_fixed.x = 0x7380000;
            st05_event_05_pl->position_fixed.y = 0xFFFF0000;
            st05_event_05_pl->position_fixed.z = 0x12E30000;
            st05_event_05_pl->rotation.y       = 0x64;
            Obj_pos_adj_round(&st05_event_05_pl->fixed_428, &st05_event_05_pl->pos_438);
            Obj_pos_adj_round(&st05_event_05_pl->position_fixed, &st05_event_05_pl->position);
            Player_work.routine_1++;
            st05_event_05_pl->flags_0 |= 2;
            cam.x = Player_work.position.x;
            cam.y = Player_work.position.y - 0x96;
            cam.z = Player_work.position.z;
            Camera_return_resume();
            Camera_blend_from_set(&cam, 0x258, (Player_work.rotation.y - 0x824) & 0xFFF, 0);
            wp->flags_0 = 0;
            if (!(wp->reserved09[1] & 0x10))
            {
                Close_WORK_5A4(wp->child_24);
            }
            if (!(wp->reserved09[1] & 0x20))
            {
                Close_EM_WORK(wp->child_28);
            }
            Sound_work.volume_6 = 0x7F;
            Player_control_on(&Player_work);
            break;
    }
}

void st05_script_nop_16e8(void)
{
}

void st05_w5a4_09_05_open(void)
{
    STAGE_OBJ *obj;

    obj = Open_WORK_5A4();
    if (obj != NULL)
    {
        obj->flags_0            = 1;
        obj->kind_2             = 9;
        obj->value_4            = 5;
        obj->position_fixed.v.x = 0x72C0000;
        obj->position_fixed.v.y = -0x10000;
        obj->variant_3          = 0;
        obj->u_C.b.byte_C       = 0;
        obj->u_C.b.byte_D       = 0;
        obj->u_E.b.byte_E       = 0;
        obj->u_E.b.byte_F       = 0;
        obj->position_fixed.v.z = 0x145F0000;
        Obj_pos_adj_round(&obj->position_fixed.v, &obj->position);
    }
    obj = Open_EM_WORK();
    if (obj != NULL)
    {
        obj->flags_0            = 1;
        obj->kind_2             = 0x2A;
        obj->position_fixed.v.x = 0x7EC0000;
        obj->position_fixed.v.y = -0x10000;
        obj->value_4            = 0;
        obj->variant_3          = 0;
        obj->u_C.b.byte_C       = 0;
        obj->u_C.b.byte_D       = 0;
        obj->u_E.b.byte_E       = 0;
        obj->u_E.b.byte_F       = 0;
        obj->position_fixed.v.z = 0x145F0000;
        Obj_pos_adj_round(&obj->position_fixed.v, &obj->position);
    }
}

void st05_event_06_run(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work) != 0)
            {
                st05_event_06_step_0(wp);
                wp->routine_4++;
            }
            break;
        case 1:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
                wp->routine_5++;
                break;
            }
            if (Sce_skip_check() != 0)
            {
                wp->routine_4             = 6;
                wp->routine_5             = 0;
                *(uint16 *)&wp->routine_6 = 0;
            }
            st05_event_step_call_1be4((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            Sce_script_update();
            break;
        case 2:
            if (Cd_read_sync2() == 0)
            {
                wp->routine_4++;
            }
            break;
        case 3:
            Cd_xa_play_id(0x20000000);
            wp->routine_4++;
            break;
        case 4:
            if (Sce_cd_reading() == 0)
            {
                break;
            }
            Close_WORK_5A4(wp->child_28);
            st05_event_06_step_4(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (wp->routine_8 == 0xFF)
            {
                wp->routine_4++;
                break;
            }
            if (Sce_skip_check() != 0)
            {
                wp->routine_4             = 6;
                *(uint16 *)&wp->routine_6 = 0;
            }
            st05_event_step_call_1be4((STAGE_ROOM_WORK *)wp);
            Sce_camera_script_exec();
            if (st05_event_06_dark_on != 0)
            {
                st05_event_06_dark_draw();
            }
            switch (st05_event_06_shake_on)
            {
                case 0:
                    Sce_camera_work.off_A4 = 0;
                    break;
                case 1:
                    Sce_camera_work.off_A4 = st05_event_06_shake_tbl[STAGE_FRAME & 3] << 16;
                    break;
            }
            Sce_script_update();
            break;
        case 6:
            st05_event_06_step_6(wp);
            break;
    }
}

void st05_event_06_step_0(STAGE_ROOM *wp)
{
    wp->reserved09[2] = Camera_work.flag_2;
    wp->reserved09[1] = Camera_work.flag_3;
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st05_event_06_camera_0;
    Sce_slot_open(&st05_event_06_slots_1[0]);
    wp->tbl_A4             = st05_event_06_script_0;
    wp->reserved09[2]      = 0;
    wp->reserved09[1]      = 0;
    wp->timer_C            = 0;
    st05_event_06_shake_on = 0;
    st05_event_06_dark_on  = 0;
}

void st05_event_06_step_4(STAGE_ROOM *wp)
{
    wp->word_14 = 0;
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st05_event_06_camera_1;
    Sce_slot_open(st05_event_06_slots_0);
    Sce_slot_open(st05_event_06_slots_0 + 0x28);
    Sce_slot_open(st05_event_06_slots_0 + 0x3C);
    Sce_slot_open(st05_event_06_slots_0 + 0x50);
    Sce_slot_open(st05_event_06_slots_0 + 0x64);
    Sce_slot_open(st05_event_06_slots_0 + 0x78);
    SetTile(&st05_event_06_dark_tiles[0]);
    SetTile(&st05_event_06_dark_tiles[1]);
    st05_event_06_dark_tiles[0].r0 = st05_event_06_dark_tiles[1].r0 = 8;
    st05_event_06_dark_tiles[0].g0 = st05_event_06_dark_tiles[1].g0 = 8;
    st05_event_06_dark_tiles[0].b0 = st05_event_06_dark_tiles[1].b0 = 8;
    st05_event_06_dark_tiles[0].w = st05_event_06_dark_tiles[1].w = 0x140;
    st05_event_06_dark_tiles[0].h = st05_event_06_dark_tiles[1].h = 0xF0;
    st05_event_06_dark_tiles[0].x0 = st05_event_06_dark_tiles[1].x0 = 0;
    st05_event_06_dark_tiles[0].y0 = st05_event_06_dark_tiles[1].y0 = 0;
    st05_event_06_dark_tiles[0].code |= 2;
    st05_event_06_dark_tiles[1].code |= 2;
    wp->tbl_A4             = st05_event_06_script_1;
    wp->reserved09[2]      = 0;
    wp->reserved09[1]      = 0;
    wp->timer_C            = 0;
    wp->routine_8          = 1;
    st05_event_06_shake_on = 0;
    st05_event_06_dark_on  = 0;
}

void st05_event_step_call_1be4(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_8 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
}

void st05_event_06_step_6(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *obj;

    pl = &STAGE_PL;
    switch (wp->routine_6)
    {
        case 0:
            if (wp->routine_5 == 0)
            {
                if (wp->routine_7 == 0)
                {
                    wp->routine_7 = 1;
                    Fade_start(0xA);
                    Sound_fade_start(0x40);
                }
                if (Fade_busy != 0 || Sound_fade_flags != 0 || Cd_read_sync2() != 0)
                {
                    break;
                }
                st05_entry_set(1);
                Fade_start(2);
            }
            else
            {
                st05_entry_set(1);
                Cd_subcmd(0, 1, 0);
            }
            wp->routine_6++;
            // fall through
        case 1:
            Obj_work_flag_change(0x156, 0x80);
            Sce_camera_work.cmd_C0 = st05_event_06_camera_2;
            Sce_camera_script_exec();
            Sce_script_update();
            pl->pos_438.x = 0x400;
            pl->pos_438.y = -1;
            pl->pos_438.z = 0x1BE0;
            pl->value_442 = 0x800;
            pl->value_440 = 0;
            pl->value_444 = 0;
            pl->flags_0 |= 2;
            pl->fixed_428.x = pl->pos_438.x << 16;
            pl->fixed_428.y = pl->pos_438.y << 16;
            pl->fixed_428.z = pl->pos_438.z << 16;
            pl->routine_1++;
            pl->flags_bd |= 0x10;
            wp->routine_6++;
            break;
        case 2:
            obj = Open_WORK_5A4();
            if (obj != NULL)
            {
                obj->flags_0               = 1;
                *(uint32 *)&obj->u_C       = 0;
                obj->u_E.b.byte_F          = 1;
                obj->position.x            = 0x400;
                obj->position.y            = -1;
                obj->position.z            = 0x2100;
                obj->kind_2                = 0;
                obj->value_4               = 0;
                obj->variant_3             = 0;
                *(uint32 *)&obj->routine_0 = 0;
                obj->value_44.value        = 0;
                obj->value_48.value        = 0;
                obj->position_fixed.v.x    = obj->position.x << 16;
                obj->position_fixed.v.y    = obj->position.y << 16;
                obj->position_fixed.v.z    = obj->position.z << 16;
            }
            obj->life_max_B0 = 0;
            obj->life_6E     = 0;
            Gauge_open(obj, 0, 0, 0x60, 0x2C203080);
            Player_control_on(pl);
            Camera_work.mode_4 = 1;
            Camera_reset();
            Camera_work.flag_2 = wp->reserved09[2];
            Camera_work.flag_3 = wp->reserved09[1];
            wp->flags_0        = 0;
            Sound_call(6, 0, 0);
            break;
    }
}

void st05_event_06_script_0_step_0(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (wp->frame_10 == 0)
    {
        *(uint16 *)&Player_work.routine_0 = 3;
        pl->flags_0 &= ~2;
        Work_stage_close(pl);
        Cd_read_comb(0x55);
    }
}

void st05_event_06_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *a;
    STAGE_OBJ *b;
    STAGE_OBJ *c;

    a = wp->child_34;
    b = wp->child_38;
    c = wp->child_3C;
    if (wp->frame_10 == 0)
    {
        *(uint16 *)&a->routine_2 = 0;
        *(uint16 *)&b->routine_2 = 0;
        *(uint16 *)&c->routine_2 = 0;
        st05_event_06_dark_on    = 1;
        st05_event_06_dark_r_0   = 0x40;
        st05_event_06_dark_g_0   = 0x40;
        st05_event_06_dark_b_0   = 0x10;
        st05_event_06_dark_r_1   = 0x48;
        st05_event_06_dark_g_1   = 0x48;
        st05_event_06_dark_b_1   = 0x12;
    }
    if (wp->frame_10 == 0x64)
    {
        *(uint16 *)&b->routine_2 = 1;
    }
    if (wp->frame_10 == 0x6C)
    {
        *(uint16 *)&a->routine_2 = 1;
        *(uint16 *)&c->routine_2 = 1;
    }
}

void st05_event_06_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        st05_entry_set(3);
        child->routine_1             = 0;
        *(uint16 *)&child->routine_2 = 0;
        st05_event_06_dark_on        = 0;
    }
}

void st05_event_06_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_OBJ *a;
    STAGE_OBJ *b;
    STAGE_OBJ *c;

    a = wp->child_34;
    b = wp->child_38;
    c = wp->child_3C;
    if (wp->frame_10 == 0)
    {
        st05_entry_set(1);
        *(uint16 *)&a->routine_2 = 2;
        *(uint16 *)&b->routine_2 = 2;
        *(uint16 *)&c->routine_2 = 2;
        st05_event_06_dark_on    = 1;
        st05_event_06_dark_r_0   = 0x40;
        st05_event_06_dark_g_0   = 0x40;
        st05_event_06_dark_b_0   = 0x10;
        st05_event_06_dark_r_1   = 0x48;
        st05_event_06_dark_g_1   = 0x48;
        st05_event_06_dark_b_1   = 0x12;
    }
}

void st05_event_06_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *a;
    STAGE_OBJ *b;
    STAGE_OBJ *c;
    STAGE_OBJ *d;

    a = wp->child_34;
    b = wp->child_38;
    c = wp->child_3C;
    d = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        st05_entry_set(3);
        a->routine_0             = 2;
        b->routine_0             = 2;
        c->routine_0             = 2;
        *(uint16 *)&d->routine_2 = 1;
        st05_event_06_dark_on    = 0;
    }
}

void st05_event_06_script_1_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        child->routine_1             = 0;
        *(uint16 *)&child->routine_2 = 2;
    }
}

void st05_event_06_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        *(uint16 *)&child->routine_2 = 3;
    }
}

void st05_event_06_script_1_step_6(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        *(uint16 *)&child->routine_2 = 4;
    }
}

void st05_event_06_script_1_step_7(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    child = wp->child_24;
    other = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        other->flags_0 &= ~2;
        child->routine_1             = 1;
        *(uint16 *)&child->routine_2 = 0;
        st05_entry_set(1);
    }
}

void st05_event_06_script_1_step_8(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0x19)
    {
        child->routine_1 = 4;
    }
}

void st05_event_06_script_1_step_9(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *child;

    pl    = &Player_work;
    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->routine_1      = 0;
        STAGE_PL.pos_438.x    = 0x400;
        STAGE_PL.pos_438.y    = -1;
        STAGE_PL.pos_438.z    = 0x1F00;
        STAGE_PL.fixed_428.x  = 0x4000000;
        STAGE_PL.fixed_428.y  = 0xFFFF0000;
        STAGE_PL.fixed_428.z  = 0x1F000000;
        STAGE_PL.value_442    = 0xC00;
        STAGE_PL.value_448    = 0x80;
        STAGE_PL.value_440    = 0;
        STAGE_PL.value_444    = 0;
        st05_event_06_dark_on = 1;
        st05_event_06_dark_r_0 = st05_event_06_dark_r_1 = 8;
        st05_event_06_dark_g_0 = st05_event_06_dark_g_1 = 8;
        st05_event_06_dark_b_0 = st05_event_06_dark_b_1 = 8;
        pl->flags_0 |= 2;
    }
    else if (wp->frame_10 < 0x1A)
    {
        st05_event_06_dark_r_0 = st05_event_06_dark_r_1 += 3;
        st05_event_06_dark_g_0 = st05_event_06_dark_g_1 += 3;
        st05_event_06_dark_b_0 = st05_event_06_dark_b_1 += 3;
    }
    if (wp->frame_10 <= 0x40)
    {
        STAGE_PL.eyes_168  = 0;
        STAGE_PL.mouth_169 = 0;
    }
    else
    {
        STAGE_PL.eyes_168  = 0xC;
        STAGE_PL.mouth_169 = 0xC;
    }
}

void st05_event_06_script_1_step_10(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        st05_event_06_dark_on = 0;
        child->routine_1      = 5;
    }
    else
    {
        STAGE_PL.eyes_168  = 0;
        STAGE_PL.mouth_169 = 0;
    }
}

void st05_event_06_script_1_step_11(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;

    pl    = &STAGE_PL;
    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        child->routine_1   = 6;
        child->routine_2   = 0;
        STAGE_PL.value_442 = 0x800;
        wp->routine_7      = 0;
    }
    if (wp->routine_7 == 0)
    {
        if (child->position.y == -1)
        {
            wp->routine_7          = 1;
            st05_event_06_pl_vy    = -0x160;
            STAGE_PL.value_448     = 0x22;
            STAGE_PL.value_74      = 1;
            st05_event_06_shake_on = 1;
            wp->routine_6          = 4;
        }
    }
    else
    {
        if (wp->routine_6 != 0)
        {
            wp->routine_6--;
        }
        else
        {
            st05_event_06_shake_on = 0;
        }
        pl->fixed_428.y += st05_event_06_pl_vy << 12;
        pl->pos_438.y = pl->fixed_428.y >> 16;
        st05_event_06_pl_vy += 0x30;
        pl->pos_438.z -= 0x14;
    }
}

void st05_event_06_script_1_step_12(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *child;

    pl    = &Player_work;
    child = wp->child_24;
    if (wp->frame_10 == 0)
    {
        STAGE_PL.value_448 = 0;
        pl->flags_0 &= ~2;
        STAGE_PL.fixed_428.z      = STAGE_PL.pos_438.z << 16;
        *(uint16 *)&wp->routine_6 = 0;
    }
    if (wp->frame_10 == 0x46)
    {
        child->routine_1 = 7;
    }
}

void st05_event_06_script_1_step_13(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    pl    = &Player_work;
    child = wp->child_2C;
    other = wp->child_30;
    if (wp->frame_10 == 0)
    {
        child->position.x            = 0x400;
        *(uint32 *)&child->routine_0 = 0;
        child->position.y            = -0x400;
        child->u_C.timer             = 0;
        child->routine_1             = 1;
        child->position.z            = 0x2108;
        child->u_E.b.byte_F          = 1;
        child->position_fixed.v.x    = child->position.x << 16;
        child->value_44.value        = 0;
        child->value_48.value        = 0;
        child->position_fixed.v.y    = child->position.y << 16;
        child->position_fixed.v.z    = child->position.z << 16;
        other->u_E.b.byte_F          = 1;
        pl->flags_0 |= 2;
    }
}

void st05_event_06_script_1_step_14(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;

    pl    = &STAGE_PL;
    child = wp->child_2C;
    if (wp->frame_10 == 0)
    {
        child->u_C.b.byte_D = 1;
        child->u_E.b.byte_E++;
    }
    else if (wp->frame_10 == 1)
    {
        st05_event_06_pl_talk_count = 0;
        st05_event_06_pl_talk       = 0;
        st05_event_06_pl_eyes       = 0;
        st05_event_06_pl_mouth      = 0;
    }
    if (wp->reserved09[0] == 2)
    {
        if (wp->frame_10 == 0)
        {
            pl->value_448 = 0x81;
        }
        st05_event_06_pl_eyes = 6;
        if (wp->frame_10 == 0xF || wp->frame_10 == 0x2D)
        {
            st05_event_06_pl_talk = 1;
        }
        else if (wp->frame_10 == 0x19)
        {
            st05_event_06_pl_talk       = 0;
            st05_event_06_pl_talk_count = 0;
            st05_event_06_pl_mouth      = 0;
        }
        else if (wp->frame_10 == 0x7D)
        {
            st05_event_06_pl_talk       = 0;
            st05_event_06_pl_talk_count = 0;
            st05_event_06_pl_mouth      = 6;
        }
        if (st05_event_06_pl_talk != 0)
        {
            switch ((st05_event_06_pl_talk_count / 3) & 7)
            {
                case 2:
                case 5:
                    st05_event_06_pl_mouth = 6;
                    break;
                case 0:
                case 4:
                case 6:
                    st05_event_06_pl_mouth = 0xA;
                    break;
                case 1:
                case 3:
                case 7:
                    st05_event_06_pl_mouth = 0;
                    break;
            }
            st05_event_06_pl_talk_count++;
        }
    }
    else if (wp->reserved09[0] == 4)
    {
        st05_event_06_pl_eyes  = 6;
        st05_event_06_pl_mouth = 6;
    }
    else if (wp->reserved09[0] == 7)
    {
        if (wp->frame_10 == 0)
        {
            pl->value_448 = 0x82;
        }
        st05_event_06_pl_eyes = 4;
        if (wp->frame_10 == 0xA)
        {
            st05_event_06_pl_talk = 1;
        }
        if (wp->frame_10 == 0x3C)
        {
            st05_event_06_pl_talk       = 0;
            st05_event_06_pl_talk_count = 0;
            st05_event_06_pl_mouth      = 0;
        }
        if (st05_event_06_pl_talk != 0)
        {
            switch ((st05_event_06_pl_talk_count / 3) & 7)
            {
                case 0:
                case 4:
                case 6:
                    st05_event_06_pl_mouth = 0x16;
                    break;
                case 2:
                case 5:
                    st05_event_06_pl_mouth = 0xA;
                    break;
                case 1:
                case 3:
                case 7:
                    st05_event_06_pl_mouth = 0;
                    break;
            }
            st05_event_06_pl_talk_count++;
        }
    }
    STAGE_PL.eyes_168  = st05_event_06_pl_eyes;
    STAGE_PL.mouth_169 = st05_event_06_pl_mouth;
}

void st05_event_06_script_1_step_22(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    child = wp->child_2C;
    other = wp->child_30;
    if (wp->frame_10 == 0)
    {
        child->u_C.b.byte_D = 1;
        child->u_E.b.byte_E++;
    }
    if (wp->frame_10 == 0x122)
    {
        Close_WORK_5A4(child);
        other->u_E.b.byte_F = 1;
    }
}

void st05_event_06_script_1_step_23(void)
{
    STAGE_PL.eyes_168  = 0;
    STAGE_PL.mouth_169 = 0;
}

void st05_entry_set(uint8 arg0)
{
    Room_entry_mode     = -1;
    Room_entry_stage    = 5;
    Room_entry_dest_x   = 0x400;
    Room_entry_dest_y   = -1;
    Room_entry_dest_z   = 0x1BE0;
    Room_entry_rot      = 0x800;
    Room_entry_room     = arg0;
    Room_entry_flags    = 0;
    Room_entry_fade_out = 0xFF;
    Room_entry_fade_in  = 0xFF;
}

// Draws the subtractive full-screen quad of event 06.
void st05_event_06_dark_draw(void)
{
    POLY_FT4 *poly;
    DR_MODE *mode;

    poly              = *STAGE_PACKET_PTR;
    *STAGE_PACKET_PTR = poly + 2;
    Mem_copy_blocks(&st05_event_06_dark_tiles[ST05_BUFFER_INDEX], poly, 4);
    mode = (DR_MODE *)(poly + 1);
    Mem_copy_blocks(&st05_event_06_dark_modes[ST05_BUFFER_INDEX], mode, 3);
    SetDrawMode(mode, 0, 0, GetTPage(2, 2, 0, 0), NULL);
    addPrim(&Disp_env_ptr->ot_74, poly);
    addPrim(&Disp_env_ptr->ot_74, mode);
}

void st05_event_07_run(STAGE_ROOM *wp)
{
    st05_event_07_tbl[wp->routine_4](wp);
}

void st05_event_07_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(8, 0x80);
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl))
            {
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st05_event_07_camera_0;
                wp->tbl_A4             = st05_event_07_script_0;
                wp->timer_C            = 0;
                pl->routine_0          = 3;
                pl->routine_1          = 1;
                pl->pos_438.x          = 0x400;
                pl->pos_438.y          = -1;
                pl->pos_438.z          = 0x1900;
                pl->value_442          = 0x800;
                pl->value_440          = 0;
                pl->value_444          = 0;
                pl->value_448          = 0;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->routine_5   = 0;
                wp->routine_7   = 0;
                wp->routine_4++;
                Sce_camera_script_exec();
                Sce_script_update();
            }
            break;
    }
}

#ifdef __wasm32__
void st05_event_07_pl_demo(STAGE_ROOM *wp);
void st05_event_07_child_demo(STAGE_ROOM *wp);
#endif

void st05_event_07_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *child;

    pl = &STAGE_PL;
    if (Sce_skip_check())
    {
        wp->routine_6 = 1;
    }
    switch (wp->routine_5)
    {
        case 0:
            pl->routine_1++;
            wp->routine_5++;
            break;
        case 1:
            Gauge_clear();
            pl->flags_bd |= 0x20;
            wp->routine_6     = 0;
            wp->reserved09[1] = 0;
            wp->reserved09[2] = 0;
            wp->routine_5++;
            break;
        case 2:
            st05_event_07_pl_demo(wp);
            st05_event_07_child_demo(wp);
            if (wp->routine_6 == 1)
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
        case 3:
            if (Sce_cd_reading())
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st05_event_07_camera_1;
                wp->tbl_A4             = st05_event_07_script_1;
                pl->routine_0          = 3;
                pl->routine_1          = 1;
                pl->pos_438.x          = -0x200;
                pl->pos_438.z          = 0x1900;
                pl->value_442          = 0x940;
                pl->pos_438.y          = -1;
                pl->value_440          = 0;
                pl->value_444          = 0;
                pl->value_448          = 0x30;
                pl->flags_0 &= ~2;
                pl->flags_bd |= 0x10;
                pl->fixed_428.x           = pl->pos_438.x << 16;
                pl->fixed_428.y           = pl->pos_438.y << 16;
                pl->fixed_428.z           = pl->pos_438.z << 16;
                child                     = wp->child_24;
                child->position.x         = -0x1C0;
                child->position.z         = 0x1978;
                child->position.y         = -1;
                child->position_fixed.v.x = child->position.x << 16;
                child->position_fixed.v.y = child->position.y << 16;
                child->position_fixed.v.z = child->position.z << 16;
                child->rotation.x         = 0;
                child->rotation.y         = 0x140;
                child->rotation.z         = 0;
                wp->routine_7             = 0;
                wp->routine_5++;
            }
            break;
        case 4:
            if (wp->routine_8 != 0xFF)
            {
                wp->tbl_A4[1](wp);
                if (wp->routine_6 == 1)
                {
                    wp->routine_6 = 2;
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            else
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
        default:
            Sce_script_update();
            return;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

#ifdef __wasm32__
void st05_pl_face_set(sint32 index);
#endif

void st05_event_07_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_6)
    {
        case 0:
            Close_EM_WORK(wp->child_28);
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            Camera_reset();
            wp->flags_0 = 0;
            break;
        case 1:
            switch (wp->routine_5)
            {
                case 0:
                    Draw_dist_far();
                    Obj_work_flag_change(0x76, 0x80);
                    Cd_subcmd(0, 1, 0);
                    STAGE_PL.routine_0   = 3;
                    STAGE_PL.routine_1   = 1;
                    STAGE_PL.pos_438.x   = -0x200;
                    STAGE_PL.pos_438.y   = -1;
                    STAGE_PL.pos_438.z   = 0x1900;
                    STAGE_PL.fixed_428.x = -0x200 << 16;
                    STAGE_PL.fixed_428.y = -1 << 16;
                    STAGE_PL.fixed_428.z = 0x1900 << 16;
                    STAGE_PL.value_440   = 0;
                    STAGE_PL.value_442   = 0x940;
                    STAGE_PL.value_444   = 0;
                    STAGE_PL.value_448   = 0;
                    STAGE_PL.flags_bd |= 0x10;
                    wp->routine_5++;
                    break;
                case 1:
                    Player_control_on(&Player_work);
                    Camera_work.mode_4 = 1;
                    Camera_reset();
                    wp->flags_0 = 0;
                    break;
            }
            break;
        case 2:
            switch (wp->routine_5)
            {
                case 0:
                    Draw_dist_far();
                    Obj_work_flag_change(0x56, 0x80);
                    Cd_subcmd(0, 1, 0);
                    st05_pl_face_set(0);
                    st05_pl_face_update(&STAGE_PL);
                    wp->routine_5++;
                    break;
                case 1:
                    Player_control_on(&Player_work);
                    Camera_work.mode_4 = 1;
                    Camera_reset();
                    wp->flags_0 = 0;
                    break;
            }
            break;
    }
}

void st05_event_07_pl_demo(STAGE_ROOM *wp)
{
    ST05_PL_VIEW *pl;
    sint16 angle;

    Pl_demo_pad[0] = 0;
    pl             = &ST05_PL;
    switch (wp->reserved09[1])
    {
        case 0:
            if (wp->frame_10 == 0x3C)
            {
                wp->reserved09[1]++;
            }
            break;
        case 1:
            if ((pl->rotation.y & 0xFFF) < 0x400)
            {
                pl->push_438.y = -1;
                angle = pl->push_438.x = 0x400;
                pl->push_438.z         = 0x1900;
                pl->angle_442          = angle;
                pl->value_440          = 0;
                pl->value_444          = 0;
                pl->flags_bd |= 0x10;
                pl->push_428.x = pl->push_438.x << 16;
                pl->push_428.y = pl->push_438.y << 16;
                pl->push_428.z = pl->push_438.z << 16;
                wp->reserved09[1]++;
            }
            else
            {
                Pl_demo_pad[0] = pl->pad_128;
            }
            break;
        case 2:
            Pl_demo_pad[0] = 0;
            if (wp->frame_10 == 0x82)
            {
                wp->reserved09[1]++;
            }
            break;
        case 3:
            if (pl->position.x < -0x1C0)
            {
                pl->push_438.x = -0x1C0;
                pl->push_438.y = -1;
                pl->push_438.z = 0x1900;
                pl->angle_442  = 0x400;
                pl->value_440  = 0;
                pl->value_444  = 0;
                pl->flags_bd |= 0x10;
                pl->push_428.x = pl->push_438.x << 16;
                pl->push_428.y = pl->push_438.y << 16;
                pl->push_428.z = pl->push_438.z << 16;
                wp->reserved09[1]++;
            }
            else
            {
                Pl_demo_pad[0] = pl->value_124;
            }
            break;
        case 4:
            if ((pl->rotation.y & 0xFFF) > 0x800)
            {
                pl->push_438.x = -0x1C0;
                pl->push_438.y = -1;
                pl->push_438.z = 0x1900;
                pl->angle_442  = 0x800;
                pl->value_440  = 0;
                pl->value_444  = 0;
                pl->flags_bd |= 0x10;
                pl->push_428.x = pl->push_438.x << 16;
                pl->push_428.y = pl->push_438.y << 16;
                pl->push_428.z = pl->push_438.z << 16;
                wp->reserved09[1]++;
            }
            else
            {
                Pl_demo_pad[0] = pl->pad_12A;
            }
            break;
        case 5:
            pl->routine_1++;
            wp->reserved09[1]++;
            break;
        case 6:
            if (pl->routine_1 == 0 && wp->reserved09[2] == 5)
            {
                pl->flags_bd = (pl->flags_bd & ~0x20) | 0x40;
                Cd_xa_play_id(0x20000006);
                wp->routine_5++;
            }
            break;
    }
}

void st05_event_07_child_demo(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    sint32 t;

    child = wp->child_24;
    switch (wp->reserved09[2])
    {
        case 0:
            if (wp->frame_10 == 0x3C)
            {
                Sce_slot_open(st05_event_07_child_slots);
                wp->reserved09[2]++;
            }
            break;
        case 1:
            t                         = wp->frame_10 - 0x3C;
            child->position.x         = (t * 0x8C + (0x20 - t) * 0x400) / 32;
            child->position.z         = (t * 0x1C7B + (0x20 - t) * 0x2100) / 32;
            child->position.y         = Scr_height_check(child) + (-(Sin_tbl[t] << 9) >> 12);
            child->position_fixed.v.x = child->position.x << 16;
            child->position_fixed.v.y = child->position.y << 16;
            child->position_fixed.v.z = child->position.z << 16;
            if (wp->frame_10 == 0x5C)
            {
                child->routine_2 = 0;
                child->routine_1++;
                wp->reserved09[2]++;
            }
            break;
        case 2:
            t                         = wp->frame_10 - 0x5C;
            child->position.x         = (t * -0x1C0 + (0x14 - t) * 0x8C) / 20;
            child->position.z         = (t * 0x1978 + (0x14 - t) * 0x1C7B) / 20;
            child->position.y         = Scr_height_check(child);
            child->position_fixed.v.x = child->position.x << 16;
            child->position_fixed.v.z = child->position.z << 16;
            child->position_fixed.v.y = child->position.y << 16;
            if (wp->frame_10 == 0x70)
            {
                child->routine_2 = 0;
                child->routine_1++;
                wp->reserved09[2]++;
            }
            break;
        case 3:
            if (wp->frame_10 == 0xE6)
            {
                child->routine_2 = 0;
                child->routine_1++;
                wp->reserved09[2]++;
            }
            break;
        case 4:
            if (wp->frame_10 == 0x104)
            {
                wp->reserved09[2]++;
            }
            break;
        case 5:
            break;
    }
}

void st05_script_nop_3558(void)
{
}

void st05_event_07_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    if (wp->frame_10 == 0)
    {
        STAGE_PL.value_448 = 0x88;
        pl->flags_0 |= 2;
        st05_pl_face_set(1);
    }
    if (wp->frame_10 == 0x14 || wp->frame_10 == 0x32 || wp->frame_10 == 0x50)
    {
        st05_pl_face_set(2);
    }
    else if (wp->frame_10 == 0x28 || wp->frame_10 == 0x46 || wp->frame_10 == 0x64)
    {
        st05_pl_face_set(1);
    }
    st05_pl_face_update(pl);
}

void st05_event_07_script_1_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    if (wp->frame_10 == 0)
    {
        pl                 = &Player_work;
        STAGE_PL.eyes_168  = 0;
        STAGE_PL.mouth_169 = 0;
        pl->flags_0 &= ~2;
        st05_event_07_child_next(wp);
    }
}

void st05_event_07_script_1_step_3(STAGE_ROOM *wp)
{
    sint32 i;

    if (wp->frame_10 == 0)
    {
        for (i = 0; i < 0x40; i++)
        {
            Close_EFFECT_WORK(&Effect_work_tbl[i]);
        }
        Sce_slot_open(st05_event_07_slots_0);
    }
}

void st05_event_07_script_1_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        st05_event_07_child_next(wp);
    }
    if (wp->routine_7 == 1)
    {
        Sce_slot_open(st05_event_07_slots_1);
        wp->routine_7++;
    }
}

void st05_script_nop_3734(void)
{
}

void st05_script_nop_373c(void)
{
}

void st05_event_07_child_next(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;
    STAGE_OBJ *other;

    child = wp->child_24;
    child->routine_0++;
    other            = wp->child_24;
    other->routine_1 = 0;
}

void st05_pl_face_set(sint32 index)
{
    st05_pl_face.shape_0 = st05_pl_face.prev_2 = st05_pl_face.index_4 = 0;
    st05_pl_face.shape_6 = st05_pl_face.prev_8 = st05_pl_face.index_A = 0;
    st05_pl_face.eyes_C   = st05_pl_eyes_tbl[index];
    st05_pl_face.mouth_10 = st05_pl_mouth_tbl[index];
}

void st05_pl_face_update(STAGE_PL_VIEW *pl)
{
    STAGE_FACE16 *face;

    face                = &st05_pl_face;
    st05_pl_face_prev_2 = face->shape_0;
    if (st05_pl_face_eyes_C[st05_pl_face_index_4 + 1] != 0x3FFF)
    {
        if (st05_pl_face_eyes_C[st05_pl_face_index_4 + 1] == 0x7FFF)
        {
            st05_pl_face_index_4 = 0;
        }
        else
        {
            st05_pl_face_index_4++;
        }
    }
    face->shape_0 = face->eyes_C[face->index_4];
    face->prev_8  = face->shape_6;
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
    pl->eyes_168  = face->shape_0;
    pl->mouth_169 = face->shape_6;
}

void st05_event_0e_step_2(STAGE_ROOM *wp)
{
    ST05_PL_SAVE *pl;

    pl = (ST05_PL_SAVE *)&Player_work;
    switch (wp->routine_6)
    {
        case 0:
            if (!Player_control_off(pl))
            {
                break;
            }
            Sce_script_timer_clear();
            wp->routine_6++;
            // fall through
        case 1:
            pl->routine_8 = 3;
            pl->routine_9 = 1;
            pl->flags_BD |= 0x10;
            pl->pos_438   = pl->position;
            pl->fixed_428 = pl->position_fixed;
            pl->rot_440   = pl->rotation;
            pl->anim_448  = 0x35;
            Sce_flag_off(0x60A);
            wp->timer_C = 0x2D;
            wp->routine_6++;
            Gauge_clear();
            MojiTaskExec2(0, 0x28);
            break;
        case 2:
            if (!(Moji_flag & 0x80000000))
            {
                wp->routine_6++;
            }
            break;
        case 3:
            Player_control_on(pl);
            wp->flags_0 = 0;
            Sce_flag_on(0x620);
            Sce_flag_on(0x52D);
            break;
    }
}

void st05_event_0e_run(STAGE_ROOM_WORK *wp)
{
    STAGE_REC *rec;

    st05_event_0e_tbl[wp->routine_4](wp);
    for (rec = st05_event_task_tbl; rec < &st05_event_task_tbl[8]; rec++)
    {
        if (rec->active_0 & 1)
        {
            ((STAGE_SLOT_FUNC)rec->data_4)(rec);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

void st05_event_0e_step_1(STAGE_ROOM_WORK *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl) != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st05_event_0e_camera_1;
                wp->tbl_A4             = st05_event_0e_script_1;
                stcom36_objs_open(3);
                st05_event_task_clear();
                st05_event_task_set(0, 4);
                st05_event_task_set(1, 5);
                st05_event_task_set(2, 6);
                st05_event_task_set(3, 7);
                wp->routine_6++;
            }
            break;
        case 1:
            if (STAGE_GAME.value_1 == 2)
            {
                wp->routine_6++;
                Sce_flag_on(0x60C);
            }
            break;
        case 2:
            if (Sce_flag_test(0x60F) != 0)
            {
                Sound_call(3, 0, 0);
                st05_event_task_stop(0);
                st05_event_task_stop(1);
                st05_event_task_stop(2);
                st05_event_task_stop(3);
                st05_event_task_set(0, 8);
                Sce_flag_off(0x60F);
                stcom36_objs_end();
                stcom36_objs_open(4);
                wp->routine_6++;
                Sce_script_next();
            }
            break;
        case 3:
            if (((uint8 *)wp->tbl_A4)[1] == 9)
            {
                Sce_flag_on(0x607);
                wp->routine_6++;
            }
            break;
        case 4:
            if (Sce_flag_test(0x60F) != 0)
            {
                Sce_flag_off(0x60F);
                wp->timer_C = 0x1E;
                wp->routine_6++;
            }
            break;
        case 5:
            if (--wp->timer_C == 0)
            {
                wp->routine_6++;
                Camera_work.mode_4 = 1;
                st05_obj_end_5f2c(3);
                st05_obj_end_5f2c(4);
                st05_obj_end_5f2c(5);
                stcom36_objs_end();
                pl->fixed_428.x = 0x3F80000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0x1DA30000;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                pl->value_440 = 0;
                pl->value_442 = 0x800;
                pl->value_444 = 0;
                pl->value_448 = 0;
                st05_event_task_clear();
            }
            break;
        case 6:
            stcom36_objs_open(5);
            wp->routine_6++;
            break;
        case 7:
            MojiTaskExec2(0, 4);
            wp->flags_0 = 0;
            Player_control_on(pl);
            Sce_flag_on(9);
            break;
    }
    if (wp->routine_6 != 0 && wp->routine_6 < 5 && *(uint8 *)wp->tbl_A4 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
    if (wp->routine_6 >= 2 && wp->routine_6 < 5 && Sce_skip_check() != 0)
    {
        Sce_flag_off(0x60F);
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        wp->routine_6 = 5;
        wp->timer_C   = 1;
    }
}

void st05_event_task_8(STAGE_REC_S *rec)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (rec->step_2)
    {
        case 0:
            pl->fixed_428.x = 0x3F80000;
            pl->fixed_428.y = 0xFFFF0000;
            pl->fixed_428.z = 0x17EA0000;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->value_442 = 0x800;
            pl->value_448 = 1;
            rec->timer_8  = 0xA0;
            rec->step_2++;
            break;
        case 1:
            if (--rec->timer_8 == 0)
            {
                rec->timer_8 = 0xA0;
                rec->step_2++;
            }
            break;
        case 2:
            if (--rec->timer_8 != 0x7C)
            {
                Pl_pos_set(pl, 0x200, 0, 0);
                break;
            }
            rec->step_2++;
            pl->value_448 = 0x30;
            // fall through
        case 3:
            if (--rec->timer_8 != 0x64)
            {
                break;
            }
            rec->step_2++;
            pl->value_448 = 0xC;
            // fall through
        case 4:
            if (--rec->timer_8 == 0x1E)
            {
                rec->step_2++;
                pl->value_448 = 0x30;
                st05_event_task_set(1, 9);
            }
            else
            {
                Pl_pos_set(pl, 0x50, 0, 0);
            }
            break;
        case 5:
            break;
    }
}

void st05_event_task_9(STAGE_REC_S *rec)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;
    STAGE_OBJ *src;

    pl = &Player_work;
    switch (rec->step_2)
    {
        case 0:
            ((STAGE_OBJ *)stcom36_E2_0000[5])->u_E.b.byte_F |= 8;
            rec->timer_8 = 0x23;
            rec->step_2++;
            break;
        case 1:
            if (--rec->timer_8 == 0)
            {
                Sce_script_next();
                st05_event_task_set(2, 0xA);
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x607) != 0)
            {
                Sce_flag_off(0x607);
                ((STAGE_OBJ *)stcom36_E2_0000[5])->u_E.b.byte_F |= 0x10;
                rec->timer_8 = 0x10;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                obj                 = (STAGE_OBJ *)stcom36_E2_0000[0];
                src                 = (STAGE_OBJ *)stcom36_E2_0000[5];
                obj->routine_2      = 1;
                obj->position       = src->position;
                obj->position_fixed = src->position_fixed;
                obj->position.y -= 0x18C;
                obj->position_fixed.v.y = obj->position.y << 16;
                obj->rotation.y         = Calc_degree2(&obj->position, &pl->position);
                rec->timer_8            = 0x10;
                rec->step_2++;
            }
            break;
        case 4:
            if (--rec->timer_8 == 0)
            {
                MojiTaskExec2(0, 0);
                rec->step_2++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                Sce_flag_on(0x608);
                rec->step_2++;
            }
            break;
        case 6:
            if (Sce_flag_test(0x607) != 0)
            {
                ((STAGE_OBJ *)stcom36_E2_0000[0])->routine_2 = 4;
                ((STAGE_OBJ *)stcom36_E2_0000[5])->u_E.b.byte_F |= 0x10;
                st05_event_task_stop(1);
            }
            break;
    }
}

void st05_event_task_10(STAGE_REC_S *rec)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;
    STAGE_OBJ *src;

    pl = &Player_work;
    switch (rec->step_2)
    {
        case 0:
            rec->timer_8 = 0xF;
            rec->step_2++;
            // fall through
        case 1:
            if (--rec->timer_8 == 0)
            {
                ((STAGE_OBJ *)stcom36_E2_0000[3])->u_E.b.byte_F |= 8;
                rec->timer_8 = 0x14;
                rec->step_2++;
            }
            break;
        case 2:
            if (--rec->timer_8 == 0)
            {
                Sce_script_next();
                st05_event_task_set(3, 0xB);
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x608) != 0)
            {
                Sce_flag_off(0x608);
                ((STAGE_OBJ *)stcom36_E2_0000[3])->u_E.b.byte_F |= 0x10;
                rec->timer_8 = 0x10;
                rec->step_2++;
            }
            break;
        case 4:
            if (--rec->timer_8 == 0)
            {
                obj                 = (STAGE_OBJ *)stcom36_E2_0000[1];
                src                 = (STAGE_OBJ *)stcom36_E2_0000[3];
                obj->routine_2      = 1;
                obj->position       = src->position;
                obj->position_fixed = src->position_fixed;
                obj->position.y -= 0x18C;
                obj->position_fixed.v.y = obj->position.y << 16;
                obj->rotation.y         = Calc_degree2(&obj->position, &pl->position);
                rec->timer_8            = 0x10;
                rec->step_2++;
            }
            break;
        case 5:
            if (--rec->timer_8 == 0)
            {
                MojiTaskExec2(0, 1);
                rec->step_2++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                Sce_flag_on(0x609);
                rec->step_2++;
            }
            break;
        case 7:
            if (Sce_flag_test(0x608) != 0)
            {
                rec->timer_8 = 0xA;
                rec->step_2++;
            }
            break;
        case 8:
            if (--rec->timer_8 == 0)
            {
                ((STAGE_OBJ *)stcom36_E2_0000[1])->routine_2 = 4;
                ((STAGE_OBJ *)stcom36_E2_0000[3])->u_E.b.byte_F |= 0x10;
                st05_event_task_stop(2);
            }
            break;
    }
}

void st05_event_task_11(STAGE_REC_S *rec)
{
    STCOM_PL_WORK *pl;
    STAGE_OBJ *obj;
    STAGE_OBJ *src;

    pl = &Player_work;
    switch (rec->step_2)
    {
        case 0:
            ((STAGE_OBJ *)stcom36_E2_0000[4])->u_E.b.byte_F |= 8;
            rec->step_2++;
            break;
        case 1:
            if (Sce_flag_test(0x609) != 0)
            {
                Sce_flag_off(0x609);
                ((STAGE_OBJ *)stcom36_E2_0000[4])->u_E.b.byte_F |= 0x10;
                rec->timer_8 = 0x10;
                rec->step_2++;
            }
            break;
        case 2:
            if (--rec->timer_8 == 0)
            {
                obj                 = (STAGE_OBJ *)stcom36_E2_0000[2];
                src                 = (STAGE_OBJ *)stcom36_E2_0000[4];
                obj->routine_2      = 1;
                obj->position       = src->position;
                obj->position_fixed = src->position_fixed;
                obj->position.y -= 0x18C;
                obj->position_fixed.v.y = obj->position.y << 16;
                obj->rotation.y         = Calc_degree2(&obj->position, &pl->position);
                rec->timer_8            = 0x10;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                MojiTaskExec2(0, 2);
                rec->step_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_script_next();
                MojiTaskExec2(0, 3);
                rec->step_2++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x607);
                Sce_flag_on(0x608);
                Sce_flag_on(0x609);
                rec->step_2++;
            }
            break;
        case 6:
            if (Sce_flag_test(0x609) != 0)
            {
                rec->timer_8 = 0xF;
                rec->step_2++;
            }
            break;
        case 7:
            if (--rec->timer_8 == 0)
            {
                ((STAGE_OBJ *)stcom36_E2_0000[2])->routine_2 = 4;
                ((STAGE_OBJ *)stcom36_E2_0000[4])->u_E.b.byte_F |= 0x10;
                st05_event_task_stop(3);
                Sce_flag_on(0x60F);
            }
            break;
    }
}

void st05_event_task_4(STAGE_REC_S *rec)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (rec->step_2)
    {
        case 0:
            rec->step_2++;
            // fall through
        case 1:
            pl->routine_0   = 3;
            pl->routine_1   = 1;
            pl->fixed_428.x = 0x16020000;
            pl->fixed_428.y = 0xFFFF0000;
            pl->fixed_428.z = 0xF9C10000;
            pl->flags_bd |= 0x10;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->value_442 = 0x800;
            pl->value_440 = 0;
            pl->value_444 = 0;
            pl->value_448 = 0x30;
            rec->step_2++;
            break;
        case 2:
            if (Sce_flag_test(0x60A) != 0)
            {
                Sce_flag_off(0x60A);
                pl->value_448 = 0xC;
                rec->timer_8  = 0xC;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                pl->value_448 = 0x30;
                MojiTaskExec2(0, 8);
                rec->step_2++;
            }
            Pl_pos_set(pl, 0x50, 0, 0);
            break;
        case 4:
            if (Moji_flag & 0x200000)
            {
                pl->value_448 = 0x32;
            }
            if (!(Moji_flag & 0x08000000) && pl->flags_A7 < 0)
            {
                Sce_script_next();
                rec->step_2++;
            }
            break;
        case 5:
            pl->fixed_428.x = 0x16020000;
            pl->fixed_428.y = 0xFFFF0000;
            pl->fixed_428.z = 0xFA610000;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->value_442 = 0x6D0;
            Sce_flag_on(0x60B);
            Sce_flag_on(0x60D);
            rec->step_2++;
            break;
        case 6:
            if (Sce_flag_test(0x60A) != 0)
            {
                Sce_flag_off(0x60A);
                MojiTaskExec2(0, 0xB);
                rec->step_2++;
            }
            break;
        case 7:
            if (Moji_flag & 0x200000)
            {
                pl->value_448 = 0x32;
            }
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x60C);
                rec->step_2++;
            }
            break;
        case 8:
            if (Sce_flag_test(0x60A) != 0)
            {
                Sce_flag_off(0x60A);
                MojiTaskExec2(0, 0xD);
                rec->step_2++;
            }
            break;
        case 9:
            if (Moji_flag & 0x200000)
            {
                pl->value_448 = 0x32;
            }
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x60B);
                rec->step_2++;
            }
            break;
        case 10:
            if (Sce_flag_test(0x60A) != 0)
            {
                Sce_flag_off(0x60A);
                MojiTaskExec2(0, 0x17);
                rec->step_2++;
            }
            break;
        case 11:
            if (Moji_flag & 0x200000)
            {
                pl->value_448 = 0x32;
            }
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x60B);
                rec->step_2++;
            }
            break;
        case 12:
            if (Sce_flag_test(0x60A) != 0)
            {
                pl->value_448 = 0xD;
                rec->timer_8  = 0xC;
                Sce_flag_off(0x60A);
                rec->step_2++;
            }
            break;
        case 13:
            if (--rec->timer_8 != 0)
            {
                pl->value_442 = (pl->value_442 - 0x30) & 0xFFF;
                break;
            }
            Sce_flag_on(0x60B);
            pl->value_448 = 1;
            rec->timer_8  = 0x6C;
            rec->step_2++;
            Sce_flag_on(0x60C);
            Sce_flag_on(0x60D);
            // fall through
        case 14:
            if (--rec->timer_8 != 0)
            {
                Pl_pos_set(pl, 0x200, 0, 0);
                break;
            }
            rec->timer_8 = 0x5A;
            rec->step_2++;
            // fall through
        case 15:
            if (--rec->timer_8 == 0)
            {
                rec->step_2++;
                break;
            }
            pl->value_442 = (pl->value_442 + 0xA) & 0xFFF;
            Pl_pos_set(pl, 0x200, 0, 0);
            break;
        case 16:
            break;
    }
}

void st05_event_task_5(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[0];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x60B) != 0)
            {
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_off(0x60B);
                MojiTaskExec2(0, 6);
                rec->step_2++;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_script_next();
                Sce_flag_on(0x60C);
                Sce_flag_on(0x60D);
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x60B) != 0)
            {
                obj->rotation.y = 0xE08;
                Sce_flag_off(0x60B);
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x60B) != 0)
            {
                obj->routine_1             = 4;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_off(0x60B);
                MojiTaskExec2(0, 0x16);
                rec->step_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60A);
                rec->step_2++;
            }
            break;
        case 5:
            if (Sce_flag_test(0x60B) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_off(0x60B);
                Sce_flag_off(0x619);
                Sce_flag_off(0x61F);
                MojiTaskExec2(0, 0x18);
                rec->step_2++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000) && Sce_flag_test(0x61F) != 0)
            {
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                MojiTaskExec2(0, 0x19);
                Sce_flag_off(0x61F);
                rec->step_2++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                Sce_flag_on(0x60A);
                Sce_flag_on(0x60C);
                rec->step_2++;
            }
            break;
        case 8:
            if (Sce_flag_test(0x60B) != 0)
            {
                obj->routine_1             = 5;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 9:
            break;
    }
}

void st05_event_task_6(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[1];
    switch (rec->step_2)
    {
        case 0:
            rec->step_2++;
            break;
        case 1:
            if (Sce_flag_test(0x60C) != 0)
            {
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_off(0x60C);
                MojiTaskExec2(0, 7);
                rec->step_2++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60B);
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x60C) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F &= ~2;
                Sce_flag_off(0x60C);
                rec->step_2++;
            }
            break;
        case 4:
            if (Sce_flag_test(0x60C) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x800;
                obj->u_E.b.byte_F |= 2;
                Sce_flag_off(0x60C);
                MojiTaskExec2(0, 0xC);
                rec->step_2++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60A);
                rec->step_2++;
            }
            break;
        case 6:
            if (Sce_flag_test(0x60C) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F |= 2;
                Sce_flag_off(0x60C);
                MojiTaskExec2(0, 0xE);
                rec->step_2++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F &= ~2;
                Sce_flag_on(0x61D);
                rec->step_2++;
            }
            break;
        case 8:
            break;
    }
}

void st05_event_task_7(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[2];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x60D) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F |= 2;
                Sce_flag_off(0x60D);
                Sce_flag_off(0x619);
                rec->step_2++;
            }
            break;
        case 1:
            MojiTaskExec2(0, 9);
            rec->step_2++;
            // fall through
        case 2:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60A);
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x60D) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x800;
                obj->u_E.b.byte_F |= 2;
                Sce_flag_off(0x60D);
                MojiTaskExec2(0, 0xA);
                rec->step_2++;
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60A);
                rec->step_2++;
            }
            break;
        case 5:
            if (Sce_flag_test(0x60D) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F &= ~2;
                Sce_flag_off(0x60C);
                rec->step_2++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000) && Sce_flag_test(0x61D) != 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                obj->u_C.timer             = 0x20;
                obj->u_E.b.byte_F |= 2;
                Sce_flag_off(0x61D);
                MojiTaskExec2(0, 0xF);
                rec->step_2++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x08000000))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                Sce_flag_on(0x60F);
            }
            break;
    }
}

void st05_event_0c_run(STAGE_ROOM_WORK *wp)
{
    STAGE_REC *rec;

    st05_event_0e_tbl[wp->routine_4](wp);
    for (rec = st05_event_task_tbl; rec < &st05_event_task_tbl[8]; rec++)
    {
        if (rec->active_0 & 1)
        {
            ((STAGE_SLOT_FUNC)rec->data_4)(rec);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

void st05_event_0e_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl) == 0)
            {
                break;
            }
            Sound_fade_start(0x10);
            Sce_script_timer_clear();
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0 = st05_event_0e_camera_0;
            wp->tbl_A4             = st05_event_0e_script_0;
            wp->routine_6++;
            Sound_work.volume_6 = 0x64;
            // fall through
        case 1:
            pl->routine_0   = 3;
            pl->routine_1   = 1;
            pl->fixed_428.x = 0x16160000;
            pl->fixed_428.y = 0xFFFF0000;
            pl->fixed_428.z = 0xFA800000;
            pl->flags_bd |= 0x10;
            Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
            pl->value_442 = 0x494;
            pl->value_440 = 0;
            pl->value_444 = 0;
            pl->value_448 = 0x30;
            stcom36_objs_open(0);
            st05_event_task_clear();
            st05_event_task_set(0, 0);
            st05_event_task_set(1, 1);
            st05_event_task_set(2, 2);
            st05_event_task_set(3, 3);
            Sce_flag_off(0x606);
            Sce_flag_off(0x607);
            Sce_flag_off(0x608);
            Sce_flag_off(0x609);
            wp->timer_C = 0x1E;
            wp->routine_6++;
            break;
        case 2:
            if (STAGE_GAME.value_1 != 2)
            {
                break;
            }
            wp->routine_6++;
            // fall through
        case 3:
            if (--wp->timer_C < 0)
            {
                wp->routine_6++;
                Sce_flag_on(0x606);
                MojiTaskExec2(0, 0xF);
            }
            break;
        case 4:
            if (!(Moji_flag & 0x08000000))
            {
                wp->timer_C = 7;
                wp->routine_6++;
                MojiTaskExec2(0, 0x10);
                Sce_flag_on(0x606);
                Sce_flag_on(0x607);
                Sce_flag_on(0x608);
                Sce_flag_on(0x609);
            }
            break;
        case 5:
            if (--wp->timer_C < 0)
            {
                wp->routine_6++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x08000000))
            {
                wp->timer_C = 0x46;
                wp->routine_6++;
                Sce_flag_on(0x607);
                Sce_flag_on(0x608);
                Sce_flag_on(0x609);
            }
            break;
        case 7:
            if (--wp->timer_C == 0)
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x11);
            }
            break;
        case 8:
            if (!(Moji_flag & 0x08000000))
            {
                wp->routine_6++;
                MojiTaskExec2(0, 0x12);
                Sce_flag_on(0x606);
                Sce_flag_on(0x60E);
            }
            break;
        case 9:
            if (!(Moji_flag & 0x08000000))
            {
                wp->timer_C = 0x88;
                wp->routine_6++;
            }
            break;
        case 10:
            if (Sound_fade_flags == 0 && --wp->timer_C < 0)
            {
                st05_event_task_stop(0);
                st05_event_task_stop(1);
                st05_event_task_stop(2);
                st05_event_task_stop(3);
                Player_control_on(pl);
                wp->flags_0        = 0;
                Camera_work.mode_4 = 1;
                stcom36_objs_end();
                stcom36_objs_open(1);
                Sce_flag_on(5);
                Sound_fade_start(0x20);
                Sound_work.volume_6 = 0x7F;
            }
            break;
    }
    if (wp->routine_6 != 0 && wp->routine_6 < 10 && *(uint8 *)wp->tbl_A4 != 0xFF)
    {
        wp->tbl_A4[1](wp);
    }
    if (wp->routine_6 >= 3 && Sce_skip_check() != 0)
    {
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        wp->routine_6 = 10;
        wp->timer_C   = 0;
        st05_event_task_clear();
    }
}

void st05_event_task_0(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[0];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x606))
            {
                Sce_flag_off(0x606);
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 4:
            break;
    }
}

void st05_event_task_1(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[1];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x607))
            {
                Sce_flag_off(0x607);
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 3:
            if (Sce_flag_test(0x61A))
            {
                st05_obj_end(1);
                st05_event_task_stop(1);
                Sce_flag_on(0x61D);
            }
            break;
    }
}

void st05_event_task_2(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[2];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x608))
            {
                Sce_flag_off(0x608);
                rec->timer_8 = 0x3C;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                rec->timer_8               = 0xF0;
                rec->step_2++;
            }
            break;
        case 4:
            if (--rec->timer_8 == 0)
            {
                obj->routine_1             = 3;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            else if (Sce_flag_test(0x60E))
            {
                rec->step_2++;
            }
            break;
        case 5:
            if (Sce_flag_test(0x61B))
            {
                obj->routine_1             = 0;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 6:
            break;
    }
}

void st05_event_task_3(STAGE_REC_S *rec)
{
    STAGE_OBJ *obj;

    obj = (STAGE_OBJ *)stcom36_E2_0000[3];
    switch (rec->step_2)
    {
        case 0:
            if (Sce_flag_test(0x609))
            {
                Sce_flag_off(0x609);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 1:
            if (Sce_flag_test(0x609))
            {
                Sce_flag_off(0x609);
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x609))
            {
                Sce_flag_off(0x609);
                rec->timer_8 = 0x1E;
                rec->step_2++;
            }
            break;
        case 3:
            if (--rec->timer_8 == 0)
            {
                obj->routine_1             = 2;
                *(uint16 *)&obj->routine_2 = 0;
                rec->step_2++;
            }
            // fall through
        case 4:
            if (Sce_flag_test(0x61C))
            {
                st05_obj_end(3);
                st05_event_task_stop(3);
                Sce_flag_on(0x61E);
            }
            break;
    }
}
