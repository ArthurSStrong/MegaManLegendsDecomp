#include "common.h"
#include "st08.h"

void st08_em13_02_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st08_em13_02_tbl[wp->routine_0](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_2 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_2++;
    }
}

void st08_em13_02_init(STAGE_ACTOR *wp)
{
    uint8 temp_v1;

    temp_v1 = wp->routine_1;
    switch (temp_v1)
    {
        case 0:
            st08_em13_02_model_init(wp);
            wp->routine_1++;
            return;
        case 1:
            if (Fade_busy == 0)
            {
                MojiTaskExec2(0, 3);
                wp->routine_1++;
            }
        case 2:
            Obj_pos_set(wp, 0x90, 0, 0);
            return;
    }
}

void st08_em13_02_model_init(STAGE_ACTOR *wp)
{
    sint16 y;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->turn_64    = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]   = 0x2000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 16;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 2, 0);
    wp->routine_2 = 0;
}

void st08_em1b_01_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st08_em1b_01_tbl[wp->routine_0](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_2 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_2++;
    }
}

void st08_em1b_01_init(STAGE_ACTOR *wp)
{
    STAGE_CAM *cam;
    STAGE_PL_VIEW *pl;
    uint16 turn;
    uint16 pl_turn;

    cam = &Sce_camera_work;
    pl  = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            st08_em1b_01_model_init(wp);
            Sce_camera_start(0, 0, 0);
            cam->pos_10 = -0x93 << 16;
            cam->pos_14 = -0xE0 << 16;
            cam->pos_18 = 0x18A << 16;
            cam->rot_40 = 0x6F2 << 16;
            cam->rot_44 = 0xB6 << 16;
            cam->rot_48 = 0x200 << 16;
            wp->routine_1++;
            break;
        case 1:
            if (Player_control_off(pl))
            {
                pl->routine_0 = 3;
                pl->routine_1 = 0;
                pl->value_C   = 0;
                wp->routine_1++;
            }
            break;
        case 2:
            pl->demo_seq_no = 0x30;
            pl->pos_438.x   = 0x64;
            pl->pos_438.y   = -1;
            pl->pos_438.z   = -0xDE;
            pl->rot_saved_y = 0x800;
            pl->fixed_428.x = pl->pos_438.x << 16;
            pl->fixed_428.y = pl->pos_438.y << 16;
            pl->fixed_428.z = pl->pos_438.z << 16;
            wp->routine_1++;
            // fall through
        case 3:
            if (Fade_busy == 0)
            {
                EM_Char_Set(wp, 1, 0);
                wp->routine_2 = 0;
                wp->routine_1++;
            }
            break;
        case 4:
            turn            = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y  = (wp->rotation.y + turn) & 0xFFF;
            pl_turn         = Muku(&pl->position, &wp->position, pl->rotation.y, wp->turn_64);
            pl->rot_saved_y = (pl->rotation.y + pl_turn) & 0xFFF;
            if (turn + pl_turn == 0)
            {
                MojiTaskExec2(0, 0x2A);
                EM_Char_Set(wp, 2, 0);
                wp->routine_2 = 0;
                wp->timer_C   = 0x28;
                wp->routine_1++;
            }
            break;
        case 5:
            Obj_pos_set(wp, 0x80, 0, 0);
            if (--wp->timer_C == 0)
            {
                EM_Char_Set(wp, 0, 0);
                wp->routine_2 = 0;
                wp->routine_1++;
            }
            break;
        case 6:
            if (!(Moji_flag & 0x8000000))
            {
                MojiTaskExec2(0, 0x2B);
                EM_Char_Set(wp, 8, 0);
                cam->pos_10 = 0;
                cam->pos_14 = -0x64 << 16;
                cam->pos_18 = 0;
                cam->rot_40 = 0xEEE << 16;
                cam->rot_44 = 0x30 << 16;
                cam->rot_48 = 0xFA << 16;
                pl->flags_0 &= ~2;
                wp->routine_2 = 0;
                wp->routine_1++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x8000000))
            {
                Camera_work.mode_4 = 1;
                Camera_reset();
                Player_control_on(pl);
                pl->flags_0 |= 2;
                wp->reserved04[0] = 0;
                wp->timer_C       = 0x2C;
                wp->value_D       = 0;
                wp->value_E       = 0;
                wp->reserved0F    = 0;
                wp->routine_0     = 0;
                wp->routine_1     = 0;
                wp->routine_2     = 0;
                wp->routine_3     = 0;
                Sce_flag_on(0x234);
                Sce_flag_select(0x2E9);
            }
            break;
    }
}

void st08_em1b_01_model_init(STAGE_ACTOR *wp)
{
    sint16 temp_v0;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->turn_64    = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x02000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_2 = 0;
}
