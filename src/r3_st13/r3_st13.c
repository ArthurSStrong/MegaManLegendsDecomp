#include "common.h"
#include "st13.h"

void st13_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st13_em_kind_tbl;
    STAGE_TABLE_5A4 = st13_w5a4_kind_tbl;
    STAGE_TABLE_10C = st13_shl_kind_tbl;
    STAGE_TABLE_48  = st13_w48_kind_tbl;
    STAGE_TABLE_24  = st13_eve_kind_tbl;
    STAGE_TABLE_50  = st13_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st13_room_init(void)
{
    sint16 *cells;
    void *spawn;

    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[Game_work.area_no].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[Game_work.area_no].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[Game_work.area_no].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[Game_work.area_no].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[Game_work.area_no].cells;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    if (Game_work.area_no < 10)
    {
        STAGE_PL_BYTE(0x44E) = 1;
    }
    else
    {
        STAGE_PL_BYTE(0x44E) = 0;
        Sce_flag_off(0x642);
    }
    spawn                     = st13_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_WORK_PTR->exits = st13_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st13_room_shade_tbl[st13_room_shade_idx[Game_work.area_no]],
                 st13_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(st13_room_automap_tbl[Game_work.area_no]);
    st13_room_reset();
}

// Locks the exits for Game_work.sce_no and resets the room script's routines.
void st13_room_reset(void)
{
    Sce_exit_lock_list(st13_exit_lock_ids, st13_exit_lock_tbl[STAGE_GAME_SCE_NO]);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script (the second set once scene flag 0x1FF is set).
void st13_room_script(void)
{
    if (!Sce_flag_test(0x1FF))
    {
        st13_first_script_tbl[Game_work.area_no](&Room_work);
    }
    if (Sce_flag_test(0x1FF))
    {
        st13_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
    }
}

void st13_room0_script_0(STAGE_ROOM *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            ST13_GAME_HALF(0x194) = 0;
            if (!Sce_flag_test(0x642))
            {
                ST13_GAME_HALF(0x196) = 0;
                ST13_GAME_HALF(0x198) = 0;
                ST13_GAME_HALF(0x19A) = 0;
                Sce_flag_on(0x642);
            }
            wp->routine_4++;
            break;
        case 1:
            if (Sce_flag_test(0x7B0))
            {
                Sce_event_start(0);
            }
            break;
    }
}

void st13_room1_script_0(STAGE_ROOM_WORK *wp)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
        return;
    }
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x4C) == 0))
    {
        Sce_exit_lock(3, 1, 0);
        wp->routine_4 = 0xFF;
    }
}

void st13_room2_script_0(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (!Sce_flag_test(0x21))
            {
                Sce_exit_lock(2, 1, 0);
                wp->routine_4++;
            }
            else
            {
                wp->routine_4 = 0xFF;
            }
            break;
        case 1:
            if (Sce_flag_test(0x4C))
            {
                Sce_exit_lock(2, 0, 0);
                wp->routine_4++;
            }
            break;
        case 2:
            if (Sce_flag_test(0x44))
            {
                Sce_event_start(0x38);
                wp->routine_4++;
            }
            break;
    }
}

void st13_room3_script_0(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st13_script_nop(void)
{
}

void st13_room_list_open(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(st13_room_list);
        wp->routine_4 = 0xFF;
    }
}

void st13_room12_script_0(STAGE_ROOM_WORK *wp)
{
    if (wp->routine_4 == 0)
    {
        Sce_slot_open_list(&st13_room12_script_0_list);
        st13_room12_flags_clear();
        wp->routine_4 = 0xFF;
    }
}

sint32 st13_room12_first_script(STAGE_ROOM *wp)
{
    if (wp->routine_4 == 0 && Sce_flag_test(0x238))
    {
        if (Sce_flag_test(0x239))
        {
            st13_level_slots_open();
        }
        else
        {
            Sce_flag_on(0x239);
            Sce_slot_open_keep(st13_level_slots);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st13_room13_first_script(STAGE_ROOM_WORK *wp)
{
    if ((wp->routine_4 == 0) && (Sce_flag_test(0x239) != 0))
    {
        st13_level_slots_open();
    }
    Sce_flag_on(0x1FF);
    return 0;
}

sint32 st13_room0_first_script(void)
{
    Sce_flag_on(0x1FF);
    return 0;
}

void st13_room12_flags_clear(void)
{
    sint32 var_s0;

    var_s0 = 0x621;
    do
    {
        Sce_flag_off(var_s0 & 0xFFFF);
        var_s0++;
    } while ((uint32)(var_s0 & 0xFFFF) < 0x63BU);
}

void st13_level_slots_open(void)
{
    uint8 state;
    uint8 *count;
    uint8 base;
    uint8 i;
    state = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch (state)
    {
        case 0:
            if (STAGE_GAME_COUNT_62 >= 11)
            {
                Sce_flag_on(0x23A);
                Sce_flag_off(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 1:
            if (STAGE_GAME_COUNT_62 >= 21)
            {
                Sce_flag_off(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
        case 2:
            if (STAGE_GAME_COUNT_62 >= 31)
            {
                Sce_flag_on(0x23A);
                Sce_flag_on(0x23B);
                STAGE_GAME_COUNT_62 = 0;
            }
            break;
    }
    if (Game_work.area_no == 0xD)
    {
        count = &st13_level_slot_counts_room13[state];
        base  = 9;
    }
    else
    {
        count = &st13_level_slot_counts[state];
        base  = 1;
    }
    for (i = 0; i < *count; i++)
    {
        Sce_slot_open_keep(&st13_level_slots[base + i]);
    }
}

// The spark thrower (also in ST1A, st1a_spark_thrower_move; a 0x5A4 slot laid out like
// stcom27's): sleeps until hit or woken, then walks and chases the player; close up it throws a
// spark (SHL kind 5, st13_spark_shot_move) or lunges and spins; heavy hits knock it flying.
// Actions in st13_spark_thrower_action_tbl.
void st13_spark_thrower_move(STAGE_OBJ *wp)
{
    st13_spark_thrower_tbl[wp->routine_0](wp);
}

void st13_spark_thrower_init(ST13_STCOM27_WORK *wp)
{
    wp->scale.v.x   = 0x200;
    wp->scale.v.y   = 0x200;
    wp->scale.v.z   = 0x200;
    wp->scale.v.pad = 0x4210;
    wp->rotation.x  = 0;
    wp->rotation.z  = 0;
    wp->velocity.z  = 0;
    wp->velocity.y  = 0;
    wp->velocity.x  = 0;
    wp->accel.z     = 0;
    wp->accel.y     = 0;
    wp->accel.x     = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    Search_Player_Init(wp->ctl.track_0, 7, -0x60);
    wp->box_78  = st13_spark_thrower_box;
    wp->life_6E = wp->life_max_B0 = Work_5A4_param_tbl[wp->kind_2]->life_8 << 4;
    wp->damage_B2                 = 0;
    wp->jump_74                   = 0;
    wp->ctl.sees_10               = 0;
    wp->ctl.flags_14              = 0;
    wp->ctl.hit_20                = 0;
    wp->ctl.value_24              = 0;
    wp->ctl.kind_30               = 0;
    EM_Char_Set(wp, 3, 0);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
}

void st13_spark_thrower_main(ST13_STCOM27_WORK *wp)
{
    ST13_STCOM27_CTL *ctl;

    ctl                     = &wp->ctl;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->jump_prev_75        = wp->jump_74;
    st13_spark_thrower_damage(wp);
    if (wp->value_C == 0)
    {
        ctl->sees_10 = 1;
    }
    else
    {
        ctl->sees_10 = Search_Player(ctl->track_0, wp);
    }
    st13_spark_thrower_action_tbl[wp->routine_1](wp);
    if (wp->routine_0 != 2)
    {
        st13_spark_thrower_ground_check(wp);
        st13_spark_thrower_hit_set(wp);
        if (wp->flags_0 & 2)
        {
            Model_Shadow_Trans(wp, 0x118, 0x200, 0);
        }
    }
}

void st13_spark_thrower_damage(ST13_STCOM27_WORK *wp)
{
    ST13_STCOM27_CTL *ctl;
    sint32 damage;
    sint32 knock;
    sint32 dir;

    ctl = &wp->ctl;
    if (wp->value_D != 0)
    {
        if (!(STAGE_FRAME & 3) && wp->damage_B2 != 0)
        {
            wp->damage_B2--;
        }
        damage = ctl->hit_20 & 0xFFFFFF;
        if (damage != 0)
        {
            knock = 0;
            if (wp->routine_1 == 6)
            {
                Sound_call2(0xA3, &wp->position);
                return;
            }
            wp->life_6E -= damage;
            wp->damage_B2 += damage;
            Sound_call2(0xA0, &wp->position);
            wp->scale.v.pad = 0x7FFF;
            if (wp->life_6E <= 0)
            {
                wp->life_6E = 0;
                knock       = 1;
            }
            else if (wp->damage_B2 >= Work_5A4_param_tbl[wp->kind_2]->limit_9 * 16)
            {
                knock = 1;
            }
            if (knock)
            {
                EM_Char_Set(wp, 0xB, 0);
                wp->damage_B2 = 0;
                ctl->kind_30  = 0;
                dir           = Calc_hit_side(&wp->position, &ctl->from_28, wp->rotation.y, 0);
                if (dir & 0xFFFF0000)
                {
                    wp->rotation.y = dir;
                }
                else
                {
                    wp->rotation.y = (dir + 0x800) & 0xFFF;
                }
                wp->velocity.x = -0x400;
                wp->velocity.y = -0x100;
                wp->accel.y    = 0x40;
                wp->jump_74    = 1;
                Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
                wp->routine_1 = 6;
                wp->routine_2 = 0;
                wp->velocity.y += wp->accel.y;
            }
        }
    }
}

void st13_spark_thrower_hit_set(ST13_STCOM27_WORK *wp)
{
    if (wp->value_D != 0)
    {
        wp->ctl.hit_20 = 0;
        wp->ctl.pos_18 = wp->position;
        wp->ctl.pos_18.y -= 0x80;
        Set_Atari(&wp->ctl.pos_18, 0x80, 0, 0x8000, wp->index_1, &wp->ctl.hit_20,
                  wp->ctl.kind_30 | 0x4080000, 0x800000, 0);
    }
}

void st13_spark_thrower_ground_check(ST13_STCOM27_WORK *wp)
{
    ST13_STCOM27_CTL *ctl;
    sint32 ground;
    wp->ctl.flags_14 = 0;
    ctl              = &wp->ctl;
    if (Scr_collision_check(wp) & 0xF00)
    {
        wp->ctl.flags_14 |= 1;
    }
    if (wp->jump_74 == 0)
    {
        ground = Scr_height_check(wp);
        if (ground != wp->position_prev.y)
        {
            if (wp->jump_prev_75 == 0)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
                wp->ctl.flags_14 |= 4;
            }
        }
        else
        {
            wp->position.y            = ground;
            wp->position_fixed_prev.y = ground << 16; // retail stores the saved copy here
        }
        ctl->flags_14 |= 2;
    }
}

void st13_spark_thrower_sleep(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        st13_spark_thrower_sleep_wait(wp);
        return;
    }
    st13_spark_thrower_wake(wp);
}

void st13_spark_thrower_sleep_wait(ST13_VIEW *wp)
{
    sint32 change;

    change = 0;
    if (wp->u_C.b[1] != 0)
    {
        change = wp->value_4F0 != 0;
    }
    if (wp->life_6E != wp->life_max_B0)
    {
        change = 1;
    }
    if (change)
    {
        EM_Char_Set(wp, 4, 0);
        wp->routine_2++;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_wake(ST13_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        st13_spark_thrower_chase_reset(wp);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_chase(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        st13_spark_thrower_chase_start(wp);
        return;
    }
    st13_spark_thrower_chase_main(wp);
}

void st13_spark_thrower_chase_start(STAGE_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        EM_Char_Set(wp, 2, 0);
        wp->routine_2++;
        return;
    }
    EM_Char_Move(wp);
    Obj_pos_set(wp, (sint16)wp->vel_xy_44.words.fraction, wp->vel_xy_44.words.integer,
                (sint16)wp->vel_z_48.words.fraction);
}

void st13_spark_thrower_chase_main(ST13_STCOM27_WORK *wp)
{
    STCOM_PL_WORK *pl;
    ST13_STCOM27_CTL *ctl;
    sint32 seen;
    sint16 turn;

    pl  = &Player_work;
    ctl = &wp->ctl;
    wp->rotation.y =
        (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, 0x20)) & 0xFFF;
    seen = Angle_ck(&wp->position_fixed, wp->rotation.y, 0x400, &pl->position_fixed, pl->rotation.y,
                    0x800);
    if (wp->flags_6 & 0x80)
    {
        if (ctl->count_38 < 30)
        {
            ctl->count_38++;
        }
    }
    else
    {
        ctl->count_38 = 0;
    }
    if (ctl->timer_36 != 0)
    {
        ctl->timer_36--;
    }
    else if (ctl->count_38 >= 30 && wp->dist_80 <= 0x9C400 && seen)
    {
        if ((rand() & 0xF) < 7)
        {
            st13_spark_thrower_shoot_set((STAGE_OBJ *)wp);
        }
        else
        {
            st13_spark_thrower_lunge_set((ST13_VIEW *)wp);
        }
        return;
    }
    if (--ctl->timer_34 == 0)
    {
        if (ctl->sees_10 == 0)
        {
            st13_spark_thrower_walk_set((ST13_OBJ *)wp);
            Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
            return;
        }
        ctl->timer_34 = 0x3C;
    }
    turn = wp->rotation.y - wp->rotation_prev.y;
    if (turn < 0)
    {
        turn = -turn;
    }
    if (turn <= 0x10)
    {
        st13_spark_thrower_anim_set((STAGE_OBJ *)wp, 2);
    }
    else if (wp->rotation.y > wp->rotation_prev.y)
    {
        st13_spark_thrower_anim_set((STAGE_OBJ *)wp, 7);
    }
    else
    {
        st13_spark_thrower_anim_set((STAGE_OBJ *)wp, 8);
    }
    Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
    if (wp->frame_A4 == 2)
    {
        Sound_call2(0x1B8, &wp->position);
    }
}

void st13_spark_thrower_walk(STAGE_OBJ *wp)
{
    sint32 step;
    wp->rotation.y =
        (wp->rotation.y + Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x40)) & 0xFFF;
    if (wp->u_4E0.face16.mouth_10 != NULL && (wp->flags_6 & 0x80))
    {
        if (rand() & 1)
        {
            st13_spark_thrower_shoot_set(wp);
            return;
        }
        st13_spark_thrower_chase_reset((ST13_OBJ *)wp);
        Obj_pos_set(wp, wp->vel_xy_44.half[0], wp->vel_xy_44.half[1], wp->vel_z_48.half[0]);
        return;
    }
    EM_Char_Move(wp);
    Obj_pos_set(wp, wp->vel_xy_44.half[0], wp->vel_xy_44.half[1], wp->vel_z_48.half[0]);
    step = wp->frame_A4 == 5;
    if (wp->frame_A4 == 0x13)
    {
        step = 1;
    }
    if (step)
    {
        Sound_call2(0x1B7, &wp->position);
    }
}

void st13_obj_nop(void)
{
}

#ifdef __wasm32__
void st13_spark_thrower_shoot_aim(ST13_ACTOR *wp);
#endif

void st13_spark_thrower_shoot(ST13_ACTOR *wp)
{
    STAGE_10C *obj;
    switch (wp->routine_2)
    {
        case 0:
            st13_spark_thrower_shoot_aim(wp);
            break;
        case 1:
            obj = Open_SHL_WORK();
            if (obj != NULL)
            {
                obj->flags_0            = 1;
                obj->kind_2             = 5;
                obj->variant_3          = 0;
                obj->value_F            = wp->work_id_1;
                obj->position           = wp->value_188;
                obj->position_fixed.v.x = obj->position.x << 16;
                obj->position_fixed.v.y = obj->position.y << 16;
                obj->position_fixed.v.z = obj->position.z << 16;
            }
            Sound_call2(0x1BA, &wp->position);
            wp->routine_2++;
            break;
        case 2:
        default:
            st13_spark_thrower_shoot_end((ST13_OBJ *)wp);
            break;
    }
}

void st13_spark_thrower_shoot_aim(ST13_ACTOR *wp)
{
    wp->rotation.y =
        (wp->rotation.y + Muku(&wp->position, &Player_work.position, wp->rotation.y, 0x80)) & 0xFFF;
    if (wp->step_ctl_A7 != 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
        return;
    }
    if (wp->frame_A4 == 3)
    {
        wp->velocity.v.x = -0x600;
    }
    if (wp->frame_A4 == 9)
    {
        wp->velocity.v.x = -0x400;
    }
    if (wp->frame_A4 == 0xB)
    {
        wp->velocity.v.x = 0;
    }
    EM_Char_Move(wp);
    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, wp->velocity.v.z);
}

void st13_spark_thrower_shoot_end(ST13_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        st13_spark_thrower_chase_reset(wp);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_lunge(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        st13_spark_thrower_lunge_run(wp);
        return;
    }
    st13_spark_thrower_lunge_spin(wp);
}

void st13_spark_thrower_lunge_run(ST13_VIEW *wp)
{
    if (wp->u_A4.b[3] != 0)
    {
        EM_Char_Set(wp, 0xA, 0);
        wp->power_510 = 0;
        if (rand() & 1)
        {
            wp->u_518.h[1] = 0x20;
        }
        else
        {
            wp->u_518.h[1] = -0x20;
        }
        wp->routine_2++;
    }
    else
    {
        EM_Char_Move(wp);
        Obj_pos_set(wp, wp->vel_x_44, wp->vel_y_46, wp->vel_z_48);
    }
}

void st13_spark_thrower_lunge_spin(ST13_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        st13_spark_thrower_chase_set(wp);
    }
    else
    {
        wp->rotation.y = (wp->rotation.y + wp->value_51A) & 0xFFF;
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_knock_back(STAGE_OBJ *wp)
{
    st13_spark_thrower_knock_tbl[wp->routine_2](wp);
}

void st13_spark_thrower_knock_fly(ST13_STCOM27_WORK *wp)
{
    STCOM_EFFECT *effect;
    if (wp->jump_74 == 0)
    {
        Sound_call2(0x1BC, &wp->position);
        if (wp->life_6E == 0)
        {
            effect = Open_EFFECT_WORK();
            if (effect != NULL)
            {
                effect->flags_0         = 5;
                effect->kind_2          = 0x80;
                effect->variant_3       = 0;
                effect->sprite.position = wp->position;
            }
#ifdef __wasm32__
            Obj_item_drop(wp, &wp->position);
#else
            Obj_item_drop(wp, &wp->position, effect);
#endif
            wp->routine_0 = 2;
            wp->routine_1 = 0;
            wp->routine_2 = 0;
        }
        else
        {
            EM_Char_Set(wp, 0xC, 0);
            wp->routine_2++;
        }
    }
    else
    {
        wp->jump_74 = 1;
        Obj_pos_set(wp, wp->velocity.x, wp->velocity.y, wp->velocity.z);
        wp->velocity.y += wp->accel.y;
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_knock_land(STAGE_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        EM_Char_Set(wp, 0xDU, 0);
        wp->routine_2++;
        return;
    }
    EM_Char_Move(wp);
}

void st13_spark_thrower_knock_end(ST13_OBJ *wp)
{
    if (wp->step_ctl_A7 != 0)
    {
        wp->rotation.y -= 0x400;
        st13_spark_thrower_chase_reset(wp);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_anim_set(STAGE_OBJ *wp, sint32 anim)
{
    if (wp->anim_prev_AD != anim)
    {
        EM_Char_Set(wp, anim, wp->frame_A4);
        wp->routine_2++;
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st13_spark_thrower_chase_set(ST13_OBJ *wp)
{
    EM_Char_Set(wp, 0xF, 0);
    wp->value_514         = 0x3C;
    wp->vel_xy_44.half[0] = 0x200;
    wp->vel_xy_44.half[1] = 0;
    wp->acc_xy_4C.half[1] = 0;
    wp->routine_1         = 1;
    wp->routine_2         = 0;
}

void st13_spark_thrower_chase_reset(ST13_OBJ *wp)
{
    wp->value_516 = 0;
    st13_spark_thrower_chase_set(wp);
}

void st13_spark_thrower_walk_set(ST13_OBJ *wp)
{
    EM_Char_Set(wp, 1, 0);
    wp->value_514         = 0x78;
    wp->vel_xy_44.half[0] = 0x100;
    wp->vel_xy_44.half[1] = 0;
    wp->acc_xy_4C.half[1] = 0;
    wp->routine_1         = 2;
    wp->routine_2         = 0;
}

void st13_spark_thrower_shoot_set(STAGE_OBJ *wp)
{
    EM_Char_Set(wp, 6, 0);
    wp->vel_xy_44.words.fraction = 0;
    wp->vel_xy_44.words.integer  = 0;
    wp->acc_xy_4C.words.integer  = 0;
    wp->routine_1                = 4;
    wp->routine_2                = 0;
}

void st13_spark_thrower_lunge_set(ST13_VIEW *wp)
{
    EM_Char_Set(wp, 9, 0);
    wp->power_510  = Work_5A4_param_tbl[wp->kind_2]->power_A | 0x1000000;
    wp->u_514.h[1] = 0x3C;
    wp->vel_x_44   = 0x400;
    wp->vel_y_46   = 0;
    wp->acc_y_4E   = 0;
    Sound_call2(0x1B9, &wp->position);
    wp->routine_1 = 5;
    wp->routine_2 = 0;
}

void st13_spark_thrower_close(STAGE_OBJ *wp)
{
    Close_WORK_5A4(wp);
}

// Same code as st1a_spark_shot_move.
void st13_spark_shot_move(STAGE_OBJ *wp)
{
    st13_spark_shot_tbl[wp->routine_0](wp);
}

// Same code as st1a_spark_shot_init.
void st13_spark_shot_init(ST13_EMITTER *wp)
{
    wp->routine_0   = 1;
    wp->routine_1   = 0;
    wp->routine_2   = 0;
    wp->routine_3   = 0;
    wp->count_C     = 0;
    wp->frame_D     = 0;
    wp->left_E      = 0x18;
    wp->origin_90.x = wp->position.x = wp->position_fixed.f.x.words.integer;
    wp->origin_90.y = wp->position.y = wp->position_fixed.f.y.words.integer;
    wp->origin_90.z = wp->position.z = wp->position_fixed.f.z.words.integer;
    wp->position_fixed_prev          = wp->position_fixed.v;
    wp->position_prev                = wp->position;
    wp->angle_CC =
        ratan2(Player_work.position.x - wp->position.x, Player_work.position.z - wp->position.z);
}

// Same code as st1a_spark_shot_main.
void st13_spark_shot_main(ST13_EMITTER *wp)
{
    ST13_VIEW *owner;
    STAGE_FX *fx;
    owner = (ST13_VIEW *)Obj_id_work(wp->id_F);
    fx    = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0    = 1;
        fx->kind_2     = 0x13;
        fx->variant_3  = 0;
        fx->value_C    = wp->index_1;
        fx->timer_D    = wp->frame_D;
        fx->u_28.count = wp->angle_CC;
        fx->x_1C       = owner->vec_188.x;
        fx->y_1E       = owner->vec_188.y;
        fx->z_20       = owner->vec_188.z;
        wp->count_C++;
        if (--wp->left_E == 0)
        {
            wp->routine_0++;
        }
    }
    wp->frame_D++;
}

// Same code as st1a_spark_shot_end.
void st13_spark_shot_end(STAGE_OBJ *wp)
{
    if (wp->u_C.b.byte_C == 0)
    {
        Close_SHL_WORK(wp);
    }
}
