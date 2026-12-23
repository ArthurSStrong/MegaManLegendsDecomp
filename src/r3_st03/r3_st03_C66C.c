#include "common.h"
#include "st03.h"

#ifdef __wasm32__
void Sce_flag_off(sint32 flag);
#endif

void st03_em24_01_move(STAGE_OBJ *wp)
{
    st03_em24_01_tbl[wp->routine_0](wp);
}

#ifdef __wasm32__
void st03_em24_01_main(ST03_ACTOR *wp);
#endif

void st03_em24_01_init(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    wp->flags_0 |= 2;
    ctl = &wp->ctl;
    if (wp->variant_3 != 0)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->scale.words[0]       = 0x021A021A;
    wp->scale.words[1]       = 0x21A;
    wp->scale.v.pad          = 0x4210;
    ctl->flags_0             = 0;
    *(uint32 *)&ctl->timer_4 = 0;
    st03_em24_01_origin      = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &st03_em24_01_origin, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->box_78                = (sint32)st03_em24_01_box;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->data_10               = NULL;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st03_em24_01_main(wp);
}

void st03_em24_01_main(ST03_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st03_em24_01_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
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
    Solid_set(wp, 3, -1, 0);
}

void st03_em24_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st03_em24_01_action_0(STAGE_OBJ *wp)
{
    uint8 temp_v0;

    temp_v0 = wp->routine_2;
    if (temp_v0 == 0)
    {
        wp->routine_2 = temp_v0 + 1;
        wp->anim_AC   = 0;
    }
}

void st03_em24_01_action_1(ST03_ACTOR *wp)
{
    sint32 dx;
    sint32 dz;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x2C;
            wp->turn_64      = 0x20;
            wp->ctl.target_C = Obj_id_work(wp->timer_C)->position;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &wp->ctl.target_C, wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_flag_A6 == 1)
            {
                Sound_call(0x10A, 0, 0);
            }
            dx = wp->position.x - wp->ctl.target_C.x;
            dz = wp->position.z - wp->ctl.target_C.z;
            if (dx * dx + dz * dz < 0x800)
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->turn_64      = 0;
                wp->routine_2++;
                Sce_flag_on(0x606);
            }
            break;
        case 2:
            break;
    }
}

void st03_em24_01_stcom37_talk(ST03_OBJ *wp)
{
    sint32 temp_v1;
    uint8 temp_a1;

    temp_a1 = wp->routine_2;
    temp_v1 = temp_a1 & 0xFF;
    switch (temp_v1)
    {
        case 0:
            wp->routine_2 = temp_a1 + 1;
            wp->anim_AC   = 0;
        case 1:
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
                return;
            }
            return;
        case 2:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2 = temp_a1 - 1;
                wp->anim_AC   = 0;
            }
            break;
    }
}

void st03_em24_04_move(ST03_ACTOR *wp)
{
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 2;
            Model_work_init(wp, NULL);
            wp->scale.words[0] = 0x021A021A;
            wp->scale.words[1] = 0x21A;
            wp->box_78         = 0;
            wp->data_10        = NULL;
            wp->scale.v.pad    = 0x4210;
            wp->velocity.v.x   = 0;
            wp->velocity.v.y   = 0;
            wp->velocity.v.z   = 0;
            wp->accel_4C.x     = 0;
            wp->accel_4C.y     = 0;
            wp->accel_4C.z     = 0;
            EM_Char_Set(wp, wp->value_E, 0);
            wp->value_D = 0;
            wp->routine_0++;
            break;
        case 1:
            if (wp->velocity.v.x != 0)
            {
                if (!(ST03_FRAME & 7))
                {
                    Sound_call2(0x10B, &wp->position);
                }
                Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            }
            if (wp->value_D == 0)
            {
                EM_Char_Move(wp);
            }
            else
            {
                EM_Char_Set(wp, wp->value_E, 0);
                wp->value_D = 0;
            }
            Model_Shadow_Trans(wp, 0x30, 0x200, 0);
            break;
    }
}

void st03_em24_05_move(ST03_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st03_em24_05_run(wp);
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

void st03_em24_05_run(ST03_ACTOR *wp)
{
    STCOM_FIXED_VECTOR unused; // never used: retail's frame reserves it
    sint16 turn;

    switch (wp->routine_0)
    {
        case 0:
            st03_em24_05_init(wp);
            EM_Char_Set(wp, 1, 0);
            wp->routine_1 = 0;
            wp->routine_2 = 0x46;
            wp->routine_0++;
            break;
        case 1:
            Obj_pos_set(wp, 0x50, 0, 0);
            st03_em24_05_step_sound(wp);
            if (--wp->routine_2 == 0)
            {
                EM_Char_Set(wp, 8, 0);
                MojiTaskExec2(0, 0xB1);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000))
            {
                EM_Char_Set(wp, 8, 0);
                MojiTaskExec2(0, 0xB2);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                Sce_script_next();
                wp->routine_0++;
            }
            break;
        case 4:
            if (Scene_work.u_8.b.sub_no == 2)
            {
                EM_Char_Set(wp, 8, 0);
                MojiTaskExec2(0, 0xB4);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 5:
            if (!(Moji_flag & 0x8000000))
            {
                Sce_script_next();
                wp->routine_0++;
            }
            break;
        case 6:
            if (Scene_work.u_8.b.sub_no == 4)
            {
                EM_Char_Set(wp, 8, 0);
                MojiTaskExec2(0, 0xB6);
                wp->routine_1 = 0;
                wp->routine_0++;
            }
            break;
        case 7:
            if (!(Moji_flag & 0x8000000))
            {
                EM_Char_Set(wp, 1, 0);
                wp->routine_1 = 0;
                wp->routine_2 = 0x3C;
                wp->routine_0++;
            }
            break;
        case 8:
            turn           = Muku_angle(0x834, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (turn == 0)
            {
                wp->routine_0++;
            }
            // fall through
        case 9:
            Obj_pos_set(wp, 0x50, 0, 0);
            st03_em24_05_step_sound(wp);
            if (--wp->routine_2 == 0)
            {
                Sce_script_next();
                wp->routine_0 = 0xA;
            }
            break;
        case 10:
            Close_EM_WORK(wp);
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st03_em24_05_init(ST03_ACTOR *wp)
{
    sint16 y;

    wp->turn_64 = 0x40;
    wp->flags_0 |= 2;
    Model_work_init(wp, &wp->variant_3);
    wp->scale.words[0]   = 0x021A021A;
    wp->scale.words[1]   = 0x21A;
    wp->scale.v.pad      = 0x4210;
    wp->box_78           = 0;
    y                    = Scr_height_check(wp);
    wp->position.y       = y;
    wp->position_fixed.y = y << 0x10;
    wp->life_6E          = 0;
    wp->life_max_B0      = 0;
    wp->life_prev_B2     = 0;
    EM_Char_Set(wp, 0, 0);
    wp->routine_1 = 0;
}

void st03_em24_05_step_sound(ST03_ACTOR *wp)
{
    if (wp->frame_A4 == 7 || wp->frame_A4 == 0x17)
    {
        Sound_call2(0x10C, &wp->position);
    }
}

void st03_em25_01_move(STAGE_OBJ *wp)
{
    st03_em25_01_tbl[wp->routine_0](wp);
}

void st03_em25_01_init(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    wp->flags_0 |= 2;
    ctl = &wp->ctl;
    Model_work_init(wp, NULL);
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    wp->scale.v.pad          = 0x4210;
    ctl->flags_0             = 0;
    *(uint32 *)&ctl->timer_4 = 0;
    st03_em25_01_origin      = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &st03_em25_01_origin, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E           = 0x80;
    wp->life_max_B0       = 0x80;
    wp->life_prev_B2      = 0x80;
    wp->box_78            = (sint32)st03_em25_01_box2;
    wp->rotation.x        = 0;
    wp->rotation.z        = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->data_10           = st03_em25_01_box;
    if (wp->variant_3 == 0)
    {
        wp->routine_0 = 1;
        wp->routine_1 = 0;
    }
    else
    {
        wp->routine_0 = 1;
        wp->routine_1 = 5;
    }
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st03_em25_01_main(wp);
}

void st03_em25_01_main(ST03_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st03_em25_01_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        if (wp->routine_1 == 0)
        {
            wp->routine_1 = 0;
        }
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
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
    Solid_set(wp, 3, -1, 0);
}

void st03_em25_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st03_em25_01_action_0(ST03_ACTOR *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->routine_2++;
        wp->anim_AC = 0;
    }
}

void st03_em25_01_action_2(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            wp->turn_64 = 0x20;
            // fall through
        case 1:
            ctl->target_C  = Obj_id_work(wp->timer_C)->position;
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            break;
    }
}

void st03_em25_01_action_4(ST03_ACTOR *wp)
{
    STCOM_PL_WORK *pl;
    ST03_ACTOR_CTL *ctl;
    sint32 turn;

    pl  = &Player_work;
    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            wp->turn_64 = 0x20;
            // fall through
        case 1:
            ctl->target_C  = pl->position;
            turn           = Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if ((sint16)turn != 0)
            {
                break;
            }
            wp->anim_AC = 0;
            wp->routine_2++;
            // fall through
        case 2:
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2--;
                wp->anim_AC = 0;
            }
            break;
    }
}

void st03_em25_01_action_1(ST03_ACTOR *wp)
{
    sint32 dx;
    sint32 dz;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x30;
            wp->turn_64      = 0x20;
            wp->ctl.target_C = Obj_id_work(wp->timer_C)->position;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &wp->ctl.target_C, wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_flag_A6 == 1)
            {
                Sound_call(0x10D, 0, 0);
            }
            dx = wp->position.x - wp->ctl.target_C.x;
            dz = wp->position.z - wp->ctl.target_C.z;
            if (dx * dx + dz * dz < 0x800)
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->turn_64      = 0;
                wp->routine_2++;
                Sce_flag_on(0x606);
            }
            break;
        case 2:
            break;
    }
}

void st03_em25_01_stcom37_talk(ST03_OBJ *wp)
{
    sint32 temp_v1;
    uint8 temp_a1;

    temp_a1 = wp->routine_2;
    temp_v1 = temp_a1 & 0xFF;
    switch (temp_v1)
    {
        case 0:
            wp->routine_2 = temp_a1 + 1;
            wp->anim_AC   = 0;
        case 1:
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
                return;
            }
            return;
        case 2:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2 = temp_a1 - 1;
                wp->anim_AC   = 0;
            }
            break;
    }
}

void st03_em25_01_action_5(ST03_ACTOR *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_2)
    {
        case 0:
            if (Player_work.target_184 == wp)
            {
                Sce_flag_on(0x604);
                Player_work.target_184 = NULL;
                wp->routine_3          = 0x10;
                wp->anim_AC            = 0;
                wp->routine_2++;
                wp->turn_64 =
                    (uint32)STCOM_ABS(Muku(&wp->position, &pl->position, wp->rotation.y, 0x800)) >>
                    3;
                wp->velocity.v.x = 0;
                wp->velocity.v.y = 0;
                wp->velocity.v.z = 0;
            }
            break;
        case 1:
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64)) &
                0xFFF;
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
            }
            break;
        case 2:
            wp->rotation.y =
                (wp->rotation.y + Muku(&wp->position, &pl->position, wp->rotation.y, wp->turn_64)) &
                0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0;
                wp->routine_2--;
            }
            break;
    }
}

void st03_em26_01_move(STAGE_OBJ *wp)
{
    st03_em26_01_tbl[wp->routine_0](wp);
}

#ifdef __wasm32__
void st03_em26_01_main(ST03_ACTOR *wp);
#endif

void st03_em26_01_init(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    wp->flags_0 |= 2;
    ctl = &wp->ctl;
    if (wp->variant_3 != 0)
    {
        Model_work_init(wp, &wp->variant_3);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->scale.words[0]       = 0x01D701D7;
    wp->scale.words[1]       = 0x1D7;
    wp->scale.v.pad          = 0x4210;
    ctl->flags_0             = 0;
    *(uint32 *)&ctl->timer_4 = 0;
    st03_em26_01_origin      = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &st03_em26_01_origin, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->box_78                = (sint32)st03_em26_01_box;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->data_10               = NULL;
    wp->routine_0             = 1;
    wp->routine_1             = 3;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st03_em26_01_main(wp);
}

void st03_em26_01_main(ST03_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st03_em26_01_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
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
    Solid_set(wp, 3, -1, 0);
}

void st03_em26_01_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st03_em26_01_action_0(STAGE_OBJ *wp)
{
    uint8 temp_v0;

    temp_v0 = wp->routine_2;
    if (temp_v0 == 0)
    {
        wp->routine_2 = temp_v0 + 1;
        wp->anim_AC   = 0;
    }
}

void st03_em26_01_action_1(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 dx;
    sint32 dz;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC        = 1;
            wp->velocity.v.x   = 0x3C;
            wp->turn_64        = 0x20;
            wp->ctl.target_C.x = -0xBBB;
            wp->ctl.target_C.y = -1;
            wp->ctl.target_C.z = 0x53B;
            // fall through
        case 1:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_flag_A6 == 1)
            {
                Sound_call(0x10C, 0, 0);
            }
            dx = wp->position.x - ctl->target_C.x;
            dz = wp->position.z - ctl->target_C.z;
            if (dx * dx + dz * dz < 0x800)
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->turn_64      = 0;
                wp->routine_2++;
                Sce_flag_on(0x606);
            }
            break;
        case 2:
            if (Moji_flag & 0x200000)
            {
                wp->routine_2++;
                wp->anim_AC = 8;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2--;
                wp->anim_AC = 0;
            }
            break;
    }
}

void st03_em26_01_action_2(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;
    sint32 turn;
    sint32 dx;
    sint32 dz;

    ctl = &wp->ctl;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC      = 1;
            wp->velocity.v.x = 0x3C;
            wp->turn_64      = 0x20;
            wp->routine_2++;
            ctl->target_C = Obj_id_work(wp->timer_C)->position;
            // fall through
        case 1:
            turn           = Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + turn) & 0xFFF;
            if (wp->step_flag_A6 == 1)
            {
                Sound_call(0x10C, 0, 0);
            }
            if ((sint16)turn == 0)
            {
                Sce_flag_on(0x606);
                wp->routine_2++;
            }
            break;
        case 2:
            wp->routine_2++;
            ctl->target_C = Obj_id_work(wp->value_D)->position;
            // fall through
        case 3:
            wp->rotation.y = (wp->rotation.y +
                              Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
            if (wp->step_flag_A6 == 1)
            {
                Sound_call(0x10C, 0, 0);
            }
            dx = wp->position.x - ctl->target_C.x;
            dz = wp->position.z - ctl->target_C.z;
            if (dx * dx + dz * dz < 0x800)
            {
                wp->anim_AC      = 0;
                wp->velocity.v.x = 0;
                wp->turn_64      = 0;
                wp->routine_2++;
                Sce_flag_on(0x606);
            }
            break;
        case 4:
            break;
    }
}

void st03_em26_01_stcom37_talk(ST03_OBJ *wp)
{
    sint32 temp_v1;
    uint8 temp_a1;

    temp_a1 = wp->routine_2;
    temp_v1 = temp_a1 & 0xFF;
    switch (temp_v1)
    {
        case 0:
            wp->routine_2 = temp_a1 + 1;
            wp->anim_AC   = 0;
        case 1:
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
                return;
            }
            return;
        case 2:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2 = temp_a1 - 1;
                wp->anim_AC   = 0;
            }
            break;
    }
}

void st03_em39_01_move(STAGE_ACTOR *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st03_em39_01_tbl[wp->routine_0](wp);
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

void st03_em39_01_init(ST03_ACTOR *wp)
{
    STAGE_PL_VIEW *pl;
    pl = &STAGE_PL;
    switch (wp->routine_1)
    {
        case 0:
            st03_em39_01_model_init(wp);
            wp->routine_1++;
            break;
        case 1:
            if (st03_stcom04_talk_check(wp) == 0)
            {
                break;
            }
            wp->routine_1++;
            break;
        case 2:
            if (Camera_moving() != 0)
            {
                break;
            }
            Message_event_set(&wp->position, 5, 0, wp->timer_C);
            wp->routine_1++;
            break;
        case 3:
            if (Moji_flag & 0x8000000)
            {
                break;
            }
            Camera_return_resume();
            wp->routine_1++;
            break;
        case 4:
            if (Camera_moving() != 0)
            {
                break;
            }
            if (*(uint8 *)&Moji_flag == 0)
            {
                wp->routine_1++;
                Room_work.routine_4 = 0;
                Sce_flag_off(0x1FF);
            }
            else
            {
                pl->flags_bd &= ~0x40;
                wp->routine_1 = 0;
            }
            pl->flags_0 |= 2;
            break;
    }
    Solid_set(wp, 1, -1, 0);
}

void st03_em39_01_model_init(ST03_VIEW *wp)
{
    sint16 temp_v0;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_64.h[0]  = 0x80;
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->value_158        = 0x02000200;
    wp->u_15C.w[0]       = 0x200;
    wp->u_15C.h[1]       = 0x4210;
    wp->box_78           = 0;
    temp_v0              = Scr_height_check(wp);
    wp->position.y       = temp_v0;
    wp->position_fixed.y = temp_v0 << 0x10;
    wp->life_6E          = 0;
    wp->vec_AC.z         = 0;
    wp->vec_AC.pad       = 0;
    wp->value_10         = (sint32)st03_em39_01_box;
    EM_Char_Set(wp, 3, 0);
    wp->routine_2 = 0;
}

sint32 st03_stcom04_talk_check(ST03_ACTOR *wp)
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
        st03_stcom04_cam_target.x = wp->joint_180[0].x;
        st03_stcom04_cam_target.y = wp->joint_180[0].y - 0x20;
        st03_stcom04_cam_target.z = wp->joint_180[0].z;
        Camera_move_set_pause(&st03_stcom04_cam_target, 0x100,
                              Calc_degree2(&pl->position, &wp->position) + 0x800,
                              Camera_work.height_14);
        return 1;
    }
    return 0;
}
