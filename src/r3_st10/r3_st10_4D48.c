#include "common.h"
#include "st10.h"

// The villager, as ST04's st04_talker_move.
void st10_talker_move(STAGE_OBJ *wp)
{
    st10_talker_tbl[wp->routine_0](wp);
}

#ifdef __wasm32__
void st10_talker_main(ST10_ACTOR *wp);
#endif

void st10_talker_init(ST10_ACTOR *wp)
{
    STCOM_FIXED_VECTOR fixed;
    ST10_ACTOR_CTL *ctl;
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
    wp->scale.words[0]       = 0x02000200;
    wp->scale.words[1]       = 0x200;
    wp->scale.v.pad          = 0x4210;
    ctl->flags_0             = 2;
    *(uint32 *)&ctl->timer_4 = 0;
    *(uint32 *)&ctl->value_8 = 0;
    fixed                    = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &fixed, wp->rotation.y, 0x100, 0, 0);
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->data_10               = st10_talker_box;
    wp->box_78                = 0;
    wp->velocity.v.x          = 0;
    wp->velocity.v.y          = 0;
    wp->velocity.v.z          = 0;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st10_talker_main(wp);
}

void st10_talker_main(ST10_ACTOR *wp)
{
    ST10_ACTOR_CTL *ctl;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    ctl                     = &wp->ctl;
    if (wp->ctl.flags_0 & 2)
    {
        st10_talker_talk_check(wp);
    }
    st10_talker_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
            case 1:
                wp->routine_1 = 0;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ctl->flags_0 &= ~1;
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
    if (wp->flags_0 & 1)
    {
        Solid_set(wp, 1, -1, 0);
    }
}

void st10_talker_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st10_talker_face_spot(ST10_ACTOR *wp)
{
    ST10_ACTOR_CTL *ctl;
    sint32 step;
    uint8 routine;

    ctl     = &wp->ctl;
    routine = wp->routine_2;
    switch (routine)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            if (Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800) < 0)
            {
                step = -Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800);
            }
            else
            {
                step = Muku(&wp->position, &ctl->target_C, wp->rotation.y, 0x800);
            }
            wp->turn_64  = (uint32)step >> 3;
            ctl->timer_4 = 0x1E;
            // fall through
        case 1:
            step           = Muku(&wp->position, &ctl->target_C, wp->rotation.y, wp->turn_64);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            if ((sint16)step == 0)
            {
                ctl->flags_0 |= 2;
                wp->routine_2++;
            }
            break;
        case 2: // empty: gives retail's compare chain
            break;
    }
}

void st10_talker_face_player(ST10_ACTOR *wp)
{
    STAGE_PL_VIEW *pl;
    ST10_ACTOR_CTL *ctl;
    uint32 turn;
    ctl = &wp->ctl;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            if (Muku(&wp->position, &pl->position, wp->rotation.y, 0x800) < 0)
            {
                turn = -Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            else
            {
                turn = Muku(&wp->position, &pl->position, wp->rotation.y, 0x800);
            }
            turn >>= 3;
            wp->turn_64  = turn;
            ctl->timer_4 = (ctl->random_2 & 0x3F) + 8;
            break;
        case 1:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                             wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            if (--wp->ctl.timer_4 < 0)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
            }
            if (Scene_work.event_on_0 == 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
        case 2:
            wp->rotation.y = (wp->rotation.y + Muku(&wp->position, &pl->position,
                                                             wp->rotation.y, wp->turn_64)) &
                             0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0;
                wp->routine_2--;
                wp->ctl.timer_4 = (wp->ctl.random_2 & 0x3F) + 8;
            }
            if (Scene_work.event_on_0 == 0)
            {
                wp->ctl.flags_0 |= 1;
            }
            break;
    }
}

sint32 st10_talker_talk_check(ST10_ACTOR *wp)
{
    ST10_ACTOR *target;

    target = STAGE_PL.target_184;
    if (target == wp)
    {
        target->routine_1             = 1;
        *(uint16 *)&target->routine_2 = 0;
        target->ctl.flags_0 &= ~2;
        STAGE_PL.target_184 = NULL;
        if (STAGE_GAME.stage_no == 4)
        {
            Sce_event_start(9);
            ST10_SCENE_BYTE_4 = 1;
        }
        else
        {
            Sce_event_start(0x1D);
            ST10_SCENE_BYTE_4 = 0;
        }
    }
    return 1;
}
