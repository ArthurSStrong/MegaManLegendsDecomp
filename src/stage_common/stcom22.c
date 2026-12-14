#include "common.h"
#include "stage_common/stcom22.h"

// Shared stage code, linked into 3 stages: r3_st0e, r3_st13 and r3_st14. Each stage compiles
// this file against its own copy of the assembly (TARGET_ASM, set by tools/cc.sh); the names
// are the same in every stage's registry.
#define ASM_DIR TARGET_ASM "/stage_common/stcom22"

void stcom22_move(STCOM22_WORK *wp)
{
    stcom22_move_tbl[wp->variant_3](wp);
}

// The lift.
void stcom22_lift(STCOM22_WORK *wp)
{
    stcom22_lift_tbl[wp->routine_0](wp);
}

void stcom22_lift_init(STCOM22_WORK *wp)
{
    STCOM22_PL_WORK *pl;
    STCOM22_CTL *ctl;
    sint32 height;
    sint16 y; // a narrower copy, set before each test
    sint16 *count;
    // Never used; it reserves retail's frame.
    STCOM_FIXED_VECTOR unused;
    STCOM_SVECTOR unused2;

    wp->flags_0 |= 6;
    STCOM22_IDENTITY(&wp->matrix);
    wp->matrix.f.ctl.rot.x = 0;
    wp->matrix.f.ctl.rot.z = 0;
    wp->matrix.f.ctl.rot.y = wp->value_F << 4;
    RotMatrixYXZ(&wp->matrix.f.ctl.rot, &wp->matrix.m);
    pl  = STCOM22_PL;
    ctl = &wp->matrix.f.ctl;
    if (Game_work.value_50 == 0xE)
    {
        Model_work_init(wp, NULL);
    }
    else
    {
        Model_work_init(wp, (uint8 *)&wp->value_C);
    }
    wp->value_B = wp->value_D;
    if (Game_work.value_50 == 0xE || Game_work.value_50 == 0x14 || STCOM_STAGE_ROOM == 0x13)
    {
        wp->model_10 = stcom22_D_000C;
        if ((wp->value_5 & 0xF) != 0 || *(count = &STCOM22_GAME->value_194) != 0)
        {
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            if (Game_work.value_50 == 0xE)
            {
                wp->pos_38.y = -0x181;
            }
            else if (Game_work.value_50 == 0x14)
            {
                wp->pos_38.y = -1;
            }
            else if (Game_work.value_50 == 0x13)
            {
                wp->pos_38.y = -1;
            }
            wp->value_E = 8;
        }
        else
        {
            if (wp->pos_38.x == pl->position.x && wp->pos_38.z == pl->position.z)
            {
                pl->pos_438.x = pl->position.x = wp->pos_38.x;
                pl->pos_438.y = pl->position.y = wp->pos_38.y;
                pl->pos_438.z = pl->position.z = wp->pos_38.z;
                pl->fixed_428.x                = pl->pos_438.x << 16;
                pl->fixed_428.y                = pl->pos_438.y << 16;
                pl->fixed_428.z                = pl->pos_438.z << 16;
                pl->rot_440.y = pl->rotation.y = (ctl->rot.y + 0x800) & 0xFFF;
                if (Player_control_off(pl) != 1 || pl->routine_0 == 3)
                {
                    return;
                }
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                pl->pos_438.x = pl->position.x = wp->pos_38.x;
                pl->pos_438.y = pl->position.y = wp->pos_38.y;
                pl->pos_438.z = pl->position.z = wp->pos_38.z;
                pl->fixed_428.x                = pl->pos_438.x << 16;
                pl->fixed_428.y                = pl->pos_438.y << 16;
                pl->fixed_428.z                = pl->pos_438.z << 16;
                pl->rot_440.x                  = 0;
                pl->rot_440.z                  = 0;
                pl->value_448                  = 0;
                pl->rot_440.y = pl->rotation.y = (ctl->rot.y + 0x800) & 0xFFF;
                wp->value_E                    = 8;
                wp->routine_1                  = 2;
                ctl->value = Scr_height_calc(&wp->pos_38, stcom22_D_0000, 0, 0xFFFF);
                Sound_call2(0x176, &wp->pos_38);
                *count = 1;
            }
            else
            {
                wp->routine_1 = 0;
                wp->routine_2 = 0;
                if (Game_work.value_50 == 0xE)
                {
                    wp->pos_38.y = -0x181;
                }
                else if (Game_work.value_50 == 0x14)
                {
                    wp->pos_38.y = -1;
                }
                else if (Game_work.value_50 == 0x13)
                {
                    wp->pos_38.y = -1;
                }
                wp->value_E             = 8;
                STCOM22_GAME->value_194 = 1;
            }
        }
    }
    else
    {
        if (wp->value_F == 0)
        {
            wp->model_10 = stcom22_D_000C;
        }
        else
        {
            wp->model_10 = stcom22_D_0018;
        }
        wp->routine_1 = 0;
        wp->routine_2 = 0;
        if ((wp->value_5 & 0xF) == 2)
        {
            height = STCOM22_GAME->value_19A;
            y      = height;
            if (y != 0)
            {
                ctl->value   = wp->pos_38.y;
                wp->pos_38.y = y;
                wp->value_5  = 0x11;
            }
            else
            {
                ctl->value = wp->pos_38.y;
            }
        }
        else
        {
            ctl->value = wp->pos_38.y;
            if (wp->value_B == 0)
            {
                height = STCOM22_GAME->value_196;
            }
            else
            {
                height = STCOM22_GAME->value_198;
            }
            y = height;
            if (y != 0)
            {
                wp->pos_38.y = y;
                wp->value_5  = (wp->value_5 & 0xF0) | 2;
            }
        }
    }
    wp->routine_0 = 1;
    wp->color_40  = 0x2C808080;
    wp->value_D   = 0x78;
    stcom22_lift_main(wp);
}

void stcom22_lift_main(STCOM22_WORK *wp)
{
    stcom22_lift_state_tbl[wp->routine_1](wp);
    Solid_set(wp, 5, -1, 0);
}

void stcom22_lift_erase(STCOM22_WORK *wp)
{
    Close_WORK_50(wp);
}

void stcom22_lift_wait(STCOM22_WORK *wp)
{
    STCOM22_PL_WORK *pl;
    STCOM22_CTL *ctl;
    sint32 moji;

    pl  = STCOM22_PL;
    ctl = &wp->matrix.f.ctl;
    if (Game_work.value_50 == 0x13 && Sce_flag_test(0x64B))
    {
        return;
    }
    if (wp->routine_2 == 1 || !Sce_flag_test(0x49))
    {
        moji = Moji_flag;
    }
    else
    {
        moji = 0;
    }
    if (wp->routine_2 == 0)
    {
        if (pl->rotation.y > ((ctl->rot.y + 0x620) & 0xFFF) &&
            pl->rotation.y < ((ctl->rot.y + 0x9E0) & 0xFFF) && pl->target_184 == wp)
        {
            wp->routine_2  = 1;
            pl->target_184 = NULL;
            pl->flags_bd |= 0x40;
            if (Game_work.value_50 == 0xE || Game_work.value_50 == 0x14)
            {
                MojiTaskExec2(0, 0x13);
            }
            else if (wp->value_5 == 0)
            {
                MojiTaskExec2(0, 0x17);
            }
            else if (!Sce_flag_test(0x49))
            {
                MojiTaskExec2(0, 6);
            }
        }
        return;
    }
    if (moji < 0)
    {
        return;
    }
    if ((moji & 0xFF) == 0)
    {
        if (Player_control_off(pl) == 0)
        {
            return;
        }
        if (Game_work.value_50 == 0xE || Game_work.value_50 == 0x14 || STCOM_STAGE_ROOM == 0x13)
        {
            wp->routine_1 = 1;
            wp->value_D   = -0x61;
            wp->value_E *= -1;
            Sound_call2(0x178, &wp->pos_38);
            return;
        }
        if (Sce_flag_test(0x49))
        {
            if ((wp->value_5 & 0xF) == 2)
            {
                Player_control_off(pl);
                pl->routine_0 = 3;
                pl->routine_1 = 1;
                pl->flags_bd |= 0x10;
                pl->pos_438.x   = pl->position.x;
                pl->pos_438.y   = pl->position.y;
                pl->pos_438.z   = pl->position.z;
                pl->fixed_428.x = pl->pos_438.x << 16;
                pl->fixed_428.y = pl->pos_438.y << 16;
                pl->fixed_428.z = pl->pos_438.z << 16;
                pl->rot_440.x   = 0;
                pl->rot_440.y   = pl->rotation.y;
                pl->rot_440.z   = 0;
                pl->value_448   = 0;
                if (wp->value_5 & 0xF0)
                {
                    if (Sce_flag_test(0x6B))
                    {
                        wp->value_E   = 4;
                        wp->routine_1 = 2;
                        pl->rot_440.y = 0x7FF;
                        Sound_call2(0x176, &wp->pos_38);
                    }
                    else
                    {
                        wp->value_E = 0xC;
                        Sce_flag_on(0x6B);
                        MojiTaskExec2(0, 0x13);
                        wp->routine_1 = 5;
                        pl->rot_440.y = 0x7FF;
                    }
                }
                else
                {
                    wp->value_E   = 0xC;
                    wp->routine_1 = 2;
                    Sound_call2(0x176, &wp->pos_38);
                }
            }
            else
            {
                wp->value_E   = -0xC;
                wp->routine_1 = 1;
                Sound_call2(0x178, &wp->pos_38);
            }
            return;
        }
    }
    pl->flags_bd &= ~0x40;
    wp->routine_2 = 0;
}

void stcom22_lift_move(STCOM22_WORK *wp)
{
    sint32 diff;
    STCOM_PL_WORK *pl;

    pl = &Player_work;

    if (Game_work.value_50 == 0xE || Game_work.value_50 == 0x14 || STCOM_STAGE_ROOM == 0x13)
    {
        if (wp->value_D != 0x30)
        {
            wp->pos_38.y += wp->value_E;
            wp->value_D--;
        }
        else
        {
            Fade_start(10);
            wp->routine_1 = 3;
        }
        return;
    }
    wp->pos_38.y += wp->value_E;
    if ((wp->value_5 & 0xF0) == 0)
    {
        diff = wp->pos_38.y - wp->matrix.f.ctl.value;
        if (STCOM_ABS(diff) >= 0x2E0)
        {
            wp->pos_38.y  = wp->matrix.f.ctl.value - 0x2E0;
            wp->routine_1 = 0;
            pl->flags_bd &= ~0x40;
            wp->routine_2 = 0;
            Sound_call2(0x179, &wp->pos_38);
            wp->value_5 = (wp->value_5 & 0xF0) | 2;
            if (wp->value_B == 0)
            {
                STCOM22_GAME->value_196 = wp->pos_38.y;
            }
            else
            {
                STCOM22_GAME->value_198 = wp->pos_38.y;
            }
        }
    }
    else if (wp->pos_38.y <= wp->matrix.f.ctl.value)
    {
        wp->pos_38.y += (wp->pos_38.y - wp->matrix.f.ctl.value) + 0x10;
        wp->routine_1 = 0;
        pl->flags_bd &= ~0x40;
        wp->routine_2 = 0;
        Sound_call2(0x179, &wp->pos_38);
        wp->value_5             = (wp->value_5 & 0xF0) | 2;
        STCOM22_GAME->value_19A = 0;
    }
}

void stcom22_lift_carry(STCOM22_WORK *wp)
{
    STCOM22_PL_WORK *pl;
    STCOM22_CTL *ctl;
    sint32 diff;

    pl  = STCOM22_PL;
    ctl = &wp->matrix.f.ctl;
    if (Game_work.value_50 == 0xE || Game_work.value_50 == 0x14 || STCOM_STAGE_ROOM == 0x13)
    {
        wp->pos_38.y += wp->value_E;
        pl->pos_438.y += wp->value_E;
        pl->fixed_428.y = pl->pos_438.y << 16;
        if (wp->pos_38.y >= ctl->value)
        {
            Player_control_on(pl);
            pl->flags_bd &= ~0x40;
            wp->pos_38.y  = ctl->value;
            wp->routine_1 = 0;
            wp->routine_2 = 0;
            Sound_call2(0x177, &wp->pos_38);
        }
    }
    else if ((wp->value_5 & 0xF0) == 0)
    {
        wp->pos_38.y += wp->value_E;
        STCOM22_PL->pos_438.y += wp->value_E;
        STCOM22_PL->fixed_428.y = STCOM22_PL->pos_438.y << 16;
        if (wp->pos_38.y >= wp->matrix.f.ctl.value)
        {
            Player_control_on(pl);
            wp->routine_1 = 0;
            STCOM22_PL->flags_bd &= ~0x40;
            wp->routine_2 = 0;
            wp->value_5   = (wp->value_5 & 0xF0) | 1;
            Sound_call2(0x177, &wp->pos_38);
            if (wp->value_B == 0)
            {
                STCOM22_GAME->value_196 = 0;
            }
            else
            {
                STCOM22_GAME->value_198 = 0;
            }
        }
    }
    else
    {
        if (STCOM22_PL->rotation.y == 0x7FF)
        {
            wp->pos_38.y += wp->value_E;
            STCOM22_PL->pos_438.y += wp->value_E;
            STCOM22_PL->fixed_428.y = STCOM22_PL->pos_438.y << 16;
        }
        diff = wp->pos_38.y - wp->matrix.f.ctl.value;
        if (STCOM_ABS(diff) >= 0x460)
        {
            Player_control_on(pl);
            wp->routine_1 = 0;
            STCOM22_PL->flags_bd &= ~0x40;
            wp->routine_2           = 0;
            STCOM22_GAME->value_19A = wp->pos_38.y;
            wp->value_5             = (wp->value_5 & 0xF0) | 1;
            Sound_call2(0x177, &wp->pos_38);
        }
    }
}

void stcom22_lift_exit(STCOM22_WORK *wp)
{
    STCOM22_ENTRY *entry;

    entry           = &Room_entry;
    Room_entry_mode = 1;
    Sound_call2(0x179, &wp->pos_38);
    if (Game_work.value_50 == 0xE)
    {
        Room_entry_stage  = 0xC;
        Room_entry_dest_x = 0xBEC;
        Room_entry_dest_y = -1;
        Room_entry_room   = 0;
        Room_entry_dest_z = 0x13FD;
        Room_entry_rot    = 0;
    }
    else if (Game_work.value_50 == 0x14)
    {
        Room_entry_stage  = 0xB;
        Room_entry_room   = 2;
        Room_entry_dest_x = -0x200;
        Room_entry_dest_y = -0x101;
        Room_entry_dest_z = -0x271;
        Room_entry_rot    = 0;
    }
    else if (STCOM22_GAME->value_7B != 0)
    {
        Room_entry_stage  = 0x13;
        Room_entry_room   = 0xC;
        Room_entry_dest_y = -1;
        Room_entry_dest_z = -0x1C0;
        Room_entry_dest_x = 0;
        Room_entry_rot    = 0x800;
    }
    else
    {
        Room_entry_stage  = 0xA;
        Room_entry_dest_x = -0x1A00;
        Room_entry_dest_y = -0x601;
        Room_entry_room   = 0;
        Room_entry_dest_z = 0x17E0;
        Room_entry_rot    = 0;
    }
    entry->fade_out = 0xFF;
    entry->flags15  = 0;
    entry->fade_in  = 2;
    wp->routine_1++;
}

void stcom22_lift_exit_wait(STCOM22_WORK *wp)
{
    // Never used; it reserves retail's frame.
    sint32 unused;

    if (Room_entry_mode == 2 && Fade_busy == 0)
    {
        Room_entry_mode++;
        Player_control_on(&Player_work);
    }
}

void stcom22_lift_carry_start(STCOM22_WORK *wp)
{
    if (!(Moji_flag & 0x8000000))
    {
        wp->value_E   = 4;
        wp->routine_1 = 2;
        Sound_call2(0x176, &wp->pos_38);
        MojiTaskExec2(0, 0x1B);
    }
}

// The crate: 30 frames after the player stands on it, it breaks into pieces.
void stcom22_crate(STCOM22_WORK *wp)
{
    stcom22_crate_tbl[wp->routine_0](wp);
}

void stcom22_crate_init(STCOM22_WORK *wp)
{
    wp->flags_0 |= 6;
    STCOM22_IDENTITY(&wp->matrix);
    wp->matrix.f.ctl.rot.x = 0;
    wp->matrix.f.ctl.rot.y = 0;
    wp->matrix.f.ctl.rot.z = 0;
    RotMatrixYXZ(&wp->matrix.f.ctl.rot, &wp->matrix.m);
    Model_work_init(wp, &wp->variant_3);
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->color_40  = 0x2C808080;
    stcom22_crate_main(wp);
}

void stcom22_crate_main(STCOM22_WORK *wp)
{
    stcom22_crate_state_tbl[wp->routine_1](wp);
}

void stcom22_crate_erase(STCOM22_WORK *wp)
{
    Close_WORK_50(wp);
}

void stcom22_crate_wait(STCOM22_WORK *wp)
{
    if (Player_work.value_76 != 0 && Player_work.value_C0 == wp)
    {
        wp->routine_1 = 1;
        wp->variant_3 = 2;
        Sound_call2(0x113, &wp->pos_38);
        Model_work_init(wp, &wp->variant_3);
        wp->value_D = 0x1E;
    }
    Solid_set(wp, 5, -1, 0);
}

void stcom22_crate_break(STCOM22_WORK *wp)
{
    STCOM_SVECTOR pos;

    if (wp->value_D != 0)
    {
        wp->value_D--;
        Solid_set(wp, 5, -1, 0);
        return;
    }
    pos = wp->pos_38;
    pos.y -= 0x301;
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = wp->pos_38.x;
    pos.z = wp->pos_38.z;
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = wp->pos_38.x;
    pos.z = wp->pos_38.z;
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x = wp->pos_38.x;
    pos.z = wp->pos_38.z;
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    Ride_clear(wp);
    if (wp->value_5 != 0)
    {
        Sce_flag_on(0x60C);
    }
    wp->routine_0 = 2;
    Sound_call2(0x114, &wp->pos_38);
}

// Same code as stcom22_crate (variant 2: the broken crate's model).
void stcom22_crate2(STCOM22_WORK *wp)
{
    stcom22_crate_tbl[wp->routine_0](wp);
}

void stcom22_func_142C(void)
{
}

// The lever.
void stcom22_lever(STCOM22_WORK *wp)
{
    STCOM_FIXED_VECTOR scale;

    stcom22_lever_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->matrix.f.ctl.rot, &wp->matrix.m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(&wp->matrix.m, &scale);
}

void stcom22_lever_init(STCOM22_WORK *wp)
{
    STCOM_SVECTOR pos;

    wp->flags_0 |= 6;
    wp->matrix.f.ctl.rot.x = 0;
    wp->matrix.f.ctl.rot.y = 0;
    wp->matrix.f.ctl.rot.z = 0;
    Model_work_init(wp, &wp->variant_3);
    wp->routine_0 = 1;
    wp->color_40  = 0x2C808080;
    wp->value_D   = 0x28;
    wp->routine_1 = 0;
    wp->value_E   = 0x78;
    if (wp->value_C == 0)
    {
        pos.x = -0x900;
        pos.y = -0x12B;
        pos.z = -0x2300;
        Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x61302);
    }
    else
    {
        pos.x = -0x1700;
        pos.y = -0x2AB;
        pos.z = -0x2300;
        Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x61402);
    }
}

void stcom22_lever_main(STCOM22_WORK *wp)
{
    stcom22_lever_state_tbl[wp->routine_1](wp);
}

void stcom22_lever_wait(STCOM22_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_FIXED_VECTOR fixed;
    STCOM_SVECTOR pos;

    pl = &Player_work;
    if (Calc_distance(&pl->position, &wp->pos_38) < 0x384)
    {
        fixed.x = wp->pos_38.x << 16;
        fixed.y = wp->pos_38.y << 16;
        fixed.z = wp->pos_38.z << 16;
        if (Angle_ck(&fixed, wp->matrix.f.ctl.rot.y + 0x400, 0x100, &pl->position_fixed,
                     Player_work.rotation.y, 0x800))
        {
            wp->routine_1 = 1;
            if (wp->value_C == 0)
            {
                pos.x = -0x900;
                pos.y = -0x12B;
                pos.z = -0x2300;
                Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x60302);
            }
            else
            {
                pos.x = -0x1700;
                pos.y = -0x2AB;
                pos.z = -0x2300;
                Map_obj_model_swap(Scr_map_cell_get(2, &pos), 0x60402);
            }
            Sound_call2(0x175, &wp->pos_38);
        }
    }
}

void stcom22_lever_pull(STCOM22_WORK *wp)
{
    wp->matrix.f.ctl.rot.z = (wp->matrix.f.ctl.rot.z - 0x50) & 0xFFF;
    if (wp->matrix.f.ctl.rot.z <= 0xC00)
    {
        wp->matrix.f.ctl.rot.z = 0xC00;
        wp->routine_1          = 2;
    }
}

void stcom22_func_1728(void)
{
}

void stcom22_lever_erase(STCOM22_WORK *wp)
{
    Close_WORK_50(wp);
}

void stcom22_func_1750(void)
{
}

// The button: a hit squashes it for 0x80 frames and sets its scene flag (by value_5).
void stcom22_button(STCOM22_WORK *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR scale;

    stcom22_button_tbl[wp->routine_0](wp);
    rot.x = 0;
    rot.y = 0;
    rot.z = 0;
    RotMatrixYXZ(&rot, &wp->matrix.m);
    scale.x = 0x1000;
    scale.y = wp->matrix.f.ctl.value;
    scale.z = 0x1000;
    ScaleMatrix(&wp->matrix.m, &scale);
}

void stcom22_button_init(STCOM22_WORK *wp)
{
    wp->flags_0 |= 6;
    STCOM22_IDENTITY(&wp->matrix);
    Model_work_init(wp, &wp->variant_3);
    wp->routine_0          = 1;
    wp->routine_1          = 0;
    wp->routine_2          = 0;
    wp->color_40           = 0x2C808080;
    wp->matrix.f.ctl.value = 0x1000;
}

void stcom22_button_main(STCOM22_WORK *wp)
{
    STCOM_SVECTOR pos;
    sint32 *hit;

    hit = &wp->u_48.hit;
    if (wp->u_48.hit != 0)
    {
        wp->routine_1 = 1;
    }
    pos = wp->pos_38;
    pos.y -= 0x28;
    pos.z -= 0x80;
    Set_Atari(&pos, 0x3C, 0, 0xC000, wp->index_1, hit, 0x4000000, 0, 0x80);
    stcom22_button_state_tbl[wp->routine_1](wp);
    wp->u_48.hit = 0;
}

void stcom22_button_erase(STCOM22_WORK *wp)
{
    Close_WORK_50(wp);
}

void stcom22_func_1954(void)
{
}

void stcom22_button_press(STCOM22_WORK *wp)
{
    STCOM22_CTL *ctl;

    ctl = &wp->matrix.f.ctl;
    if (wp->value_5 == 0)
    {
        if (!Sce_flag_test(0x605))
        {
            Sound_call2(0x11E, &wp->pos_38);
        }
        Sce_flag_on(0x605);
    }
    else if (wp->value_5 == 1)
    {
        if (!Sce_flag_test(0x606))
        {
            Sound_call2(0x11E, &wp->pos_38);
        }
        Sce_flag_on(0x606);
    }
    else if (wp->value_5 == 2)
    {
        if (!Sce_flag_test(0x604))
        {
            Sound_call2(0x11E, &wp->pos_38);
        }
        Sce_flag_on(0x604);
    }
    ctl->value    = 0x10;
    wp->routine_1 = 2;
    wp->value_B   = 0x80;
}

void stcom22_button_wait(STCOM22_WORK *wp)
{
    if (wp->value_B != 0)
    {
        wp->value_B--;
    }
    else
    {
        wp->matrix.f.ctl.value = 0x1000;
        wp->routine_1          = 0;
        if (wp->value_5 == 0)
        {
            Sce_flag_off(0x605);
        }
        else if (wp->value_5 == 1)
        {
            Sce_flag_off(0x606);
        }
        else if (wp->value_5 == 2)
        {
            Sce_flag_off(0x604);
        }
    }
}

// The barrier: once the button's flag is set it asks, and on a yes it sinks away.
void stcom22_barrier(STCOM22_WORK *wp)
{
    STCOM_SVECTOR rot;
    STCOM_FIXED_VECTOR scale;

    stcom22_barrier_tbl[wp->routine_0](wp);
    rot.x = 0;
    rot.y = 0x400;
    rot.z = 0;
    RotMatrixYXZ(&rot, &wp->matrix.m);
    scale.x = 0x1000;
    scale.y = wp->matrix.f.ctl.value;
    scale.z = 0x1000;
    ScaleMatrix(&wp->matrix.m, &scale);
}

void stcom22_barrier_init(STCOM22_WORK *wp)
{
    STCOM22_CTL *ctl;
    STCOM22_WORK *gate;

    wp->flags_0 |= 6;
    STCOM22_IDENTITY(&wp->matrix);
    ctl = &wp->matrix.f.ctl;
    if (Game_work.value_50 == 0xE)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, (uint8 *)&wp->value_C);
    }
    wp->color_40  = 0x2E808080;
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    ctl->value    = 0x1000;
    gate          = Open_WORK_50();
    if (gate != NULL)
    {
        gate->flags_0   = 1;
        gate->kind_2    = 0x16;
        gate->variant_3 = 0;
        gate->value_C   = 0;
        gate->value_D   = 0;
        gate->value_E   = 0;
        gate->value_F   = 0;
        gate->routine_0 = 0;
        gate->routine_1 = 0;
        gate->routine_2 = 0;
        if (Game_work.value_50 == 0xE)
        {
            gate->pos_38.x = 0x4FE;
            gate->pos_38.y = -0x256;
            gate->pos_38.z = 0xB00;
        }
        else
        {
            gate->pos_38.x = -0x100;
            gate->pos_38.y = -0xDC;
            gate->pos_38.z = 0x300;
        }
        wp->u_48.gate = gate;
    }
    stcom22_barrier_main(wp);
}

void stcom22_barrier_main(STCOM22_WORK *wp)
{
    STCOM_SVECTOR pos;
    STCOM_PL_WORK *pl;
    STCOM22_CTL *ctl;
    sint32 flag;

    pos = wp->pos_38;
    pos.y -= 0x96;
    Set_Atari(&pos, 0x96, 0, 0x8000, wp->index_1, &wp->matrix.f.ctl.rot, 0x4000001, 0, 0x80);
    pl  = &Player_work;
    ctl = &wp->matrix.f.ctl;
    if (wp->routine_2 == 0 && Sce_flag_test(Game_work.value_50 == 0xE ? 0x608 : 0x605))
    {
        MojiTaskKill();
        MojiTaskExec2(0, 9);
        wp->routine_2 = 1;
        Player_work.flags_bd |= 0x40;
    }
    flag = Game_work.value_50 == 0xE ? 0x60B : 0x608;
    if (wp->routine_2 == 1 && (sint32)Moji_flag >= 0)
    {
        if (Sce_flag_test(flag))
        {
            if ((Moji_flag & 0xFF) == 0)
            {
                if (wp->value_B == 0)
                {
                    Sound_call2(0x17A, &wp->pos_38);
                    wp->value_B++;
                }
                if (ctl->value != 0)
                {
                    ctl->value -= 0x40;
                }
                else
                {
                    wp->routine_0 = 2;
                    pl->flags_bd &= ~0x40;
                    if (Game_work.value_50 == 0xE)
                    {
                        Sce_flag_on(0x1E);
                    }
                    else
                    {
                        Sce_flag_on(0x27);
                    }
                    wp->u_48.gate->routine_0 = 2;
                    Fade_start(8);
                }
            }
            else
            {
                pl->flags_bd &= ~0x40;
                wp->routine_2 = 0;
                if (Game_work.value_50 == 0xE)
                {
                    Sce_flag_off(0x608);
                }
                else if (Game_work.value_50 == 0x14)
                {
                    Sce_flag_off(0x605);
                }
            }
        }
        else
        {
            pl->flags_bd &= ~0x40;
            wp->routine_2 = 0;
            if (Game_work.value_50 == 0xE)
            {
                Sce_flag_off(0x608);
            }
            else if (Game_work.value_50 == 0x14)
            {
                Sce_flag_off(0x605);
            }
        }
    }
}

void stcom22_barrier_erase(STCOM22_WORK *wp)
{
    Close_WORK_50(wp);
}
