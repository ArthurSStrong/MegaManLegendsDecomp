#include "common.h"
#include "code_80037fb4.h"
#include "player.h"

// Small data reached through $gp
sint32 camera_turn_step;
sint32 camera_dist;
sint32 D_80097D30;
sint32 D_80097D34;
sint32 D_80097D38;
sint32 D_80097D3C;
sint32 D_80097D40;
sint32 D_80097D44;
sint32 camera_dist_wait;
sint32 camera_zoom_on;
sint32 camera_zoom_timer;
sint32 camera_zoom_dist;
sint32 camera_cmd_head;
uint32 camera_cmd_num;
sint32 camera_follow_timer;
sint32 D_8009866C;
sint32 camera_event_on_saved;
sint32 camera_event_no_saved;
sint32 camera_set_x;
sint32 camera_set_y;
sint32 camera_set_z;
sint32 camera_set_dist;
sint32 camera_set_rot;
sint32 camera_set_pitch;
sint32 camera_pl_speed;
sint32 D_80098698;
sint16 camera_hit_x;
sint16 camera_hit_y;
sint16 camera_hit_z;

void Camera_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    sint32 v[3];
    sint32 r;

    *(CAM_VEC *)&camera_set_x = *vec;
    Camera_work.rot_B8.vx     = -arg3 & 0xFFF;
    camera_set_dist           = arg1;
    camera_set_rot            = arg2;
    camera_set_pitch          = arg3;
    Camera_work.rot_B8.vy     = arg2 & 0xFFF;
    Camera_work.rot_B8.vz     = 0;
    RotMatrixYXZ(&Camera_work.rot_B8, CAM_MATRIX_C);
    TransposeMatrix(CAM_MATRIX_C, CAM_MATRIX_E);
    r    = arg1 << CAM_SHIFT;
    v[0] = (-vec->x << CAM_SHIFT) + ((((r * rsin(arg2)) >> 12) * rcos(arg3)) >> 12);
    v[1] = (-vec->y << CAM_SHIFT) + ((r * rsin(arg3)) >> 12);
    v[2] = (-vec->z << CAM_SHIFT) + ((((r * rcos(arg2)) >> 12) * rcos(arg3)) >> 12);
    ApplyMatrixLV(CAM_MATRIX_E, v, CAM_VECTOR_F);
    *CAM_MATRIX_A           = *CAM_MATRIX_E;
    v[0]                    = ((((arg1 * rsin(arg2)) >> 12) * rcos(arg3)) >> 12) - vec->x;
    v[1]                    = ((arg1 * rsin(arg3)) >> 12) - vec->y;
    v[2]                    = ((((arg1 * rcos(arg2)) >> 12) * rcos(arg3)) >> 12) - vec->z;
    Camera_work.pos_prev_A8 = Camera_work.pos_98;
    CAM_POS_X               = -v[0];
    Camera_work.pos_98.x    = CAM_POS_X;
    CAM_POS_Y               = -v[1];
    Camera_work.pos_98.y    = CAM_POS_Y;
    CAM_POS_Z               = -v[2];
    Camera_work.pos_98.z    = CAM_POS_Z;
    ApplyMatrixLV(CAM_MATRIX_E, v, v);
    CAM_VIEW[0] = v[0];
    CAM_VIEW[1] = v[1];
    CAM_VIEW[2] = v[2];
}

void Camera_pos_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.pos_48 = *vec;
    Camera_set(vec, arg1, arg2, arg3);
}

void Camera_look_at(CAM_VEC *vec, CAM_VEC *target)
{
    sint32 unused[24];
    sint32 dist;
    sint32 sq;
    sint32 yaw;

    Camera_work.pos_48 = *vec;
    sq                 = (vec->x - target->x) * (vec->x - target->x) +
                         (vec->z - target->z) * (vec->z - target->z);
    dist               = SquareRoot0(sq);
    if (dist != 0)
    {
        dist = (sq / dist + dist) >> 1;
    }
    yaw = ratan2(target->x - vec->x, target->z - vec->z) + 0x800;
    Camera_set(vec, dist, yaw, -ratan2(target->y - vec->y, dist));
}

void Camera_look_at2(CAM_VEC *vec, CAM_VEC *target)
{
    Camera_work.pos_48 = *vec;
    Camera_look_at(vec, target);
}

void camera_angle_set(CAM_VEC *pos, sint32 arg1, sint32 arg2)
{
    sint32 v[3];
    sint16 x;
    sint16 y;
    sint16 z;

    Camera_work.rot_B8.vx = -arg2 & 0xFFF;
    Camera_work.rot_B8.vy = arg1 & 0xFFF;
    Camera_work.rot_B8.vz = 0;
    RotMatrixYXZ(&Camera_work.rot_B8, CAM_MATRIX_C);
    TransposeMatrix(CAM_MATRIX_C, CAM_MATRIX_E);
    v[0] = -pos->x;
    v[1] = -pos->y;
    v[2] = -pos->z;
    ApplyMatrixLV(CAM_MATRIX_E, v, CAM_VECTOR_F);
    x                     = -v[0];
    y                     = -v[1];
    z                     = -v[2];
    *(sint16 *)0x1F800028 = x;
    *(sint16 *)0x1F80002A = y;
    *(sint16 *)0x1F80002C = z;
    *CAM_MATRIX_A         = *CAM_MATRIX_E;
    Camera_work.pos_98.x  = x;
    Camera_work.pos_98.y  = y;
    Camera_work.pos_98.z  = z;
}

// The D_8009A55C table has no symbol, so the clear loop indexes D_8009A598 (its last word).
// D_80098698 and camera_dist are set first after the loop and D_80097D34 separately: that gives
// retail's early 0x200 load and its store order.
void Camera_init(void)
{
    CAM_SAVE *cw;
    sint32 x;
    sint32 y;
    sint32 z;
    sint32 i;

    cw = (CAM_SAVE *)&Camera_work;
    Mem_clear(cw, &cw->w[0x38]);
    *(uint8 *)cw = 1;
    x            = Player_work.position.x;
    y            = Player_work.position.y;
    z            = Player_work.position.z;
    Camera_work.dist_0C = Camera_work.dist_24 = Camera_work.dist_3C = 0x200;
    Camera_work.height_14 = Camera_work.height_2C = Camera_work.height_44 = 0x30;
    Camera_work.ofs_pos_58.y           = 0x96;
    Camera_work.mode_1                 = 0;
    Camera_work.cur_weight_2           = 0;
    Camera_work.weight_cut_3           = 0;
    *(uint32 *)&Camera_work.mode_4     = 0;
    *(uint32 *)&Camera_work.aim_mode_8 = 0;
    Camera_work.ofs_dist_18            = 0;
    Camera_work.ofs_height_20          = 0;
    Camera_work.ofs_rot_1C             = 0;
    Camera_work.rot_10 = Camera_work.rot_28 = Camera_work.rot_40 = 0;
    cw->w[0x38]                          = 0;
    Camera_work.pos_98.x = Camera_work.pos_48.x = Camera_work.pos_68.x = Camera_work.pos_88.x = x;
    Camera_work.pos_98.y = Camera_work.pos_48.y = Camera_work.pos_68.y = Camera_work.pos_88.y = y;
    Camera_work.pos_98.z = Camera_work.pos_48.z = Camera_work.pos_68.z = Camera_work.pos_88.z = z;
    Camera_work.follow_mode_5 = 0;
    Camera_work.behind_mode_6 = 0;
    Camera_work.swing_7       = 0;
    Camera_work.mode_4        = 1;
    Camera_work.blend_timer_A = -1;
    camera_follow_timer       = 0;
    D_8009866C                = 0;
    camera_event_on_saved     = 0;
    camera_event_no_saved     = 0;
    camera_set_z              = 0;
    camera_set_y              = 0;
    camera_set_x              = 0;
    camera_set_pitch          = 0;
    camera_set_rot            = 0;
    camera_set_dist           = 0;
    camera_pl_speed           = 0;
    camera_turn_step          = 0;
    for (i = 15; i >= 0; i--)
    {
        D_8009A598[i - 15] = 0;
    }
    D_80098698        = 0;
    camera_dist       = 0x200;
    D_80097D30        = 0x30;
    D_80097D38        = 0x300;
    D_80097D3C        = 10;
    D_80097D40        = 20;
    D_80097D44        = 3;
    camera_dist_wait  = 60;
    camera_zoom_on    = 1;
    camera_zoom_timer = 1;
    D_80097D34        = 0x200;
    camera_zoom_dist  = 0x4B0;
    Camera_set((CAM_VEC *)&cw->w[0x12], cw->w[3], cw->w[4], cw->w[5]);
    Camera_cmd_set(Camera_cmd_init);
    camera_view_init();
}

// Camera update through the cw pointer (retail keeps &Camera_work in s0). Retail reuses its
// locals: the case 0 blend weight is blend, case 4's angle difference is rot (computed before
// the cur < want test), and the wrap test keeps alt_rot_34 - rot in speed. The abs is a ternary.
void Camera_update(void)
{
    CAM_VEC pos;
    CAM_VEC unused;
    CAM_WORK *cw;
    sint32 cur;
    sint32 want;
    sint32 diff;
    sint32 step;
    sint32 speed;
    sint32 rot;
    sint32 total;
    sint32 rest;
    sint32 blend;
    sint32 wrap;
    sint32 base;
    sint32 near;

    camera_cmd_exec();
    cw = &Camera_work;
    if (Camera_work.mode_4 != 1)
    {
        Sce_camera_apply();
        camera_follow_timer = 0;
        return;
    }
    camera_follow_timer++;
    if (Camera_work.behind_mode_6 != 0)
    {
        camera_behind_player();
        D_8009866C = Camera_work.behind_mode_6;
        return;
    }
    switch (Camera_work.follow_mode_5)
    {
        case 0:
            if (cw->blend_timer_A >= 0)
            {
                if (Scene_work.routine_0 == 0 &&
                    (*(sint32 *)&Player_work.position.x !=
                         *(sint32 *)&Player_work.position_prev.x ||
                     Player_work.position.z != Player_work.position_prev.z))
                {
                    cw->pos_88.x = Player_work.position.x;
                    cw->pos_88.y = Player_work.position.y - cw->ofs_pos_58.y;
                    cw->pos_88.z = Player_work.position.z;
                }
                if (cw->blend_timer_A != 0)
                {
                    cw->blend_timer_A += cw->blend_step_9;
                    if (cw->blend_timer_A < 0)
                    {
                        cw->blend_timer_A = 0;
                    }
                    blend         = cw->blend_timer_A;
                    cw->dist_0C   = (cw->dist_24 * blend + cw->dist_3C * (0x40 - blend)) >> 6;
                    cw->height_14 = (cw->height_2C * blend + cw->height_44 * (0x40 - blend)) >> 6;
                    cw->pos_48.y  = (cw->pos_68.y * blend + cw->pos_88.y * (0x40 - blend)) >> 6;
                    if (cw->aim_mode_8 == 3)
                    {
                        cw->rot_10 = Player_work.rotation.y + 0x800;
                    }
                    else
                    {
                        cw->rot_10 = (cw->rot_28 * blend + cw->rot_40 * (0x40 - blend)) >> 6;
                    }
                    cw->pos_48.x = (cw->pos_68.x * blend + cw->pos_88.x * (0x40 - blend)) >> 6;
                    cw->pos_48.z = (cw->pos_68.z * blend + cw->pos_88.z * (0x40 - blend)) >> 6;
                }
                else
                {
                    cw->blend_timer_A = -1;
                    cw->dist_0C       = cw->dist_3C;
                    cw->height_14     = cw->height_44;
                    cw->pos_48.y      = cw->pos_88.y;
                    if (cw->aim_mode_8 == 3)
                    {
                        cw->rot_10 = Player_work.rotation.y + 0x800;
                    }
                    else
                    {
                        cw->rot_10 = cw->rot_40;
                    }
                    cw->pos_48.x = cw->pos_88.x;
                    cw->pos_48.z = cw->pos_88.z;
                    if (cw->mode_1 == 2)
                    {
                        cw->mode_1 = 0;
                    }
                }
            }
            else if (cw->mode_1 == 0)
            {
                if (cw->aim_mode_8 == 3)
                {
                    cw->rot_10 = Player_work.rotation.y + 0x800;
                }
                else
                {
                    cw->pos_48.x = Player_work.position.x;
                    cw->pos_48.y = Player_work.position.y - cw->ofs_pos_58.y;
                    cw->pos_48.z = Player_work.position.z;
                    if (camera_follow_timer == 1)
                    {
                        cw->rot_10 = Player_work.rotation.y + 0x800;
                    }
                    else
                    {
                        speed      = (Player_work.turn_speed >= 0) ? Player_work.turn_speed
                                                                 : -Player_work.turn_speed;
                        camera_pl_speed = speed;
                        if (speed != 0)
                        {
                            if (speed >= 0x48)
                            {
                                camera_turn_step += 6;
                                if (camera_turn_step >= 0x48)
                                {
                                    camera_turn_step = 0x48;
                                }
                            }
                            else
                            {
                                camera_turn_step = speed * 7 / 8;
                            }
                        }
                        else
                        {
                            diff = camera_rot_dist(Player_work.rotation.y + 0x800, cw->rot_10);
                            if (diff >= 0x200)
                            {
                                camera_turn_step = 0x80;
                            }
                            else
                            {
                                camera_turn_step = diff / 4;
                                if (camera_turn_step < 0x18)
                                {
                                    camera_turn_step = 0x18;
                                }
                            }
                        }
                        cw->rot_10 =
                            camera_rot_limit(Player_work.rotation.y + 0x800, camera_turn_step,
                                             0x200);
                    }
                    if ((sint8)Player_work.camera_run_flag == 1)
                    {
                        camera_hit_x = cw->pos_98.x;
                        camera_hit_y = cw->pos_98.y;
                        camera_hit_z = cw->pos_98.z;
                        if (Scr_line_calc((PL_SHORT_VECTOR *)&camera_hit_x,
                                          (PL_SHORT_VECTOR *)&camera_hit_x, &Camera_hit_box,
                                          0xFFFF) == 0)
                        {
                            camera_dist_wait = 0x3C;
                            camera_dist += 0xA;
                        }
                        else if (camera_dist_wait == 0)
                        {
                            camera_dist -= 0xA;
                        }
                        else
                        {
                            camera_dist_wait--;
                        }
                    }
                    else if (camera_dist_wait == 0)
                    {
                        camera_dist -= 0xA;
                    }
                    else
                    {
                        camera_dist_wait--;
                    }
                    if (camera_dist > 0x300)
                    {
                        camera_dist = 0x300;
                    }
                    if (camera_dist < 0x200)
                    {
                        camera_dist = 0x200;
                    }
                    cw->dist_0C = camera_dist;
                }
            }
            break;
        case 1:
            if (Joy2.pressed & 0x400)
            {
                cw->follow_mode_5 = 2;
            }
            break;
        case 2:
            if (Joy2.pressed & 0x400)
            {
                cw->follow_mode_5 = 3;
            }
            if (cw->target_E0 != NULL)
            {
                cw->pos_48.x = cw->target_E0->position.x;
                cw->pos_48.y = cw->target_E0->position.y - cw->ofs_pos_58.y;
                cw->pos_48.z = cw->target_E0->position.z;
                cw->rot_10   = cw->target_E0->rotation.y + 0x800;
            }
            break;
        case 3:
            if (Joy2.pressed & 0x400)
            {
                cw->follow_mode_5 = 5;
                goto follow;
            }
            else
            {
                if (cw->target_E0 != NULL)
                {
                    cw->pos_48.x = cw->target_E0->position.x;
                    cw->pos_48.y = cw->target_E0->position.y - cw->ofs_pos_58.y;
                    cw->pos_48.z = cw->target_E0->position.z;
                }
            }
            break;
        case 6:
            break;
        case 4:
            cur  = cw->rot_10 & 0xFFF;
            want = (Player_work.rotation.y + 0x800) & 0xFFF;
            rot  = want - cur;
            if (cur < want)
            {
                if (rot > 0x60)
                {
                    step = -0x60;
                    base = want - 0x1000;
                    if (rot < cur - base)
                    {
                        step = 0x60;
                    }
                    goto turn;
                }
            }
            else
            {
                rot = cur - want;
                if (cur != want && rot > 0x60)
                {
                    step = 0x60;
                    base = cur - 0x1000;
                    if (rot < want - base)
                    {
                        step = -0x60;
                    }
                    goto turn;
                }
            }
            cw->rot_10 = want;
            Camera_cmd_set(Camera_cmd_turned);
            goto aim;
        turn:
            cw->rot_10 += step;
        aim:
            cw->pos_48.x = Player_work.position.x;
            cw->pos_48.y = Player_work.position.y - cw->ofs_pos_58.y;
            cw->pos_48.z = Player_work.position.z;
            break;
        default:
            if (Joy2.pressed & 0x400)
            {
                cw->follow_mode_5 = 0;
            }
        follow:
            cw->pos_48.x = Player_work.position.x;
            cw->pos_48.y = Player_work.position.y - cw->ofs_pos_58.y;
            cw->pos_48.z = Player_work.position.z;
            cw->rot_10   = Player_work.rotation.y + 0x800;
            break;
    }
    total = 0x100 - cw->weight_cut_3;
    blend = cw->cur_weight_2;
    rest  = total - blend;
    if (blend != 0)
    {
        rot = cw->rot_10;
        if (rot < cw->alt_rot_34)
        {
            speed = cw->alt_rot_34 - rot;
            base  = cw->alt_rot_34 - 0x1000;
            if (rot - base < speed)
            {
                rot += 0x1000;
            }
        }
        else
        {
            near = rot - cw->alt_rot_34;
            wrap = rot - 0x1000;
            if (cw->alt_rot_34 - wrap < near)
            {
                rot = wrap;
            }
        }
        pos.x = (cw->alt_pos_78.x * rest + cw->pos_48.x * blend) / total;
        pos.y = (cw->alt_pos_78.y * rest + cw->pos_48.y * blend) / total;
        pos.z = (cw->alt_pos_78.z * rest + cw->pos_48.z * blend) / total;
        Camera_set(&pos, (cw->alt_dist_30 * rest + cw->dist_0C * blend) / total,
                   (cw->alt_rot_34 * rest + rot * blend) / total,
                   (cw->alt_height_38 * rest + cw->height_14 * blend) / total);
        return;
    }
    cw->pos_48.y -= cw->swing_7;
    Camera_set(&cw->pos_48, cw->dist_0C, cw->rot_10 + cw->ofs_rot_1C,
               cw->height_14 + cw->ofs_height_20);
    if (cw->swing_7 != 0)
    {
        if (cw->swing_7 < 10)
        {
            cw->swing_7 = 0;
        }
        else
        {
            cw->swing_7 -= 10;
        }
    }
}

// Camera behind the player while Camera_work.behind_mode_6 is set; pad bit 1 switches the distance
// between 0x4B0 and 0x190 over 16 frames.
void camera_behind_player(void)
{
    CAM_WORK *cw;

    cw                   = &Camera_work;
    Camera_work.pos_48.x = Player_work.position.x;
    Camera_work.pos_48.y = Player_work.position.y - 0xD2;
    Camera_work.pos_48.z = Player_work.position.z;
    Camera_work.rot_10   = Player_work.rotation.y + 0x800;
    if (camera_zoom_on != 0)
    {
        if (--camera_zoom_timer == 0)
        {
            camera_zoom_on = 0;
        }
        Camera_work.dist_0C =
            (Camera_work.dist_0C * camera_zoom_timer +
             camera_zoom_dist * (0x10 - camera_zoom_timer)) >>
            4;
    }
    else if (Joy1.pressed & 1)
    {
        if (++Camera_work.behind_mode_6 >= 3)
        {
            Camera_work.behind_mode_6 = 1;
        }
        switch (Camera_work.behind_mode_6 - 1)
        {
            case 0:
                camera_zoom_dist  = 0x4B0;
                camera_zoom_timer = 0x10;
                camera_zoom_on    = 1;
                break;
            case 1:
                camera_zoom_dist  = 0x190;
                camera_zoom_timer = 0x10;
                camera_zoom_on    = 1;
                break;
        }
    }
    Camera_work.aim_mode_8 = 1;
    cw->pos_48.y -= cw->swing_7;
    Camera_set(&cw->pos_48, cw->dist_0C, cw->rot_10, cw->height_14);
    if (cw->swing_7 != 0)
    {
        if (cw->swing_7 < 10)
        {
            cw->swing_7 = 0;
        }
        else
        {
            cw->swing_7 -= 10;
        }
    }
}

void camera_nop_949c(void)
{
}

void camera_nop_94a4(void)
{
}

// Leaving aim: blends back to distance 0x200 / height 0x30, or snaps there if no blend runs.
void Camera_aim_end(void)
{
    if (CAMERA_WORK_VIEW.aim_mode_8 != 0)
    {
        CAMERA_WORK_VIEW.blend_timer_A = 0x40 - (uint8)CAMERA_WORK_VIEW.blend_timer_A;
        CAMERA_WORK_VIEW.dist_24       = CAMERA_WORK_VIEW.dist_0C;
        CAMERA_WORK_VIEW.height_2C     = CAMERA_WORK_VIEW.height_14;
        CAMERA_WORK_VIEW.pos_68        = CAMERA_WORK_VIEW.pos_48;
        CAMERA_WORK_VIEW.dist_3C       = 0x200;
        CAMERA_WORK_VIEW.height_44     = 0x30;
        CAMERA_WORK_VIEW.pos_88        = CAMERA_WORK_VIEW.pos_48;
        CAMERA_WORK_VIEW.ofs_pos_58.y  = 0x96;
        CAMERA_WORK_VIEW.pos_88.y      = Player_work.position.y - 0x96;
        CAMERA_WORK_VIEW.aim_mode_8    = 0;
        CAMERA_WORK_VIEW.blend_step_9  = -8;
        CAMERA_WORK_VIEW.rot_40        = CAMERA_WORK_VIEW.rot_10;
        CAMERA_WORK_VIEW.rot_28        = CAMERA_WORK_VIEW.rot_10;
    }
    else
    {
        CAMERA_WORK_VIEW.height_14     = 0x30;
        CAMERA_WORK_VIEW.dist_0C       = 0x200;
        CAMERA_WORK_VIEW.blend_timer_A = 0;
    }
}

// Snaps height 0x30, distance 0x200 and the mode fields back to their defaults.
void Camera_view_default(void)
{
    Camera_work.height_14     = 0x30;
    Camera_work.dist_0C       = 0x200;
    Camera_work.blend_timer_A = -1;
    Camera_work.aim_mode_8    = 0;
    Camera_work.ofs_pos_58.y  = 0x96;
    Camera_work.mode_1        = 0;
}

void Camera_height_set(sint32 arg)
{
    if (Camera_work.behind_mode_6 != 0)
    {
        Camera_work.height_14 = arg;
        return;
    }
    if (Camera_work.mode_1 != 0)
    {
        return;
    }
    if (Camera_work.aim_mode_8 == 0)
    {
        Camera_work.blend_timer_A = 0x40;
        camera_dist               = 0x200;
        Camera_work.dist_24       = Camera_work.dist_0C;
        Camera_work.height_2C     = Camera_work.height_14;
        Camera_work.pos_68        = Camera_work.pos_48;
        Camera_work.dist_3C       = 0x190;
        Camera_work.height_44     = arg;
        Camera_work.pos_88        = Camera_work.pos_48;
        Camera_work.ofs_pos_58.y  = 0xD2;
        Camera_work.pos_88.y      = Player_work.position.y - 0xD2;
        Camera_work.aim_mode_8    = 3;
        Camera_work.blend_step_9  = -8;
        Camera_work.rot_28 = Camera_work.rot_40 = Camera_work.rot_10;
    }
    else if (Camera_work.aim_mode_8 == 3)
    {
        Camera_work.height_14 = arg;
        Camera_work.height_44 = arg;
        if (Camera_work.blend_timer_A <= 0)
        {
            Camera_work.pos_48.x = Player_work.position.x;
            Camera_work.pos_48.y = Player_work.position.y - Camera_work.ofs_pos_58.y;
            Camera_work.pos_48.z = Player_work.position.z;
        }
    }
}

void camera_view_init(void)
{
    Camera_work.height_14 = 0x30;
    Camera_work.dist_0C = camera_dist = 0x200;
    Camera_work.blend_timer_A   = -1;
    Player_work.camera_run_flag = 0;
}

void Camera_reset(void)
{
    sint32 x;
    sint32 y;
    sint32 z;
    sint32 rot;

    x                     = Player_work.position.x;
    y                     = Player_work.position.y;
    z                     = Player_work.position.z;
    rot                   = Player_work.rotation.y;
    Camera_work.height_14 = 0x30;
    Camera_work.dist_0C = camera_dist = 0x200;
    Camera_work.blend_timer_A   = -1;
    Camera_work.mode_1          = 0;
    Player_work.camera_run_flag = 0;
    Camera_work.ofs_pos_58.y    = 0x96;
    Camera_work.pos_48.x        = Camera_work.pos_68.x = Camera_work.pos_88.x = x;
    Camera_work.pos_48.y        = Camera_work.pos_68.y = Camera_work.pos_88.y = y;
    Camera_work.pos_48.z        = Camera_work.pos_68.z = Camera_work.pos_88.z = z;
    Camera_work.rot_10 = rot + 0x800;
}

void Swing_Camera(sint32 arg0)
{
    if (arg0 > 0)
    {
        Camera_work.swing_7 = arg0;
    }
}

void Swing_Camera2(sint32 arg0, uint32 arg1, uint32 arg2, CAM_DELTA *pos)
{
    sint32 d[3];
    uint32 dist;

    if (arg0 > 0)
    {
        d[0] = *(sint16 *)0x1F800028 - pos->x;
        d[1] = *(sint16 *)0x1F80002A - pos->y;
        d[2] = *(sint16 *)0x1F80002C - pos->z;
        dist = SquareRoot0(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (arg2 >= dist)
        {
            if (dist < arg1)
            {
                d[2] = arg1;
            }
            Camera_work.swing_7 = (arg2 - dist) * arg0 / (arg2 - arg1);
        }
    }
}

sint32 camera_cmd_push(uint32 *cmd)
{
    uint32 n;

    n = camera_cmd_num;
    if (n >= 8)
    {
        return 0;
    }
    camera_cmd_num                              = n + 1;
    Camera_cmd_queue[(camera_cmd_head + n) & 7] = cmd;
    return 1;
}

void Camera_cmd_set(void *data)
{
    camera_cmd_head = 0;
    camera_cmd_num  = 0;
    camera_cmd_push(data);
}

void camera_cmd_exec(void)
{
    uint32 *cmd;

    if (camera_cmd_num != 0)
    {
        cmd = Camera_cmd_queue[camera_cmd_head];
        camera_cmd_num--;
        switch (*cmd)
        {
            case 0:
            case 5:
            case 6:
                break;
            case 1:
                Camera_work.follow_mode_5 = 0;
                break;
            case 3:
                Camera_save               = *(CAM_SAVE *)&Camera_work;
                Camera_work.follow_mode_5 = 6;
                break;
            case 4:
                *(CAM_SAVE *)&Camera_work = Camera_save;
                // fall through
            case 2:
                Camera_work.follow_mode_5 = 4;
                break;
        }
    }
}

sint32 Camera_pitch_get(void)
{
    if (Camera_work.aim_mode_8 == 0)
    {
        return 0;
    }
    return Camera_work.height_14;
}

// The blend of the alternative view (camera_alt_view_set) with the current one: arg0 is the current
// view's weight (0 turns the blend off) out of 0x100 - arg1.
void camera_alt_weight_set(uint8 arg0, uint8 arg1)
{
    Camera_work.cur_weight_2 = arg0;
    Camera_work.weight_cut_3 = arg1;
}

void camera_now_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.pos_48    = *vec;
    Camera_work.dist_0C   = arg1;
    Camera_work.rot_10    = arg2;
    Camera_work.height_14 = arg3;
}

void camera_alt_view_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.alt_pos_78    = *vec;
    Camera_work.alt_dist_30   = arg1;
    Camera_work.alt_rot_34    = arg2;
    Camera_work.alt_height_38 = arg3;
}

void Camera_blend_from_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.pos_68    = *vec;
    Camera_work.dist_24   = arg1;
    Camera_work.rot_28    = arg2;
    Camera_work.height_2C = arg3;
}

void camera_offset_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.ofs_pos_58    = *vec;
    Camera_work.ofs_dist_18   = arg1;
    Camera_work.ofs_rot_1C    = arg2;
    Camera_work.ofs_height_20 = arg3;
}

void camera_blend_to_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    Camera_work.pos_88    = *vec;
    Camera_work.dist_3C   = arg1;
    Camera_work.rot_40    = arg2;
    Camera_work.height_44 = arg3;
}

void Camera_pos_shift(CAM_DELTA *delta)
{
    Camera_work.pos_68.x += delta->x;
    Camera_work.pos_68.y += delta->y;
    Camera_work.pos_68.z += delta->z;
    Camera_work.pos_88.x += delta->x;
    Camera_work.pos_88.y += delta->y;
    Camera_work.pos_88.z += delta->z;
}

// Restores the event saved by Camera_move_set_pause, without the camera return.
void camera_move_resume(void)
{
    camera_dist                 = 0x200;
    Player_work.camera_run_flag = 0;
    Scene_work.routine_1        = camera_event_no_saved;
    Scene_work.routine_0        = camera_event_on_saved;
}

void Camera_return_resume(void)
{
    Scene_work.routine_1 = camera_event_no_saved;
    Scene_work.routine_0 = camera_event_on_saved;
    Camera_return_set();
}

// camera_dist and dist_3C get 0x200 in separate statements, with the ofs_pos_58.y store between
// them; the chained form schedules the dist_0C load first. The x + 0x1000 - y wrap form fixes
// the dir/near registers (as Camera_move_set).
void Camera_return_set(void)
{
    sint32 base;
    sint32 dir;
    sint32 rot;

    Camera_work.mode_1          = 2;
    Camera_work.blend_timer_A   = 0x40;
    Camera_work.pos_68          = Camera_work.pos_48;
    camera_dist                 = 0x200;
    Camera_work.ofs_pos_58.y    = 0x96;
    Camera_work.dist_3C         = 0x200;
    Camera_work.height_44       = 0x30;
    Camera_work.blend_step_9    = -4;
    Camera_work.dist_24         = Camera_work.dist_0C;
    base                        = Camera_work.rot_10 & 0xFFF;
    Camera_work.pos_88.x        = Player_work.position.x;
    Player_work.camera_run_flag = 0;
    Camera_work.rot_28          = base;
    Camera_work.height_2C       = Camera_work.height_14;
    Camera_work.pos_88.y        = Player_work.position.y - 0x96;
    Camera_work.pos_88.z        = Player_work.position.z;
    rot                         = Player_work.rotation.y + 0x800;
    Camera_work.rot_40 = dir = rot & 0xFFF;
    if (dir < base)
    {
        if (base - dir > dir + 0x1000 - base)
        {
            Camera_work.rot_40 = dir + 0x1000;
        }
    }
    else
    {
        if (dir - base > base + 0x1000 - dir)
        {
            Camera_work.rot_28 = base + 0x1000;
        }
    }
}

void Camera_move_set_pause(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    sint32 saved1;
    sint32 saved0;

    saved1                = Scene_work.routine_1;
    Scene_work.routine_1  = 0xFF;
    saved0                = Scene_work.routine_0;
    Scene_work.routine_0  = 1;
    camera_event_no_saved = saved1;
    camera_event_on_saved = saved0;
    Camera_move_set(vec, arg1, arg2, arg3);
}

// The wrap distance is written x + 0x1000 - y so the near distance is computed first.
void Camera_move_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3)
{
    sint32 base;

    Camera_work.mode_1        = 1;
    Camera_work.blend_timer_A = 0x40;
    Camera_work.pos_68        = Camera_work.pos_48;
    Camera_work.dist_24       = Camera_work.dist_0C;
    camera_dist               = 0x200;
    arg2 &= 0xFFF;
    Player_work.camera_run_flag = 0;
    Camera_work.rot_28          = Camera_work.rot_10 & 0xFFF;
    Camera_work.height_2C       = Camera_work.height_14;
    Camera_work.pos_88          = *vec;
    Camera_work.dist_3C         = arg1;
    Camera_work.rot_40          = arg2;
    Camera_work.height_44       = arg3;
    Camera_work.blend_step_9    = -4;
    base                        = Camera_work.rot_28;
    if (arg2 < base)
    {
        if (base - arg2 > arg2 + 0x1000 - base)
        {
            Camera_work.rot_40 = arg2 + 0x1000;
        }
    }
    else
    {
        if (arg2 - base > base + 0x1000 - arg2)
        {
            Camera_work.rot_28 = base + 0x1000;
        }
    }
}

sint32 Camera_moving(void)
{
    return Camera_work.blend_timer_A >= 0;
}

sint32 camera_rot_limit(sint32 arg0, sint32 arg1, sint32 arg2)
{
    sint32 b;
    sint32 near;
    sint32 far;
    sint32 wrap;
    sint32 wrap2;
    sint32 v;
    sint32 lim;

    arg0 &= 0xFFF;
    b = Camera_work.rot_10 & 0xFFF;
    if (arg0 < b)
    {
        near  = b - arg0;
        wrap2 = b - 0x1000;
        far   = arg0 - wrap2;
        if (far < near)
        {
            if (arg2 < far)
            {
                return arg0 - arg2;
            }
            v = b + arg1;
            if (arg0 + 0x1000 < v)
            {
                return arg0;
            }
            return v;
        }
        if (arg2 < near)
        {
            return arg0 + arg2;
        }
        v = b - arg1;
        if (v < arg0)
        {
            return arg0;
        }
        return v;
    }
    near = arg0 - b;
    wrap = arg0 - 0x1000;
    far  = b - wrap;
    if (far < near)
    {
        if (arg2 < far)
        {
            return arg0 + arg2;
        }
        v = b - arg1;
        if (v < wrap)
        {
            return arg0;
        }
        return v;
    }
    if (arg2 < near)
    {
        return arg0 - arg2;
    }
    v   = arg0;
    lim = b + arg1;
    if (v < lim)
    {
        return v;
    }
    return lim;
}

sint32 camera_rot_dist(sint32 arg0)
{
    sint32 b;
    sint32 near;
    sint32 far;
    sint32 wrap;

    arg0 &= 0xFFF;
    b = Camera_work.rot_10 & 0xFFF;
    if (arg0 < b)
    {
        near = b - arg0;
        wrap = b - 0x1000;
        far  = arg0 - wrap;
    }
    else
    {
        near = arg0 - b;
        wrap = arg0 - 0x1000;
        far  = b - wrap;
    }
    if (far < near)
    {
        return far;
    }
    return near;
}

// Twin of Camera_return_set.
void Camera_return_set2(void)
{
    sint32 base;
    sint32 dir;

    Camera_work.mode_1          = 2;
    Camera_work.blend_timer_A   = 0x40;
    Camera_work.pos_68          = *(CAM_VEC *)&camera_set_x;
    camera_dist                 = 0x200;
    Camera_work.ofs_pos_58.y    = 0x96;
    Camera_work.dist_3C         = 0x200;
    Camera_work.height_44       = 0x30;
    Camera_work.blend_step_9    = -4;
    Camera_work.dist_24         = camera_set_dist;
    base                        = camera_set_rot & 0xFFF;
    Camera_work.pos_88.x        = Player_work.position.x;
    Player_work.camera_run_flag = 0;
    Camera_work.rot_28          = base;
    Camera_work.height_2C       = camera_set_pitch;
    Camera_work.pos_88.y        = Player_work.position.y - 0x96;
    Camera_work.pos_88.z        = Player_work.position.z;
    Camera_work.rot_40 = dir = (Player_work.rotation.y + 0x800) & 0xFFF;
    if (dir < base)
    {
        if (base - dir > dir + 0x1000 - base)
        {
            Camera_work.rot_40 = dir + 0x1000;
        }
    }
    else
    {
        if (dir - base > base + 0x1000 - dir)
        {
            Camera_work.rot_28 = base + 0x1000;
        }
    }
}
