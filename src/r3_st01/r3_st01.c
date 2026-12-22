#include "common.h"
#include "st01.h"

// Installs the stage's slot routine tables.
void st01_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st01_em_kind_tbl;
    STAGE_TABLE_5A4 = st01_w5a4_kind_tbl;
    STAGE_TABLE_10C = st01_shl_kind_tbl;
    STAGE_TABLE_48  = st01_w48_kind_tbl;
    STAGE_TABLE_24  = st01_eve_kind_tbl;
    STAGE_TABLE_50  = st01_w50_kind_tbl;
}

// Sets up the current room: models, map, spawns.
void st01_room_init(void)
{
    STAGE_MAP_WORK *mw;
    void *spawns;

    mw = STAGE_MAP_WORK_PTR;
    Map_layer_set(st01_room_layer_tbl[Game_work.area_no]);
    spawns    = st01_room_spawn_tbl[Game_work.area_no];
    mw->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    mw->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    mw->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    mw->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    mw->x1    = mw->x0 + mw->w;
    mw->z1    = mw->z0 + mw->h;
    mw->cells = STAGE_MAP_TBL[Game_work.area_no].cells;
    mw->info  = STAGE_CELL_INFO;
    mw->exits = st01_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawns, Room_entry_flags);
    Fog_room_set(st01_room_shade_tbl[st01_room_shade_idx[Game_work.area_no]],
                 st01_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(0);
}

// Runs the current room's script.
void st01_room_script(void)
{
    st01_room_script_tbl[Game_work.area_no](&Room_work);
}

// Room 0: fades and starts scene event 0x47.
void st01_room0_script(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            Fade_start(8);
            wp->routine_4++;
            // fall through
        case 1:
            if (Fade_busy == 0)
            {
                Sce_event_start(0x47);
                Disp_env_hold = 0;
                wp->routine_4++;
            }
            break;
        case 2:
            break;
    }
}

void st01_script_nop(void)
{
}

void st01_script_nop_2c4(void)
{
}

void st01_script_nop_2cc(void)
{
}

void st01_script_nop_2d4(void)
{
}

void st01_nop(void)
{
}

// The event's step routine (st01_event_step_call): at frame 0 moves two models down and starts
// the child object; from frame 0x898 counts Map_layer_0_x[0] down to -11.
void st01_event_step(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    if (wp->frame_10 == 0)
    {
        Map_layer_0_x[0] = 0x82;
        Map_layer_tbl[0].flags_0 &= 0xFD;
        STAGE_MODEL_TBL[2].spd_x_20 -= 0x38;
        STAGE_MODEL_TBL[1].spd_x_20 -= 0x10;
        child            = wp->child_24;
        child->routine_1 = 1;
        child->routine_2 = 0;
        wp->timer_C      = 3;
    }
    if (wp->frame_10 == 0x898)
    {
        Map_layer_tbl[0].flags_0 |= 2;
    }
    if (wp->routine_6 == 0 && wp->frame_10 > 0x898)
    {
        if (--wp->timer_C == 0)
        {
            wp->timer_C = 3;
            if (--Map_layer_0_x[0] == -0xB)
            {
                wp->routine_6++;
            }
        }
    }
}

// Starts the event's camera, step table and slots.
void st01_event_init(STAGE_ROOM_WORK *wp)
{
    uint8 *entry;

    Sce_camera_start(0, 0, 0);
    entry                  = st01_event_slot_tbl;
    Sce_camera_work.cmd_C0 = st01_event_camera;
    wp->script_A4          = st01_event_script;
    Sce_slot_open(entry);
}

void st01_event_step_call(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

// Takes the player's control, plays XA 0x1E and runs the event's scripts until they end or are
// skipped, then fades and goes back to Title_task.
void st01_event_run(STAGE_ROOM_WORK *wp)
{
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
            Cd_xa_play_id(0x2000001E);
            wp->routine_4++;
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                wp->timer_C = 5;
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
            st01_event_init(wp);
            wp->routine_4++;
            // fall through
        case 5:
            if (Fade_busy == 0 && (*(uint8 *)wp->script_A4 == 0xFF || Sce_skip_check() != 0))
            {
                Fade_start(10);
                wp->routine_4 = 10;
            }
            // fall through
        case 10:
            st01_event_step_call(wp);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 10 && Fade_busy == 0)
            {
                Obj_work_flag_change(0x56, 0x80);
                Cd_subcmd(0, 1, 0);
                Player_control_on(&Player_work);
                Camera_work.mode_4 = 1;
                Camera_reset();
                STAGE_GAME_FLAGS_82 &= 0x7F;
                wp->flags_0 = 0;
                Code800133D8_work[0].routine_0++;
                Code800133D8_work[0].routine_1 = 0;
                Thread_change(Title_task);
            }
            break;
    }
}

void st01_obj_nop(void)
{
}

void st01_em0a_47_pose_1(STAGE_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->timer_C = 4;
            wp->value_D = 5;
            wp->routine_2++;
            break;
        case 1:
            if (--wp->timer_C <= 0)
            {
                wp->timer_C = 4;
                wp->position.x--;
            }
            if (--wp->value_D <= 0)
            {
                wp->position.y++;
                wp->value_D = 5;
                if (wp->position.y >= 0xDC)
                {
                    wp->routine_2++;
                }
            }
            break;
        case 2:
            if (--wp->timer_C <= 0)
            {
                wp->position.x--;
                wp->timer_C = 4;
                if (wp->position.x < -0x121)
                {
                    wp->timer_C = 0x1E;
                    wp->routine_2++;
                }
            }
            break;
        case 3:
            if (--wp->timer_C <= 0)
            {
                Close_EM_WORK(wp);
            }
            break;
    }
}

void st01_em0a_47_move(STAGE_WORK *wp)
{
    if (wp->routine_0 == 0)
    {
        Model_work_init(wp, 0);
        wp->scale.words[0] = 0x200020;
        wp->scale.words[1] = 0x20;
        wp->scale.v.pad    = 0x4210;
        wp->rot_y_56       = 0x400;
        wp->box_78         = 0;
        wp->value_10       = 0;
        wp->flags_0 |= 2;
        wp->routine_0++;
    }
    st01_em0a_47_pose_tbl[wp->routine_1](wp);
    EM_Char_Set(wp, 0, 0);
}

// The scrolling picture (WORK_50 slot): runs its routine.
void st01_scroll_move(STAGE_WORK *wp)
{
    st01_scroll_tbl[wp->routine_0](wp);
}

// Routine 0: starts the picture 0xBE lines above the screen.
void st01_scroll_init(STAGE_WORK *wp)
{
    wp->routine_1    = 0;
    wp->routine_2    = 0;
    wp->routine_3    = 0;
    wp->position.pad = -0xBE;
    wp->routine_0++;
}

// Routine 1: draws 0xB0 lines of the picture, fading in and out over 16 lines at the top and
// bottom, and scrolls it a line every 3 frames; closes after 0x400 lines.
void st01_scroll_draw(STAGE_WORK *wp)
{
    sint32 i;
    sint32 y;
    sint32 c;

    y = wp->position.pad;
    for (i = 0; i < 0x10; i++)
    {
        c = i << 3;
        st01_scroll_line_draw(wp, i + 0x20, y + i, 0x2000000 | (c << 16) | (c << 8) | c);
    }
    for (i = 0; i < 0x90; i++)
    {
        st01_scroll_line_draw(wp, i + 0x30, y + 0x10 + i, 0x2808080);
    }
    for (i = 0; i < 0x10; i++)
    {
        c = (0x10 - i) << 3;
        st01_scroll_line_draw(wp, i + 0xC0, y + 0xA0 + i, 0x2000000 | (c << 16) | (c << 8) | c);
    }
    if (++wp->routine_3 >= 3)
    {
        wp->routine_3 = 0;
        wp->position.pad++;
    }
    if (wp->position.pad >= 0x400)
    {
        Close_EVE_WORK(wp);
    }
}

// Draws one textured line of the scrolling picture.
void st01_scroll_line_draw(void *wp, sint32 y, sint32 v, uint32 color)
{
    POLY_FT4 *p;

    if (v < 0)
    {
        return;
    }
    if (v >= 0x400)
    {
        return;
    }
    p                 = (*STAGE_PACKET_PTR)++;
    *(u_long *)p      = 0x09000000;
    *(u_long *)&p->r0 = color | 0x2C000000;
    p->clut           = 0x7C00;
    p->tpage          = ((v >> 8) + 0x15) | 0x20;
    p->u1 = p->u3 = 0xFF;
    p->u0 = p->u2 = 0;
    p->v0 = p->v1 = v;
    p->v2 = p->v3 = v;
    p->x0 = p->x2 = 0x20;
    p->x1 = p->x3 = 0x11F;
    p->y2 = p->y3 = y + 1;
    p->y0 = p->y1 = y;
    addPrim(&Disp_env_ptr->ot_78, p);
}
