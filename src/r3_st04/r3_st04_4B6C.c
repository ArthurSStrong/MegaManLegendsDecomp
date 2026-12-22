#include "common.h"
#include "st04.h"

void st04_em00_01_move(STAGE_WORK *wp)
{
    st04_em00_01_tbl[wp->routine_0](wp);
}

void st04_em00_01_init(ST04_ACTOR *wp)
{
    STCOM_FIXED_VECTOR fixed;
    ST04_ACTOR_CTL *ctl;

    wp->flags_0 |= 2;
    ctl = &wp->ctl2;
    if (wp->variant_3 != 0)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->scale.words[0]        = 0x02000200;
    wp->scale.words[1]        = 0x200;
    wp->scale.v.pad           = 0x4210;
    ctl->flags_0              = 0;
    *(uint32 *)&ctl->timer_4  = 0;
    fixed                     = wp->position_fixed; // unused, but retail copies it
    ctl->target_C.x           = -0xDFC;
    ctl->target_C.z           = 0xB90;
    ctl->target_C.y           = 0;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->life_6E               = 0;
    wp->life_max_B0           = 0;
    wp->life_prev_B2          = 0;
    wp->box_78                = 0;
    wp->data_10               = NULL;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 2, 0);
    Sce_flag_on(0xF);
    st04_em00_01_main(wp);
}

void st04_em00_01_main(ST04_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl2.random_2       = rand();
    st04_em00_01_action_tbl[wp->routine_1](wp);
    if (wp->ctl2.flags_0 & 1)
    {
        Close_EM_WORK(wp);
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl2.flags_0 &= ~1;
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
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    Solid_set(wp, 1, -1, 0x1000000);
}

void st04_em00_01_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

void st04_em00_01_action_0(ST04_ACTOR *wp)
{
    ST04_ACTOR_CTL *ctl;
    sint32 dx;
    sint32 dz;

    ctl = &wp->ctl2;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->velocity.v.x = 0x1C0;
            Message_event_set(&wp->position, 2, 0, wp->timer_C);
            // fall through
        case 1:
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x20)) &
                0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            dx = wp->position.x - ctl->target_C.x;
            dz = wp->position.z - ctl->target_C.z;
            if (dx * dx + dz * dz < 0x800)
            {
                ctl->flags_0 |= 1;
            }
            break;
    }
    if (wp->step_flag_A6 == 1)
    {
        Sound_call(0x112, 0, 0);
    }
    if (Player_work.damage_dir < 0 && !(ctl->flags_0 & 2))
    {
        ctl->flags_0 |= 2;
        MojiTaskExec2(0, 0);
    }
}

void st04_em09_02_move(ST04_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st04_em09_02_variant_tbl[wp->variant_3](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    if (wp->routine_1 != 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        wp->routine_1++;
    }
}

void st04_em09_02_variant_0(ST04_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    sint32 step;

    pl = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            st04_em09_02_init(wp);
            wp->routine_0++;
            break;
        case 1:
            if (st04_stcom04_talk_check(wp))
            {
                wp->routine_0++;
            }
            break;
        case 2:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if ((sint16)step == 0 && !Camera_moving())
            {
                Message_event_set(&wp->position, 3, 0, st04_em09_02_msg_get());
                EM_Char_Set(wp, 8, 0);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 3:
            if (Message_event[0] == 0)
            {
                Camera_return_resume();
                wp->routine_0++;
            }
            break;
        case 4:
            if (!Camera_moving())
            {
                pl->flags_bd &= ~0x40;
                pl->flags_0 |= 2;
                wp->routine_0 = 1;
            }
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st04_em09_02_init(ST04_ACTOR *wp)
{
    sint16 temp_v0;

    wp->turn_64 = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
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
    wp->data_10          = st04_em09_02_box;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

sint32 st04_stcom04_talk_check(ST04_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    if (Player_work.target_184 == wp)
    {
        if ((sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
        {
            wp->turn_64 =
                (uint32) - (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        else
        {
            wp->turn_64 = (sint16)Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) >> 3;
        }
        pl->target_184 = NULL;
        pl->flags_0 &= ~2;
        pl->flags_bd |= 0x40;
        st04_stcom04_cam_target.x = wp->joint_180.x;
        st04_stcom04_cam_target.y = wp->joint_180.y - 0x20;
        st04_stcom04_cam_target.z = wp->joint_180.z;
        Camera_move_set_pause(&st04_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}

sint32 st04_em09_02_msg_get(void)
{
    sint32 script;

    script = 0;
    switch (STAGE_GAME_SCE_NO)
    {
        case 0:
            if (!Sce_flag_test(0x20))
            {
                if (Sce_flag_test(0x60E))
                {
                    script = 0x3F;
                }
                else
                {
                    script = 0x3E;
                }
            }
            else
            {
                script = 0x40;
            }
            break;
        case 1:
        case 2:
            break;
        case 3:
            if (Sce_flag_test(0x211))
            {
                script = 0;
            }
            else if (Sce_flag_test(0x20B))
            {
                script = 0x20;
                Sce_flag_on(0x20C);
            }
            else
            {
                script = 0;
            }
            break;
        case 4:
        case 5:
            break;
    }
    return script;
}
