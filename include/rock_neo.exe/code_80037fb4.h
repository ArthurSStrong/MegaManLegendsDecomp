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
extern sint32 D_80097D2C;
extern sint32 D_80097D6C;
extern uint32 D_80097D70;
extern sint32 D_80098670;
extern sint32 D_80098674;
extern uint32 *D_8009869C[8];
extern sint32 D_80097D28;
extern sint32 D_80097D30;
extern sint32 D_80097D34;
extern sint32 D_80097D38;
extern sint32 D_80097D3C;
extern sint32 D_80097D40;
extern sint32 D_80097D44;
extern sint32 D_80097D48;
extern sint32 D_80097D4C;
extern sint32 D_80097D50;
extern sint32 D_80097D54;
extern uint8 D_80097D58[];
extern sint32 D_80098668;
extern sint32 D_8009866C;
extern sint32 D_80098694;
extern sint32 D_80098698;
extern sint32 D_8009A598[];
extern sint32 D_80098678;
extern sint32 D_8009867C;
extern sint32 D_80098680;
extern sint32 D_80098688;
extern sint32 D_8009868C;
extern sint32 D_80098690;

// Scene_work's routine bytes (SCENE_WORK in scene.h, which this file can't include).
typedef struct
{
    uint8 routine_0;
    uint8 routine_1;
    uint8 reserved02[0xA6];
} CODE37_SCENE;
extern CODE37_SCENE Scene_work;

extern CAM_SAVE D_8009A478;

sint32 camera_cmd_push(uint32 *cmd);
void Camera_cmd_set(void *data);
void func_800397E8(void);
void func_800177CC(void *start, void *end);
void Camera_return_set(void);
void camera_behind_player(void);
void camera_cmd_exec(void);
void Camera_move_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3);

void Camera_set(CAM_VEC *vec, sint32 arg1, sint32 arg2, sint32 arg3);
void Camera_look_at(CAM_VEC *vec, CAM_VEC *target);

extern uint8 D_80097D5C[];
extern PL_HEIGHT_INFO D_80097D60;
extern sint16 D_80098660;
extern sint16 D_80098662;
extern sint16 D_80098664;
void Sce_camera_apply(void);
sint32 camera_rot_dist();
sint32 camera_rot_limit(sint32 arg0, sint32 arg1, sint32 arg2);
sint32 Scr_line_calc(PL_SHORT_VECTOR *pos, PL_SHORT_VECTOR *prev, PL_HEIGHT_INFO *info,
                     sint32 kind);

#endif
