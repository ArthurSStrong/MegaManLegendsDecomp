#include "common.h"
#include "code_8001786c.h"

void clut_dirty_copy(void)
{
    sint32 i;

    for (i = 0; i < 32; i++)
    {
        if (Clut_buf_dirty & 1)
        {
            Mem_copy_blocks16(&Clut_buf[i * 0x100], &Clut_buf[0x2000 + i * 0x100], 0x20);
        }
        Clut_buf_dirty >>= 1;
    }
}

// Uploads the working CLUT buffer (32 rows of 256 colours) to VRAM rows 240-255, both halves;
// once per frame from the main loop.
void Clut_buf_upload(void)
{
    LoadImage(&Clut_buf_rect_0, (u_long *)Clut_buf_work);
    LoadImage(&Clut_buf_rect_1, (u_long *)&Clut_buf_work[0x1000]);
}

// Sets the semi-transparency bit on every non-zero colour of the CLUT buffer, and makes
// 0x8000 (black with the bit) fully transparent; after a room load.
void Clut_buf_stp_set(void)
{
    sint32 i;
    uint16 *pixel;
    uint16 color;
    uint32 transparent;

    i           = 0x2000;
    transparent = 0x8000;
    pixel       = Clut_buf_work;
    for (; i < 0x4000; i++, pixel++)
    {
        color = *pixel;
        if (color != 0)
        {
            if (color == transparent)
            {
                *pixel = 0;
            }
            else
            {
                *pixel = color | 0x8000;
            }
        }
    }
}

void Clut_rows_save(void)
{
    Mem_copy_blocks(Clut_buf, Clut_rows_save_buf, 8);
    Mem_copy_blocks(Clut_buf + 0x80, Clut_rows_save_buf + 0x100, 8);
    Mem_copy_blocks(Clut_buf + 0x980, Clut_rows_save_buf + 0x200, 8);
}

void Clut_light_apply(void)
{
    uint32 i, j;
    sint32 r, g, b;
    uint32 color;
    uint32 stp;
    sint32 timer;

    timer = Game_work.light;
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 128;)
        {
            color = D_8008F168[(Clut_light_row_tbl[i].value << 8) +
                               (j + Clut_light_x_tbl[i].value)];
            r     = color & 31;
            g     = (color >> 5) & 31;
            b     = (color >> 10) & 31;
            stp   = color & 0x8000;
            if ((uint32)timer < 65)
            {
                if ((uint32)timer >= 33)
                {
                    r -= 8;
                    g -= 8;
                    b -= 8;
                }
                else
                {
                    r -= 18;
                    g -= 18;
                    b -= 18;
                }
                if (r < 0)
                {
                    r = 0;
                }
                if (g < 0)
                {
                    g = 0;
                }
                if (b < 0)
                {
                    b = 0;
                }
                color = stp | (b << 10) | (g << 5) | r;
            }
            D_8008F168[0x2000 + (j++ + Clut_light_x_tbl[i].value) +
                       (Clut_light_row_tbl[i].value << 8)] = color;
        }
    }
}

// The colour goes through setRGB0. Its (&tile[i])->field stores build the address as
// pointer arithmetic: combine folds those address pseudos away but leaves their reference
// counts, so each gets an unused 8-byte stack slot (retail's 24-byte leaf frame), and the
// changed RTL gives retail's index/mask register order.
void Fade_draw(void)
{
    if (CODE178_FADE_WORK.enabled != 0)
    {
        setRGB0(&Fade_tile[CODE800133D8_DISPLAY_INDEX], CODE178_FADE_WORK.value,
                CODE178_FADE_WORK.value, CODE178_FADE_WORK.value);
        addPrim(&Disp_env_ptr->tag74, &Fade_tile[CODE800133D8_DISPLAY_INDEX]);
        addPrim(&Disp_env_ptr->tag74, &Fade_tile_mode[CODE800133D8_DISPLAY_INDEX]);
    }
}

// Each case is written out in full (retail's shared tails come from cross-jumping), and the
// fade fields go through CODE178_FADE_WORK so the table reads stay after the stores. The tile
// loop is written like Main_init's (main.c), which keeps the pointer unbiased.
void Fade_start(sint32 arg)
{
    uint32 i;
    CODE178_TILE *tile;

    if (Fade_busy == 0)
    {
        switch (arg)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 8:
            case 9:
            case 10:
            case 11:
                CODE178_FADE_WORK.routine_0 = 0;
                CODE178_FADE_WORK.terminate = Fade_busy_tbl[arg >> 3];
                CODE178_FADE_WORK.step      = Fade_step_tbl[arg & 3];
                break;
            case 5:
            case 6:
            case 7:
            case 13:
            case 14:
            case 15:
                CODE178_FADE_WORK.routine_0 = 1;
                CODE178_FADE_WORK.terminate = Fade_busy_tbl[arg >> 3];
                CODE178_FADE_WORK.step      = Fade_step_tbl[arg & 3];
                break;
            case 16:
            case 17:
            case 18:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_3           = arg - 16;
                CODE178_FADE_WORK.routine_1           = 0;
                CODE178_FADE_WORK.routine_2           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            case 19:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 1;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            case 20:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 2;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            case 21:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 3;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            case 22:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 4;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            case 23:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 5;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
            default:
                CODE178_FADE_WORK.routine_0           = 2;
                CODE178_FADE_WORK.routine_1           = 0;
                CODE178_FADE_WORK.routine_2           = 0;
                CODE178_FADE_WORK.routine_3           = 0;
                *(uint32 *)&CODE178_FADE_WORK.flags04 = 0;
                Fade_busy                             = -1;
                break;
        }
        for (i = 0; i < 2; i++)
        {
            setlen(&Fade_tile[i], 3);
            setcode(&Fade_tile[i], 0x62);
            tile    = &Fade_tile[i];
            tile->w = 320;
            tile->x = 0;
            tile->y = 0;
            tile->h = 240;
            SetDrawMode(&Fade_tile_mode[i], 0, 0,
                        GetTPage(2, 2 - (CODE178_FADE_WORK.routine_0 & 1), 0, 0), NULL);
        }
        Thread_open(2, fade_thread);
    }
}

void fade_thread(void)
{
    Fade_task_tbl[Fade_work]();
}

void Fade_color_task(void)
{
    CODE178_FADE *wp;

    wp = (CODE178_FADE *)&Fade_work;
    if (Fade_busy > 0)
    {
        Fade_routine_1 = 0;
        Fade_level     = 255;
    }
    else
    {
        Fade_routine_1 = 1;
        Fade_level     = 0;
    }
    wp->flags04 = 0;
    wp->enabled = 1;
    while (1)
    {
        switch (wp->routine_1)
        {
            case 0:
                if ((wp->value -= wp->step) <= 0)
                {
                    wp->value     = 0;
                    wp->routine_1 = 2;
                    wp->step      = GAME_SCRATCH_MODE;
                }
                break;
            case 1:
                if ((wp->value += wp->step) >= 256)
                {
                    wp->value     = 255;
                    wp->routine_1 = 2;
                    wp->step      = GAME_SCRATCH_MODE;
                }
                break;
            case 2:
                if (wp->step == 0)
                {
                    if (wp->terminate == 1)
                    {
                        wp->enabled = 0;
                    }
                    wp->terminate = 0;
                    Thread_exit();
                }
                else
                {
                    wp->step--;
                }
                break;
        }
        Thread_wait(1);
    }
}

void Fade_effect_task(void)
{
    while (1)
    {
        Fade_effect_step_tbl[Fade_effect_seq_tbl[Fade_routine_1][Fade_routine_2]]();
        Thread_wait(1);
    }
}

void Fade_effect_freeze(void)
{
    switch (Fade_routine_3)
    {
        case 0:
            if (CODE800133D8_DISPLAY_INDEX != 0)
            {
                Disp_env[0].draw.ofs[1] = 0;
                Disp_env[0].draw.clip.y = 0;
                Disp_env[0].disp.disp.y = 0;
                Disp_env[0].draw.isbg   = 0;
                Disp_env[0].draw.dfe    = 0;
                Disp_env[1].draw.ofs[1] = 0;
                Disp_env[1].draw.clip.y = 0;
                Disp_env[1].disp.disp.y = 0;
                Disp_env[1].draw.isbg   = 0;
                Disp_env[1].draw.dfe    = 0;
                MojiTaskKill();
                Disp_ot_skip  = 1;
                Draw_stop     = 1;
                Prim_buf_mode = 1;
                Fade_routine_3++;
                screen_tile_uv_set();
            }
            break;
        case 1:
            Fade_routine_3 = 0;
            Fade_routine_2++;
            break;
    }
}

// Same code as Fade_effect_freeze.
void Fade_effect_freeze2(void)
{
    switch (Fade_routine_3)
    {
        case 0:
            if (CODE800133D8_DISPLAY_INDEX != 0)
            {
                Disp_env[0].draw.ofs[1] = 0;
                Disp_env[0].draw.clip.y = 0;
                Disp_env[0].disp.disp.y = 0;
                Disp_env[0].draw.isbg   = 0;
                Disp_env[0].draw.dfe    = 0;
                Disp_env[1].draw.ofs[1] = 0;
                Disp_env[1].draw.clip.y = 0;
                Disp_env[1].disp.disp.y = 0;
                Disp_env[1].draw.isbg   = 0;
                Disp_env[1].draw.dfe    = 0;
                MojiTaskKill();
                Disp_ot_skip  = 1;
                Draw_stop     = 1;
                Prim_buf_mode = 1;
                Fade_routine_3++;
                screen_tile_uv_set();
            }
            break;
        case 1:
            Fade_routine_3 = 0;
            Fade_routine_2++;
            break;
    }
}

void Fade_effect_unfreeze(void)
{
    switch (Fade_routine_3)
    {
        case 0:
            if (CODE800133D8_DISPLAY_INDEX == 0)
            {
                if (Draw_stop != 0)
                {
                    Draw_stop     = 0;
                    Prim_buf_mode = 0;
                }
            }
            else if (Draw_stop == 0)
            {
                Disp_env[0].draw.ofs[1] = 0;
                Disp_env[0].draw.clip.y = 0;
                Disp_env[0].disp.disp.y = 256;
                Disp_env[0].draw.isbg   = 1;
                Disp_env[0].draw.dtd    = 0;
                Disp_env[0].draw.dfe    = 1;
                Disp_env[1].draw.ofs[1] = 256;
                Disp_env[1].draw.clip.y = 256;
                Disp_env[1].disp.disp.y = 0;
                Disp_env[1].draw.isbg   = 1;
                Disp_env[1].draw.dtd    = 0;
                Disp_env[1].draw.dfe    = 1;
                Disp_ot_skip            = 0;
                Draw_stop               = 0;
                Prim_buf_mode           = 0;
                Fade_routine_3++;
            }
            break;
        case 1:
            Disp_ot_skip = 0;
            Fade_busy    = 0;
            Thread_exit();
            break;
    }
}

// Same as Fade_effect_unfreeze, but leaves Prim_buf_mode set; pairs with Fade_effect_freeze2.
void Fade_effect_unfreeze2(void)
{
    switch (Fade_routine_3)
    {
        case 0:
            if (CODE800133D8_DISPLAY_INDEX == 0)
            {
                if (Draw_stop != 0)
                {
                    Draw_stop = 0;
                }
            }
            else if (Draw_stop == 0)
            {
                Disp_env[0].draw.ofs[1] = 0;
                Disp_env[0].draw.clip.y = 0;
                Disp_env[0].disp.disp.y = 256;
                Disp_env[0].draw.isbg   = 1;
                Disp_env[0].draw.dtd    = 0;
                Disp_env[0].draw.dfe    = 1;
                Disp_env[1].draw.ofs[1] = 256;
                Disp_env[1].draw.clip.y = 256;
                Disp_env[1].disp.disp.y = 0;
                Disp_env[1].draw.isbg   = 1;
                Disp_env[1].draw.dtd    = 0;
                Disp_env[1].draw.dfe    = 1;
                Disp_ot_skip            = 0;
                Draw_stop               = 0;

                Fade_routine_3++;
            }
            break;
        case 1:
            Disp_ot_skip = 0;
            Fade_busy    = 0;
            Thread_exit();
            break;
    }
}

void Fade_effect_spin_zoom(void)
{
    POLY_FT4 *prims;
    POLY_FT4 *p;
    sint32 i;
    uint32 color;
    uint32 tpage;
    sint32 frame;
    sint32 mode;
    sint32 scale;

    Disp_ot_skip = 0;
    prims        = Screen_tile_prim[CODE800133D8_DISPLAY_INDEX];
    frame        = Fade_timer;
    mode         = Fade_routine_3;
    if ((frame & 3) == 0)
    {
        color = Fade_spin_rgb_tbl[mode][0];
    }
    else
    {
        color = Fade_spin_rgb_tbl[mode][1];
    }
    tpage = Fade_spin_tpage_tbl[mode];
    scale = frame * 200 + 256;
    if (mode == 1)
    {
        screen_grid_rotate(160, 120, 0, scale);
    }
    else
    {
        screen_grid_rotate(160, 120, frame << 5, scale);
    }
    for (i = 0; i < 10; i++)
    {
        p                 = &prims[i];
        p->tag            = 0x09000000;
        *(uint32 *)&p->r0 = color;
        p->tpage          = (p->tpage & 0x7F) | tpage;
        p->clut           = GetClut(0, 0x1F0);
        p->x0             = Screen_grid_x[CODE178_QUAD_CORNER(i, 0)].value;
        p->y0             = Screen_grid_y[CODE178_QUAD_CORNER(i, 0)].value;
        p->x1             = Screen_grid_x[CODE178_QUAD_CORNER(i, 1)].value;
        p->y1             = Screen_grid_y[CODE178_QUAD_CORNER(i, 1)].value;
        p->x2             = Screen_grid_x[CODE178_QUAD_CORNER(i, 2)].value;
        p->y2             = Screen_grid_y[CODE178_QUAD_CORNER(i, 2)].value;
        p->x3             = Screen_grid_x[CODE178_QUAD_CORNER(i, 3)].value;
        p->y3             = Screen_grid_y[CODE178_QUAD_CORNER(i, 3)].value;
        addPrim(&Disp_env_ptr->tag78, p);
    }
    if (++Fade_timer >= 64)
    {
        Fade_enable    = 1;
        Fade_work      = 0;
        Fade_routine_3 = 0;
        Fade_level     = 255;
        Fade_routine_2++;
    }
}

// Fade_effect_step_tbl[3]: a subtractive disc grows from the screen centre over 64 frames.
// CODE178_FADE_WORK keeps case 1's field order; case 0's init loop has its own primitive
// pointer, so it stays block-local.
void Fade_effect_disc_open(void)
{
    sint32 j;
    sint32 i;
    uint8 index;
    POLY_G4 *g4;
    POLY_G4 *p;
    CODE800133D8_LINK *link;

    switch (CODE178_FADE_WORK.routine_3)
    {
        case 0:
            for (i = 0; i < 32; i++)
            {
                Fade_circle_x[i].value = rcos(i << 7);
                Fade_circle_y[i].value = rsin(i << 7);
            }
            for (j = 0; j < 2; j++)
            {
                for (i = 0; i < 32; i++)
                {
                    g4                 = &Fade_shade_prim[j][i];
                    g4->tag            = 0x08000000;
                    *(uint32 *)&g4->r0 = 0x3AFFFFFF;
                    *(uint32 *)&g4->r1 = 0xFFFFFF;
                    *(uint32 *)&g4->r2 = 0;
                    *(uint32 *)&g4->r3 = 0;
                }
                SetDrawMode(&Fade_shade_mode[j], 1, 1, 0x140, NULL);
            }
            CODE178_FADE_WORK.routine_3++;
            break;
        case 1:
            Disp_ot_skip = 0;
            j            = CODE178_FADE_WORK.flags04 * 4;
            link         = Disp_env_ptr;
            for (i = 0; i < 32; i++)
            {
                index = CODE800133D8_DISPLAY_INDEX;
                p     = Fade_shade_prim[index] + i;
                p->x0 = 160;
                p->y0 = 120;
                p->x1 = 160;
                p->y1 = 120;
                p->x2 = ((Fade_circle_x[i].value * j) >> 12) + 160;
                p->y2 = ((Fade_circle_y[i].value * j) >> 12) + 120;
                p->x3 = ((Fade_circle_x[(i + 1) & 0x1F].value * j) >> 12) + 160;
                p->y3 = ((Fade_circle_y[(i + 1) & 0x1F].value * j) >> 12) + 120;
                addPrim(&link->tag78, p);
            }
            addPrim(&Disp_env_ptr->tag78, &Fade_shade_mode[index]);
            if (++CODE178_FADE_WORK.flags04 >= 64)
            {
                CODE178_FADE_WORK.enabled   = 1;
                CODE178_FADE_WORK.routine_0 = 0;
                CODE178_FADE_WORK.routine_3 = 0;
                CODE178_FADE_WORK.value     = 255;
                CODE178_FADE_WORK.routine_2++;
            }
            break;
    }
}

// Fade_effect_step_tbl[4]: iris close, a dark ring closing on the screen centre.
// CODE178_FADE_WORK fixes the timer reload order, and the cast tag plus word-view colours fix
// case 0's stores. Case 0's init loop has its own primitive pointer, and case 2 its own OT
// pointer, loaded after the counter in the for clause.
void Fade_effect_iris_close(void)
{
    sint32 i;
    sint32 j;
    sint32 outer;
    uint8 index;
    POLY_G4 *g4;
    POLY_G4 *p;
    CODE800133D8_LINK *link;
    CODE800133D8_LINK *ot;

    switch (CODE178_FADE_WORK.routine_3)
    {
        case 0:
            for (i = 0; i < 32; i++)
            {
                Fade_circle_x[i].value = rcos(i << 7);
                Fade_circle_y[i].value = rsin(i << 7);
            }
            for (j = 0; j < 2; j++)
            {
                for (i = 0; i < 32; i++)
                {
                    g4                             = &Fade_shade_prim[j][i];
                    *(uint32 *)g4                  = 0x08000000;
                    ((CODE178_G4_WORDS *)g4)->rgb0 = 0x3A000000;
                    ((CODE178_G4_WORDS *)g4)->rgb1 = 0;
                    ((CODE178_G4_WORDS *)g4)->rgb2 = 0xFFFFFF;
                    ((CODE178_G4_WORDS *)g4)->rgb3 = 0xFFFFFF;
                }
                SetDrawMode(&Fade_shade_mode[j], 1, 1, 0x140, NULL);
            }
            CODE178_FADE_WORK.flags04 = 60;
            CODE178_FADE_WORK.routine_3++;
            break;
        case 1:
            Disp_ot_skip = 0;
            j            = CODE178_FADE_WORK.flags04 * 4;
            link         = Disp_env_ptr;
            for (i = 0; i < 32; i++)
            {
                index = CODE800133D8_DISPLAY_INDEX;
                p     = &Fade_shade_prim[index][i];
                p->x0 = ((Fade_circle_x[i].value * j) >> 12) + 160;
                p->y0 = ((Fade_circle_y[i].value * j) >> 12) + 120;
                p->x1 = ((Fade_circle_x[(i + 1) & 0x1F].value * j) >> 12) + 160;
                p->y1 = ((Fade_circle_y[(i + 1) & 0x1F].value * j) >> 12) + 120;
                p->x2 = ((Fade_circle_x[i].value * 105) >> 11) + 160;
                p->y2 = ((Fade_circle_y[i].value * 105) >> 11) + 120;
                p->x3 = ((Fade_circle_x[(i + 1) & 0x1F].value * 105) >> 11) + 160;
                p->y3 = ((Fade_circle_y[(i + 1) & 0x1F].value * 105) >> 11) + 120;
                addPrim(&link->tag78, p);
            }
            addPrim(&Disp_env_ptr->tag78, &Fade_shade_mode[index]);
            if (--CODE178_FADE_WORK.flags04 == 0)
            {
                CODE178_FADE_WORK.flags04 = 5;
                CODE178_FADE_WORK.routine_3++;
            }
            break;
        case 2:
            if (--CODE178_FADE_WORK.flags04 == 0)
            {
                CODE178_FADE_WORK.enabled   = 1;
                CODE178_FADE_WORK.routine_0 = 0;
                CODE178_FADE_WORK.routine_3 = 0;
                CODE178_FADE_WORK.value     = 255;
                CODE178_FADE_WORK.routine_2++;
            }
            j     = CODE178_FADE_WORK.flags04 * 4;
            outer = CODE178_FADE_WORK.flags04 * 16 + 16;
            for (i = 0, ot = Disp_env_ptr; i < 32; i++)
            {
                index = CODE800133D8_DISPLAY_INDEX;
                p     = &Fade_shade_prim[index][i];
                p->x0 = ((Fade_circle_x[i].value * j) >> 12) + 160;
                p->y0 = ((Fade_circle_y[i].value * j) >> 12) + 120;
                p->x1 = ((Fade_circle_x[(i + 1) & 0x1F].value * j) >> 12) + 160;
                p->y1 = ((Fade_circle_y[(i + 1) & 0x1F].value * j) >> 12) + 120;
                p->x2 = ((Fade_circle_x[i].value * outer) >> 12) + 160;
                p->y2 = ((Fade_circle_y[i].value * outer) >> 12) + 120;
                p->x3 = ((Fade_circle_x[(i + 1) & 0x1F].value * outer) >> 12) + 160;
                p->y3 = ((Fade_circle_y[(i + 1) & 0x1F].value * outer) >> 12) + 120;
                addPrim(&ot->tag78, p);
            }
            addPrim(&Disp_env_ptr->tag78, &Fade_shade_mode[index]);
            break;
    }
}

// Fade_effect_step_tbl[5]: two dark bands close from the top and bottom edges.
// Fade fields through CODE178_FADE_WORK (one struct, so GCC reloads the counter after the
// addPrim stores as retail does). Case 1 reuses i for the band height, and case 0 has its own
// primitive pointer.
void Fade_effect_shutter_close(void)
{
    sint32 i, j;
    POLY_G4 *g4;
    POLY_G4 *p;
    uint32 index;
    CODE800133D8_LINK *link;

    switch (CODE178_FADE_WORK.routine_3)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    g4                 = &Fade_shade_prim[i][j];
                    g4->tag            = 0x08000000;
                    *(uint32 *)&g4->r0 = 0x3A000000;
                    *(uint32 *)&g4->r1 = 0;
                    *(uint32 *)&g4->r2 = 0x00303030;
                    *(uint32 *)&g4->r3 = 0x00303030;
                }
                SetDrawMode(&Fade_shade_mode[i], 1, 1, 0x140, NULL);
            }
            CODE178_FADE_WORK.flags04 = 60;
            CODE178_FADE_WORK.routine_3++;
            break;
        case 1:
            index        = CODE800133D8_DISPLAY_INDEX;
            link         = Disp_env_ptr;
            Disp_ot_skip = 0;
            p            = &Fade_shade_prim[index][0];
            i            = (60 - CODE178_FADE_WORK.flags04) * 3;
            p->x0        = 0;
            p->y0        = i;
            p->x1        = 320;
            p->y1        = i;
            p->x2        = 0;
            p->y2        = 0;
            p->x3        = 320;
            p->y3        = 0;
            addPrim(&link->tag78, p);
            p     = &Fade_shade_prim[index][1];
            p->y0 = 240 - i;
            p->y1 = 240 - i;
            p->x0 = 0;
            p->x1 = 320;
            p->x2 = 0;
            p->y2 = 240;
            p->x3 = 320;
            p->y3 = 240;
            addPrim(&link->tag78, p);
            addPrim(&link->tag78, &Fade_shade_mode[index]);
            if (--CODE178_FADE_WORK.flags04 == 0)
            {
                CODE178_FADE_WORK.enabled   = 1;
                CODE178_FADE_WORK.routine_0 = 0;
                CODE178_FADE_WORK.routine_3 = 0;
                CODE178_FADE_WORK.value     = 255;
                CODE178_FADE_WORK.routine_2++;
            }
            break;
    }
}

// Fade_effect_step_tbl[6]: subtracts 0x080808 from the whole screen for 63 frames.
void Fade_effect_darken(void)
{
    sint32 i;
    CODE178_TILE *tile;
    uint32 index;
    CODE800133D8_LINK *link;

    switch (CODE178_FADE_WORK.routine_3)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                tile                 = &Fade_dark_tile[i];
                tile->tag            = 0x03000000;
                *(uint32 *)&tile->r0 = 0x62080808;
                *(uint32 *)&tile->x  = 0;
                *(uint32 *)&tile->w  = 0x00F00140;
                SetDrawMode(&Fade_shade_mode[i], 1, 1, 0x140, NULL);
            }
            CODE178_FADE_WORK.flags04 = 63;
            CODE178_FADE_WORK.routine_3++;
            break;
        case 1:
            index = CODE800133D8_DISPLAY_INDEX;
            link  = Disp_env_ptr;
            addPrim(&link->tag78, &Fade_dark_tile[index]);
            addPrim(&link->tag78, &Fade_shade_mode[index]);
            Disp_ot_skip = 0;
            if (--CODE178_FADE_WORK.flags04 == 0)
            {
                CODE178_FADE_WORK.enabled   = 1;
                CODE178_FADE_WORK.routine_0 = 0;
                CODE178_FADE_WORK.routine_3 = 0;
                CODE178_FADE_WORK.value     = 255;
                CODE178_FADE_WORK.routine_2++;
            }
            break;
    }
}

void screen_tile_uv_set(void)
{
    sint32 i, j;
    sint32 v, page;
    POLY_FT4 *p;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 10; j++)
        {
            p = &Screen_tile_prim[i][j];
            if (j < 5)
            {
                v    = 0;
                page = j;
            }
            else
            {
                v    = 119;
                page = j - 5;
            }
            p->tpage = page;
            if (page == 4)
            {
                p->u0 = 0;
                p->v0 = v;
                p->u1 = 63;
                p->v1 = v;
                p->u2 = 0;
                p->v2 = v + 120;
                p->u3 = 63;
                p->v3 = v + 120;
            }
            else
            {
                p->u0 = 0;
                p->v0 = v;
                p->u1 = 64;
                p->v1 = v;
                p->u2 = 0;
                p->v2 = v + 120;
                p->u3 = 64;
                p->v3 = v + 120;
            }
        }
    }
}

void screen_grid_rotate(sint16 x, sint16 y, sint16 angle, sint16 scale)
{
    sint32 i;
    sint32 trig, trig2;
    sint32 dx, dy;

    for (i = 0; i < 18; i++)
    {
        dx                     = Screen_grid_src_x[i].value - x;
        dy                     = Screen_grid_src_y[i].value - y;
        trig                   = rcos(angle);
        Screen_grid_x[i].value = x + ((scale * ((dx * trig - dy * rsin(angle)) >> 8)) >> 16);
        trig2                  = rsin(angle);
        Screen_grid_y[i].value = y + ((scale * ((dx * trig2 + dy * rcos(angle)) >> 8)) >> 16);
    }
}
