#include "common.h"
#include "st09.h"

void st09_slot_tbl_set(void)
{
    STAGE_TABLE_3C0 = st09_em_kind_tbl;
    STAGE_TABLE_5A4 = st09_w5a4_kind_tbl;
    STAGE_TABLE_10C = st09_shl_kind_tbl;
    STAGE_TABLE_48  = st09_w48_kind_tbl;
    STAGE_TABLE_24  = st09_eve_kind_tbl;
    STAGE_TABLE_50  = st09_w50_kind_tbl;
}

// Sets up the current room: map, spawns.
void st09_room_init(void)
{
    STAGE_PL_VIEW *pl;
    sint32 room;
    void *spawn;
    sint16 *cells;

    room                      = Game_work.area_no;
    STAGE_MAP_WORK_PTR->w     = STAGE_MAP_TBL[room].w;
    STAGE_MAP_WORK_PTR->h     = STAGE_MAP_TBL[room].h;
    STAGE_MAP_WORK_PTR->x0    = STAGE_MAP_TBL[room].x0;
    STAGE_MAP_WORK_PTR->z0    = STAGE_MAP_TBL[room].z0;
    STAGE_MAP_WORK_PTR->x1    = STAGE_MAP_WORK_PTR->x0 + STAGE_MAP_WORK_PTR->w;
    STAGE_MAP_WORK_PTR->z1    = STAGE_MAP_WORK_PTR->z0 + STAGE_MAP_WORK_PTR->h;
    cells                     = STAGE_MAP_TBL[room].cells;
    pl                        = &STAGE_PL;
    STAGE_MAP_WORK_PTR->info  = STAGE_CELL_INFO;
    STAGE_MAP_WORK_PTR->cells = cells;
    switch (room)
    {
        case 0:
            if (STAGE_GAME_SCE_NO >= 7)
            {
                st09_room0_exit0_stage = 0x1B;
            }
            else
            {
                st09_room0_exit0_stage = 3;
            }
            break;
        case 1:
            if (STAGE_GAME_SCE_NO >= 7)
            {
                st09_room1_exit0_stage = 0x1B;
            }
            else
            {
                st09_room1_exit0_stage = 3;
            }
            break;
        case 2:
            if (Sce_flag_test(6) && !Sce_flag_test(0x2C))
            {
                st09_room2_exit0_room = 1;
            }
            else
            {
                st09_room2_exit0_room = 0;
            }
            break;
    }
    pl->weapon_mode = 1;
    spawn           = st09_room_spawn_tbl[Game_work.area_no];
    STAGE_MAP_EXITS = st09_room_exit_tbl[Game_work.area_no];
    Obj_spawn_list(spawn, Room_entry_flags);
    Fog_room_set(st09_room_shade_tbl[st09_room_shade_idx[Game_work.area_no]],
                 st09_room_fog_tbl[Game_work.area_no]);
    Automap_room_set(st09_room_automap_tbl[Game_work.area_no]);
    st09_room_reset();
}

// Resets the room script's routines.
void st09_room_reset(void)
{
    Sce_flag_on(0x16);
    *(uint32 *)&Room_work.routine_4 = 0;
}

// Runs the current room's script.
void st09_room_script(void)
{
    st09_room_script_tbl[STAGE_GAME_SCE_NO][Game_work.area_no](&Room_work);
}

void st09_room0_script_0(STAGE_ROOM *wp)
{
    if (Sce_flag_test(0x7B0))
    {
        Sce_event_start(0);
        return;
    }
    switch (wp->routine_4)
    {
        case 0:
            if (Sce_flag_test(0xC))
            {
                wp->routine_4 = 0xFF;
            }
            else
            {
                st09_room0_objs_open(0);
                wp->routine_4 = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x60C))
            {
                Sce_event_start(0x17);
                STAGE_SCENE_BYTE(4) = 0;
                wp->routine_4       = 0xFF;
            }
            break;
        case 0xFF:
            break;
    }
}

void st09_room0_script_1(void)
{
    if (Sce_flag_test(0x7B0) != 0)
    {
        Sce_event_start(0);
    }
}

void st09_event_17_run(STAGE_ROOM *wp)
{
    st09_event_17_tbl[wp->routine_4](wp);
}

void st09_event_17_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_PL_VIEW *pl;
    ST09_STCOM36_OBJ *obj;

    pl  = &STAGE_PL;
    obj = st09_objs[0];
    switch (wp->routine_6)
    {
        case 0:
            if (Player_control_off(pl))
            {
                Sce_script_timer_clear();
                Sce_camera_start(0, 0, 0);
                Sce_camera_work.cmd_C0 = st09_event_17_camera;
                wp->script_A4          = st09_event_17_script;
                STAGE_PL.routine_0     = 3;
                STAGE_PL.routine_1     = 1;
                STAGE_PL.fixed_428.x   = 0x58620000;
                STAGE_PL.fixed_428.y   = 0xFDBF0000;
                STAGE_PL.fixed_428.z   = 0x1D8B0000;
                STAGE_PL.flags_bd |= 0x10;
                Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
                STAGE_PL.rot_saved_y = 0xDD4;
                STAGE_PL.rot_saved_x = 0;
                STAGE_PL.rot_saved_z = 0;
                STAGE_PL.demo_seq_no = 0x30;
                wp->timer_C          = 0x1E;
                wp->routine_6++;
                Obj_work_flag_change(0x3FE, 5);
                obj->flags_0 |= 3;
                obj->flags_6 |= 3;
            }
            break;
        case 1:
            if (--wp->timer_C == 0)
            {
                wp->timer_C = 0x24;
                wp->routine_6++;
                obj->routine_1             = 1;
                *(uint16 *)&obj->routine_2 = 0;
            }
            break;
        case 2:
            if (Sce_flag_test(0x60D))
            {
                if (wp->timer_C == 0x24)
                {
                    STAGE_PL.demo_seq_no = 0xD;
                }
                if (wp->timer_C != 0 && --wp->timer_C != 0)
                {
                    STAGE_PL.rot_saved_y =
                        (STAGE_PL.rot_saved_y +
                         Muku(&pl->position, &obj->position, (sint16)STAGE_PL.rot_saved_y, 0x20)) &
                        0xFFF;
                }
                else
                {
                    pl->demo_seq_no = 0x30;
                    wp->routine_6++;
                }
            }
            // fall through
        case 3:
            if (Sce_flag_test(0xC))
            {
                Player_control_on(pl);
                wp->flags_0        = 0;
                Camera_work.mode_4 = 1;
                Obj_work_flag_change(0x3FE, 0xA);
                obj->flags_0 |= 3;
                obj->flags_6 |= 3;
            }
            break;
    }
    if (wp->routine_6 != 0 && wp->routine_6 < 3)
    {
        if (*(uint8 *)wp->script_A4 != 0xFF)
        {
            wp->script_A4[1](wp);
        }
    }
    if (wp->routine_6 != 0 && wp->routine_6 < 3 && Sce_skip_check())
    {
        st09_objs_end();
        MojiTaskKill();
        Message_event_clear();
        Cd_subcmd(0, 1, 0);
        Sound_se_stop_all();
        wp->routine_6 = 3;
        Sce_flag_on(0xC);
        pl->fixed_428.x = 0x58620000;
        pl->fixed_428.y = 0xFDBF0000;
        pl->fixed_428.z = 0x1D8B0000;
        Obj_pos_adj_round(&pl->fixed_428, &pl->pos_438);
        pl->rot_saved_y = 0x961;
        pl->rot_saved_x = 0;
        pl->rot_saved_z = 0;
        pl->demo_seq_no = 0x30;
    }
}

void st09_stcom36_script_run(void)
{
    Sce_camera_script_exec();
    Sce_script_update();
}

void st09_room0_objs_open(sint8 skip)
{
    sint16 i;
    sint32 index;

    st09_obj_bits = 0;
    if (skip == 0)
    {
        for (i = 0; i < 1; i++)
        {
            index = st09_room0_obj_list[i].index_0;
            Sce_slot_open(&st09_room0_obj_list[i]);
            st09_objs[index] = STAGE_SCENE_OBJ(index);
            st09_objs[index]->flags_6 &= ~0x20;
            st09_obj_bits |= 0x80000000 >> index;
        }
    }
}

void st09_objs_end(void)
{
    ST09_STCOM36_OBJ *obj;
    sint32 kind;
    sint32 i;

    i = 0;
    while (st09_obj_bits != 0)
    {
        if (st09_obj_bits & (0x80000000 >> i))
        {
            obj  = st09_objs[i];
            kind = Obj_id_class(obj->index_1);
            switch (kind)
            {
                case 0x20:
                    obj->routine_0 = 2;
                    ST09_STCOM36_TABLE_3C0[obj->kind_2][obj->handler_4](obj);
                    break;
                case 0x60:
                    obj->routine_0 = 2;
                    ST09_STCOM36_TABLE_10C[obj->kind_2](obj);
                    break;
            }
            st09_obj_bits &= ~(0x80000000 >> i);
        }
        i++;
    }
}

// Ends scene object `index` (see stcom36_objs_end). Not referenced.
void st09_obj_end(sint8 index)
{
    ST09_STCOM36_OBJ *obj;
    sint32 kind;
    if (st09_obj_bits & (0x80000000 >> index))
    {
        obj  = st09_objs[index];
        kind = Obj_id_class(obj->index_1);
        if (kind == 0x20 || kind == 0x60)
        {
            obj->routine_0 = 2;
            ST09_STCOM36_TABLE_3C0[obj->kind_2][obj->handler_4](obj);
        }
        st09_obj_bits &= ~(0x80000000 >> index);
    }
}

// The gunner (first entry of this overlay's EM table; also in ST1D, st1d_gunner_move): walks
// and runs at the player, turning a head that carries two lights (effect slots) and, in
// variant 1, fires a shell (SHL kind 9) from it; it leaps, dashes and backs off from walls, and
// heavy hits knock it away from the attacker. Its base (ext.obj_40, st09_gunner_base_move) runs
// it and is told when it fires or dies. Actions in st09_gunner_action_tbl.
void st09_gunner_move(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    STCOM_SVECTOR *save;

    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->u_15C.h[1]          = 0x4210;
    wp->ext.u_2.h           = rand();
    st09_gunner_tbl[wp->routine_0](wp);
    ext = &wp->ext;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    STAGE_SP_13A = ext->u_3C.h[0];
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    ext->u_4C.i = 0;
    save        = st09_gunner_save_pos;
    do
    {
        *save                  = wp->position;
        st09_gunner_save_fixed = wp->position_fixed;
        wp->u_64.h[0]          = wp->rotation.y;
        wp->position           = wp->vec_190;
        wp->position_fixed.x   = wp->position.x << 16;
        wp->position_fixed.y   = wp->position.y << 16;
        wp->position_fixed.z   = wp->position.z << 16;
        wp->rotation.y         = (ext->u_3C.h[0] + wp->rotation.y) & 0xFFF;
        Obj_pos_set(wp, 0, -0x200, st09_gunner_fx_ofs_tbl[ext->u_4C.i]);
        ext->u_44.fx[ext->u_4C.i]->x_1C = wp->position.x;
        ext->u_44.fx[ext->u_4C.i]->y_1E = wp->position.y;
        ext->u_44.fx[ext->u_4C.i]->z_20 = wp->position.z;
        wp->position                    = *save;
        wp->position_fixed              = st09_gunner_save_fixed;
        wp->rotation.y                  = wp->u_64.h[0];
        ext->u_4C.i++;
    } while (ext->u_4C.i < 2);
    if ((wp->flags_0 & 2) && (ext->flags_0 & 4))
    {
        ext->pos_C = wp->vec_180;
        ext->pos_C.y += 30;
        Set_Atari(&ext->pos_C, 0x50, 0, 0x8000, wp->value_1, &ext->hit_14,
                  ext->power_8 | 0x4880000, 0x800000, 0);
    }
    ext->hit_14 = 0;
}

void st09_gunner_init(ST09_VIEW *wp)
{
    sint16 life;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_64.w[0]  = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158               = 0x02000200;
    wp->u_15C.w[0]              = 0x200;
    wp->ext.flags_0             = 0x26;
    *(sint32 *)&wp->ext.u_4     = 0;
    *(sint32 *)&wp->ext.power_8 = 0;
    wp->ext.hit_14              = 0;
    wp->ext.value_18            = 0;
    Search_Player_Init(wp->ext.u_24.track, Em_param_tbl[wp->kind_2]->track_F, -0x60);
    wp->ext.u_34.h[0]         = 0;
    wp->ext.u_34.h[1]         = 0;
    wp->ext.u_3C.h[0]         = 0;
    wp->ext.u_38.h[0]         = 4;
    wp->ext.obj_40            = Obj_id_work(wp->u_C.b[1]);
    wp->ext.u_44.fx[0]        = (STAGE_FX *)Obj_id_work(wp->ext.obj_40->u_C.b.byte_D);
    wp->ext.u_44.fx[1]        = (STAGE_FX *)Obj_id_work(wp->ext.obj_40->u_E.b.byte_E);
    life                      = Em_param_tbl[wp->kind_2]->life_8 << 4;
    wp->box_78                = st09_gunner_box;
    wp->value_10              = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    wp->life_6E               = life;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    EM_Char_Set(wp, 0, 0);
    wp->u_15C.h[1] = 0x4210;
}

void st09_gunner_main(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if (Search_Player_Ang(wp->ext.u_24.track, wp, (wp->rotation.y + wp->ext.u_3C.h[0]) & 0xFFF))
    {
        wp->ext.flags_0 |= 0x100;
    }
    else
    {
        wp->ext.flags_0 &= ~0x100;
    }
    if (ext->flags_0 & 2)
    {
        st09_gunner_damage(wp);
    }
    wp->u_64.h[0] =
        Muku(&wp->position, &Player_work.position, (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x40);
    if (((ext->u_3C.h[0] + wp->u_64.h[0] + 0x500) & 0xFFF) < 0xA00)
    {
        ext->u_3C.h[0] += wp->u_64.h[0];
    }
    st09_gunner_action_tbl[wp->routine_1](wp);
    if (ext->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 6:
                wp->routine_1 = 8;
                break;
            case 7:
                wp->routine_1 = 9;
                break;
            case 4:
                wp->routine_1 = 1;
                break;
            case 12:
                wp->routine_1 = 3;
                break;
            case 0:
            case 3:
            case 11:
            case 13:
                if (!(ext->flags_0 & 0x100))
                {
                    wp->routine_1 = 0;
                    break;
                }
                // fall through
            case 8:
            case 9:
                wp->routine_1 = 4;
                break;
            default:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ext->flags_0 &= ~1;
    }
    if (ext->u_34.h[0] != 0)
    {
        ext->u_34.h[0]--;
    }
    if (ext->timer_A != 0)
    {
        ext->timer_A--;
    }
    if (ext->u_34.h[1] != 0)
    {
        ext->u_34.h[1]--;
    }
    if (ext->flags_0 & 0x800)
    {
        if (--ext->u_38.h[0] < 0)
        {
            ext->effect_50 = Open_EFFECT_WORK();
            if (ext->effect_50 != NULL)
            {
                ext->effect_50->flags_0         = 5;
                ext->effect_50->kind_2          = 0x80;
                ext->effect_50->variant_3       = 0x41;
                ext->effect_50->sprite.position = wp->position;
            }
            Close_EM_WORK(wp);
            Close_EFFECT_WORK(ext->u_44.fx[0]);
            Close_EFFECT_WORK(ext->u_44.fx[1]);
            ext->obj_40->u_E.b.byte_F |= 2;
            Obj_item_drop_n(wp, &wp->vec_180, 0);
            Sound_call2(0xA1, &wp->vec_180);
        }
    }
}

void st09_gunner_spin_main(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if (wp->ext.flags_0 & 2)
    {
        st09_gunner_damage(wp);
    }
    wp->ext.u_3C.h[0] = (wp->ext.u_3C.h[0] - 0x80 - wp->ext.u_2.b[0]) & 0xFFF;
    st09_gunner_action_tbl[wp->routine_1](wp);
    if (wp->ext.flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 6:
                wp->routine_1 = 8;
                break;
            case 7:
                wp->routine_1 = 9;
                break;
            default:
                wp->routine_1 = 2;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ext->flags_0 &= ~1;
    }
    if (ext->timer_A != 0)
    {
        ext->timer_A--;
    }
    if (ext->flags_0 & 0x800)
    {
        if (--ext->u_34.h[1] < 0)
        {
            ext->effect_50 = Open_EFFECT_WORK();
            if (ext->effect_50 != NULL)
            {
                ext->effect_50->flags_0         = 5;
                ext->effect_50->kind_2          = 0x80;
                ext->effect_50->variant_3       = 0x41;
                ext->effect_50->sprite.position = wp->position;
            }
            Close_EM_WORK(wp);
            Close_EFFECT_WORK(ext->u_44.fx[0]);
            Close_EFFECT_WORK(ext->u_44.fx[1]);
            ext->obj_40->u_E.b.byte_F |= 2;
            Obj_item_drop_n(wp, &wp->vec_180, 1);
            Sound_call2(0xA1, &wp->vec_180);
        }
    }
}

void st09_gunner_close(ST09_VIEW *wp)
{
    Close_EM_WORK(wp);
    Close_EFFECT_WORK(wp->ext.u_44.fx[0]);
    Close_EFFECT_WORK(wp->ext.u_44.fx[1]);
}

void st09_gunner_wait(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0;
            wp->ext.u_4.h[0] = 30;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st09_gunner_walk(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    if (wp->ext.hit_14 & 0x2000000)
    {
        wp->ext.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2     = 1;
            wp->anim_AC       = 1;
            wp->ext.power_8   = 0;
            wp->ext.u_34.h[1] = (wp->ext.u_2.h & 0x1F) + 0x10;
            if (wp->variant_3 == 0)
            {
                wp->ext.u_34.h[0] = 300;
            }
            // fall through
        case 1:
            if (wp->u_A4.b[2] == 2)
            {
                Sound_call2(0xB6, &wp->position);
            }
            wp->u_64.h[0]  = Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + wp->u_64.h[0]) & 0xFFF;
            Obj_pos_set(wp, 0x100, 0, 0);
            ext->u_5C.w          = Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
                break;
            }
            if (ext->u_5C.w & 0xF00)
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 11;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if (wp->variant_3 == 0 && ext->u_34.h[0] == 0)
            {
                wp->routine_1             = 4;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if ((uint32)wp->dist_80 <= 0x1FFFF)
            {
                wp->routine_1             = 12;
                *(uint16 *)&wp->routine_2 = 0;
                if ((uint8)wp->u_A4.b[0] < 15)
                {
                    ext->flags_0 |= 8;
                }
                else
                {
                    ext->flags_0 &= ~8;
                }
                break;
            }
            if (wp->variant_3 == 0 && ext->u_34.h[1] == 0 &&
                Angle_ck(&wp->position_fixed, wp->rotation.y, 0x100,
                         &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y, 0x100))
            {
                switch (st09_gunner_pick_attack(wp))
                {
                    case 0:
                        ext->flags_0 |= 0x40;
                        // fall through
                    case 1:
                        wp->routine_1             = 12;
                        *(uint16 *)&wp->routine_2 = 0;
                        ext->flags_0 |= 0x200;
                        if ((uint8)wp->u_A4.b[0] < 15)
                        {
                            ext->flags_0 |= 8;
                        }
                        else
                        {
                            ext->flags_0 &= ~8;
                        }
                        break;
                }
            }
            if (wp->variant_3 == 1 && ext->u_34.h[0] == 0 &&
                Angle_ck(&wp->position_fixed, (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x18,
                         &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y, 0x300))
            {
                ext->piece_54 = (STAGE_PIECE *)Open_SHL_WORK();
                if (ext->piece_54 != NULL)
                {
                    ext->piece_54->flags_0        = 1;
                    ext->piece_54->kind_2         = 9;
                    ext->piece_54->variant_3      = 0;
                    ext->piece_54->position       = wp->position;
                    ext->piece_54->position_fixed = wp->position_fixed;
                    Obj_pos_move(&ext->piece_54->position, &ext->piece_54->position_fixed,
                                 (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x6E0, -0xD00, 0);
                    ext->piece_54->angle_64 = wp->rotation.y;
                    ext->u_34.h[0]          = 60;
                    ext->obj_40->u_E.b.byte_F |= 1;
                    ext->u_44.fx[0]->routine_1 = 0;
                    ext->u_44.fx[1]->routine_1 = 0;
                }
            }
            break;
    }
}

void st09_gunner_run(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    if (wp->ext.hit_14 & 0x2000000)
    {
        wp->ext.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 2;
            wp->ext.power_8 = Em_param_tbl[wp->kind_2]->power_A;
            // fall through
        case 1:
            if (wp->u_A4.b[2] == 2)
            {
                Sound_call2(0xB6, &wp->position);
            }
            if (!(ext->flags_0 & 0x100))
            {
                ext->flags_0 |= 1;
                break;
            }
            Obj_pos_set(wp, 0x200, 0, 0);
            ext->u_5C.w          = Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
                break;
            }
            if ((ext->u_5C.w & 0xF00) || (ext->hit_14 & 0x2000000))
            {
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
                wp->routine_1             = 11;
                *(uint16 *)&wp->routine_2 = 0;
                break;
            }
            if ((uint32)wp->dist_80 > 0x480000 &&
                Angle_range_check(&ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y,
                                  0x800, &wp->position_fixed, wp->rotation.y, 0x400))
            {
                wp->routine_1             = 13;
                *(uint16 *)&wp->routine_2 = 0;
                if (wp->u_A4.b[2] == 1)
                {
                    ext->flags_0 |= 8;
                }
                else
                {
                    ext->flags_0 &= ~8;
                }
            }
            break;
    }
}

void st09_gunner_stand(ST09_VIEW *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->routine_2   = 1;
        wp->anim_AC     = 0;
        wp->ext.power_8 = 0;
    }
}

void st09_gunner_turn(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext              = &wp->ext;
    wp->ext.u_58.obj = STAGE_PL_OBJ;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 5;
            wp->u_64.h[1] =
                Muku(&wp->position, &wp->ext.u_58.obj->position, wp->rotation.y, 0x800) >> 2;
            wp->ext.u_4.h[0] = 4;
            wp->ext.power_8  = 0;
            wp->ext.obj_40->u_E.b.byte_F |= 1;
            wp->ext.u_44.fx[0]->routine_1 = 0;
            wp->ext.u_44.fx[1]->routine_1 = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y,
                                       wp->u_64.h[1] < 0 ? -wp->u_64.h[1] : wp->u_64.h[1])) &
                0xFFF;
            break;
    }
}

void st09_gunner_turn_around(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 5;
            wp->ext.u_4.h[0] = 16;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y + 0x80) & 0xFFF;
            if (--ext->u_4.h[0] <= 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st09_gunner_knock_back(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x20;
            ext->power_8  = 0;
            ext->flags_0 &= ~0x20;
            wp->rotation.y &= 0xFFF;
            if (wp->life_6E <= 0)
            {
                ext->flags_0 &= ~4;
            }
            Obj_pos_set(wp, -0x460, 0, 0);
            Scr_collision_check(wp);
            break;
        case 1:
            wp->routine_2 = 2;
            wp->u_44.h[0] = -0x190;
            wp->u_44.h[1] = 0;
            ext->u_4.h[0] = 3;
            Obj_pos_set(wp, wp->u_44.h[0], -0x960, 0);
            Scr_collision_check(wp);
            break;
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 3;
                wp->u_44.h[1] = 0x158;
            }
            // fall through
        case 3:
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1], 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->anim_AC   = 0x21;
                    wp->routine_2 = 4;
                    wp->u_44.h[0] = -0xA0;
                    wp->u_44.h[1] = 0;
                    ext->u_4.h[0] = 6;
                }
            }
            break;
        case 4:
            if (ext->u_4.h[0] != 0)
            {
                ext->u_4.h[0]--;
            }
            wp->u_44.h[1] = (3 - ext->u_4.h[0]) << 4;
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1] << 4, 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->routine_2 = 5;
                    ext->u_4.h[0] = 10;
                }
            }
            break;
        case 5:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st09_gunner_knock_forward(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1E;
            ext->power_8  = 0;
            ext->flags_0 &= ~0x20;
            wp->rotation.y &= 0xFFF;
            if (wp->life_6E <= 0)
            {
                ext->flags_0 &= ~4;
            }
            Obj_pos_set(wp, 0x460, 0, 0);
            Scr_collision_check(wp);
            break;
        case 1:
            wp->routine_2 = 2;
            wp->u_44.h[0] = 0x190;
            wp->u_44.h[1] = 0;
            ext->u_4.h[0] = 3;
            Obj_pos_set(wp, wp->u_44.h[0], -0x960, 0);
            Scr_collision_check(wp);
            break;
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 3;
                wp->u_44.h[1] = 0x158;
            }
            // fall through
        case 3:
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1], 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->anim_AC   = 0x1F;
                    wp->routine_2 = 4;
                    wp->u_44.h[0] = 0xA0;
                    wp->u_44.h[1] = 0;
                    ext->u_4.h[0] = 6;
                }
            }
            break;
        case 4:
            if (ext->u_4.h[0] != 0)
            {
                ext->u_4.h[0]--;
            }
            wp->u_44.h[1] = (3 - ext->u_4.h[0]) << 4;
            Obj_pos_set(wp, wp->u_44.h[0], wp->u_44.h[1] << 4, 0);
            if ((ext->u_5C.w = Scr_collision_check(wp)) != 0)
            {
                if (ext->u_5C.w & 0xF00)
                {
                    wp->u_44.h[0] = 0;
                }
                if (ext->u_5C.w & 0x1000)
                {
                    wp->routine_2 = 5;
                    ext->u_4.h[0] = 10;
                }
            }
            break;
        case 5:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st09_gunner_knock_back_end(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1C;
            ext->u_4.h[0] = 7;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 2;
            ext->u_4.h[0] = 6;
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            ext->u_4.h[0] = 10;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 7;
            }
            else
            {
                Obj_pos_set(wp, 0xF0, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 0x21;
            }
            break;
    }
}

void st09_gunner_knock_forward_end(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x1D;
            ext->u_4.h[0] = 13;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                ext->u_4.h[0] = 3;
            }
            else
            {
                Obj_pos_set(wp, -0x50, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            ext->u_4.h[0] = 8;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 4;
            }
            break;
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 0x21;
            }
            Obj_pos_set(wp, -0x80, 0, 0);
            Scr_collision_check(wp);
            y                    = Scr_height_check(wp);
            wp->position.y       = y;
            wp->position_fixed.y = y << 16;
            if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
            {
                wp->routine_1             = 10;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position.y            = wp->position_prev.y;
                wp->position_fixed.y      = wp->position_fixed_prev.y;
            }
            break;
    }
}

void st09_gunner_fall(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            wp->anim_AC   = 0x11;
            ext->u_4.h[0] = 10;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
            }
            else
            {
                wp->u_44.h[1] = 10 - ext->u_4.h[0];
            }
            // fall through
        case 2:
            Obj_pos_set(wp, 0, wp->u_44.h[1] << 7, 0);
            if (!(Scr_collision_check(wp) & 0x1000))
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x12;
            ext->u_4.h[0] = 3;
            // fall through
        case 3:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 4;
            wp->u_64.h[1] =
                Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x800) / 3;
            ext->u_4.h[0] = 3;
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &ext->u_58.obj->position,
                                                    wp->rotation.y, STCOM_ABS(wp->u_64.h[1]))) &
                             0xFFF;
            break;
    }
}

#define STAGE_ABS(x) ((x) < 0 ? -(x) : (x))
void st09_gunner_back_off(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->anim_AC      = 0x13;
            wp->ext.u_4.h[0] = 13;
            wp->ext.power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC   = 0;
                ext->u_4.h[0] = 6;
            }
            else
            {
                Obj_pos_set(wp, -0xF0, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st09_gunner_leap(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            if (ext->flags_0 & 8)
            {
                wp->anim_AC   = 0x18;
                wp->u_48.h[0] = -0x1C;
            }
            else
            {
                wp->anim_AC   = 0x14;
                wp->u_48.h[0] = 0x1C;
            }
            ext->u_4.h[0] = 5;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                wp->anim_AC++;
                ext->u_4.h[0] = 10;
                Sound_call2(0xB7, &wp->position);
            }
            else
            {
                Obj_pos_set(wp, 0x200, 0, 0);
                Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
            }
            break;
        case 2:
            ext->u_4.h[0]--;
            wp->u_44.h[1] = (5 - ext->u_4.h[0]) << 2;
            Obj_pos_set(wp, 0, wp->u_44.h[1] << 4, wp->u_48.h[0] << 4);
            if (Scr_collision_check(wp) & 0x1000)
            {
                Sound_call2(0xB8, &wp->position);
                if ((ext->flags_0 & 0x200) &&
                    Angle_ck(&wp->position_fixed, (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x18,
                             &ext->u_58.obj->position_fixed.v, ext->u_58.obj->rotation.y, 0x300))
                {
                    ext->flags_0 &= ~0x200;
                    ext->piece_54 = (STAGE_PIECE *)Open_SHL_WORK();
                    if (ext->piece_54 != NULL)
                    {
                        ext->piece_54->flags_0        = 1;
                        ext->piece_54->kind_2         = 9;
                        ext->piece_54->variant_3      = 0;
                        ext->piece_54->position       = wp->position;
                        ext->piece_54->position_fixed = wp->position_fixed;
                        Obj_pos_move(&ext->piece_54->position, &ext->piece_54->position_fixed,
                                     (wp->rotation.y + ext->u_3C.h[0]) & 0xFFF, 0x6E0, -0xD00, 0);
                        ext->piece_54->angle_64 = wp->rotation.y;
                        ext->obj_40->u_E.b.byte_F |= 1;
                        ext->u_44.fx[0]->routine_1 = 0;
                        ext->u_44.fx[1]->routine_1 = 0;
                    }
                }
                wp->routine_2 = 3;
                wp->anim_AC++;
                ext->u_4.h[0] = 4;
            }
            break;
        case 3:
            if (--ext->u_4.h[0] < 0 && (ext->flags_0 & 0x40))
            {
                wp->routine_2 = 4;
                ext->u_4.h[0] = 15;
            }
            // fall through
        case 4:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
                if (ext->flags_0 & 0x40)
                {
                    if (ext->flags_0 & 8)
                    {
                        wp->rotation.y += 0x400;
                    }
                    else
                    {
                        wp->rotation.y -= 0x400;
                    }
                    wp->rotation.y &= 0xFFF;
                }
                ext->flags_0 &= ~0x40;
            }
            break;
    }
}

void st09_gunner_dash(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;
    sint16 y;

    wp->ext.u_58.obj = STAGE_PL_OBJ;
    ext              = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2 = 1;
            if (wp->ext.flags_0 & 8)
            {
                wp->anim_AC = 0x1B;
            }
            else
            {
                wp->anim_AC = 0x17;
            }
            ext->u_4.h[0] = 6;
            ext->power_8  = 0;
            // fall through
        case 1:
            if (--ext->u_4.h[0] < 0)
            {
                wp->routine_2 = 2;
                ext->u_4.h[0] = 4;
            }
            else
            {
                Obj_pos_set(wp, 0x180, 0, 0);
                ext->u_5C.w          = Scr_collision_check(wp);
                y                    = Scr_height_check(wp);
                wp->position.y       = y;
                wp->position_fixed.y = y << 16;
                if (STCOM_ABS(wp->position.y - wp->position_prev.y) > 0x20)
                {
                    wp->routine_1             = 10;
                    *(uint16 *)&wp->routine_2 = 0;
                    wp->position.y            = wp->position_prev.y;
                    wp->position_fixed.y      = wp->position_fixed_prev.y;
                }
                else if (ext->u_5C.w & 0xF00)
                {
                    wp->routine_1             = 11;
                    *(uint16 *)&wp->routine_2 = 0;
                }
                break;
            }
            // fall through
        case 2:
            if (--ext->u_4.h[0] >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->u_64.h[1] =
                Muku(&wp->position, &ext->u_58.obj->position, wp->rotation.y, 0x800) / 3;
            ext->u_4.h[0] = 3;
            // fall through
        case 3:
            if (--ext->u_4.h[0] < 0)
            {
                ext->flags_0 |= 1;
            }
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &ext->u_58.obj->position,
                                                    wp->rotation.y, STCOM_ABS(wp->u_64.h[1]))) &
                             0xFFF;
            break;
    }
}

sint32 st09_gunner_pick_attack(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext            = &wp->ext;
    wp->u_64.h[0]  = 0;
    wp->ext.u_4C.i = 0;
    while (1)
    {
        wp->u_64.h[0] += st09_gunner_attack_rate_tbl[ext->u_4C.i];
        if ((ext->u_2.h & 0xF) < wp->u_64.h[0])
        {
            break;
        }
        if (++ext->u_4C.i >= 2)
        {
            break;
        }
    }
    return ext->u_4C.i;
}

sint32 st09_gunner_damage(ST09_VIEW *wp)
{
    STAGE_ACTOR_EXT *ext;

    ext = &wp->ext;
    if ((wp->ext.u_4C.i = wp->ext.hit_14 & 0xFFFFFF) != 0)
    {
        if (wp->ext.hit_14 & 0x38000000)
        {
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= wp->ext.u_4C.i;
            if (wp->life_6E <= 0)
            {
                wp->ext.flags_0 = (wp->ext.flags_0 & ~2) | 0x820;
                wp->ext.u_4C.i  = Em_param_tbl[wp->kind_2]->limit_9;
            }
            if (wp->ext.flags_0 & 0x20)
            {
                wp->ext.timer_A += wp->ext.u_4C.i;
                if ((wp->ext.hit_14 & 0x20000000) ||
                    wp->ext.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA2, &wp->position);
                    if (wp->ext.from_1C.pad & 1)
                    {
                        wp->u_64.h[0] = Calc_degree2(&wp->position, &wp->ext.from_1C);
                        if (((wp->rotation.y - wp->u_64.h[0] + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->routine_1  = 6;
                            wp->rotation.y = wp->u_64.h[0];
                        }
                        else
                        {
                            wp->routine_1  = 7;
                            wp->rotation.y = (wp->u_64.h[0] + 0x800) & 0xFFF;
                        }
                    }
                    else
                    {
                        wp->u_64.h[0] = Calc_degree2(&st09_gunner_damage_origin, &wp->ext.from_1C);
                        if (((wp->u_64.h[0] - wp->rotation.y + 0x400) & 0xFFF) < 0x800)
                        {
                            wp->routine_1  = 7;
                            wp->rotation.y = wp->u_64.h[0];
                        }
                        else
                        {
                            wp->routine_1  = 6;
                            wp->rotation.y = (wp->u_64.h[0] + 0x800) & 0xFFF;
                        }
                    }
                    *(uint16 *)&wp->routine_2 = 0;
                    ext->timer_A              = 0;
                }
                else
                {
                    Sound_call2(0xA0, &wp->position);
                }
            }
            else if ((wp->ext.hit_14 & 0x20000000) ||
                     wp->ext.timer_A >= Em_param_tbl[wp->kind_2]->limit_9)
            {
                Sound_call2(0xA2, &wp->position);
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
            }
            wp->u_15C.h[1] = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}
