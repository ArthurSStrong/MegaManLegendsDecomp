#include "common.h"
#include "st03.h"

void st03_em00_02_move(STAGE_OBJ *wp)
{
    st03_em00_02_tbl[wp->routine_0](wp);
}

void st03_em00_02_init(ST03_ACTOR *wp)
{
    ST03_ACTOR_CTL *ctl;

    wp->flags_0 |= 2;
    ctl = &wp->ctl;
    Model_work_init(wp, NULL);
    wp->scale.words[0]       = 0x01D701D7;
    wp->scale.words[1]       = 0x1D7;
    wp->scale.v.pad          = 0x4210;
    ctl->flags_0             = 0;
    *(uint32 *)&ctl->timer_4 = 0;
    st03_em00_02_origin      = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &st03_em00_02_origin, wp->rotation.y, 0x100, 0, 0);
    wp->value_6E          = 0x80;
    wp->value_B0          = 0x80;
    wp->value_B2          = 0x80;
    wp->value_78          = (sint32)st03_em00_02_box2;
    wp->rotation.x        = 0;
    wp->rotation.z        = 0;
    wp->velocity.words[0] = 0;
    wp->velocity.words[1] = 0;
    wp->data_10           = st03_em00_02_box;
    switch (wp->variant_3)
    {
        case 0:
            wp->routine_0             = 1;
            wp->routine_1             = 0;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 1:
            wp->routine_0             = 1;
            wp->routine_1             = 2;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 2:
            wp->routine_0             = 1;
            wp->routine_1             = 3;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0x10, 0x1d);
            break;
        case 3:
            wp->routine_0             = 1;
            wp->routine_1             = 4;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
        case 4:
            wp->routine_0             = 1;
            wp->routine_1             = 5;
            *(uint16 *)&wp->routine_2 = 0;
            EM_Char_Set(wp, 0, 0);
            break;
    }
    st03_em00_02_main(wp);
}

void st03_em00_02_main(ST03_ACTOR *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.value_2         = rand();
    st03_em00_02_action_tbl[wp->routine_1](wp);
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
    Solid_set(wp, 1, -1, 0);
}
