#ifndef ST04_H
#define ST04_H

#include "common.h"
#include "stage_common/stage.h"

// ST04_ACTOR_CTL +0x14: a hit record in the first block, the walk goal in the second.
typedef union
{
    uint32 hit;         // damage in the low 24 bits, kind bits above
    STCOM_SVECTOR goal; // the waypoint being walked to (st04_em13_02_action_4)
} ST04_ACTOR_CTL_14;

// A 0x20-byte control block of ST04_ACTOR (at +0x348 and +0x368).
typedef struct
{
    uint16 flags_0;          // 00
    uint16 random_2;         // 02
    sint16 timer_4;          // 04
    sint16 value_6;          // 06
    uint16 power_8;          // 08: hit kind bits
    sint16 timer_A;          // 0A
    STCOM_SVECTOR target_C;  // 0C: where the actor turns or walks to
    ST04_ACTOR_CTL_14 at_14; // 14
    uint16 route_no_1C;      // 1C: the waypoint index in the second block
    uint16 body_rot_1E;      // 1E
} ST04_ACTOR_CTL;

// A 0x3C0-byte work slot as this stage's villagers use it: STAGE_ACTOR with the blocks at +0x348
// and +0x368 named.
typedef struct
{
    sint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 kind_2;                           // 02
    uint8 variant_3;                        // 03
    uint8 reserved04[4];                    // 04
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A
    uint8 routine_3;                        // 0B
    sint8 timer_C;                          // 0C
    sint8 value_D;                          // 0D
    sint8 value_E;                          // 0E
    uint8 reserved0F;                       // 0F
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    uint8 reserved4C[8];                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint16 turn_64;                         // 64
    uint8 reserved66[8];                    // 66
    sint16 life_6E;                         // 6E
    uint8 reserved70[8];                    // 70
    sint32 box_78;                          // 78
    uint8 reserved7C[0x28];                 // 7C
    uint8 frame_A4;                         // A4
    uint8 reservedA5;                       // A5
    sint8 step_flag_A6;                     // A6
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[4];                    // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2
    uint8 reservedB4[0x10];                 // B4
    STCOM_SVECTOR goal_C4;                  // C4
    uint8 reservedCC[0x8C];                 // CC
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x20];                // 160
    STCOM_SVECTOR joint_180;                // 180: the talk camera's point
    uint8 reserved188[0x1C0];               // 188
    ST04_ACTOR_CTL ctl;                     // 348
    ST04_ACTOR_CTL ctl2;                    // 368
    uint8 reserved388[0x38];                // 388
} ST04_ACTOR;

typedef void (*ST04_ACTOR_FUNC)(ST04_ACTOR *wp);

// A 0x10C-byte work slot: a rock that is knocked into the air and bounces (r3_st04_83E4.c).
typedef struct
{
    uint8 flags_0;                          // 00
    uint8 work_id_1;                        // 01
    uint8 reserved02[6];                    // 02
    uint8 routine_0;                        // 08
    uint8 routine_1;                        // 09
    uint8 routine_2;                        // 0A: 1 while flying
    uint8 routine_3;                        // 0B
    uint8 reserved0C[3];                    // 0C
    sint8 value_F;                          // 0F: heading / 16
    uint8 reserved10[4];                    // 10
    STCOM_SVECTOR position;                 // 14
    STCOM_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STCOM_SVECTOR_W velocity;               // 44
    STCOM_SVECTOR accel;                    // 4C
    STCOM_SVECTOR rotation;                 // 54
    uint8 reserved5C[8];                    // 5C
    sint16 spin_64;                         // 64: rotation.x step
    sint16 spin_66;                         // 66: rotation.y step
    uint8 reserved68[0xC];                  // 68
    uint8 air_flag_74;                      // 74
    uint8 reserved75[3];                    // 75
    void *box_78;                           // 78
    uint8 reserved7C[0x10];                 // 7C
    STAGE_MATRIX_W matrix;                  // 8C
    STCOM_SVECTOR pos_AC;                   // AC
    uint32 color_B4;                        // B4
    uint8 reservedB8[4];                    // B8
    uint32 hit_BC[4];                       // BC: hit record (Set_Atari)
    uint8 reservedCC[0x40];                 // CC
} ST04_ROCK;

typedef void (*ST04_ROCK_FUNC)(ST04_ROCK *wp);

// The scene slot that ST04_EV watches (Sce_slot_open's): the header and position.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[5];    // 01
    uint8 flags_6;          // 06
    uint8 reserved07;       // 07
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B
    uint8 reserved0C[8];    // 0C
    STCOM_SVECTOR position; // 14
} ST04_SLOT;

// A 0x24-byte event slot that drives a scene slot (Sce_slot_open's) kept at +0x1C.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[7];    // 01
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 reserved0A[0x12]; // 0A
    ST04_SLOT *slot_1C;     // 1C
    uint8 reserved20[4];    // 20
} ST04_EV;

extern STAGE_FUNC st04_em00_01_tbl[];
extern STAGE_FUNC st04_talker_tbl[];
extern STAGE_FUNC st04_eve15_tbl[];
extern STAGE_FUNC st04_eve16_tbl[];
extern STAGE_SLOT_FUNC *st04_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st04_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st04_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st04_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st04_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st04_w50_kind_tbl[];
extern STAGE_ROOM2_FUNC st04_event_09_tbl[];
void st04_em00_01_move(STAGE_WORK *wp);
void st04_em00_01_close(STAGE_FX *wp);
void st04_talker_move(STAGE_WORK *wp);
void st04_talker_close(STAGE_FX *wp);
void st04_em13_02_close(STAGE_FX *wp);
void st04_eve15_move(STAGE_WORK *wp);
void st04_eve16_move(STAGE_WORK *wp);
void st04_slot_tbl_set(void);
void st04_event_09_run(STAGE_ROOM *wp);

void st04_eve15_init(STAGE_OBJ *wp);

sint32 st04_room1_first_script(void);

void st04_room2_script_1(STAGE_ROOM *wp);

sint32 st04_room0_first_script(void);

extern uint8 st04_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 st04_exit_lock_ids[];
extern uint8 st04_em09_02_box[];
extern uint8 st04_talker_box[];
extern uint8 st04_em0d_02_box[];
extern uint8 st04_em13_02_box[];
// by ctl2.value_1C: three weights (st04_em13_02_pick_move)
extern uint8 st04_em13_02_move_weight_tbl[][3];
extern uint8 st04_eve16_slot[];    // scene command (Sce_slot_open)

extern uint8 Message_event_mes; // Message_event[5]
extern sint8 st04_eve15_msg_event_tbl[];
void Close_WORK_50(void *wp);

sint32 st04_em13_02_talk_check(ST04_ACTOR *wp);

void st04_eve15_main(STAGE_OBJ50 *wp);

sint32 st04_actor_damage(ST04_ACTOR *wp);

void st04_em13_02_action_0(ST04_ACTOR *wp);

void st04_em16_02_init(ST04_ACTOR *wp);

void st04_em0f_02_init(ST04_ACTOR *wp);

void st04_em09_02_init(ST04_ACTOR *wp);

void st04_em0d_02_init(ST04_ACTOR *wp);

uint8 st04_eve16_area_check(ST04_SLOT *slot);
void Sce_exit_lock_list(void *a, void *b);
extern uint8 st04_exit_lock_tbl[][8];
extern STAGE_ROOM_FUNC st04_first_script_tbl[];
extern STAGE_ROOM_FUNC *st04_room_script_tbl[];
void Sce_script_timer_clear(void);
extern uint8 st04_event_09_camera_0[];
extern STAGE_ROOM2_FUNC st04_event_09_script_0[];
STCOM_MATRIX *RotMatrixZ(sint32 r, STCOM_MATRIX *m);
void st04_eve16_main(ST04_EV *wp);

STCOM_MATRIX *RotMatrixZ(sint32 r, STCOM_MATRIX *m);
void st04_room_reset(void);

STCOM_MATRIX *RotMatrixZ(sint32 r, STCOM_MATRIX *m);
void st04_room_script(void);

STCOM_MATRIX *RotMatrixZ(sint32 r, STCOM_MATRIX *m);
void st04_event_09_step_0(STAGE_ROOM *wp);

void st04_room_objs_open_b(STAGE_ROOM *wp);

void st04_room_objs_open_18(STAGE_ROOM *wp);

void st04_room_objs_open_c_9d0(STAGE_ROOM *wp);

void st04_room_objs_open_2f(STAGE_ROOM *wp);

void st04_room_objs_open_8(STAGE_ROOM *wp);

void st04_room_objs_open_d(STAGE_ROOM *wp);

void st04_room_objs_open_20(STAGE_ROOM *wp);

void st04_room_objs_open_c_b40(STAGE_ROOM *wp);

void st04_room_objs_open_9(STAGE_ROOM *wp);

void st04_room_objs_open_e_bc8(STAGE_ROOM *wp);

void st04_room_objs_open_19_c0c(STAGE_ROOM *wp);

void st04_room_objs_open_10_c50(STAGE_ROOM *wp);

void st04_room_objs_open_13_c94(STAGE_ROOM *wp);

void st04_room_objs_open_30_cd8(STAGE_ROOM *wp);

void st04_room_objs_open_e_d68(STAGE_ROOM *wp);

void st04_room_objs_open_19_dac(STAGE_ROOM *wp);

void st04_room_objs_open_10_df0(STAGE_ROOM *wp);

void st04_room_objs_open_13_e34(STAGE_ROOM *wp);

void st04_room_objs_open_30_e78(STAGE_ROOM *wp);

void st04_room_objs_open_a_ebc(STAGE_ROOM *wp);

void st04_room_objs_open_1a_f4c(STAGE_ROOM *wp);

void st04_room_objs_open_11_f90(STAGE_ROOM *wp);

void st04_room_objs_open_14_fd4(STAGE_ROOM *wp);

void st04_room_objs_open_31_1018(STAGE_ROOM *wp);

void st04_room_objs_open_a_105c(STAGE_ROOM *wp);

void st04_room_objs_open_1a_10ec(STAGE_ROOM *wp);

void st04_room_objs_open_11_1130(STAGE_ROOM *wp);

void st04_room_objs_open_14_1174(STAGE_ROOM *wp);

void st04_room_objs_open_31_11b8(STAGE_ROOM *wp);

void st04_room_objs_open_15_11fc(STAGE_ROOM *wp);

void st04_room_objs_open_17_1240(STAGE_ROOM *wp);

void st04_room_objs_open_1b_1284(STAGE_ROOM *wp);

void st04_room_objs_open_12_12c8(STAGE_ROOM *wp);

void st04_room_objs_open_16_130c(STAGE_ROOM *wp);

void st04_room_objs_open_32_1350(STAGE_ROOM *wp);

void st04_room_objs_open_15_1394(STAGE_ROOM *wp);

void st04_room_objs_open_17_13d8(STAGE_ROOM *wp);

void st04_room_objs_open_1b_141c(STAGE_ROOM *wp);

void st04_room_objs_open_12_1460(STAGE_ROOM *wp);

void st04_room_objs_open_16_14a4(STAGE_ROOM *wp);

void st04_room_objs_open_32_14e8(STAGE_ROOM *wp);

void st04_room_objs_open_23(STAGE_ROOM *wp);

void st04_room_objs_open_26(STAGE_ROOM *wp);

void st04_room_objs_open_29(STAGE_ROOM *wp);

void st04_room_objs_open_2c(STAGE_ROOM *wp);

void st04_room_objs_open_33(STAGE_ROOM *wp);

void st04_room_objs_open_24(STAGE_ROOM *wp);

void st04_room_objs_open_27(STAGE_ROOM *wp);

void st04_room_objs_open_2a(STAGE_ROOM *wp);

void st04_room_objs_open_2d(STAGE_ROOM *wp);

void st04_room_objs_open_34(STAGE_ROOM *wp);

void st04_room_objs_open_25(STAGE_ROOM *wp);

void st04_room_objs_open_2b(STAGE_ROOM *wp);

void st04_room_objs_open_28(STAGE_ROOM *wp);

void st04_room_objs_open_2e(STAGE_ROOM *wp);

void st04_room_objs_open_35(STAGE_ROOM *wp);

void st04_room_objs_open_38(STAGE_ROOM *wp);

void st04_room_objs_open_39(STAGE_ROOM *wp);

void st04_room0_script_3(STAGE_ROOM *wp);

void st04_room_objs_open_f_and_37_f00(STAGE_ROOM *wp);

void st04_room_objs_open_f_and_37_10a0(STAGE_ROOM *wp);

void st04_room0_script_8(STAGE_ROOM *wp);

void st04_room0_script_9(STAGE_ROOM *wp);

void st04_room0_script_10(STAGE_ROOM *wp);

extern ST04_ACTOR_FUNC st04_em13_02_action_tbl[];

extern ST04_ROCK_FUNC st04_shl2c_tbl[];
extern uint8 st04_shl2c_box[];
void st04_shl2c_init(ST04_ROCK *wp);
void st04_shl2c_main(ST04_ROCK *wp);
sint32 st04_shl2c_bounce(ST04_ROCK *wp);
void st04_shl2c_velocity_apply(ST04_ROCK *wp);

// The box st04_eve16_area_check tests a slot's position against.
extern STCOM_SVECTOR st04_eve16_area_max; // highest x, y, z
extern STCOM_SVECTOR st04_eve16_area_min; // lowest x, y, z

// routine handlers by variant_3 (st04_em09_02_move, st04_em0d_02_move, st04_em0f_02_move,
// st04_em16_02_move)
extern ST04_ACTOR_FUNC st04_em09_02_variant_tbl[];
extern ST04_ACTOR_FUNC st04_em0d_02_variant_tbl[];
extern ST04_ACTOR_FUNC st04_em0f_02_variant_tbl[];
extern ST04_ACTOR_FUNC st04_em16_02_variant_tbl[];

// The turn step toward a point (ROCK_NEO); this stage uses the int result unnarrowed.
sint32 Muku(STCOM_SVECTOR *pos, STCOM_SVECTOR *target, sint32 rot, sint32 speed);

// The talk camera's point (st04_stcom04_talk_check).
extern STCOM_FIXED_VECTOR st04_stcom04_cam_target;

sint32 st04_em13_02_pick_move(ST04_ACTOR *wp);

sint32 st04_stcom04_talk_check(ST04_ACTOR *wp);
sint32 st04_em09_02_msg_get(void);

STCOM_MATRIX *RotMatrixX(sint32 r, STCOM_MATRIX *m);

// STAGE_OBJ50's +0x48 word as a 16.16 height (a chest lid's), read by its integer half.
#define ST04_OBJ50_Y(wp) (((STAGE_FIXED *)&(wp)->value_48)->words.integer)

// Player_work as the villagers see it: where a scene puts the player (+0x428..+0x448).
typedef struct
{
    uint8 flags_0;                     // 00
    uint8 reserved01[0x13];            // 01
    STCOM_SVECTOR position;            // 14
    STCOM_FIXED_VECTOR position_fixed; // 1C
    uint8 reserved2C[0x28];            // 2C
    STCOM_SVECTOR rotation;            // 54
    uint8 reserved5C[0x128];           // 5C
    void *target_184;                  // 184: the work slot the player is talking to
    uint8 reserved188[0x2A0];          // 188
    STCOM_FIXED_VECTOR fixed_428;      // 428
    STCOM_SVECTOR pos_438;             // 438
    STCOM_SVECTOR rot_440;             // 440
    uint8 demo_seq_no;                 // 448
    uint8 reserved449[5];              // 449
    uint8 value_44E;                   // 44E
} ST04_PL_WORK;

void Moji_task_kill(sint32 arg);

#define ST04_PL ((ST04_PL_WORK *)&Player_work)

extern void *st04_room_layer_tbl[]; // room models by room
extern uint8 st04_room0_exit1_room;  // exit record 1's room, set by the story
extern uint8 st04_room0_exit0_stage; // exit record 0's stage: 3, or 0x1B later on
extern void *st04_room_spawn_tbl[]; // spawn list by room
extern void *st04_room_exit_tbl[]; // exit list by room
extern sint32 st04_room_shade_idx[];
extern uint8 st04_room_shade_tbl[][8]; // by st04_room_shade_idx[room]

void st04_obj_end(sint8 index);

extern ST04_ACTOR_FUNC st04_em00_01_action_tbl[];
void st04_em00_01_main(ST04_ACTOR *wp);

// A 0x3C0-byte enemy slot of this stage set up by st04_em13_02_init (its own block at +0x348).
typedef struct
{
    sint8 flags_0;    // 00
    uint8 work_id_1;  // 01
    uint8 kind_2;     // 02
    uint8 variant_3;  // 03
    uint8 value_4;    // 04
    uint8 reserved05; // 05
    uint8 flags_6;    // 06
    uint8 reserved07; // 07
    uint8 routine_0;  // 08
    uint8 routine_1;  // 09
    uint8 routine_2;  // 0A
    uint8 routine_3;  // 0B
    union
    {
        struct
        {
            sint8 byte_C; // 0C
            sint8 byte_D; // 0D
        } b;
        sint16 timer; // 0C
    } u_C;
    union
    {
        struct
        {
            sint8 byte_E; // 0E
            sint8 byte_F; // 0F
        } b;
        sint16 angle; // 0E
    } u_E;
    void *data_10;                          // 10
    STCOM_SVECTOR position;                 // 14
    STAGE_FIXED_VECTOR position_fixed;      // 1C
    STCOM_SVECTOR position_prev;            // 2C
    STCOM_FIXED_VECTOR position_fixed_prev; // 34
    STAGE_FIXED vel_xy_44;                  // 44
    STAGE_FIXED vel_z_48;                   // 48
    STAGE_FIXED acc_xy_4C;                  // 4C
    sint16 acc_z_50;                        // 50: with acc_xy_4C, the acceleration
    uint8 reserved52[2];                    // 52
    STCOM_SVECTOR rotation;                 // 54
    STCOM_SVECTOR rotation_prev;            // 5C
    sint32 value_64;                        // 64
    uint8 reserved68[6];                    // 68
    sint16 life_6E;                         // 6E
    uint8 reserved70[0x8];                  // 70
    void *box_78;                           // 78
    uint8 reserved7C[0xC];                  // 7C
    void *model_88;                         // 88
    uint8 reserved8C[0xC];                  // 8C
    uint8 *anim_98;                         // 98: current animation frame
    uint8 reserved9C[0x8];                  // 9C
    uint8 frame_A4;                         // A4
    uint8 reservedA5[0x2];                  // A5
    sint8 step_ctl_A7;                      // A7
    uint8 reservedA8[0x4];                  // A8
    uint8 anim_AC;                          // AC
    uint8 anim_prev_AD;                     // AD
    uint8 reservedAE[2];                    // AE
    sint16 life_max_B0;                     // B0
    sint16 life_prev_B2;                    // B2: life_6E before this frame's hits
    uint8 reservedB4[0x4C];                 // B4
    uint8 value_100;                        // 100
    uint8 reserved101[0xF];                 // 101
    uint8 value_110;                        // 110
    uint8 reserved111[0x37];                // 111
    sint8 value_148[4];                     // 148
    uint8 reserved14C[0xC];                 // 14C
    STCOM_SVECTOR_W scale;                  // 158: x, y, z and a color in pad
    uint8 reserved160[0x26];                // 160
    STAGE_PAL pal[24];                      // 186
    uint8 reserved246[2];                   // 246
    STAGE_MATRIX matrix_248;                // 248
    uint8 reserved268[0x20];                // 268
    STAGE_MATRIX matrix_288;                // 288
    uint8 reserved2A8[0x60];                // 2A8
    void *owner_308;                        // 308: the object that spawned it
    uint8 reserved30C[0x3C];                // 30C
    sint16 flags_348;                       // 348
    uint8 reserved34A[2];                   // 34A
    sint32 value_34C;                       // 34C
    sint32 value_350;                       // 350
    uint8 reserved354[8];                   // 354
    sint32 value_35C;                       // 35C
    uint8 reserved360[0xC];                 // 360
    uint8 track_36C[0x18];                  // 36C: Search_Player_Init
    sint16 value_384;                       // 384
    sint16 value_386;                       // 386
    uint8 reserved388[0x38];                // 388
} ST04_GUARD;

// A ROCK_NEO record per object kind (Em_param_tbl).
typedef struct
{
    uint8 reserved00[8];
    uint8 life_8; // 08
} ST04_KIND;

extern ST04_KIND **Em_param_tbl;
extern uint8 st04_em13_02_box2[];
void Search_Player_Init(void *track, uint8 arg1, uint32 arg2);

extern ST04_ACTOR_FUNC st04_talker_action_tbl[];
sint32 st04_talker_talk_check(ST04_ACTOR *wp);
void st04_talker_main(ST04_ACTOR *wp);

void Sce_light_add(sint32 arg);

void st04_talker_face_player(ST04_ACTOR *wp);

// Waypoint areas by ctl2.value_1C: a corner and the size (st04_em13_02_action_4,
// st04_em13_02_action_2).
typedef struct
{
    sint16 x;
    sint16 z;
    sint16 w;
    sint16 d;
} ST04_AREA;

// The four areas em13_02 walks to in turn (value_1C), heading for each one's middle.
extern ST04_AREA st04_em13_02_route[];

void st04_em13_02_action_4(ST04_ACTOR *wp);

// A scratchpad halfword this stage's villagers set before EM_World_Pos_Calc.
#define ST04_SP_132 (*(uint16 *)0x1F800132)

extern ST04_ACTOR_FUNC st04_em13_02_tbl[];

// The talk camera (st04_em13_02_action_1): ROCK_NEO's camera settings it saves, overrides and
// restores.
extern uint8 st04_em13_02_cam_cur_weight;              // the saved Camera_work.flag_2
extern uint8 st04_em13_02_cam_weight_cut;              // the saved Camera_work.weight_cut_3

void st04_em13_02_action_1(ST04_ACTOR *wp);

extern uint8 st04_event_09_camera_1[];
extern STAGE_ROOM2_FUNC st04_event_09_script_1[];

// The music player (st04_eve15_close): volume and song by the slot's u_C.b.lo.
extern uint8 st04_eve15_volume_tbl[];
extern uint32 st04_eve15_xa_tbl[];

extern STAGE_SCRIPT_ENTRY st04_room0_slots[]; // the villagers st04_room0_script_0 places
ST04_ACTOR *Sce_slot_open_keep(STAGE_SCRIPT_ENTRY *entry);

#endif // ST04_H
