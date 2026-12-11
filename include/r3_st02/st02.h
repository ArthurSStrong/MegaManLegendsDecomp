#ifndef ST02_H
#define ST02_H

#include "common.h"
#include "stage_common/stage.h"

// A scratchpad frame counter (stcom08's STCOM08_FRAME).
#define ST02_FRAME (*(uint16 *)0x1F800002)

extern void *st02_room_layer_tbl[];       // model table by room (Map_layer_set)
extern void *st02_room_spawn_tbl[];       // spawn list by room
extern void *st02_room_exit_tbl[];       // exit list by room
extern uint8 st02_room_fog_tbl[][0x28]; // by room (Fog_room_set)
extern uint8 D_80106A18[][8];    // by D_80106C18[room]
extern sint32 D_80106C18[];
extern STAGE_SLOT_FUNC *st02_em_kind_tbl[];
extern STAGE_SLOT_FUNC *st02_w5a4_kind_tbl[];
extern STAGE_SLOT_FUNC st02_shl_kind_tbl[];
extern STAGE_SLOT_FUNC st02_w48_kind_tbl[];
extern STAGE_SLOT_FUNC st02_eve_kind_tbl[];
extern STAGE_SLOT_FUNC st02_w50_kind_tbl[];
extern STAGE_OBJ_FUNC st02_em27_04_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_05_04_pose_tbl[];
void st02_jet_flame_spark_main(STAGE_FX *wp);
void st02_jet_flame_charge_init(STAGE_FX *wp);
void st02_jet_flame_charge_main(STAGE_FX *wp);
void st02_jet_flame_burn_init(STAGE_FX *wp);
void st02_jet_flame_burn_main(STAGE_FX *wp);
void st02_jet_flame_puff_main(STAGE_FX *wp);
void st02_jet_flame_blast_init(STAGE_FX *wp);
void st02_jet_flame_blast_main(STAGE_FX *wp);
extern STAGE_FX_FUNC st02_jet_flame_tbl[];

// A song picked by a scene flag (st02_flag_event_start); flag 0xFFFF ends the list.
typedef struct
{
    uint16 flag;
    uint8 id;
    uint8 reserved03;
} ST02_MUSIC;

typedef void (*ST02_EV_FUNC)(STAGE_EV *wp);

extern ST02_MUSIC D_80106C28[];
extern uint8 D_800989FC[]; // the room work's routine_4 (D_800989F8 + 4)
extern sint8 D_800BBB38;
extern sint8 D_800BBB70;
extern sint8 D_800BBBA8;
extern sint8 D_800BBBE0;
extern sint8 D_800BBC18;
extern sint8 D_800BBC50;
extern sint8 D_800BBC88;
extern sint16 D_800BBAB0;
extern sint16 D_800BBC00[]; // an array: GCC keeps its address in a register for a read-modify-write
extern sint16 D_800BBC02;
extern sint16 D_800BBC72;
extern sint16 D_800BBCAA;
extern sint32 D_800BBC54;
extern sint32 D_800BBC58;
extern sint32 D_800BBC8C;
extern sint32 D_800BBC90;
extern uint8 D_8010A5E0; // the screen shake: 0 off, 1 vertical, 2 horizontal
extern uint8 D_8010A5E4; // nonzero: st02_screen_tile_draw tints the screen
extern uint8 D_8010A5E8;
extern uint8 D_8010A5EC;
extern uint8 D_8010A5F0;
extern uint8 D_8010A5F4;
extern STAGE_OBJ_FUNC st02_em0a_04_pose_1_tbl[];
extern STAGE_OBJ_FUNC st02_em0a_04_pose_2_tbl[];
extern STAGE_OBJ_FUNC st02_em0a_04_pose_3_tbl[];
extern STAGE_OBJ_FUNC st02_em0a_04_pose_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_05_04_pose_0_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_05_04_pose_9_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_06_04_pose_3_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_06_04_pose_4_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_06_04_pose_9_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_06_04_pose_tbl[];
extern STAGE_OBJ_FUNC st02_w5a4_07_04_pose_tbl[];
extern STAGE_FX_FUNC st02_puff_variant_tbl[];
extern ST02_EV_FUNC st02_uv_anim_tbl[];
extern STAGE_MOUTH *D_801075F0[];
extern STAGE_MOUTH *D_80107614[];
extern STAGE_MOUTH *D_8010781C[];
extern STAGE_MOUTH *D_80107844[];
extern STAGE_MOUTH *D_8010A5F8[];
// The lip-sync script pointers also read and written as scalars (the same symbols): retail
// reaches them by lui/%lo there, and through their address only for the jump back (+=).
#ifdef PORT
#define D_8010A5F8_S (D_8010A5F8[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *D_8010A5F8_S __asm__("D_8010A5F8");
#endif
extern sint16 D_8010A5FC[];
extern STAGE_MOUTH *D_8010A600[];
#ifdef PORT
#define D_8010A600_S (D_8010A600[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *D_8010A600_S __asm__("D_8010A600");
#endif
extern sint16 D_8010A604[];
extern STAGE_MOUTH *D_8010A610[];
#ifdef PORT
#define D_8010A610_S (D_8010A610[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *D_8010A610_S __asm__("D_8010A610");
#endif
extern sint16 D_8010A614[];
extern STAGE_MOUTH *D_8010A618[];
#ifdef PORT
#define D_8010A618_S (D_8010A618[0]) // native: one object (see st00.h)
#else
extern STAGE_MOUTH *D_8010A618_S __asm__("D_8010A618");
#endif
extern sint16 D_8010A61C[];
extern STAGE_LIP_CUES D_8010A608;
extern STAGE_MOUTH_CUE D_80107644[];
extern STAGE_MOUTH_CUE D_80107688[];
void func_80100204(void);
void st02_entry_set(uint8 mode);
void func_80100204(void);
void st02_entry_set(uint8 mode);
void st02_em0a_04_main(STAGE_OBJ *wp);
void st02_w5a4_05_04_main(STAGE_OBJ *wp);
void st02_w5a4_05_04_lips_cue(STAGE_OBJ *wp);
void st02_w5a4_07_04_init(STAGE_OBJ *wp);
void st02_lens_flare_init(STAGE_OBJ *wp);
void st02_uv_anim_open(STAGE_EV *wp);

// Routines of this module (parameter types from their bodies and callers).
void st02_script_step_0950(STAGE_ROOM *wp);
void st02_em0a_04_pose_3_0(STAGE_OBJ *wp);
void st02_event_script_step_17(STAGE_ROOM *wp);
void st02_w5a4_05_04_pose_0_2(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_9_1(STAGE_OBJ *wp);
void st02_event_script_step_12(STAGE_ROOM *wp);
void st02_w5a4_05_04_pose_9_1(STAGE_OBJ *wp);
void st02_pose_7984_1(STAGE_OBJ *wp);
void st02_event_script_step_5(STAGE_ROOM *wp);
void st02_event_script_step_8(STAGE_ROOM *wp);
void st02_event_script_step_9(STAGE_ROOM *wp);
void st02_event_script_step_33(STAGE_ROOM *wp);
void st02_em0a_04_pose_3_1(STAGE_OBJ *wp);
void st02_w5a4_05_04_pose_0_0(STAGE_OBJ *wp);
void st02_w5a4_05_04_pose_0_3(STAGE_OBJ *wp);
void st02_w5a4_05_04_pose_9_0(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_9_0(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_9_2(STAGE_OBJ *wp);
void st02_event_script_step_27(STAGE_ROOM *wp);
void st02_w5a4_05_04_pose_9_2(STAGE_OBJ *wp);
void st02_pose_7984_0(STAGE_OBJ *wp);
void st02_em27_04_init(STAGE_OBJ *wp);
void st02_actor_anim_15(STAGE_OBJ *wp);
void st02_actor_anim_16(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_3_0(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_3_1(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_4_0(STAGE_OBJ *wp);
void st02_w5a4_06_04_pose_4_1(STAGE_OBJ *wp);
void st02_em0a_04_pose_3(STAGE_OBJ *wp);
void st02_em27_04_main(STAGE_OBJ *wp);
void st02_event_script_step_7(STAGE_ROOM *wp);
void st02_event_script_step_10(STAGE_ROOM *wp);
void st02_em0a_04_init(STAGE_OBJ *wp);
void st02_w5a4_07_04_pose_2(STAGE_OBJ *wp);
void st02_em0a_04_pose_1(STAGE_OBJ *wp);
void st02_w5a4_06_04_move(STAGE_OBJ *wp);
void st02_script_step_10d4(STAGE_ROOM *wp);
void st02_w5a4_06_04_init(STAGE_OBJ *wp);
void st02_w5a4_07_04_pose_1(STAGE_OBJ *wp);
void st02_w5a4_05_04_init(STAGE_OBJ *wp);
void st02_w5a4_05_04_pose_0_1(STAGE_OBJ *wp);
void st02_uv_anim_0(STAGE_OBJ *wp);
void st02_w5a4_07_04_pose_0(STAGE_OBJ *wp);
void st02_event_script_step_2(STAGE_ROOM *wp);
void st02_event_script_step_31(STAGE_ROOM *wp);
void st02_event_script_step_19(STAGE_ROOM *wp);
void st02_event_script_step_26(STAGE_ROOM *wp);
void st02_event_script_step_32(STAGE_ROOM *wp);
void st02_em0a_04_pose_4(STAGE_OBJ *wp);
void st02_em0a_04_pose_5(STAGE_OBJ *wp);
void st02_puff_follow(STAGE_FX *wp);
void st02_puff_pieces(STAGE_FX *wp);
void st02_event_script_step_0(STAGE_ROOM *wp);
void st02_uv_anim_1(STAGE_OBJ *wp);
void st02_uv_anim_2(STAGE_OBJ *wp);
void st02_uv_anim_3(STAGE_OBJ *wp);
void st02_puff_drift(STAGE_FX *wp);
void st02_event_script_step_15(STAGE_ROOM *wp);
void st02_puff_rise(STAGE_FX *wp);
void st02_spinner_open(STAGE_OBJ *wp, sint32 x, sint32 y, sint32 z);
void st02_event_script_step_16(STAGE_ROOM *wp);
void st02_event_script_step_3(STAGE_ROOM *wp);
void st02_event_script_step_34(STAGE_ROOM *wp);
void st02_em0a_04_pose_1_1(STAGE_OBJ *wp);
void st02_event_script_step_14(STAGE_ROOM *wp);
void st02_event_script_step_25(STAGE_ROOM *wp);
void st02_event_script_step_13(STAGE_ROOM *wp);
void st02_event_script_step_21(STAGE_ROOM *wp);
void st02_event_script_step_35(STAGE_ROOM *wp);
STAGE_FX *st02_puff_open(STAGE_OBJ *wp, sint16 x, sint16 y, sint16 z, uint8 mode);
void st02_w5a4_05_04_lips_update(STAGE_OBJ *wp);
void st02_w5a4_06_04_lips_update(STAGE_OBJ *wp);
void st02_w5a4_06_04_obj_tilt(STAGE_OBJ *wp);
void st02_uv_anim_4(STAGE_EV *wp);
void st02_event_script_step_30(STAGE_ROOM *wp);
void st02_lens_flare_draw(STAGE_OBJ *wp);
void st02_event_run(STAGE_ROOM *wp);

extern sint16 D_800BBAB0;
extern sint32 D_800BBA98;
extern sint32 D_800BBAD0;
extern sint8 D_800BBC18;
extern sint8 D_800BBCC0;

extern sint32 st02_jet_flame_puff_color_tbl[];

// A work slot whose +0x44 points at the object that made it (st02_pose_7984_2).
typedef struct
{
    uint8 reserved00[0xC];  // 00
    sint8 timer_C;          // 0C
    uint8 reserved0D[0x37]; // 0D
    STAGE_OBJ *parent_44;   // 44
} ST02_CHILD;

void st02_em0a_04_pose_5_2(STAGE_OBJ *wp);

STAGE_FX *st02_puff_follow_open(STAGE_OBJ *wp, sint32 x, sint32 y, sint32 z);

// A room model record (STAGE_MODEL) with the words at +4 and +8 and the halves at +0x20 named.
typedef struct
{
    uint8 flags_0;          // 00
    uint8 reserved01[3];    // 01
    sint32 value_4;         // 04
    sint32 value_8;         // 08
    uint8 reserved0C[0x14]; // 0C
    sint16 value_20;        // 20
    sint16 value_22;        // 22
    uint8 reserved24[0xC];  // 24
    uint8 value_30;         // 30
    uint8 reserved31[7];    // 31
} ST02_MODEL;

#define ST02_MODEL_TBL ((ST02_MODEL *)0x800BBA90)

// A lens-flare ring (st02_lens_flare_draw draws ten): on, its texture cell, its distance along the
// line from the screen centre (percent), its half-size and colour.
typedef union
{
    struct
    {
        uint8 on;      // 0
        uint8 cell;    // 1
        sint16 scale;  // 2
        uint8 size;    // 4
        uint8 r, g, b; // 5
    } f;
    uint8 b[8];
    sint32 w[2];
} ST02_FLARE;

extern ST02_FLARE st02_lens_flare_rec[10];

// The two previous face shapes a work slot keeps at +0x143 and +0x147 (-1: none yet); STAGE_OBJ
// doesn't name them.
typedef struct
{
    uint8 reserved00[0x143]; // 000
    sint8 prev_143;          // 143
    uint8 reserved144[3];    // 144
    sint8 prev_147;          // 147
} ST02_FACE_PREV;

extern STAGE_LIP_CUES D_8010A620;
extern STAGE_OBJ *D_8010A5D4;
extern sint16 D_800BBC3A;
extern sint16 D_800BBCE2;
extern sint8 D_800BBCF0;
extern STAGE_MOUTH_CUE D_80107868[];
extern STAGE_MOUTH_CUE D_801078D0[];

// The smoke column and its puffs (variant_3 0 and 1): the emitter (st02_smoke_column_open)
// sheds a grey puff every few frames (st02_smoke_column_emit); a puff grows and fades while it
// rises (st02_smoke_column_puff_main), and ends when its emitter's routine does.
typedef struct ST02_SPARK ST02_SPARK;

struct ST02_SPARK
{
    uint8 flags_0;          // 00
    uint8 reserved01;       // 01
    uint8 kind_2;           // 02
    uint8 variant_3;        // 03
    uint8 reserved04[2];    // 04
    uint8 flags_6;          // 06
    uint8 reserved07;       // 07
    uint8 routine_0;        // 08
    uint8 routine_1;        // 09
    uint8 routine_2;        // 0A
    uint8 routine_3;        // 0B: emitter: frames to the next spark
    sint8 value_C;          // 0C
    sint8 timer_D;          // 0D
    sint8 width_E;          // 0E: emitter: the sparks' width
    sint8 type_F;           // 0F: growth per frame
    uint8 reserved10[4];    // 10
    uint32 mode_14;         // 14
    uint32 color_18;        // 18
    sint16 x_1C;            // 1C
    uint16 y_1E;            // 1E
    sint16 z_20;            // 20
    uint8 u_22;             // 22
    uint8 v_23;             // 23
    uint16 w_24;            // 24
    uint16 count_26;        // 26: emitter: sparks to run ahead
    sint32 rise_28;         // 28
    ST02_SPARK *owner_2C;   // 2C
    uint8 reserved30[0x18]; // 30
};

typedef void (*ST02_SPARK_FUNC)(ST02_SPARK *wp);

extern ST02_SPARK_FUNC st02_smoke_column_puff_tbl[];

void st02_smoke_column_puff_main(ST02_SPARK *wp);
void st02_smoke_column_puff_init(ST02_SPARK *wp);
void st02_smoke_column_puff_move(ST02_SPARK *wp);
void st02_smoke_column_emit(ST02_SPARK *wp);
void st02_smoke_column_move(ST02_SPARK *wp);
ST02_SPARK *st02_smoke_column_open(STAGE_XYZ *pos, sint32 width, sint32 growth, sint16 count,
                                   sint32 rise, uint8 flag);

// A texture animation: frame, then frames to hold it.
typedef struct
{
    uint8 frame;
    uint8 hold;
} ST02_ANIM;

extern ST02_ANIM st02_uv_anim_1_frames_tbl[];
extern ST02_ANIM st02_uv_anim_2_frames_tbl[];
extern ST02_ANIM st02_uv_anim_3_frames_tbl[];

// A sprite piece: an id, a position and a size (st02_puff_piece_draw draws one).
typedef struct
{
    uint8 id;            // 0
    uint8 reserved01[3]; // 1
    sint16 x;            // 4
    sint16 y;            // 6
    sint16 h;            // 8
    sint16 w;            // A
} ST02_PIECE;

extern ST02_PIECE st02_puff_piece_tbl[4];
void st02_puff_piece_draw(ST02_PIECE *piece);

extern STAGE_OBJ_FUNC st02_em0a_04_pose_4_tbl[];

extern STAGE_OBJ_FUNC st02_em0a_04_pose_5_tbl[];
extern uint32 st02_uv_anim_model_tbl[];
extern STAGE_ANIM st02_uv_anim_4_frames_tbl[];
extern STAGE_UVW st02_jet_flame_charge_uv_tbl[];
extern STAGE_UVW st02_jet_flame_burn_uv_tbl[];
// PsyQ's TILE (a flat rectangle), as st02_screen_tile_draw fills it.
typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} ST02_TILE;

void st02_screen_tile_draw(uint8 r, uint8 g, uint8 b, uint16 abr);
extern uint8 st02_event_camera[];
extern STAGE_SCRIPT_ENTRY st02_event_slot_tbl[];
extern STAGE_ROOM2_FUNC st02_event_script[];
extern sint32 D_8010A5D8;
extern uint32 D_8010A5DC;
// A spinning model that falls and drifts (st02_spinner_move): its matrix and position.
typedef struct
{
    uint8 flags_0;        // 00
    uint8 reserved01[7];  // 01
    uint8 routine_0;      // 08
    uint8 routine_1;      // 09
    uint8 routine_2;      // 0A
    uint8 routine_3;      // 0B
    sint16 value_C;       // 0C
    sint16 angle_E;       // 0E: about y
    sint16 roll_10;       // 10: about z
    uint8 reserved12[6];  // 12
    STCOM_MATRIX matrix;  // 18
    STCOM_SVECTOR pos_38; // 38
    uint32 color_40;      // 40
    sint32 fall_44;       // 44: 16.16 speed
} ST02_SPINNER;

void st02_spinner_move(ST02_SPINNER *wp);
// Scene_work's word at +0x34 (past STAGE_SCENE_WORK's fields): a work slot the scene drives.
#define ST02_SCENE_OBJ (*(STAGE_OBJ **)((uint8 *)&Scene_work + 0x34))

extern sint16 D_801079E4[];
extern sint16 D_80107A26[];
extern sint16 D_80107A6C[];

// Model_work_init as st02_w5a4_06_04_init and st02_w5a4_07_04_init call it: with a third
// argument (0).
typedef void (*ST02_INIT3_FUNC)(void *wp, uint8 *variant, sint32 arg);
extern sint16 D_801074B4[]; // the vertical shake, by frame & 3
extern sint16 D_801074BC[]; // the horizontal shake, by frame & 1
extern sint32 D_800BC7D0;   // the screen shake offsets (16.16)
extern sint32 D_800BC7D4;
void st02_event_init(STAGE_ROOM *wp);
void st02_event_step_call(STAGE_ROOM *wp);
// ROCK_NEO's Cd_subcmd as st02_event_run called it: with two arguments (stage.h has three; retail
// leaves a2 unset).
void func_8001D494_2(sint32 arg0, sint32 arg1) __asm__("Cd_subcmd");

#endif // ST02_H
