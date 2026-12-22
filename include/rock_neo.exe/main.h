#ifndef ROCK_MAIN_H
#define ROCK_MAIN_H

#include "common.h"
#include "pad.h"
#include "display.h"
#include "code_8001786c.h"
#include "debug.h"
#include "kernel.h"

#define SCRATCH_BUFFER_INDEX (*(uint8 *)0x1F800000)
#define SCRATCH_VSYNC_WAIT   (*(uint8 *)0x1F800001)
#define SCRATCH_FRAME_COUNT  (*(uint16 *)0x1F800002)
#define SCRATCH_PRIM_PTR     (*(uint32 **)0x1F80003C)
#define SCRATCH_SCREEN_WORD  (*(uint32 *)0x1F800070)

#define THREAD_RUNNING 0x7F

// Exception screen: register slots of the BIOS thread control block
#define TCB_R_EPC   32
#define TCB_R_MDHI  33
#define TCB_R_MDLO  34
#define TCB_R_SR    35
#define TCB_R_CAUSE 36
#define EXC_BREAK   9

// Text position for Print: x in 8-pixel columns, y in rows, colour
#define DEBUG_TEXT_POS(x, y, c) (((x) << 3) | ((y) << 12) | ((c) << 17))

// The current display buffer, Disp_env_ptr, seen as a whole DISP_ENV.
#define CURRENT_DISP_ENV ((DISP_ENV *)Disp_env_ptr)

// BIOS thread control block (0xC0 bytes)
typedef struct
{
    sint32 status;
    sint32 mode;
    uint32 reg[40];
    sint32 system[6];
} TCB;

// BIOS process table entry; its first word points to the running thread's TCB
typedef struct
{
    TCB *entry;
    sint32 flag;
} TCBH;

// Table of tables entry 1 (0x108): the process table
#define BIOS_PROCESS_TABLE (*(TCBH **)KERNEL_ADDR(0x108))

// Exception screen label: position and colour, then the text
typedef struct
{
    uint8 x;
    uint8 y;
    uint8 color;
    uint8 reserved3;
    char *text;
} DEBUG_TEXT;

extern uint8 Disp_env_hold;
extern volatile sint32 draw_sync_left;
extern sint32 D_800D9B00;
extern sint32 Time_frame_start;
extern sint32 Time_frame_start2;
extern u_long Pl_body_ot[][0x200];
extern u_long Pl_body_ot2[][0x200];
extern uint32 Prim_buf_tbl[][2]; // primitive buffer addresses, [mode][frame]
extern uint8 Joy3[]; // third pad, drives Player_work2
extern sint16 Cos_tbl[];
extern sint16 Sin_tbl[];
extern DEBUG_TEXT Exception_text_tbl[];
extern DEBUG_TEXT Exception_msg_tbl[];
extern char Exception_fmt_word[];
extern char Exception_name_int[], Exception_name_mod[], Exception_name_tlbl[],
    Exception_name_tlbs[];
extern char Exception_name_adel[], Exception_name_ades[], Exception_name_ibe[],
    Exception_name_dbe[];
extern char Exception_name_sys[], Exception_name_bp[], Exception_name_ri[], Exception_name_cpu[];
extern char Exception_name_ov[], Exception_name_1[], Exception_name_2[], Exception_name_3[];

void __main(void);
void StopCallback(void);
void Cd_init(void);
void exception_init(void);
void exception_addr_move(uint32 *value);
void debug_mem_dump(DEBUG_MEMORY_ROW *rows, uint32 mode);
void func_80020A40(void);
void System_init(void);
void main_task(void);
void thread_init(void);
void thread_exec(void);
void Disp_env_set(void);
void Clut_buf_copy_dirty(void);
void Clut_buf_upload(void);
void Fade_draw(void);
void Sound_update(void);
void Cd_cmd_exec(void);
void Print_draw(void);
void Moji_update(void);
void Game_logo_draw(void);
void func_80077748(sint32 mode);
void InitGeom(void);
void func_8007B118(sint32 x, sint32 y);
void func_8007B138(sint32 h);
void Card_init(void);
void Sound_init(void);
void Print_clear(void);
void Mem_clear(void *start, void *end);
sint32 rcos(sint32 angle);
sint32 rsin(sint32 angle);

#endif // ROCK_MAIN_H
