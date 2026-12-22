#include "common.h"
#include "st0e.h"

void st0e_shl1b_move(ST0E_VIEW *wp)
{
    wp->position_prev           = wp->position;
    wp->position_fixed_prev.x   = wp->position_fixed.x;
    wp->position_fixed_prev.y   = wp->position_fixed.y;
    wp->position_fixed_prev.z   = wp->position_fixed.z;
    wp->position_fixed_prev.pad = wp->position_fixed.pad;
    wp->rotation_prev           = wp->rotation;
    wp->u_C.b[1]                = (sint8)(uint8)wp->u_C.b[0];
    if (wp->rotation.x != wp->rotation_prev.x)
    {
        wp->u_C.b[0] = 1;
    }
    st0e_shl1b_tbl[wp->routine_0](wp);
}

void st0e_shl1b_init(ST0E_VIEW *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_MATRIX *m;

    wp->vec_AC     = wp->position;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->u_64.w[0]  = 0;
    wp->u_70.w[0]  = 0;
    wp->u_74.w[0]  = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    m = &wp->matrix_8C;
    RotMatrixYXZ(&wp->rotation, m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(m, &scale);
    wp->routine_0      = 1;
    wp->color_B4       = 0x808080;
    wp->box_78         = 0;
    wp->u_70.b[3]      = Shl_param_tbl[wp->kind_2]->power_A;
    wp->damage_6E      = Shl_param_tbl[wp->kind_2]->life_8;
    wp->hit_CC.flags_8 = 0;
}

void st0e_shl1b_main(ST0E_VIEW *wp)
{
    STCOM_FIXED_VECTOR scale;
    ST0E_HIT *hit;
    STCOM_MATRIX *m;

    hit = &wp->hit_CC;
    if (Sce_flag_test(0x60F))
    {
        wp->rotation.x = (wp->rotation.x + 0x1E) & 0xFFF;
    }
    m = &wp->matrix_8C;
    RotMatrixYXZ(&wp->rotation, m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(m, &scale);
    wp->vec_AC       = wp->position;
    wp->hit_CC.pos_0 = wp->position;
    Set_Atari(hit, 0x78, 0, 0x8000, wp->value_1, &hit->flags_8, wp->u_70.b[3] | 0x05000000, 0,
                  0x80);
    wp->hit_CC.pos_0 = wp->position;
    wp->hit_CC.pos_0.z += 0xB4;
    Set_Atari(hit, 0x78, 0, 0x8000, wp->value_1, &hit->flags_8, wp->u_70.b[3] | 0x05000000, 0,
                  0x80);
    wp->hit_CC.pos_0 = wp->position;
    wp->hit_CC.pos_0.z -= 0xB4;
    Set_Atari(hit, 0x78, 0, 0x8000, wp->value_1, &hit->flags_8, wp->u_70.b[3] | 0x05000000, 0,
                  0x80);
    wp->hit_CC.flags_8 = 0;
}

void st0e_shl1b_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st0e_shl1c_move(ST0E_10C *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    st0e_shl1c_variant_tbl[wp->variant_3](wp);
    wp->value_D4 = 0;
}

void st0e_obj_nop(void)
{
}

void st0e_obj_nop_7c48(void)
{
}

void st0e_obj_nop_7c50(void)
{
}

void st0e_shl1c_variant_3(STAGE_OBJ *wp)
{
    st0e_shl1c_variant_3_tbl[wp->routine_0](wp);
}

void st0e_shl1c_variant_3_init(ST0E_VIEW *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR pos;
    ST0E_HIT *hit;
    STCOM_MATRIX *m;

    wp->vec_AC     = wp->position;
    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->u_44.w[0]  = 0;
    wp->u_48.w[0]  = 0;
    wp->u_64.w[0]  = 0;
    wp->u_70.w[0]  = 0;
    wp->u_74.w[0]  = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    m = &wp->matrix_8C;
    RotMatrixYXZ(&wp->rotation, m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(m, &scale);
    wp->color_B4  = 0x808080;
    wp->routine_0 = 1;
    wp->damage_6E = 1;
    wp->box_78    = 0;
    wp->value_FB  = 1;
    hit           = &wp->hit_CC;
    if (wp->rotation.y == 0)
    {
        pos.x = -0xB00;
        pos.y = -0x181;
        pos.z = -0xD00;
        Map_obj_model_swap(Scr_map_cell_get(1, &pos), 0x31802);
    }
    else
    {
        pos.x = -0x1B00;
        pos.y = -0x181;
        pos.z = -0x1100;
        Map_obj_model_swap(Scr_map_cell_get(1, &pos), 0x31702);
    }
    hit->flags_8 = 0;
}

void st0e_shl1c_variant_3_main(ST0E_VIEW *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_MATRIX *m;
    ST0E_VIEW_CTL *ctl;
    sint32 damage;

    ctl = (ST0E_VIEW_CTL *)&wp->hit_CC;
    if (!(wp->hit_CC.flags_8 & 0x20000000))
    {
        damage = wp->hit_CC.flags_8 & 0xFFFFFF;
        if (damage != 0)
        {
            Sound_call2(0xA0, &wp->position);
            if (!((uint32)Calc_hit_side(&wp->position, (STCOM_SVECTOR *)wp->data_DC, wp->rotation.y,
                                        0) >>
                  16))
            {
                wp->damage_6E -= damage;
                if (wp->damage_6E <= 0)
                {
                    wp->routine_1 = 1;
                    wp->u_4C.h[0] = 0;
                }
                else
                {
                    if (wp->routine_1 == 2)
                    {
                        if (wp->rotation.x > wp->rotation_prev.x && wp->rotation_prev.x >= 0x1000)
                        {
                            wp->swing_peak_F4 = 0;
                            wp->routine_2     = 1;
                            wp->u_4C.h[0] += 5;
                        }
                        else
                        {
                            ctl->swing_back_2E  = 0;
                            wp->u_4C.h[0]       = 5;
                            ctl->value_28       = 0;
                            wp->rotation.x      = 0;
                            wp->rotation_prev.x = 0;
                            wp->routine_2       = 0;
                        }
                    }
                    else
                    {
                        wp->value_FA        = 0;
                        wp->u_4C.h[0]       = 5;
                        wp->swing_peak_F4   = 0;
                        wp->rotation.x      = 0;
                        wp->rotation_prev.x = 0;
                        wp->routine_2       = 0;
                    }
                    wp->routine_1 = 2;
                }
            }
        }
    }
    else if (!((uint32)Calc_hit_side(&wp->position, (STCOM_SVECTOR *)wp->data_DC, wp->rotation.y,
                                     0) >>
               16))
    {
        wp->routine_1 = 1;
    }
    st0e_shl1c_variant_3_action_tbl[wp->routine_1](wp);
    m = &wp->matrix_8C;
    RotMatrixYXZ(&wp->rotation, m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(m, &scale);
    wp->vec_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
    if (ctl->value_2F != 0)
    {
        ctl->hit.pos_0.x = wp->position.x;
        ctl->hit.pos_0.y = wp->position.y - 0x78;
        ctl->hit.pos_0.z = wp->position.z;
        Set_Atari(&ctl->hit, 0x78, 0, 0x8000, wp->value_1, &ctl->hit.flags_8, 0x04080000,
                      0x800000, 0x80);
        ctl->hit.pos_0.x = wp->position.x;
        ctl->hit.pos_0.y = wp->position.y - 0x168;
        ctl->hit.pos_0.z = wp->position.z;
        Set_Atari(&ctl->hit, 0x78, 0, 0x8000, wp->value_1, &ctl->hit.flags_8, 0x04080000,
                      0x800000, 0x80);
    }
    ctl->hit.flags_8 = 0;
}

void st0e_shl1c_variant_3_close(STAGE_OBJ *wp)
{
    Close_EM_WORK(wp);
}

void st0e_obj_nop_80a4(void)
{
}

void st0e_shl1c_variant_3_action_1(ST0E_VIEW *wp)
{
    STCOM_SVECTOR pos;

    if (wp->rotation.x != 0xC00)
    {
        wp->u_4C.h[0] -= 0xA;
        wp->rotation.x = (wp->rotation.x + wp->u_4C.h[0]) & 0xFFF;
    }
    if (wp->rotation.x < 0xC00)
    {
        wp->rotation.x = 0;
        wp->variant_3  = 8;
        Model_work_init(wp, &wp->variant_3);
        wp->routine_1 = 0;
        wp->value_FB  = 0;
        Sound_call2(0x107, &wp->position);
        if (wp->rotation.y == 0)
        {
            pos.x = -0xB00;
            pos.y = -0x181;
            pos.z = -0xD00;
            Map_obj_model_swap(Scr_map_cell_get(1, &pos), 0x30802);
        }
        else
        {
            pos.x = -0x1B00;
            pos.y = -0x181;
            pos.z = -0x1100;
            Map_obj_model_swap(Scr_map_cell_get(1, &pos), 0x30702);
        }
    }
}

void st0e_shl1c_variant_3_action_2(ST0E_VIEW *wp)
{
    ST0E_VIEW_CTL *ctl;

    ctl = (ST0E_VIEW_CTL *)&wp->hit_CC;
    if (wp->routine_2 == 0)
    {
        if (wp->rotation.x == 0)
        {
            ctl->swing_back_2E ^= 1;
            if (abs(wp->u_4C.h[0] - wp->swing_peak_F4) < 3)
            {
                wp->rotation.x = 0;
                wp->routine_1  = 0;
                return;
            }
            wp->swing_peak_F4 = wp->u_4C.h[0];
        }
    }
    else if (abs(wp->rotation_prev.x - wp->rotation.x) > 0x800)
    {
        ctl->swing_back_2E ^= 1;
        if (abs(wp->u_4C.h[0] - wp->swing_peak_F4) < 3)
        {
            wp->rotation.x = 0;
            wp->routine_1  = 0;
            return;
        }
        wp->swing_peak_F4 = wp->u_4C.h[0];
    }
    if (ctl->swing_back_2E != 0)
    {
        wp->u_4C.h[0]--;
    }
    else
    {
        wp->u_4C.h[0]++;
    }
    wp->rotation_prev.x = wp->rotation.x;
    wp->rotation.x      = (wp->rotation.x - wp->u_4C.h[0]) & 0xFFF;
}

void st0e_shl1c_variant_4(ST0E_10C *wp)
{
    STCOM_FIXED_VECTOR scale;

    st0e_shl1c_variant_4_tbl[wp->routine_0](wp);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix(&wp->matrix_8C.m, &scale);
}

void st0e_shl1c_variant_4_init(ST0E_10C *wp)
{
    wp->position_AC = wp->position;
    wp->rotation.x  = 0;
    wp->rotation.z  = 0;
    wp->vel_xy_44   = 0;
    wp->vel_z_48    = 0;
    wp->value_64    = 0;
    wp->value_70    = 0;
    wp->air_word_74 = 0;
    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->routine_0 = 1;
    wp->byte_D    = 0x28;
    wp->routine_1 = 0;
    wp->color_B4  = 0x2C808080;
    wp->byte_E    = 0x78;
}

void st0e_shl1c_variant_4_main(STAGE_OBJ *wp)
{
    wp->rotation_prev = wp->rotation;
    st0e_shl1c_variant_4_action_tbl[wp->routine_1](wp);
}

void st0e_shl1c_variant_4_action_0(STAGE_OBJ *wp)
{
    STCOM_PL_WORK *pl;
    STCOM_SVECTOR pos;

    pl = &Player_work;
    if ((sint32)Obj_distance(pl, wp) < 0x384 &&
        Angle_ck(&wp->position_fixed.v, wp->rotation.y + 0x400, 0x100, &pl->position_fixed,
                      Player_work.rotation.y, 0x800))
    {
        wp->routine_1 = 1;
        if (wp->u_C.b.byte_C == 0)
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
    }
}

void st0e_shl1c_variant_4_action_1(STAGE_OBJ *wp)
{
    sint16 temp_v0;

    temp_v0        = ((uint16)wp->rotation.z - 0x50) & 0xFFF;
    wp->rotation.z = temp_v0;
    if (temp_v0 < 0xC01)
    {
        wp->rotation.z = 0xC00;
        wp->routine_1  = 2;
    }
}

void st0e_obj_nop_8574(void)
{
}

void st0e_shl1c_variant_4_close(STAGE_OBJ *wp)
{
    Close_WORK_50(wp);
}
