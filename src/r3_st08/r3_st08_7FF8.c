#include "common.h"
#include "st08.h"

// The first live 0x3C0-byte slot of kind 0x50.
// The first live enemy of kind 0x50 in Em_work_tbl (one past the 16 slots if none).
STAGE_ACTOR *st08_em50_find(void)
{
    STAGE_ACTOR *wp;
    sint32 i;

    wp = Em_work_tbl;
    for (i = 0; i < 0x10; i++, wp++)
    {
        if (wp->flags_0 != 0 && wp->kind_2 == 0x50)
        {
            break;
        }
    }
    return wp;
}

void st08_em4a_01_init(ST08_ACTOR *wp)
{
    wp->flags_0 |= 2;
    Model_work_init(wp, NULL);
    wp->turn_64      = 0;
    wp->rotation.v.x = wp->rotation_prev.x = 0;
    wp->rotation.words[1]                  = 0;
    *(sint32 *)&wp->rotation_prev.z        = 0;
    wp->velocity.words[0]                  = 0;
    wp->velocity.words[1]                  = 0;
    wp->turn_64                            = 0;
    wp->value_70                           = 0;
    wp->value_74                           = 0;
    wp->scale.words[0]                     = 0x2000200;
    wp->scale.words[1]                     = 0x42100200;
    wp->rotation_prev                      = wp->rotation.v;
    wp->position_prev                      = wp->position;
    wp->index_35A                          = 0;
    wp->position_fixed.x = wp->position_fixed_prev.x = wp->position.x << 16;
    wp->position_fixed.z = wp->position_fixed_prev.z = wp->position.z << 16;
    wp->position_fixed.y = wp->position_fixed_prev.y = wp->position.y << 16;
    wp->anim_358                                     = st08_em4a_01_anim_tbl[0].anim;
    wp->hold_359                                     = st08_em4a_01_anim_tbl[wp->index_35A].hold;
    EM_Char_Set(wp, wp->anim_358, 0);
    wp->data_78                 = NULL;
    wp->data_10                 = st08_em4a_01_box;
    *(sint32 *)&wp->hit.flags_0 = 0;
    wp->routine_0++;
}

void st08_em4a_01_action_0(ST08_ACTOR *wp)
{
    if (Player_work.target_184 == wp)
    {
        if (Sce_flag_test(0x36))
        {
            Message_event_set(&wp->position, 0, 0, 0x1A);
        }
        else if (Sce_flag_test(0x549))
        {
            Sce_event_start(0x57);
            ST08_SCENE_OBJ(0) = wp;
            ST08_SCENE_OBJ(1) = st08_em50_find();
            wp->routine_1     = 2;
        }
        else
        {
            ST08_PL->flags_bd |= 0x40;
            wp->routine_1++;
        }
        return;
    }
    if (wp->hold_359 == 0)
    {
        if (st08_em4a_01_anim_tbl[++wp->index_35A].anim == 0xFF)
        {
            wp->index_35A = 0;
        }
        wp->anim_358 = st08_em4a_01_anim_tbl[wp->index_35A].anim;
        wp->hold_359 = st08_em4a_01_anim_tbl[wp->index_35A].hold;
        EM_Char_Set(wp, wp->anim_358, 0);
    }
    else
    {
        wp->hold_359--;
        EM_Char_Move(wp);
    }
    Solid_set(wp, 1, -1, 0);
}

void st08_em4a_01_action_1(ST08_ACTOR *wp)
{
    STCOM_FIXED_VECTOR cam;
    ST08_PL_WORK *pl;
    STAGE_ACTOR *other;

    pl = ST08_PL;
    switch (wp->routine_2)
    {
        case 0:
            other = st08_em50_find();
            cam.x = other->position.x + 0x20;
            cam.y = other->position.y - 0x79;
            cam.z = other->position.z + 0x18;
            Camera_move_set_pause(&cam, 0x107, other->rotation.y - 0x800, 0x12);
            pl->flags_0 &= ~2;
            wp->flags_0 &= ~2;
            wp->routine_2++;
            break;
        case 1:
            if (!Camera_moving())
            {
                Message_event_set(&wp->position, 1, 0, 0x14);
                wp->routine_2++;
            }
            break;
        case 2:
            if (Message_event[0] == 0)
            {
                Camera_return_resume();
                pl->flags_0 |= 2;
                wp->flags_0 |= 2;
                wp->routine_2++;
            }
            break;
        case 3:
            if (!Camera_moving())
            {
                pl->flags_bd &= ~0x40;
                wp->index_35A = 0;
                wp->anim_358  = st08_em4a_01_anim_tbl[0].anim;
                wp->hold_359  = st08_em4a_01_anim_tbl[wp->index_35A].hold;
                EM_Char_Set(wp, wp->anim_358, 0);
                wp->routine_2 = 0;
                wp->routine_1--;
            }
            break;
    }
}

void st08_em4a_01_action_2(STAGE_ACTOR *wp)
{
    if (wp->velocity.v.x != 0)
    {
        Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
        wp->position.y       = Scr_height_check(wp);
        wp->position_fixed.y = wp->position.y << 16;
    }
    if (wp->value_E == 0)
    {
        EM_Char_Move(wp);
    }
    else
    {
        EM_Char_Set(wp, wp->value_D, 0);
        wp->value_E = 0;
    }
}

void st08_em4a_01_main(STAGE_OBJ *wp)
{
    st08_em4a_01_action_tbl[wp->routine_1](wp);
}

void st08_em4a_01_close(STAGE_FX *wp)
{
    Close_EM_WORK(wp);
}

void st08_em4a_01_move(STAGE_OBJ *wp)
{
    st08_em4a_01_tbl[wp->routine_0](wp);
    if ((uint8)wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x3C, 0x200, 0);
    }
}
