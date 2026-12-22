#include "common.h"
#include "code_8006430c.h"

// Small data reached through $gp
sint32 card_sw_ev_ioe;
sint32 card_sw_ev_error;
sint32 card_sw_ev_timeout;
sint32 card_sw_ev_new;
sint32 card_hw_ev_ioe;
sint32 card_hw_ev_error;
sint32 card_hw_ev_timeout;
sint32 card_hw_ev_new;
sint16 card_format_choice;
uint16 Card_work;
void **Em_param_tbl;
void **Work_5A4_param_tbl;
void **Shl_param_tbl;
void **Work_50_param_tbl;
uint8 Card_file_no;
uint8 Card_port;

// Status-screen icon sprites. `id` as a sint32 loaded with a (sint16) cast gives retail's early
// sll 16; storing the first packet's 0x02000000 tag before its draw-mode word fixes the
// prologue. The icon position is assigned to x and y inside the xy expression: as separate
// temporaries GCC's fold can't move the 0x22 / 0x3C onto the slot terms, which gives retail's
// x + 0x22 / y + 0x3C adds, the slot / 0x64808080 registers and the load placement.
// FAKE MATCH: the loop condition stores an unused result in `id`, only for the stack frame.
// The loop condition assigns its result to `id` (`id = (sint16)icon->id >= 0`, as written: the
// comparison binds tighter than the assignment). Behaviour is unchanged, since `id` is reloaded
// at the top of the body. GCC expands the stored comparison as `id = ~v; id >>= 31;` and combine
// folds both into the branch, but it never clears the reference count of a register whose
// folded set read its own old value (combine.c, i2dest_in_i2src). `id` is left with references
// and no instructions, so reload gives it an unused 8-byte stack slot. Declared between the
// parameter and `head`, that slot is retail's gap: set 0x10, id 0x18, head 0x20 (reload hands
// out slots in pseudo-number order). Found by decomp-permuter with --stack-diffs.
void Game_logo_draw_icons(CODE643_ICON_SET *set)
{
    CODE643_ICON *icon;
    CODE643_PRIM *prim;
    sint32 id;
    CODE643_PRIM *head;
    uint32 kind;
    sint32 slot;
    sint32 flag;
    sint32 first;
    sint32 count;
    uint32 value;
    sint32 x;
    sint32 y;

    value          = 0;
    icon           = set->icons;
    prim           = CODE643_PRIM_PTR;
    prim->tag      = 0x02000000;
    prim->code_rgb = 0xE100000C;
    prim->xy       = 0;
    prim->tag      = ((u_long)(prim + 1) & 0xFFFFFF) | 0x02000000;
    head           = prim;
    prim++;
    do
    {
        flag           = icon->flag;
        slot           = icon->id & 0xFF;
        id             = (sint16)icon->id;
        prim->tag      = ((u_long)(prim + 1) & 0xFFFFFF) | 0x04000000;
        prim->code_rgb = 0x64808080;
        prim->xy       = ((slot % 6) * 44 + (x = icon->x + 0x22)) |
                   (((slot / 6) * 40 + (y = icon->y + 0x3C)) << 16);
        prim->wh = icon->wh;
        first    = Sce_flag_test(flag);
        count    = first + Sce_flag_test(flag + 1) + Sce_flag_test(flag + 2);
        kind     = id >> 8;
        switch (kind)
        {
            case 0:
            case 13:
                if (first != 0)
                {
                    prim->uv_clut = icon->uv_clut;
                    prim++;
                }
                else if (kind == 0)
                {
                    prim->uv_clut = 0x3C484080;
                    prim++;
                }
                break;
            case 1:
                if (count != 0)
                {
                    prim->uv_clut = icon->uv_clut;
                }
                else
                {
                    prim->uv_clut = 0x3C484080;
                }
                prim++;
                break;
            case 2:
                if (count != 0)
                {
                    prim->uv_clut = icon->uv_clut;
                    prim++;
                }
                break;
            case 3:
                if (count != 0)
                {
                    prim->uv_clut = icon->uv_clut + (count - 1) * 8;
                    prim++;
                }
                break;
            case 4:
                if (count != 0)
                {
                    prim->uv_clut = icon->uv_clut + (count - 1) * 32;
                }
                else
                {
                    prim->uv_clut = 0x3C484080;
                }
                prim++;
                break;
            case 5:
            case 7:
                if (kind == 5)
                {
                    value = Game_work.flags_7c;
                }
                else
                {
                    value = Game_work.flags_7d;
                }
                if (first != 0 && value >= 10)
                {
                    prim->uv_clut = icon->uv_clut + (value / 10) * 8;
                    prim++;
                }
                break;
            case 6:
            case 8:
                if (kind == 6)
                {
                    value = Game_work.flags_7c;
                }
                else
                {
                    value = Game_work.flags_7d;
                }
                if (first != 0)
                {
                    prim->uv_clut = icon->uv_clut + (value % 10) * 8;
                    prim++;
                }
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                switch (kind)
                {
                    case 9:
                        value = Player_work.helmet;
                        break;
                    case 10:
                        value = Player_work.foot_flags & 2;
                        break;
                    case 11:
                        value = Player_work.foot_flags & 1;
                        break;
                    case 12:
                        value = Player_work.armor;
                        break;
                }
                if (first != 0 && value != 0)
                {
                    prim->uv_clut = icon->uv_clut;
                    prim++;
                }
                break;
        }
        icon++;
    } while (id = (sint16)icon->id >= 0);
    setaddr(&prim[-1], getaddr(&Disp_env_ptr->layer[set->layer]));
    setaddr(&Disp_env_ptr->layer[set->layer], head);
    CODE643_PRIM_PTR = prim;
}

void Param_tbl_select(void)
{
    if ((sint8)MEM_GWB(0x5B) == 2)
    {
        Em_param_tbl       = Em_param_hard_tbl;
        Work_5A4_param_tbl = Work_5A4_param_hard_tbl;
        Shl_param_tbl      = Shl_param_hard_tbl;
        Work_50_param_tbl  = Work_50_param_hard_tbl;
    }
    else
    {
        Em_param_tbl       = Em_param_normal_tbl;
        Work_5A4_param_tbl = Work_5A4_param_normal_tbl;
        Shl_param_tbl      = Shl_param_normal_tbl;
        Work_50_param_tbl  = Work_50_param_normal_tbl;
    }
}

void Card_init(void)
{
    func_8007FF70();
    card_sw_ev_ioe     = OpenEvent(SW_CARD, EV_SP_IOE, EV_MD_NOINTR, NULL);
    card_sw_ev_error   = OpenEvent(SW_CARD, EV_SP_ERROR, EV_MD_NOINTR, NULL);
    card_sw_ev_timeout = OpenEvent(SW_CARD, EV_SP_TIMOUT, EV_MD_NOINTR, NULL);
    card_sw_ev_new     = OpenEvent(SW_CARD, EV_SP_NEW, EV_MD_NOINTR, NULL);
    card_hw_ev_ioe     = OpenEvent(HW_CARD, EV_SP_IOE, EV_MD_NOINTR, NULL);
    card_hw_ev_error   = OpenEvent(HW_CARD, EV_SP_ERROR, EV_MD_NOINTR, NULL);
    card_hw_ev_timeout = OpenEvent(HW_CARD, EV_SP_TIMOUT, EV_MD_NOINTR, NULL);
    card_hw_ev_new     = OpenEvent(HW_CARD, EV_SP_NEW, EV_MD_NOINTR, NULL);
    func_8007FF80();
    EnableEvent(card_sw_ev_ioe);
    EnableEvent(card_sw_ev_error);
    EnableEvent(card_sw_ev_timeout);
    EnableEvent(card_sw_ev_new);
    EnableEvent(card_hw_ev_ioe);
    EnableEvent(card_hw_ev_error);
    EnableEvent(card_hw_ev_timeout);
    EnableEvent(card_hw_ev_new);
    func_8007FC88(1);
    func_8007FCE0();
    _bu_init();
}

sint32 card_sw_event_wait(void)
{
    for (;;)
    {
        if (TestEvent(card_sw_ev_ioe) != 0)
        {
            return 0;
        }
        if (TestEvent(card_sw_ev_timeout) != 0)
        {
            return 1;
        }
        if (TestEvent(card_sw_ev_new) != 0)
        {
            return 2;
        }
        if (TestEvent(card_sw_ev_error) != 0)
        {
            return 3;
        }
    }
}

sint32 card_hw_event_wait(void)
{
    for (;;)
    {
        if (TestEvent(card_hw_ev_ioe) != 0)
        {
            return 0;
        }
        if (TestEvent(card_hw_ev_timeout) != 0)
        {
            return 1;
        }
        if (TestEvent(card_hw_ev_error) != 0)
        {
            return 2;
        }
        if (TestEvent(card_hw_ev_new) != 0)
        {
            return 3;
        }
    }
}

void card_sw_event_clear(void)
{
    TestEvent(card_sw_ev_ioe);
    TestEvent(card_sw_ev_timeout);
    TestEvent(card_sw_ev_error);
    TestEvent(card_sw_ev_new);
}

void card_hw_event_clear(void)
{
    TestEvent(card_hw_ev_ioe);
    TestEvent(card_hw_ev_timeout);
    TestEvent(card_hw_ev_error);
    TestEvent(card_hw_ev_new);
}

sint32 card_check(sint32 port)
{
    sint32 r;

    VSync(0);
retry:
    card_sw_event_clear();
    _card_info(port << 4);
    r = card_sw_event_wait();
    if (r == 3)
    {
        return 3;
    }
    if (r == 1)
    {
        return 1;
    }
    if (r == 2)
    {
        card_hw_event_clear();
        if (_card_clear(port << 4) != 1)
        {
            goto retry;
        }
        if (card_hw_event_wait() != 0)
        {
            return 3;
        }
    }
    card_sw_event_clear();
    _card_load(port << 4);
    VSync(0x48);
    r = card_sw_event_wait();
    if (r == 2)
    {
        return 4;
    }
    return (r != 0) ? 3 : 0;
}

sint32 card_info_get(sint32 port)
{
    sint32 r;

    _card_info(port << 4);
    r = card_sw_event_wait();
    if (r == 1)
    {
        return 0;
    }
    if (r == 2 || r == 0)
    {
        return 1;
    }
    return -1;
}

sint32 card_info_get2(sint32 port)
{
    sint32 r;

    _card_info(port << 4);
    r = card_sw_event_wait();
    if (r == 1)
    {
        return 0;
    }
    if (r == 0)
    {
        return 1;
    }
    if (r == 2)
    {
        return 2;
    }
    return -1;
}

uint32 card_free_blocks(sint32 port)
{
    struct DIRENTRY dir;
    char path[24];
    uint32 free;

    free = 0x1E000;
    if (port == 0)
    {
        strcpy(path, "bu00:*");
    }
    else
    {
        strcpy(path, "bu10:*");
    }
    if (firstfile(path, &dir) == &dir)
    {
        free -= dir.size;
        while (nextfile(&dir) == &dir)
        {
            free -= dir.size;
        }
    }
    return free / 0x2000;
}

void card_header_set(uint8 *buf, uint8 *src)
{
    sint32 i;
    uint8 *dst;
    uint8 *tbl;
    uint8 *dst2;

    buf[0] = 0x53;
    buf[1] = 0x43;
    buf[2] = 0x11;
    buf[3] = 1;
    dst    = buf + 4;
    for (i = 0; i < 0x40; i++)
    {
        *dst++ = *src++;
    }
    dst = buf + 0x44;
    for (i = 0; i < 0x1C; i++)
    {
        *dst++ = 0;
    }
    tbl  = Card_icon_pixel;
    dst2 = buf + 0x80;
    for (i = 0; i < 0x80; i++)
    {
        *dst2++ = *tbl++;
    }
    tbl  = Card_icon_clut;
    dst2 = buf + 0x60;
    for (i = 0; i < 0x20; i++)
    {
        *dst2++ = *tbl++;
    }
}

sint32 card_file_write(sint32 port, char *name, void *buf, uint32 size)
{
    char path[0x20];
    sint32 fd;
    sint32 r;
    uint32 free_blocks;
    uint32 blocks;

    r = card_check(port);
    if (r != 0)
    {
        return r;
    }
    blocks      = (size + 0x1FFF) >> 13;
    free_blocks = card_free_blocks(port);
    strcpy(path, Card_path_tbl[port]);
    strcat(path, name);
    fd = open(path, 2);
    if (fd == -1)
    {
        fd = open(path, (blocks << 16) | 0x200);
        if (fd == -1)
        {
            if (free_blocks < blocks)
            {
                return 2;
            }
            return -1;
        }
        if (close(fd) == -1)
        {
            return -1;
        }
        fd = open(path, 2);
        if (fd == -1)
        {
            return -1;
        }
    }
    if (write(fd, buf, size) == -1)
    {
        return -1;
    }
    close(fd);
    return 0;
}

sint32 card_file_read(sint32 port, char *name, void *buf, uint32 size)
{
    char path[0x20];
    sint32 fd;
    sint32 r;
    uint32 free_blocks;
    uint32 blocks;

    r = card_check(port);
    if (r != 0)
    {
        return r;
    }
    blocks      = (size + 0x1FFF) >> 13;
    free_blocks = card_free_blocks(port);
    strcpy(path, Card_path_tbl[port]);
    strcat(path, name);
    fd = open(path, 1);
    if (fd == -1)
    {
        if (free_blocks < blocks)
        {
            return 2;
        }
        return -1;
    }
    if (read(fd, buf, size) == -1)
    {
        return 3;
    }
    close(fd);
    return 0;
}

sint32 card_format(sint32 port)
{
    sint32 r;

    r = card_check(port);
    if (r == 1)
    {
        return -1;
    }
    format(Card_path_tbl[port]);
    return -(card_check(port) == 1);
}

sint32 card_new_clear(sint32 arg)
{
    Card_clear_buf_1  = 0xFF;
    Card_clear_buf[0] = 0xFF;
    card_hw_event_clear();
    _new_card();
    if (arg == 0)
    {
        _card_write(0, 0, Card_clear_buf);
    }
    else
    {
        _card_write(0x10, 0, Card_clear_buf);
    }
    return card_hw_event_wait() == 0;
}

void save_image_make(void)
{
    PL_WORK *pl;
    MEM_GAME_VIEW *gw;
    MEM_IMAGE *save;
    sint8 i;

    pl = &Player_work;
    gw = &Game_work;
    save_title_set();
    save = (MEM_IMAGE *)Cd_ring_buf;
    card_header_set(Cd_ring_buf, Card_title);
    Save_label_stage = MEM_GWB(0x50);
    for (i = 0; i < 8; i++)
    {
        save->time_text_101[i] = (&Play_time_label)[i];
    }
    Map_obj_state_save();
    save->gw_10       = MEM_W(gw, 0x10);
    save->gw_14       = gw->timer_14;
    save->gw_18       = MEM_H(gw, 0x18);
    save->gw_1a       = MEM_H(gw, 0x1A);
    save->gw_0c       = gw->play_time;
    save->gw_1c[0]    = gw->words_1c[0];
    save->gw_1c[1]    = gw->words_1c[1];
    save->gw_1c[2]    = gw->words_1c[2];
    save->gw_28[0]    = gw->words_1c[3];
    save->gw_28[1]    = gw->words_1c[4];
    save->gw_28[2]    = gw->words_1c[5];
    save->gw_28[3]    = gw->words_1c[6];
    save->gw_28[4]    = gw->words_1c[7];
    save->gw_28[5]    = gw->words_1c[8];
    save->gw_40[0]    = gw->halves_40[0];
    save->gw_40[1]    = gw->halves_40[1];
    save->gw_40[2]    = gw->halves_40[2];
    save->gw_40[3]    = gw->halves_40[3];
    save->gw_40[4]    = gw->halves_40[4];
    save->gw_40[5]    = gw->halves_40[5];
    save->gw_4c       = gw->word_4c;
    save->gw_50[0]    = MEM_B(gw, 0x50);
    save->gw_50[1]    = MEM_B(gw, 0x51);
    save->gw_50[2]    = MEM_B(gw, 0x52);
    save->gw_50[3]    = MEM_B(gw, 0x53);
    save->gw_60       = gw->light;
    save->gw_78[0]    = MEM_B(gw, 0x78);
    save->gw_78[1]    = MEM_B(gw, 0x79);
    save->gw_78[2]    = MEM_B(gw, 0x7A);
    save->gw_78[3]    = MEM_B(gw, 0x7B);
    save->gw_7c[0]    = gw->flags_7c;
    save->gw_7c[1]    = gw->flags_7d;
    save->gw_62       = gw->room_loads;
    save->gw_64       = gw->repair_state;
    save->gw_54[0]    = MEM_B(gw, 0x54);
    save->gw_54[1]    = MEM_B(gw, 0x55);
    save->gw_54[2]    = MEM_B(gw, 0x56);
    save->gw_58[0]    = MEM_B(gw, 0x58);
    save->gw_58[1]    = MEM_B(gw, 0x59);
    save->gw_58[2]    = MEM_B(gw, 0x5A);
    save->gw_58[3]    = MEM_B(gw, 0x5B);
    save->pl_position = *(MEM_BYTES8 *)&pl->position;
    save->pl_56       = MEM_H(pl, 0x56);
    save->pl_6e       = pl->life;
    save->pl_b0       = MEM_H(pl, 0xB0);
    save->pl_16a[0]   = MEM_B(pl, 0x16A);
    save->pl_16a[1]   = MEM_B(pl, 0x16B);
    save->pl_16a[2]   = MEM_B(pl, 0x16C);
    save->pl_170[0]   = MEM_B(pl, 0x170);
    save->pl_170[1]   = MEM_B(pl, 0x171);
    save->pl_170[2]   = MEM_B(pl, 0x172);
    save->pl_170[3]   = MEM_B(pl, 0x173);
    save->pl_44c      = MEM_B(pl, 0x44C);
    save->pl_44e[0]   = MEM_B(pl, 0x44E);
    save->pl_44e[1]   = MEM_B(pl, 0x44F);
    save->pl_450      = MEM_W(pl, 0x450);
    Mem_copy_blocks(&MEM_B(pl, 0x454), save->pl_454, 1);
    Mem_copy_blocks(&MEM_B(pl, 0x474), save->pl_474, 4);
    Mem_copy_blocks(&MEM_B(pl, 0x4F4), save->pl_4f4, 8);
    Mem_copy_blocks(Sce_flag, save->sce_flag, 8);
    Mem_copy_blocks(Map_obj_state, save->block_480, 0x70);
    Mem_copy_blocks(Automap_visited, save->block_1280, 0x50);
    Mem_copy_blocks16(gw->ranking, save->records, 15);
}

void save_image_sum_set(void)
{
    uint32 sum[3];
    uint32 *save;
    uint32 i;
    uint32 w;

    save        = MEM_SAVE_WORDS;
    save[0x5C]  = (rand() << 16) | rand();
    save[0x6C]  = (rand() << 16) | rand();
    save[0x7C]  = (rand() << 16) | rand();
    save[0xDC]  = (rand() << 16) | rand();
    save[0x74C] = (rand() << 16) | rand();
    save[0x7B8] = (rand() << 16) | rand();
    MEM_SUM_BLOCK(0, 0x5C);
    save[0x5D] = save[0x5C] + sum[0];
    save[0x5E] = (save[0x5C] ^ 0xE1E1E1E1) + sum[1];
    save[0x5F] = (save[0x5C] ^ 0x57575757) + sum[2];
    MEM_SUM_BLOCK(0x60, 0x6C);
    save[0x6D] = ~save[0x6C] + sum[0];
    save[0x6E] = (save[0x6C] ^ 0x33333333) + sum[1];
    save[0x6F] = (save[0x6C] ^ 0xCCCCCCCC) + sum[2];
    MEM_SUM_BLOCK(0x70, 0x7C);
    save[0x7D] = (save[0x7C] ^ 0x69696969) + sum[0];
    save[0x7E] = (save[0x7C] ^ 0x2B2B2B2B) + sum[1];
    save[0x7F] = (save[0x7C] ^ 0xB8B8B8B8) + sum[2];
    MEM_SUM_BLOCK(0x80, 0xDC);
    save[0xDD] = save[0xDC] + sum[0];
    save[0xDE] = (save[0xDC] ^ 0x1E1E1E1E) + sum[1];
    save[0xDF] = (save[0xDC] ^ 0x75757575) + sum[2];
    MEM_SUM_BLOCK(0xE0, 0x74C);
    save[0x74D] = ~save[0x74C] + sum[0];
    save[0x74E] = (save[0x74C] ^ 0x33333333) + sum[1];
    save[0x74F] = (save[0x74C] ^ 0xCCCCCCCC) + sum[2];
    MEM_SUM_BLOCK(0x750, 0x7B8);
    save[0x7B9] = (save[0x7B8] ^ 0x96969696) + sum[0];
    save[0x7BA] = (save[0x7B8] ^ 0xB2B2B2B2) + sum[1];
    save[0x7BB] = (save[0x7B8] ^ 0x8B8B8B8B) + sum[2];
    save[0x7BD] = ((save[0x5D] + save[0x6D]) ^ save[0x5C]) +
                  ((save[0x7D] + save[0xDD]) ^ save[0x7C]) +
                  ((save[0x74D] + save[0x7B9]) ^ save[0x74C]);
    save[0x7BE] = ((save[0x5E] + save[0x6E]) ^ save[0x6C]) +
                  ((save[0x7E] + save[0xDE]) ^ save[0xDC]) +
                  ((save[0x74E] + save[0x7BA]) ^ save[0x7B8]);
    save[0x7BF] = ((save[0x5F] + save[0x6F]) ^ save[0x5C]) +
                  ((save[0x7F] + save[0xDF]) ^ save[0x6C]) +
                  ((save[0x74F] + save[0x7BB]) ^ save[0x7C]);
    save[0x7BC] = ~save[0x7BD] + (save[0x7BE] ^ 0xAAAAAAAA) + (save[0x7BF] ^ 0x55555555);
}

// Offsets via MEM_GWB because the local Game_work view does not name every byte
void Game_work_load(void)
{
    *(uint32 *)((uint8 *)&Game_work + 0x10) = D_800B5ED8;
    *(uint32 *)((uint8 *)&Game_work + 0x14) = Save_clear_time;
    *(uint16 *)((uint8 *)&Game_work + 0x18) = Save_clear_count;
    *(uint16 *)((uint8 *)&Game_work + 0x1A) = Save_fast_clear;
    Game_work.play_time                     = Save_play_time;
    Game_work.words_1c[0]                   = Save_money;
    Game_work.words_1c[1]                   = D_800B5F38;
    Game_work.words_1c[2]                   = D_800B5F3C;
    Game_work.words_1c[3]                   = Save_repair_paid_0;
    Game_work.words_1c[4]                   = Save_repair_paid_1;
    Game_work.words_1c[5]                   = Save_repair_paid_2;
    Game_work.words_1c[6]                   = Save_repair_paid_3;
    Game_work.words_1c[7]                   = Save_repair_paid_4;
    Game_work.words_1c[8]                   = Save_repair_paid_5;
    Game_work.halves_40[0]                  = D_800B7AC8;
    Game_work.halves_40[1]                  = D_800B7ACA;
    Game_work.halves_40[2]                  = D_800B7ACC;
    Game_work.halves_40[3]                  = D_800B7ACE;
    Game_work.halves_40[4]                  = D_800B7AD0;
    Game_work.halves_40[5]                  = D_800B7AD2;
    Game_work.word_4c                       = D_800B5F40;
    Room_entry_stage                        = Save_stage_no;
    MEM_GWB(0x50)                           = Save_stage_no;
    Room_entry_room                         = Save_area_no;
    MEM_GWB(0x51)                           = Save_area_no;
    MEM_GWB(0x52)                           = Save_sce_no;
    MEM_GWB(0x53)                           = Save_sce_next;
    Game_work.light                         = Save_light;
    MEM_GWB(0x78)                           = Save_support_on;
    MEM_GWB(0x79)                           = Save_support_stage;
    MEM_GWB(0x7A)                           = Save_support_room;
    MEM_GWB(0x7B)                           = D_800B5FB7;
    Game_work.flags_7c                      = Save_life_stock;
    Game_work.flags_7d                      = Save_life_stock_max;
    Game_work.room_loads                    = Save_room_loads;
    Game_work.repair_state                  = Save_repair_state;
    *(uint16 *)((uint8 *)&Game_work + 0x64) = 0;
    if (MEM_GWB(0x66) >= 0x18)
    {
        MEM_GWB(0x66) = 0;
    }
    if (MEM_GWB(0x67) >= 6)
    {
        MEM_GWB(0x67) = 0;
    }
    Room_entry_dest_x  = Save_pl_position;
    Room_entry_fade_in = 2;
    Room_entry_flags   = 0;
    MEM_GWB(0x54)      = Save_key_type;
    MEM_GWB(0x55)      = Save_view_type;
    MEM_GWB(0x56)      = Save_lock_off;
    MEM_GWB(0x58)      = Save_sound_mono;
    MEM_GWB(0x59)      = Save_automap_off;
    MEM_GWB(0x5A)      = Save_skip_on;
    MEM_GWB(0x5B)      = Save_difficulty;
    Room_entry_rot     = Save_pl_rot;
}

sint32 save_image_sum_check(void)
{
    uint32 sum[3];
    uint32 *save;
    uint32 i;
    uint32 w;

    save = MEM_SAVE_WORDS;
    MEM_SUM_BLOCK(0, 0x5C);
    if (save[0x5D] != save[0x5C] + sum[0])
    {
        return 3;
    }
    if (save[0x5E] != (save[0x5C] ^ 0xE1E1E1E1) + sum[1])
    {
        return 3;
    }
    if (save[0x5F] != (save[0x5C] ^ 0x57575757) + sum[2])
    {
        return 3;
    }
    MEM_SUM_BLOCK(0x60, 0x6C);
    if (save[0x6D] != ~save[0x6C] + sum[0])
    {
        return 3;
    }
    if (save[0x6E] != (save[0x6C] ^ 0x33333333) + sum[1])
    {
        return 3;
    }
    if (save[0x6F] != (save[0x6C] ^ 0xCCCCCCCC) + sum[2])
    {
        return 3;
    }
    MEM_SUM_BLOCK(0x70, 0x7C);
    if (save[0x7D] != (save[0x7C] ^ 0x69696969) + sum[0])
    {
        return 3;
    }
    if (save[0x7E] != (save[0x7C] ^ 0x2B2B2B2B) + sum[1])
    {
        return 3;
    }
    if (save[0x7F] != (save[0x7C] ^ 0xB8B8B8B8) + sum[2])
    {
        return 3;
    }
    MEM_SUM_BLOCK(0x80, 0xDC);
    if (save[0xDD] != save[0xDC] + sum[0])
    {
        return 3;
    }
    if (save[0xDE] != (save[0xDC] ^ 0x1E1E1E1E) + sum[1])
    {
        return 3;
    }
    if (save[0xDF] != (save[0xDC] ^ 0x75757575) + sum[2])
    {
        return 3;
    }
    MEM_SUM_BLOCK(0xE0, 0x74C);
    if (save[0x74D] != ~save[0x74C] + sum[0])
    {
        return 3;
    }
    if (save[0x74E] != (save[0x74C] ^ 0x33333333) + sum[1])
    {
        return 3;
    }
    if (save[0x74F] != (save[0x74C] ^ 0xCCCCCCCC) + sum[2])
    {
        return 3;
    }
    MEM_SUM_BLOCK(0x750, 0x7B8);
    if (save[0x7B9] != (save[0x7B8] ^ 0x96969696) + sum[0])
    {
        return 3;
    }
    if (save[0x7BA] != (save[0x7B8] ^ 0xB2B2B2B2) + sum[1])
    {
        return 3;
    }
    if (save[0x7BB] != (save[0x7B8] ^ 0x8B8B8B8B) + sum[2])
    {
        return 3;
    }
    if (save[0x7BD] != ((save[0x5D] + save[0x6D]) ^ save[0x5C]) +
                           ((save[0x7D] + save[0xDD]) ^ save[0x7C]) +
                           ((save[0x74D] + save[0x7B9]) ^ save[0x74C]))
    {
        return 3;
    }
    if (save[0x7BE] != ((save[0x5E] + save[0x6E]) ^ save[0x6C]) +
                           ((save[0x7E] + save[0xDE]) ^ save[0xDC]) +
                           ((save[0x74E] + save[0x7BA]) ^ save[0x7B8]))
    {
        return 3;
    }
    if (save[0x7BF] != ((save[0x5F] + save[0x6F]) ^ save[0x5C]) +
                           ((save[0x7F] + save[0xDF]) ^ save[0x6C]) +
                           ((save[0x74F] + save[0x7BB]) ^ save[0x7C]))
    {
        return 3;
    }
    if (save[0x7BC] != ~save[0x7BD] + (save[0x7BE] ^ 0xAAAAAAAA) + (save[0x7BF] ^ 0x55555555))
    {
        return 3;
    }
    return 0;
}

void Game_work_new(void)
{
    sint32 flags;
    ROOM_ENTRY *ep;

    flags                   = Game_work.flags_82;
    ep                      = &Room_entry;
    Game_work.light         = 0x80;
    Game_work.warp_stage_no = -1;
    Game_work.warp_area_no  = -1;
    Game_work.flag_5a       = 1;
    Game_work.play_time     = 0;
    Game_work.words_1c[0]   = 0;
    Game_work.words_1c[1]   = 0;
    Game_work.words_1c[2]   = 0;
    Game_work.words_1c[3]   = 0;
    Game_work.words_1c[4]   = 0;
    Game_work.words_1c[5]   = 0;
    Game_work.words_1c[6]   = 0;
    Game_work.words_1c[7]   = 0;
    Game_work.words_1c[8]   = 0;
    Game_work.halves_40[0]  = 0;
    Game_work.halves_40[1]  = 0;
    Game_work.halves_40[2]  = 0;
    Game_work.halves_40[3]  = 0;
    Game_work.halves_40[4]  = 0;
    Game_work.halves_40[5]  = 0;
    Game_work.word_4c       = 0;
    Game_work.warp_flag     = 0;
    Game_work.flags_7b      = 0;
    Game_work.flags_7c      = 0;
    Game_work.flags_7d      = 0;
    Game_work.room_loads    = 0;
    Game_work.repair_state  = 0;
    if (flags & 0x80)
    {
        Room_entry_fade_in = 0xFF;
    }
    else if (Game_work.value_50 != 0)
    {
        Room_entry_fade_in = 2;
    }
    else
    {
        Room_entry_fade_in = 0xFF;
    }
    ep->flags15 = 1;
}

void Card_screen_init(void)
{
    Card_work                  = 0;
    *(uint32 *)&Card_work_mode = 0;
}

// Returns the screen handler's result (1 once the screen is done): the in-game save screen
// (game.c, r3_sup) adds it to its routine.
sint32 Card_screen_exec(sint16 arg)
{
    Card_work_save   = arg;
    Card_work_pad[1] = Joy1.pressed;
    Card_work_pad[0] = Joy1.held;
    return Card_screen_tbl[Card_work_mode]((MEM_WORK *)&Card_work);
}

sint32 Card_screen_start(MEM_WORK *wp)
{
    sint32 r;

    wp->value_0 = 1;
    if (wp->arg_2 == 0)
    {
        wp->mode_4             = 2;
        wp->sub_5              = 0;
        *(uint16 *)&wp->step_6 = 0;
        card_slots_init();
        r = Card_screen_load(wp);
    }
    else
    {
        wp->mode_4             = 1;
        wp->sub_5              = 0;
        *(uint16 *)&wp->step_6 = 0;
        card_slots_init();
        r = Card_screen_save(wp);
    }
    return r;
}

sint32 Card_screen_save(MEM_WORK *wp)
{
    Card_sub_tbl[wp->sub_5](wp);
    return 0;
}

// Same code as Card_screen_save.
sint32 Card_screen_load(MEM_WORK *wp)
{
    Card_sub_tbl[wp->sub_5](wp);
    return 0;
}

sint32 Card_screen_end(MEM_WORK *wp)
{
    wp->value_0            = 0;
    *(uint32 *)&wp->mode_4 = 0;
    wp->mode_4             = 0;
    return 1;
}

// A sint16 choice gives retail's two copies of Moji_flag & 0xFF (one for the switch, one for
// the Card_port store); uint8 gives one, sint32 none.
sint32 Card_port_select(MEM_WORK *wp)
{
    sint16 choice;

    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
                MojiTaskExec(1, Card_mes_save_port, -1);
                MojiTaskExec(2, Card_mes_save_port_sel, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
                MojiTaskExec(1, Card_mes_load_port, -1);
                MojiTaskExec(2, Card_mes_load_port_sel, -1);
            }
            wp->step_6++;
            // fall through
        case 1:
            if (Moji_flag & 0x40000000)
            {
                choice = Moji_flag & 0xFF;
                switch (choice)
                {
                    case 0:
                    case 1:
                        wp->sub_5              = 1;
                        *(uint16 *)&wp->step_6 = 0;
                        Card_port              = choice;
                        break;
                    case 2:
                        wp->mode_4 = 3;
                        break;
                }
            }
            break;
    }
    return 1;
}

sint32 Card_files_read(MEM_WORK *wp)
{
    MEM_SLOT *slot;
    sint16 i;
    sint16 j;
    sint16 ok;
    sint16 blank;

    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
            }
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            MojiTaskExec(2, Card_mes_checking, -1);
            wp->timer_0c = 0xF;
            wp->step_6++;
            card_slots_init();
            break;
        case 1:
            if (--wp->timer_0c != 0)
            {
                break;
            }
            blank = 0;
            ok    = 0;
            for (i = 0; i < 5; i++)
            {
                slot = &Card_slot_tbl[i];
                switch ((sint16)card_file_read(Card_port, Card_file_name_tbl[i], slot, 0x180))
                {
                    case -1:
                        slot->status_109 = 1;
                        ok++;
                        break;
                    case 0:
                        for (j = 0; j < 13; j++)
                        {
                            Card_label_place_tbl[i][j] = Stage_name_tbl[slot->index_100][j];
                        }
                        for (j = 0; j < 8; j++)
                        {
                            Card_label_time_tbl[i][j] = slot->time_text_101[j];
                        }
                        slot->status_109 = 0;
                        break;
                    case 1:
                        wp->sub_5              = 2;
                        *(uint16 *)&wp->step_6 = 0;
                        return 0;
                    case 2:
                        if (++blank == 5)
                        {
                            wp->sub_5              = 3;
                            *(uint16 *)&wp->step_6 = 0;
                            return 0;
                        }
                        for (j = 0; j < 13; j++)
                        {
                            Card_label_place_tbl[i][j] = Card_label_no_data[j];
                        }
                        for (j = 0; j < 8; j++)
                        {
                            Card_label_time_tbl[i][j] =
                                slot->time_text_101[j] = Card_label_no_time[j];
                        }
                        slot->status_109 = 2;
                        slot->index_100  = 0;
                        break;
                    default:
                        for (j = 0; j < 13; j++)
                        {
                            Card_label_place_tbl[i][j] = Card_label_bad_data[j];
                        }
                        for (j = 0; j < 8; j++)
                        {
                            Card_label_time_tbl[i][j] =
                                slot->time_text_101[j] = Card_label_no_time[j];
                        }
                        wp->step_7       = 1;
                        slot->status_109 = 3;
                        break;
                    case 4:
                        wp->sub_5              = 4;
                        *(uint16 *)&wp->step_6 = 0;
                        return 0;
                }
            }
            if (wp->mode_4 == 2 && ok == 5)
            {
                wp->sub_5              = 6;
                *(uint16 *)&wp->step_6 = 0;
                return 0;
            }
            wp->step_6++;
            break;
        case 2:
            if (wp->step_7 != 0)
            {
                MojiTaskExec(2, Card_mes_bad_data, -1);
                wp->step_6++;
                break;
            }
            wp->sub_5              = 5;
            *(uint16 *)&wp->step_6 = 0;
            break;
        case 3:
            if (Moji_flag & 0x80000)
            {
                wp->sub_5              = 5;
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
    }
    return 1;
}

// Card_sub_tbl[2]: no memory card in the port (card_check timeout); shows the message,
// then back to the port select.
sint32 Card_no_card(MEM_WORK *wp)
{
    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
            }
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            MojiTaskExec(2, Card_mes_no_card, -1);
            wp->step_6++;
            break;
        case 1:
            if (Moji_flag & 0x80000)
            {
                wp->sub_5              = 0;
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
    }
    return 1;
}

// Card_sub_tbl[3]: none of the five save files exists and the card has no free blocks
// for one; shows the message, then back to the port select.
sint32 Card_full(MEM_WORK *wp)
{
    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
                MojiTaskExec(2, Card_mes_save_full, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
                MojiTaskExec(2, Card_mes_load_full, -1);
            }
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            wp->step_6++;
            break;
        case 1:
            if (Moji_flag & 0x80000)
            {
                wp->sub_5              = 0;
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
    }
    return 1;
}

sint32 Card_format_ask(MEM_WORK *wp)
{
    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
                MojiTaskExec(2, Card_mes_format_ask, -1);
                wp->step_6++;
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
                MojiTaskExec(2, Card_mes_unformatted, -1);
                wp->step_6 = 5;
            }
            wp->timer_10 = 0x1E;
            break;
        case 1:
            if (Moji_flag & 0x40000000)
            {
                card_format_choice = Moji_flag & 0xFF;
                if (card_format_choice != 0)
                {
                    wp->sub_5              = 0;
                    *(uint16 *)&wp->step_6 = 0;
                    break;
                }
                MojiTaskExec(2, Card_mes_formatting, -1);
                wp->timer_0c = 0xF;
                wp->step_6++;
            }
            else if (wp->timer_10 != 0)
            {
                wp->timer_10--;
            }
            else
            {
                wp->timer_10 = 0x1E;
                if (card_info_get(Card_port) == 0)
                {
                    wp->sub_5              = 2;
                    *(uint16 *)&wp->step_6 = 0;
                }
            }
            break;
        case 2:
            if (--wp->timer_0c == 0)
            {
                wp->step_6 += 2 + card_format(Card_port);
            }
            break;
        case 3:
            MojiTaskExec(2, Card_mes_format_error, -1);
            wp->step_6 += 2;
            break;
        case 4:
            MojiTaskExec(2, Card_mes_format_ok, -1);
            wp->step_6++;
            break;
        case 5:
            if (Moji_flag & 0x80000)
            {
                if (wp->mode_4 == 1)
                {
                    wp->sub_5 = 1;
                }
                else
                {
                    wp->sub_5 = 0;
                }
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
    }
    return 1;
}

// Card_sub_tbl[5]: picks one of the five save files, confirms, then writes it (save) or
// reads it (load); card errors go to the matching message state.
sint32 Card_file_select(MEM_WORK *wp)
{
    MEM_SLOT *slot;
    sint16 j;
    sint16 r;

    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
            }
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            MojiTaskExec(2, Card_mes_file_list, -1);
            wp->timer_10 = 0x1E;
            wp->step_6++;
            break;
        case 1:
            if (Moji_flag & 0x60000000)
            {
                Card_file_no = Moji_flag;
                if ((Moji_flag & 0xFF) == 5)
                {
                    wp->sub_5              = 0;
                    *(uint16 *)&wp->step_6 = 0;
                    Sound_call(0x83, 1, 0);
                    break;
                }
                slot = &Card_slot_tbl[Moji_flag & 0xFF];
                if ((wp->mode_4 == 2 && slot->status_109 == 0) ||
                    (wp->mode_4 == 1 && slot->status_109 < 3))
                {
                    for (j = 0; j < 13; j++)
                    {
                        Card_label_place_tbl[5][j] = Stage_name_tbl[slot->index_100][j];
                    }
                    for (j = 0; j < 8; j++)
                    {
                        Card_label_time_tbl[5][j] = slot->time_text_101[j];
                    }
                    Card_label_place_tbl[5][-2] = Card_file_no_tbl[Card_file_no];
                    MojiTaskExec(2, Card_mes_file, -1);
                    if (wp->mode_4 == 1)
                    {
                        MojiTaskExec(3, Card_mes_save_ask, -1);
                    }
                    else
                    {
                        MojiTaskExec(3, Card_mes_load_ask, -1);
                    }
                    wp->step_6++;
                    Sound_call(0x82, 1, 0);
                }
                else
                {
                    Sound_call(0x83, 1, 0);
                    return 1;
                }
            }
            else if (wp->timer_10 != 0)
            {
                wp->timer_10--;
            }
            else
            {
                wp->timer_10 = 0x1E;
                if (card_info_get(Card_port) == 0)
                {
                    wp->sub_5              = 2;
                    *(uint16 *)&wp->step_6 = 0;
                }
            }
            break;
        case 2:
            if (Moji_flag & 0x40000000)
            {
                if (Moji_flag & 0xFF)
                {
                    wp->sub_5              = 5;
                    *(uint16 *)&wp->step_6 = 0;
                }
                else
                {
                    if (wp->mode_4 == 1)
                    {
                        MojiTaskExec(3, Card_mes_saving, -1);
                        wp->step_6++;
                    }
                    else
                    {
                        MojiTaskExec(3, Card_mes_loading, -1);
                        wp->step_6 = 10;
                    }
                    wp->timer_0c = 0xF;
                }
            }
            else if (wp->timer_10 != 0)
            {
                wp->timer_10--;
            }
            else
            {
                wp->timer_10 = 0x1E;
                if (card_info_get(Card_port) == 0)
                {
                    wp->sub_5              = 2;
                    *(uint16 *)&wp->step_6 = 0;
                }
            }
            break;
        case 3:
            if (--wp->timer_0c != 0)
            {
                break;
            }
            save_image_make();
            save_image_sum_set();
            slot = &MEM_SAVE;
            switch ((sint16)card_file_write(Card_port, Card_file_name_tbl[Card_file_no], slot,
                                            0x1F00))
            {
                case 0:
                    for (j = 0; j < 13; j++)
                    {
                        Card_label_place_tbl[5][j] = Stage_name_tbl[slot->index_100][j];
                    }
                    for (j = 0; j < 8; j++)
                    {
                        Card_label_time_tbl[5][j] = slot->time_text_101[j];
                    }
                    wp->step_6++;
                    MojiTaskExec(3, Card_mes_save_ok, -1);
                    break;
                case 1:
                    wp->sub_5              = 2;
                    *(uint16 *)&wp->step_6 = 0;
                    return 0;
                case 2:
                    wp->sub_5              = 3;
                    *(uint16 *)&wp->step_6 = 0;
                    return 0;
                case 4:
                    wp->sub_5              = 4;
                    *(uint16 *)&wp->step_6 = 0;
                    return 0;
                case -1:
                default:
                    MojiTaskExec(3, Card_mes_save_error, -1);
                    wp->step_6++;
                    break;
            }
            break;
        case 4:
            if (Moji_flag & 0x80000)
            {
                wp->sub_5              = 0;
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
        case 10:
            if (--wp->timer_0c != 0)
            {
                break;
            }
            r = card_file_read(Card_port, Card_file_name_tbl[Card_file_no], &MEM_SAVE, 0x1F00);
            if (r == 0)
            {
                r = save_image_sum_check();
            }
            switch (r)
            {
                case 0:
                    wp->step_6++;
                    MojiTaskExec(3, Card_mes_load_ok, -1);
                    break;
                case 1:
                    wp->sub_5              = 2;
                    *(uint16 *)&wp->step_6 = 0;
                    return 0;
                case -1:
                case 2:
                default:
                    MojiTaskExec(3, Card_mes_load_error, -1);
                    wp->step_6 = 4;
                    break;
                case 4:
                    wp->sub_5              = 4;
                    *(uint16 *)&wp->step_6 = 0;
                    return 0;
            }
            break;
        case 11:
            if (Moji_flag & 0x80000000)
            {
                wp->mode_4 = 3;
                Game_work.flags_82 |= 1;
            }
            break;
    }
    return 1;
}

// Card_sub_tbl[6]: loading, and none of the five save files exists; shows the message,
// then back to the port select.
sint32 Card_no_data(MEM_WORK *wp)
{
    switch (wp->step_6)
    {
        case 0:
            MojiTaskKill();
            if (wp->mode_4 == 1)
            {
                MojiTaskExec(0, Card_mes_save_title, -1);
            }
            else
            {
                MojiTaskExec(0, Card_mes_load_title, -1);
            }
            MojiTaskExec(1, Card_mes_port_tbl[Card_port], -1);
            MojiTaskExec(2, Card_mes_no_data, -1);
            wp->step_6++;
            break;
        case 1:
            if (Moji_flag & 0x80000)
            {
                wp->sub_5              = 0;
                *(uint16 *)&wp->step_6 = 0;
            }
            break;
    }
    return 1;
}

void card_slots_init(void)
{
    sint32 i;
    sint32 j;
    MEM_SLOT *slot;
    uint8 *dst;
    uint8 *sp;
    uint8 v;

    for (i = 0; i < 5; i++)
    {
        slot = &Card_slot_tbl[i];
        card_header_set((uint8 *)slot, Card_title);
        slot->status_109 = 0;
        slot->index_100  = 0;
        for (j = 0; j < 13; j++)
        {
            Card_label_place_tbl[i][j] = Stage_name_tbl[slot->index_100][j];
        }
        j = 0;
        do
        {
            sp  = (uint8 *)slot + j;
            v   = Card_label_no_time[j];
            dst = Card_label_time_tbl[i] + j;
            j++;
            sp[0x101] = v;
            *dst      = v;
        } while (j < 8);
        Card_label_place_tbl[i][-2] = Card_file_no_tbl[i];
    }
}

// (the function compiles longer: retail shares the timer/30/60 quotients across digits)
void Play_time_label_set(void)
{
    uint32 sec;
    uint32 min;
    uint32 hour;
    uint32 digit;

    sec                   = Game_work.play_time / 30;
    min                   = sec / 60;
    digit                 = sec % 10;
    Play_time_sec_1       = Moji_digit_tbl[digit];
    Play_time_num_sec_1   = digit;
    digit                 = (sec % 60) / 10;
    Play_time_sec_10      = Moji_digit_tbl[digit];
    Play_time_num_sec_10  = digit;
    hour                  = min / 60;
    digit                 = min % 10;
    Play_time_min_1       = Moji_digit_tbl[digit];
    Play_time_num_min_1   = digit;
    digit                 = (min % 60) / 10;
    Play_time_min_10      = Moji_digit_tbl[digit];
    Play_time_num_min_10  = digit;
    digit                 = hour % 10;
    Play_time_hour_1      = Moji_digit_tbl[digit];
    Play_time_num_hour_1  = digit;
    digit                 = (hour % 100) / 10;
    Play_time_label       = Moji_digit_tbl[digit];
    Play_time_num_hour_10 = digit;
}

void Clear_time_label_set(void)
{
    uint32 sec;
    uint32 min;
    uint32 hour;
    uint32 digit;

    sec               = Game_work.timer_14 / 30;
    min               = sec / 60;
    digit             = sec % 10;
    Clear_time_sec_1  = Moji_digit_tbl[digit];
    digit             = (sec % 60) / 10;
    Clear_time_sec_10 = Moji_digit_tbl[digit];
    hour              = min / 60;
    digit             = min % 10;
    Clear_time_min_1  = Moji_digit_tbl[digit];
    digit             = (min % 60) / 10;
    Clear_time_min_10 = Moji_digit_tbl[digit];
    digit             = hour % 10;
    Clear_time_hour_1 = Moji_digit_tbl[digit];
    digit             = (hour % 100) / 10;
    Clear_time_label  = Moji_digit_tbl[digit];
}

void save_title_set(void)
{
    Card_title_no[0] = Sjis_digit_tbl[Card_file_no + 1];
    Card_title_no[9] = Sjis_digit_tbl[(uint8)Play_time_num_sec_1];
    Card_title_no[8] = Sjis_digit_tbl[(uint8)Play_time_num_sec_10];
    Card_title_no[6] = Sjis_digit_tbl[(uint8)Play_time_num_min_1];
    Card_title_no[5] = Sjis_digit_tbl[(uint8)Play_time_num_min_10];
    Card_title_no[3] = Sjis_digit_tbl[(uint8)Play_time_num_hour_1];
    Card_title_no[2] = Sjis_digit_tbl[(uint8)Play_time_num_hour_10];
}

void Sce_flag_580_init(void)
{
    Sce_flag_580 = 0x3F00;
    Sce_flag_5A0 = 0x18;
    Sce_flag_5C0 = 0x80;
    Sce_flag_5E0 = 0;
}

void Sce_flag_4C0_on(void)
{
    Sce_flag_on(0x4C0);
}

void Records_init(sint32 load)
{
    sint32 i;

    if (load == 0)
    {
        for (i = 0; i < 9; i++)
        {
            Game_work.ranking[i].score         = Ranking_race_time_tbl[i];
            MEM_WORDS(Game_work.ranking[i])[1] = MEM_WORDS(Ranking_race_name_tbl[i])[0];
            MEM_WORDS(Game_work.ranking[i])[2] = MEM_WORDS(Ranking_race_name_tbl[i])[1];
            Game_work.ranking[i].value_c       = 0;
        }
        for (i = 0; i < 3; i++)
        {
            Game_work.ranking[i + 9].score          = Ranking_shooting_score_tbl[i];
            Game_work.ranking[i + 12].score         = Ranking_rock_time_tbl[i];
            MEM_WORDS(Game_work.ranking[i + 9])[1]  = MEM_WORDS(Ranking_game_name_tbl[i])[0];
            MEM_WORDS(Game_work.ranking[i + 9])[2]  = MEM_WORDS(Ranking_game_name_tbl[i])[1];
            MEM_WORDS(Game_work.ranking[i + 12])[1] = MEM_WORDS(Ranking_game_name_tbl[i + 3])[0];
            MEM_WORDS(Game_work.ranking[i + 12])[2] = MEM_WORDS(Ranking_game_name_tbl[i + 3])[1];
            Game_work.ranking[i + 9].value_c        = 0;
            Game_work.ranking[i + 12].value_c       = 0;
        }
    }
    else
    {
        Mem_copy_blocks16(Save_ranking_tbl, Game_work.ranking, 15);
    }
}
