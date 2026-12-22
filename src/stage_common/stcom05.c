#include "common.h"
#include "stage_common/stcom05.h"

// Shared stage code, linked into 8 stages: r3_st03, r3_st05, r3_st06, r3_st08, r3_st0c,
// r3_st12, r3_st19 and r3_st1b. Each stage compiles this file against its own copy of the
// assembly (TARGET_ASM, set by tools/cc.sh); the names are the same in every stage's registry.
#define ASM_DIR TARGET_ASM "/stage_common/stcom05"

void stcom05_move(STCOM05_WORK *wp)
{
    stcom05_type_tbl[wp->index_3](wp);
}

void stcom05_walker(STCOM05_WORK *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    stcom05_walker_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->rotation, &wp->matrix);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix, &scale);
    wp->pos_saved = wp->position;
    if (wp->flags_0 & 1)
    {
        Solid_set(wp, 1, -1, 0x1000008);
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x104, 0x200, 1);
    }
}

void stcom05_walker_init(STCOM05_WORK *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->pos_saved         = wp->position;
    wp->rotation.x        = 0;
    wp->rotation.y        = 0;
    wp->rotation.z        = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->value_64          = 0;
    wp->value_70          = 0;
    wp->value_74          = 0;
    wp->accel_4C          = 2;
    Model_work_init(wp, NULL);
    wp->ctl.index_20 = 1;
    wp->ctl.speed_1E = 0x140;
    RotMatrixYXZ(&wp->rotation, &wp->matrix);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix, &scale);
    wp->value_6E          = 0x400;
    wp->box_78            = stcom05_box2;
    wp->data_10           = stcom05_box;
    wp->routine_0         = 1;
    wp->routine_1         = 0;
    wp->color_B4          = 0x808080;
    wp->ctl.flags_22      = 0xF;
    wp->ctl.stop_sound_23 = 0;
    wp->ctl.warned_24     = 0;
    wp->ctl.hint_shown_25 = 0;
    wp->ctl.hint_no_26    = 0;
    stcom05_walker_main(wp);
}

void stcom05_walker_main(STCOM05_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM05_CTL *ctl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    if (wp->param_C != 0)
    {
        return;
    }
    stcom05_guard_check(wp);
    stcom05_route_tbl[wp->routine_1](wp);
    if (ctl->warned_24 == 0 && Player_work.life < Player_work.life_max / 2 &&
        !(Moji_flag & 0x8000000))
    {
        MojiTaskExec2(0, 0x15);
        ctl->warned_24 = 1;
    }
    if (ctl->hint_shown_25 != 0 && pl->damage_dir >= 0)
    {
        ctl->hint_shown_25 = 0;
    }
    if (pl->damage_dir < 0 && ctl->hint_shown_25 == 0 && !(Moji_flag & 0x8000000))
    {
        MojiTaskExec2(0, stcom05_hint_tbl[ctl->hint_no_26]);
        ctl->hint_shown_25 = 1;
        if (ctl->hint_no_26 != 2)
        {
            ctl->hint_no_26++;
        }
    }
    if (pl->target_184 == wp)
    {
        pl->target_184 = NULL;
        if (!(Moji_flag & 0x8000000))
        {
            pl->flags_bd |= 0x40;
            Player_control_off(pl);
            MojiTaskExec2(0, 0x13);
            wp->routine_0 = 3;
            wp->routine_1 = 0;
        }
    }
}

void stcom05_walker_erase(STCOM05_WORK *wp)
{
    Close_SHL_WORK(wp);
}

void stcom05_walker_warp(STCOM05_WORK *wp)
{
    if (Moji_flag & 0x8000000)
    {
        return;
    }
    if (wp->routine_1 == 0)
    {
        Fade_start(10);
        wp->routine_1++;
    }
    else if (wp->routine_1 == 1)
    {
        Room_entry_mode         = 1;
        Room_entry_stage        = 3;
        Room_entry_dest_x       = -0xCA0;
        Room_entry_dest_y       = -1;
        Room_entry_dest_z       = 0x600;
        Room_entry_rot          = 0xC00;
        Room_entry_fade_out     = 0xFF;
        Room_entry_room         = 1;
        Room_entry_flags        = 0;
        Room_entry_fade_in      = 2;
        Game_work.warp_stage_no = 3;
        Game_work.warp_area_no  = 1;
        wp->routine_1++;
    }
    else if (Room_entry_mode == 2 && Fade_busy == 0)
    {
        Room_entry_mode++;
        Player_control_on(&Player_work);
    }
}

void stcom05_route_start(STCOM05_WORK *wp)
{
    wp->rotation.y  = Calc_degree2(&wp->position, &stcom05_waypoint_tbl[wp->ctl.index_20]) & 0xFFF;
    wp->routine_1   = 1;
    wp->ctl.dist_14 = wp->ctl.dist_10 = Calc_distance(&stcom05_waypoint_tbl[wp->ctl.index_20 - 1],
                                                      &stcom05_waypoint_tbl[wp->ctl.index_20]);
}

void stcom05_route_walk(STCOM05_WORK *wp)
{
    sint32 diff;

    if (wp->velocity.v.x != wp->ctl.speed_1E)
    {
        wp->velocity.v.x += wp->accel_4C;
    }
    Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    stcom05_crash_check(wp);
    wp->ctl.dist_14 = wp->ctl.dist_10;
    wp->ctl.dist_10 = Calc_distance(&wp->position, &stcom05_waypoint_tbl[wp->ctl.index_20]);
    if (wp->ctl.dist_14 < wp->ctl.dist_10)
    {
        wp->ctl.index_20++;
        if (wp->ctl.index_20 == 13)
        {
            wp->routine_1 = 3;
            wp->accel_4C  = 0x200;
            Sound_call2(0x180, &wp->position);
        }
        else
        {
            wp->routine_1 = 2;
            wp->ctl.rot_goal_18 =
                Calc_degree2(&wp->position, &stcom05_waypoint_tbl[wp->ctl.index_20]) & 0xFFF;
            diff                = wp->rotation.y - wp->ctl.rot_goal_18;
            wp->ctl.rot_diff_1A = STCOM_ABS(diff) & 0xFFF;
            if (wp->ctl.rot_diff_1A >= 0x800)
            {
                wp->ctl.rot_diff_1A = 0x1000 - wp->ctl.rot_diff_1A;
            }
            wp->ctl.rot_half_1C = wp->ctl.rot_diff_1A / 2;
        }
    }
}

void stcom05_route_turn(STCOM05_WORK *wp)
{
    STCOM05_CTL *ctl;

    ctl = &wp->ctl;
    if (abs(wp->rotation.y - wp->ctl.rot_goal_18) >= 0x800)
    {
        if (wp->ctl.rot_goal_18 < wp->rotation.y)
        {
            wp->rotation.y = (wp->rotation.y + 20) & 0xFFF;
            if (abs(wp->rotation.y - wp->ctl.rot_goal_18) < 0x800 &&
                wp->rotation.y >= wp->ctl.rot_goal_18)
            {
                wp->rotation.y = wp->ctl.rot_goal_18;
                wp->routine_1  = 3;
                stcom05_route_stop(wp);
            }
        }
        else
        {
            wp->rotation.y = (wp->rotation.y - 20) & 0xFFF;
            if (abs(wp->rotation.y - wp->ctl.rot_goal_18) < 0x800 &&
                wp->rotation.y <= wp->ctl.rot_goal_18)
            {
                wp->rotation.y = wp->ctl.rot_goal_18;
                wp->routine_1  = 3;
                stcom05_route_stop(wp);
            }
        }
    }
    else if (wp->ctl.rot_goal_18 < wp->rotation.y)
    {
        wp->rotation.y = (wp->rotation.y - 20) & 0xFFF;
        if (wp->rotation.y <= wp->ctl.rot_goal_18)
        {
            wp->rotation.y = wp->ctl.rot_goal_18;
            wp->routine_1  = 3;
            stcom05_route_stop(wp);
        }
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + 20) & 0xFFF;
        if (wp->rotation.y >= wp->ctl.rot_goal_18)
        {
            wp->rotation.y = wp->ctl.rot_goal_18;
            wp->routine_1  = 3;
            stcom05_route_stop(wp);
        }
    }
    if (ctl->rot_diff_1A > ctl->rot_half_1C)
    {
        wp->velocity.v.x -= wp->accel_4C;
    }
    else
    {
        wp->velocity.v.x += wp->accel_4C;
    }
    Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    stcom05_crash_check(wp);
    ctl->rot_goal_18 = Calc_degree2(&wp->position, &stcom05_waypoint_tbl[ctl->index_20]) & 0xFFF;
}

// The scripted stops along the route: messages, waits for the guards that block the way, and the
// end of the route.
void stcom05_route_stop(STCOM05_WORK *wp)
{
    STCOM05_CTL *ctl;

    ctl = &wp->ctl;
    switch (ctl->index_20)
    {
        case 2:
            if (wp->routine_2 == 0)
            {
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                MojiTaskExec2(0, 0x17);
                wp->velocity.v.x = 0;
                wp->routine_2++;
            }
            else if (wp->routine_2 == 1)
            {
                if (ctl->flags_22 & 1)
                {
                    break;
                }
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                wp->routine_2++;
                Cd_xa_seek_id(0x140006);
            }
            else if (wp->routine_2 == 2)
            {
                MojiTaskExec2(0, 0x16);
                wp->routine_2++;
            }
            else if (wp->routine_2 == 3)
            {
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                wp->routine_1 = 0;
                Sound_call2(0x17C, &wp->position);
                wp->velocity.v.x = 0;
                stcom05_route_start(wp);
                wp->routine_2 = 0;
            }
            break;
        case 5:
            if (!(ctl->flags_22 & 2))
            {
                wp->routine_2++;
            }
            else
            {
                if (ctl->stop_sound_23 == 0)
                {
                    Sound_call2(0x17D, &wp->position);
                    ctl->stop_sound_23 = 1;
                }
                wp->velocity.v.x = 0;
            }
            if (wp->routine_2 != 0)
            {
                wp->routine_1 = 0;
                if (wp->velocity.v.x == 0)
                {
                    Sound_call2(0x17C, &wp->position);
                }
                ctl->stop_sound_23 = 0;
                stcom05_route_start(wp);
                wp->routine_2 = 0;
            }
            break;
        case 7:
            if (!(ctl->flags_22 & 4))
            {
                wp->routine_2++;
            }
            else
            {
                if (ctl->stop_sound_23 == 0)
                {
                    Sound_call2(0x17D, &wp->position);
                    ctl->stop_sound_23 = 1;
                }
                wp->velocity.v.x = 0;
            }
            if (wp->routine_2 != 0)
            {
                wp->routine_1 = 0;
                if (wp->velocity.v.x == 0)
                {
                    Sound_call2(0x17C, &wp->position);
                }
                ctl->stop_sound_23 = 0;
                stcom05_route_start(wp);
                wp->routine_2 = 0;
            }
            break;
        case 10:
            if (!(ctl->flags_22 & 8))
            {
                wp->routine_2++;
            }
            else
            {
                if (ctl->stop_sound_23 == 0)
                {
                    Sound_call2(0x17D, &wp->position);
                    ctl->stop_sound_23 = 1;
                }
                wp->velocity.v.x = 0;
            }
            if (wp->routine_2 != 0)
            {
                wp->routine_1 = 0;
                if (wp->velocity.v.x == 0)
                {
                    Sound_call2(0x17C, &wp->position);
                }
                ctl->stop_sound_23 = 0;
                stcom05_route_start(wp);
                wp->routine_2 = 0;
                Cd_xa_seek_id(0x140009);
            }
            break;
        case 12:
            if (wp->routine_2 == 0)
            {
                if (ctl->stop_sound_23 == 0)
                {
                    Sound_call2(0x17D, &wp->position);
                    ctl->stop_sound_23 = 1;
                }
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                wp->routine_2++;
                MojiTaskExec2(0, 0x18);
                ctl->dist_14 = ctl->dist_10 =
                    Calc_distance(&stcom05_waypoint_tbl[ctl->index_20 - 1],
                                  &stcom05_waypoint_tbl[ctl->index_20 + 1]);
                wp->velocity.v.x = 0;
            }
            else if (wp->routine_2 == 1)
            {
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                wp->routine_1 = 4;
                Sound_call2(0x17B, &wp->position);
                wp->routine_2++;
            }
            else if (ctl->timer_21 != 0)
            {
                ctl->timer_21--;
            }
            else
            {
                wp->routine_1 = 1;
                wp->accel_4C  = 0xF;
                Sound_call2(0x17E, &wp->position);
                wp->routine_2 = 0;
            }
            break;
        case 13:
            if (wp->velocity.v.x > 0)
            {
                Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
                wp->velocity.v.x -= wp->accel_4C;
            }
            else
            {
                wp->index_3             = 1;
                wp->velocity.v.x        = 0;
                wp->routine_0           = 0;
                wp->routine_1           = 0;
                wp->routine_2           = 0;
                Game_work.warp_stage_no = 12;
                Game_work.warp_area_no  = 0;
            }
            break;
        default:
            wp->routine_1 = 0;
            stcom05_route_start(wp);
            break;
    }
}

void stcom05_route_reverse(STCOM05_WORK *wp)
{
    STCOM05_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->velocity.v.x != 0x140)
    {
        wp->velocity.v.x += wp->accel_4C;
    }
    if (wp->rotation.y != 0x800)
    {
        wp->rotation.y -= 10;
        if (wp->rotation.y < 0x800)
        {
            wp->rotation.y = 0x800;
        }
    }
    Obj_pos_move(&wp->position, &wp->position_fixed, wp->rotation.y + 0x800, wp->velocity.v.x, 0,
                 0);
    stcom05_crash_check(wp);
    ctl->dist_10 = Calc_distance(&wp->position, &stcom05_D_0044[ctl->index_20]);
    if (ctl->dist_10 < 0x25D)
    {
        ctl->dist_14 = ctl->dist_10 =
            Calc_distance(&wp->position, &stcom05_D_0044[ctl->index_20 - 1]);
        wp->routine_1    = 3;
        ctl->timer_21    = 0x3C;
        ctl->speed_1E    = 0x400;
        wp->velocity.v.x = 0;
    }
}

// Breaks a map object in the way.
void stcom05_crash_check(STCOM05_WORK *wp)
{
    sint32 value;

    value = Scr_line_check(wp);
    if (value != 0)
    {
        Map_obj_hit_life(wp);
        Map_obj_hit_damage(value, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, &wp->position);
    }
}

// Clears the flag of each linked guard (kind 0x33) that is gone.
void stcom05_guard_check(STCOM05_WORK *wp)
{
    if (wp->ctl.link[0]->kind_2 != 0x33)
    {
        wp->ctl.flags_22 &= ~1;
    }
    if (wp->ctl.link[1]->kind_2 != 0x33)
    {
        wp->ctl.flags_22 &= ~2;
    }
    if (wp->ctl.link[2]->kind_2 != 0x33)
    {
        wp->ctl.flags_22 &= ~4;
    }
    if (wp->ctl.link[3]->kind_2 != 0x33)
    {
        wp->ctl.flags_22 &= ~8;
    }
}

// Index 1: a solid object that speaks when the player examines it.
void stcom05_talker(STCOM05_WORK *wp)
{
    STCOM_FIXED_VECTOR scale;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    stcom05_talker_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->rotation, &wp->matrix);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(&wp->matrix, &scale);
    wp->pos_saved = wp->position;
    if (wp->flags_0 & 1)
    {
        Solid_set(wp, 1, -1, 0x20000008);
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x104, 0x200, 1);
    }
}

void stcom05_talker_init(STCOM05_WORK *wp)
{
    wp->pos_saved         = wp->position;
    wp->rotation.x        = 0;
    wp->rotation.z        = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->value_64          = 0;
    wp->value_70          = 0;
    wp->value_74          = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->box_78  = stcom05_box2;
    wp->data_10 = stcom05_box;
    if (wp->param_D != 0)
    {
        wp->routine_0 = 3;
    }
    else
    {
        wp->routine_0 = 1;
    }
    wp->routine_2 = 0;
    wp->color_B4  = 0x808080;
}

void stcom05_talker_check(STCOM05_WORK *wp)
{
    if (Game_work.stage_no == 0x1B)
    {
        if (wp->routine_2 == 0)
        {
            if (STCOM_PLAYER_WORK_PTR->target_184 == wp)
            {
                STCOM_PLAYER_WORK_PTR->target_184 = NULL;
                if ((((STCOM_PLAYER_WORK_PTR->rotation.y & 0xFFF) - (wp->rotation.y & 0xFFF) +
                      0x180) &
                     0xFFF) < 0x300 &&
                    !(Moji_flag & 0x8000000))
                {
                    Message_event_set(&Player_work, 0, 0, 0xD2);
                    wp->routine_2 = 1;
                }
            }
        }
        else if (!(Moji_flag & 0x8000000))
        {
            if ((Moji_flag & 0xFF) == 0)
            {
                Game_work.mode_request = 1;
                wp->routine_2          = 0;
            }
            else if ((Moji_flag & 0xFF) == 1)
            {
                wp->routine_2 = 0;
            }
        }
    }
    else if (STCOM_PLAYER_WORK_PTR->target_184 == wp)
    {
        STCOM_PLAYER_WORK_PTR->target_184 = NULL;
        if ((((STCOM_PLAYER_WORK_PTR->rotation.y & 0xFFF) - (wp->rotation.y & 0xFFF) + 0x180) &
             0xFFF) < 0x300)
        {
            Game_work.mode_request = 1;
        }
    }
}

void stcom05_talker_talk(STCOM05_WORK *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->velocity.words[0] = 0;
            wp->velocity.words[1] = 0;
            // fall through
        case 1:
            if (pl->target_184 == wp)
            {
                Message_event_set(&wp->position, 0, 0, wp->param_C);
                wp->routine_2++;
            }
            break;
        case 2:
            if (Message_event[0] == 0)
            {
                wp->routine_2 = 1;
            }
            break;
    }
}

void stcom05_talker_erase(STCOM05_WORK *wp)
{
    Close_SHL_WORK(wp);
}
