#include "common.h"
#include "code_800133d8.h"
#include "system.h"
#include "psyq/libgpu.h"

void Title_start(void)
{
    *(uint32 *)&Code800133D8_work                = 0;
    *(uint32 *)((uint8 *)&Code800133D8_work + 4) = 0;
    *(uint32 *)((uint8 *)&Code800133D8_work + 8) = 0;
    Thread_change(Title_task);
}

void Main_routine_nop(void)
{
}

void Title_task(void)
{
    CODE800133D8_STATE *wp;

    wp                                       = &Code800133D8_work;
    CODE800133D8_SCRATCH_MODE                = 2;
    *(uint32 *)&Code800133D8_work.menu_index = 0;
    Game_work.sce_no                         = 0;
    Game_work.flags_53                       = 0;
    Game_work.flags_82                       = 0;
    Gauge_init();
    Cd_read_comb(20);
    Sce_cd_read_wait(1);
    Sound_bgm_tbl_set();
    MojiTaskKill();
    Message_event_clear();
    Game_logo_init();
    Clut_rows_save();
    while (1)
    {
        if ((sint8)wp->routine_0 == 2 && (Joy1.pressed & 0x4008))
        {
            Sound_call(0x82, 1, 0);
            if (Fade_busy > 0 || (Fade_busy == 0 && Fade_enable == 0))
            {
                wp->routine_1 = 1;
            }
            else
            {
                wp->routine_1 = 0;
            }
            wp->routine_0 = 4;
        }
        Code800133D8_main_tbl[(sint8)wp->routine_0](wp);
        Work_close_apply();
        Thread_wait(1);
    }
}

// Each arm sets both routine bytes; cross-jumping merges the shared area_no store after
// scheduling, which keeps retail's order (one shared store after the join is scheduled earlier).
void Title_demo(CODE800133D8_STATE *wp)
{
    wp->routine_3 ^= 1;
    if (wp->routine_3 != 0)
    {
        Game_work.stage_no = 1;
        Game_work.area_no  = 0;
    }
    else
    {
        Game_work.stage_no = 7;
        Game_work.area_no  = 0;
    }
    Game_work.flags_82 = -128;
    Thread_change(Game_task);
}

void Title_init(CODE800133D8_STATE *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Disp_ot_skip  = 1;
                Prim_buf_mode = 0;
                Work_init_all(1);
                Draw_dist_far();
                Draw_list_clear();
                Fog_room_set(Title_shade_tbl, Title_fog_tbl);
                *CODE800133D8_SCRATCH_TABLE = D_800808A4;
                wp->routine_1++;
            }
            break;
        case 1:
            Disp_ot_skip  = 0;
            wp->routine_a = 0;
            Title_chr_control(wp);
            Fade_start(2);
            wp->routine_0 = 2;
            wp->routine_1 = 1;
            break;
    }
}

void Title_logo(CODE800133D8_STATE *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy != 0)
            {
                break;
            }
            Fade_start(2);
            wp->routine_1++;
            // fall through
        case 1:
            MojiTaskKill();
            wp->timer = 900;
            wp->routine_1++;
            title_logo_draw();
            break;
        case 2:
            title_logo_draw();
            title_fade_wait_next(wp);
            break;
        case 3:
            title_logo_draw();
            title_logo_text_draw();
            if (--wp->timer == 0)
            {
                wp->routine_1++;
                Fade_start(10);
            }
            break;
        case 4:
            MojiTaskKill();
            title_logo_draw();
            title_fade_wait_routine(wp);
            break;
    }
}

void title_obj_update(void)
{
    sint32 index;
    CODE800133D8_LINK *link;

    Stack_scratch_set();
    Title_chr_control(&Code800133D8_work);
    Em_work_move();
    Camera_look_at(Title_camera_pos, Title_camera_target);
    Stack_scratch_restore();
    Em_work_draw();
    index = CODE800133D8_DISPLAY_INDEX;
    link  = Disp_env_ptr;
    setaddr(Ot_buf[index], getaddr(&link->tag));
    setaddr(&link->tag, &Ot_buf[index][0x1000] - 1);
}

void Title_restart(CODE800133D8_STATE *wp)
{
    wp->routine_0 = 0;
    wp->routine_1 = 0;
}

void Title_menu(CODE800133D8_STATE *wp)
{
    GAME_WORK *gp;

    gp = &Game_work;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy != 0)
            {
                break;
            }
            Fade_start(1);
            wp->routine_1++;
            // fall through
        case 1:
            MojiTaskKill();
            wp->timer = 900;
            wp->routine_1++;
            gp->stage_no = 0;
            gp->area_no  = 0;
            title_logo_draw();
            title_menu_draw(wp->menu_index);
            break;
        case 2:
            title_logo_draw();
            title_menu_draw(wp->menu_index);
            title_fade_wait_next(wp);
            break;
        case 3:
            title_logo_draw();
            title_menu_draw(wp->menu_index);
            if ((Joy1.pressed & 0x10) && wp->menu_index > 0)
            {
                Sound_call(0x81, 1, 0);
                wp->menu_index--;
                break;
            }
            if ((Joy1.pressed & 0x40) && wp->menu_index < (gp->flags_18 != 0 ? 3 : 2))
            {
                Sound_call(0x81, 1, 0);
                wp->menu_index++;
                break;
            }
            if ((Joy1.pressed & 0x80) && wp->menu_index == 3)
            {
                Sound_call(0x81, 1, 0);
                if (--gp->difficulty < (gp->flags_1a != 0 ? 0 : 1))
                {
                    gp->difficulty = 2;
                }
            }
            if ((Joy1.pressed & 0x20) && wp->menu_index == 3)
            {
                Sound_call(0x81, 1, 0);
                if (++gp->difficulty >= 3)
                {
                    if (gp->flags_1a != 0)
                    {
                        gp->difficulty = 0;
                    }
                    else
                    {
                        gp->difficulty = 1;
                    }
                }
            }
            if (Joy1.pressed & 0x4008)
            {
                switch (wp->menu_index)
                {
                    case 0:
                        wp->routine_1 += 2;
                        Fade_start(22);
                        Sound_call(0xA6, 0, 0);
                        break;
                    case 1:
                        wp->routine_0 = 5;
                        wp->routine_1 = 0;
                        Fade_start(9);
                        Sound_call(0xA7, 0, 0);
                        break;
                    case 2:
                        wp->routine_0 = 6;
                        wp->routine_1 = 0;
                        Fade_start(9);
                        Sound_call(0xA8, 0, 0);
                        break;
                    case 3:
                        if (++gp->difficulty >= 3)
                        {
                            if (gp->flags_1a != 0)
                            {
                                gp->difficulty = 0;
                            }
                            else
                            {
                                gp->difficulty = 1;
                            }
                        }
                        Sound_call(0x81, 1, 0);
                        break;
                }
            }
            else if (Joy1.pressed & 0x1000)
            {
                Sound_call(0x83, 1, 0);
                wp->flags_0e  = 1;
                wp->routine_0 = 2;
                wp->routine_1 = 1;
            }
            break;
        case 5:
            title_logo_draw();
            title_menu_draw(wp->menu_index);
            MojiTaskKill();
            Game_work.flags_82 = 0;
            Thread_change(Game_task);
            break;
    }
}

void Title_continue(CODE800133D8_STATE *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy != 0)
            {
                title_logo_draw();
                title_menu_draw(wp->menu_index);
                break;
            }
            Fade_start(1);
            wp->routine_1++;
            // fall through
        case 1:
            MojiTaskKill();
            wp->timer = 900;
            wp->routine_1++;
            break;
        case 2:
            Joy1.pressed = 0;
            Joy1.held    = 0;
            Card_screen_exec(0);
            title_obj_update();
            title_fade_wait_next(wp);
            break;
        case 3:
            wp->routine_1 += Card_screen_exec(0);
            title_obj_update();
            break;
        case 4:
            if (Game_work.flags_82 == 1)
            {
                Fade_start(22);
                Sub_screen_back_ground_set();
                Thread_change(Game_task);
            }
            else
            {
                Fade_start(9);
                title_obj_update();
                wp->routine_0 = 4;
                wp->routine_1 = 0;
            }
            break;
    }
    Sub_screen_back_ground_set();
}

void Title_option(CODE800133D8_STATE *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy != 0)
            {
                title_logo_draw();
                title_menu_draw(wp->menu_index);
                break;
            }
            Fade_start(1);
            wp->routine_1++;
            // fall through
        case 1:
            MojiTaskKill();
            MojiTaskExec(0, Moji_mes_options[0], -1);
            wp->timer = 900;
            wp->routine_1++;
            title_obj_update();
            break;
        case 2:
            if ((Moji_flag & 0x40000000) || (Joy1.pressed & 8))
            {
                if (Joy1.pressed & 8)
                {
                    Sound_call(0x83, 1, 0);
                }
                Fade_start(9);
                wp->routine_0 = 4;
                wp->routine_1 = 0;
            }
            title_obj_update();
            break;
    }
    Sub_screen_back_ground_set();
}

void title_fade_wait_next(CODE800133D8_STATE *wp)
{
    if (Fade_busy == 0)
    {
        wp->routine_1++;
    }
}

void title_fade_wait_routine(CODE800133D8_STATE *wp)
{
    if (Fade_busy == 0)
    {
        wp->routine_1 = 0;
        wp->routine_0++;
    }
}

void title_logo_draw(void)
{
    POLY_FT4 *prim;

    prim = *CODE800133D8_PACKET_PTR;
    setPolyFT4(prim);
    prim->tpage = GetTPage(1, 0, 0x140, 0x100);
    prim->clut  = GetClut(0, 0x1F0);
    prim->x0    = 0x20;
    prim->y0    = 8;
    prim->x1    = 0x11F;
    prim->y1    = 8;
    prim->x2    = 0x20;
    prim->y2    = 0xA8;
    prim->x3    = 0x11F;
    prim->y3    = 0xA8;
    prim->u0    = 0;
    prim->v0    = 0;
    prim->u1    = 0xFF;
    prim->v1    = 0;
    prim->u2    = 0;
    prim->v2    = 0xA0;
    prim->u3    = 0xFF;
    prim->v3    = 0xA0;
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->code &= 0xFD;
    AddPrim(D_800A4F50[CODE800133D8_DISPLAY_INDEX], prim);
    prim++;
    setPolyFT4(prim);
    prim->tpage = GetTPage(1, 2, 0x240, 0x100);
    prim->clut  = GetClut(0, 0x1F2);
    prim->x0    = 0;
    prim->y0    = 0;
    prim->x1    = 0xA0;
    prim->y1    = 0;
    prim->x2    = 0;
    prim->y2    = 0xA0;
    prim->x3    = 0xA0;
    prim->y3    = 0xA0;
    prim->u0    = 0;
    prim->v0    = 0;
    prim->u1    = 0xA0;
    prim->v1    = 0;
    prim->u2    = 0;
    prim->v2    = 0xA0;
    prim->u3    = 0xA0;
    prim->v3    = 0xA0;
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag8c, prim);
    prim++;
    setPolyFT4(prim);
    prim->tpage = GetTPage(1, 2, 0x240, 0x100);
    prim->clut  = GetClut(0, 0x1F2);
    prim->x0    = 0xA0;
    prim->y0    = 0;
    prim->x1    = 0x140;
    prim->y1    = 0;
    prim->x2    = 0xA0;
    prim->y2    = 0xA0;
    prim->x3    = 0x140;
    prim->y3    = 0xA0;
    prim->u0    = 0xA0;
    prim->v0    = 0;
    prim->u1    = 0;
    prim->v1    = 0;
    prim->u2    = 0xA0;
    prim->v2    = 0xA0;
    prim->u3    = 0;
    prim->v3    = 0xA0;
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag8c, prim);
    prim++;
    setPolyG4((POLY_G4 *)prim);
    ((POLY_G4 *)prim)->x0 = 0;
    ((POLY_G4 *)prim)->y0 = 0x90;
    ((POLY_G4 *)prim)->x1 = 0x140;
    ((POLY_G4 *)prim)->y1 = 0x90;
    ((POLY_G4 *)prim)->x2 = 0;
    ((POLY_G4 *)prim)->y2 = 0xA0;
    ((POLY_G4 *)prim)->x3 = 0x140;
    ((POLY_G4 *)prim)->y3 = 0xA0;
    ((POLY_G4 *)prim)->r0 = 0;
    ((POLY_G4 *)prim)->g0 = 0;
    ((POLY_G4 *)prim)->b0 = 0;
    ((POLY_G4 *)prim)->r1 = 0;
    ((POLY_G4 *)prim)->g1 = 0;
    ((POLY_G4 *)prim)->b1 = 0;
    ((POLY_G4 *)prim)->r2 = 0xFF;
    ((POLY_G4 *)prim)->g2 = 0xFF;
    ((POLY_G4 *)prim)->b2 = 0xFF;
    ((POLY_G4 *)prim)->r3 = 0xFF;
    ((POLY_G4 *)prim)->g3 = 0xFF;
    ((POLY_G4 *)prim)->b3 = 0xFF;
    ((POLY_G4 *)prim)->code |= 2;
    AddPrim(&Disp_env_ptr->tag88, prim);
    prim++;
    SetDrawMode((DR_MODE *)prim, 0, 0, GetTPage(1, 2, 0, 0) & 0xFFFF, NULL);
    AddPrim(&Disp_env_ptr->tag88, prim);
    prim++;
    setPolyG4((POLY_G4 *)prim);
    ((POLY_G4 *)prim)->x0 = 0;
    ((POLY_G4 *)prim)->y0 = 0xA2;
    ((POLY_G4 *)prim)->x1 = 0x140;
    ((POLY_G4 *)prim)->y1 = 0xA2;
    ((POLY_G4 *)prim)->x2 = 0;
    ((POLY_G4 *)prim)->y2 = 0xF0;
    ((POLY_G4 *)prim)->x3 = 0x140;
    ((POLY_G4 *)prim)->y3 = 0xF0;
    ((POLY_G4 *)prim)->r0 = 0;
    ((POLY_G4 *)prim)->g0 = 0;
    ((POLY_G4 *)prim)->b0 = 0;
    ((POLY_G4 *)prim)->r1 = 0;
    ((POLY_G4 *)prim)->g1 = 0;
    ((POLY_G4 *)prim)->b1 = 0;
    ((POLY_G4 *)prim)->r2 = 0xC0;
    ((POLY_G4 *)prim)->g2 = 0xFF;
    ((POLY_G4 *)prim)->b2 = 0xE0;
    ((POLY_G4 *)prim)->r3 = 0xC0;
    ((POLY_G4 *)prim)->g3 = 0xFF;
    ((POLY_G4 *)prim)->b3 = 0xE0;
    ((POLY_G4 *)prim)->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag8c, prim);
    prim++;
    *CODE800133D8_PACKET_PTR = prim;
    title_obj_update();
}

void title_logo_text_draw(void)
{
    POLY_FT4 *prim;

    prim = *CODE800133D8_PACKET_PTR;
    setPolyFT4(prim);
    prim->tpage = GetTPage(0, 0, 0x140, 0x100);
    prim->clut  = GetClut(0, 0x1F1);
    prim->x0    = 0x38;
    prim->y0    = 0xB0;
    prim->x1    = 0x108;
    prim->y1    = 0xB0;
    prim->x2    = 0x38;
    prim->y2    = 0xC0;
    prim->x3    = 0x108;
    prim->y3    = 0xC0;
    prim->u0    = 0;
    prim->v0    = 0xA0;
    prim->u1    = 0xD0;
    prim->v1    = 0xA0;
    prim->u2    = 0;
    prim->v2    = 0xB0;
    prim->u3    = 0xD0;
    prim->v3    = 0xB0;
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    setPolyFT4(prim);
    prim->tpage = GetTPage(0, 0, 0x140, 0x100);
    prim->clut  = GetClut(0, 0x1F1);
    prim->x0    = 0x20;
    prim->y0    = 0xD0;
    prim->x1    = 0x120;
    prim->y1    = 0xD0;
    prim->x2    = 0x20;
    prim->y2    = 0xE8;
    prim->x3    = 0x120;
    prim->y3    = 0xE8;
    prim->u0    = 0;
    prim->v0    = 0xB0;
    prim->u1    = 0xFF;
    prim->v1    = 0xB0;
    prim->u2    = 0;
    prim->v2    = 0xC8;
    prim->u3    = 0xFF;
    prim->v3    = 0xC8;
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    *CODE800133D8_PACKET_PTR = prim;
}

// The menu-cursor clut x is set to clut + 1 before the test and scaled in each arm, which gives
// retail's per-arm sll (a ternary or a single scaled if/else shares one shift).
void title_menu_draw(sint32 arg0)
{
    sint32 clut;
    sint32 clut_x;
    POLY_FT4 *prim;

    prim                 = *CODE800133D8_PACKET_PTR;
    ((P_TAG *)prim)->len = 9;
    prim->code           = 0x2C;
    prim->tpage          = GetTPage(0, 0, 0x140, 0x100);
    prim->clut           = GetClut(arg0 == 0 ? 0x20 : 0x10, 0x1F1);
    prim->x0             = 0x68;
    prim->y0             = 0x94;
    prim->x1             = 0xD8;
    prim->y1             = 0x94;
    prim->x2             = 0x68;
    prim->y2             = 0xA4;
    prim->x3             = 0xD8;
    prim->y3             = 0xA4;
    prim->u0             = 0;
    prim->v0             = 0xC8;
    prim->u1             = 0x70;
    prim->v1             = 0xC8;
    prim->u2             = 0;
    prim->v2             = 0xD8;
    prim->u3             = 0x70;
    prim->v3             = 0xD8;
    prim->r0             = 0x80;
    prim->g0             = 0x80;
    prim->b0             = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    ((P_TAG *)prim)->len = 9;
    prim->code           = 0x2C;
    prim->tpage          = GetTPage(0, 0, 0x140, 0x100);
    prim->clut           = GetClut(arg0 == 1 ? 0x20 : 0x10, 0x1F1);
    prim->x0             = 0x68;
    prim->y0             = 0xA4;
    prim->x1             = 0xD8;
    prim->y1             = 0xA4;
    prim->x2             = 0x68;
    prim->y2             = 0xB4;
    prim->x3             = 0xD8;
    prim->y3             = 0xB4;
    prim->u0             = 0x70;
    prim->v0             = 0xC8;
    prim->u1             = 0xE0;
    prim->v1             = 0xC8;
    prim->u2             = 0x70;
    prim->v2             = 0xD8;
    prim->u3             = 0xE0;
    prim->v3             = 0xD8;
    prim->r0             = 0x80;
    prim->g0             = 0x80;
    prim->b0             = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    ((P_TAG *)prim)->len = 9;
    prim->code           = 0x2C;
    prim->tpage          = GetTPage(0, 0, 0x140, 0x100);
    prim->clut           = GetClut(arg0 == 2 ? 0x20 : 0x10, 0x1F1);
    prim->x0             = 0x78;
    prim->y0             = 0xB4;
    prim->x1             = 0xC8;
    prim->y1             = 0xB4;
    prim->x2             = 0x78;
    prim->y2             = 0xC4;
    prim->x3             = 0xC8;
    prim->y3             = 0xC4;
    prim->u0             = 0;
    prim->v0             = 0xD8;
    prim->u1             = 0x50;
    prim->v1             = 0xD8;
    prim->u2             = 0;
    prim->v2             = 0xE8;
    prim->u3             = 0x50;
    prim->v3             = 0xE8;
    prim->r0             = 0x80;
    prim->g0             = 0x80;
    prim->b0             = 0x80;
    prim->code &= 0xFD;
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    if (Game_work.flags_18 != 0)
    {
        ((P_TAG *)prim)->len = 9;
        prim->code           = 0x2C;
        prim->tpage          = GetTPage(0, 0, 0x140, 0x100);
        clut                 = (Game_work.difficulty + 1) * 2;
        clut_x               = clut + 1;
        if (arg0 != 3)
        {
            clut_x = (clut + 2) * 16;
        }
        else
        {
            clut_x *= 16;
        }
        prim->clut = GetClut(clut_x, 0x1F1);
        prim->r0   = 0x80;
        prim->g0   = 0x80;
        prim->b0   = 0x80;
        prim->code &= 0xFD;
        switch (Game_work.difficulty)
        {
            case 0:
                prim->x0 = 0x84;
                prim->y0 = 0xC4;
                prim->x1 = 0xBC;
                prim->y1 = 0xC4;
                prim->x2 = 0x84;
                prim->y2 = 0xD4;
                prim->x3 = 0xBC;
                prim->y3 = 0xD4;
                prim->u0 = 0x50;
                prim->v0 = 0xD8;
                prim->u1 = 0x88;
                prim->v1 = 0xD8;
                prim->u2 = 0x50;
                prim->v2 = 0xE8;
                prim->u3 = 0x88;
                prim->v3 = 0xE8;
                break;
            case 1:
                prim->x0 = 0x78;
                prim->y0 = 0xC4;
                prim->x1 = 0xC8;
                prim->y1 = 0xC4;
                prim->x2 = 0x78;
                prim->y2 = 0xD4;
                prim->x3 = 0xC8;
                prim->y3 = 0xD4;
                prim->u0 = 0x88;
                prim->v0 = 0xD8;
                prim->u1 = 0xD8;
                prim->v1 = 0xD8;
                prim->u2 = 0x88;
                prim->v2 = 0xE8;
                prim->u3 = 0xD8;
                prim->v3 = 0xE8;
                break;
            case 2:
                prim->x0 = 0x84;
                prim->y0 = 0xC4;
                prim->x1 = 0xBC;
                prim->y1 = 0xC4;
                prim->x2 = 0x84;
                prim->y2 = 0xD4;
                prim->x3 = 0xBC;
                prim->y3 = 0xD4;
                prim->u0 = 0;
                prim->v0 = 0xE8;
                prim->u1 = 0x38;
                prim->v1 = 0xE8;
                prim->u2 = 0;
                prim->v2 = 0xF8;
                prim->u3 = 0x38;
                prim->v3 = 0xF8;
                break;
        }
        AddPrim(&Disp_env_ptr->tag78, prim);
        prim++;
    }
    ((POLY_F4 *)prim)->code = 0x28;
    ((P_TAG *)prim)->len    = 5;
    ((POLY_F4 *)prim)->r0   = 0;
    ((POLY_F4 *)prim)->g0   = 0;
    ((POLY_F4 *)prim)->b0   = 0;
    ((POLY_F4 *)prim)->code |= 2;
    if (Game_work.flags_18 != 0)
    {
        ((POLY_F4 *)prim)->x0 = 0x60;
        ((POLY_F4 *)prim)->y0 = 0x90;
        ((POLY_F4 *)prim)->x1 = 0xE0;
        ((POLY_F4 *)prim)->y1 = 0x90;
        ((POLY_F4 *)prim)->x2 = 0x60;
        ((POLY_F4 *)prim)->y2 = 0xD8;
        ((POLY_F4 *)prim)->x3 = 0xE0;
        ((POLY_F4 *)prim)->y3 = 0xD8;
    }
    else
    {
        ((POLY_F4 *)prim)->x0 = 0x60;
        ((POLY_F4 *)prim)->y0 = 0x90;
        ((POLY_F4 *)prim)->x1 = 0xE0;
        ((POLY_F4 *)prim)->y1 = 0x90;
        ((POLY_F4 *)prim)->x2 = 0x60;
        ((POLY_F4 *)prim)->y2 = 0xC8;
        ((POLY_F4 *)prim)->x3 = 0xE0;
        ((POLY_F4 *)prim)->y3 = 0xC8;
    }
    AddPrim(&Disp_env_ptr->tag78, prim);
    prim++;
    *CODE800133D8_PACKET_PTR = prim;
}
