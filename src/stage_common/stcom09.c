#include "common.h"
#include "stage_common/stcom09.h"

// Shared stage code, linked into 7 stages: r3_st00, r3_st09, r3_st0e, r3_st13, r3_st14, r3_st1a
// and r3_st1d. Each stage compiles this file against its own copy of the assembly (TARGET_ASM,
// set by tools/cc.sh); the names are the same in every stage's registry.
#define ASM_DIR TARGET_ASM "/stage_common/stcom09"

void stcom09_move(STCOM09_WORK *wp)
{
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    stcom09_type_tbl[wp->index_3](wp);
    if (wp->flags_0 & 2)
    {
        Model_Shadow_Trans(wp, 0xC, 0x200, 0);
    }
}

void stcom09_work_init(STCOM09_WORK *wp)
{
    STCOM_SVECTOR ofs;

    wp->rotation.x = 0;
    wp->rotation.z = 0;
    wp->turn_64    = 0x40;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->scale.words[0]   = 0x2000200;
    wp->scale.words[1]   = 0x200;
    wp->scale.v.pad      = 0x4210;
    wp->position.y       = Scr_height_check(wp);
    wp->position_fixed.y = wp->position.y << 16;
    wp->box_78           = stcom09_box2;
    wp->data_10          = stcom09_box;
    wp->velocity.x       = 10;
    wp->velocity.y       = 0;
    wp->velocity.z       = 0;
    wp->air_flag_74      = 0;
    wp->hit.flags_0      = 0;
    wp->hit.pos_8        = wp->position;
    wp->hit.ofs_10       = -0x30;
    wp->hit.ofs_12       = -0x48;
    wp->hit.size_16      = 0x48;
    wp->hit.ofs_14       = 0;
    wp->hit.atari_code_4 = 0x8880000;
    wp->hit.timer_2      = 0;
    Search_Player_Init(wp->track_328, 0, -0x60);
    stcom09_ofs_rotate(&ofs, wp->rotation.y, wp->hit.ofs_10, wp->hit.ofs_12, wp->hit.ofs_14);
    wp->hit.pos_8 = ofs;
    wp->hit.pos_8.x += wp->position.x;
    wp->hit.pos_8.y += wp->position.y;
    wp->hit.pos_8.z += wp->position.z;
    wp->life_prev_B2 = wp->life_max_B0 = wp->life_6E = Em_param_tbl[wp->kind_2]->life_8;
    wp->routine_1                                    = 0;
}

void stcom09_chest(STCOM09_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM09_HIT *hit;
    sint32 id;

    hit = &wp->hit;
    pl  = &Player_work;
    switch (wp->routine_0)
    {
        case 0:
            stcom09_work_init(wp);
            wp->routine_0++;
            // fall through
        case 1:
            if (stcom09_item_check(wp))
            {
                EM_Char_Set(wp, 0, 0);
            }
            else
            {
                EM_Char_Set(wp, 2, 0x10);
                hit->flags_0 |= 2;
            }
            wp->routine_0++;
            // fall through
        case 2:
            if (pl->target_184 == wp)
            {
                if (stcom09_examine_check(wp))
                {
                    wp->routine_0++;
                }
                else
                {
                    pl->target_184 = NULL;
                }
            }
            break;
        case 3:
            if (Player_control_off(pl))
            {
                pl->routine_0   = 3;
                pl->routine_1   = 0;
                pl->demo_seq_no = 0x30;
                pl->value_C     = 0;
                Obj_work_flag_change(0x3FE, 1);
                wp->flags_0 |= 1;
                wp->flags_6 |= 1;
                wp->routine_0++;
            }
            break;
        case 4:
            wp->routine_0++;
            break;
        case 5:
            if (!(hit->flags_0 & 2))
            {
                EM_Char_Set(wp, 1, 0);
                Sound_call2(0x103, &wp->position);
            }
            else
            {
                wp->routine_0++;
            }
            wp->routine_0++;
            break;
        case 7:
            if (stcom09_item_check(wp))
            {
                if (wp->param_D == 0)
                {
                    Message_event_set(&wp->position, 2, 0, wp->param_E);
                }
                else if (wp->param_D == 1)
                {
                    Message_event_set(&wp->position, 2, 0, 0);
                }
                else if (wp->param_D & 0x80)
                {
                    id = (((wp->param_D & 0x7F) << 8) | (uint8)wp->param_E) * 10;
                    Moji_param_exec(2, 1, id / 10, 0);
                    Sce_flag_on(wp->sce_flag_C + 0x400);
                }
                else if (wp->param_E != -1)
                {
                    if (wp->sce_flag_C == 0x40 || wp->sce_flag_C == 0x42)
                    {
                        Message_event_set(&wp->position, 2, 0, 0xC);
                    }
                    else
                    {
                        Moji_param_exec(2, 0, (uint8)wp->param_E, 0);
                    }
                    Sce_flag_on(wp->sce_flag_C + 0x400);
                    pl->demo_seq_no = 0x35;
                }
                else
                {
                    Moji_param_exec(2, 2, 0, 0);
                }
            }
            else
            {
                Moji_param_exec(2, 2, 0, 0);
            }
            wp->routine_0++;
            break;
        case 8:
            if (Moji_flag & 0x8000000)
            {
                break;
            }
            if (!(hit->flags_0 & 2))
            {
                EM_Char_Set(wp, 2, 0);
                Sound_call2(0x104, &wp->position);
            }
            else
            {
                wp->routine_0++;
            }
            wp->routine_0++;
            break;
        case 6:
        case 9:
            if (wp->step_ctl_A7 < 0)
            {
                wp->routine_0++;
            }
            EM_Char_Move(wp);
            break;
        case 10:
            Obj_work_flag_change(0x3FE, 2);
            Player_control_on(pl);
            pl->target_184 = NULL;
            pl->flags_0 |= 2;
            hit->flags_0 &= ~2;
            wp->routine_0 = 1;
            break;
    }
    Solid_set(wp, 1, 0, 0);
    Set_Atari(&wp->position, 0x28, 0, 0x8000, wp->work_id_1, &hit->hit_18, 0x4000000, 0, 0x80);
    hit->hit_18 = 0;
}

void stcom09_trap(STCOM09_WORK *wp)
{
    STCOM09_HIT *hit;

    wp->anim_prev_AD = wp->anim_AC;
    hit              = &wp->hit;
    wp->scale.v.pad  = 0x4210;
    if (wp->routine_0 != 0)
    {
        if (Search_Player(wp->track_328, wp))
        {
            hit->flags_0 |= 1;
        }
        else
        {
            hit->flags_0 &= ~1;
        }
    }
    stcom09_trap_tbl[wp->routine_0](wp);
    if (wp->routine_0 == 0)
    {
        Solid_set(wp, 1, -1, 0x1000000);
    }
    else
    {
        Set_Atari(&hit->pos_8, hit->size_16, 0, 0x8000, wp->work_id_1, &hit->hit_18,
                  hit->atari_code_4,
                      0, 0);
    }
    if (wp->anim_prev_AD == wp->anim_AC)
    {
        EM_Char_Move(wp);
    }
    hit->hit_18 = 0;
}

void stcom09_trap_open(STCOM09_WORK *wp)
{
    STCOM_PL_WORK *pl;
    STCOM09_HIT *hit;

    pl  = &Player_work;
    hit = &wp->hit;
    switch (wp->routine_1)
    {
        case 0:
            stcom09_work_init(wp);
            EM_Char_Set(wp, 0, 0);
            wp->routine_1++;
            break;
        case 1:
            if (pl->target_184 == wp)
            {
                if (stcom09_examine_check(wp))
                {
                    wp->routine_1++;
                }
                else
                {
                    pl->target_184 = NULL;
                }
            }
            break;
        case 2:
            wp->routine_1++;
            break;
        case 3:
            MojiTaskExec(4, Moji_mes_trap_box, -1);
            EM_Char_Set(wp, 1, 0);
            Sound_call2(0x103, &wp->position);
            wp->routine_1++;
            // fall through
        case 4:
            pl->target_184 = NULL;
            wp->timer_A    = 1;
            wp->routine_1++;
            break;
        case 5:
            if (--wp->timer_A == 0)
            {
                wp->routine_0     = 1;
                wp->routine_1     = 0;
                wp->timer_A       = 45;
                hit->atari_code_4 = 0x48C0002;
            }
            break;
    }
}

void stcom09_trap_wait(STCOM09_WORK *wp)
{
    switch (wp->routine_1)
    {
        case 0:
            wp->routine_1++;
            // fall through
        case 1:
            if (--wp->timer_A == 0)
            {
                wp->routine_0 = 3;
                wp->routine_1 = 0;
            }
            break;
    }
    stcom09_damage(wp);
}

void stcom09_trap_fire(STCOM09_WORK *wp)
{
    STCOM09_HIT *hit;

    hit = &wp->hit;
    switch (wp->routine_1)
    {
        case 0:
            if (hit->flags_0 & 1)
            {
                wp->routine_1++;
            }
            break;
        case 1:
        case 3:
        case 5:
            if (stcom09_bomb_throw(wp))
            {
                wp->timer_A = 4;
                wp->routine_1++;
            }
            break;
        case 2:
        case 4:
        case 6:
            if (--wp->timer_A == 0)
            {
                wp->routine_1++;
            }
            break;
        case 7:
            wp->routine_0 = 1;
            wp->routine_1 = 0;
            wp->timer_A   = 30;
            break;
    }
    stcom09_damage(wp);
}

void stcom09_trap_break(STCOM09_WORK *wp)
{
    STCOM_EFFECT *effect;

    effect = Open_EFFECT_WORK();
    if (effect != NULL)
    {
        effect->flags_0         = 5;
        effect->kind_2          = 0x80;
        effect->variant_3       = 0;
        effect->sprite.position = wp->hit.pos_8;
#ifdef __wasm32__
        Obj_item_drop(wp, &wp->position);
#else
        Obj_item_drop(wp, &wp->position, effect);
#endif
        Close_EM_WORK(wp);
    }
}

void stcom09_trap_erase(STCOM09_WORK *wp)
{
    Close_EM_WORK(wp);
}

uint8 stcom09_item_check(STCOM09_WORK *wp)
{
    if (Sce_flag_test(wp->sce_flag_C + 0x400) == 0)
    {
        if (wp->param_E != -1)
        {
            return 1;
        }
    }
    else
    {
        // Keep this early failure arm: merging the returns changes the branch code.
        return 0;
    }
    return 0;
}

uint8 stcom09_examine_check(STCOM09_WORK *wp)
{
    STCOM_FIXED_VECTOR out;
    STCOM_SVECTOR size;
    STCOM_PL_WORK *pl;
    sint32 mask;

    wp->view_pos_C4      = wp->joint_180;
    pl                   = &Player_work;
    Player_work.view_pos = pl->position;
    size.x               = 2;
    size.y               = 9;
    size.z               = 4;
    mask                 = 0x10;
    return (View_check_center(wp, &Player_work, &size, &out) & mask) == 0;
}

void stcom09_damage(STCOM09_WORK *wp)
{
    uint32 hit;
    uint32 damage;

    hit    = wp->hit.hit_18;
    damage = hit & 0xFFFFFF;
    if (damage != 0 && (hit & 0x38000000))
    {
        wp->life_prev_B2 = wp->life_6E;
        wp->life_6E -= damage;
        wp->hit.timer_2 = 10;
        if (wp->life_6E <= 0)
        {
            wp->routine_0 = 4;
            wp->routine_1 = 0;
        }
        wp->scale.v.pad = 0x7FFF;
    }
}

STCOM_SVECTOR *stcom09_ofs_rotate(STCOM_SVECTOR *out, sint32 angle, sint32 x, sint32 y, sint32 z)
{
    STCOM_SVECTOR v;
    STCOM_SVECTOR r;
    STCOM09_MATRIX m;
    sint16 vx;
    sint16 vy;
    sint16 vz;

    vx = x;
    vy = y;
    vz = z;
    if ((sint16)x < 0)
    {
        vx = -x;
        vz = -z;
        angle += 0x800;
    }
    m.words[0] = 0x1000;
    m.words[1] = 0;
    m.words[2] = 0x1000;
    m.words[3] = 0;
    m.words[4] = 0x1000;
    m.words[5] = 0;
    m.words[6] = 0;
    m.words[7] = 0;
    RotMatrixY(angle, &m.m);
    v.x = vz;
    v.y = vy;
    v.z = -vx;
    ApplyMatrixSV(&m.m, &v, &r);
    *out = r;
    return out;
}

uint8 stcom09_bomb_throw(STCOM09_WORK *wp)
{
    STCOM09_SHOT *shot;

    shot = Open_SHL_WORK();
    if (shot != NULL)
    {
        shot->flags_0   = 3;
        shot->kind_2    = 6;
        shot->variant_3 = 0;
        Obj_pos_set(wp, 0x6E, 0, 0);
        wp->position.y -= 60;
        shot->position         = wp->position;
        shot->position_fixed.x = shot->position.x << 16;
        shot->position_fixed.y = shot->position.y << 16;
        shot->position_fixed.z = shot->position.z << 16;
        shot->angle_64         = wp->rotation.y;
        shot->speed_9C         = 0x20;
        shot->rise_A0          = 0x10;
        wp->position           = wp->position_prev;
        wp->position_fixed     = wp->position_fixed_prev;
        Sound_call2(0xB2, &wp->position);
    }
    return shot != NULL;
}
