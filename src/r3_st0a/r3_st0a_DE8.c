#include "common.h"
#include "st0a.h"

void st0a_event_14_script_1_step_3(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position.x         = -0x13B8;
        child->position.z         = 0x19B8;
        child->rotation.y         = 0x500;
        child->position_fixed.v.x = child->position.x << 0x10;
        child->position_fixed.v.z = child->position.z << 0x10;
    }
}

void st0a_event_14_script_1_step_4(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position.x         = -0x1400;
        child->position.z         = 0x1A00;
        child->rotation.y         = 0x500;
        child->position_fixed.v.x = child->position.x << 0x10;
        child->position_fixed.v.z = child->position.z << 0x10;
    }
}

void st0a_event_14_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_OBJ *child;

    if (wp->frame_10 == 0)
    {
        child                     = wp->child_28;
        child->position.x         = -0x1400;
        child->position.y         = -0x2E4;
        child->position.z         = 0x1A00;
        child->rotation.y         = 0x900;
        child->position_fixed.v.x = child->position.x << 16;
        child->position_fixed.v.y = child->position.y << 16;
        child->position_fixed.v.z = child->position.z << 16;
    }
}

void st0a_script_nop_ee0(void)
{
}

void st0a_script_nop_ee8(void)
{
}

void st0a_event_14_script_1_step_8(STAGE_ROOM *wp)
{
    Pl_demo_pad[0] = 0;
    switch (wp->routine_6)
    {
        case 0:
            if (STAGE_PL.position.z < 0x1A00)
            {
                STAGE_PL.pos_438.x   = -0xD00;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.pos_438.z   = 0x1A00;
                STAGE_PL.fixed_428.x = -0xD00 << 16;
                STAGE_PL.fixed_428.y = -1 << 16;
                STAGE_PL.fixed_428.z = 0x1A00 << 16;
                STAGE_PL.value_440   = 0;
                STAGE_PL.value_442   = 0;
                STAGE_PL.value_444   = 0;
                STAGE_PL.flags_bd |= 0x10;
                wp->routine_6++;
            }
            else
            {
                Pl_demo_pad[0] = ((STAGE_PL_PAD *)&Player_work)->pad_124;
            }
            break;
        case 1:
            if ((STAGE_PL.rotation.y & 0xFFF) > 0x400)
            {
                STAGE_PL.pos_438.x   = -0xD00;
                STAGE_PL.pos_438.y   = -1;
                STAGE_PL.pos_438.z   = 0x1A00;
                STAGE_PL.fixed_428.x = -0xD00 << 16;
                STAGE_PL.fixed_428.y = -1 << 16;
                STAGE_PL.fixed_428.z = 0x1A00 << 16;
                STAGE_PL.value_440   = 0;
                STAGE_PL.value_442   = 0x400;
                STAGE_PL.value_444   = 0;
                STAGE_PL.flags_bd |= 0x10;
                wp->routine_6++;
            }
            else
            {
                Pl_demo_pad[0] = ((STAGE_PL_PAD *)&Player_work)->pad_12A;
            }
            break;
        case 2:
            STAGE_PL.routine_1++;
            wp->routine_6++;
            break;
        case 3:
            if (STAGE_PL.routine_1 == 0)
            {
                STAGE_PL.flags_bd = (STAGE_PL.flags_bd & ~0x20) | 0x40;
                wp->routine_6++;
            }
            break;
    }
    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_28);
        Close_EM_WORK(wp->child_2C);
        Close_EM_WORK(wp->child_30);
        wp->reserved09[2] = 1;
    }
    if (wp->frame_10 == 0 || wp->frame_10 == 0x32)
    {
        wp->child_24->routine_0++;
    }
}

void st0a_event_15_run(STAGE_ROOM *wp)
{
    st0a_event_15_tbl[wp->routine_4](wp);
}

void st0a_event_15_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x5E, 0x80);
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.cmd_C0  = st0a_event_15_camera_0;
            wp->tbl_A4              = st0a_event_15_script_0;
            wp->timer_C             = 0;
            Sound_work.volume_6     = 0x7F;
            st0a_event_15_gate_y    = -0x259;
            st0a_event_15_gate_step = 8;
            wp->reserved09[1]       = 0x80;
            wp->reserved09[2]       = 0;
            wp->routine_5++;
            // fall through
        case 1:
            if (Player_control_off(pl) != 0)
            {
                // statement order found by search
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_0 &= ~2;
                pl->flags_bd |= 0x10;
                pl->value_440   = 0;
                pl->pos_438.x   = -0x1280;
                pl->pos_438.y   = -1;
                pl->value_444   = 0;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->pos_438.z   = 0x1E80;
                pl->value_442   = 0x400;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->value_448   = 0x30;
                pl->fixed_428.z = pl->pos_438.z << 16;
                wp->routine_5++;
            }
            break;
        case 2:
            if (wp->reserved09[2] < 0x2D)
            {
                wp->reserved09[2]++;
            }
            else
            {
                wp->reserved09[2] = 0;
                Sce_slot_open(st0a_event_15_slots);
                Fade_start(7);
                Cd_xa_play_id(0x20000009);
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st0a_event_15_step_1(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Sce_camera_script_exec();
            if (Sce_cd_reading() != 0)
            {
                Gauge_clear();
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st0a_event_15_camera_1;
                wp->tbl_A4             = st0a_event_15_script_1;
                wp->routine_5++;
            }
            break;
        case 1:
            if (wp->routine_8 != 0xFF)
            {
                wp->tbl_A4[1](wp);
                if (Sce_skip_check() != 0 && !(wp->reserved09[1] & 0x80))
                {
                    wp->reserved09[1] |= 1;
                    wp->routine_5 = 0;
                    wp->routine_4++;
                }
            }
            else
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            Sce_camera_script_exec();
            break;
    }
    Sce_script_update();
}

void st0a_event_15_step_2(STAGE_ROOM *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x156, 0x80);
            Draw_dist_far();
            Cd_subcmd(0, 1, 0);
            if (Moji_flag & 0x8000000)
            {
                Moji_task_kill(0);
                Game_logo_kill(-1);
            }
            wp->routine_5++;
            break;
        case 1:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            if (wp->reserved09[1] & 1)
            {
                Camera_reset();
            }
            else
            {
                Camera_return_set2();
            }
            wp->routine_5++;
            break;
        case 2:
            if (Sound_fade_flags == 0)
            {
                wp->flags_0 = 0;
            }
            break;
    }
}

void st0a_event_15_script_1_step_0(STAGE_OBJ *wp)
{
    if (wp->value_10 == 0)
    {
        wp->flags_6 = 0;
    }
    if ((wp->flags_6 == 0) && (Fade_busy == 0))
    {
        wp->routine_2 &= 0x7F;
        wp->flags_6++;
    }
}

void st0a_event_15_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *tbl;
    STAGE_OBJ *child;
    sint32 y;
    sint32 low;

    if (wp->frame_10 == 0)
    {
        tbl = D_8011551C;
        Sce_slot_open(&tbl[0]);
        Sce_slot_open(&tbl[-3]);
        Sce_slot_open(&tbl[-2]);
        wp->routine_6 = 0;
    }
    switch (wp->routine_6)
    {
        case 0:
            if (wp->frame_10 == 0x14)
            {
                st0a_event_15_fade_timer = 0;
                wp->routine_6++;
            }
            break;
        case 1:
            if (st0a_event_15_fade(0) != 0)
            {
                wp->routine_6++;
            }
            break;
        case 2:
            st0a_event_15_fade(1);
            if (st0a_event_15_lift_move(0) != 0)
            {
                wp->routine_6++;
            }
            low                       = (uint16)st0a_event_15_gate_y - 0x54;
            child                     = wp->child_28;
            child->position.y         = low;
            child->position_fixed.v.y = low << 16;
            child                     = wp->child_2C;
            child->position.y         = low;
            child->position_fixed.v.y = low << 16;
            break;
        case 3:
            st0a_event_15_fade(1);
            if (wp->frame_10 == 0xB4)
            {
                wp->routine_6++;
            }
            break;
        case 4:
            st0a_event_15_fade(1);
            if (wp->frame_10 == 0x208)
            {
                wp->routine_6++;
            }
            break;
        case 5:
            st0a_event_15_fade(1);
            if (st0a_event_15_lift_move(1) != 0)
            {
                wp->routine_6++;
            }
            y                         = (uint16)st0a_event_15_gate_y;
            child                     = wp->child_24;
            child->position.y         = y;
            child->position_fixed.v.y = y << 16;
            y -= 0x34;
            child                     = wp->child_28;
            child->position.y         = y;
            child->position_fixed.v.y = y << 16;
            child                     = wp->child_2C;
            child->position.y         = y;
            child->position_fixed.v.y = y << 16;
            break;
        default:
            st0a_event_15_fade(1);
            break;
    }
    ((STAGE_OBJ50 *)wp->child_34)->pos_38.y = st0a_event_15_gate_y;
}

void st0a_event_15_script_1_step_2(STAGE_ROOM *wp)
{
    STAGE_SCRIPT_ENTRY *tbl;

    if (wp->frame_10 == 0)
    {
        Close_WORK_5A4(wp->child_24);
        Close_EM_WORK(wp->child_28);
        Close_EM_WORK(wp->child_2C);
        Close_WORK_50(wp->child_34);
        tbl = D_80115508;
        Sce_slot_open(&tbl[0]);
        Sce_slot_open(&tbl[2]);
        Sce_slot_open(&tbl[3]);
        wp->routine_6 = 0;
    }
    ((STAGE_OBJ50 *)wp->child_38)->pos_38.y -= 5;
    ((STAGE_OBJ50 *)wp->child_3C)->pos_38.y -= 5;
}

void st0a_event_15_script_1_step_3(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Close_WORK_50(wp->child_38);
        Close_WORK_50(wp->child_3C);
        wp->routine_6      = 0;
        STAGE_PL.value_448 = 0x80;
        STAGE_PL.eyes_168  = 0;
        STAGE_PL.mouth_169 = 6;
        STAGE_PL.flags_0 |= 2;
    }
    switch (wp->routine_6)
    {
        case 0:
            st0a_event_15_fade_timer = 0;
            wp->routine_6++;
            // fall through
        case 1:
            if (st0a_event_15_fade(2) != 0)
            {
                wp->routine_6++;
            }
            break;
        case 2: // retail's compare tree has a third case
            break;
    }
}

void st0a_event_15_script_1_step_4(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->routine_6      = 0;
        STAGE_PL.value_448 = 0x30;
    }
}

void st0a_event_15_script_1_step_5(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    if (wp->frame_10 == 0)
    {
        Close_EM_WORK(wp->child_30);
        wp->routine_6 = 0;
    }
    else if (wp->frame_10 == 0x1E)
    {
        MojiTaskExec2(0, 0x28);
    }
    switch (wp->routine_6)
    {
        case 0:
            if (wp->frame_10 == 0x32)
            {
                pl->value_448 = 0x81;
                pl->eyes_168  = 0;
                pl->mouth_169 = 0;
                wp->routine_6++;
            }
            break;
        case 1:
            if (pl->flags_A7 == -1)
            {
                pl->value_448 = 0;
                wp->routine_6++;
            }
            break;
    }
}

// Moves the gate: raises it (down == 0) or lowers it; returns 1 once it is fully up or down.
sint32 st0a_event_15_lift_move(sint32 down)
{
    sint32 done;

    done = 0;
    if (down == 0)
    {
        if (st0a_event_15_gate_y >= -1)
        {
            st0a_event_15_gate_step = 0;
        }
        else if (st0a_event_15_gate_y >= -0x3C)
        {
            st0a_event_15_gate_step = 2;
        }
        else if (st0a_event_15_gate_y >= -0xB4)
        {
            st0a_event_15_gate_step = 4;
        }
        else if (st0a_event_15_gate_y >= -0x168)
        {
            st0a_event_15_gate_step = 6;
        }
        if (st0a_event_15_gate_step > 0)
        {
            st0a_event_15_gate_y += st0a_event_15_gate_step;
            goto finish;
        }
        st0a_event_15_gate_y = -1;
        done                 = 1;
    }
    else
    {
        if (st0a_event_15_gate_y < -0x169)
        {
            st0a_event_15_gate_step = 6;
        }
        else if (st0a_event_15_gate_y < -0xB5)
        {
            st0a_event_15_gate_step = 6;
        }
        else if (st0a_event_15_gate_y < -0x3D)
        {
            st0a_event_15_gate_step = 4;
        }
        else if (st0a_event_15_gate_y < 0)
        {
            st0a_event_15_gate_step = 2;
        }
        if (st0a_event_15_gate_y >= -0x258)
        {
            st0a_event_15_gate_y -= st0a_event_15_gate_step;
            goto finish;
        }
        done = 1;
    }
finish:
    return done;
}

// Draws a translucent black screen; mode 0 fades it in, 2 out, 1 holds it. Returns 1 once a fade
// is done.
sint32 st0a_event_15_fade(sint32 mode)
{
    STAGE_TILE *tile;
    DR_MODE *dm;
    sint32 done;
    uint8 shade;

    tile = (STAGE_TILE *)*STAGE_PACKET_PTR;
    setlen(tile, 3);
    tile->code = 0x60;
    tile->w    = 0x140;
    tile->y0   = 0;
    tile->x0   = 0;
    tile->h    = 0xF0;
    tile->code |= 2;
    done = 0;
    switch (mode)
    {
        case 0:
            if (st0a_event_15_fade_timer < 0x19)
            {
                shade = st0a_event_15_fade_timer * 2;
            }
            else
            {
                done  = 1;
                shade = 0x32;
            }
            tile->r0 = tile->g0 = tile->b0 = shade;
            if (st0a_event_15_fade_timer < 0xFF)
            {
                st0a_event_15_fade_timer++;
            }
            break;
        case 1:
            tile->r0 = tile->g0 = tile->b0 = 0x32;
            break;
        case 2:
            if (st0a_event_15_fade_timer < 0x19)
            {
                tile->r0 = tile->g0 = tile->b0 = 0x32 - st0a_event_15_fade_timer * 2;
            }
            else
            {
                done     = 1;
                tile->r0 = tile->g0 = tile->b0 = 0;
            }
            if (st0a_event_15_fade_timer < 0xFF)
            {
                st0a_event_15_fade_timer++;
            }
            break;
    }
    dm = (DR_MODE *)++*STAGE_PACKET_PTR;
    SetDrawMode(dm, 0, 0, 0x4F, NULL);
    ++*STAGE_PACKET_PTR;
    addPrim(&Disp_env_ptr->ot_74, tile);
    addPrim(&Disp_env_ptr->ot_74, dm);
    return done;
}
