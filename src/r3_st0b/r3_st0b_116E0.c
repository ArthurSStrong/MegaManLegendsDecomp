#include "common.h"
#include "st0b.h"

// The ferries' model scale, copied by several routines.
const STCOM_FIXED_VECTOR st0b_model_scale = {0x200, 0x200, 0x200, 0};

void st0b_shl10_move(STAGE_OBJ *wp)
{
    st0b_shl10_tbl[wp->routine_0](wp);
}

void st0b_shl10_init(ST0B_10C_E *wp)
{
    ST0B_10C_E *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->color_B4 = 0x808080;
    wp->box_78   = 0;
    STAGE_MATRIX_IDENTITY(wp->matrix_8C.w);
    wp->routine_0++;
    ScaleMatrix(&wp->matrix_8C.m, &st0b_shl10_scale);
    wp->position_AC = wp->position;
}

void st0b_shl10_follow(ST0B_10C_C *wp)
{
    ST0B_10C_C *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->value_58       = 0;
    wp->position_AC    = wp->position;
}

void st0b_shl10_shake(ST0B_10C_D *wp)
{
    ST0B_10C_D *obj;

    obj                = STAGE_SCENE_OBJ(0);
    wp->position       = obj->position;
    wp->position_fixed = obj->position_fixed;
    wp->value_C ^= 1;
    wp->position_AC = wp->position;
    if (wp->value_C & 1)
    {
        wp->position_AC.x += 8;
    }
    else
    {
        wp->position_AC.x -= 8;
    }
}

// Something floating on the water (SHL slot): runs its variant (st0b_float_variant_tbl): 0 a boat
// in a scene, 1 and 2 the ferry, 3 the sign, 4 a moored boat.
void st0b_float_move(STAGE_10C *wp)
{
    st0b_float_variant_tbl[wp->variant_3](wp, &wp->x_CC);
}

// Variant 0 of st0b_float_move, a boat in a scene: runs its routine (st0b_scene_boat_tbl), then
// is solid.
void st0b_scene_boat_move(ST0B_FERRY *wp, ST0B_PATH *path)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0b_model_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    st0b_scene_boat_tbl[wp->routine_0](wp, path);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
}

// Routine 0: loads its model and opens its stern and bow wakes (st0b_wake_move).
void st0b_scene_boat_init(ST0B_ACTOR_B *wp, uint16 *bob)
{
    STAGE_FX *fx;

    wp->flags_0 = (uint8)wp->flags_0 | 6;
    if (STAGE_GAME.stage_no == 0xD)
    {
        Model_work_init2(wp, 0);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->color_B4     = 0x808080;
    wp->data_10      = NULL;
    bob[0]           = 0;
    bob[1]           = wp->position.y;
    wp->velocity.v.x = 0;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    fx               = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 0;
        fx->value_C   = wp->work_id_1;
        fx->timer_D   = 0;
        fx->flags_6 |= 0x20;
    }
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 1;
        fx->value_C   = wp->work_id_1;
        fx->flags_6 |= 0x20;
    }
    wp->routine_0++;
}

// Routine 1: bobs on the water; once started, speeds up, turns while the scene timer is 0x14 to
// 0x77, and from 0x78 speeds away.
void st0b_scene_boat_main(ST0B_ACTOR_C *wp, uint16 *bob)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    switch (wp->routine_1)
    {
        case 0:
            wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
            bob[0]++;
            wp->position_fixed.y = wp->position.y << 16;
            break;
        case 1:
            wp->timer_C          = 1;
            wp->position.y       = bob[1];
            wp->position_fixed.y = wp->position.y << 16;
            wp->routine_1++;
            // fall through
        case 2:
            if (wp->velocity.v.x < 0x190)
            {
                wp->velocity.v.x += 8;
            }
            if ((uint32)(scene->frame_10 - 0x14) < 0x64)
            {
                wp->rotation.y += 8;
            }
            else if (scene->frame_10 == 0x78)
            {
                wp->routine_1++;
            }
            break;
        case 3:
            if (wp->velocity.v.x < 0x300)
            {
                wp->velocity.v.x += 0x10;
            }
            break;
    }
    Obj_pos_set(wp, wp->velocity.v.x, 0, 0);
    Obj_pos_adj_round(&wp->position_fixed, &wp->position);
}

// A boat (SHL slot) that follows a path of steps on the water, carrying the player: runs its
// routine (st0b_ferry_tbl), then is solid and registers its hit boxes. Like st0d_ferry_move.
void st0b_ferry_move(ST0B_FERRY *wp, ST0B_PATH *path)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0b_model_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->rotation_prev       = wp->rotation;
    st0b_ferry_tbl[wp->routine_0](wp, &wp->path);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
    st0b_ferry_atari_set(wp, &wp->path);
    wp->hit_BC = 0;
    wp->hit_C4 = 0;
}

// Routine 0: starts on its path (st0b_ferry_path1 for variant 1, st0b_ferry_path0 otherwise),
// opens its two effects (kind 0x15) and its grid object.
void st0b_ferry_init(ST0B_FERRY *wp, ST0B_PATH_B *path)
{
    STAGE_FX *fx;
    STCOM_SVECTOR *origin[2];

    wp->flags_0 |= 6;
    Model_work_init(wp, NULL);
    wp->velocity.v.x = 0x100;
    wp->color_B4     = 0x808080;
    wp->data_10      = NULL;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    path->x_10       = wp->velocity.v.x << 16;
    path->z_14       = wp->velocity.v.z << 16;
    path->rot_20     = wp->rotation.y << 16;
    if (wp->variant_3 == 1)
    {
        path->step_2C = (ST0B_PATH_STEP *)st0b_ferry_path1;
    }
    else
    {
        path->step_2C = (ST0B_PATH_STEP *)st0b_ferry_path0;
    }
    st0b_ferry_step_start(wp, path);
    wp->hit_BC   = 0;
    wp->value_C0 = 0;
    wp->hit_C4   = 0;
    wp->value_C8 = 0;
    fx           = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 0;
        fx->value_C   = wp->work_id_1;
        fx->timer_D   = 0;
        fx->flags_6 |= 0x20;
    }
    fx = (STAGE_FX *)Open_EFFECT_WORK();
    if (fx != NULL)
    {
        fx->flags_0   = 1;
        fx->kind_2    = 0x15;
        fx->variant_3 = 1;
        fx->value_C   = wp->work_id_1;
        fx->flags_6 |= 0x20;
    }
    origin[1]     = &wp->position;
    origin[0]     = &wp->position;
    path->grid_28 = (ST0B_GRID_OBJ_C *)st0b_smoke_open((STAGE_OBJ *)wp, 2, origin[0]);
    wp->routine_0++;
    wp->routine_1 = 0;
}

// Routine 1: moves along its steps like st0d_ferry_main; near st0b_ferry_switch_pos it switches to
// st0b_ferry_steps, and hits on it take Game_work.ship_life down (the grid is flagged at half).
void st0b_ferry_main(ST0B_FERRY *wp, ST0B_PATH_D *path)
{
    sint32 dx;
    sint32 dz;
    sint32 damage;
    sint32 damage2;

    damage  = 0;
    damage2 = 0;
    if (--path->timer_4 <= 0)
    {
        if (path->timer_4 == 0)
        {
            path->x_10   = path->x_6 << 16;
            path->z_14   = path->z_8 << 16;
            path->rot_20 = path->rot_A << 16;
            if (path->next_C < 0)
            {
                if (path->next_C != -1)
                {
                    path->step_2C = &st0b_ferry_steps[path->next_C & 0x7F];
                }
            }
            else
            {
                path->step_2C++;
            }
        }
        if (path->step_2C->flag_0 != 0)
        {
            dx = (path->step_2C->x_2 - wp->position.x) << 16;
            dz = (path->step_2C->z_4 - wp->position.z) << 16;
            wp->position_fixed.v.x += dx;
            wp->position_fixed.v.z += dz;
            wp->position_fixed_prev.x += dx;
            wp->position_fixed_prev.z += dz;
            Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
            Obj_pos_adj_round(&wp->position_fixed_prev, &wp->position_prev);
            Player_work_obj.position_fixed.v.x += dx;
            Player_work_obj.position_fixed.v.z += dz;
            Player_work_obj.position_fixed_prev.x += dx;
            Player_work_obj.position_fixed_prev.z += dz;
            Obj_pos_adj_round(&Player_work_obj.position_fixed.v, &Player_work_obj.position);
            Obj_pos_adj_round(&Player_work_obj.position_fixed_prev, &Player_work_obj.position_prev);
            path->step_2C++;
        }
        st0b_ferry_step_start(wp, path);
    }
    path->x_10 += path->dx_18;
    wp->velocity.v.x = path->x_10 >> 16;
    path->z_14 += path->dz_1C;
    wp->velocity.v.z = path->z_14 >> 16;
    path->rot_20 += path->drot_24;
    wp->rotation.y = path->rot_20 >> 16;
    Obj_pos_set(wp, wp->velocity.v.x, 0, wp->velocity.v.z);
    if (wp->routine_1 == 0 && Calc_distance_xz(&wp->position.x, &st0b_ferry_switch_pos.x) < 0x40U)
    {
        path->step_2C = st0b_ferry_steps;
        if (st0b_ferry_steps[0].flag_0 != 0)
        {
            path->timer_4 = st0b_ferry_steps_frames;
        }
        else
        {
            st0b_ferry_step_start(wp, path);
        }
        wp->routine_1++;
    }
    if ((wp->hit_BC & 0xFFFFFF) && (wp->hit_BC & 0x1C000000))
    {
        damage = wp->hit_BC & 0xFFFFFF;
    }
    if ((wp->hit_C4 & 0xFFFFFF) && (wp->hit_C4 & 0x1C000000))
    {
        damage2 = wp->hit_C4 & 0xFFFFFF;
    }
    if (damage < damage2)
    {
        damage = damage2;
    }
    if (damage != 0 && STAGE_GAME.value_174 == 0)
    {
        Swing_Camera2(0x1E, 0x400, 0x2800, &wp->position);
        STAGE_GAME.ship_life -= damage;
        if (STAGE_GAME.ship_life < 0)
        {
            STAGE_GAME.ship_life = 0;
        }
        if ((sint16)STAGE_GAME.ship_life_max / 2 >= STAGE_GAME.ship_life)
        {
            path->grid_28->u_C.flags |= 1;
        }
    }
}

// Loads the path's current step: its frames, target and the per-frame move and turn.
void st0b_ferry_step_start(ST0B_FERRY *wp, ST0B_PATH_B *path)
{
    ST0B_PATH_STEP *step;
    sint32 turn;

    step          = path->step_2C;
    path->timer_4 = step->frames_8;
    path->x_6     = step->x_2;
    path->z_8     = step->z_4;
    path->rot_A   = step->rot_6;
    path->next_C  = step->next_A;
    path->dx_18   = ((path->x_6 - wp->velocity.v.x) << 16) / path->timer_4;
    path->dz_1C   = ((path->z_8 - wp->velocity.v.z) << 16) / path->timer_4;
    turn          = (path->rot_A - wp->rotation.y) & 0xFFF;
    if (turn > 0x800)
    {
        turn -= 0x1000;
    }
    if (turn < -0x800)
    {
        turn = 0x1000 - turn;
    }
    path->drot_24 = (turn << 16) / path->timer_4;
}

// Registers its two hit boxes (the deck and 0x280 below).
void st0b_ferry_atari_set(ST0B_FERRY *wp, ST0B_PATH_C *path)
{
    if (wp->flags_0 & 1)
    {
        path->box_38 = wp->position;
        path->box_30 = path->box_38;
        path->box_38.y -= 0x280;
        Set_Atari(&path->box_30, 0x100, 0, 0, wp->work_id_1, &wp->hit_BC, 0x2000000, 0, 0);
        Set_Atari(&path->box_38, 0x60, 0, 0, wp->work_id_1, &wp->hit_C4, 0x2000000, 0, 0);
    }
}

// A sign that bobs in place and can be read: runs its routine (st0b_sign_tbl), bobs on a sine and
// is solid.
void st0b_sign_move(STAGE_PROP *wp, uint16 *bob)
{
    STCOM_FIXED_VECTOR scale;

    scale                   = st0b_model_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0b_sign_tbl[wp->routine_0](wp, bob);
    wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    wp->position_fixed.x = wp->position.x << 16;
    wp->position_fixed.y = wp->position.y << 16;
    wp->position_fixed.z = wp->position.z << 16;
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
    Solid_set(wp, 1, -1, 0);
}

// Routine 0: model and the bob around its spawn height.
void st0b_sign_init(ST0B_ACTOR *wp, uint16 *bob)
{
    wp->flags_0 = (uint8)wp->flags_0 | 6;
    if (STAGE_GAME.stage_no == 0xD)
    {
        Model_work_init2(wp, 0);
    }
    else
    {
        Model_work_init(wp, NULL);
    }
    wp->color_B4     = 0x808080;
    wp->data_10      = st0b_sign_box;
    wp->timer_C      = 0;
    wp->value_E      = 1;
    bob[0]           = 0;
    bob[1]           = wp->position.y;
    wp->velocity.v.x = 0;
    wp->velocity.v.y = 0;
    wp->velocity.v.z = 0;
    wp->routine_1    = 0;
    wp->routine_0++;
}

// Routine 1: when the player reads it, shows its message (by value_D), fades if its flag is set,
// sets its scene flag and, the first time, sends the player to its room (st0b_sign_dest_tbl).
// Same as st0d_sign_read but for the Room_entry_flags zero store, which sched hoists above the z
// store (retail: after the z store and the angle load).
void st0b_sign_read(ST0B_ACTOR *wp, uint16 *bob)
{
    sint32 msg;
    sint32 flag_on;
    sint32 flag;
    ST0B_ENTRY_DEST *dest;
    STCOM_PL_WORK *pl;

    pl      = &Player_work;
    msg     = st0b_sign_msg_tbl[wp->value_D];
    flag_on = st0b_sign_flag_on_tbl[wp->value_D];
    flag    = st0b_sign_flag_tbl[wp->value_D];
    switch (wp->routine_1)
    {
        case 0:
            if (pl->target_184 == wp)
            {
                pl->target_184 = NULL;
                pl->flags_bd |= 0x40;
                wp->routine_1++;
            }
            break;
        case 1:
            if (msg != 0x7FFFFFFF)
            {
                MojiTaskExec2(0, msg);
            }
            wp->routine_1++;
            break;
        case 2:
            if (msg != 0x7FFFFFFF)
            {
                if (Moji_flag & 0x8000000)
                {
                    break;
                }
                if (flag != 0x7FFFFFFF)
                {
                    if (Sce_flag_test(flag))
                    {
                        Fade_start(10);
                        wp->routine_1 = 3;
                    }
                    else
                    {
                        wp->value_E   = 0;
                        wp->routine_1 = 4;
                    }
                }
                else
                {
                    wp->routine_1 = 4;
                }
            }
            else if (flag != 0x7FFFFFFF)
            {
                if (Sce_flag_test(flag))
                {
                    Fade_start(10);
                    wp->routine_1 = 3;
                }
                else
                {
                    wp->value_E   = 0;
                    wp->routine_1 = 4;
                }
            }
            else
            {
                wp->routine_1 = 4;
            }
            break;
        case 3:
            if (Fade_busy == 0)
            {
                wp->routine_1++;
            }
            break;
        case 4:
            pl->flags_bd &= ~0x40;
            wp->routine_1++;
            break;
        case 5:
            if (flag_on != 0x7FFFFFFF && (flag == 0x7FFFFFFF || Sce_flag_test(flag)))
            {
                Sce_flag_on(flag_on);
            }
            if (wp->value_E == 1)
            {
                dest = st0b_sign_dest_tbl[wp->value_D];
                if (dest != (ST0B_ENTRY_DEST *)0x7FFFFFFF)
                {
                    STAGE_ENTRY_REQ_PTR->mode     = dest->mode_8;
                    STAGE_ENTRY_REQ_PTR->stage    = dest->stage_9;
                    STAGE_ENTRY_REQ_PTR->room     = dest->room_A;
                    STAGE_ENTRY_REQ_PTR->dest_x   = dest->x_0;
                    STAGE_ENTRY_REQ_PTR->dest_y   = dest->y_2;
                    STAGE_ENTRY_REQ_PTR->dest_z   = dest->z_4;
                    STAGE_ENTRY_REQ_PTR->rot      = dest->rot_6;
                    STAGE_ENTRY_REQ_PTR->flags15  = 0;
                    STAGE_ENTRY_REQ_PTR->fade_out = 0xFF;
                    if (wp->value_D == 4)
                    {
                        STAGE_ENTRY_REQ_PTR->fade_in = 0xFF;
                    }
                    else
                    {
                        STAGE_ENTRY_REQ_PTR->fade_in = 2;
                    }
                }
                Ride_clear(wp);
                Close_SHL_WORK(wp);
            }
            else
            {
                wp->value_E   = 1;
                wp->routine_1 = 0;
            }
            break;
    }
}

// Variant 4, a moored boat: runs its routine (st0b_moored_boat_tbl) and builds its matrix.
void st0b_moored_boat_move(STAGE_PROP *wp, uint16 *bob)
{
    STCOM_FIXED_VECTOR scale;
    scale                   = st0b_model_scale;
    wp->position_prev       = wp->position;
    wp->position_fixed_prev = wp->position_fixed;
    wp->rotation_prev       = wp->rotation;
    st0b_moored_boat_tbl[wp->routine_0](wp, bob);
    RotMatrixYXZ(&wp->rotation, &wp->matrix_8C.m);
    ScaleMatrix(&wp->matrix_8C.m, &scale);
    wp->position_AC = wp->position;
}

// Routine 1: bobs on the water (still while byte_C is set).
void st0b_moored_boat_main(STAGE_OBJ *wp, uint16 *bob)
{
    if (wp->u_C.b.byte_C == 0)
    {
        wp->position.y = bob[1] + ((Sin_tbl[bob[0] & 0x3F] * 5) >> 12);
        bob[0]++;
    }
    else
    {
        wp->position.y = bob[1];
    }
    wp->position_fixed.v.x = wp->position.x << 16;
    wp->position_fixed.v.y = wp->position.y << 16;
    wp->position_fixed.v.z = wp->position.z << 16;
}

// A torpedo (SHL kind 0x20, st0b_sub_torpedo_fire): runs its routine (st0b_torpedo_tbl) and
// registers its hit box.
void st0b_torpedo_move(ST0B_10C *wp)
{
    if (wp->routine_0 != 0)
    {
        st0b_torpedo_hit_check(wp);
    }
    st0b_torpedo_tbl[wp->routine_0](wp);
    st0b_torpedo_atari_set(wp);
}

// Routine 0: sets out along its heading with its trail.
void st0b_torpedo_init(ST0B_TRAIL5 *wp)
{
    STCOM_FIXED_VECTOR unused;

    wp->box_78              = st0b_torpedo_box;
    wp->sprite.mode_0       = 0x3DC8002A;
    wp->sprite.color_4.word = 0x2E808080;
    wp->flags_0 |= 2;
    wp->position_fixed.v.x  = wp->position.x << 16;
    wp->position_fixed.v.y  = wp->position.y << 16;
    wp->position_fixed.v.z  = wp->position.z << 16;
    wp->hit_C4              = 0;
    wp->value_C8            = 0;
    wp->sprite.pos_8[0]     = wp->position.x;
    wp->sprite.pos_8[1]     = wp->position.y;
    wp->sprite.pos_8[2]     = wp->position.z;
    wp->position_fixed_prev = wp->position_fixed.v;
    wp->position_prev       = wp->position;
    wp->trail_CC[0].v       = wp->position;
    wp->trail_CC[1].v       = wp->trail_CC[0].v;
    wp->trail_CC[2].v       = wp->trail_CC[1].v;
    wp->trail_CC[3].v       = wp->trail_CC[2].v;
    wp->trail_CC[4].v       = wp->trail_CC[3].v;
    wp->sprite.u_E          = st0b_torpedo_trail_uv_tbl[0].u;
    wp->sprite.v_F          = st0b_torpedo_trail_uv_tbl[0].v;
    wp->sprite.size_10      = 100;
    wp->speed_44[0]         = (uint32)(-rsin(wp->rotation.y) * 5) >> 1;
    wp->speed_44[1]         = 0;
    wp->speed_44[2]         = (uint32)(-rcos(wp->rotation.y) * 5) >> 1;
    wp->accel_4C[0]         = 0;
    wp->accel_4C[1]         = 0;
    wp->accel_4C[2]         = 0;
    wp->routine_2           = 0;
    wp->routine_3           = 0xB4;
    wp->value_7C            = 0;
    wp->routine_0++;
    st0b_torpedo_atari_set((ST0B_10C *)wp);
}

// Routine 1: homes in on the player for 0xB4 frames (sound 0x14B), then blows up.
void st0b_torpedo_run(ST0B_TRAIL5 *wp)
{
    wp->trail_CC[4].v = wp->trail_CC[3].v;
    wp->trail_CC[3].v = wp->trail_CC[2].v;
    wp->trail_CC[2].v = wp->trail_CC[1].v;
    wp->trail_CC[1].v = wp->trail_CC[0].v;
    wp->trail_CC[0].v = wp->position;
    wp->position_fixed.v.x += wp->speed_44[0] << 8;
    wp->position_fixed.v.y += wp->speed_44[1] << 8;
    wp->position_fixed.v.z += wp->speed_44[2] << 8;
    wp->sprite.pos_8[0] = wp->position.x = wp->position_fixed.f.x.words.integer;
    wp->sprite.pos_8[1] = wp->position.y = wp->position_fixed.f.y.words.integer;
    wp->sprite.pos_8[2] = wp->position.z = wp->position_fixed.f.z.words.integer;
    wp->rotation.y += Muku(&wp->position, &ST0B_PL_PTR->pos_3A8, wp->rotation.y & 0xFFF, 0x40);
    wp->speed_44[0] = (uint32)(-rsin(wp->rotation.y) * 5) >> 1;
    wp->speed_44[1] = 0;
    wp->speed_44[2] = (uint32)(-rcos(wp->rotation.y) * 5) >> 1;
    if (--wp->routine_3 == 0)
    {
        st0b_torpedo_explode((STAGE_OBJ *)wp);
        Close_SHL_WORK(wp);
        return;
    }
    if (wp->routine_3 < 0x9D)
    {
        if (++wp->routine_2 >= 10)
        {
            wp->routine_2 = 0;
            Sound_call2(0x14B, &wp->position);
        }
    }
    st0b_torpedo_trail_draw(wp);
}

// Blows up on a hit, in shallows, on a contact or right at the player; otherwise keeps its
// previous position.
void st0b_torpedo_hit_check(ST0B_10C *wp)
{
    STCOM_FIXED_VECTOR unused;

    if ((wp->hit_C4 & 0x1A000000) || Scr_height_calc(&wp->position, NULL, 0, 0xFFFF) < -0x10 ||
        wp->value_7C != 0 || (uint32)wp->dist_80 <= 0xFFFF)
    {
        st0b_torpedo_explode((STAGE_OBJ *)wp);
        Close_SHL_WORK(wp);
        return;
    }
    wp->value_34                    = wp->position_fixed.v.x;
    wp->value_38                    = wp->position_fixed.v.y;
    wp->value_3C                    = wp->position_fixed.v.z;
    wp->value_40                    = wp->position_fixed.v.pad;
    *(STCOM_SVECTOR *)&wp->value_2C = wp->position;
}

// Registers its hit box.
void st0b_torpedo_atari_set(ST0B_10C *wp)
{
    Set_Atari(&wp->position, 0x64, 0, 0x8000, wp->work_id_1, &wp->hit_C4,
              Shl_param_tbl[wp->kind_2]->power_9 | 0x4000000, 0, 0);
}

// Blows up in a splash with drops.
void st0b_torpedo_explode(STAGE_OBJ *wp)
{
    STCOM_EFFECT *ep;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x10;
        ep->variant_3       = 0;
        ep->value_C         = 0;
        ep->sprite.position = wp->position;
    }
    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0         = 5;
        ep->kind_2          = 0x10;
        ep->variant_3       = 1;
        ep->value_C         = 0;
        ep->sprite.position = wp->position;
    }
    st0b_drops_open(1, 0, 8, &wp->position);
}

// Draws the trail. (wp->trail_CC + i) gives retail's addu operand order; trail_CC[i] swaps it.
void st0b_torpedo_trail_draw(ST0B_TRAIL5 *wp)
{
    STCOM23_PACKET *p;
    sint32 i;
    uint32 u;
    uint32 v;

    for (i = 0; i < 5; i++)
    {
        u          = st0b_torpedo_trail_uv_tbl[i + 1].u;
        v          = st0b_torpedo_trail_uv_tbl[i + 1].v;
        p          = Billboard_alloc();
        p->code_4  = 0x2E808080;
        p->xy_8    = (wp->trail_CC + i)->words[0];
        p->z_10    = (wp->trail_CC + i)->words[1];
        p->uv_C    = (v << 8) | 0x3DC80000 | u;
        p->uv_14   = (v << 8) | 0x2A0000 | (u + 0x1F);
        p->uv_1C   = ((v + 0x1F) << 8) | u;
        p->uv_24   = ((v + 0x1F) << 8) | (u + 0x1F);
        p->size_18 = 0x64;
    }
}

void st0b_smoke_column_puff_main(STAGE_SPARK *wp)
{
    STAGE_OBJ *owner;

    owner = wp->owner_2C;
    if (--wp->timer_D == 0 || owner->routine_0 == 2)
    {
        wp->timer_D = 0;
        wp->routine_0++;
    }
    wp->color_18 = wp->timer_D + (wp->timer_D << 8) + (wp->timer_D << 16) + 0x2E000000;
    wp->w_24 += wp->type_F;
    wp->y_1E += wp->rise_28;
}

void st0b_smoke_column_puff_init(STAGE_SPARK *wp)
{
    wp->flags_0 |= 2;
    wp->routine_0++;
    st0b_smoke_column_puff_main(wp);
}

void st0b_smoke_column_puff_close(STCOM_EFFECT *arg0)
{
    Close_EFFECT_WORK(arg0);
}

void st0b_smoke_column_puff_move(STAGE_OBJ *wp)
{
    st0b_smoke_column_puff_tbl[wp->routine_0](wp);
}

void st0b_smoke_column_emit(ST0B_SPARK *wp)
{
    ST0B_SPARK *ep;
    sint32 i;

    if (++wp->routine_3 == 8)
    {
        ep = Open_EFFECT_WORK();
        if (ep != NULL)
        {
            ep->flags_0   = 1;
            ep->variant_3 = 1;
            ep->flags_6   = wp->flags_6;
            ep->value_C   = 0;
            ep->timer_D   = (rand() & 7) * 2 + 0x40;
            ep->x_1C      = wp->x_1C + (rand() & 0xF);
            ep->y_1E      = wp->y_1E;
            ep->z_20      = wp->z_20 + (rand() & 0xF);
            ep->mode_14   = 0x3D48004E;
            ep->u_22      = ((rand() & 3) << 5) + 0x20;
            ep->v_23      = 0;
            ep->w_24      = wp->width_E;
            ep->type_F    = wp->type_F;
            ep->rise_28   = wp->rise_28;
            ep->owner_2C  = wp;
            for (i = 0; i < wp->count_26; i++)
            {
                st0b_smoke_column_puff_move(ep);
            }
            wp->count_26  = 0;
            wp->routine_3 = rand() & 3;
        }
    }
}

void st0b_smoke_column_move(STAGE_OBJ *wp)
{
    if (wp->variant_3 == 1)
    {
        st0b_smoke_column_puff_move(wp);
        return;
    }
    if (wp->routine_0 != 2)
    {
        st0b_smoke_column_emit(wp);
        return;
    }
    Close_EFFECT_WORK((STCOM_EFFECT *)wp);
}

ST0B_SPARK *st0b_smoke_column_open(STCOM_SVECTOR *pos, sint32 width, sint32 type, sint32 count,
                                   sint32 rise, uint8 hide)
{
    ST0B_SPARK *ep;
    sint32 i;

    ep = Open_EFFECT_WORK();
    if (ep != NULL)
    {
        ep->flags_0   = 1;
        ep->kind_2    = 0;
        ep->variant_3 = 0;
        ep->value_C   = 0;
        ep->width_E   = width;
        ep->type_F    = type;
        ep->x_1C      = pos->x;
        ep->y_1E      = pos->y;
        ep->z_20      = pos->z;
        ep->count_26  = count;
        if (hide)
        {
            ep->flags_6 |= 0x20;
        }
        else
        {
            ep->flags_6 &= ~0x20;
        }
        ep->rise_28 = rise;
        for (i = 0; i < (sint16)count; i++)
        {
            st0b_smoke_column_emit(ep);
        }
    }
    return ep;
}
