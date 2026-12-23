#include "common.h"
#include "st0a.h"

#ifdef __wasm32__
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);
#endif

void st0a_w5a4_01_00_move(ST0A_VIEW *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    wp->u_AC.b[1]           = wp->u_AC.b[0];
    switch (wp->routine_0)
    {
        case 0:
            wp->flags_0 |= 0x42;
            Model_work_init(wp, NULL);
            wp->value_158  = 0x02800280;
            wp->u_15C.w[0] = 0x280;
            wp->u_15C.h[1] = 0x4210;
            wp->box_78     = 0;
            wp->u_AC.b[0]  = 0;
            wp->u_AC.b[1]  = 0xFF;
            wp->count_500  = 0;
            wp->routine_0++;
            break;
        case 1:
            wp->u_AC.b[1] = 0xFF;
            break;
        case 2:
            break;
        case 3:
            if (wp->count_500 < 0x40)
            {
                wp->position.x -= 4;
                wp->position_fixed.x = wp->position.x << 16;
                wp->rotation.y += 0x20;
            }
            wp->count_500++;
            break;
    }
    if (wp->u_AC.b[0] != wp->u_AC.b[1])
    {
        EM_Char_Set(wp, wp->u_AC.b[0], 0);
    }
    else
    {
        EM_Char_Move(wp);
    }
}

void st0a_w5a4_01_01_move(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    sint32 i;

    ext = &wp->ext;
    st0a_w5a4_01_01_tbl[wp->routine_0](wp);
    ext->hit_C.hit_8  = 0;
    ext->hit_48.hit_8 = 0;
    ext->hit_58.hit_8 = 0;
    for (i = 0; i < 6; i++)
    {
        ext->hit_88[i].hit_8 = 0;
    }
}

void st0a_w5a4_01_01_init(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    sint32 i;
    sint16 life;

    ext = &wp->ext;
    wp->flags_0 |= 0x42;
    Model_work_init(wp, NULL);
    wp->scale.words[0] = 0x2800280;
    wp->scale.words[1] = 0x280;
    wp->scale.v.pad    = 0;
    for (i = 0; i < 15; i++)
    {
        wp->joint_180[i].pad = 0x4210;
    }
    *(sint32 *)&wp->orbit_ofs_64 = 0;
    wp->orbit_ofs_64             = 0xC;
    wp->orbit_rot_66             = 0x400;
    wp->rotation.y               = 0xC00;
    wp->rotation.x               = 0;
    wp->rotation.z               = 0;
    wp->vel_xy_44.value          = 0;
    wp->vel_z_48.value           = 0;
    ext->flags_0                 = 0x180C;
    ext->flags_F2                = 0;
    *(sint32 *)&ext->timer_4     = 0;
    *(sint32 *)&ext->value_8     = 0;
    ext->hit_C.hit_8             = 0;
    ext->hit_C.value_C           = 0;
    ext->hit_48.hit_8            = 0;
    ext->hit_48.value_C          = 0;
    ext->hit_58.hit_8            = 0;
    ext->hit_58.value_C          = 0;
    ext->obj_80[0]               = NULL;
    ext->obj_80[1]               = NULL;
    ext->timer_40                = 0;
    ext->value_F6                = 0;
    for (i = 0; i < 2; i++)
    {
        ext->spark_E8[i] = NULL;
    }
    for (i = 0; i < 6; i++)
    {
        ext->hit_88[i].hit_8   = 0;
        ext->hit_88[i].value_C = 0;
    }
    Search_Player_Init(ext->track_24, 0, -0x320);
    ext->angle_42     = 0xC00;
    ext->aim_rot_44   = (wp->rotation.y + 0xC00) & 0xFFF;
    ext->part_life_46 = ext->part_life_max_F4 = Work_5A4_param_tbl[wp->kind_2]->part_life_E << 5;
    ext->sound_timer_F0       = 0;
    life                      = Work_5A4_param_tbl[wp->kind_2]->life_8 << 5;
    wp->life_6E               = life;
    wp->box_78                = 0;
    wp->value_10              = 0;
    wp->life_max_B0           = life;
    wp->life_prev_B2          = life;
    ext->life_prev_F8         = wp->life_6E;
    wp->routine_0             = 1;
    wp->routine_1             = 0;
    *(uint16 *)&wp->routine_2 = 0;
    EM_Char_Set(wp, 0, 0);
    st0a_w5a4_01_01_main(wp);
}

void st0a_w5a4_01_01_main(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    STCOM_EFFECT *fx;
    sint32 i;
    sint16 y;

    ext                     = &wp->ext;
    pl                      = &STAGE_PL;
    wp->anim_prev_AD        = wp->anim_AC;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    for (i = 0; i < 15; i++)
    {
        wp->joint_180[i].pad = 0x4210;
    }
    ext->random_2 = rand();
    Gauge_life_keep();
    if (ext->flags_0 & 0x400)
    {
        if (wp->life_6E - Work_5A4_param_tbl[wp->kind_2]->damage_B > 0)
        {
            wp->life_6E -= Work_5A4_param_tbl[wp->kind_2]->damage_B;
            ext->flags_0 &= ~0x400;
        }
        else
        {
            ext->hit_C.hit_8 |= 0x10000000 | Work_5A4_param_tbl[wp->kind_2]->damage_B;
        }
    }
    if (ext->flags_0 & 0x4000)
    {
        if (wp->life_6E - Work_5A4_param_tbl[wp->kind_2]->damage_F > 0)
        {
            wp->life_6E -= Work_5A4_param_tbl[wp->kind_2]->damage_F;
            ext->flags_0 &= ~0x4000;
        }
        else
        {
            ext->hit_C.hit_8 |= 0x10000000 | Work_5A4_param_tbl[wp->kind_2]->damage_F;
        }
    }
    if (ext->flags_0 & 0x1000)
    {
        st0a_w5a4_01_01_parts_damage(wp);
    }
    if (ext->flags_0 & 4)
    {
        st0a_w5a4_01_01_damage(wp);
    }
    st0a_w5a4_01_01_action_tbl[wp->routine_1](wp);
    y = -2;
    if (STAGE_FRAME & 1)
    {
        y = -1;
    }
    wp->position.y         = y;
    wp->position_fixed.v.y = y << 16;
    if (ext->flags_0 & 1)
    {
        switch (wp->routine_1)
        {
            case 0:
            case 6:
                wp->routine_1 = wp->action_next_D;
                break;
            case 3:
                if (wp->byte_F & 4)
                {
                    wp->byte_F &= ~4;
                    wp->routine_1 = 5;
                    ext->flags_0 |= 0x100;
                    break;
                }
                // fall through
            case 4:
            case 5:
            case 10:
                if (ext->flags_0 & 0x100)
                {
                    ext->flags_0 &= ~0x100;
                    if (pl->ride_flag != 0 && pl->ride_obj == wp)
                    {
                        wp->routine_1 = 7;
                        break;
                    }
                }
                // fall through
            default:
                st0a_w5a4_01_01_view_check(wp);
                wp->routine_1 = 6;
                break;
        }
        *(uint16 *)&wp->routine_2 = 0;
        ext->flags_0 &= ~1;
    }
    if (ext->timer_40 != 0)
    {
        ext->timer_40--;
    }
    if (ext->timer_A != 0)
    {
        ext->timer_A--;
    }
    if (wp->anim_prev_AD != wp->anim_AC)
    {
        EM_Char_Set2(wp, wp->anim_AC, 0);
    }
    else
    {
        EM_Char_Move2(wp);
    }
    ST0A_SP_182 = ext->angle_42;
    EM_World_Pos_Calc(wp);
    if (ext->obj_80[0] != NULL)
    {
        st0a_w5a4_01_01_shot_pos_set(wp, 3);
    }
    if (ext->obj_80[1] != NULL)
    {
        st0a_w5a4_01_01_shot_pos_set(wp, 8);
    }
    if (ext->flags_F2 & 1)
    {
        if (ext->sound_timer_F0 == 0)
        {
            Sound_call2(0xF3, &wp->position);
        }
        if (++ext->sound_timer_F0 >= 0x1F)
        {
            ext->sound_timer_F0 = 1;
            Sound_call2(0xF4, &wp->position);
        }
    }
    else
    {
        ext->sound_timer_F0 = 0;
    }
    ext->flags_F2 &= ~1;
    wp->vel_xy_44.half[0] = (wp->position.x - wp->position_prev.x) << 4;
    wp->vel_xy_44.half[1] = (wp->position.y - wp->position_prev.y) << 4;
    wp->vel_z_48.half[0]  = (wp->position.z - wp->position_prev.z) << 4;
    if (ext->flags_0 & 0x200)
    {
        return;
    }
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0x200, 0x200, 1);
        Solid_set(wp, 1, 0, Work_5A4_param_tbl[wp->kind_2]->power_C | 0x1000000);
    }
    if (ext->flags_0 & 0x200)
    {
        return;
    }
    if (wp->flags_0 & 1)
    {
        if (ext->flags_0 & 2)
        {
            ext->hit_C.pos_0 = wp->position;
            ext->fpos_70.x   = ext->hit_C.pos_0.x << 16;
            ext->fpos_70.y   = ext->hit_C.pos_0.y << 16;
            ext->fpos_70.z   = ext->hit_C.pos_0.z << 16;
            Obj_pos_move(&ext->hit_C.pos_0, &ext->fpos_70, wp->rotation.y, 0xD00, -0x3200, 0);
            Set_Atari(&ext->hit_C.pos_0, 0x20, 0, 0x8000, wp->work_id_1, &ext->hit_C.hit_8,
                          0x4080000, 0, 0x80);
        }
        if (ext->flags_0 & 0x800)
        {
            for (i = 0; i < 6; i++)
            {
                ext->hit_C.pos_0 = wp->position;
                ext->fpos_70.x   = ext->hit_C.pos_0.x << 16;
                ext->fpos_70.y   = ext->hit_C.pos_0.y << 16;
                ext->fpos_70.z   = ext->hit_C.pos_0.z << 16;
                Obj_pos_move(&ext->hit_C.pos_0, &ext->fpos_70,
                             (wp->rotation.y + ext->angle_42) & 0xFFF,
                             st0a_w5a4_01_01_hit_ofs[i].x << 4, st0a_w5a4_01_01_hit_ofs[i].y << 4,
                             st0a_w5a4_01_01_hit_ofs[i].z << 4);
                Set_Atari(&ext->hit_C.pos_0, 0x40, 0, 0x8000, wp->work_id_1,
                          &ext->hit_88[i].hit_8,
                          Work_5A4_param_tbl[wp->kind_2]->power_D | 0x4080000, 0, 0x80);
                if (!(ext->flags_0 & 0x1000) && i < 2)
                {
                    if (ext->flags_0 & 0x8000)
                    {
                        ext->flags_0 &= ~0x8000;
                        fx = Open_EFFECT_WORK();
                        if (fx != NULL)
                        {
                            fx->flags_0         = 5;
                            fx->kind_2          = 0x80;
                            fx->variant_3       = 0x42;
                            fx->value_C         = 1;
                            fx->value_D         = 0;
                            fx->sprite.position = ext->hit_C.pos_0;
                        }
                    }
                    ext->spark_E8[i]->x_1C = ext->hit_C.pos_0.x;
                    ext->spark_E8[i]->y_1E = ext->hit_C.pos_0.y;
                    ext->spark_E8[i]->z_20 = ext->hit_C.pos_0.z;
                }
            }
        }
        if (ext->flags_0 & 0x20)
        {
            ext->hit_58.pos_0 = wp->joint_180[8];
            Set_Atari(&ext->hit_58.pos_0, 0x100, 0, 0x8000, wp->work_id_1, &ext->hit_58.hit_8,
                          Work_5A4_param_tbl[wp->kind_2]->power_A | 0x4000000, 0, 0x80);
        }
        if (ext->flags_0 & 0x40)
        {
            ext->hit_48.pos_0 = wp->joint_180[3];
            Set_Atari(&ext->hit_48.pos_0, 0x100, 0, 0x8000, wp->work_id_1, &ext->hit_48.hit_8,
                          Work_5A4_param_tbl[wp->kind_2]->power_A | 0x4000000, 0, 0x80);
        }
    }
    if (!(ext->flags_0 & 0x200) && (sint32)Moji_flag >= 0)
    {
        if (!(ext->flags_F2 & 0x40) && ext->life_prev_F8 < wp->life_max_B0 / 4)
        {
            ext->flags_F2 |= 0x70;
            MojiTaskExec2(4, 6);
        }
        if (!(ext->flags_F2 & 0x20) && ext->life_prev_F8 < wp->life_max_B0 / 2)
        {
            ext->flags_F2 |= 0x30;
            MojiTaskExec2(4, 5);
        }
        if (!(ext->flags_F2 & 0x10) && wp->life_max_B0 != ext->life_prev_F8)
        {
            ext->flags_F2 |= 0x10;
            MojiTaskExec2(4, 4);
        }
        if (!(ext->flags_F2 & 8) && ext->part_life_46 < ext->part_life_max_F4 / 4)
        {
            ext->flags_F2 |= 0xE;
            MojiTaskExec2(4, 3);
        }
        if (!(ext->flags_F2 & 4) && ext->part_life_46 < ext->part_life_max_F4 / 2)
        {
            ext->flags_F2 |= 6;
            MojiTaskExec2(4, 2);
        }
        if (!(ext->flags_F2 & 2) && ext->part_life_max_F4 != ext->part_life_46)
        {
            ext->flags_F2 |= 2;
            MojiTaskExec2(4, 1);
        }
    }
}

void st0a_w5a4_01_01_close(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    sint32 i;

    ext = &wp->ext;
    for (i = 0; i < 2; i++)
    {
        if (ext->spark_E8[i] != NULL)
        {
            ext->spark_E8[i]->routine_2 = 2;
        }
    }
    if (ext->obj_80[0] != NULL)
    {
        Close_SHL_WORK(ext->obj_80[0]);
    }
    if (ext->obj_80[1] != NULL)
    {
        Close_SHL_WORK(ext->obj_80[1]);
    }
    Close_WORK_5A4(wp);
}

void st0a_obj_nop(void)
{
}

void st0a_w5a4_01_01_action_0(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    sint16 angle;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC     = 0;
            wp->ext.timer_4 = 0x3C;
            // fall through
        case 1:
            if (pl->ride_flag != 0 && pl->ride_obj == wp)
            {
                if (--ext->timer_4 < 0)
                {
                    wp->action_next_D = st0a_w5a4_01_01_action_pick(wp);
                    goto turn;
                }
            }
            else if (--ext->timer_4 < 0)
            {
                wp->action_next_D = st0a_w5a4_01_01_action_pick(wp);
                goto turn;
            }
            else if (ext->timer_40 == 0)
            {
                if (ST0A_ABS(STAGE_PL.position.y - wp->position.y) < 0x200)
                {
                    angle = Muku(&wp->position, &pl->position, wp->rotation.y, 0x80);
                    if (ST0A_ABS(angle) < 0x80 && wp->dist_80 < 0x200000)
                    {
                        wp->action_next_D = 2;
                        goto turn;
                    }
                    if (ST0A_ABS(angle) < 0x80 && wp->dist_80 < 0x1200000)
                    {
                        wp->action_next_D = 0xB;
                        goto turn;
                    }
                }
                else
                {
                    angle = Muku(&wp->position, &pl->position, wp->rotation.y, 0x600);
                    if (ST0A_ABS(angle) < 0x600)
                    {
                        wp->action_next_D = 1;
                    turn:
                        ext->aim_rot_44 = (wp->rotation.y + ext->angle_42) & 0xFFF;
                        ext->flags_0   |= 1;
                    }
                }
            }
            break;
    }
}

void st0a_w5a4_01_01_action_1(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    sint16 step;

    ext = &wp->ext;
    pl  = &STAGE_PL;

    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 2;
            wp->routine_2++;
            break;
        case 1:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 3;
                wp->routine_2++;
                st0a_w5a4_01_01_shot_open(wp, 3);
            }
            break;
        case 2:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (ext->obj_80[0] == NULL)
            {
                wp->anim_AC = 4;
                wp->routine_2 += 2;
            }
            else if (ext->obj_80[0]->u_C.b.byte_C != 0)
            {
                wp->anim_AC = 4;
                wp->routine_2++;
                ext->timer_4 = 0xE;
            }
            break;
        case 3:
            if (--ext->timer_4 == 0)
            {
                wp->routine_2++;
                ext->obj_80[0]->u_C.b.byte_C -= 0x80;
                ext->obj_80[0] = NULL;
            }
            break;
        case 4:
            if (wp->step_ctl_A7 < 0)
            {
                ext->timer_40 = 0x78;
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_2(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STCOM_SVECTOR *center;
    uint16 angle;

    center = st0a_w5a4_01_01_center;
    // One loop level around the two copies (a macro body?): it keeps GCC from reusing the
    // copy's destination address for the call after Calc_degree2.
    do
    {
        wp->ext.pos_68  = *center;
        wp->ext.fpos_70 = st0a_w5a4_01_01_center_fixed;
    } while (0);
    angle = wp->orbit_ofs_64 + Calc_degree2(center, &wp->position);
    Obj_pos_move(&wp->ext.pos_68, &wp->ext.fpos_70, angle & 0xFFF, 0x5000, 0, 0);
    wp->position         = wp->ext.pos_68;
    wp->position_fixed.v = wp->ext.fpos_70;
    wp->ext.angle_42     = (angle + wp->orbit_rot_66 - wp->rotation.y) & 0xFFF;
    wp->ext.flags_F2 |= 1;
    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 5;
            wp->routine_2++;
            ext->timer_4 = 7;
            ext->flags_0 |= 0x20;
            ext->flags_0 &= ~0x40;
            Sound_call2(0xFC, &wp->position);
            break;
        case 1:
            if (--ext->timer_4 == 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xE;
            }
            break;
        case 2:
            if (--ext->timer_4 == 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0x10;
                ext->flags_0 |= 0x40;
                ext->flags_0 &= ~0x20;
                Sound_call2(0xFC, &wp->position);
            }
            wp->rotation.y = (wp->rotation.y + 0x1E) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - 0x1E) & 0xFFF;
            break;
        case 3:
            if (--ext->timer_4 == 0)
            {
                wp->rotation.y -= 2;
                ext->angle_42 += 2;
                wp->routine_2++;
                ext->timer_4 = 0xA;
            }
            wp->rotation.y = (wp->rotation.y - 0x35) & 0xFFF;
            ext->angle_42  = (ext->angle_42 + 0x35) & 0xFFF;
            break;
        case 4:
            if (--ext->timer_4 == 0)
            {
                wp->routine_2++;
            }
            wp->rotation.y = (wp->rotation.y + 0x2B) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - 0x2B) & 0xFFF;
            break;
        case 5:
            if (wp->step_ctl_A7 < 0)
            {
                ext->timer_40 = 0x5A;
                ext->flags_0 &= ~0x60;
                ext->flags_0 |= 1;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_3(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *obj;
    sint32 step;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 0;
            wp->routine_2++;
            ext->timer_4    = 0xF;
            ext->pos_68.pad = (uint32)ST0A_ABS(Muku(&pl->position, &wp->position,
                                                             wp->rotation.y, 0x200)) >>
                              4;
            ext->flags_0 |= 0x2000;
            break;
        case 1:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xB;
                ext->flags_0 |= 2;
            }
            if (pl->ride_flag == 0 || pl->ride_obj != wp)
            {
                step = Muku(&pl->position, &wp->position, wp->rotation.y, ext->pos_68.pad);
                wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
                ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            }
            else
            {
                wp->routine_2++;
                ext->timer_4 = 0xB;
                ext->flags_0 |= 2;
                Sound_call2(0xF7, &wp->position);
            }
            break;
        case 2:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xA;
            }
            st0a_w5a4_01_01_vtx_shift(wp, 0);
            break;
        case 3:
            if (--ext->timer_4 < 0)
            {
                obj = Open_EM_WORK();
                if (obj != NULL)
                {
                    obj->flags_0          = 1;
                    obj->kind_2           = 0;
                    obj->value_4          = 6;
                    obj->variant_3        = 0;
                    obj->u_C.b.byte_C     = wp->work_id_1;
                    obj->u_E.b.byte_F     = 1;
                    obj->position         = wp->position;
                    obj->position_fixed.v = wp->position_fixed.v;
                    Obj_pos_move(&obj->position, &obj->position_fixed.v, wp->rotation.y, 0xD00,
                                 -0x2E20, 0);
                    obj->rotation.y = (wp->rotation.y + 0x800) & 0xFFF;
                }
                wp->routine_2++;
                if (pl->ride_flag == 0)
                {
                    ext->timer_4 = 0x69;
                }
                else
                {
                    ext->timer_4 = 0x2D;
                }
            }
            break;
        case 4:
            if (wp->byte_F & 2)
            {
                if (--ext->timer_4 < 0)
                {
                    wp->routine_2++;
                    ext->timer_4 = 0xB;
                    Sound_call2(0xF8, &wp->position);
                }
            }
            break;
        case 5:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                wp->byte_F &= ~2;
                ext->timer_4 = 0xF;
                ext->flags_0 &= ~2;
            }
            st0a_w5a4_01_01_vtx_shift(wp, 1);
            break;
        case 6:
            if (--ext->timer_4 < 0)
            {
                ext->flags_0 |= 1;
                ext->flags_0 &= ~0x2000;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_4(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    STAGE_OBJ *obj;
    sint32 step;
    sint32 i;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 0;
            wp->routine_2++;
            ext->timer_4    = 0xF;
            ext->pos_68.pad = (uint32)ST0A_ABS(Muku(&pl->position, &wp->position,
                                                             wp->rotation.y, 0x200)) >>
                              4;
            ext->flags_0 |= 0x2000;
            break;
        case 1:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xB;
                ext->flags_0 |= 2;
            }
            if (pl->ride_flag == 0 || pl->ride_obj != wp)
            {
                step = Muku(&pl->position, &wp->position, wp->rotation.y, ext->pos_68.pad);
                wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
                ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            }
            else
            {
                wp->routine_2++;
                ext->timer_4 = 0xB;
                ext->flags_0 |= 2;
                Sound_call2(0xF7, &wp->position);
            }
            break;
        case 2:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xA;
            }
            st0a_w5a4_01_01_vtx_shift(wp, 0);
            break;
        case 3:
            if (--ext->timer_4 < 0)
            {
                for (i = 0; i < 4; i++)
                {
                    obj = (STAGE_OBJ *)Open_SHL_WORK();
                    if (obj != NULL)
                    {
                        ext->pos_68    = wp->position;
                        ext->fpos_70.x = wp->position.x << 16;
                        ext->fpos_70.y = wp->position.y << 16;
                        ext->fpos_70.z = wp->position.z << 16;
                        Obj_pos_move(&ext->pos_68, &ext->fpos_70, wp->rotation.y, 0xD00, -0x3200,
                                     0);
                        obj->flags_0  = 1;
                        obj->kind_2   = 3;
                        obj->position = ext->pos_68;
                        obj->rotation.y =
                            (uint16)(wp->rotation.y + ((rand() & 0x3FF) + 0x800)) - 0x200;
                    }
                }
                wp->routine_2++;
                if (pl->ride_flag == 0)
                {
                    ext->timer_4 = 0x69;
                }
                else
                {
                    ext->timer_4 = 0x2D;
                }
            }
            break;
        case 4:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xB;
                Sound_call2(0xF8, &wp->position);
            }
            break;
        case 5:
            if (--ext->timer_4 < 0)
            {
                wp->routine_2++;
                ext->timer_4 = 0xF;
                ext->flags_0 &= ~2;
            }
            st0a_w5a4_01_01_vtx_shift(wp, 1);
            break;
        case 6:
            if (--ext->timer_4 < 0)
            {
                ext->flags_0 |= 1;
                ext->flags_0 &= ~0x2000;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_5(ST0A_EM *wp)
{
    sint32 i;

    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0xC;
            break;
        case 1:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2++;
                wp->anim_AC = 8;
                Sound_call2(0xA1, &wp->position);
                Sound_call2(0xA2, &wp->position);
                wp->ext.flags_0 |= 0x400;
            }
            break;
        case 2:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0x151, &wp->position);
                Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
            }
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0xB;
                wp->routine_2++;
            }
            for (i = 0; i < 15; i++)
            {
                wp->joint_180[i].pad = 0x7FFF;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                wp->ext.timer_40 = 0x78;
                wp->ext.flags_0 |= 1;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_10(ST0A_EM *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0xC;
            break;
        case 1:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2++;
                wp->anim_AC = 8;
            }
            break;
        case 2:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0x151, &wp->position);
                Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
            }
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0xB;
                wp->routine_2++;
            }
            break;
        case 3:
            if (wp->step_ctl_A7 < 0)
            {
                wp->ext.flags_0 |= 1;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_6(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    STCOM_SVECTOR *pos;
    STCOM_FIXED_VECTOR *fpos;
    STCOM_SVECTOR *self;
    sint16 step;
    uint16 angle;
    STCOM_SVECTOR *center;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 1;
            if (wp->ext.flags_0 & 0x80)
            {
                wp->orbit_ofs_64 = -wp->orbit_ofs_64;
                wp->orbit_rot_66 = -wp->orbit_rot_66;
            }
            wp->ext.timer_4 = 0x78;
            // fall through
        case 1:
            ext->pos_68  = wp->position;
            ext->fpos_70 = wp->position_fixed.v;
            pos          = &ext->pos_68;
            fpos         = &ext->fpos_70;
            Obj_pos_move(pos, fpos, (wp->rotation.y + ext->angle_42) & 0xFFF, 0x800, 0, 0);
            self           = &wp->position;
            step           = Muku(self, pos, wp->rotation.y, 0x20);
            center         = st0a_w5a4_01_01_center;
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            ext->pos_68    = *center;
            ext->fpos_70   = st0a_w5a4_01_01_center_fixed;
            angle          = wp->orbit_ofs_64 + Calc_degree2(center, self);
            Obj_pos_move(pos, fpos, angle & 0xFFF, 0x5000, 0, 0);
            ext->flags_F2 |= 1;
            ext->angle_42        = (angle + wp->orbit_rot_66 - wp->rotation.y) & 0xFFF;
            wp->position         = ext->pos_68;
            wp->position_fixed.v = ext->fpos_70;
            if (pl->ride_flag != 0 && pl->ride_obj == wp)
            {
                if (--ext->timer_4 < 0)
                {
                    wp->action_next_D = st0a_w5a4_01_01_action_pick(wp);
                    goto turn;
                }
            }
            else if (--ext->timer_4 < 0)
            {
                wp->action_next_D = st0a_w5a4_01_01_action_pick(wp);
                goto turn;
            }
            else if (ext->timer_40 == 0)
            {
                if (ST0A_ABS(STAGE_PL.position.y - wp->position.y) < 0x200)
                {
                    step = Muku(&wp->position, &pl->position, wp->rotation.y, 0x80);
                    if (ST0A_ABS(step) < 0x80 && wp->dist_80 < 0x200000)
                    {
                        wp->action_next_D = 2;
                        goto turn;
                    }
                    if (ST0A_ABS(step) < 0x80 && wp->dist_80 < 0x1200000)
                    {
                        wp->action_next_D = 0xB;
                        goto turn;
                    }
                }
                else
                {
                    step = Muku(&wp->position, &pl->position, wp->rotation.y, 0x600);
                    if (ST0A_ABS(step) < 0x600)
                    {
                        wp->action_next_D = 1;
                    turn:
                        ext->aim_rot_44 = (wp->rotation.y + ext->angle_42) & 0xFFF;
                        ext->flags_0   |= 1;
                    }
                }
            }
            break;
    }
    if (wp->step_flag_A6 != 0)
    {
        Sound_call2(0xF6, &wp->position);
    }
}

void st0a_w5a4_01_01_action_7(ST0A_EM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            if (Angle_ck(&wp->position_fixed, (wp->rotation.y + 0x400) & 0xFFF, 0x400,
                              &pl->position_fixed, STAGE_PL.rotation.y, 0x800))
            {
                wp->anim_AC = 6;
                wp->ext.flags_0 |= 0x40;
                wp->ext.flags_0 &= ~0x20;
            }
            else
            {
                wp->anim_AC = 7;
                wp->ext.flags_0 |= 0x20;
                wp->ext.flags_0 &= ~0x40;
            }
            Sound_call2(0xFC, &wp->position);
            break;
        case 1:
            if (wp->step_ctl_A7 < 0)
            {
                wp->ext.flags_0 |= 1;
                wp->ext.flags_0 &= ~0x160;
            }
            break;
    }
}

void st0a_w5a4_01_01_action_8(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STCOM_EFFECT *fx;
    STCOM_SVECTOR *pos;
    STCOM_FIXED_VECTOR *fpos;

    ext = &wp->ext;
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC     = 0xC;
            wp->ext.timer_4 = 5;
            wp->ext.fx_no_6 = 0;
            wp->routine_3   = 0;
            MojiTaskExec2(0, 8);
            wp->ext.flags_F2 |= 0x7E;
            break;
        case 1:
            if (--wp->ext.timer_4 < 0)
            {
                pos             = &wp->ext.pos_68;
                *pos            = wp->position;
                wp->ext.fpos_70 = wp->position_fixed.v;
                fpos            = &wp->ext.fpos_70;
                Obj_pos_move(pos, fpos, wp->rotation.y, 0xD00, -(wp->ext.fx_no_6 << 9), 0);
                Obj_pos_move(pos, fpos, wp->ext.fx_no_6 << 9,
                             st0a_w5a4_01_01_fx_ofs_tbl[wp->routine_3 * 4],
                             st0a_w5a4_01_01_fx_ofs_tbl_y[wp->routine_3 * 4], 0);
                fx = Open_EFFECT_WORK();
                if (fx != NULL)
                {
                    fx->flags_0         = 5;
                    fx->kind_2          = 0x80;
                    fx->variant_3       = 0x41;
                    fx->value_C         = 1;
                    fx->value_D         = 0;
                    fx->sprite.position = wp->ext.pos_68;
                }
                if (++wp->ext.fx_no_6 >= 8)
                {
                    if (++wp->routine_3 >= 4)
                    {
                        wp->anim_AC = 8;
                        wp->routine_2++;
                        wp->ext.flags_0 &= ~0x802;
                    }
                    wp->ext.fx_no_6 = 0;
                }
                ext->timer_4 = 2;
            }
            break;
        case 2:
            if (wp->step_flag_A6 != 0)
            {
                Sound_call2(0x151, &wp->position);
                Swing_Camera2(0x10, 0x400, 0x2000, &wp->position);
            }
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 9;
                wp->routine_2++;
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000))
            {
                wp->routine_1 = 9;
                Sce_flag_on(0x604);
                Ride_clear(wp);
                wp->ext.flags_0 = 0x200;
                Gauge_close(wp);
            }
            else if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 8;
                wp->routine_2--;
            }
            break;
    }
    if (ext->value_F6 >= 8)
    {
        wp->scale.v.pad = 0x7FFF;
    }
    else
    {
        wp->scale.v.pad = 0x4210;
    }
    ext->value_F6 = (ext->value_F6 + 1) & 0xF;
}

void st0a_w5a4_01_01_action_9(STAGE_OBJ *wp)
{
    wp->anim_AC = 0xA;
}

void st0a_w5a4_01_01_action_11(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;
    sint16 step;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    switch (wp->routine_2)
    {
        case 0:
            wp->anim_AC = 0xD;
            wp->routine_2++;
            break;
        case 1:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_2++;
                st0a_w5a4_01_01_shot_open(wp, 3);
                st0a_w5a4_01_01_shot_open(wp, 8);
                if (ext->obj_80[0] != NULL)
                {
                    if (ext->obj_80[1] != NULL)
                    {
                        wp->routine_2++;
                    }
                    else
                    {
                        wp->routine_2 += 2;
                    }
                }
                else if (ext->obj_80[1] != NULL)
                {
                    wp->routine_2 += 3;
                }
                else
                {
                    wp->anim_AC = 0xF;
                    wp->routine_2 += 5;
                }
            }
            break;
        case 2:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (ext->obj_80[0]->u_C.b.byte_C != 0 && ext->obj_80[1]->u_C.b.byte_C != 0)
            {
                wp->anim_AC = 0xE;
                wp->routine_2 += 3;
            }
            break;
        case 3:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (ext->obj_80[0]->u_C.b.byte_C != 0)
            {
                wp->anim_AC = 0xE;
                wp->routine_2 += 2;
            }
            break;
        case 4:
            step           = Muku(&wp->position, &pl->position, wp->rotation.y, 0x10);
            wp->rotation.y = (wp->rotation.y + step) & 0xFFF;
            ext->angle_42  = (ext->angle_42 - step) & 0xFFF;
            if (ext->obj_80[1]->u_C.b.byte_C != 0)
            {
                wp->anim_AC = 0xE;
                wp->routine_2++;
            }
            break;
        case 5:
            if (wp->step_ctl_A7 < 0)
            {
                wp->anim_AC = 0xF;
                wp->routine_2++;
                if (ext->obj_80[0] != NULL)
                {
                    ext->obj_80[0]->u_C.b.byte_C -= 0x80;
                    ext->obj_80[0] = NULL;
                }
                if (ext->obj_80[1] != NULL)
                {
                    ext->obj_80[1]->u_C.b.byte_C -= 0x80;
                    ext->obj_80[1] = NULL;
                }
            }
            break;
        case 6:
            if (wp->step_ctl_A7 < 0)
            {
                ext->timer_40 = 0x78;
                ext->flags_0 |= 1;
            }
            break;
    }
}

sint32 st0a_w5a4_01_01_view_check(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    STAGE_PL_VIEW *pl;

    ext = &wp->ext;
    pl  = &STAGE_PL;
    if ((STAGE_PL.ride_flag != 0 && STAGE_PL.ride_obj == wp) ||
        Angle_ck(&wp->position_fixed, wp->ext.aim_rot_44, 0x400, &pl->position_fixed,
                      STAGE_PL.rotation.y, 0x800))
    {
        ext->flags_0 &= ~0x80;
    }
    else
    {
        wp->ext.flags_0 |= 0x80;
        wp->ext.angle_42 = (wp->ext.angle_42 + 0x800) & 0xFFF;
    }
    return 1;
}

sint32 st0a_w5a4_01_01_action_pick(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;

    ext = &wp->ext;
    if (STAGE_PL.ride_flag != 0 && STAGE_PL.ride_obj == wp)
    {
        if ((wp->ext.random_2 & 0xF) < 6)
        {
            return 4;
        }
        return 3;
    }
    if ((ext->random_2 & 0xF) < 9)
    {
        return 4;
    }
    return 3;
}

// Moves vertices 4 and 5 of part 0x10E (all three levels) up (side 0) or down, with
// their UVs.
void st0a_w5a4_01_01_vtx_shift(ST0A_EM *wp, sint32 side)
{
    ST0A_EM_EXT *ext;
    sint16 i;

    ext = &wp->ext;
    for (i = 0; i < 3; i++)
    {
        ext->uv_34  = Model_face_get(wp->model_88, (i << 24) | 0x10E01);
        ext->vtx_38 = Model_vertex_get(wp->model_88, (i << 24) | 0x10E04);
        ext->vtx_3C = Model_vertex_get(wp->model_88, (i << 24) | 0x10E05);
        if (side == 0)
        {
            ext->vtx_38[1] -= 0x58;
            ext->vtx_3C[1] -= 0x58;
            ext->uv_34[5] += 4;
            ext->uv_34[7] += 4;
        }
        else
        {
            ext->vtx_38[1] += 0x58;
            ext->vtx_3C[1] += 0x58;
            ext->uv_34[5] -= 4;
            ext->uv_34[7] -= 4;
        }
    }
}

sint32 st0a_w5a4_01_01_open(void)
{
    ST0A_VIEW *obj;

    obj = Open_WORK_5A4();
    if (obj != NULL)
    {
        obj->flags_0          = 1;
        obj->kind_2           = 1;
        obj->value_4          = 1;
        obj->u_C.b[0]         = 1;
        obj->u_C.b[3]         = 1;
        obj->variant_3        = 0;
        obj->u_C.b[1]         = 0;
        obj->u_C.b[2]         = 0;
        obj->position_fixed.x = 0xEB000000;
        obj->position_fixed.y = 0xFFFF0000;
        obj->position_fixed.z = 0x1A000000;
        Obj_pos_adj_round(&obj->position_fixed, &obj->position);
        obj->life_max_B0 = 0;
        obj->life_6E     = 0;
        Gauge_open(obj, 0, 0, 0x50, 0x208080);
        return 0;
    }
    return 1;
}

sint32 st0a_w5a4_01_01_damage(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    sint32 i;
    sint32 damage;

    damage = wp->ext.hit_C.hit_8 & 0xFFFFFF;
    ext    = &wp->ext;
    if (damage != 0)
    {
        if (wp->ext.hit_C.hit_8 & 0x20000000)
        {
            return 1;
        }
        if (wp->ext.hit_C.hit_8 & 0x18000000)
        {
            wp->ext.flags_0 |= 0x100;
            wp->ext.flags_0 &= ~0x4400;
            wp->life_prev_B2 = wp->life_6E;
            wp->life_6E -= damage;
            if (wp->life_6E <= 0)
            {
                if (Player_atari_off())
                {
                    wp->ext.flags_0 &= ~0xC;
                    wp->life_6E               = 0;
                    damage                    = Work_5A4_param_tbl[wp->kind_2]->limit_9;
                    wp->routine_1             = 8;
                    *(uint16 *)&wp->routine_2 = 0;
                }
                else
                {
                    wp->life_6E = 1;
                }
            }
            if (ext->flags_0 & 8)
            {
                ext->timer_A += damage;
                if ((ext->hit_C.hit_8 & 0x20000000) ||
                    ext->timer_A >= Work_5A4_param_tbl[wp->kind_2]->limit_9)
                {
                    Sound_call2(0xA2, &wp->position);
                    ext->timer_A = 0;
                }
            }
            else
            {
                Sound_call2(0xA0, &wp->position);
            }
            for (i = 0; i < 15; i++)
            {
                wp->joint_180[i].pad = 0x7FFF;
            }
            ext->life_prev_F8 = wp->life_6E;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

void st0a_w5a4_01_01_shot_pos_set(ST0A_EM *wp, sint32 index)
{
    STAGE_OBJ *obj;
    ST0A_EM_EXT *ext;

    ext             = &wp->ext;
    obj             = ext->obj_80[index >> 3];
    obj->position.x = 0;
    obj->position.y = 0x7D0;
    obj->position.z = 0;
    ApplyMatrix(&wp->mtx_240[index], &obj->position, &obj->position_fixed);
    obj->position.x         = wp->joint_180[index].x + obj->position_fixed.v.x;
    obj->position.y         = wp->joint_180[index].y + obj->position_fixed.v.y;
    obj->position.z         = wp->joint_180[index].z + obj->position_fixed.v.z;
    obj->position_fixed.v.x = obj->position.x << 16;
    obj->position_fixed.v.y = obj->position.y << 16;
    obj->position_fixed.v.z = obj->position.z << 16;
}

sint32 st0a_w5a4_01_01_shot_open(ST0A_EM *wp, sint32 index)
{
    STAGE_OBJ *obj;
    ST0A_EM_EXT *ext;

    ext = &wp->ext;
    obj = (STAGE_OBJ *)Open_SHL_WORK();
    if (obj != NULL)
    {
        ext->obj_80[index >> 3] = obj;
        obj->flags_0            = 1;
        obj->kind_2             = 2;
        obj->value_4            = 0;
        obj->variant_3          = 0;
        obj->u_C.b.byte_D       = 0;
        obj->position           = wp->joint_180[index];
        obj->position_fixed.v.x = obj->position.x << 16;
        obj->position_fixed.v.y = obj->position.y << 16;
        obj->position_fixed.v.z = obj->position.z << 16;
        return 1;
    }
    ext->obj_80[index >> 3] = NULL;
    return 0;
}

sint32 st0a_w5a4_01_01_parts_damage(ST0A_EM *wp)
{
    ST0A_EM_EXT *ext;
    sint32 i;
    sint32 sum;
    uint32 kinds;
    uint32 hit;
    ST0A_SPARK_ARGS *args;

    kinds = 0;
    sum   = 0;
    ext   = &wp->ext;
    for (i = 0; i < 6; i++)
    {
        hit = ext->hit_88[i].hit_8;
        sum += hit & 0xFFFFFF;
        kinds |= hit & 0x38000000;
    }
    if (sum != 0)
    {
        if (kinds & 0x38000000)
        {
            ext->part_life_46 -= sum;
            if (ext->part_life_46 <= 0)
            {
                if (ext->flags_0 & 0x2000)
                {
                    ext->part_life_46 = 1;
                }
                else
                {
                    ext->part_life_46 = 0;
                    ext->flags_0     |= 0x8000;
                    ext->flags_0     &= ~0x1000;
                    wp->orbit_ofs_64 >>= 1;
                    args = st0a_w5a4_01_01_smoke_args;
                    for (i = 0; i < 2; i++)
                    {
                        ext->spark_E8[i] =
                            st0a_smoke_column_open((STAGE_XYZ *)&wp->joint_180[11], args[i].width_0,
                                          args[i].growth_1, args[i].count_2, args[i].rise_4, 0);
                    }
                    wp->routine_1             = 0xA;
                    *(uint16 *)&wp->routine_2 = 0;
                    MojiTaskExec2(4, 7);
                    ext->flags_F2 |= 0xE;
                    ext->flags_0 |= 0x4000;
                }
            }
            Sound_call2(0xA2, &wp->position);
            wp->joint_180[11].pad = 0x7FFF;
        }
        else
        {
            Sound_call2(0xA3, &wp->position);
        }
    }
    return 1;
}

// Not referenced.
void st0a_w5a4_01_01_close_unused(STAGE_OBJ *wp)
{
    st0a_w5a4_01_01_close(wp);
}
