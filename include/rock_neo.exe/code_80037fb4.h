#ifndef ROCK_NEO_CODE_80037FB4_H
#define ROCK_NEO_CODE_80037FB4_H

#include "common.h"
#include "pad.h"
#include "player.h"
#include "camera.h"

typedef struct
{
    sint16 x, y, z;
} CAM_DELTA;

typedef struct
{
    sint16 m[3][3];
    sint32 t[3];
} CAM_MATRIX;

#define CAM_MATRIX_A ((CAM_MATRIX *)0x1F800008)
#define CAM_MATRIX_C ((CAM_MATRIX *)0x1F8000C0)
#define CAM_MATRIX_E ((CAM_MATRIX *)0x1F8000E0)
#define CAM_VECTOR_F ((sint32 *)0x1F8000F4)
#define CAM_SHIFT    (*(uint8 *)0x1F800074)
#define CAM_POS_X    (*(sint16 *)0x1F800028)
#define CAM_POS_Y    (*(sint16 *)0x1F80002A)
#define CAM_POS_Z    (*(sint16 *)0x1F80002C)
#define CAM_VIEW     ((sint32 *)0x1F800030)


extern void RotMatrixYXZ(CAM_ROT *r, CAM_MATRIX *m);
extern void TransposeMatrix(CAM_MATRIX *m0, CAM_MATRIX *m1);
extern void ApplyMatrixLV(CAM_MATRIX *m, sint32 *v0, sint32 *v1);


extern sint32 SquareRoot0(sint32 v);
extern sint32 rsin(sint32 a);
extern sint32 rcos(sint32 a);
extern sint32 ratan2(sint32 x, sint32 y);

// Small data ($gp-addressed in retail; not yet owned by this file).
extern sint32 camera_dist;
extern sint32 camera_cmd_head;
extern uint32 camera_cmd_num;
extern sint32 camera_event_on_saved;
extern sint32 camera_event_no_saved;
extern uint32 *Camera_cmd_queue[8];
extern sint32 camera_turn_step;
extern sint32 D_80097D30;
extern sint32 D_80097D34;
extern sint32 D_80097D38;
extern sint32 D_80097D3C;
extern sint32 D_80097D40;
extern sint32 D_80097D44;
extern sint32 camera_dist_wait;
extern sint32 camera_zoom_on;
extern sint32 camera_zoom_timer;
extern sint32 camera_zoom_dist;
extern uint8 Camera_cmd_init[];
extern sint32 camera_follow_timer;
extern sint32 D_8009866C;
extern sint32 camera_pl_speed;
extern sint32 D_80098698;
extern sint32 D_8009A598[];
extern sint32 camera_set_x;
extern sint32 camera_set_y;
extern sint32 camera_set_z;
extern sint32 camera_set_dist;
extern sint32 camera_set_rot;
extern sint32 camera_set_pitch;

// Scene_work's routine bytes (SCENE_WORK in scene.h, which this file can't include).
typedef struct
{
    uint8 routine_0;
    uint8 routine_1;
    uint8 reserved02[0xA6];
} CODE37_SCENE;
extern CODE37_SCENE Scene_work;

extern CAM_SAVE Camera_save;

sint32 camera_cmd_push(uint32 *cmd);
void Camera_cmd_set(void *data);
void camera_view_init(void);
void Mem_clear(void *start, void *end);
void Camera_return_set(void);
void camera_behind_player(void);
void camera_cmd_exec(void);
void Camera_move_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3);

void Camera_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3);
void Camera_look_at(CAM_VEC *vec, CAM_VEC *target);

extern uint8 Camera_cmd_turned[];
extern PL_HEIGHT_INFO Camera_hit_box;
extern sint16 camera_hit_x;
extern sint16 camera_hit_y;
extern sint16 camera_hit_z;
void Sce_camera_apply(void);
sint32 camera_rot_dist();
sint32 camera_rot_limit(sint32 arg0, sint32 arg1, sint32 arg2);
sint32 Scr_line_calc(PL_SHORT_VECTOR *pos, PL_SHORT_VECTOR *prev, PL_HEIGHT_INFO *info,
                     sint32 kind);

#endif
