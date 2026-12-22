#include "common.h"
#include "st05.h"

void st05_em24_02_move(STAGE_OBJ *wp)
{
    st05_em24_02_tbl[wp->routine_0](wp);
}

void st05_em24_02_init(ST05_VILLAGER *wp)
{
    ST05_VILLAGER_CTL *ctl;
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
    st05_em24_02_origin      = wp->position_fixed;
    ctl->target_C            = wp->position;
    Obj_pos_move(&ctl->target_C, &st05_em24_02_origin, wp->rotation.y, 0x100, 0, 0);
    ctl->timer_A              = 0;
    wp->life_6E               = 0x80;
    wp->life_max_B0           = 0x80;
    wp->life_prev_B2          = 0x80;
    wp->box_78                = (sint32)st05_em24_02_box;
    wp->rotation.x            = 0;
    wp->rotation.z            = 0;
    wp->velocity.words[0]     = 0;
    wp->velocity.words[1]     = 0;
    wp->data_10               = NULL;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st05_em24_02_main(wp);
}

void st05_em24_02_main(ST05_VILLAGER *wp)
{
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->scale.v.pad         = 0x4210;
    wp->ctl.random_2        = rand();
    st05_em24_02_action_tbl[wp->routine_1](wp);
    if (wp->ctl.flags_0 & 1)
    {
        wp->routine_1             = 0;
        *(uint16 *)&wp->routine_2 = 0;
        wp->ctl.flags_0 &= ~1;
    }
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    *(uint16 *)0x1F800132 = wp->ctl.timer_A;
    EM_World_Pos_Calc(wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x30, 0x200, 0);
    }
    Solid_set(wp, 3, -1, 0);
}
