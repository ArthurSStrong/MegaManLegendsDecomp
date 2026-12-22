#include "common.h"
#include "sup.h"

void sup_init(void)
{
    Mem_clear((void *)0x801EF000, (void *)0x801EFFFC);
    Mem_clear(&sup_work, &sup_work.result_next_a0);
}

sint16 sup_run(void)
{
    sup_tbl[sup_work.routine_0]();
    return sup_work.result_08;
}

void sup_open(void)
{
    switch (sup_work.routine_1)
    {
        case 0:
        default:
            sup_work.routine_1++;
            SUP_OBJ_0->value_0               = 0x112003;
            sup_work.cam_dist_1c             = 0x180;
            sup_work.cam_pitch_24            = 0x80;
            sup_work.cam_pos_0c.vx           = 0x40;
            sup_work.cam_pos_0c.vy           = -0x96;
            sup_work.cam_rot_20              = 0;
            sup_work.cam_pos_0c.vz           = 0;
            *(uint32 *)&SUP_OBJ_0->routine_0 = 0;
            SUP_OBJ_0->value_4               = 0x30000;
            *(uint32 *)&SUP_OBJ_1->routine_0 = 0;
            SUP_OBJ_1->value_0               = 0x52003;
            SUP_OBJ_1->value_4               = 0x30000;
            sup_pl_pos_set(sup_pl_pos_index_tbl[Game_work.area_50.b.stage]);
            Sound_se_stop_all();
            break;
        case 1:
            if (Sound_fade_flags == 0)
            {
                sup_work.routine_1 = 0;
                sup_work.routine_0++;
                Sound_call(0x2B, 1, 0);
            }
            break;
    }
}

void sup_menu(void)
{
    if (sup_work.routine_1 == 0)
    {
        if (Sce_flag_test(0x24))
        {
            *(uint32 *)&sup_work.routine_0 = 5;
            Sce_flag_off(0x24);
            sup_draw();
            return;
        }
        sup_work.routine_1++;
        MojiTaskExec(0, SUP_SCRIPT, 1);
    }
    if (Moji_flag >= 0)
    {
        *(uint32 *)&sup_work.routine_0 = sup_menu_tbl[Moji_flag & 0xFF];
    }
    sup_draw();
}

void sup_leave(void)
{
    switch (sup_work.routine_1)
    {
        case 0:
            MojiTaskExec(0, SUP_SCRIPT, 0x1C);
            sup_work.routine_1++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                sup_work.routine_1++;
            }
            break;
        case 2:
            sup_work.result_08 = 1;
            break;
    }
    sup_draw();
}

// sup_tbl state 6: once the message ends, returns result_next_a0 from sup_run. No code here sets
// routine_0 to 6.
void sup_message_wait(void)
{
    if (Moji_flag >= 0)
    {
        sup_work.result_08 = (sint8)sup_work.result_next_a0;
    }
    sup_draw();
}

void sup_draw(void)
{
    sint32 index;
    SUP_LINK *link;

    sup_obj0_run();
    sup_obj1_run();
    sup_map_draw();
    sup_objs_draw();
    index = SUP_DISPLAY_INDEX;
    link  = Disp_env_ptr;
    setaddr(Ot_buf[index], getaddr(&link->tag));
    setaddr(&link->tag, &Ot_buf[index][0x1000] - 1);
}

void sup_map_draw(void)
{
    Map_draw_near_cam(&sup_work.cam_pos_0c, sup_work.cam_dist_1c, sup_work.cam_rot_20,
                      sup_work.cam_pitch_24);
}

void sup_objs_draw(void)
{
    Obj_parts_draw2(SUP_OBJ_0);
    Obj_parts_draw2(SUP_OBJ_1);
}

void sup_obj0_run(void)
{
    sup_obj0_tbl[SUP_OBJ_0->routine_0](SUP_OBJ_0);
}

void sup_obj0_init(SUP_OBJ *op)
{
    op->rot.vz = 0;
    op->pos.vx = op->old_pos.vx = -0x30;
    op->pos.vy = op->old_pos.vy = -0x48;
    op->fpos.vx = op->old_fpos.vx = op->pos.vx << 16;
    op->pos.vz = op->old_pos.vz = 0x22;
    op->rot.vx                  = 0;
    op->fpos.vy = op->old_fpos.vy = op->pos.vy << 16;
    op->fpos.vz = op->old_fpos.vz = op->pos.vz << 16;
    op->rot.vy                    = -0x150;
    Model_work_init(op, 0);
    op->value_158 = 0x2000200;
    op->value_15c = 0x42100200;
    EM_Char_Set(op, 1, 0);
    op->routine_0++;
}

void sup_obj0_main(SUP_OBJ *op)
{
    EM_Char_Move(op);
}

void sup_obj_nop(SUP_OBJ *op)
{
}

void sup_obj1_run(void)
{
    sup_obj1_tbl[SUP_OBJ_1->routine_0](SUP_OBJ_1);
}

void sup_obj1_init(SUP_OBJ *op)
{
    op->old_pos.vx = op->pos.vx = 0x40;
    op->old_pos.vy = op->pos.vy = 0;
    op->pos.vz = op->old_pos.vz = 0x60;
    op->rot.vy                  = 0;
    op->rot.vz                  = 0;
    op->rot.vx                  = 0;
    op->fpos.vx = op->old_fpos.vx = op->pos.vx << 16;
    op->fpos.vy = op->old_fpos.vy = op->pos.vy << 16;
    op->fpos.vz = op->old_fpos.vz = op->pos.vz << 16;
    Model_work_init(op, 0);
    op->value_158 = 0x2000200;
    op->value_15c = 0x42100200;
    EM_Char_Set(op, 0, 0);
    op->routine_0++;
    sup_work.anim_94 = 0;
}

void sup_obj1_main(SUP_OBJ *op)
{
    if (sup_work.anim_94)
    {
        EM_Char_Set(op, sup_work.anim_94, 0);
        sup_work.anim_94 = 0;
    }
    else
    {
        EM_Char_Move(op);
    }
}

void sup_obj_nop_81c(SUP_OBJ *op)
{
}

void sup_talk(void)
{
    switch (sup_work.routine_1)
    {
        case 0:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_1->pos.vx;
            sup_work.goal_y_48     = SUP_OBJ_1->pos.vy - 0x76;
            sup_work.goal_z_4c     = SUP_OBJ_1->pos.vz;
            sup_work.goal_dist_54  = 0x100;
            sup_work.goal_rot_58   = sup_work.cam_rot_20;
            sup_work.goal_pitch_5c = sup_work.cam_pitch_24;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_1++;
            break;
        case 2:
            MojiTaskExec(0, SUP_SCRIPT, 5);
            sup_work.anim_94 = 8;
            sup_work.routine_1++;
            break;
        case 3:
            if (Moji_flag >= 0)
            {
                sup_work.routine_1 = Moji_flag + 4;
            }
            break;
        case 4:
            sup_talk_chat();
            break;
        case 5:
            sup_weapon();
            break;
        case 6:
            sup_develop();
            break;
        case 7:
            if (Game_work.area_50.h == 0xB13)
            {
                sup_work.routine_1 += 2;
            }
            else
            {
                sup_move();
            }
            break;
        case 8:
        default:
            sup_work.routine_1++;
            break;
        case 9:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = 0x40;
            sup_work.goal_y_48     = -0x96;
            sup_work.goal_z_4c     = 0;
            sup_work.goal_dist_54  = 0x180;
            sup_work.goal_rot_58   = 0;
            sup_work.goal_pitch_5c = 0x80;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_1++;
            break;
        case 1:
        case 10:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_1++;
            }
            sup_cam_move();
            break;
        case 11:
            *(uint32 *)&sup_work.routine_0 = 1;
            break;
    }
    if (sup_work.result_08 >= 0)
    {
        sup_draw();
    }
}

void sup_cam_move(void)
{
    sup_work.cam_pos_0c.vx = (sup_work.from_pos_28.vx * sup_work.timer_0a +
                              sup_work.goal_x_44 * (16 - sup_work.timer_0a)) >>
                             4;
    sup_work.cam_pos_0c.vy = (sup_work.from_pos_28.vy * sup_work.timer_0a +
                              sup_work.goal_y_48 * (16 - sup_work.timer_0a)) >>
                             4;
    sup_work.cam_pos_0c.vz = (sup_work.from_pos_28.vz * sup_work.timer_0a +
                              sup_work.goal_z_4c * (16 - sup_work.timer_0a)) >>
                             4;
    sup_work.cam_dist_1c = (sup_work.from_dist_38 * sup_work.timer_0a +
                            sup_work.goal_dist_54 * (16 - sup_work.timer_0a)) >>
                           4;
    sup_work.cam_rot_20 = (sup_work.from_rot_3c * sup_work.timer_0a +
                           sup_work.goal_rot_58 * (16 - sup_work.timer_0a)) >>
                          4;
    sup_work.cam_pitch_24 = (sup_work.from_pitch_40 * sup_work.timer_0a +
                             sup_work.goal_pitch_5c * (16 - sup_work.timer_0a)) >>
                            4;
}

void sup_cam_set(sint32 i)
{
    sup_work.from_pos_28   = sup_work.cam_pos_0c;
    sup_work.from_dist_38  = sup_work.cam_dist_1c;
    sup_work.from_rot_3c   = sup_work.cam_rot_20;
    sup_work.from_pitch_40 = sup_work.cam_pitch_24;
    sup_work.goal_x_44     = sup_cam_tbl[i].x_0;
    sup_work.goal_y_48     = sup_cam_tbl[i].y_2;
    sup_work.goal_z_4c     = sup_cam_tbl[i].z_4;
    sup_work.goal_dist_54  = sup_cam_tbl[i].dist_6;
    sup_work.goal_rot_58   = sup_cam_tbl[i].rot_8;
    sup_work.goal_pitch_5c = sup_cam_tbl[i].pitch_a;
    sup_work.timer_0a      = 0x10;
}

void sup_talk_chat(void)
{
    switch (sup_work.routine_2)
    {
        case 0:
            MojiTaskExec(0, SUP_SCRIPT, 0xA);
            sup_work.anim_94 = 8;
            sup_work.routine_2++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                sup_work.routine_2++;
            }
            break;
        case 2:
            sup_work.routine_2++;
            break;
        case 3:
            *(uint32 *)&sup_work.routine_0 = 0x203;
            break;
    }
}

void sup_weapon(void)
{
    switch (sup_work.routine_2)
    {
        case 0:
            MojiTaskExec(0, SUP_SCRIPT, 0xF);
            MojiTaskExec(1, SUP_SCRIPT, 0x10);
            sup_work.anim_94 = 8;
            sup_work.routine_2++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                sup_work.routine_2 = Moji_flag + 2;
            }
            break;
        case 2:
            sup_weapon_equip();
            break;
        case 3:
            sup_weapon_upgrade();
            break;
        case 4:
            *(uint32 *)&sup_work.routine_0 = 0x203;
            break;
    }
}

void sup_weapon_equip(void)
{
    SUP_OBJ *op;

    op = SUP_OBJ_1;
    switch (sup_work.routine_3)
    {
        case 0:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_1->pos.vx - 0x40;
            sup_work.goal_y_48     = SUP_OBJ_1->pos.vy - 0x76;
            sup_work.goal_z_4c     = SUP_OBJ_1->pos.vz;
            sup_work.goal_dist_54  = 0xE0;
            sup_work.goal_rot_58   = sup_work.cam_rot_20;
            sup_work.goal_pitch_5c = sup_work.cam_pitch_24;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_3++;
            break;
        case 1:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_3++;
            }
            sup_cam_move();
            op->rot.vy += 0x24;
            break;
        case 2:
            sup_work.panel_x_64  = -0xD0;
            sup_work.panel_y_66  = 8;
            sup_work.scale_68.vy = 0x1000;
            sup_work.scale_68.vx = 0;
            sup_work.scale_68.vz = 0;
            sup_work.scale_78.vx = 0x100;
            sup_work.scale_78.vy = 0x100;
            sup_work.scale_78.vz = 0x100;
            sup_work.rot_88.vz   = 0;
            sup_work.rot_88.vy   = 0;
            sup_work.rot_88.vx   = 0;
            sup_weapon_list_open();
            sup_work.timer_0a = 0x10;
            sup_work.routine_3++;
            break;
        case 3:
            sup_work.scale_68.vx += 0x100;
            sup_work.scale_68.vz += 0x100;
            sup_work.panel_x_64 += 0xD;
            if (sup_work.panel_x_64 >= 0)
            {
                sup_work.routine_3++;
                MojiTaskExec(0, SUP_SCRIPT, 0x64);
                sup_work.anim_94       = 8;
                sup_work.menu_state_90 = 0;
            }
            sup_weapon_equip_draw();
            break;
        case 4:
            if (Cd_read_sync2() == 0)
            {
                switch (sup_work.menu_state_90)
                {
                    case 0:
                    default:
                        sup_weapon_equip_select();
                        break;
                    case 1:
                        sup_work.routine_3 = 6;
                        break;
                    case 2:
                        sup_work.routine_3 = 7;
                        break;
                }
            }
            sup_weapon_equip_draw();
            break;
        case 6:
            sup_weapon_equip_draw();
            if (Moji_flag < 0)
            {
                break;
            }
            // fall through
        case 5:
            sup_work.routine_3++;
            break;
        case 7:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_1->pos.vx;
            sup_work.goal_y_48     = SUP_OBJ_1->pos.vy - 0x76;
            sup_work.goal_z_4c     = SUP_OBJ_1->pos.vz;
            sup_work.goal_dist_54  = 0x100;
            sup_work.goal_rot_58   = sup_work.cam_rot_20;
            sup_work.goal_pitch_5c = sup_work.cam_pitch_24;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_3++;
            break;
        case 8:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_3++;
            }
            sup_cam_move();
            op->rot.vy -= 0x24;
            break;
        case 9:
            *(uint32 *)&sup_work.routine_0 = 0x503;
            break;
    }
}

// Three groups of 13 sprites. The middle group's flag test reads sup_weapon_tbl[i - 13]; the
// separate arms for the other two groups (merged later by cross-jumping) keep the loop large
// enough that loop.c doesn't strength-reduce that read into its own pointer.
void sup_weapon_list_open(void)
{
    SUP_SPR *sp;
    SUP_SPR *tbl;
    sint32 i;

    tbl = SUP_SPR_TBL;
    for (i = 0; i < 40; i++)
    {
        sp            = &tbl[i];
        sp->flags_0   = 7;
        sp->work_id_1 = 0xE0;
        sp->value_2   = 0x11;
        sp->value_3   = sup_sprite_pos_tbl[i].pad;
        if (i >= 13 && i < 26)
        {
            if (!Sce_flag_test(sup_weapon_tbl[i - 13] + 0x4C0))
            {
                sp->value_3 = 5;
            }
            else
            {
                sp->value_3 = sup_sprite_pos_tbl[i].pad;
            }
        }
        else if (i >= 26)
        {
            sp->value_3 = sup_sprite_pos_tbl[i].pad;
        }
        else
        {
            sp->value_3 = sup_sprite_pos_tbl[i].pad;
        }
        sp->routine.w = 0;
        sp->pos       = sup_sprite_pos_tbl[i];
        sp->color_40  = 0x808080;
        sp->mtx.w[0]  = 0x200;
        sp->mtx.w[1]  = 0;
        sp->mtx.w[2]  = 0x200;
        sp->mtx.w[3]  = 0;
        sp->mtx.w[4]  = 0x200;
        Model_work_init3(sp, &sp->value_3);
        sp->routine.b[0]++;
    }
    sup_work.weapon_60     = sup_weapon_slot_tbl[Player_work.part_index];
    sup_work.timer_0a      = 0;
    sup_work.scroll_dir_92 = 0;
}

void sup_weapon_equip_draw(void)
{
    sup_weapon_list_draw();
}

void sup_nop(void)
{
}

void sup_weapon_equip_select(void)
{
    if (sup_work.timer_0a != 0)
    {
        return;
    }
    if (Joy1.held & 0x10)
    {
        sup_work.scroll_dir_92 = -1;
    }
    if (Joy1.held & 0x40)
    {
        sup_work.scroll_dir_92 = 1;
    }
    sup_weapon_cursor += sup_work.scroll_dir_92;
    if (sup_weapon_cursor >= 13)
    {
        sup_weapon_cursor = 0;
    }
    if (sup_weapon_cursor < 0)
    {
        sup_weapon_cursor = 12;
    }
    if (!Sce_flag_test(sup_weapon_tbl[sup_weapon_cursor] + 0x4C0))
    {
        sup_work.timer_0a = sup_work.scroll_dir_92 * 16;
        return;
    }
    if (sup_work.scroll_dir_92 != 0)
    {
        sup_work.timer_0a      = sup_work.scroll_dir_92 * 16;
        sup_work.scroll_dir_92 = 0;
        Moji_task_kill(0);
        MojiTaskExec(0, SUP_SCRIPT, sup_weapon_msg_tbl[sup_weapon_cursor][0]);
        sup_work.rot_88.vz = 0;
        sup_work.rot_88.vy = 0;
        sup_work.rot_88.vx = 0;
    }
    if (Joy1.pressed & 0x1000)
    {
        sup_work.menu_state_90 = 2;
        Moji_task_kill(0);
    }
    if (Joy1.pressed & 0x4008)
    {
        Moji_task_kill(0);
        MojiTaskExec(0, SUP_SCRIPT, 0x65);
        Sound_call(0x88, 0, 0);
        sup_work.anim_94       = 8;
        sup_work.menu_state_90 = 1;
        Player_work.part_index = sup_weapon_tbl[sup_weapon_cursor];
        Player_weapon_refill();
        if (Player_work.weapon_mode > 0)
        {
            Obj_work_flag_change(8, 0x80);
            Player_work.weapon_right_no = Player_work.part_index;
            if (Player_work.weapon_right_no > 0)
            {
                Player_work.weapon_right_on       = 1;
            }
            else
            {
                Player_work.weapon_right_on = 0;
            }
            Sce_pl_parts_load();
        }
    }
}

// The price row is reached as a pointer (`Weapon_price_tbl + kind * 20`): indexing the flat table
// with `kind * 20 + level` folds into (kind * 20 + level) * 2 instead of retail's row + level * 2.
void sup_weapon_upgrade_select(void)
{
    if (sup_work.timer_0a != 0)
    {
        return;
    }
    if (Joy1.held & 0x10)
    {
        sup_work.scroll_dir_92 = -1;
    }
    if (Joy1.held & 0x40)
    {
        sup_work.scroll_dir_92 = 1;
    }
    sup_work.weapon_60 += sup_work.scroll_dir_92;
    if (sup_work.weapon_60 >= 13)
    {
        sup_work.weapon_60 = 0;
    }
    if (sup_work.weapon_60 < 0)
    {
        sup_work.weapon_60 = 12;
    }
    if (!Sce_flag_test(sup_weapon_tbl[sup_work.weapon_60] + 0x4C0))
    {
        sup_work.timer_0a = sup_work.scroll_dir_92 * 16;
        return;
    }
    if (sup_work.scroll_dir_92 != 0)
    {
        sup_work.timer_0a      = sup_work.scroll_dir_92 * 16;
        sup_work.scroll_dir_92 = 0;
        Moji_task_kill(0);
        Moji_weapon_set(sup_work.weapon_60);
        MojiTaskExec(0, SUP_SCRIPT, 0x83);
        sup_work.rot_88.vz = 0;
        sup_work.rot_88.vy = 0;
        sup_work.rot_88.vx = 0;
    }
    if (Joy1.pressed & 0x1000)
    {
        sup_work.menu_state_90 = 2;
        sup_work.routine_3++;
        Moji_task_kill(0);
        Moji_task_kill(1);
    }
    if (Joy1.pressed & 0x4008)
    {
        Moji_task_kill(0);
        Moji_amount_set(
            (Weapon_price_tbl + sup_work.weapon_60 *
                                    20)[Player_work.level_4f4[sup_weapon_tbl[sup_work.weapon_60]]
                                                             [0]] *
            10);
        MojiTaskExec(0, SUP_SCRIPT, 0x99);
        sup_work.anim_94       = 8;
        sup_work.menu_state_90 = 1;
    }
}

void sup_weapon_upgrade_stat(void)
{
    sint32 redraw;
    sint32 msg;
    sint32 price;
    uint8 level;

    redraw = 0;
    if (sup_work.redraw_9c)
    {
        redraw = 1;
    }
    else
    {
        if (Joy1.pressed & 0x10)
        {
            sup_work.stat_no_96--;
            redraw = 1;
        }
        if (Joy1.pressed & 0x40)
        {
            sup_work.stat_no_96++;
            redraw = 1;
        }
        if (sup_work.stat_no_96 < 0)
        {
            sup_work.stat_no_96 = 4;
        }
        if (sup_work.stat_no_96 >= 5)
        {
            sup_work.stat_no_96 = 0;
        }
    }
    level = *(Player_work.level_4f4[sup_weapon_tbl[sup_work.weapon_60]] + sup_work.stat_no_96);
    price =
        ((uint16(*)[5][4])Weapon_price_tbl)[sup_work.weapon_60][sup_work.stat_no_96][level] * 10;
    if (redraw)
    {
        Moji_task_kill(0);
        switch (sup_work.stat_no_96)
        {
            case 0:
            default:
                msg = 0x99;
                break;
            case 1:
                msg = sup_weapon_stat_1_msg_tbl[sup_work.weapon_60];
                break;
            case 2:
                msg = 0x9C;
                break;
            case 3:
                msg = 0x9D;
                break;
            case 4:
                msg = sup_weapon_stat_4_msg_tbl[sup_work.weapon_60];
                break;
        }
        Moji_amount_set(price);
        MojiTaskExec(0, SUP_SCRIPT, msg);
    }
    if (Joy1.pressed & 0x1000)
    {
        sup_work.routine_3++;
        sup_work.menu_state_90 = 2;
        Moji_task_kill(0);
    }
    if ((Moji_flag & 0x20000) && (Joy1.pressed & 0x4008))
    {
        Moji_task_kill(0);
        if (Money_check(-price))
        {
            MojiTaskExec(0, SUP_SCRIPT, 0x85);
            sup_work.menu_state_90 = 1;
        }
        else
        {
            sup_work.price_98 = price;
            MojiTaskExec(0, SUP_SCRIPT, 0x86);
            sup_work.menu_state_90 = 3;
        }
        sup_work.anim_94 = 8;
    }
}

// Draws the part shop: frame, part list, the selected part's stats and the rotating models.
// Notes for the match: the 0x60U/0x68U row offsets and the (sint16) on the model height stop
// GCC re-associating the constants; the level table is [kind][8] because a flat byte array
// indexed by `kind * 8 + n` across calls reserves stack temporaries retail does not have.
void sup_weapon_list_draw(void)
{
    POLY_FT4 *p;
    SUP_SPR *sp;
    SUP_SPR *tbl;
    sint32 i;
    sint32 j;
    sint32 k;

    tbl = SUP_SPR_TBL;
    i   = sup_work.weapon_60;
    if (sup_work.timer_0a != 0)
    {
        if (sup_work.timer_0a > 0)
        {
            sup_work.timer_0a--;
        }
        else
        {
            sup_work.timer_0a++;
        }
        if (sup_work.timer_0a == 0)
        {
            Sound_call(0x87, 0, 0);
        }
    }
    if (sup_work.routine_2 == 3 && sup_work.routine_3 >= 5 && sup_work.routine_3 < 10)
    {
        p                 = (*SUP_PACKET_PTR)++;
        *(u_long *)p      = 0x09000000;
        j                 = Sin_tbl[(SUP_SCRATCH_02 & 0xF) * 2] >> 5;
        *(u_long *)&p->r0 = 0x2E000000 | (j << 16) | (j << 8) | j;
        p->x0 = p->x2 = sup_work.panel_x_64 + 0x11;
        p->x1 = p->x3 = sup_work.panel_x_64 + 0x31;
        p->y0 = p->y1 = sup_work.panel_y_66 + (sup_work.stat_no_96 * 12 + 0x60U);
        p->y2 = p->y3 = sup_work.panel_y_66 + (sup_work.stat_no_96 * 12 + 0x68U);
        p->u1 = p->u3 = 8;
        p->v0 = p->v1 = 0xF8;
        p->v2 = p->v3 = 0xFF;
        p->clut       = 0x3D09;
        p->u0 = p->u2 = 0;
        p->tpage      = 0xC;
        addPrim(&Disp_env_ptr->ot_78, p);
    }
    if (Sce_flag_test(sup_weapon_tbl[sup_work.weapon_60] + 0x4C0))
    {
        sup_weapon_bar_draw(
            Weapon_bar_tbl[i][0][(sint8)Player_work.level_4f4[sup_weapon_tbl[i]][0]], 0, 0);
        sup_weapon_bar_draw(
            Weapon_bar_tbl[i][1][(sint8)Player_work.level_4f4[sup_weapon_tbl[i]][1]], 12, 0);
        sup_weapon_bar_draw(
            Weapon_bar_tbl[i][2][(sint8)Player_work.level_4f4[sup_weapon_tbl[i]][2]], 24, 0);
        sup_weapon_bar_draw(
            Weapon_bar_tbl[i][3][(sint8)Player_work.level_4f4[sup_weapon_tbl[i]][3]], 36, 0);
        sup_weapon_bar_draw(
            Weapon_bar_tbl[i][4][(sint8)Player_work.level_4f4[sup_weapon_tbl[i]][4]], 48, 0);
        p            = (*SUP_PACKET_PTR)++;
        *(u_long *)p = 0x09000000;
        if (sup_work.timer_0a < 0)
        {
            j = (sup_work.timer_0a + 16) * 8;
        }
        else
        {
            j = (16 - sup_work.timer_0a) * 8;
        }
        *(u_long *)&p->r0 = 0x2C000000 | (j << 16) | (j << 8) | j;
        p->x0 = p->x2 = sup_work.panel_x_64 + 0x1A;
        p->x1 = p->x3 = sup_work.panel_x_64 + 0x62;
        p->y0 = p->y1 = sup_work.panel_y_66 + 0x51;
        p->y2 = p->y3 = sup_work.panel_y_66 + 0x58;
        p->u0 = p->u2 = sup_weapon_uv_tbl[sup_work.weapon_60][0];
        p->u1 = p->u3 = sup_weapon_uv_tbl[sup_work.weapon_60][0] + 0x48;
        p->v0 = p->v1 = sup_weapon_uv_tbl[sup_work.weapon_60][1];
        p->v2 = p->v3 = sup_weapon_uv_tbl[sup_work.weapon_60][1] + 7;
        p->clut       = 0x3D08;
        p->tpage      = 0xC;
        addPrim(&Disp_env_ptr->ot_78, p);
    }
    if (sup_work.routine_2 == 3 && sup_work.routine_3 >= 5 && sup_work.routine_3 < 8)
    {
        j = (Weapon_bar_tbl[i][sup_work.stat_no_96] +
             1)[*(Player_work.level_4f4[sup_weapon_tbl[i]] + sup_work.stat_no_96)];
        if (j != 0)
        {
            sup_weapon_bar_draw(j, sup_work.stat_no_96 * 12, 1);
        }
    }

    p                 = (*SUP_PACKET_PTR)++;
    *(u_long *)p      = 0x09000000;
    *(u_long *)&p->r0 = 0x2C808080;
    p->x0 = p->x2 = sup_work.panel_x_64;
    p->x1 = p->x3 = sup_work.panel_x_64 + 0x80;
    p->y0 = p->y1 = sup_work.panel_y_66;
    p->y2 = p->y3 = sup_work.panel_y_66 + 0x5D;
    p->u0 = p->u2 = 0;
    p->u1 = p->u3 = 0x80;
    p->v0 = p->v1 = 0;
    p->v2 = p->v3 = 0x5D;
    p->clut       = 0x3D09;
    p->tpage      = 0xC;
    addPrim(&Disp_env_ptr->ot_78, p);

    p                 = (*SUP_PACKET_PTR)++;
    *(u_long *)p      = 0x09000000;
    *(u_long *)&p->r0 = 0x2C808080;
    p->x0 = p->x2 = sup_work.panel_x_64 + 0x80;
    p->x1 = p->x3 = sup_work.panel_x_64 + 0xC8;
    p->y0 = p->y1 = sup_work.panel_y_66 + 0x18;
    p->y2 = p->y3 = sup_work.panel_y_66 + 0x50;
    p->u1 = p->u3 = 0xC8;
    p->v0 = p->v1 = 0x18;
    p->u0 = p->u2 = 0x80;
    p->v2 = p->v3 = 0x50;
    p->clut       = 0x3D09;
    p->tpage      = 0xC;
    addPrim(&Disp_env_ptr->ot_78, p);

    p                 = (*SUP_PACKET_PTR)++;
    *(u_long *)p      = 0x09000000;
    *(u_long *)&p->r0 = 0x2C808080;
    p->x0 = p->x2 = sup_work.panel_x_64 + 8;
    p->x1 = p->x3 = sup_work.panel_x_64 + 0x3A;
    p->y0 = p->y1 = sup_work.panel_y_66 + 0x5D;
    p->y2 = p->y3 = sup_work.panel_y_66 + 0x9C;
    p->u0 = p->u2 = 8;
    p->u1 = p->u3 = 0x3A;
    p->v0 = p->v1 = 0x5D;
    p->v2 = p->v3 = 0x9C;
    p->clut       = 0x3D09;
    p->tpage      = 0xC;
    addPrim(&Disp_env_ptr->ot_78, p);

    for (j = 0; j < 13; j++)
    {
        sp = &tbl[j];
        if (j == i && sup_work.panel_x_64 >= 0)
        {
            if (Sce_flag_test(sup_weapon_tbl[sup_work.weapon_60] + 0x4C0))
            {
                if (sup_work.timer_0a != 0)
                {
                    if (sup_work.timer_0a > 0)
                    {
                        k = sup_work.timer_0a;
                    }
                    else
                    {
                        k = -sup_work.timer_0a;
                    }
                    k               = (16 - k) * 8;
                    sp[26].color_40 = (k << 16) | (k << 8) | k;
                }
                else
                {
                    sp[26].color_40 = 0x808080;
                }
                sp[26].flags_0 = 7;
                RotMatrix(&sup_work.rot_88, &sp[26].mtx.m);
                ScaleMatrix(&sp[26].mtx.m, &sup_work.scale_78);
                sup_work.rot_88.vy += 0x30;
            }
        }
        else
        {
            sp[26].flags_0 = 0;
        }
    }

    for (j = 0; j < 13; j++)
    {
        sp = &tbl[j];
        k  = j;
        if (j - i >= 7)
        {
            k = j - 13;
        }
        if (k - i < -6)
        {
            k = j + 13;
        }
        sp->pos.vy = sp[13].pos.vy = (sint16)(sup_work.timer_0a * 2 - 0x97) - (i - k) * 32;
        sp->mtx.w[0]               = 0x200;
        sp->mtx.w[1]               = 0;
        sp->mtx.w[2]               = 0x200;
        sp->mtx.w[3]               = 0;
        sp->mtx.w[4]               = 0x200;
        RotMatrixY(sup_work.timer_0a << 8, &sp->mtx.m);
        sp[13].mtx.w[0] = 0x200;
        sp[13].mtx.w[1] = 0;
        sp[13].mtx.w[2] = 0x200;
        sp[13].mtx.w[3] = 0;
        sp[13].mtx.w[4] = 0x200;
        RotMatrixY(sup_work.timer_0a << 8, &sp[13].mtx.m);
        if (j == i && sup_work.timer_0a == 0)
        {
            sp[13].color_40 = 0x808080;
        }
        else
        {
            sp[13].color_40 = 0x4040;
        }
    }

    tbl[39].mtx.w[0] = 0x200;
    tbl[39].mtx.w[1] = 0;
    tbl[39].mtx.w[2] = 0x200;
    tbl[39].mtx.w[3] = 0;
    tbl[39].mtx.w[4] = 0x200;
    for (j = 0; j < 40; j++)
    {
        sp = &tbl[j];
        ScaleMatrix(&sp->mtx.m, &sup_work.scale_68);
        if (sp->flags_0 & 2)
        {
            Obj_model_draw(&sp->model_14, (sint8)sp->flags_0);
        }
    }

    p                 = (*SUP_PACKET_PTR)++;
    *(u_long *)p      = 0x09000000;
    *(u_long *)&p->r0 = 0x2C010101;
    p->x0 = p->x2 = sup_work.panel_x_64 + 0x10;
    p->x1 = p->x3 = sup_work.panel_x_64 + 0x70;
    p->y0 = p->y1 = sup_work.panel_y_66 + 0x10;
    p->y2 = p->y3 = sup_work.panel_y_66 + 0x50;
    p->u0 = p->u2 = 0x88;
    p->u1 = p->u3 = 0x90;
    p->v2 = p->v3 = 7;
    p->v0 = p->v1 = 0;
    p->clut       = 0x3D09;
    p->tpage      = 0xC;
    addPrim(SUP_OT + 0x28, p);
}

void sup_weapon_bar_draw(sint32 w, sint32 y, sint32 v)
{
    POLY_FT4 *p;
    sint32 n;
    sint32 top;
    sint32 x;
    sint32 py;

    if (w == 0xFF)
    {
        if (sup_work.timer_0a == 0 && v == 0)
        {
            top               = y + 0x60;
            p                 = (*SUP_PACKET_PTR)++;
            *(u_long *)p      = 0x09000000;
            *(u_long *)&p->r0 = 0x2C808080;
            p->x0 = p->x2 = sup_work.panel_x_64 + 0x4E;
            p->x1 = p->x3 = sup_work.panel_x_64 + 0x76;
            p->y0 = p->y1 = sup_work.panel_y_66 + top;
            p->y2 = p->y3 = sup_work.panel_y_66 + top + 8;
            p->u1 = p->u3 = 0x28;
            p->v0 = p->v1 = 0xE8;
            p->v2 = p->v3 = 0xF0;
            p->clut       = 0x3D09;
            p->u0 = p->u2 = 0;
            p->tpage      = 0xC;
            addPrim(&Disp_env_ptr->ot_78, p);
        }
        w = 0x58;
    }
    if (sup_work.timer_0a < 0)
    {
        n = sup_work.timer_0a + 16;
    }
    else
    {
        n = 16 - sup_work.timer_0a;
    }
    w = w * n / 16;
    if (w >= 4)
    {
        x                 = w + 0x36;
        py                = y + 0x60; // a block-local copy, not y += 0x60 (register allocation)
        p                 = (*SUP_PACKET_PTR)++;
        *(u_long *)p      = 0x09000000;
        *(u_long *)&p->r0 = 0x2C808080;
        p->x0 = p->x2 = sup_work.panel_x_64 + 0x36;
        p->x1 = p->x3 = sup_work.panel_x_64 + x - 2;
        p->y0 = p->y1 = sup_work.panel_y_66 + py;
        p->y2 = p->y3 = sup_work.panel_y_66 + py + 8;
        p->u0 = p->u2 = 0x88;
        p->u1 = p->u3 = 0xB8;
        p->v0 = p->v1 = v * 8;
        p->v2 = p->v3 = v * 8 + 8;
        p->clut       = 0x3D09;
        p->tpage      = 0xC;
        addPrim(&Disp_env_ptr->ot_78, p);

        p                 = (*SUP_PACKET_PTR)++;
        *(u_long *)p      = 0x09000000;
        *(u_long *)&p->r0 = 0x2C808080;
        p->x0 = p->x2 = sup_work.panel_x_64 + x - 2;
        p->x1 = p->x3 = sup_work.panel_x_64 + x;
        p->y0 = p->y1 = sup_work.panel_y_66 + py;
        p->y2 = p->y3 = sup_work.panel_y_66 + py + 8;
        p->u0 = p->u2 = 0xB8;
        p->u1 = p->u3 = 0xBA;
        p->v0 = p->v1 = v * 8;
        p->v2 = p->v3 = v * 8 + 8;
        p->clut       = 0x3D09;
        p->tpage      = 0xC;
        addPrim(&Disp_env_ptr->ot_78, p);
    }
}

void sup_weapon_upgrade(void)
{
    SUP_OBJ *op;

    op = SUP_OBJ_1;
    switch (sup_work.routine_3)
    {
        case 0:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_1->pos.vx - 0x40;
            sup_work.goal_y_48     = SUP_OBJ_1->pos.vy - 0x76;
            sup_work.goal_z_4c     = SUP_OBJ_1->pos.vz;
            sup_work.goal_dist_54  = 0xE0;
            sup_work.goal_rot_58   = sup_work.cam_rot_20;
            sup_work.goal_pitch_5c = sup_work.cam_pitch_24;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_3++;
            break;
        case 1:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_3++;
            }
            sup_cam_move();
            op->rot.vy += 0x24;
            break;
        case 2:
            sup_work.panel_x_64  = -0xD0;
            sup_work.panel_y_66  = 8;
            sup_work.scale_68.vy = 0x1000;
            sup_work.scale_68.vx = 0;
            sup_work.scale_68.vz = 0;
            sup_work.scale_78.vx = 0x100;
            sup_work.scale_78.vy = 0x100;
            sup_work.scale_78.vz = 0x100;
            sup_work.rot_88.vz   = 0;
            sup_work.rot_88.vy   = 0;
            sup_work.rot_88.vx   = 0;
            sup_weapon_list_open();
            sup_work.timer_0a = 0x10;
            sup_work.routine_3++;
            break;
        case 3:
            sup_work.scale_68.vx += 0x100;
            sup_work.scale_68.vz += 0x100;
            sup_work.panel_x_64 += 0xD;
            if (sup_work.panel_x_64 >= 0)
            {
                sup_work.routine_3++;
                Moji_weapon_set(sup_work.weapon_60);
                MojiTaskExec(0, SUP_SCRIPT, 0x83);
                MojiTaskExec(1, SUP_SCRIPT, 0x82);
                sup_work.anim_94       = 8;
                sup_work.menu_state_90 = 0;
            }
            sup_weapon_equip_draw();
            break;
        case 4:
            MojiTaskExec(3, SUP_SCRIPT, 2);
            sup_weapon_upgrade_select();
            sup_weapon_upgrade_draw();
            switch (sup_work.menu_state_90)
            {
                case 0:
                    break;
                case 1:
                    MojiTaskExec(1, SUP_SCRIPT, 0x84);
                    sup_work.routine_3     = 5;
                    sup_work.menu_state_90 = 0;
                    sup_work.stat_no_96    = 0;
                    sup_work.redraw_9c     = 1;
                    break;
                case 2:
                    sup_work.routine_3     = 10;
                    sup_work.menu_state_90 = 0;
                    break;
            }
            break;
        case 5:
            sup_weapon_upgrade_stat();
            sup_work.redraw_9c = 0;
            sup_weapon_upgrade_draw();
            switch (sup_work.menu_state_90)
            {
                case 0:
                    break;
                case 1:
                    sup_work.menu_state_90 = 0;
                    sup_work.routine_3     = 6;
                    Moji_task_kill(1);
                    break;
                case 2:
                    Moji_weapon_set(sup_work.weapon_60);
                    MojiTaskExec(0, SUP_SCRIPT, 0x83);
                    MojiTaskExec(1, SUP_SCRIPT, 0x82);
                    sup_work.anim_94       = 8;
                    sup_work.menu_state_90 = 0;
                    sup_work.routine_3     = 4;
                    break;
                case 3:
                    sup_work.menu_state_90 = 0;
                    sup_work.routine_3     = 7;
                    Moji_task_kill(1);
                    break;
            }
            break;
        case 7:
            sup_weapon_upgrade_draw();
            if (!(Moji_flag & 0x8000000))
            {
                if (Moji_flag & 0xFF)
                {
                    MojiTaskExec(1, SUP_SCRIPT, 0x84);
                    sup_work.routine_3 = 5;
                    sup_work.redraw_9c = 1;
                }
                else
                {
                    sup_work.routine_3 = 8;
                }
            }
            break;
        case 8:
            (*(Player_work.level_4f4[sup_weapon_tbl[sup_work.weapon_60]] + sup_work.stat_no_96))++;
            Money_add(-sup_work.price_98, 0, 0);
            sup_weapon_upgrade_draw();
            Player_weapon_refill();
            MojiTaskExec(0, SUP_SCRIPT, 0x87);
            Sound_call(0x89, 0, 0);
            sup_work.routine_3++;
            break;
        case 6:
        case 9:
            sup_weapon_upgrade_draw();
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec(1, SUP_SCRIPT, 0x84);
                sup_work.routine_3 = 5;
                sup_work.redraw_9c = 1;
            }
            break;
        case 10:
            Moji_task_kill(3);
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_1->pos.vx;
            sup_work.goal_y_48     = SUP_OBJ_1->pos.vy - 0x76;
            sup_work.goal_z_4c     = SUP_OBJ_1->pos.vz;
            sup_work.goal_dist_54  = 0x100;
            sup_work.goal_rot_58   = sup_work.cam_rot_20;
            sup_work.goal_pitch_5c = sup_work.cam_pitch_24;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_3++;
            break;
        case 11:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_3++;
            }
            sup_cam_move();
            op->rot.vy -= 0x24;
            break;
        case 12:
            *(uint32 *)&sup_work.routine_0 = 0x503;
            break;
    }
}

void sup_weapon_upgrade_draw(void)
{
    sup_weapon_list_draw();
}

void sup_develop(void)
{
    switch (sup_work.routine_2)
    {
        case 0:
            MojiTaskExec(0, SUP_SCRIPT, 0x14);
            sup_work.anim_94 = 8;
            sup_work.routine_2++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                sup_work.routine_2 = Moji_flag + 2;
            }
            break;
        case 2:
            sup_develop_run();
            break;
        case 3:
            *(uint32 *)&sup_work.routine_0 = 0x203;
            break;
    }
}

void sup_develop_run(void)
{
    switch (sup_work.routine_3)
    {
        case 0:
            Fade_start(9);
            sup_work.routine_3++;
            break;
        case 1:
            if (Fade_busy == 0)
            {
                sup_work.routine_3++;
                sup_work.count_a1 = 0x3C;
            }
            break;
        case 2:
            if (--sup_work.count_a1 == 0)
            {
                sup_work.routine_3++;
            }
            break;
        case 3:
            sup_work.found_a2 = sup_develop_check();
            Fade_start(1);
            sup_work.routine_3++;
            break;
        case 4:
            if (Fade_busy == 0)
            {
                sup_work.routine_3++;
            }
            break;
        case 5:
            if (sup_work.found_a2)
            {
                MojiTaskExec(0, SUP_SCRIPT, 0x15);
            }
            else
            {
                MojiTaskExec(0, SUP_SCRIPT, 0x17);
            }
            D_801DC29C = 8;
            // The one-pass loop keeps the increment after the store, so it merges with case 6's.
            do
            {
                sup_work.routine_3++;
            } while (0);
            break;
        case 6:
            if (Moji_flag >= 0)
            {
                sup_work.routine_3++;
            }
            break;
        case 7:
            *(uint32 *)&sup_work.routine_0 = 0x203;
            break;
    }
}

// Clears every complete scenario-flag combination and sets its result flag. The one- and
// two-flag cases jump into the three-flag case's clearing tail, which gives retail's branch
// directions (plain nested ifs invert them).
sint32 sup_develop_check(void)
{
    SUP_KEY key;
    sint32 i;
    sint32 found;

    found           = 0;
    i               = 0;
    *(uint32 *)&key = *(uint32 *)&sup_develop_tbl[0].key;
    while (key.b[0] != 0xFF)
    {
        if (key.b[2] == 0xFF)
        {
            if (key.b[1] == 0xFF)
            {
                if (Sce_flag_test(key.b[0] | 0x500))
                {
                    goto clear_1;
                }
            }
            else if (Sce_flag_test(key.b[0] | 0x500) && Sce_flag_test(key.b[1] | 0x500))
            {
                goto clear_2;
            }
        }
        else if (Sce_flag_test(key.b[0] | 0x500) && Sce_flag_test(key.b[1] | 0x500) &&
                 Sce_flag_test(key.b[2] | 0x500))
        {
            Sce_flag_off(key.b[2] | 0x500);
        clear_2:
            Sce_flag_off(key.b[1] | 0x500);
        clear_1:
            Sce_flag_off(key.b[0] | 0x500);
            found = 1;
            Sce_flag_on(sup_develop_tbl[i].flag + 0x2F4);
        }
        i++;
        *(uint32 *)&key = *(uint32 *)&sup_develop_tbl[i].key;
    }
    Sound_call(found ? 0x8A : 0x8B, 0, 0);
    return found;
}

void sup_move(void)
{
    switch (sup_work.routine_2)
    {
        case 0:
            Sce_flag_on(0x318);
            Sce_flag_on(0x319);
            Sce_flag_on(0x31A);
            Sce_flag_off(sup_pl_pos_index_tbl[Game_work.area_50.b.stage] + 0x318);
            MojiTaskExec(0, SUP_SCRIPT, 0x19);
            sup_work.anim_94 = 8;
            sup_work.routine_2++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                Sce_flag_on(sup_pl_pos_index_tbl[Game_work.area_50.b.stage] + 0x318);
                sup_work.weapon_60 = (uint8)Moji_flag;
                if (sup_work.weapon_60 == 8)
                {
                    sup_work.routine_2 = 3;
                }
                else
                {
                    Map_obj_state_save();
                    sup_work.routine_2++;
                }
            }
            break;
        case 2:
            switch (sup_work.weapon_60)
            {
                case 0:
                    if (Sce_flag_test(0x55))
                    {
                        Game_work.area_50.b.stage = 0x1B;
                    }
                    else
                    {
                        Game_work.area_50.b.stage = 3;
                    }
                    Game_work.area_50.b.room = 1;
                    break;
                case 1:
                    Game_work.area_50.b.stage = 5;
                    Game_work.area_50.b.room  = 0;
                    break;
                case 2:
                    Game_work.area_50.b.stage = 6;
                    Game_work.area_50.b.room  = 0;
                    break;
                case 3:
                    Game_work.area_50.b.stage = 8;
                    Game_work.area_50.b.room  = 0;
                    break;
                case 4:
                    Game_work.area_50.b.stage = 0xC;
                    Game_work.area_50.b.room  = 0;
                    break;
                case 5:
                    Game_work.area_50.b.stage = 0x19;
                    Game_work.area_50.b.room  = 3;
                    break;
                case 6:
                    Game_work.area_50.b.stage = 0x19;
                    Game_work.area_50.b.room  = 2;
                    break;
                case 7:
                    Game_work.area_50.b.stage = 0x12;
                    Game_work.area_50.b.room  = 0;
                    break;
            }
            Game_work.stage_79 = Game_work.area_50.b.stage;
            Game_work.room_7a  = Game_work.area_50.b.room;
            sup_move_load();
            break;
        case 3:
            *(uint32 *)&sup_work.routine_0 = 0x203;
            break;
    }
}

void sup_move_load(void)
{
    switch (sup_work.routine_3)
    {
        case 0:
            Fade_start(0x17);
            Sound_fade_start(0x10);
            sup_work.routine_3++;
            break;
        case 1:
            Sound_fade_wait();
            Sound_seq_stop_all();
            Sound_se_stop_all();
            Sound_flags |= 0x800;
            Room_entry_stage = Game_work.area_50.b.stage;
            Room_entry_room  = Game_work.area_50.b.room;
            Sound_bgm_change_check();
            Sce_stage_load();
            Sce_room_load();
            sup_pl_pos_set(sup_pl_pos_index_tbl[Game_work.area_50.b.stage]);
            sup_work.result_08 = -1;
            break;
    }
}

void sup_save(void)
{
    switch (sup_work.routine_1)
    {
        case 0:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = SUP_OBJ_0->pos.vx;
            sup_work.goal_y_48     = -0x96;
            sup_work.goal_z_4c     = SUP_OBJ_0->pos.vz;
            sup_work.goal_dist_54  = 0x100;
            sup_work.goal_rot_58   = -0x150;
            sup_work.goal_pitch_5c = -0x20;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_1++;
            break;
        case 2:
            MojiTaskExec(0, SUP_SCRIPT, 0x8F);
            sup_work.routine_1++;
            break;
        case 3:
            if (Moji_flag >= 0)
            {
                switch (Moji_flag & 0xFF)
                {
                    case 1:
                        sup_work.routine_1 = 4;
                        break;
                    case 3:
                        sup_work.routine_1 = 9;
                        break;
                    default:
                        sup_work.routine_1 = 2;
                        break;
                }
            }
            break;
        case 4:
            sup_save_card();
            break;
        case 9:
            sup_work.from_pos_28   = sup_work.cam_pos_0c;
            sup_work.from_dist_38  = sup_work.cam_dist_1c;
            sup_work.from_rot_3c   = sup_work.cam_rot_20;
            sup_work.from_pitch_40 = sup_work.cam_pitch_24;
            sup_work.goal_x_44     = 0x40;
            sup_work.goal_y_48     = -0x96;
            sup_work.goal_z_4c     = 0;
            sup_work.goal_dist_54  = 0x180;
            sup_work.goal_rot_58   = 0;
            sup_work.goal_pitch_5c = 0x80;
            sup_work.timer_0a      = 0x10;
            sup_work.routine_1++;
            break;
        case 1:
        case 10:
            if (--sup_work.timer_0a == 0)
            {
                sup_work.routine_1++;
            }
            sup_cam_move();
            break;
        case 11:
            *(uint32 *)&sup_work.routine_0 = 1;
            break;
    }
    sup_draw();
}

void sup_save_card(void)
{
    switch (sup_work.routine_2)
    {
        case 0:
            sup_work.routine_2 += Card_screen_exec(1);
            break;
        case 1:
            MojiTaskKill();
            sup_work.routine_1 = 2;
            sup_work.routine_2 = 0;
            break;
    }
}

void sup_pl_pos_set(sint32 i)
{
    if (Game_work.area_50.h == 0xB13)
    {
        i = 9;
    }
    if (Game_work.area_50.h == 0x61B)
    {
        i = 9;
    }
    Player_work.pos.vx = Player_work.old_pos.vx = sup_pl_pos_tbl[i].vx;
    Player_work.fpos.vx = Player_work.old_fpos.vx = Player_work.pos.vx << 16;
    Player_work.pos.vy = Player_work.old_pos.vy = sup_pl_pos_tbl[i].vy;
    Player_work.fpos.vy = Player_work.old_fpos.vy = Player_work.pos.vy << 16;
    Player_work.pos.vz = Player_work.old_pos.vz = sup_pl_pos_tbl[i].vz;
    Player_work.fpos.vz = Player_work.old_fpos.vz = Player_work.pos.vz << 16;
    Player_work.rot.vx = Player_work.old_rot.vx = 0;
    Player_work.rot.vy = Player_work.old_rot.vy = sup_pl_pos_tbl[i].pad;
    Player_work.rot.vz = Player_work.old_rot.vz = 0;
    Player_work.air_flag = Player_work.air_flag_old = 0;
    Player_work.value_76 = Player_work.value_77 = 0;
}

// sup_tbl state 5, entered from sup_menu while flag 0x24 is set: after message 0x1E, equips
// weapon 0xB, reloads the player's parts and refills the weapon, then leaves (state 2).
void sup_weapon_give(void)
{
    switch (sup_work.routine_1)
    {
        case 0:
            MojiTaskExec(0, SUP_SCRIPT, 0x1E);
            sup_work.routine_1++;
            break;
        case 1:
            if (Moji_flag >= 0)
            {
                sup_work.routine_1++;
            }
            break;
        case 2:
            sup_work.routine_1++;
            break;
        case 3:
            sup_pl_pos_set(8);
            Player_work.weapon_right_no = Player_work.part_index = 0xB;
            Player_work.weapon_left_no  = Player_work.weapon_left_equip = 1;
            Player_work.weapon_mode     = 1;
            Player_work.weapon_right_on = 1;
            Sce_pl_parts_load();
            Player_weapon_refill();
            *(uint32 *)&sup_work.routine_0 = 2;
            break;
    }
    sup_draw();
}
