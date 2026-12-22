#include "common.h"
#include "stage_common/stcom01.h"

// Shared stage code, linked into 18 stages: r3_st03, r3_st04, r3_st05, r3_st06, r3_st08,
// r3_st0a, r3_st0b, r3_st0c, r3_st0d, r3_st0f, r3_st10, r3_st11, r3_st12, r3_st13, r3_st19,
// r3_st1a, r3_st1b and r3_st1c. Each stage compiles this file against its own copy of the
// assembly (TARGET_ASM, set by tools/cc.sh); the names are the same in every stage's registry.
#define ASM_DIR TARGET_ASM "/stage_common/stcom01"

// A villager. Idle, it stands, paces, walks a loop or wanders (routine_1 0-3, from param_D bits
// 0-2); examined, it turns to talk (routine_1 4-8, by kind) and then goes back to what it did.
void stcom01_move(STCOM01_WORK *wp)
{
    stcom01_move00_tbl[wp->routine_0](wp);
}

void stcom01_move_init(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    wp->flags_0 |= 2;
    if (wp->variant_3 != 0)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    if (wp->kind_2 == 0x26)
    {
        wp->scale.words[0] = 0x01D701D7;
        wp->scale.words[1] = 0x1D7;
    }
    else if (wp->kind_2 == 0x24 || wp->kind_2 == 0x30 || wp->kind_2 == 0x42 || wp->kind_2 == 0x53 ||
             wp->kind_2 == 0x5C || wp->kind_2 == 0x44)
    {
        wp->scale.words[0] = 0x021A021A;
        wp->scale.words[1] = 0x21A;
    }
    else if (wp->kind_2 == 0x5E)
    {
        wp->scale.words[0] = 0x020001C0;
        wp->scale.words[1] = 0x180;
    }
    else
    {
        wp->scale.words[0] = 0x02000200;
        wp->scale.words[1] = 0x200;
    }
    wp->scale.v.pad = 0x4210;
    ctl->flags      = 2;
    ctl->timer      = 0;
    if (wp->param_D & 0x10)
    {
        ctl->range_20 = 10000;
    }
    else
    {
        ctl->range_20 = 5000;
    }
    ctl->pos_C       = wp->position;
    ctl->rot_home_A  = wp->rotation.y;
    wp->data_10      = stcom01_box;
    wp->rotation.x   = 0;
    wp->rotation.z   = 0;
    wp->velocity.x   = 0;
    wp->velocity.z   = 0;
    wp->life_6E      = 0;
    wp->life_max_B0  = 0;
    wp->life_prev_B2 = 0;
    wp->box_78       = 0;
    wp->routine_0    = 1;
    wp->routine_2    = 0;
    wp->routine_3    = 0;
    wp->routine_1    = wp->param_D & 7;
    EM_Char_Set(wp, 0, 0);
    stcom01_move_main(wp);
}

void stcom01_move_main(STCOM01_WORK *wp)
{
    STCOM01_PARAM3 *param;
    STCOM01_CTL *ctl;

    param = &stcom01_shadow_tbl[wp->kind_2];
    ctl   = &wp->ctl;
    if (stcom01_player_near(wp, 0, ctl->range_20))
    {
        wp->anim_prev_AD        = wp->anim_AC;
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed;
        wp->rotation_prev       = wp->rotation;
        wp->scale.v.pad         = 0x4210;
        if (ctl->flags & 2)
        {
            stcom01_talk_check(wp);
        }
        stcom01_move01_tbl[wp->routine_1](wp);
        if (!(wp->param_D & 0x20))
        {
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
        }
        if (wp->anim_prev_AD != wp->anim_AC)
        {
            EM_Char_Set(wp, wp->anim_AC, 0);
        }
        else
        {
            EM_Char_Move(wp);
        }
        if (wp->flags_0 & 2)
        {
            Model_Shadow_Trans(wp, param->a, param->b, param->c);
        }
        if (ctl->flags & 2)
        {
            Solid_set(wp, 1, -1, 0);
        }
        else
        {
            Solid_set(wp, 3, -1, 0);
        }
    }
}

void stcom01_move_erase(STCOM01_WORK *wp)
{
    Close_EM_WORK(wp);
}

void stcom01_move_stand(STCOM01_WORK *wp)
{
    stcom01_stand_tbl[wp->routine_2](wp);
}

void stcom01_stand_init(STCOM01_WORK *wp)
{
    uint8 *tbl;

    tbl           = stcom01_stand_wait_tbl[wp->param_E & 3];
    wp->anim_AC   = stcom01_stand_anim(wp->kind_2);
    wp->ctl.timer = tbl[rand() & 0xF];
    wp->routine_2++;
}

void stcom01_stand_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        if (wp->kind_2 == 0x49)
        {
            wp->ctl.timer = 0x78;
        }
        else
        {
            wp->ctl.timer = 1;
        }
        wp->anim_AC = stcom01_act_anim(wp->kind_2);
        wp->routine_2++;
    }
}

void stcom01_stand_act(STCOM01_WORK *wp)
{
    sint32 unused[1]; // never used; retail reserves its 8-byte frame

    if (wp->ctl.timer == 0 || --wp->ctl.timer == 0)
    {
        if (wp->step_ctl_A7 < 0)
        {
            if (wp->kind_2 == 0x49)
            {
                wp->anim_AC = 9;
                wp->routine_2++;
            }
            else
            {
                wp->routine_2 = 0;
            }
        }
    }
}

void stcom01_stand_act_end(STCOM01_WORK *wp)
{
    if (wp->step_ctl_A7 < 0)
    {
        wp->routine_2 = 0;
    }
}

void stcom01_move_pace(STCOM01_WORK *wp)
{
    stcom01_pace_tbl[wp->routine_2](wp);
}

void stcom01_pace_init(STCOM01_WORK *wp)
{
    wp->ctl.back_14  = 0;
    wp->ctl.value_16 = wp->ctl.walk_len_1E = wp->param_E * 8;
    wp->velocity.x                      = stcom01_speed(wp, 1);
    wp->velocity.y                      = 0;
    wp->velocity.z                      = 0;
    wp->routine_2++;
}

void stcom01_pace_choose(STCOM01_WORK *wp)
{
    uint8 *tbl;
    uint8 *row;
    STCOM01_CTL *ctl;
    uint8 step;

    tbl  = stcom01_pace_wait_tbl[0];
    row  = &stcom01_pace_step_tbl[wp->param_D & 0x30];
    step = row[rand() & 0xF];
    ctl  = &wp->ctl;
    switch (step)
    {
        case 0:
            wp->anim_AC    = stcom01_walk_anim(wp->kind_2);
            wp->velocity.x = stcom01_speed(wp, 1);
            break;
        case 1:
            tbl += 16;
            wp->anim_AC = stcom01_stand_anim(wp->kind_2);
            break;
        default:
            if (ctl->value_16 == ctl->walk_len_1E)
            {
                step = 0xFF;
                break;
            }
            wp->anim_AC = stcom01_walk_anim(wp->kind_2);
            if (ctl->back_14 != 0)
            {
                wp->rot_goal_64 = ctl->rot_home_A;
            }
            else
            {
                wp->rot_goal_64 = (ctl->rot_home_A + 0x800) & 0xFFF;
            }
            tbl = stcom01_D_0668;
            break;
    }
    ctl->timer = tbl[rand() & 0xF];
    if (step != 0xFF)
    {
        wp->routine_2 += step + 1;
    }
}

void stcom01_pace_walk(STCOM01_WORK *wp)
{
    Obj_pos_set(wp, wp->velocity.x, 0, 0);
    if (--wp->ctl.value_16 == 0)
    {
        if (wp->ctl.back_14 != 0)
        {
            wp->rot_goal_64 = (wp->param_F & 0xF) << 8;
        }
        else
        {
            wp->rot_goal_64 = (wp->param_F >> 4) << 8;
        }
        wp->routine_2 = 5;
    }
    else if (--wp->ctl.timer == 0)
    {
        wp->routine_2 = 1;
    }
    else if (stcom01_player_near(wp, 0x40, 0x64))
    {
        wp->anim_AC   = stcom01_stand_anim(wp->kind_2);
        wp->ctl.timer = 0x3C;
        wp->routine_2 = 9;
    }
}

void stcom01_pace_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        wp->routine_2 = 1;
    }
}

void stcom01_pace_turn(STCOM01_WORK *wp)
{
    sint16 step;

    step = Muku_angle(wp->rot_goal_64, wp->rotation.y, 0x40);
    if (step == 0)
    {
        wp->routine_2    = 1;
        wp->ctl.back_14  = 1 - wp->ctl.back_14;
        wp->ctl.value_16 = wp->ctl.walk_len_1E - wp->ctl.value_16;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

void stcom01_pace_end_turn(STCOM01_WORK *wp)
{
    sint16 step;

    step = Muku_angle(wp->rot_goal_64, wp->rotation.y, 0x40);
    if (step == 0)
    {
        wp->ctl.timer = 0x14;
        wp->anim_AC   = stcom01_stand_anim(wp->kind_2);
        wp->routine_2++;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

void stcom01_pace_end_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        wp->anim_AC   = stcom01_act_anim(wp->kind_2);
        wp->ctl.timer = 0x46;
        wp->routine_2++;
    }
}

void stcom01_pace_end_act(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    if (wp->step_ctl_A7 < 0 && wp->kind_2 != 0x49)
    {
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
    }
    if (--ctl->timer == 0)
    {
        if (wp->kind_2 == 0x49)
        {
            wp->anim_AC   = 9;
            wp->routine_2 = 10;
        }
        else
        {
            wp->anim_AC = stcom01_walk_anim(wp->kind_2);
            wp->routine_2++;
        }
        if (ctl->back_14 != 0)
        {
            wp->rot_goal_64 = ctl->rot_home_A;
        }
        else
        {
            wp->rot_goal_64 = (ctl->rot_home_A + 0x800) & 0xFFF;
        }
        ctl->value_16 = ctl->walk_len_1E;
    }
}

void stcom01_pace_end_return(STCOM01_WORK *wp)
{
    sint16 step;

    step           = Muku_angle(wp->rot_goal_64, wp->rotation.y, 0x40);
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
    if (step == 0)
    {
        wp->routine_2 = 1;
        if (wp->ctl.back_14 != 0)
        {
            wp->position         = wp->ctl.pos_C;
            wp->position_fixed.x = wp->position.x << 16;
            wp->position_fixed.y = wp->position.y << 16;
            wp->position_fixed.z = wp->position.z << 16;
            wp->rotation.y       = wp->ctl.rot_home_A;
        }
        wp->ctl.back_14 = 1 - wp->ctl.back_14;
    }
}

void stcom01_pace_player_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        if (stcom01_player_near(wp, 0x40, 0x64))
        {
            if (wp->ctl.value_16 >= wp->ctl.walk_len_1E - 5)
            {
                wp->ctl.timer = 0x3C;
            }
            else
            {
                wp->anim_AC     = stcom01_walk_anim(wp->kind_2);
                wp->routine_2   = 4;
                wp->rot_goal_64 = (wp->rotation.y + 0x800) & 0xFFF;
            }
        }
        else
        {
            wp->routine_2 = 1;
        }
    }
}

void stcom01_pace_end_anim(STCOM01_WORK *wp)
{
    if (wp->step_ctl_A7 < 0)
    {
        wp->routine_2 = 8;
        wp->anim_AC   = stcom01_walk_anim(wp->kind_2);
    }
}

// Walks a loop: a straight stretch, then an arc back (turn speed param_F).
void stcom01_move_lap(STCOM01_WORK *wp)
{
    stcom01_lap_tbl[wp->routine_2](wp);
}

void stcom01_lap_init(STCOM01_WORK *wp)
{
    wp->ctl.back_14     = 0;
    wp->ctl.value_16    = 0;
    wp->ctl.value_1A    = 0;
    wp->velocity.y      = 0;
    wp->velocity.z      = 0;
    wp->ctl.walk_len_1E = wp->param_E * 8;
    wp->ctl.value_18    = wp->ctl.walk_len_1E;
    wp->routine_2++;
}

void stcom01_lap_choose(STCOM01_WORK *wp)
{
    uint8 *tbl;
    STCOM01_CTL *ctl;

    tbl = stcom01_lap_wait_tbl[0];
    ctl = &wp->ctl;
    switch (stcom01_lap_step_tbl[rand() & 0xF])
    {
        case 0:
            if (ctl->value_16 == 0)
            {
                wp->routine_2 += 1;
            }
            else
            {
                wp->routine_2 += 2;
            }
            if (wp->param_D & 8)
            {
                wp->velocity.x = stcom01_speed(wp, 2);
                wp->anim_AC    = 2;
            }
            else
            {
                wp->velocity.x = stcom01_speed(wp, 1);
                wp->anim_AC    = stcom01_walk_anim(wp->kind_2);
            }
            tbl = stcom01_lap_wait_tbl[0];
            break;
        case 1:
            tbl += 16;
            wp->anim_AC = stcom01_stand_anim(wp->kind_2);
            wp->routine_2 += 3;
            break;
        case 2:
            tbl += 32;
            wp->anim_AC      = stcom01_walk_anim(wp->kind_2);
            ctl->rot_goal_1C = (wp->rotation.y + 0x800) & 0xFFF;
            wp->routine_2 += 4;
            break;
    }
    ctl->timer = tbl[rand() & 0xF];
}

void stcom01_lap_walk(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    if (ctl->value_1A == 0 && ctl->back_14 == 0 && ctl->value_18 == ctl->walk_len_1E)
    {
        wp->rotation.y       = ctl->rot_home_A;
        wp->position         = ctl->pos_C;
        wp->position_fixed.x = wp->position.x << 16;
        wp->position_fixed.y = wp->position.y << 16;
        wp->position_fixed.z = wp->position.z << 16;
    }
    else if (ctl->value_1A != 0 && ctl->back_14 == 0 && ctl->value_18 == 1)
    {
        wp->rotation.y       = (ctl->rot_home_A + 0x800) & 0xFFF;
        wp->position         = ctl->pos_C;
        wp->position_fixed.x = wp->position.x << 16;
        wp->position_fixed.y = wp->position.y << 16;
        wp->position_fixed.z = wp->position.z << 16;
    }
    Obj_pos_set(wp, wp->velocity.x, 0, 0);
    if (--ctl->value_18 == 0)
    {
        wp->rot_goal_64 = (wp->rotation.y + 0x800) & 0xFFF;
        ctl->value_16   = 1 - ctl->value_16;
        wp->routine_2   = 1;
    }
    else if (--ctl->timer == 0)
    {
        wp->routine_2 = 1;
    }
    else if (stcom01_player_near(wp, 0x40, 0x64))
    {
        wp->anim_AC   = stcom01_stand_anim(wp->kind_2);
        ctl->timer    = 0x3C;
        wp->routine_2 = 6;
    }
}

void stcom01_lap_arc(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;
    sint16 step;

    ctl  = &wp->ctl;
    step = Muku_angle(wp->rot_goal_64, wp->rotation.y, (sint8)wp->param_F);
    if ((ctl->value_1A == 0 && step < 0) || (ctl->value_1A != 0 && step > 0))
    {
        step = -step;
    }
    if (step == 0)
    {
        ctl->back_14  = 1 - ctl->back_14;
        ctl->value_18 = ctl->walk_len_1E;
        ctl->value_16 = 1 - ctl->value_16;
        wp->routine_2 = 1;
    }
    else if (--ctl->timer == 0)
    {
        wp->routine_2 = 1;
    }
    else if (stcom01_player_near(wp, 0x40, 0x64))
    {
        wp->anim_AC   = stcom01_stand_anim(wp->kind_2);
        ctl->timer    = 0x3C;
        wp->routine_2 = 6;
        return;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
    Obj_pos_set(wp, wp->velocity.x, 0, 0);
}

void stcom01_lap_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        wp->routine_2 = 1;
    }
}

void stcom01_lap_turn(STCOM01_WORK *wp)
{
    sint16 step;

    step = Muku_angle(wp->ctl.rot_goal_1C, wp->rotation.y, wp->ctl.timer);
    if (step == 0)
    {
        if (wp->ctl.value_16 != 0)
        {
            wp->ctl.back_14 = 1 - wp->ctl.back_14;
        }
        wp->routine_2    = 1;
        wp->ctl.value_1A = 1 - wp->ctl.value_1A;
        wp->ctl.value_18 = wp->ctl.walk_len_1E - wp->ctl.value_18 + 1;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

void stcom01_lap_player_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        if (stcom01_player_near(wp, 0x40, 0x64))
        {
            wp->anim_AC         = stcom01_walk_anim(wp->kind_2);
            wp->ctl.timer       = 0x64;
            wp->routine_2       = 5;
            wp->ctl.rot_goal_1C = (wp->rotation.y + 0x800) & 0xFFF;
        }
        else
        {
            wp->routine_2 = 1;
        }
    }
}

// Wanders at random inside a box around ctl.pos_C (param_E and param_F give its half sizes).
void stcom01_move_wander(STCOM01_WORK *wp)
{
    stcom01_wander_tbl[wp->routine_2](wp);
}

void stcom01_wander_init(STCOM01_WORK *wp)
{
    wp->velocity.x   = stcom01_speed(wp, 1);
    wp->velocity.y   = 0;
    wp->velocity.z   = 0;
    wp->ctl.back_14  = wp->param_E * 16;
    wp->ctl.value_16 = wp->param_F * 16;
    wp->routine_2++;
}

void stcom01_wander_choose(STCOM01_WORK *wp)
{
    uint8 *choice_tbl;
    STCOM01_CTL *ctl;
    uint8 *flag_tbl;
    uint8 *wait_tbl;
    uint8 step;
    uint16 dx;
    uint16 dz;

    ctl = &wp->ctl;
    if (wp->kind_2 == 0x2A)
    {
        choice_tbl = stcom01_D_0700;
        flag_tbl   = stcom01_D_0720;
        wait_tbl   = stcom01_wander_wait_tbl;
    }
    else
    {
        choice_tbl = stcom01_wander_step_tbl;
        flag_tbl   = stcom01_D_0710;
        wait_tbl   = stcom01_wander_wait_tbl;
    }
    step = choice_tbl[rand() & 0xF];
    switch (step)
    {
        case 0:
            if ((wp->param_D & 8) || flag_tbl[rand() & 0xF])
            {
                wp->anim_AC    = 2;
                wp->velocity.x = stcom01_speed(wp, 2);
            }
            else
            {
                wp->anim_AC    = stcom01_walk_anim(wp->kind_2);
                wp->velocity.x = stcom01_speed(wp, 1);
            }
            break;
        case 1:
            wp->anim_AC = stcom01_stand_anim(wp->kind_2);
            break;
        case 2:
            dx = wp->position.x - ctl->pos_C.x + (ctl->back_14 >> 1);
            dz = wp->position.z - ctl->pos_C.z + (ctl->value_16 >> 1);
            if (dx < ctl->back_14 && dz < ctl->value_16)
            {
                wp->velocity.x = stcom01_speed(wp, 1);
                wp->anim_AC    = 2;
            }
            else
            {
                step = 0xFF;
            }
            break;
        default:
            wp->rot_goal_64  = rand() & 0xFFF;
            wp->anim_AC      = stcom01_walk_anim(wp->kind_2);
            ctl->walk_len_1E = 1;
            break;
    }
    ctl->timer = wait_tbl[rand() & 0xF];
    if (step != 0xFF)
    {
        wp->routine_2 += step + 1;
    }
}

void stcom01_wander_walk(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    if (stcom01_player_near(wp, 0x40, 0x64))
    {
        if (wp->kind_2 == 0x2A)
        {
            ctl->value_18 = wp->routine_2;
            ctl->value_1A = wp->anim_AC;
            wp->routine_2 = 6;
            return;
        }
        wp->routine_2 = 1;
        return;
    }
    Obj_pos_set(wp, wp->velocity.x, 0, 0);
    if (ctl->pos_C.x + ctl->back_14 < wp->position.x)
    {
        wp->position.x   = ctl->pos_C.x + ctl->back_14;
        wp->routine_2    = 5;
        ctl->walk_len_1E = 2;
        wp->rot_goal_64  = 0x1000 - wp->rotation.y;
        ctl->timer += 10;
    }
    else if (wp->position.x < ctl->pos_C.x - ctl->back_14)
    {
        wp->position.x   = ctl->pos_C.x - ctl->back_14;
        wp->routine_2    = 5;
        ctl->walk_len_1E = 2;
        wp->rot_goal_64  = 0x1000 - wp->rotation.y;
        ctl->timer += 10;
    }
    if (ctl->pos_C.z + ctl->value_16 < wp->position.z)
    {
        wp->position.z   = ctl->pos_C.z + ctl->value_16;
        wp->routine_2    = 5;
        wp->rot_goal_64  = (0x800 - wp->rotation.y) & 0xFFF;
        ctl->walk_len_1E = 2;
        ctl->timer += 10;
    }
    else if (wp->position.z < ctl->pos_C.z - ctl->value_16)
    {
        wp->position.z   = ctl->pos_C.z - ctl->value_16;
        wp->routine_2    = 5;
        wp->rot_goal_64  = (0x800 - wp->rotation.y) & 0xFFF;
        ctl->walk_len_1E = 2;
        ctl->timer += 10;
    }
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    if (--ctl->timer == 0)
    {
        wp->routine_2 = 1;
    }
}

void stcom01_wander_wait(STCOM01_WORK *wp)
{
    if (--wp->ctl.timer == 0)
    {
        wp->routine_2 = 1;
    }
}

void stcom01_wander_spin(STCOM01_WORK *wp)
{
    if (stcom01_player_near(wp, 0x40, 0x64))
    {
        wp->ctl.value_18 = wp->routine_2;
        wp->ctl.value_1A = wp->anim_AC;
        wp->routine_2    = 6;
        wp->anim_AC      = stcom01_stand_anim(wp->kind_2);
    }
    else
    {
        if (--wp->ctl.timer == 0)
        {
            wp->routine_2 = 1;
        }
        Obj_pos_set(wp, wp->velocity.x, 0, 0);
        wp->rotation.y = (wp->rotation.y + 0x80) & 0xFFF;
    }
}

void stcom01_wander_turn(STCOM01_WORK *wp)
{
    sint16 step;

    step = Muku_angle(wp->rot_goal_64, wp->rotation.y, 0x40);
    if (step == 0)
    {
        wp->routine_2 = wp->ctl.walk_len_1E;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

void stcom01_wander_avoid(STCOM01_WORK *wp)
{
    wp->rot_goal_64     = (wp->rotation.y + 0x800) & 0xFFF;
    wp->anim_AC         = stcom01_walk_anim(wp->kind_2);
    wp->ctl.walk_len_1E = 1;
    wp->routine_2       = 5;
}

void stcom01_move_talk(STCOM01_WORK *wp)
{
    stcom01_talk_tbl[wp->ctl.routine](wp);
}

void stcom01_talk_start(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    ctl->routine++;
    ctl->rot_goal_4 = wp->rotation.y;
    ctl->anim_old_2 = wp->anim_AC;
    wp->anim_AC     = stcom01_stand_anim(wp->kind_2);
    ctl->turn = STCOM_ABS(Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800)) >> 3;
    Message_event_set(&wp->position, 0, 0, wp->param_C);
}

void stcom01_talk_wait(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    if (!(wp->param_D & 0x40))
    {
        wp->rotation.y =
            (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, ctl->turn)) &
            0xFFF;
        if (Moji_flag & 0x200000)
        {
            wp->anim_AC = stcom01_act_anim(wp->kind_2);
            ctl->routine++;
        }
    }
    if (Message_event[0] == 0)
    {
        ctl->routine = 3;
        ctl->flags &= ~4;
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
    }
}

void stcom01_talk_act(STCOM01_WORK *wp)
{
    wp->rotation.y = (wp->rotation.y +
                      Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn)) &
                     0xFFF;
    if (wp->step_ctl_A7 < 0)
    {
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
        wp->ctl.routine--;
    }
    if (Message_event[0] == 0)
    {
        wp->ctl.routine = 3;
        wp->ctl.flags &= ~4;
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
    }
}

// Whether the talk cut into a walking step (it then skips turning back).
uint8 stcom01_was_walking(STCOM01_WORK *wp)
{
    switch (wp->ctl.anim_old_2)
    {
        case 1:
            switch (wp->routine_2)
            {
                case 4:
                case 5:
                case 8:
                    return 1;
            }
            break;
        case 3:
            switch (wp->routine_2)
            {
                case 4:
                case 5:
                    return 1;
            }
            break;
    }
    return 0;
}

void stcom01_talk_end(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;
    sint16 step;

    ctl  = &wp->ctl;
    step = Muku_angle(ctl->rot_goal_4, wp->rotation.y, ctl->turn);
    if (step == 0 || (wp->param_D & 0x80) || stcom01_was_walking(wp))
    {
        wp->anim_AC = ctl->anim_old_2;
        ctl->flags |= 2;
        wp->routine_1 = wp->param_D & 7;
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
    }
}

void stcom01_move_talk2(STCOM01_WORK *wp)
{
    stcom01_talk2_tbl[wp->ctl.routine](wp);
}

// Same code as stcom01_talk_start.
void stcom01_talk2_start(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    ctl->routine++;
    ctl->rot_goal_4 = wp->rotation.y;
    ctl->anim_old_2 = wp->anim_AC;
    wp->anim_AC     = stcom01_stand_anim(wp->kind_2);
    ctl->turn = STCOM_ABS(Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800)) >> 3;
    Message_event_set(&wp->position, 0, 0, wp->param_C);
}

// Same code as stcom01_talk_wait.
void stcom01_talk2_wait(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    pl  = &Player_work;
    if (!(wp->param_D & 0x40))
    {
        wp->rotation.y =
            (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, ctl->turn)) &
            0xFFF;
        if (Moji_flag & 0x200000)
        {
            wp->anim_AC = stcom01_act_anim(wp->kind_2);
            ctl->routine++;
        }
    }
    if (Message_event[0] == 0)
    {
        ctl->routine = 3;
        ctl->flags &= ~4;
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
    }
}

// Same code as stcom01_talk_end.
void stcom01_talk2_end(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;
    sint16 step;

    ctl  = &wp->ctl;
    step = Muku_angle(ctl->rot_goal_4, wp->rotation.y, ctl->turn);
    if (step == 0 || (wp->param_D & 0x80) || stcom01_was_walking(wp))
    {
        wp->anim_AC = ctl->anim_old_2;
        ctl->flags |= 2;
        wp->routine_1 = wp->param_D & 7;
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
    }
}

// Kind 0x34's talk: from behind or far off it only turns its head (and says param_C + 1).
void stcom01_move_talk_look(STCOM01_WORK *wp)
{
    stcom01_talk_look_tbl[wp->ctl.routine](wp);
}

void stcom01_talk_look_start(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM01_CTL *ctl;
    uint8 param;

    ctl             = &wp->ctl;
    ctl->rot_goal_4 = wp->rotation.y;
    ctl->anim_old_2 = wp->anim_AC;
    pl              = &Player_work;
    if (stcom01_player_near(wp, 0xFA, 0xC8))
    {
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
        ctl->turn   = STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >> 3;
        ctl->routine++;
        param = wp->param_C;
    }
    else
    {
        ctl->turn = Muku(&wp->position, &pl->position, wp->rotation.y, 0x20) > 0;
        if (ctl->turn)
        {
            wp->anim_AC = 3;
        }
        else
        {
            wp->anim_AC = 4;
        }
        ctl->routine = 4;
        param        = wp->param_C + 1;
    }
    Message_event_set(&wp->position, 0, 0, param);
}

void stcom01_talk_look_wait(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    if (Message_event[0] == 0)
    {
        ctl->flags &= ~4;
        if (wp->ctl.turn != 0)
        {
            wp->anim_AC = 5;
        }
        else
        {
            wp->anim_AC = 6;
        }
        ctl->routine++;
    }
}

void stcom01_talk_look_end(STCOM01_WORK *wp)
{
    if (wp->step_ctl_A7 < 0)
    {
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
        wp->anim_AC = wp->ctl.anim_old_2;
        wp->ctl.flags |= 2;
        wp->routine_1 = wp->param_D & 7;
    }
}

// Kind 0x11's talk: the player stops and the camera moves to it first.
void stcom01_move_talk_cam(STCOM01_WORK *wp)
{
    stcom01_talk_cam_tbl[wp->ctl.routine](wp);
}

void stcom01_talk_cam_start(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM01_CTL *ctl;
    STCOM_FIXED_VECTOR v;
    STCOM_SVECTOR pos;

    ctl             = &wp->ctl;
    ctl->rot_goal_4 = wp->rotation.y;
    ctl->anim_old_2 = wp->anim_AC;
    pl              = &Player_work;
    pl->routine_1   = 0x10;
    pl->routine_2   = 0;
    pl->flags_0 &= ~2;
    pos = wp->position;
    v.x = wp->position.x;
    v.y = wp->position.y - 0x30;
    v.z = wp->position.z;
    Camera_move_set_pause(&v, 0x100, Calc_degree2(&pos, &pl->position),
                          Camera_work.height_14 + 0x6C);
    wp->anim_AC = stcom01_stand_anim(wp->kind_2);
    ctl->turn   = STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >> 3;
    ctl->routine++;
}

void stcom01_talk_cam_message(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (Camera_moving() == 0)
    {
        Message_event_set(&wp->position, 0xD, 0, wp->param_C);
        wp->ctl.routine++;
    }
    wp->rotation.y =
        (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, wp->ctl.turn)) & 0xFFF;
}

void stcom01_talk_cam_wait(STCOM01_WORK *wp)
{
    wp->rotation.y = (wp->rotation.y +
                      Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn)) &
                     0xFFF;
    if (Message_event[0] == 0)
    {
        wp->ctl.flags &= ~4;
        wp->ctl.routine += 2;
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
        Camera_return_resume();
    }
    else if (Game_work.mode_0 == 6)
    {
        wp->ctl.routine++;
    }
}

// Entered from stcom01_talk_cam_wait when the game leaves the message (Game_work.mode_0 6):
// back in mode 3, reopens the message window and returns to the wait.
void stcom01_talk_cam_resume(STCOM01_WORK *wp)
{
    if (Game_work.mode_0 == 3)
    {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        wp->ctl.routine--;
    }
}

void stcom01_talk_cam_end(STCOM01_WORK *wp)
{
    STCOM_PL_WORK *pl;
    sint16 step;

    pl   = &Player_work;
    step = Muku_angle(wp->ctl.rot_goal_4, wp->rotation.y, wp->ctl.turn);
    if (step == 0 || (wp->param_D & 0x80))
    {
        if (Camera_moving() == 0)
        {
            pl->routine_1 = 0;
            pl->routine_2 = 0;
            pl->flags_0 |= 2;
            wp->anim_AC = wp->ctl.anim_old_2;
            wp->ctl.flags |= 2;
            wp->routine_1 = wp->param_D & 7;
        }
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

// Kind 0x49's talk (routine_1 8, stcom01_talk_check): animation 8 while the message runs, 9
// after it, then turns back once that animation ends.
void stcom01_move_talk_pose(STCOM01_WORK *wp)
{
    stcom01_talk_pose_tbl[wp->ctl.routine](wp);
}

void stcom01_talk_pose_start(STCOM01_WORK *wp)
{
    STCOM01_CTL *ctl;

    ctl = &wp->ctl;
    ctl->routine++;
    ctl->rot_goal_4 = wp->rotation.y;
    ctl->anim_old_2 = wp->anim_AC;
    wp->anim_AC     = 8;
    ctl->turn = STCOM_ABS(Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x800)) >> 3;
    Message_event_set(&wp->position, 0, 0, wp->param_C);
}

void stcom01_talk_pose_wait(STCOM01_WORK *wp)
{
    wp->rotation.y = (wp->rotation.y +
                      Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->ctl.turn)) &
                     0xFFF;
    if (Message_event[0] == 0)
    {
        wp->anim_AC = 9;
        wp->ctl.flags &= ~4;
        wp->ctl.routine++;
    }
}

void stcom01_talk_pose_end(STCOM01_WORK *wp)
{
    sint16 step;

    step = Muku_angle(wp->ctl.rot_goal_4, wp->rotation.y, wp->ctl.turn);
    if (wp->step_ctl_A7 < 0 && step == 0)
    {
        wp->anim_AC = stcom01_stand_anim(wp->kind_2);
        wp->anim_AC = wp->ctl.anim_old_2;
        wp->ctl.flags |= 2;
        wp->routine_1 = wp->param_D & 7;
    }
    wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
}

// Starts the kind's talk routine when the player examines it.
void stcom01_talk_check(STCOM01_WORK *wp)
{
    STCOM01_WORK *p;
    STCOM01_CTL *ctl;

    p   = Player_work.target_184;
    ctl = &wp->ctl;
    if (p == wp)
    {
        if (p->kind_2 == 0x34)
        {
            p->routine_1 = 6;
        }
        else if (p->kind_2 == 0x11)
        {
            p->routine_1 = 7;
        }
        else if (p->kind_2 == 0x49)
        {
            p->routine_1 = 8;
        }
        else
        {
            p->routine_1 = 4;
        }
        ctl->routine = 0;
        ctl->flags   = (ctl->flags | 4) & ~2;
    }
}

sint32 stcom01_act_anim(uint8 kind)
{
    switch (kind)
    {
        case 0:
        case 0x39:
        case 0x50:
            return 0;
        case 0x11:
            return 1;
        case 0x2A:
            return 9;
        case 0x53:
            return (rand() & 1) | 8;
    }
    return 8;
}

sint32 stcom01_stand_anim(uint8 kind)
{
    return kind == 0x11;
}

sint32 stcom01_walk_anim(uint8 kind)
{
    switch (kind)
    {
        case 0x39:
        case 0x4C:
        case 0x4D:
            return 0;
    }
    return 1;
}

sint32 stcom01_speed(STCOM01_WORK *wp, uint8 mode)
{
    if (mode != 1)
    {
        if (wp->kind_2 == 0x2A)
        {
            return 0x40;
        }
        if (wp->kind_2 == 5)
        {
            return 0x140;
        }
        return 0x180;
    }
    return stcom01_speed_tbl[wp->kind_2];
}

uint8 stcom01_player_near(STCOM01_WORK *wp, sint32 ofs, sint32 range)
{
    STCOM_FIXED_VECTOR v;
    uint16 dx;
    uint16 dz;

    Calc_local_vec(&v, wp->rotation.y, ofs << 4, 0, 0);
    dx = range + ((wp->position.x + (v.x >> 16)) - Player_work.position.x);
    dz = range + ((wp->position.z + (v.z >> 16)) - Player_work.position.z);
    if (dx < (uint16)range * 2 && dz < (uint16)range * 2)
    {
        return 1;
    }
    return 0;
}
