#include "common.h"
#include "st0d.h"

// Routine 1: when the player reads it, shows its message (by value_D), fades if its flag is set,
// sets its scene flag and, the first time, sends the player to its room (st0d_sign_dest_tbl).
void st0d_sign_read(ST0D_ACTOR *wp, uint16 *bob)
{
    sint32 msg;
    sint32 flag_on;
    sint32 flag;
    ST0D_ENTRY_DEST *dest;
    STCOM_PL_WORK *pl;

    pl      = &Player_work;
    msg     = st0d_sign_msg_tbl[wp->value_D];
    flag_on = st0d_sign_flag_on_tbl[wp->value_D];
    flag    = st0d_sign_flag_tbl[wp->value_D];
    switch (wp->routine_1)
    {
        case 0:
            if (pl->target_184 == wp)
            {
                pl->target_184 = NULL;
                pl->flags_bd |= 0x40;
                wp->routine_1++;
            }
            break;
        case 1:
            if (msg != 0x7FFFFFFF)
            {
                MojiTaskExec2(0, msg);
            }
            wp->routine_1++;
            break;
        case 2:
            if (msg != 0x7FFFFFFF)
            {
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                if (flag != 0x7FFFFFFF)
                {
                    if (Sce_flag_test(flag))
                    {
                        Fade_start(10);
                        wp->routine_1 = 3;
                    }
                    else
                    {
                        wp->value_E   = 0;
                        wp->routine_1 = 4;
                    }
                }
                else
                {
                    wp->routine_1 = 4;
                }
            }
            else if (flag != 0x7FFFFFFF)
            {
                if (Sce_flag_test(flag))
                {
                    Fade_start(10);
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->value_E   = 0;
                    wp->routine_1 = 4;
                }
            }
            else
            {
                wp->routine_1 = 4;
            }
            break;
        case 3:
            if (Fade_busy == 0)
            {
                wp->routine_1++;
            }
            break;
        case 4:
            pl->flags_bd &= ~0x40;
            wp->routine_1++;
            break;
        case 5:
            if (flag_on != 0x7FFFFFFF && (flag == 0x7FFFFFFF || Sce_flag_test(flag)))
            {
                Sce_flag_on(flag_on);
            }
            if (wp->value_E == 1)
            {
                dest = st0d_sign_dest_tbl[wp->value_D];
                if (dest != (ST0D_ENTRY_DEST *)0x7FFFFFFF)
                {
                    STAGE_ENTRY_REQ_PTR->mode     = dest->mode_8;
                    STAGE_ENTRY_REQ_PTR->stage    = dest->stage_9;
                    STAGE_ENTRY_REQ_PTR->room     = dest->room_A;
                    STAGE_ENTRY_REQ_PTR->dest_x   = dest->x_0;
                    STAGE_ENTRY_REQ_PTR->dest_y   = dest->y_2;
                    STAGE_ENTRY_REQ_PTR->dest_z   = dest->z_4;
                    STAGE_ENTRY_REQ_PTR->rot      = dest->rot_6;
                    STAGE_ENTRY_REQ_PTR->flags15  = 0;
                    STAGE_ENTRY_REQ_PTR->fade_out = 0xFF;
                    if (wp->value_D == 4)
                    {
                        STAGE_ENTRY_REQ_PTR->fade_in = 0xFF;
                    }
                    else
                    {
                        STAGE_ENTRY_REQ_PTR->fade_in = 2;
                    }
                }
                Ride_clear(wp);
                Close_SHL_WORK(wp);
            }
            else
            {
                wp->value_E   = 1;
                wp->routine_1 = 0;
            }
            break;
    }
}

// Same code as st0b_moored_boat_move, with ST0D's table.
void st0d_moored_boat_move(STAGE_PROP *wp, uint16 *bob)
{
    STCOM_FIXED_VECTOR scale;
    scale                   = st0d_unit_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0d_moored_boat_tbl[wp->routine_0](wp, bob);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
}

// Same code as st0b_moored_boat_main.
void st0d_moored_boat_main(STAGE_OBJ *wp, uint16 *bob)
{
    if (wp->u_C.b.byte_C == 0)
    {
        wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
        bob[0]++;
    }
    else
    {
        wp->position.y = bob[1];
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

const STCOM_FIXED_VECTOR st0d_orbit_unit_scale = {0x200, 0x200, 0x200, 0};

// Same code as st12_orbit_move.
void st0d_orbit_move(ST0D_ORBITER *wp)
{
    STCOM_FIXED_VECTOR scale;
    ST0D_ORBIT *orbit;
    scale = st0d_orbit_unit_scale;
    orbit = &wp->orbit;
    if (wp->routine_0 == 0)
    {
        wp->orbit.angle_8 = 0x800;
        wp->flags_0 |= 6;
        wp->rotation.x     = 0;
        wp->rotation.z     = 0;
        wp->orbit.x_0      = wp->position.x;
        wp->orbit.y_2      = wp->position.y;
        wp->orbit.z_4      = wp->position.z;
        wp->orbit.radius_C = wp->radius_D * 10;
        if (wp->reverse_F == 0)
        {
            wp->rotation.y    = 0x400;
            wp->orbit.speed_6 = wp->speed_E;
        }
        else
        {
            wp->rotation.y    = 0xC00;
            wp->orbit.speed_6 = -wp->speed_E;
        }
        wp->position.x  = orbit->x_0 + ((orbit->radius_C * rsin(0x800)) >> 12);
        wp->position.z  = orbit->z_4 + ((orbit->radius_C * rcos(0x800)) >> 12);
        wp->position_AC = wp->position;
        if (wp->value_C == 0)
        {
            Model_work_init(wp, NULL);
        }
        else
        {
            Model_work_init2(wp, 0);
        }
        wp->color_B4 = 0x808080;
        wp->routine_0++;
    }
    else
    {
        wp->position_prev       = wp->position;
        wp->position_fixed_prev = wp->position_fixed;
        wp->rotation_prev       = wp->rotation;
        wp->orbit.angle_8       = (wp->orbit.angle_8 + wp->orbit.speed_6) & 0xFFF;
        wp->rotation.y          = (wp->rotation.y + wp->orbit.speed_6) & 0xFFF;
        wp->position.x = wp->orbit.x_0 + ((wp->orbit.radius_C * rsin(wp->orbit.angle_8)) >> 12);
        wp->position.z = wp->orbit.z_4 + ((wp->orbit.radius_C * rcos(wp->orbit.angle_8)) >> 12);
    }
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    RotMatrixYXZ(&wp->rotation, &wp->matrix);
    ScaleMatrix(&wp->matrix, &scale);
    wp->position_AC = wp->position;
}

void st0d_shl25_move(void)
{
}
