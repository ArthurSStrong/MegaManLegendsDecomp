#include "common.h"
#include "stage_common/stcom04.h"

// Shared stage code, linked into 10 stages: r3_st03, r3_st05, r3_st06, r3_st08, r3_st0a,
// r3_st0c, r3_st10, r3_st11, r3_st12 and r3_st1b. Each stage compiles this file against its own
// copy of the assembly (TARGET_ASM, set by tools/cc.sh); the names are the same in every
// stage's registry.
#define ASM_DIR TARGET_ASM "/stage_common/stcom04"

void stcom04_move(STCOM04_WORK *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    stcom04_type_tbl[wp->index_3](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0xC, 0x200, 0);
    }
}

void stcom04_work_init(STCOM04_WORK *wp)
{
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->turn_64    = 0x40;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = stcom04_box;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    wp->ctl.rot_speed.x  = 10;
    wp->velocity.x       = 0x80;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    wp->value_10         = 0;
    wp->ctl.rot_speed.y  = 0;
    wp->ctl.rot_speed.z  = 0;
    wp->air_flag_74      = 0;
    wp->ctl.value_0      = 0;
    wp->ctl.value_4      = 0;
    wp->velocity.y       = 0;
    wp->velocity.z       = 0;
    wp->ctl.value_8      = 0;
    wp->ctl.value_C      = 0x80;
    wp->routine_1        = 0;
    wp->count_C          = 0;
}

void stcom04_bird(STCOM04_WORK *wp)
{
    uint32 hit;
    STCOM_PL_WORK *pl;
    STCOM04_CTL *ctl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            stcom04_work_init(wp);
            EM_Char_Set(wp, 1, 0);
            stcom04_wings_show(wp, 0);
            stcom04_legs_show(wp, 1);
            wp->routine_0 = 1;
            break;
        case 1:
            wp->rotation.x = (wp->rotation.x + ctl->rot_speed.x) & 0xFFF;
            wp->rotation.y = (wp->rotation.y + ctl->rot_speed.y) & 0xFFF;
            wp->rotation.z = (wp->rotation.z + ctl->rot_speed.z) & 0xFFF;
            if (stcom04_pos_move(wp, &hit))
            {
                return;
            }
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (hit)
            {
                stcom04_turn_set(wp, hit);
            }
            stcom04_player_check(wp);
            EM_Char_Move(wp);
            if (wp->routine_1 == 0)
            {
                wp->routine_0 = 2;
            }
            else
            {
                wp->routine_1--;
            }
            break;
        case 2:
            if (wp->routine_1 == 10)
            {
                stcom04_turn_set(wp, 0);
                wp->routine_0 = 1;
                wp->routine_1 = rand() & 0x3F;
            }
            stcom04_player_check(wp);
            wp->routine_1++;
            break;
        case 3:
            hit = Muku(&pl->position, &wp->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + hit) & 0xFFF;
            if (stcom04_pos_move(wp, &hit))
            {
                return;
            }
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (hit)
            {
                stcom04_turn_set(wp, hit);
            }
            stcom04_player_check(wp);
            goto draw;
        case 4:
            if (wp->frame_A4 == 0 || wp->frame_A4 == 8)
            {
                Sound_call2(0x109, &wp->position);
                EM_Char_Set(wp, 4, 0);
                stcom04_wings_show(wp, 1);
                stcom04_legs_show(wp, 1);
                wp->velocity.y  = -0x100;
                wp->air_flag_74 = 1;
                wp->routine_0++;
            }
            else
            {
                EM_Char_Move(wp);
            }
            if (stcom04_pos_move(wp, &hit))
            {
                return;
            }
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (hit)
            {
                stcom04_turn_set(wp, hit);
            }
            break;
        case 5:
            if (wp->step_ctl_A7 < 0)
            {
                EM_Char_Set(wp, 3, 0);
                stcom04_wings_show(wp, 1);
                stcom04_legs_show(wp, 0);
                wp->routine_0++;
            }
            else
            {
                EM_Char_Move(wp);
            }
            if (stcom04_pos_move(wp, &hit))
            {
                return;
            }
            if (hit)
            {
                stcom04_turn_set(wp, hit);
            }
            break;
        case 6:
            wp->rotation.y = (wp->rotation.y + ctl->rot_speed.y) & 0xFFF;
            hit            = Scr_height_check(wp) - 600;
            if (hit < wp->position.y)
            {
                wp->velocity.y = -0x100;
            }
            else if (wp->position.y < hit)
            {
                wp->velocity.y = 0x40;
            }
            else
            {
                wp->velocity.y = 0;
            }
            if (stcom04_pos_move(wp, &hit))
            {
                return;
            }
            if (hit != 0 || (wp->routine_1 & 0x3F) == 0)
            {
                stcom04_turn_set(wp, hit);
            }
            stcom04_circle_turn(wp, hit);
            wp->routine_1++;
            goto draw;
        case 8:
            hit            = Muku_angle(wp->rot_goal_66, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + hit) & 0xFFF;
            if (hit == 0)
            {
                wp->routine_0 = 6;
            }
        draw:
            EM_Char_Move(wp);
            break;
    }
    ctl->value_0 = 0;
}

void stcom04_bird_talk(STCOM04_WORK *wp)
{
    STCOM_PL_WORK *pl;
    sint16 step;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            stcom04_work_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (stcom04_talk_check(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            step = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if (step == 0 && Camera_moving() == 0)
            {
                MojiTaskExec2(0, 0x2A);
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Camera_moving() == 0)
            {
                pl->flags_bd &= ~0x40;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void stcom04_turn_set(STCOM04_WORK *wp, sint32 hit)
{
    STCOM04_CTL *ctl;
    sint32 speed;

    ctl   = &wp->ctl;
    speed = (uint16)ctl->rot_speed.y;
    if (hit == 0)
    {
        speed = (((rand() * *(uint16 *)0x1F800002) & 0xF) - 8) * 4;
    }
    else
    {
        hit >>= 12;
        if (hit & 1)
        {
            speed = 0x10;
        }
        if (hit & 2)
        {
            speed = -(sint16)speed;
        }
    }
    ctl->rot_speed.x = 0;
    ctl->rot_speed.y = speed;
    ctl->rot_speed.z = 0;
}

void stcom04_player_check(STCOM04_WORK *wp)
{
    uint32 dist;

    dist = Obj_distance(&Player_work, wp);
    if (dist < 600)
    {
        if (dist < 400)
        {
            if (wp->routine_0 != 4)
            {
                wp->routine_0 = 4;
            }
        }
        else if (wp->routine_0 != 3)
        {
            wp->routine_0 = 3;
            EM_Char_Set(wp, 2, 0);
            stcom04_wings_show(wp, 0);
            stcom04_legs_show(wp, 1);
        }
    }
    else if (wp->routine_0 != 1 && wp->routine_0 != 2)
    {
        wp->routine_0 = 1;
        EM_Char_Set(wp, 1, 0);
        stcom04_wings_show(wp, 0);
        stcom04_legs_show(wp, 1);
    }
}

// Shows (on) or hides one model part: shown on the ground and at take-off, hidden in flight
// (the legs, by that use; the wings are stcom04_wings_show's two parts).
void stcom04_legs_show(STCOM04_WORK *wp, uint8 on)
{
    if (on)
    {
        wp->hide_107 = 0;
    }
    else
    {
        wp->hide_107 = -1;
    }
}

void stcom04_wings_show(STCOM04_WORK *wp, uint8 on)
{
    if (on)
    {
        wp->hide_FF  = 0;
        wp->hide_103 = 0;
    }
    else
    {
        wp->hide_FF  = -1;
        wp->hide_103 = -1;
    }
}

sint32 stcom04_talk_check(STCOM04_WORK *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (pl->target_184 == wp)
    {
        wp->turn_64 =
            STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >> 3;
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        stcom04_cam_target.x = wp->joint_180.x;
        stcom04_cam_target.y = wp->joint_180.y - 0x20;
        stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

void stcom04_circle_turn(STCOM04_WORK *wp, sint32 hit)
{
    if (hit != 0 && ++wp->count_C >= 0x3D)
    {
        wp->count_C     = 0;
        wp->rot_goal_66 = (wp->rotation.y + 2000 + (rand() & 0x3F)) & 0xFFF;
        wp->routine_0   = 8;
    }
}

uint8 stcom04_pos_move(STCOM04_WORK *wp, uint32 *hit)
{
    Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, 0);
    if (Scr_area_check(&wp->position) != 0)
    {
        Close_EM_WORK(wp);
        return 1;
    }
    *hit = Scr_collision_check(wp);
    return 0;
}

// Falls nose down (speeds up and pitches to 90 degrees). Not referenced.
void stcom04_fall(STCOM04_WORK *wp)
{
    wp->velocity.y += 4;
    wp->rotation.x += 0x20;
    if (wp->rotation.x > 0x400)
    {
        wp->rotation.x = 0x400;
    }
    EM_Char_Move2(wp);
    EM_World_Pos_Calc_YXZ(wp);
}

void stcom04_flee(STCOM04_WORK *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    stcom04_flee_tbl[wp->routine_0](wp);
}

void stcom04_flee_init(STCOM04_WORK *wp)
{
    stcom04_work_init(wp);
    EM_Char_Set(wp, 3, rand() & 3);
    stcom04_wings_show(wp, 1);
    stcom04_legs_show(wp, 0);
    wp->velocity.y  = -0x10;
    wp->air_flag_74 = 1;
    wp->position.y -= 0x50;
    wp->position_fixed.y = wp->position.y << 16;
    wp->routine_0++;
    Sound_call2(0x109, &wp->position);
}

void stcom04_flee_main(STCOM04_WORK *wp)
{
    uint32 hit;

    hit = Scr_height_check(wp) - 2000;
    if (wp->position.y < hit)
    {
        Close_EM_WORK(wp);
    }
    wp->velocity.y -= 0x10;
    if (!stcom04_pos_move(wp, &hit))
    {
        EM_Char_Move(wp);
    }
}
