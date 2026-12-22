#include "common.h"
#include "st05.h"

// The pickup, as ST0E's st0e_pickup_move.
void st05_pickup_move(ST05_PROP_B *wp)
{
    STCOM_MATRIX *m;
    STCOM_FIXED_VECTOR scale;

    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation.v;
    m                       = &wp->matrix;
    wp->ctl.random_2        = rand();
    st05_pickup_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->rotation.v, m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(m, &scale);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x32 - (wp->rotation.v.z >> 6),
                           0x2C0 - (wp->rotation.v.z >> 4) * 3, 0);
    }
    if ((wp->flags_0 & 1) && (wp->ctl.flags_0 & 2))
    {
        wp->position.y -= 0x20;
        wp->position_fixed.y = wp->position.y << 16;
        Set_Atari(&wp->position, 0x20, 0, 0x8000, wp->work_id_1, &wp->ctl.hit_8, 0x4880000, 0,
                      0x80);
        wp->position.y += 0x20;
        wp->position_fixed.y = wp->position.y << 16;
    }
}

void st05_pickup_init(ST05_PROP_B *wp)
{
    STCOM_MATRIX *m;
    STCOM_FIXED_VECTOR scale;

    wp->pos_AC            = wp->position;
    wp->rotation.words[0] = 0;
    wp->rotation.words[1] = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->spin_64.w         = 0;
    wp->value_70          = 0;
    wp->air_word_74       = 0;
    wp->rotation.v.x      = 0x400;
    wp->rotation.v.z      = 0;
    wp->flags_0 |= 6;
    wp->rotation.v.y = (wp->param_C << 9) & 0xE00;
    Model_work_init(wp, NULL);
    m                           = &wp->matrix;
    wp->ctl.flags_0             = 0;
    *(uint32 *)&wp->ctl.timer_4 = 0;
    RotMatrixYXZ(&wp->rotation.v, m);
    scale.x = 0x200;
    scale.y = 0x200;
    scale.z = 0x200;
    ScaleMatrix(m, &scale);
    wp->box_78                = st05_pickup_box;
    wp->value_6E              = 0x400;
    wp->value_10              = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 1;
    *(uint16 *)&wp->routine_2 = 0;
    wp->color_B4              = 0x808080;
}

void st05_pickup_main(STAGE_PROP *wp)
{
    st05_pickup_action_tbl[wp->routine_1](wp);
    wp->position_AC = wp->position;
    if (wp->flags_BC & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->flags_BC &= ~1;
    }
}

void st05_pickup_close(STAGE_OBJ *wp)
{
    Close_SHL_WORK(wp);
}

void st05_pickup_float(ST05_PROP_B *wp)
{
    STCOM_PL_WORK *pl;
    ST05_PROP_CTL *ctl;
    sint32 dx;
    sint32 dy;
    sint32 dz;

    pl  = &Player_work;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->ctl.timer_4 = 0x3C;
            wp->flags_0 |= 2;
            wp->routine_2++;
            // fall through
        case 1:
            if (--ctl->timer_4 < 0)
            {
                wp->velocity.v.y = 0x10;
                wp->routine_2++;
                wp->accel.y  = wp->position.y;
                ctl->timer_4 = 0;
                goto start2;
            }
            wp->position.y -= 2;
            wp->position_fixed.y = wp->velocity.v.y << 12;
            break;
        case 2:
            // The loop note keeps start2 apart from the case label, so jump.c
            // doesn't swap case 1's arms (retail keeps the timer-out block first).
            do
            {
            start2:
                if (ctl->timer_4 == 0x40)
                {
                    ctl->timer_4 = 0;
                }
                if (wp->rotation.v.x != 0)
                {
                    wp->rotation.v.x = (wp->rotation.v.x - 0x10) & 0xFFF;
                }
                wp->rotation.v.y = (wp->rotation.v.y + 0x20) & 0xFFF;
                if (wp->rotation.v.z != 0x400)
                {
                    wp->rotation.v.z = (wp->rotation.v.z + 0x10) & 0xFFF;
                }
                wp->position.y = wp->accel.y + (wp->velocity.v.y * Sin_tbl[ctl->timer_4] >> 12);
                wp->position_fixed.y = wp->velocity.v.y << 12;
                ctl->timer_4         = (ctl->timer_4 + 1) & 0x3F;
            } while (0);
            break;
    }
    dx = wp->position.x - pl->position.x;
    dy = wp->position.y - pl->position.y;
    dz = wp->position.z - pl->position.z;
    if (ST05_ABS(dy) < 0x80 && dx * dx + dz * dz < 0x400)
    {
        Sound_call(5, 0, 0);
        wp->routine_1             = 4;
        *(uint16 *)&wp->routine_2 = 0;
    }
}

void st05_pickup_action_1(uint8 *arg0)
{
    *arg0 &= 0xFD;
}

void st05_pickup_action_5(uint8 *arg0)
{
    *arg0 |= 2;
}

void st05_pickup_bounce(ST05_PROP_B *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->spin_64.h[1] = 0x400;
            wp->flags_0 |= 2;
            // fall through
        case 1:
            wp->velocity.v.x += wp->accel.x;
            wp->velocity.v.y += wp->accel.y;
            wp->velocity.v.z += wp->accel.z;
            wp->position_fixed.x += wp->velocity.v.x << 8;
            wp->position_fixed.y += wp->velocity.v.y << 8;
            wp->position_fixed.z += wp->velocity.v.z << 8;
            Obj_pos_adj_round(&wp->position_fixed, &wp->position);
            if (Scr_collision_check(wp) & 0x1000)
            {
                if (wp->spin_64.h[1] == 0)
                {
                    wp->ctl.flags_0 |= 1;
                }
                wp->accel.x = 0;
                wp->accel.z = 0;
                wp->velocity.v.x >>= 1;
                wp->velocity.v.z >>= 1;
                wp->rotation.v.y = (wp->rotation.v.y + wp->spin_64.h[1]) & 0xFFF;
                wp->spin_64.h[1] -= 0x20;
                wp->ctl.flags_0 |= 2;
            }
            break;
        case 0xFF:
            break;
    }
}

void st05_pickup_drop(ST05_PROP_B *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2    = 1;
            wp->velocity.v.y = -0x32;
            wp->accel.y      = 4;
            wp->flags_0 |= 2;
            // fall through
        case 1:
            wp->position.y += wp->velocity.v.y;
            wp->position_fixed.y = wp->position.y << 16;
            wp->velocity.v.y += wp->accel.y;
            if (Scr_collision_check(wp) & 0x1000)
            {
                wp->routine_2 = 2;
                wp->ctl.flags_0 |= 1;
            }
            break;
        case 0xFF:
            break;
    }
}

void st05_pickup_collect(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        Close_SHL_WORK(wp);
        Sce_flag_on(0x611);
        wp->routine_2++;
    }
}
