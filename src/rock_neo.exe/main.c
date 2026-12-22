#include "common.h"
#include "display.h"
#include "thread.h"
#include "system.h"
#include "pad.h"
#include "debug.h"
#include "game.h"
#include "main.h"
#include "psyq/libapi.h"

// Small data reached through $gp
THREAD_FUNC Thread_change_entry;
sint32 Thread_change_flag;
sint32 Debug_break;
long Exception_event;
uint8 Disp_env_hold;
volatile sint32 draw_sync_left;

void main(void)
{
    if (Debug_break == 0)
    {
        exception_init();
    }
    System_init();
    Thread_open(0, main_task);
    while (1)
    {
        while (Vsync_count < SCRATCH_VSYNC_WAIT)
        {
            VSYNC_IDLE();
        }
        Vsync_count = 0;
        Time_frame_start = Time_frame_start2 = VSync(1);
        draw_sync_left              = DrawSync(1);
        DrawSync(0);
        ResetGraph(1);
        if (Disp_env_hold == 0)
        {
            PutDispEnv(&CURRENT_DISP_ENV->disp);
            PutDrawEnv(&CURRENT_DISP_ENV->draw);
        }
        Clut_buf_copy_dirty();
        if (Disp_ot_skip == 0)
        {
            DrawOTag(&CURRENT_DISP_ENV->ot[OT_LEN - 1]);
        }
        Pad_update_all();
        SCRATCH_BUFFER_INDEX ^= 1;
        Disp_env_ptr     = (CODE800133D8_LINK *)&Disp_env[SCRATCH_BUFFER_INDEX];
        SCRATCH_PRIM_PTR = Ot_buf[SCRATCH_BUFFER_INDEX];
        ClearOTagR(CURRENT_DISP_ENV->ot, OT_LEN);
        ClearOTagR((u_long *)Ot_buf[SCRATCH_BUFFER_INDEX], 0x1000);
        ClearOTagR(Pl_body_ot[SCRATCH_BUFFER_INDEX], 0x200);
        ClearOTagR(Pl_body_ot2[SCRATCH_BUFFER_INDEX], 0x200);
        SCRATCH_SCREEN_WORD = Prim_buf_tbl[Prim_buf_mode][SCRATCH_BUFFER_INDEX];
        thread_exec();
        Sound_update();
        Cd_cmd_exec();
        Print_draw();
        Moji_update();
        Game_logo_draw();
        DrawSync(0);
        Fade_draw();
        Clut_buf_upload();
        if (Debug_break != 0)
        {
            __asm__ volatile("break 0x400");
        }
        SCRATCH_FRAME_COUNT++;
    }
}

void System_init(void)
{
    sint32 angle;

    ResetCallback();
    Cd_init();
    ResetGraph(3);
    Disp_env_hold = 1;
    func_80077748(0);
    InitGeom();
    func_8007B118(0xA0, 0x78);
    func_8007B138(0x180);
    Mem_clear(&Joy1, (uint8 *)&Joy1 + 0x4C8);
    Mem_clear(&Joy2, (uint8 *)&Joy2 + 0x4C8);
    Mem_clear(Joy3, Joy3 + 0x4C8);
    InitPAD(&Joy1.status, 8, &Joy2.status, 8);
    *(uint32 *)Joy1.unk34 = 0x4001;
    *(uint32 *)Joy2.unk34 = 0x4001;
    StartPAD();
    Card_init();
    Sound_init();
    ChangeClearPAD(0);
    Disp_env_set();
    thread_init();
    Disp_env_ptr         = (CODE800133D8_LINK *)Disp_env;
    D_800D9B00           = 0;
    SCRATCH_BUFFER_INDEX = 0;
    SCRATCH_VSYNC_WAIT   = 2;
    VSyncCallback(Vsync_handler);
    Draw_stop     = 0;
    Prim_buf_mode = 0;
    for (angle = 0; angle < 0x1000; angle += 0x40)
    {
        Cos_tbl[angle >> 6] = rcos(angle);
        Sin_tbl[angle >> 6] = rsin(angle);
    }
    Print_clear();
}

void Disp_env_set(void)
{
    SetDefDrawEnv(&Disp_env[0].draw, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    SetDefDispEnv(&Disp_env[0].disp, 0, DISPLAY_BUFFER_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    SetDefDrawEnv(&Disp_env[1].draw, 0, DISPLAY_BUFFER_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    SetDefDispEnv(&Disp_env[1].disp, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    Disp_env_init(&Disp_env[0]);
    Disp_env_init(&Disp_env[1]);
}

void Disp_env_init(DISP_ENV *buf)
{
    ClearOTagR(buf->ot, OT_LEN);
    buf->disp.screen.y = 0;
    buf->draw.dtd      = 0;
    buf->draw.dfe      = 0;
    buf->draw.isbg     = 1;
    buf->draw.r0       = 0;
    buf->draw.g0       = 0;
    buf->draw.b0       = 0;
}

void Pad_update(PAD_WORK *pad)
{
    uint32 repeat_flag;

    if (pad->status == 0xFF)
    {
        pad->type                 = 0xFF;
        pad->flags                = 0;
        pad->held                 = 0;
        pad->analog_copy          = 0;
        *(uint32 *)&pad->previous = 0;
    }
    else
    {
        pad->type        = pad->id >> 4;
        pad->previous    = pad->held;
        pad->analog_copy = pad->analog;
        pad->held        = ~pad->buttons;
        pad->pressed     = pad->held & ~pad->previous;
        pad->released    = pad->previous & ~pad->held;
        pad_repeat_update(pad);
        if ((pad->flags & 3) == 1)
        {
            pad->unk36 = 1;
        }
        if ((pad->flags & 3) == 2)
        {
            pad->unk36 = 0;
        }
        repeat_flag = (pad->flags & 1) << 1;
        pad->flags  = (pad->flags & ~2) | repeat_flag;
    }
}

void Pad_update_all(void)
{
    Pad_update(&Joy1);
    Pad_update(&Joy2);
}

void pad_repeat_update(PAD_WORK *pad)
{
    pad_repeat_button(pad, PAD_UP, 0);
    pad_repeat_button(pad, PAD_DOWN, 1);
    pad_repeat_button(pad, PAD_LEFT, 2);
    pad_repeat_button(pad, PAD_RIGHT, 3);
    pad_repeat_button(pad, PAD_L1, 4);
    pad_repeat_button(pad, PAD_R1, 5);
}

void pad_repeat_button(PAD_WORK *pad, sint32 mask, sint32 index)
{
    if (!(pad->repeat & mask) && (pad->pressed & mask) == mask)
    {
        pad->repeat_count[index] = 0;
        if (pad->repeat_state[index] == 0)
        {
            pad->repeat_state[index] = 1;
        }
        else
        {
            pad->repeat_state[index] = 2;
            pad->repeat |= mask;
        }
    }
    else if (pad->repeat_state[index] != 0)
    {
        if (pad->repeat_state[index] == 2 || pad->repeat_count[index]++ >= PAD_REPEAT_DELAY)
        {
            pad->repeat_state[index] = 0;
            pad->repeat &= ~mask;
        }
    }
}

void Vsync_handler(void)
{
    Vsync_count++;
}

void debug_break_toggle(void)
{
    if ((Joy1.held & 0xF00) == 0xF00 && (Joy2.held & 0x2000))
    {
        Debug_break ^= 1;
    }
}

// Exception handler: a register and memory viewer that never returns.
// The exception code is written out at each use: loop.c then hoists its shift and mask out of
// the outer loop, and those two extra moves lower its threshold enough that the Exception_fmt_word
// address of the last five calls stays inside the loop (in s0) as in retail.
long exception_viewer(void)
{
    char *names[16] = {
        Exception_name_int,  Exception_name_mod,  Exception_name_tlbl, Exception_name_tlbs,
        Exception_name_adel, Exception_name_ades, Exception_name_ibe,  Exception_name_dbe,
        Exception_name_sys,  Exception_name_bp,   Exception_name_ri,   Exception_name_cpu,
        Exception_name_ov,   Exception_name_1,    Exception_name_2,    Exception_name_3,
    };
    uint32 bank[2];
    TCB tcb;
    TCB *cur;
    uint32 cause;
    uint32 *epc;
    uint32 brk;
    uint32 sel;
    uint32 page;
    uint32 i;

    cur   = BIOS_PROCESS_TABLE->entry;
    tcb   = *cur;
    cause = cur->reg[TCB_R_CAUSE];
    epc   = (uint32 *)cur->reg[TCB_R_EPC];
    func_8007FF80();
    sel                     = 0;
    bank[0]                 = 0x80000000;
    bank[1]                 = 0x1F800000;
    Disp_env[0].draw.ofs[1] = 0;
    Disp_env[0].draw.clip.y = 0;
    Disp_env[0].disp.disp.y = 0x100;
    Disp_env[0].draw.isbg   = 1;
    Disp_env[0].draw.dtd    = 0;
    Disp_env[0].draw.dfe    = 1;
    Disp_env[1].draw.ofs[1] = 0x100;
    Disp_env[1].draw.clip.y = 0x100;
    Disp_env[1].disp.disp.y = 0;
    Disp_env[1].draw.isbg   = 1;
    Disp_env[1].draw.dtd    = 0;
    Disp_env[1].draw.dfe    = 1;
    Draw_stop               = 0;
    page                    = 0;
    func_80020A40();
    while (1)
    {
        VSync(0);
        PutDispEnv(&CURRENT_DISP_ENV->disp);
        PutDrawEnv(&CURRENT_DISP_ENV->draw);
        DrawOTag(&CURRENT_DISP_ENV->ot[OT_LEN - 1]);
        Pad_update_all();
        SCRATCH_BUFFER_INDEX ^= 1;
        Disp_env_ptr     = (CODE800133D8_LINK *)&Disp_env[SCRATCH_BUFFER_INDEX];
        SCRATCH_PRIM_PTR = Ot_buf[SCRATCH_BUFFER_INDEX];
        ClearOTagR(CURRENT_DISP_ENV->ot, OT_LEN);
        ClearOTagR((u_long *)Ot_buf[SCRATCH_BUFFER_INDEX], 0x1000);
        SCRATCH_SCREEN_WORD = (SCRATCH_BUFFER_INDEX << 17) + 0x801B8000;
        Print_draw();
        Print_page = 0;
        Print(DEBUG_TEXT_POS(Exception_msg_tbl[0].x, Exception_msg_tbl[0].y,
                             Exception_msg_tbl[0].color),
              Exception_msg_tbl[0].text, names[(cause >> 2) & 0xF]);
        if (Joy2.pressed & 1)
        {
            page = (page + 1) & 3;
        }
        if (Joy2.pressed & 0x1000)
        {
            sel ^= 1;
        }
        if (page == 0)
        {
            if (((cause >> 2) & 0xF) == EXC_BREAK)
            {
                brk = *epc >> 6;
                switch (brk)
                {
                    case 0x1C00:
                        Print(
                            DEBUG_TEXT_POS(Exception_msg_tbl[1].x, Exception_msg_tbl[1].y,
                                           Exception_msg_tbl[1].color),
                            Exception_msg_tbl[1].text);
                        break;
                    case 0x1800:
                        Print(
                            DEBUG_TEXT_POS(Exception_msg_tbl[2].x, Exception_msg_tbl[2].y,
                                           Exception_msg_tbl[2].color),
                            Exception_msg_tbl[2].text);
                        break;
                    default:
                        Print(DEBUG_TEXT_POS(2, 3, 0), Exception_fmt_word, brk);
                        break;
                }
            }
            Print(DEBUG_TEXT_POS(22, 2, 0), Exception_fmt_word, epc);
            for (i = 0; i < 37; i++)
            {
                Print(DEBUG_TEXT_POS(Exception_text_tbl[i].x, Exception_text_tbl[i].y,
                                     Exception_text_tbl[i].color),
                      Exception_text_tbl[i].text);
            }
            for (i = 0, brk = 0; i < 32; i++)
            {
                if (i >= 20)
                {
                    brk = 1;
                }
                Print(DEBUG_TEXT_POS(brk * 20 + 7, i - brk * 20 + 4, 0), Exception_fmt_word,
                      tcb.reg[i]);
            }
            Print(DEBUG_TEXT_POS(27, 16, 0), Exception_fmt_word, tcb.reg[TCB_R_EPC]);
            Print(DEBUG_TEXT_POS(27, 17, 0), Exception_fmt_word, tcb.reg[TCB_R_MDHI]);
            Print(DEBUG_TEXT_POS(27, 18, 0), Exception_fmt_word, tcb.reg[TCB_R_MDLO]);
            Print(DEBUG_TEXT_POS(27, 19, 0), Exception_fmt_word, tcb.reg[TCB_R_SR]);
            Print(DEBUG_TEXT_POS(27, 20, 0), Exception_fmt_word, tcb.reg[TCB_R_CAUSE]);
        }
        else
        {
            exception_addr_move(&bank[sel]);
            debug_mem_dump((DEBUG_MEMORY_ROW *)bank[sel], page - 1);
        }
    }
}

void exception_init(void)
{
    func_8007FF70();
    Exception_event = OpenEvent(SYSTEM_EVENT_CLASS, EvSpTRAP, EvMdINTR, exception_viewer);
    EnableEvent(Exception_event);
    func_8007FF80();
}

void exception_addr_move(uint32 *value)
{
    sint32 original;
    sint32 step;
    uint32 limit;
    uint32 current;
    uint16 *buttons;
    RECT rect; // Retail reserves eight bytes of unused local storage.

    buttons  = &Joy2.held;
    original = *value;
    step     = 1;
    if (*buttons & 0x8000)
    {
        step = 0x10;
    }
    if (*buttons & 0x4000)
    {
        step = 0x100;
    }
    if (*buttons & 0x2000)
    {
        step = 0x1000;
    }
    if (*buttons & PAD_UP)
    {
        *value = original - step * 8;
    }
    if (*buttons & PAD_DOWN)
    {
        *value += step * 8;
    }
    limit = 0x7FFFFFFF;
    if (original < 0)
    {
        current = *value;
        if (current <= limit)
        {
            *value = original;
            return;
        }
        limit = 0x801FFF80;
    }
    else
    {
        limit   = 0x1F7FFFFF;
        current = *value;
        if (current <= limit)
        {
            *value = original;
            return;
        }
        limit = 0x1F800380;
    }
    if (current > limit)
    {
        *value = original;
    }
}

void debug_mem_dump(DEBUG_MEMORY_ROW *rows, uint32 mode)
{
    uint32 i;
    DEBUG_MEMORY_ROW *row;

    Print_page = 0;
    switch (mode)
    {
        case 0:
            for (i = 0; i < DEBUG_MEMORY_ROWS; i++)
            {
                row = &rows[i];
                Print((DEBUG_MEMORY_BASE + i * DEBUG_MEMORY_SLOT_STEP) | DEBUG_MEMORY_FLAGS,
                      Exception_fmt_row_words, row, row->words[0], row->words[1]);
            }
            break;
        case 1:
            for (i = 0; i < DEBUG_MEMORY_ROWS; i++)
            {
                row = &rows[i];
                Print((DEBUG_MEMORY_BASE + i * DEBUG_MEMORY_SLOT_STEP) | DEBUG_MEMORY_FLAGS,
                      Exception_fmt_row_halves, row, row->halves[0], row->halves[1], row->halves[2],
                      row->halves[3]);
            }
            break;
        case 2:
            for (i = 0; i < DEBUG_MEMORY_ROWS; i++)
            {
                row = &rows[i];
                Print((DEBUG_MEMORY_BASE + i * DEBUG_MEMORY_SLOT_STEP) | DEBUG_MEMORY_FLAGS,
                      Exception_fmt_row_bytes, row, row->bytes[0], row->bytes[1], row->bytes[2],
                      row->bytes[3], row->bytes[4], row->bytes[5], row->bytes[6],
                      row->bytes[7]);
            }
            break;
    }
}

// The context store comes before the stack and gp stores: those struct stores make CSE forget the
// stored context, so it is reloaded for the sr store as in retail.
void thread_init(void)
{
    sint32 i;
    uint32 gp;
    KERNEL_TABLE *kernel;
    THREAD_FUNC *vec;

    kernel = KERNEL_TABLE_PTR;
    gp     = kernel->threads[0].gp;
    for (i = 0; i < THREAD_SLOT_COUNT; i++)
    {
        THREAD_WORK_TABLE[i].state       = 0;
        THREAD_WORK_TABLE[i].context     = &kernel->threads[i + 1];
        THREAD_WORK_TABLE[i].stack       = THREAD_STACK_BASE + i * THREAD_STACK_SIZE;
        THREAD_WORK_TABLE[i].gp          = gp;
        THREAD_WORK_TABLE[i].context->sr = THREAD_INITIAL_SR;
        THREAD_WORK_TABLE[i].unk70       = 0;
    }
    vec = THREAD_VECTOR_TABLE;
    for (i = 0; i < THREAD_VECTOR_COUNT; i++)
    {
        *vec++ = Thread_vec_tbl[i];
    }
    Thread_current = THREAD_WORK_TABLE;
}

void thread_exec(void)
{
    Thread_current = THREAD_WORK_TABLE;
    do
    {
        switch (Thread_current->state)
        {
            case THREAD_WAITING:
                if (--*(sint16 *)&Thread_current->wait != 0) // signed countdown
                {
                    break;
                }
                // fall through
            case THREAD_READY:
            case 4:
            case THREAD_RUNNING:
                if ((*THREAD_CURRENT_PTR)->unk70)
                {
                    StopCallback();
                }
                (*THREAD_CURRENT_PTR)->state = THREAD_RUNNING;
                ChangeTh((*THREAD_CURRENT_PTR)->handle);
                if ((*THREAD_CURRENT_PTR)->unk70)
                {
                    ResetCallback();
                    VSyncCallback(Vsync_handler);
                    (*THREAD_CURRENT_PTR)->unk70 = 0;
                }
                if (Thread_change_flag)
                {
                    Thread_change_flag = 0;
                    func_8007FF70();
                    CloseTh((*THREAD_CURRENT_PTR)->handle);
                    (*THREAD_CURRENT_PTR)->handle =
                        OpenTh(Thread_change_entry, (*THREAD_CURRENT_PTR)->stack,
                               (*THREAD_CURRENT_PTR)->gp);
                    func_8007FF80();
                }
                break;
        }
    } while (++*THREAD_CURRENT_PTR < &THREAD_WORK_TABLE[THREAD_SLOT_COUNT]);
}

void Thread_open(sint32 index, THREAD_FUNC entry)
{
    THREAD_WORK *thread;

    func_8007FF70();
    thread = &THREAD_WORK_TABLE[index];
    THREAD_WORK_TABLE[index].handle =
        OpenTh(entry, THREAD_WORK_TABLE[index].stack, THREAD_WORK_TABLE[index].gp);
    func_8007FF80();
    thread->state = THREAD_READY;
}

void Thread_wait(sint32 arg)
{
    Thread_current->wait  = arg;
    Thread_current->state = THREAD_WAITING;
    ChangeTh(THREAD_MAIN_HANDLE);
}

void Thread_exit(void)
{
    (*THREAD_CURRENT_PTR)->state = 0;
    func_8007FF70();
    CloseTh((*THREAD_CURRENT_PTR)->handle);
    func_8007FF80();
    ChangeTh(THREAD_MAIN_HANDLE);
}

void Thread_close(sint32 index)
{
    THREAD_WORK_TABLE[index].state = 0;
    func_8007FF70();
    CloseTh(THREAD_WORK_TABLE[index].handle);
    func_8007FF80();
}

void Thread_change(THREAD_FUNC entry)
{
    Thread_change_entry = entry;
    Thread_change_flag  = 1;
    ChangeTh(THREAD_MAIN_HANDLE);
}

void Thread_suspend(sint32 index)
{
    THREAD_WORK_TABLE[index].state |= THREAD_FLAG_SUSPENDED;
}

void Thread_resume(sint32 index)
{
    THREAD_WORK_TABLE[index].state &= ~THREAD_FLAG_SUSPENDED;
}

void Thread_load(sint32 index, char *name)
{
    uint8 header[THREAD_FILE_HEADER_SIZE];
    sint32 handle;
    sint32 size;
    uint8 *dest;

    handle = PCopen(name, 0, 0);
    PCread(handle, header, THREAD_FILE_HEADER_SIZE);
    PCread(handle, &THREAD_WORK_TABLE[index].entry, THREAD_FILE_WORK_SIZE);
    PCread(handle, THREAD_WORK_TABLE[index].load_addr, THREAD_FILE_PREFIX_SIZE);
    dest = THREAD_WORK_TABLE[index].load_addr;
    do
    {
        size = PCread(handle, dest, THREAD_FILE_CHUNK_SIZE);
        dest += THREAD_FILE_CHUNK_SIZE;
    } while (size == THREAD_FILE_CHUNK_SIZE);
    func_8007699C(handle);
    FlushCache();
    Thread_open(index, THREAD_WORK_TABLE[index].entry);
}

void Thread_load_change(char *name)
{
    uint8 header[THREAD_FILE_HEADER_SIZE];
    sint32 handle;
    sint32 size;
    uint8 *dest;

    handle = PCopen(name, 0, 0);
    PCread(handle, header, THREAD_FILE_HEADER_SIZE);
    PCread(handle, &(*THREAD_CURRENT_PTR)->entry, THREAD_FILE_WORK_SIZE);
    PCread(handle, (*THREAD_CURRENT_PTR)->load_addr, THREAD_FILE_PREFIX_SIZE);
    dest = (*THREAD_CURRENT_PTR)->load_addr;
    do
    {
        size = PCread(handle, dest, THREAD_FILE_CHUNK_SIZE);
        dest += THREAD_FILE_CHUNK_SIZE;
    } while (size == THREAD_FILE_CHUNK_SIZE);
    func_8007699C(handle);
    FlushCache();
    Thread_change(Thread_current->entry);
}

void thread_work_clear(void)
{
    sint32 i;

    for (i = 0; i < 8; i++)
    {
        (*THREAD_CURRENT_PTR)->unk60[i] = 0;
    }
    for (i = 0; i < 16; i++)
    {
        (*THREAD_CURRENT_PTR)->unk71[i] = 0;
    }
}

void main_task(void)
{
    Main_routine = 0;
    D_80098B1D   = 0;
    while (1)
    {
        Main_routine_tbl[Main_routine](&Main_routine);
        Thread_wait(1);
    }
}

void Main_init(sint8 *state)
{
    uint32 i;
    CODE178_TILE *tile;

    SetDispMask(1);
    for (i = 0; i < 2; i++)
    {
        // Naming the table twice lets loop.c hoist its address and walk one tile pointer.
        setlen(&Fade_tile[i], 3);
        setcode(&Fade_tile[i], 0x62);
        tile    = &Fade_tile[i];
        tile->w = 320;
        tile->x = 0;
        tile->y = 0;
        tile->h = 240;
        SetDrawMode(&Fade_tile_mode[i], 0, 0, GetTPage(2, 2, 0, 0), NULL);
    }
    Game_logo_init();
    Moji_init();
    Card_screen_init();
    Cd_read_comb(0x1D);
    Game_work.difficulty    = 1;
    *(uint8 *)0x1F800074    = 0;
    Game_work.value10       = 0;
    Game_work.value14       = 0;
    Game_work.flags_18      = 0;
    Game_work.flags_1a      = 0;
    Game_work.key_type      = 0;
    Game_work.flags_55      = 0;
    Game_work.flags_58      = 0;
    Game_work.flags_59      = 0;
    Game_work.parts_file[0] = -1;
    Game_work.parts_file[1] = -1;
    Game_work.parts_file[2] = -1;
    Game_work.parts_file[3] = -1;
    (*state)++;
}
