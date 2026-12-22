#include "common.h"
#include "st03.h"

void st03_obj_end(sint8 index)
{
    STAGE_SPAWNED *obj;

    if (stcom36_obj_bits & (0x80000000 >> index))
    {
        obj = stcom36_E2_0000[index];
        switch (Obj_id_class(obj->index_1))
        {
            case 0x20:
                obj->routine_0 = 2;
                STAGE_SPAWNED_TABLE_3C0[obj->kind_2][obj->handler_4](obj);
                break;
            case 0x60:
                obj->routine_0 = 2;
                STAGE_SPAWNED_TABLE_10C[obj->kind_2](obj);
                break;
        }
        stcom36_obj_bits &= ~(0x80000000 >> index);
    }
}

void st03_event_1c_step_0(STAGE_ROOM_WORK *wp)
{
    STAGE_OBJ *obj;

    if (Player_control_off(&Player_work))
    {
        obj = Open_EM_WORK();
        if (obj != NULL)
        {
            obj->flags_0            = 1;
            obj->kind_2             = 0x24;
            obj->value_4            = 4;
            obj->position.x         = 0x1884;
            obj->position.y         = -1;
            obj->position.z         = 0x5CDF;
            obj->variant_3          = 0;
            obj->rotation.y         = 0;
            obj->u_E.b.byte_E       = 0;
            obj->position_fixed.v.x = obj->position.x << 16;
            obj->position_fixed.v.y = obj->position.y << 16;
            obj->position_fixed.v.z = obj->position.z << 16;
            wp->child_24            = (STAGE_WORK *)obj;
        }
        Pl_demo_pressed     = 0;
        Pl_demo_pad[0]      = 0;
        st03_event_1c_skip  = 0;
        STAGE_PL_BYTE(0xBD) = (STAGE_PL_BYTE(0xBD) | 0x20) & ~0x40;
        wp->routine_5       = 0;
        wp->routine_6       = 0;
        wp->routine_7       = 0;
        wp->routine_4++;
    }
}

void st03_event_1c_step_1(ST03_ROOM_WORK *wp)
{
    STAGE_CAM *cam;
    ST03_PL *pl;

    cam = &Sce_camera_work;
    pl  = ST03_PL_PTR;
    switch (wp->routine_5)
    {
        case 0:
            MojiTaskExec2(0, 0x6D);
            wp->routine_5++;
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                wp->child_24->velocity.v.x = 0x320;
                wp->child_24->value_D      = 1;
                wp->child_24->value_E      = 2;
                if (pl->rotation.y < 0x800)
                {
                    Pl_demo_pad[0] = pl->pad_12A;
                }
                else
                {
                    Pl_demo_pad[0] = pl->pad_128;
                }
                wp->routine_5++;
            }
            break;
        case 2:
            if (wp->child_24->position.z < 0x4588)
            {
                wp->child_24->velocity.v.x = 0;
            }
            if (Pl_demo_pad[0] & pl->pad_128)
            {
                if (pl->rotation.y < 0x801)
                {
                    Pl_demo_pad[0] = 0;
                }
            }
            else if (pl->rotation.y >= 0x800)
            {
                Pl_demo_pad[0] = 0;
            }
            if (Pl_demo_pad[0] == 0 && wp->child_24->velocity.v.x == 0)
            {
                wp->child_24->value_D = 1;
                wp->child_24->value_E = 0;
                wp->routine_5++;
            }
            break;
        case 3:
            pl->routine_8 = 3;
            pl->pos_438.x = 0x1884;
            pl->pos_438.y = -1;
            pl->pos_438.z = 0x407E;
            pl->rot_440.y = 0x800;
            pl->anim_448  = 0x30;
            pl->routine_9 = 1;
            pl->rot_440.x = 0;
            pl->rot_440.z = 0;
            pl->flags_BD |= 0x10;
            pl->fixed_428.x                = pl->pos_438.x << 16;
            pl->fixed_428.y                = pl->pos_438.y << 16;
            pl->fixed_428.z                = pl->pos_438.z << 16;
            wp->child_24->value_D          = 1;
            wp->child_24->value_E          = 8;
            wp->child_24->position.z       = 0x413C;
            wp->child_24->position_fixed.z = 0x413C0000;
            Sce_camera_start(0, 0, 0);
            cam->pos_10 = 0x19A10000;
            cam->pos_14 = 0xFF740000;
            cam->pos_18 = 0x41B20000;
            cam->rot_40 = 0xA8E0000;
            cam->rot_44 = 0x400000;
            cam->rot_48 = 0;
            MojiTaskExec2(0, 0x68);
            wp->routine_5++;
            // fall through
        case 4:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() && wp->routine_4 == 1)
    {
        Moji_task_kill(0);
        st03_event_1c_skip = 1;
        wp->routine_5      = 0;
        wp->routine_4++;
    }
}

void st03_event_1c_step_2(ST03_ROOM_WORK *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (st03_event_1c_skip != 0)
            {
                ST03_PL_PTR->pos_438.x   = 0x1884;
                ST03_PL_PTR->pos_438.y   = -1;
                ST03_PL_PTR->pos_438.z   = 0x407E;
                ST03_PL_PTR->fixed_428.x = 0x18840000;
                ST03_PL_PTR->fixed_428.y = 0xFFFF0000;
                ST03_PL_PTR->fixed_428.z = 0x407E0000;
                ST03_PL_PTR->rot_440.x   = 0;
                ST03_PL_PTR->rot_440.y   = 0x800;
                ST03_PL_PTR->rot_440.z   = 0;
                ST03_PL_PTR->flags_BD |= 0x10;
                wp->child_24->position.z       = 0x413C;
                wp->child_24->position_fixed.z = 0x413C0000;
            }
            wp->child_24->timer_C   = 0x69;
            wp->child_24->value_D   = 0;
            wp->child_24->routine_0 = 0;
            wp->child_24->value_4   = 0;
            Pl_demo_pressed         = 0;
            Pl_demo_pad[0]          = 0;
            wp->routine_5++;
            break;
        case 1:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            Camera_reset();
            wp->flags_0 = 0;
            break;
    }
}

void st03_event_1c_run(STAGE_ROOM *wp)
{
    st03_event_1c_tbl[wp->routine_4](wp);
}

void st03_event_1f_step_0(ST03_ROOM_WORK *wp)
{
    ST03_ACTOR *obj;
    sint32 i;

    if (Player_control_off(&Player_work))
    {
        obj = Em_work_tbl;
        for (i = 0; i < 0x10; i++, obj++)
        {
            if (obj->flags_0 != 0 && obj->kind_2 == 9 && obj->value_4 == 2)
            {
                break;
            }
        }
        wp->child_24 = obj;
        ST03_PL_PTR->flags_BD |= 0x10;
        ST03_PL_PTR->rot_440.x   = 0;
        ST03_PL_PTR->rot_440.z   = 0;
        st03_event_1f_skip       = 0;
        ST03_PL_PTR->pos_438.x   = ST03_PL_PTR->position.x;
        ST03_PL_PTR->pos_438.y   = ST03_PL_PTR->position.y;
        ST03_PL_PTR->pos_438.z   = ST03_PL_PTR->position.z;
        ST03_PL_PTR->fixed_428.x = ST03_PL_PTR->pos_438.x << 16;
        ST03_PL_PTR->fixed_428.y = ST03_PL_PTR->pos_438.y << 16;
        ST03_PL_PTR->fixed_428.z = ST03_PL_PTR->pos_438.z << 16;
        ST03_PL_PTR->rot_440.y   = Player_work.rotation.y;
        wp->routine_5            = 0;
        wp->routine_6            = 0;
        wp->routine_7            = 0;
        wp->routine_4++;
    }
}

void st03_event_1f_step_1(ST03_ROOM_WORK *wp)
{
    ST03_PL *pl;

    pl = ST03_PL_PTR;
    switch (wp->routine_5)
    {
        case 0:
            MojiTaskExec2(0, 0x70);
            wp->child_24->value_D = 1;
            wp->child_24->value_E = 8;
            pl->pos_438.x         = -0xB12;
            pl->pos_438.y         = -1;
            pl->pos_438.z         = -0x5289;
            pl->fixed_428.x       = 0xF4EE0000;
            pl->fixed_428.y       = 0xFFFF0000;
            pl->fixed_428.z       = 0xAD770000;
            pl->rot_440.x         = 0;
            pl->flags_BD |= 0x10;
            pl->rot_440.y = Calc_degree2(&pl->pos_438, &wp->child_24->position);
            pl->rot_440.z = 0;
            Sce_camera_start(0, 0, 0);
            Sce_camera_work.pos_10 = 0xF6400000;
            Sce_camera_work.pos_14 = 0xFF7C0000;
            Sce_camera_work.pos_18 = 0xAEB90000;
            Sce_camera_work.rot_40 = 0x8000000;
            Sce_camera_work.rot_44 = 0;
            Sce_camera_work.rot_48 = 0;
            pl->flags_0 &= ~2;
            wp->routine_5++;
            break;
        case 1:
            if (!(Moji_flag & 0x8000000))
            {
                pl->flags_0 |= 2;
                wp->child_24->value_D = 1;
                // One-pass block preserves retail's register allocation and scheduling.
                do
                {
                    wp->child_24->value_E = 2;
                } while (0);
                wp->child_24->velocity.v.x = 0x320;
                Camera_work.mode_4         = 1;
                Camera_reset();
                wp->routine_5++;
            }
            break;
        case 2:
            if (wp->child_24->rotation.y == 0x800)
            {
                pl->flags_BD |= 0x10;
                pl->rot_440.y = Calc_degree2(&pl->position, &wp->child_24->position);
                if (wp->child_24->position.z >= -0x3B23)
                {
                    wp->child_24->rotation.y = 0xC00;
                }
            }
            else if (wp->child_24->position.x >= 0x12D)
            {
                Close_EM_WORK(wp->child_24);
            }
            if (wp->child_24->flags_0 == 0)
            {
                wp->routine_5 = 0;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() && wp->routine_4 == 1)
    {
        st03_event_1f_skip = 1;
        Moji_task_kill(0);
        wp->routine_5 = 0;
        wp->routine_4++;
    }
}

void st03_event_1f_step_2(STAGE_ROOM_WORK *wp)
{
    ST03_PL *pl;

    pl = (ST03_PL *)&Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (st03_event_1f_skip != 0)
            {
                pl->pos_438.x   = -0xB12;
                pl->pos_438.y   = -1;
                pl->pos_438.z   = -0x5289;
                pl->fixed_428.x = 0xF4EE0000;
                pl->fixed_428.y = 0xFFFF0000;
                pl->fixed_428.z = 0xAD770000;
                pl->rot_440.x   = 0;
                pl->rot_440.y   = 0x800;
                pl->rot_440.z   = 0;
                pl->flags_0 |= 2;
                STAGE_PL_BYTE(0xBD) |= 0x10;
                Close_EM_WORK(wp->child_24);
                Camera_work.mode_4 = 1;
                Camera_reset();
            }
            wp->routine_5++;
            break;
        case 1:
            Player_control_on(pl);
            Sce_no_advance();
            wp->flags_0 = 0;
            break;
    }
}

void st03_event_1f_run(STAGE_ROOM *wp)
{
    st03_event_1f_tbl[wp->routine_4](wp);
}

void st03_script_nop_48d8(void)
{
}

void st03_event_60_pl_pose_0(ST03_PL *wp)
{
    STAGE_SCENE_WORK *scene;
    sint32 turn;

    scene = &Scene_work;
    switch (wp->value_D)
    {
        case 0:
            wp->pos_438.x   = 0x174B;
            wp->pos_438.y   = -1;
            wp->pos_438.z   = 0x4DA0;
            wp->rot_440.y   = 0x524;
            wp->rot_440.x   = 0;
            wp->rot_440.z   = 0;
            wp->fixed_428.x = wp->pos_438.x << 16;
            wp->fixed_428.y = wp->pos_438.y << 16;
            wp->fixed_428.z = wp->pos_438.z << 16;
            wp->value_D++;
            // fall through
        case 1:
            wp->anim_448   = 0x30;
            wp->target_184 = NULL;
            wp->value_D++;
            break;
        case 2:
            if (scene->u_8.b.sub_no == 3)
            {
                wp->value_D++;
            }
            break;
        case 3:
        {
            // Initialized here, not at the top: retail copies it in this case only.
            STCOM_SVECTOR target = {0x1637, -1, 0x4E3A, 0};

            turn          = Muku(&wp->position, &target, wp->rotation.y, 0x40);
            wp->rot_440.y = (wp->rot_440.y + turn) & 0xFFF;
            if ((sint16)turn == 0)
            {
                wp->anim_448 = 0xC;
                wp->timer_E  = 0xA;
                wp->value_D++;
            }
            break;
        }
        case 4:
            if (--wp->timer_E == 0)
            {
                wp->value_D++;
            }
            break;
        case 5:
            Pl_pos_set(wp, 0x50, 0, 0);
            break;
    }
}

void st03_event_60_pl_update(ST03_PL *wp)
{
    st03_event_60_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st03_event_60_step_0(STAGE_ROOM *wp)
{
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st03_event_60_camera;
    wp->script_A4          = st03_event_60_script;
    STAGE_PL.routine_0     = 3;
    STAGE_PL.routine_1     = 0;
    STAGE_PL.value_C       = 0;
}

void st03_event_step_call_4b40(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

void st03_event_60_run(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                st03_event_60_step_0((STAGE_ROOM *)wp);
                wp->routine_4++;
            }
            break;
        case 1:
            if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                wp->routine_4++;
            }
            if (Sce_skip_check())
            {
                wp->routine_4 = 0xA;
            }
            // fall through
        case 2:
            st03_event_step_call_4b40(wp);
            st03_event_60_pl_update(ST03_PL_PTR);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 2)
            {
                wp->routine_4 = 0xB;
            }
            break;
        case 0xA:
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            ((ST03_ACTOR *)wp->child_24)->flags_6 &= ~1;
            wp->routine_4++;
            break;
        case 0xB:
            Player_control_on(&Player_work);
            Game_work.mode_request = 1;
            wp->flags_0            = 0;
            Sce_flag_on(0x45);
            break;
    }
}

void st03_script_nop_4cfc(void)
{
}

void st03_event_61_pl_pose_0(ST03_PL *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    switch (wp->value_D)
    {
        case 0:
            wp->pos_438.x   = 0x16F7;
            wp->pos_438.y   = -1;
            wp->pos_438.z   = 0x4E9A;
            wp->rot_440.y   = 0xC1C;
            wp->anim_448    = 0x30;
            wp->rot_440.x   = 0;
            wp->rot_440.z   = 0;
            wp->target_184  = NULL;
            wp->fixed_428.x = wp->pos_438.x << 16;
            wp->fixed_428.y = wp->pos_438.y << 16;
            wp->fixed_428.z = wp->pos_438.z << 16;
            wp->value_D++;
            break;
        case 1:
            wp->rot_440.y =
                (wp->rot_440.y + Muku(&wp->position, &((STAGE_OBJ *)STAGE_SCENE_OBJ(1))->position,
                                      wp->rotation.y, 0x800)) &
                0xFFF;
            wp->value_D++;
            // fall through
        case 2:
            if (scene->u_8.b.sub_no == 1)
            {
                MojiTaskExec2(0, 0xB3);
                wp->value_D++;
            }
            break;
        case 4:
            if (scene->u_8.b.sub_no == 5)
            {
                wp->rot_440.y = (wp->rot_440.y + Muku(&wp->position,
                                                      &((STAGE_OBJ *)STAGE_SCENE_OBJ(0))->position,
                                                      wp->rotation.y, 0x800)) &
                                0xFFF;
                wp->value_D++;
            }
            break;
        case 5:
            if (scene->u_8.b.sub_no == 6)
            {
                MojiTaskExec2(0, 0xB8);
                wp->value_D++;
            }
            break;
        case 3:
        case 6:
            if (!(Moji_flag & 0x8000000))
            {
                wp->value_D++;
                Sce_script_next();
            }
            break;
    }
}

void st03_event_61_pl_update(ST03_PL *wp)
{
    st03_event_61_pl_pose_tbl[wp->routine_C](wp);
    Obj_pos_adj_round(&wp->fixed_428, &wp->pos_438);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

void st03_event_61_step_0(STAGE_ROOM *wp)
{
    STAGE_OBJ *slot;
    Sce_camera_start(0, 0, 0);
    Sce_camera_work.cmd_C0 = st03_event_61_camera;
    wp->script_A4          = st03_event_61_script;
    slot                   = Sce_slot_open(&st03_event_61_slots[0]);
    slot->flags_6 &= ~0x20;
    Sce_slot_open(&st03_event_61_slots[1]);
    STAGE_PL.routine_0 = 3;
    STAGE_PL.routine_1 = 0;
    STAGE_PL.value_C   = 0;
}

void st03_event_step_call_4fb4(STAGE_ROOM_WORK *wp)
{
    if (wp->cut_no_8 != 0xFF)
    {
        wp->script_A4[1](wp);
    }
}

// `child` also carries child_28 to Close_EM_WORK: reusing the local gives retail's registers.
void st03_event_61_run(STAGE_ROOM_WORK *wp)
{
    STAGE_WORK *child;

    switch (wp->routine_4)
    {
        case 0:
            if (Player_control_off(&Player_work))
            {
                st03_event_61_step_0((STAGE_ROOM *)wp);
                Sce_camera_script_exec();
                wp->routine_4++;
            }
            break;
        case 1:
            if (*(uint8 *)wp->script_A4 == 0xFF)
            {
                wp->routine_4++;
            }
            if (Sce_skip_check())
            {
                wp->routine_4 = 0xA;
            }
            // fall through
        case 2:
            st03_event_step_call_4fb4(wp);
            st03_event_61_pl_update(ST03_PL_PTR);
            Sce_camera_script_exec();
            Sce_script_update();
            if (wp->routine_4 == 2)
            {
                wp->routine_4 = 0xB;
            }
            break;
        case 0xA:
            Moji_task_kill(0);
            Cd_subcmd(0, 1, 0);
            Camera_work.mode_4 = 1;
            Camera_reset();
            child = wp->child_28;
            Close_EM_WORK(child);
            child            = wp->child_24;
            child->routine_0 = 8;
            Sce_flag_on(0x52A);
            wp->routine_4++;
            break;
        case 0xB:
            Player_control_on(&Player_work);
            Camera_work.mode_4 = 1;
            Camera_return_set2();
            wp->flags_0 = 0;
            break;
    }
}

// An enemy (EM slot) that carries a bomb (SHL kind 6) above its head: it wanders, turns away
// from the player while unarmed, closes in and throws the bomb or leaps at the player, and can
// hide in the ground and pop up to throw (actions in st03_bomber_action_tbl). Built like
// stcom15's enemy (same work slot); in room 5 it runs another object's routine instead.
void st03_bomber_move(STAGE_STCOM15_WORK_348 *wp)
{
    STAGE_STCOM15_CTL *ctl;
    if (STCOM_STAGE_ROOM == 5)
    {
        func_8010D400((ST03_ACTOR *)wp);
        return;
    }
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.rand_2          = rand();
    st03_bomber_tbl[wp->routine_0](wp);
    ctl = &wp->ctl;
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
    if ((wp->flags_0 & 2) && !(ctl->flags_0 & 0x20))
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if ((wp->flags_0 & 1) && (ctl->flags_0 & 2))
    {
        ctl->pos_C = wp->position;
        ctl->pos_C.y -= 0x28;
        Set_Atari(&ctl->pos_C, 0x28, 0, 0x8000, wp->work_id_1, &ctl->hit_14,
                  ctl->power_8 | 0x4000000,
                  0x800000, 0x80);
    }
    ctl->hit_14 = 0;
}

void st03_bomber_init(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint16 life;

    ctl = &wp->ctl;
    wp->flags_0 |= 2;
    if ((wp->variant_3 & 0xF0) != 0x50)
    {
        wp->rotation.x = 0;
        wp->rotation.z = 0;
        wp->rotation.y = (wp->timer_C << 9) & 0xE00;
    }
    *(uint32 *)&wp->turn_64 = 0;
    wp->timer_C &= 0xF0;
    Model_work_init(wp, NULL);
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    ctl->flags_0             = 0xE;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->power_8 = 0;
    ctl->hit_14              = 0;
    ctl->value_18            = 0;
    Search_Player_Init(ctl->track_24, 0, -0x60);
    ctl->range_34    = 0x7FFFFFFF;
    life             = Em_param_tbl[wp->kind_2]->life_8;
    wp->box_78       = 0;
    wp->life_6E      = life;
    wp->life_max_B0  = life;
    wp->life_prev_B2 = life;
    if ((wp->variant_3 & 0xF0) != 0x50)
    {
        wp->position.y       = Scr_height_check(wp);
        wp->position_fixed.y = wp->position.y << 16;
    }
    wp->routine_0 = 1;
    switch (wp->variant_3 & 0xF0)
    {
        case 0:
            wp->routine_1 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 0x10:
            wp->routine_1 = 0xE;
            EM_Char_Set(wp, 1, 0);
            break;
        case 0x20:
            wp->routine_1 = 0xD;
            EM_Char_Set(wp, 0xC, 0);
            break;
        case 0x30:
            wp->routine_1 = 0x10;
            wp->flags_0 &= ~2;
            ctl->flags_0 = (ctl->flags_0 & ~6) | 0x20;
            EM_Char_Set(wp, 0xA, 0);
            break;
        case 0x40:
            wp->routine_1 = 0xF;
            wp->value_D   = 0;
            wp->flags_0 &= ~2;
            ctl->flags_0 = (ctl->flags_0 & ~6) | 0x20;
            EM_Char_Set(wp, 0, 0);
            break;
        case 0x50:
            wp->routine_1 = 0xB;
            EM_Char_Set(wp, 0x25, 0);
            break;
    }
    *(uint16 *)&wp->routine_2 = 0;
    wp->variant_3 &= 0xF;
    if (wp->timer_C != 0)
    {
        ctl->other_38 = (ST03_HELD *)Open_SHL_WORK();
        if (ctl->other_38 != NULL)
        {
            ctl->other_38->flags_0          = 1;
            ctl->other_38->kind_2           = 6;
            ctl->other_38->variant_3        = 0x80;
            ctl->other_38->position.x       = wp->position.x;
            ctl->other_38->position.y       = wp->position.y - 0x64;
            ctl->other_38->position.z       = wp->position.z;
            ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
            ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
            ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
            ctl->other_38->routine_0        = 4;
            ctl->other_38->value_9C         = 0x20;
            ctl->other_38->value_A0         = 0x10;
        }
    }
    wp->scale.v.pad = 0x4210;
}

void st03_bomber_main(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    if (ctl->flags_0 & 4)
    {
        st03_bomber_damage(wp);
    }
    st03_bomber_action_tbl[wp->routine_1](wp);
    if (ctl->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 8:
                Close_EM_WORK(wp);
                break;
            case 5:
            case 6:
            case 7:
                if (wp->variant_3 < 2 && wp->timer_C == 0)
                {
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->routine_1 = 2;
                }
                break;
            case 9:
            case 10:
            case 11:
                if (wp->life_6E > 0)
                {
                    wp->spin_66   = 0x80;
                    wp->routine_1 = 5;
                }
                else
                {
                    ctl->flags_0 &= ~4;
                    wp->routine_1 = 8;
                }
                break;
            case 13:
            case 14:
                if (wp->value_D != 0)
                {
                    wp->value_D--;
                    break;
                }
                // fall through
            default:
                if (ctl->flags_0 & 0x10)
                {
                    if (wp->variant_3 < 2 && wp->timer_C == 0)
                    {
                        wp->routine_1 = 3;
                    }
                    else
                    {
                        wp->routine_1 = 2;
                    }
                }
                else if (wp->variant_3 & 1)
                {
                    wp->routine_1 = 0;
                }
                else
                {
                    wp->routine_1 = 1;
                    st03_bomber_walk_choose(wp);
                }
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
    }
    if (wp->timer_C != 0)
    {
        ctl->other_38->position.x       = wp->position.x;
        ctl->other_38->position.y       = wp->position.y - 0x64;
        ctl->other_38->position.z       = wp->position.z;
        ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
        ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
        ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
    }
    if (ctl->timer_A != 0)
    {
        ctl->timer_A--;
    }
}

void st03_bomber_close(ST03_OBJ *wp)
{
    if (wp->u_C.b.byte_C != 0)
    {
        wp->value_380->routine_0 = 0;
    }
    Close_EM_WORK(wp);
}

void st03_bomber_dying(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    ST03_SPARK *ep;
    sint16 i;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->ctl.timer_4 = 0x40;
            wp->accel_4C.y  = 0x40;
            wp->ctl.blink_6 = 0;
            wp->timer_C     = 0;
            wp->anim_AC     = 0;
            wp->accel_4C.x  = 0x30;
            wp->ctl.flags_0 &= ~2;
            for (i = 0; i < 6; i++)
            {
                ep = Open_EFFECT_WORK();
                if (ep == NULL)
                {
                    break;
                }
                ep->flags_0 = 3;
                ep->kind_2  = 0x83;
                ep->x_1C    = wp->joint_180[i].x;
                ep->y_1E    = wp->joint_180[i].y;
                ep->z_20    = wp->joint_180[i].z;
            }
            wp->value_FB  = -1;
            wp->value_103 = -1;
            wp->value_107 = -1;
            wp->hide_10B  = -1;
            wp->hide_10F  = -1;
            Obj_item_drop(wp, wp->joint_180);
            // fall through
        case 1:
            t            = (uint16)ctl->timer_4 - 1;
            ctl->timer_4 = t;
            if ((sint16)t <= 0)
            {
                wp->routine_2 = 2;
            }
            else
            {
                wp->velocity.v.y = ((uint16)wp->accel_4C.x - t) * 2;
            }
            // fall through
        case 2:
            wp->flags_0 |= 2;
            ctl->blink_6 = (ctl->blink_6 + 1) & 3;
            if (wp->life_6E <= 0 && ctl->blink_6 == 0)
            {
                wp->flags_0 &= ~2;
            }
            Obj_pos_set(wp, 0, wp->velocity.v.y << 4, 0);
            wp->position.y -= 0x34;
            wp->position_fixed.y = wp->position.y << 16;
            if (Scr_collision_check(wp) & 0x1000)
            {
                if (++wp->routine_3 == 3)
                {
                    ctl->timer_4  = 0x16;
                    wp->routine_2 = 3;
                }
                else
                {
                    wp->routine_2 = 1;
                    wp->flags_0 |= 2;
                    wp->accel_4C.x >>= 1;
                    wp->accel_4C.y >>= 1;
                    ctl->timer_4 = wp->accel_4C.y;
                }
            }
            wp->position.y += 0x34;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 3:
            wp->flags_0 ^= 2;
            if (--wp->ctl.timer_4 < 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

void st03_bomber_wait(STAGE_ACTOR *wp)
{
    STAGE_ACTOR_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 120;
            wp->routine_2   = 1;
            wp->anim_AC     = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st03_bomber_walk(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.timer_4 = 0x5A;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                break;
            }
            wp->rotation.y = (wp->rotation.y + wp->spin_66) & 0xFFF;
            Obj_pos_set(wp, 0x30, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st03_bomber_dash(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0xA;
            wp->ctl.timer_4 = 0xF;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                break;
            }
            Obj_pos_set(wp, 0x80, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st03_bomber_approach(ST03_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST03_ACTOR_CTL *ctl;
    sint16 turn;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->velocity.v.x = 8;
            wp->spin_66      = 0x10;
            if (wp->timer_C != 0)
            {
                ctl->range_34 = 0x80000;
                wp->anim_AC   = 9;
            }
            else
            {
                ctl->range_34 = 0x8000;
                wp->anim_AC   = 2;
            }
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                ctl->flags_0 |= 1;
                break;
            }
            if (Angle_range_check(&pl->position_fixed, pl->rotation.y, 0x800, &wp->position_fixed,
                                  wp->rotation.y, 0x400))
            {
                wp->spin_66               = 0x80;
                wp->routine_1             = 5;
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            turn = Muku(&wp->position, &pl->position, wp->rotation.y, wp->spin_66);
            if (STCOM_ABS(turn) < 0x10 && wp->dist_80 < ctl->range_34)
            {
                if (wp->timer_C != 0)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 7;
                }
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x * 16, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            break;
    }
}

void st03_bomber_chase(ST03_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST03_ACTOR_CTL *ctl;
    sint16 turn;
    sint32 hit;

    ctl = &wp->ctl;
    pl  = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->velocity.v.x = 0xC;
            wp->spin_66      = 0x18;
            wp->anim_AC      = 9;
            if (wp->timer_C != 0)
            {
                ctl->range_34 = 0x80000;
            }
            else
            {
                ctl->range_34 = 0x8000;
            }
            // fall through
        case 1:
            if (!(ctl->flags_0 & 0x10))
            {
                ctl->flags_0 |= 1;
                break;
            }
            turn = Muku(&wp->position, &pl->position, wp->rotation.y, wp->spin_66);
            turn = STCOM_ABS(turn);
            if (turn < 0x10 && wp->dist_80 < ctl->range_34)
            {
                if (wp->timer_C != 0)
                {
                    wp->routine_1 = 6;
                }
                else
                {
                    wp->routine_1 = 7;
                }
                *(uint16 *)&wp->routine_2 = 0;
                wp->anim_AC               = wp->anim_prev_AD;
                break;
            }
            wp->rotation.y =
                (wp->rotation.y + Muku(&pl->position, &wp->position, wp->rotation.y, wp->spin_66)) &
                0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x << 4, 0, 0);
            hit                  = Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->routine_1             = 0xC;
                *(uint16 *)&wp->routine_2 = 0;
                wp->position              = wp->position_prev;
                wp->position_fixed        = wp->position_fixed_prev;
            }
            else if (hit & 0xF00)
            {
                wp->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
            }
            else if (!(ctl->random_2 & 0x1FF))
            {
                wp->routine_1             = 0xA;
                *(uint16 *)&wp->routine_2 = 0;
            }
            break;
    }
}

void st03_bomber_spin(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 1;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            else
            {
                wp->rotation.y = (wp->rotation.y + wp->spin_66) & 0xFFF;
            }
            break;
    }
}

void st03_bomber_turn(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 turn;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC     = 1;
            wp->routine_2   = 1;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (wp->variant_3 < 2 && wp->timer_C == 0)
            {
                turn = Muku(&Player_work.position, &wp->position, wp->rotation.y, wp->spin_66);
            }
            else
            {
                turn = Muku(&wp->position, &Player_work.position, wp->rotation.y, wp->spin_66);
            }
            if ((sint16)turn == 0)
            {
                ctl->flags_0 |= 1;
            }
            else
            {
                wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            }
            break;
    }
}

void st03_bomber_throw(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 15;
            wp->anim_AC     = 0x30;
            wp->routine_2   = 1;
            wp->ctl.power_8 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->other_38->routine_0 = 0;
            ctl->other_38->turn_64   = wp->rotation.y;
            ctl->other_38->value_9C  = 0x20;
            ctl->other_38->value_A0  = 0x10;
            wp->timer_C              = 0;
            ctl->timer_4             = 8;
            wp->routine_2            = 2;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st03_bomber_leap(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;

    ctl = &wp->ctl;
    if (wp->ctl.hit_14 & 0x2000000)
    {
        wp->ctl.power_8 = 0;
    }
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4  = 0xF;
            wp->anim_AC   = 0x15;
            wp->routine_2 = 1;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2    = 2;
            wp->anim_AC      = 0x18;
            wp->velocity.v.x = 0xF;
            ctl->timer_4     = 0xF;
            ctl->power_8     = Em_param_tbl[wp->kind_2]->power_A;
            // fall through
        case 2:
            ctl->timer_4--;
            if (ctl->hit_14 & 0x2000000)
            {
                wp->velocity.v.x = 0;
            }
            wp->velocity.v.y = (8 - (uint16)ctl->timer_4) * 4;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if (hit & 0x1000)
                {
                    ctl->timer_4  = 0xF;
                    ctl->power_8  = 0;
                    wp->anim_AC   = 0x17;
                    wp->routine_2 = 3;
                }
            }
            break;
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 4;
                ctl->timer_4  = 0x12;
                wp->anim_AC   = 0x23;
            }
            else if (wp->velocity.v.x != 0)
            {
                wp->velocity.v.x--;
            }
            Obj_pos_set(wp, wp->velocity.v.x << 4, 0, 0);
            Scr_collision_check(wp);
            wp->position.y       = Scr_height_check(wp);
            wp->position_fixed.y = wp->position.y << 16;
            if (wp->position.y - wp->position_prev.y > 0x10)
            {
                wp->position       = wp->position_prev;
                wp->position_fixed = wp->position_fixed_prev;
            }
            break;
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st03_bomber_flinch(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 10;
            wp->routine_2   = 1;
            wp->anim_AC     = 0x20;
            wp->ctl.power_8 = 0;
            wp->mesh_110    = 7;
            wp->ctl.flags_0 &= ~8;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                ctl->timer_4 = 10;
                wp->anim_AC  = 8;
                wp->mesh_110 = 6;
            }
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 9;
            }
            break;
    }
}

void st03_bomber_knock_fwd(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.power_8  = 0;
            wp->ctl.timer_4  = 4;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x21;
            wp->velocity.v.x = 0xD;
            wp->velocity.v.y = -0x18;
            wp->mesh_110     = 7;
            wp->ctl.flags_0 &= ~8;
            wp->rotation.y &= 0xFFF;
            if (wp->timer_C != 0)
            {
                wp->ctl.other_38->routine_0 = 0;
                wp->ctl.other_38->turn_64   = wp->rotation.y;
                wp->ctl.other_38->value_9C  = 0x20;
                wp->ctl.other_38->value_A0  = 0x10;
                wp->timer_C                 = 0;
            }
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                if (ctl->timer_4 < 2)
                {
                    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
                    Scr_collision_check(wp);
                }
                break;
            }
            ctl->timer_4  = 7;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x22;
            // fall through
        case 2:
            t = (uint16)ctl->timer_4;
            t--;
            ctl->timer_4     = t;
            wp->velocity.v.y = (4 - t) * 8;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if ((hit & 0x1000) && ctl->timer_4 <= 0)
                {
                    ctl->timer_4  = 0x12;
                    wp->routine_2 = 3;
                    wp->anim_AC   = 0x23;
                }
            }
            break;
        case 3:
            if (--wp->ctl.timer_4 < 0)
            {
                wp->ctl.flags_0 |= 1;
                wp->mesh_110 = 6;
                wp->ctl.flags_0 |= 8;
            }
            break;
    }
    wp->flags_0 |= 2;
    ctl->blink_6 = (ctl->blink_6 + 1) & 3;
    if (wp->life_6E <= 0 && ctl->blink_6 == 0)
    {
        wp->flags_0 &= ~2;
    }
}

void st03_bomber_knock_back(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4 = 4;
            ctl->blink_6 = 0;
            ctl->power_8 = 0;
            ctl->flags_0 &= ~8;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x25;
            wp->velocity.v.x = -0xB;
            wp->velocity.v.y = -0x18;
            wp->mesh_110     = 7;
            wp->rotation.y &= 0xFFF;
            if (wp->timer_C != 0)
            {
                ctl->other_38->routine_0 = 0;
                ctl->other_38->turn_64   = (wp->rotation.y + 0x800) & 0xFFF;
                ctl->other_38->value_9C  = 0x20;
                ctl->other_38->value_A0  = 0x10;
                wp->timer_C              = 0;
            }
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                if (ctl->timer_4 < 2)
                {
                    Obj_pos_set(wp, wp->velocity.v.x, wp->velocity.v.y, 0);
                    Scr_collision_check(wp);
                }
                break;
            }
            ctl->timer_4  = 0xB;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x26;
            // fall through
        case 2:
            t = (uint16)ctl->timer_4;
            t--;
            ctl->timer_4     = t;
            wp->velocity.v.y = (8 - t) * 8;
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if ((hit & 0x1000) && ctl->timer_4 <= 0)
                {
                    ctl->timer_4  = 0x26;
                    wp->routine_2 = 3;
                    wp->anim_AC   = 0x27;
                }
            }
            break;
        case 3:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 0x11;
            wp->routine_2 = 4;
            wp->anim_AC   = 0x28;
            // fall through
        case 4:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
                wp->mesh_110  = 6;
                ctl->flags_0 |= 8;
            }
            break;
    }
    wp->flags_0 |= 2;
    ctl->blink_6 = (ctl->blink_6 + 1) & 3;
    if (wp->life_6E <= 0 && ctl->blink_6 == 0)
    {
        wp->flags_0 &= ~2;
    }
}

void st03_bomber_fall(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 hit;
    sint32 t;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            ctl->timer_4     = 5;
            ctl->power_8     = 0;
            wp->routine_2    = 1;
            wp->anim_AC      = 0x10;
            wp->velocity.v.x = 8;
            wp->velocity.v.y = -0xE;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 0xE;
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            // fall through
        case 2:
            t            = (uint16)ctl->timer_4 - 1;
            ctl->timer_4 = t;
            if ((sint16)t < 0)
            {
                wp->routine_2    = 3;
                wp->velocity.v.x = 0;
            }
            else
            {
                wp->velocity.v.y = (7 - t) * 2;
            }
            // fall through
        case 3:
            if (wp->routine_2 == 3)
            {
                t = (uint16)ctl->timer_4;
                t--;
                ctl->timer_4     = t;
                wp->velocity.v.y = (7 - t) * 2;
            }
            Obj_pos_set(wp, wp->velocity.v.x << 4, wp->velocity.v.y << 4, 0);
            hit = Scr_collision_check(wp);
            if (hit != 0)
            {
                if (hit & 0xF00)
                {
                    wp->velocity.v.x = 0;
                }
                if (hit & 0x1000)
                {
                    if (!(ctl->random_2 & 0xF))
                    {
                        ctl->timer_4  = 0xE;
                        wp->routine_2 = 4;
                        wp->anim_AC += 3;
                        if (wp->timer_C != 0)
                        {
                            ctl->other_38->routine_0 = 0;
                            ctl->other_38->turn_64   = (wp->rotation.y + 0x800) & 0xFFF;
                            ctl->other_38->value_9C  = 0x20;
                            ctl->other_38->value_A0  = 0x10;
                            wp->timer_C              = 0;
                        }
                        wp->mesh_110 = 7;
                    }
                    else
                    {
                        ctl->timer_4  = 7;
                        wp->routine_2 = 5;
                        wp->anim_AC += 2;
                    }
                }
            }
            break;
        case 4:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->mesh_110  = 6;
            ctl->timer_4  = 0x26;
            wp->routine_2 = 5;
            wp->anim_AC   = 0x28;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
}

void st03_bomber_idle(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 14;
            wp->routine_2   = 1;
            wp->ctl.power_8 = 0;
            wp->anim_AC     = 0xC;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = (ctl->random_2 & 0x1F) + 8;
            wp->routine_2 = 2;
            wp->anim_AC   = 0xD;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            ctl->timer_4  = 7;
            wp->routine_2 = 3;
            wp->anim_AC   = 0xE;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
    if (ctl->flags_0 & 0x10)
    {
        wp->value_D = 0;
        ctl->flags_0 |= 1;
    }
}

void st03_bomber_hidden(uint8 *arg0)
{
    *arg0 &= 0xFD;
}

void st03_bomber_pop(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            break;
        case 1:
            wp->routine_2 = 2;
            wp->anim_AC   = 0x11;
            wp->flags_0 |= 2;
            ctl->timer_4 = 8;
            ctl->power_8 = 0;
            wp->hide_10B = -1;
            wp->hide_10F = -1;
            // fall through
        case 2:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 3;
                wp->anim_AC   = 0xA;
            }
            else
            {
                wp->position.y -= 4;
            }
            break;
        case 3:
            break;
        case 4:
            wp->routine_2 = 5;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 5:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_2 = 6;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
            }
            break;
    }
}

void st03_bomber_pop_throw(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->value_D      = 0;
            wp->ctl.other_38 = (ST03_HELD *)Open_SHL_WORK();
            if (wp->ctl.other_38 == NULL)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                break;
            }
            wp->ctl.other_38->flags_0   = 1;
            wp->ctl.other_38->routine_0 = 4;
            wp->ctl.other_38->kind_2    = 6;
            wp->ctl.other_38->variant_3 = 0x80;
            wp->anim_AC                 = 0x30;
            wp->ctl.timer_4             = 0xF;
            wp->routine_2               = 1;
            wp->ctl.power_8             = 0;
            wp->hide_10B                = -1;
            wp->hide_10F                = -1;
            wp->flags_0 |= 2;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &Player_work.position,
                                                        wp->rotation.y, 0x40)) &
                                 0xFFF;
                wp->position.y -= 4;
                wp->position_fixed.y            = wp->position.y << 16;
                ctl->other_38->position.x       = wp->position.x;
                ctl->other_38->position.y       = wp->position.y - 0x64;
                ctl->other_38->position.z       = wp->position.z;
                ctl->other_38->position_fixed.x = ctl->other_38->position.x << 16;
                ctl->other_38->position_fixed.y = ctl->other_38->position.y << 16;
                ctl->other_38->position_fixed.z = ctl->other_38->position.z << 16;
                break;
            }
            ctl->other_38->routine_0 = 0;
            ctl->other_38->turn_64   = wp->rotation.y;
            ctl->other_38->value_9C  = 0x18;
            ctl->other_38->value_A0  = 8;
            wp->timer_C              = 0;
            ctl->timer_4             = 8;
            wp->routine_2            = 2;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
                wp->position_fixed.y = wp->position.y << 16;
            }
            break;
    }
}

void st03_bomber_pop_pass(ST03_ACTOR *wp)
{
    ST03_ACTOR *held;
    ST03_ACTOR_CTL *ctl;

    held = st03_bomber_held;
    ctl  = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2   = 1;
            wp->anim_AC     = 0x30;
            wp->hide_10B    = -1;
            wp->hide_10F    = -1;
            wp->ctl.timer_4 = 0xF;
            wp->value_D     = 0;
            wp->ctl.power_8 = 0;
            wp->flags_0 |= 2;
            held->routine_1             = 5;
            *(uint16 *)&held->routine_2 = 0;
            // fall through
        case 1:
            if (--ctl->timer_4 >= 0)
            {
                wp->rotation.y =
                    (wp->rotation.y + Muku(&wp->position, &Mixer_ptr[wp->value_E]->position,
                                           wp->rotation.y, 0x40)) &
                    0xFFF;
                wp->position.y -= 4;
                wp->position_fixed.y   = wp->position.y << 16;
                held->position.x       = wp->position.x;
                held->position.y       = wp->position.y - 0x50;
                held->position.z       = wp->position.z;
                held->position_fixed.x = held->position.x << 16;
                held->position_fixed.y = held->position.y << 16;
                held->position_fixed.z = held->position.z << 16;
                held->rotation.y       = wp->rotation.y;
                break;
            }
            wp->routine_2                       = 2;
            wp->timer_C                         = 0;
            ctl->timer_4                        = 8;
            held->routine_1                     = 2;
            *(uint16 *)&held->routine_2         = 0;
            Mixer_ptr[wp->value_E]->view_pos_C4 = Mixer_ptr[wp->value_E]->joint_180[0];
            Mixer_ptr[wp->value_E]->view_pos_C4.y -= 0x140;
            Obj_arc_vel_set_std(held, Mixer_ptr[wp->value_E], 0x18, 0);
            Mixer_ptr[Mixer_ptr[wp->value_E]->value_D]->value_F &= ~0x40;
            // fall through
        case 2:
            if (--ctl->timer_4 >= 0)
            {
                break;
            }
            wp->routine_2 = 3;
            wp->anim_AC   = 0x11;
            ctl->timer_4  = 8;
            // fall through
        case 3:
            if (--ctl->timer_4 < 0)
            {
                wp->routine_1             = 0xF;
                *(uint16 *)&wp->routine_2 = 0;
                wp->value_D               = 1;
                wp->flags_0 &= ~2;
            }
            else
            {
                wp->position.y += 8;
                wp->position_fixed.y = wp->position.y << 16;
            }
            break;
    }
}

sint32 st03_bomber_walk_choose(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    uint8 *tbl;
    sint16 sum;
    sint16 i;

    ctl = &wp->ctl;
    tbl = st03_bomber_walk_odds_tbl;
    if (wp->variant_3 & 1)
    {
        tbl = st03_bomber_stay_odds_tbl;
    }
    sum = 0;
    for (i = 0; i < 6; i++)
    {
        sum += *tbl;
        if ((wp->ctl.random_2 & 0xF) < sum)
        {
            break;
        }
        tbl++;
    }
    switch (i)
    {
        case 0:
            wp->spin_66 = 0;
            break;
        case 1:
            wp->spin_66 = 6;
            break;
        case 2:
            wp->spin_66 = -6;
            break;
        case 3:
            wp->routine_1             = 4;
            wp->spin_66               = 0x10;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->timer_4              = 0x40;
            break;
        case 4:
            wp->routine_1             = 4;
            wp->spin_66               = -0x10;
            *(uint16 *)&wp->routine_2 = 0;
            ctl->timer_4              = 0x40;
            break;
        default:
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            break;
    }
    return 1;
}

sint32 st03_bomber_damage(ST03_ACTOR *wp)
{
    STCOM_SVECTOR origin = {0, 0, 0, 0};
    ST03_ACTOR_CTL *ctl;
    uint32 damage;
    sint16 turn;

    damage = wp->ctl.hit_14 & 0xFFFFFF;
    ctl    = &wp->ctl;
    if (damage == 0)
    {
        return 1;
    }
    if (!(wp->ctl.hit_14 & 0x38000000))
    {
        return 1;
    }
    if (wp->life_6E <= 0)
    {
        wp->ctl.flags_0 = (wp->ctl.flags_0 & ~4) | 8;
        damage          = Em_param_tbl[wp->kind_2]->limit_9;
    }
    if (wp->ctl.flags_0 & 8)
    {
        wp->ctl.timer_A += damage;
        if ((wp->ctl.hit_14 & 0x20000000) || wp->ctl.timer_A >= Em_param_tbl[wp->kind_2]->limit_9 ||
            wp->position.y != Scr_height_check(wp))
        {
            if (ctl->from_1C.pad & 1)
            {
                turn = Calc_degree2(&wp->position, &ctl->from_1C);
                if (((wp->rotation.y - turn + 0x400) & 0xFFF) < 0x800)
                {
                    wp->routine_1  = 0xB;
                    wp->rotation.y = turn;
                }
                else
                {
                    wp->routine_1  = 0xA;
                    wp->rotation.y = (turn + 0x800) & 0xFFF;
                }
            }
            else
            {
                turn = Calc_degree2(&origin, &ctl->from_1C);
                if (((turn - wp->rotation.y + 0x400) & 0xFFF) < 0x800)
                {
                    wp->routine_1  = 0xA;
                    wp->rotation.y = turn;
                }
                else
                {
                    wp->routine_1  = 0xB;
                    wp->rotation.y = (turn + 0x800) & 0xFFF;
                }
            }
            ctl->timer_A = 0;
        }
        else
        {
            wp->routine_1 = 9;
        }
        *(uint16 *)&wp->routine_2 = 0;
    }
    wp->scale.v.pad = 0x7FFF;
    return 1;
}
