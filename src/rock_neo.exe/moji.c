#include "common.h"
#include "cd.h"
#include "rock_neo.exe/moji.h"
#include "rock_neo.exe/player.h"
#include "rock_neo.exe/pad.h"

#ifdef __wasm32__
void Cd_read_comb(sint32 id);
#endif

// Small data reached through $gp
uint32 Moji_flag;
uint32 Moji_flag3;
uint32 Moji_timer;
sint32 Moji_cursor;
uint8 Moji_list_top_save;
uint8 Moji_list_top;
uint8 Moji_item;
uint8 Moji_shop_kind;
uint8 Moji_swap_item;
uint8 D_800987F8;
sint32 Moji_list_count;
uint8 Moji_shop_item;
uint8 Moji_shop_can_buy;
sint32 Moji_amount;
uint8 Moji_weapon;
uint32 Moji_time;
sint32 num_started;
uint8 Moji_list_task;
uint8 name_blink;
uint8 name_blink_step;
uint8 amount_blink;
uint8 amount_blink_step;
uint32 Moji_amount_input;

void Moji_init(void)
{
    sint16 i;
    MOJI_WORK *wp;

    Cd_read_comb(0x1E);
    Cd_read_sync();
    for (i = 0; i < 5; i++)
    {
        wp                   = &Moji_work[i];
        Moji_work[i].flags_0 = 0;
        wp->pos_6C           = 0;
        Moji_work[i].index_6 = i;
        Moji_work[i].pos_48  = 0;
    }
    Moji_cursor = 0;
    Moji_flag   = 0;
    Moji_timer  = 0;
}

sint32 MojiTaskExec(sint32 id, uint8 *script, sint32 index)
{
    MOJI_WORK *wp;
    uint8 idx;

    idx = index;
    if ((Moji_flag & 0x400000) || Draw_stop != 0)
    {
        return 0;
    }
    wp = &Moji_work[id];
    if (wp->flags_0 & 0x40000)
    {
        Cd_subcmd(0, 1, 0);
    }
    if (id != 4)
    {
        if (Moji_work[4].flags_0 & 0x40000)
        {
            Cd_subcmd(0, 1, 0);
        }
        Moji_work[4].flags_0   = 0;
        Moji_work[4].mes_no_C2 = 0xFF;
    }
    wp->flags_0        = 0x80000000;
    wp->speed_3F       = 1;
    wp->color_3E       = 0;
    wp->mes_no_C2      = idx;
    wp->timer_4        = 0;
    wp->win_x_8        = 0;
    wp->win_y_A        = 0;
    wp->val_C          = 0;
    wp->val_E          = 0;
    wp->color_start_3C = wp->color_3E;
    if (idx != 0xFF)
    {
        wp->pos_6C = wp->pos_48 = script + ((uint16 *)script)[idx];
        wp->base_44             = script;
    }
    else
    {
        wp->pos_6C = wp->pos_48 = script;
        wp->base_44             = 0;
    }
    wp->scroll_speed_3A = 2;
    wp->ot_3D           = 3;
    wp->choice_71       = 0;
    wp->num_72.count    = 0;
    wp->draw_no_73      = 0;
    wp->win_step_7D     = 0;
    wp->win_w_7E        = 0;
    wp->win_h_7F        = 0;
    wp->count_3B        = 0;
    wp->bright_78       = 0x80;
    wp->color_line_70   = wp->color_3E;
    wp->depth_C0        = 0;
    wp->depth_BE        = 0;
    wp->scroll_38       = 0;
    wp->repeat_BC       = 0;
    wp->pos_14          = wp->pos_6C;
    Moji_flag |= 0x80000000 | (0x08000000 >> id);
    return 1;
}

void MojiTaskExec2(sint32 arg0, uint8 arg1)
{
    MojiTaskExec(arg0, (uint8 *)0x80153000, arg1);
}

void MojiTaskKill(void)
{
    MOJI_WORK *wp;
    uint32 flags;

    flags = 0;
    for (wp = Moji_work; wp < &Moji_work[5]; wp++)
    {
        flags |= wp->flags_0;
        wp->flags_0   = 0;
        wp->mes_no_C2 = 0xFF;
    }
    if (flags & 0x40000)
    {
        Cd_subcmd(0, 1, 0);
    }
    Moji_flag = 0;
}

void Moji_task_kill(uint8 index)
{
    MOJI_WORK *wp;

    wp = &Moji_work[index];
    if (wp->flags_0 & 0x40000)
    {
        Cd_subcmd(0, 1, 0);
    }
    wp->mes_no_C2 = 0xFF;
    wp->flags_0   = 0;
    Moji_flag &= 0xBFC1FFFF & ~(0x08000000 >> index);
}

// The text-window renderer. The two area allocations read the packet pointer with a
// post-increment (retail's move to s1); after the clip rect the second no longer matches the
// first one's 0x1F800070 constant in loop.c, so every use rebuilds it with lui/ori as retail
// does. The pad words are Joy1.held/pressed: struct fields keep their loads after the pad_held_B8
// store. The slot test is `flags_0 & 0x80000000`: combine turns it into bgez, but the constant
// stays loaded for the Moji_flag update (dbr puts it in bgez's slot). `wp` is set before the
// Moji_flag mask so its address load splits 0x3043FFFF's lui/ori.
void Moji_update(void)
{
    MOJI_WORK *wp;
    DR_AREA *area;
    SPRT *sprt;
    DR_MODE *mode;
    RECT rect;

    if (!(Moji_flag & 0x400000) && Draw_stop == 0)
    {
        wp = Moji_work;
        Moji_flag  &= 0x3043FFFF;
        Moji_cursor = 0;
        for (; wp < &Moji_work[5]; wp++)
        {
            if (wp->flags_0 & 0x80000000)
            {
                Moji_flag |= 0x80000000 | (0x08000000 >> (wp - Moji_work));
                if (!(Moji_flag & 0x40000) && !(Moji_flag & (0x10000 >> wp->index_6)))
                {
                    wp->pad_held_B8    = Joy1.held;
                    wp->pad_pressed_BA = Joy1.pressed;
                }
                else
                {
                    wp->pad_held_B8    = 0;
                    wp->pad_pressed_BA = 0;
                }
                if (!(wp->flags_0 & 0x08000000) && (wp->pad_held_B8 & 0x1000) &&
                    (wp->flags_0 & 0x40000) && Sce_cd_reading() != 0)
                {
                    wp->flags_0 &= ~0x40000;
                    Cd_subcmd(0, 1, 0);
                }
                while (1)
                {
                    if (*wp->pos_6C < 0x84)
                    {
                        if (--wp->timer_4 <= 0)
                        {
                            if (!(wp->flags_0 & 0x08000000) && (wp->pad_held_B8 & 0x1000) &&
                                !(wp->flags_0 & 0x40000))
                            {
                                wp->timer_4 = wp->speed_3F >> 1;
                            }
                            else
                            {
                                wp->timer_4 = wp->speed_3F;
                            }
                            wp->pos_6C++;
                            if (!(wp->flags_0 & 0x60000000))
                            {
                                if (!(wp->flags_0 & 0x40000))
                                {
                                    Sound_call(0x84, 0, 0x64);
                                }
                                wp->flags_0 |= 0x40000000;
                            }
                        }
                        if (wp->timer_4 == 0)
                        {
                            wp->flags_0 |= 0x40000000;
                            continue;
                        }
                    }
                    else if (D_8008A91C[*wp->pos_6C](wp) != 0)
                    {
                        continue;
                    }
                    if (wp->speed_3F != 0 || (wp->flags_0 & 0x10000000))
                    {
                        break;
                    }
                }
                area = (*(DR_AREA **)0x1F800070)++;
                SetDrawArea(area, &Moji_screen_rect[*(uint8 *)0x1F800000]);
                addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], area);
                wp->draw_no_73 = 0;
                wp->bright_78  = 0x80;
                wp->pos_14     = wp->pos_48;
                wp->depth_BE   = 0;
                wp->pos_10     = wp->win_x_8;
                wp->pos_12     = wp->win_y_A + wp->scroll_38;
                wp->color_3E   = wp->color_start_3C;
                while (wp->pos_14 != wp->pos_6C)
                {
                    if (*wp->pos_14 < 0x84)
                    {
                        if (!(wp->flags_0 & 0x100000))
                        {
                            sprt                 = *(SPRT **)0x1F800070;
                            *(SPRT **)0x1F800070 = sprt + 1;
                            setSprt(sprt);
                            sprt->r0   = wp->bright_78;
                            sprt->g0   = wp->bright_78;
                            sprt->b0   = wp->bright_78;
                            sprt->x0   = wp->pos_10;
                            sprt->y0   = wp->pos_12;
                            sprt->w    = 12;
                            sprt->h    = 12;
                            sprt->clut = Moji_clut_tbl[wp->color_3E];
                            sprt->u0   = (*wp->pos_14 % 21) * 12;
                            sprt->v0   = (*wp->pos_14 / 21) * 12;
                            addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], sprt);
                            wp->pos_10 += Moji_font_width_tbl[*wp->pos_14];
                        }
                        wp->pos_14++;
                    }
                    else
                    {
                        D_8008AAC4[*wp->pos_14](wp);
                    }
                }
                rect.x = wp->win_x_8;
                rect.y = wp->win_y_A + (*(uint8 *)0x1F800000 << 8);
                rect.w = wp->win_w_7E * 12;
                rect.h = wp->win_h_7F * 12;
                area   = (*(DR_AREA **)0x1F800070)++;
                SetDrawArea(area, &rect);
                addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], area);
                if (wp->flags_0 & 0x04000000)
                {
                    Moji_window_draw_tbl[wp->win_type_7C](wp);
                }
            }
            else
            {
                Moji_flag &= ~(0x10000 >> wp->index_6);
            }
            if (wp != &Moji_work[4])
            {
                Moji_cursor |= (sint8)wp->choice_71 << ((wp - Moji_work) * 8);
            }
            wp->flags_0 &= 0xAF7FFFFF;
        }
        mode                    = *(DR_MODE **)0x1F800070;
        *(DR_MODE **)0x1F800070 = mode + 1;
        SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), NULL);
        addPrim(&Disp_env_ptr->ot[3], mode);
        Moji_timer++;
    }
}

void Moji_text_skip1(MOJI_WORK *wp)
{
    wp->pos_14 += 1;
}

void Moji_text_skip2(MOJI_WORK *wp)
{
    wp->pos_14 += 2;
}

void Moji_text_skip3(MOJI_WORK *wp)
{
    wp->pos_14 += 3;
}

void Moji_text_skip4(MOJI_WORK *wp)
{
    wp->pos_14 += 4;
}

void Moji_text_skip5(MOJI_WORK *wp)
{
    wp->pos_14 += 5;
}

void Moji_text_skip6(MOJI_WORK *wp)
{
    wp->pos_14 += 6;
}

void Moji_text_skip7(MOJI_WORK *wp)
{
    wp->pos_14 += 7;
}

void Moji_text_skip9(MOJI_WORK *wp)
{
    wp->pos_14 += 9;
}

void Moji_text_skip11(MOJI_WORK *wp)
{
    wp->pos_14 += 11;
}

sint32 Moji_cmd_skip1(MOJI_WORK2 *wp)
{
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_skip2(MOJI_WORK2 *wp)
{
    wp->pos_6C += 2;
    return 1;
}

sint32 Moji_cmd_skip3(MOJI_WORK2 *wp)
{
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_skip5(MOJI_WORK2 *wp)
{
    wp->pos_6C += 5;
    return 1;
}

uint16 get_le16(uint8 *p)
{
    return p[0] | (p[1] << 8);
}

uint32 get_le32(uint8 *p)
{
    return p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
}

sint32 Moji_cmd_end_wait(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = get_le16(wp->pos_6C + 1);
    }
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0)
    {
        wp->flags_0 |= 0x20000;
        if (wp->flags_0 & 0x4000000)
        {
            wp->flags_0 |= 0x100000;
            Moji_window_type_tbl[wp->win_type_7C](wp);
            return 0;
        }
        wp->flags_0 &= ~0x20000;
        wp->flags_0 &= ~0x81000000;
        wp->pos_6C += 3;
        if (wp->flags_0 & 0x40000)
        {
            Cd_subcmd(0, 1, 0);
        }
        wp->mes_no_C2 = 0xFF;
        wp->flags_0 &= ~0x40000;
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

sint32 Moji_cmd_newline(MOJI_WORK *wp)
{
    wp->count_3B += 1;
    wp->pos_6C += 1;
    return 1;
}

void Moji_text_newline(MOJI_WORK *wp)
{
    wp->pos_10 = wp->win_x_8;
    wp->pos_12 += 12;
    wp->color_3E = wp->color_line_70;
    wp->pos_14 += 1;
}

sint32 Moji_cmd_page_wait(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = get_le16(wp->pos_6C + 1);
    }
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0)
    {
        wp->flags_0 &= ~0x1000000;
        wp->timer_4      = 5;
        wp->choice_71    = 0;
        wp->num_72.count = 0;
        wp->draw_no_73   = 0;
        wp->pos_6C += 3;
        wp->pos_48         = wp->pos_6C;
        wp->color_start_3C = wp->color_3E;
        Moji_flag         |= 0x200000;
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

void Moji_text_color(MOJI_WORK *wp)
{
    wp->color_3E = wp->pos_14[1];
    wp->pos_14 += 2;
}

sint32 Moji_cmd_speed(MOJI_WORK *wp)
{
    wp->speed_3F = get_le16(wp->pos_6C + 1);
    wp->timer_4  = wp->speed_3F;
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_wait(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = get_le16(wp->pos_6C + 1);
    }
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0)
    {
        wp->flags_0 &= ~0x1000000;
        wp->pos_6C += 3;
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

sint32 Moji_cmd_window_rect(MOJI_WORK *wp)
{
    wp->win_x_8  = get_le16(wp->pos_6C + 1);
    wp->win_y_A  = get_le16(wp->pos_6C + 3);
    wp->win_w_7E = wp->pos_6C[5];
    wp->win_h_7F = wp->pos_6C[6];
    wp->pos_6C += 7;
    return 1;
}

sint32 Moji_cmd_sync(MOJI_WORK *wp)
{
    sint32 flags;

    wp->flags_0 |= 0x10000000;
    flags = Moji_work[wp->pos_6C[1]].flags_0;
    if (flags >= 0 || (flags & 0x20000))
    {
        wp->pos_6C += 2;
        return 1;
    }
    return 0;
}

sint32 Moji_cmd_se(MOJI_WORK *wp)
{
    Sound_call(get_le16(wp->pos_6C + 1), 0, 0);
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_voice(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        Cd_xa_play_id(get_le32(wp->pos_6C + 1));
    }
    else if (Sce_cd_reading() != 0)
    {
        wp->timer_4 = 5;
        Moji_flag |= 0x100000;
        wp->flags_0 = (wp->flags_0 | 0x40000) & ~0x1000000;
        wp->pos_6C += 5;
    }
    wp->flags_0 |= 0x10000000;
    return 0;
}

sint32 Moji_cmd_call(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 2);
    if (wp->base_44 != 0)
    {
        wp->pos_6C = wp->base_44 + ((uint16 *)wp->base_44)[wp->pos_6C[1]];
    }
    else
    {
        wp->pos_6C = Moji_mes_tbl[wp->pos_6C[1]];
    }
    return 1;
}

void Moji_text_call(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 2);
    if (wp->base_44 != 0)
    {
        wp->pos_14 = wp->base_44 + ((uint16 *)wp->base_44)[wp->pos_14[1]];
    }
    else
    {
        wp->pos_14 = Moji_mes_tbl[wp->pos_14[1]];
    }
}

sint32 Moji_cmd_return(MOJI_WORK *wp)
{
    wp->depth_C0 -= 1;
    wp->pos_6C = (uint8 *)wp->jump_tbl_4C[wp->depth_C0];
    return 1;
}

void Moji_text_return(MOJI_WORK *wp)
{
    wp->depth_BE -= 1;
    wp->pos_14 = (uint8 *)wp->jump_tbl_18[wp->depth_BE];
}

sint32 Moji_cmd_window(MOJI_WORK *wp)
{
    if (wp->flags_0 & 0x2000000)
    {
        wp->flags_0 &= ~0x2000000;
        wp->win_step_7D = 0;
    }
    wp->win_type_7C = wp->pos_6C[1];
    Moji_window_type_tbl[wp->win_type_7C](wp);
    return 0;
}

void Moji_text_window(MOJI_WORK *wp)
{
    Moji_text_window_tbl[wp->win_type_7C](wp);
}

sint32 Moji_cmd_fast_off(MOJI_WORK *wp)
{
    wp->flags_0 |= MOJI_FLAG_08000000;
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_halt(void)
{
    return 0;
}

sint32 Moji_cmd_choice(MOJI_WORK *wp)
{
    wp->flags_0 |= 0x400800;
    wp->num_72.count++;
    wp->pos_6C += 3;
    wp->repeat_BC = 0;
    return 1;
}

void Moji_text_choice(MOJI_WORK *wp)
{
    sint16 old;

    wp->pos_14[3] = 0xED;
    wp->bright_78 = 0;
    if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73 && !(wp->flags_0 & 0xC00000))
    {
        old = (sint8)wp->choice_71;
        if (!(wp->pad_pressed_BA & 0x4000))
        {
            if (wp->pad_pressed_BA & 0x10)
            {
                wp->choice_71 = wp->pos_14[2] >> 4;
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 0x100010) == 0x10)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[2] >> 4;
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x40)
            {
                wp->choice_71 = wp->pos_14[2] & 0xF;
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 0x400040) == 0x40)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[2] & 0xF;
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x80)
            {
                wp->choice_71 = wp->pos_14[1] >> 4;
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 0x800080) == 0x80)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[1] >> 4;
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x20)
            {
                wp->choice_71 = wp->pos_14[1] & 0xF;
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 0x200020) == 0x20)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[1] & 0xF;
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
        }
        wp->pos_14[3] = 0x60;
        wp->bright_78 += 0x30;
        wp->pos_74 = wp->pos_14 + 3;
        wp->flags_0 |= 0x800000;
        if (old != (sint8)wp->choice_71)
        {
            Sound_call(0x81, 1, 0);
        }
    }
    wp->bright_78 += 0x50;
    wp->draw_no_73++;
    wp->pos_14 += 3;
}

sint32 Moji_cmd_select(MOJI_WORK *wp)
{
    uint8 *p;
    uint8 next;

    if (!(wp->flags_0 & 0x01000000))
    {
        wp->flags_0 = (wp->flags_0 | 0x01000000) & ~0x8000;
        wp->timer_4 = 5;
        if (wp->pos_6C[1] & 0x40)
        {
            if (wp->pos_6C[1] & 0x80)
            {
                wp->flags_0 |= 0x8000;
            }
            wp->choice_71 = wp->choice_prev_79;
        }
        else if (wp->pos_6C[1] & 0x20)
        {
            if (wp->pos_6C[1] & 0x80)
            {
                wp->flags_0 |= 0x8000;
            }
            wp->choice_71 = wp->choice_saved_7A[0];
        }
        else if (wp->pos_6C[1] & 0x10)
        {
            if (wp->pos_6C[1] & 0x80)
            {
                wp->flags_0 |= 0x8000;
            }
            wp->choice_71 = wp->choice_saved_7A[1];
        }
        else
        {
            if (wp->pos_6C[1] & 0x80)
            {
                wp->flags_0 |= 0x8000;
            }
            wp->choice_71 = wp->pos_6C[1] & 0x3F;
        }
    }
    wp->flags_0 = (wp->flags_0 | 0x10000000) & ~0x00400000;
    Moji_flag |= 0x40000;
    if (wp->timer_4 <= 0)
    {
        if (!(wp->flags_0 & 0x4000) || (sint8)wp->choice_71 == wp->num_72.skip - 1 ||
            (wp->pad_pressed_BA & 0x1000))
        {
            if ((wp->pad_pressed_BA & 0x4000) ||
                ((wp->pad_pressed_BA & 0x1000) && (wp->flags_0 & 0x8000)) ||
                ((wp->pad_pressed_BA & 8) && ((sint8 *)Game_work)[0] == 4))
            {
                if (((wp->pad_pressed_BA & 0x1000) && (wp->flags_0 & 0x8000)) ||
                    ((wp->pad_pressed_BA & 8) && ((sint8 *)Game_work)[0] == 4))
                {
                    wp->choice_71 = wp->num_72.count - 1;
                    Sound_call(0x83, 1, 0);
                }
                else
                {
                    Sound_call(0x82, 1, 0);
                }
                Moji_flag &= ~0xFF;
                if (wp->pos_6C[0] == 0xEA && (sint8)wp->choice_71 != 5 && (sint8)wp->choice_71 != 0)
                {
                    switch ((sint8)wp->choice_71)
                    {
                        case 1:
                            Sub_screen_sort_attack();
                            break;
                        case 2:
                            Sub_screen_sort_energy();
                            break;
                        case 3:
                            Sub_screen_sort_range();
                            break;
                        case 4:
                            Sub_screen_sort_rapid();
                            break;
                    }
                }
                else
                {
                    if (wp->pos_6C[0] == 0xE8)
                    {
                        Moji_flag |= 0x40000000 | Moji_list[(sint8)wp->choice_71];
                    }
                    else
                    {
                        Moji_flag |= 0x40000000 | wp->choice_71;
                    }
                    *wp->pos_74 = 0xED;
                    wp->timer_4 = 5;
                    wp->flags_0 = (wp->flags_0 | 0x400000) & 0xEEFF97FF;
                    next        = wp->pos_6C[(sint8)wp->choice_71 + 2];
                    if (wp->pos_6C[1] & 0x40)
                    {
                        wp->choice_prev_79 = wp->choice_71;
                        Moji_list_top_save = Moji_list_top;
                    }
                    if (wp->pos_6C[1] & 0x20)
                    {
                        wp->choice_saved_7A[0] = wp->choice_71;
                    }
                    if (wp->pos_6C[1] & 0x10)
                    {
                        wp->choice_saved_7A[1] = wp->choice_71;
                    }
                    if (next == 0xFF)
                    {
                        wp->pos_6C += wp->num_72.skip + 2;
                    }
                    else
                    {
                        wp->mes_no_C2 = next;
                        if (wp->base_44 != NULL)
                        {
                            p = wp->base_44 + ((uint16 *)wp->base_44)[next];
                        }
                        else
                        {
                            p = Moji_mes_tbl[next];
                        }
                        wp->pos_48         = p;
                        wp->pos_6C         = p;
                        wp->color_3E       = 0;
                        wp->color_start_3C = 0;
                        wp->num_72.skip    = 0;
                    }
                    wp->bright_78 = 0x80;
                    return 1;
                }
            }
        }
    }
    else
    {
        wp->timer_4--;
    }
    wp->bright_78 = 0x80;
    return 0;
}

void Moji_text_select(MOJI_WORK *wp)
{
    wp->pos_14 += wp->num_72.skip + 2;
}

sint32 Moji_cmd_fast_on(MOJI_WORK *wp)
{
    wp->flags_0 &= ~MOJI_FLAG_08000000;
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_exec(MOJI_WORK *wp)
{
    uint8 *p;
    uint8 id;
    uint8 index;

    p          = wp->pos_6C;
    id         = p[1];
    index      = p[2];
    wp->pos_6C = p + 3;
    if (wp->base_44 != 0)
    {
        MojiTaskExec((sint8)id, wp->base_44, index);
    }
    else
    {
        MojiTaskExec((sint8)id, Moji_mes_tbl[index], 0xFF);
    }
    return 1;
}

sint32 Moji_cmd_flag_on(MOJI_WORK *wp)
{
    Sce_flag_on(get_le16(wp->pos_6C + 1));
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_flag_off(MOJI_WORK *wp)
{
    Sce_flag_off(get_le16(wp->pos_6C + 1));
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_flag_branch(MOJI_WORK *wp)
{
    sint32 x;

    if (Sce_flag_test(get_le16(wp->pos_6C + 1)))
    {
        x = wp->pos_6C[3];
    }
    else
    {
        x = wp->pos_6C[4];
    }
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 5;
    }
    else
    {
        wp->mes_no_C2 = x;
        wp->pos_6C    = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        wp->pos_48    = wp->pos_6C;
    }
    return 1;
}

sint32 Moji_cmd_scroll(MOJI_WORK *wp)
{
    sint32 step;

    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = get_le16(wp->pos_6C + 1);
        wp->count_3B += 1;
    }
    wp->flags_0 |= 0x10000000;
    step = (sint8)wp->count_3B * 12;
    wp->timer_4 -= 1;
    if (wp->timer_4 < 0)
    {
        if (wp->timer_4 * wp->scroll_speed_3A < -step)
        {
            wp->choice_71    = 0;
            wp->num_72.count = 0;
            wp->draw_no_73   = 0;
            wp->count_3B     = 0;
            wp->scroll_38 += step;
            wp->flags_0 &= ~0x1000000;
            wp->pos_6C += 3;
            wp->pos_48         = wp->pos_6C;
            wp->color_start_3C = wp->color_3E;
        }
        else
        {
            wp->scroll_38 -= wp->scroll_speed_3A;
        }
    }
    return 0;
}

void Moji_text_space(MOJI_WORK *wp)
{
    wp->pos_10 += get_le16(wp->pos_14 + 1);
    wp->pos_14 += 3;
}

sint32 func_8005563C(MOJI_WORK *wp)
{
    wp->flags_0 |= MOJI_FLAG_20000000;
    wp->pos_6C += 1;
    return 1;
}

sint32 func_80055660(MOJI_WORK *wp)
{
    wp->flags_0 &= ~MOJI_FLAG_20000000;
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_key_wait(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = 10;
    }
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0)
    {
        if (!(wp->flags_0 & 0x40000) && !(wp->pad_held_B8 & 0xF000))
        {
            if ((Moji_timer & 0xF) < 8)
            {
                Print_page = 0;
                Print(((sint16)wp->win_x_8 + wp->win_w_7E * 12 - 4) |
                          (((sint16)wp->win_y_A + wp->win_h_7F * 12 - 4) << 9),
                      Moji_next_mark);
            }
        }
        else
        {
            Moji_flag |= 0x80000;
            wp->flags_0 &= ~0x1000000;
            wp->pos_6C += 1;
        }
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

sint32 Moji_cmd_voice_wait(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        wp->timer_4 = get_le16(wp->pos_6C + 1);
    }
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0 || !(wp->flags_0 & 0x40000))
    {
        wp->timer_4 = 0;
        wp->flags_0 &= ~0x11000000;
        wp->pos_6C += 3;
        return 1;
    }
    wp->timer_4 -= 1;
    return 0;
}

sint32 Moji_cmd_camera(MOJI_WORK *wp)
{
    sint32 vec[3];
    MOJI_POS pos;
    uint8 *state;
    PL_WORK *pl;

    state = Message_event;
    pl    = &Player_work;
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 |= 0x1000000;
        pos    = *Message_event_pos;
        vec[0] = Message_event_pos->x;
        vec[1] = Message_event_pos->y + (sint16)get_le16(wp->pos_6C + 9);
        vec[2] = Message_event_pos->z;
        if (Scene_work == 0)
        {
            Camera_move_set_pause(vec, get_le16(wp->pos_6C + 3),
                                  Calc_degree2(&pos, &pl->position) + get_le16(wp->pos_6C + 5),
                                  Camera_work.height_14 + get_le16(wp->pos_6C + 7));
        }
        else
        {
            Camera_move_set(vec, get_le16(wp->pos_6C + 3),
                            Calc_degree2(&pos, &pl->position) + get_le16(wp->pos_6C + 5),
                            Camera_work.height_14 + get_le16(wp->pos_6C + 7));
        }
        wp->flags_0 |= 0x10000;
        state[1] = get_le16(wp->pos_6C + 1);
    }
    wp->flags_0 |= 0x10000000;
    if (Camera_moving() == 0)
    {
        wp->flags_0 &= 0xEEFFFFFF;
        wp->pos_6C += 0xB;
        return 1;
    }
    return 0;
}

sint32 Moji_cmd_room_branch(MOJI_WORK *wp)
{
    sint32 x;

    if (((sint8 *)Game_work)[0x50] == wp->pos_6C[1] && ((sint8 *)Game_work)[0x51] == wp->pos_6C[2])
    {
        x = wp->pos_6C[3];
    }
    else
    {
        x = wp->pos_6C[4];
    }
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 5;
    }
    else
    {
        wp->mes_no_C2 = x;
        wp->pos_6C    = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        wp->pos_48    = wp->pos_6C;
    }
    return 1;
}

sint32 Moji_cmd_logo(MOJI_WORK *wp)
{
    uint32 id;

    if ((uint16)get_le16(wp->pos_6C + 1) != 0)
    {
        Game_logo_kill((sint16)get_le16(wp->pos_6C + 3));
    }
    else
    {
        id = get_le16(wp->pos_6C + 3);
        Game_logo_set(id, get_le32(wp->pos_6C + 5));
    }
    wp->pos_6C += 9;
    return 1;
}

sint32 Moji_cmd_window_close(MOJI_WORK *wp)
{
    if (wp->flags_0 & 0x4000000)
    {
        wp->flags_0 |= 0x100000;
        Moji_window_type_tbl[wp->win_type_7C](wp);
        return 0;
    }
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_camera_end(MOJI_WORK *wp)
{
    if (wp->flags_0 & 0x10000)
    {
        Camera_return_resume();
        wp->flags_0 &= ~0x10000;
    }
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_option_set(MOJI_WORK *wp)
{
    *Moji_var_tbl[wp->pos_6C[1]] = wp->pos_6C[2];
    wp->pos_6C += 3;
    return 1;
}

sint32 Moji_cmd_toggle(MOJI_WORK *wp)
{
    wp->flags_0 |= 0x404000;
    wp->num_72.count++;
    wp->pos_6C += 7;
    wp->repeat_BC = 0;
    return 1;
}

void Moji_text_toggle(MOJI_WORK *wp)
{
    sint16 old;

    wp->pos_14[7] = 0xED;
    wp->bright_78 = 0;
    if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73 && !(wp->flags_0 & 0xC00000))
    {
        old = (sint8)wp->choice_71;
        if (wp->pad_pressed_BA & 0x10)
        {
            wp->choice_71 = wp->pos_14[2] >> 4;
            wp->repeat_BC = 0;
        }
        else if ((*(uint32 *)&wp->pad_held_B8 & 0x100010) == 0x10)
        {
            if (wp->repeat_BC >= 13)
            {
                wp->choice_71 = wp->pos_14[2] >> 4;
                wp->repeat_BC = 12;
            }
            else
            {
                wp->repeat_BC++;
            }
        }
        else if (wp->pad_pressed_BA & 0x40)
        {
            wp->choice_71 = wp->pos_14[2] & 0xF;
            wp->repeat_BC = 0;
        }
        else if ((*(uint32 *)&wp->pad_held_B8 & 0x400040) == 0x40)
        {
            if (wp->repeat_BC >= 13)
            {
                wp->choice_71 = wp->pos_14[2] & 0xF;
                wp->repeat_BC = 12;
            }
            else
            {
                wp->repeat_BC++;
            }
        }
        else if (wp->pad_pressed_BA & 0x80)
        {
            wp->repeat_BC = 0;
            if ((sint8)wp->choice_71 != wp->num_72.skip - 1)
            {
                if (*Moji_var_tbl[wp->pos_14[3]] == 1)
                {
                    Sound_call(0x82, 1, 0);
                }
                *Moji_var_tbl[wp->pos_14[3]] = 0;
            }
        }
        else if (wp->pad_pressed_BA & 0x20)
        {
            wp->repeat_BC = 0;
            if ((sint8)wp->choice_71 != wp->num_72.skip - 1)
            {
                if (*Moji_var_tbl[wp->pos_14[3]] == 0)
                {
                    Sound_call(0x82, 1, 0);
                }
                *Moji_var_tbl[wp->pos_14[3]] = 1;
            }
        }
        else if (wp->pad_pressed_BA & 0x4000)
        {
            *Moji_var_tbl[wp->pos_14[3]] ^= 1;
            if ((sint8)wp->choice_71 != wp->num_72.skip - 1)
            {
                Sound_call(0x82, 1, 0);
                wp->pad_pressed_BA &= ~0x4000;
            }
        }
        if (wp->base_44 != NULL)
        {
            MojiTaskExec(wp->pos_14[4], wp->base_44, wp->pos_14[*Moji_var_tbl[wp->pos_14[3]] + 5]);
        }
        else
        {
            MojiTaskExec(wp->pos_14[4], Moji_mes_tbl[wp->pos_14[*Moji_var_tbl[wp->pos_14[3]] + 5]],
                         0xFF);
        }
        wp->pos_14[7] = 0x60;
        wp->pos_74    = wp->pos_14 + 7;
        wp->bright_78 += 0; // retail reloads and stores bright_78 here
        wp->flags_0 |= 0x800000;
        if (old != (sint8)wp->choice_71)
        {
            Sound_call(0x81, 1, 0);
        }
    }
    wp->bright_78 += 0x80;
    wp->draw_no_73++;
    wp->pos_14 += 7;
}

void Moji_text_option_bright(MOJI_WORK *wp)
{
    if (*Moji_var_tbl[wp->pos_14[1]] == wp->pos_14[2])
    {
        wp->bright_78 = 0x80;
    }
    else
    {
        wp->bright_78 = 0x40;
    }
    wp->pos_14 += 3;
}

sint32 Moji_cmd_newline_n(MOJI_WORK *wp)
{
    wp->count_3B += 1;
    wp->pos_6C += 2;
    return 1;
}

void Moji_text_newline_n(MOJI_WORK *wp)
{
    wp->pos_10 = wp->win_x_8;
    wp->pos_12 += wp->pos_14[1];
    wp->color_3E = wp->color_line_70;
    wp->pos_14 += 2;
}

void Moji_text_bright(MOJI_WORK *wp)
{
    wp->bright_78 = wp->pos_14[1];
    wp->pos_14 += 2;
}

sint32 Moji_cmd_life_refill(MOJI_WORK *wp)
{
    if (Pl_life_refill(1) != 0)
    {
        wp->pos_6C += 1;
        return 1;
    }
    return 0;
}

sint32 Moji_cmd_energy_refill(MOJI_WORK *wp)
{
    if (Pl_energy_refill(1) != 0)
    {
        wp->pos_6C += 1;
        return 1;
    }
    return 0;
}

sint32 Moji_cmd_gauge_hold_end(MOJI_WORK *wp)
{
    if (Gauge_hold_end(1) != 0)
    {
        wp->pos_6C += 1;
        return 1;
    }
    return 0;
}

sint32 Moji_cmd_refill_branch(MOJI_WORK *wp)
{
    uint8 a;
    uint8 b;
    sint32 x;

    a = Gauge_hold_end(0);
    b = Pl_energy_refill(0);
    if (a == 0)
    {
        if (b == 0)
        {
            x = wp->pos_6C[1];
        }
        else
        {
            x = wp->pos_6C[2];
        }
    }
    else if (b == 0)
    {
        x = wp->pos_6C[3];
    }
    else
    {
        x = wp->pos_6C[4];
    }
    wp->timer_4 = 5;
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 5;
    }
    else
    {
        wp->mes_no_C2 = x;
        if (wp->base_44 != 0)
        {
            wp->pos_6C = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        }
        else
        {
            wp->pos_6C = wp->pos_48 = Moji_mes_tbl[(uint8)x];
        }
        wp->color_3E       = 0;
        wp->color_start_3C = 0;
        wp->num_72.count   = 0;
    }
    return 1;
}

void Moji_text_list_item(MOJI_WORK *wp)
{
    if (Moji_shop_kind == 0)
    {
        Moji_item = Moji_list[Moji_list_top + (sint8)wp->choice_71];
    }
    else
    {
        Moji_item = Moji_list[Moji_list_top + (sint8)wp->choice_71] + 0x20;
    }
    if (wp->flags_0 & 0x2000)
    {
        if (wp->base_44 != 0)
        {
            MojiTaskExec(wp->pos_14[1], wp->base_44,
                         (uint8)(wp->pos_14[2] + Moji_list[Moji_list_top + (sint8)wp->choice_71]));
        }
        else
        {
            MojiTaskExec(wp->pos_14[1],
                         Moji_mes_tbl[wp->pos_14[2] + Moji_list[Moji_list_top +
                                                                (sint8)wp->choice_71]],
                         0xFF);
        }
    }
    wp->pos_14 += 3;
}

void Moji_text_choice_msg(MOJI_WORK *wp)
{
    if (wp->base_44 != 0)
    {
        MojiTaskExec(wp->pos_14[1], wp->base_44, (uint8)(wp->pos_14[2] + wp->choice_71));
    }
    else
    {
        MojiTaskExec(wp->pos_14[1], Moji_mes_tbl[wp->pos_14[2] + (sint8)wp->choice_71], 0xFF);
    }
    wp->pos_14 += 3;
}

void Moji_text_list_choice_msg(MOJI_WORK *wp)
{
    if (wp->base_44 != 0)
    {
        MojiTaskExec(wp->pos_14[1], wp->base_44,
                     (uint8)(wp->pos_14[2] + Moji_list[(sint8)wp->choice_71 + Moji_list_top]));
    }
    else
    {
        MojiTaskExec(
            wp->pos_14[1],
            Moji_mes_tbl[wp->pos_14[2] + ((sint8 *)Moji_list)[(sint8)wp->choice_71 +
                                                              Moji_list_top]],
            0xFF);
    }
    wp->pos_14 += 3;
}

void Moji_text_parts_msg(MOJI_WORK *wp)
{
    if (wp->base_44 != 0)
    {
        MojiTaskExec(wp->pos_14[1], wp->base_44,
                     (uint8)(wp->pos_14[2] +
                             ((uint8 *)&Player_work)[(sint8)wp->choice_71 + Moji_list_top + 0x454] -
                             1));
    }
    else
    {
        MojiTaskExec(wp->pos_14[1],
                     D_8008CAC8[wp->pos_14[2] +
                                ((uint8 *)&Player_work)[(sint8)wp->choice_71 + Moji_list_top +
                                                        0x454]],
                     0xFF);
    }
    wp->pos_14 += 3;
}

void Moji_text_equip_msg(MOJI_WORK *wp)
{
    if (wp->base_44 != 0)
    {
        MojiTaskExec(
            wp->pos_14[1], wp->base_44,
            (uint8)(wp->pos_14[2] + ((uint8 *)&Player_work)[0x450 + (sint8)wp->choice_71] - 1));
    }
    else
    {
        MojiTaskExec(wp->pos_14[1],
                     D_8008CAC8[wp->pos_14[2] + ((uint8 *)&Player_work)[0x450 +
                                                                        (sint8)wp->choice_71]],
                     0xFF);
    }
    wp->pos_14 += 3;
}

sint32 Moji_cmd_list_choice(MOJI_WORK *wp)
{
    wp->pos_6C[5] = D_800987F8;
    if (Moji_shop_kind == 0)
    {
        Moji_item = Moji_list[Moji_list_top + wp->num_72.skip];
    }
    else
    {
        Moji_item = Moji_list[Moji_list_top + wp->num_72.skip] + 0x20;
    }
    wp->flags_0 |= 0x402000;
    wp->num_72.count++;
    wp->pos_6C += 3;
    wp->repeat_BC = 0;
    return 1;
}

void Moji_text_list_choice(MOJI_WORK *wp)
{
    sint16 old;
    sint32 decided;

    wp->pos_14[3] = 0xED;
    decided       = 0;
    wp->bright_78 = 0;
    if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73)
    {
        if (!(wp->flags_0 & 0xC00000))
        {
            old = (sint8)wp->choice_71;
            if (!(wp->pad_pressed_BA & 0x4000))
            {
                if (wp->pad_pressed_BA & 0x1000)
                {
                    decided            = 1;
                    wp->pad_held_B8    = 0;
                    wp->pad_pressed_BA = 0;
                    Sound_call(0x83, 1, 0);
                }
                else if (wp->pad_pressed_BA & 0x10)
                {
                    wp->choice_71 = wp->pos_14[2] >> 4;
                    wp->repeat_BC = 0;
                    if ((uint32)Moji_list_count >= 6 && old == (sint8)wp->choice_71 &&
                        Moji_list_top != 0)
                    {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top--;
                    }
                }
                else if ((*(uint32 *)&wp->pad_held_B8 & 0x100010) == 0x10)
                {
                    if (wp->repeat_BC >= 13)
                    {
                        wp->choice_71 = wp->pos_14[2] >> 4;
                        wp->repeat_BC = 12;
                        if ((uint32)Moji_list_count >= 6 && old == (sint8)wp->choice_71 &&
                            Moji_list_top != 0)
                        {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top--;
                        }
                    }
                    else
                    {
                        wp->repeat_BC++;
                    }
                }
                else if (wp->pad_pressed_BA & 0x40)
                {
                    wp->choice_71 = wp->pos_14[2] & 0xF;
                    wp->repeat_BC = 0;
                    if ((uint32)Moji_list_count >= 6 && old == (sint8)wp->choice_71 &&
                        Moji_list_top < (uint32)Moji_list_count - 5)
                    {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top++;
                    }
                }
                else if ((*(uint32 *)&wp->pad_held_B8 & 0x400040) == 0x40)
                {
                    if (wp->repeat_BC >= 13)
                    {
                        wp->choice_71 = wp->pos_14[2] & 0xF;
                        wp->repeat_BC = 12;
                        if ((uint32)Moji_list_count >= 6 && old == (sint8)wp->choice_71 &&
                            Moji_list_top < (uint32)Moji_list_count - 5)
                        {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top++;
                        }
                    }
                    else
                    {
                        wp->repeat_BC++;
                    }
                }
                else if (wp->pad_pressed_BA & 0x80)
                {
                    wp->choice_71 = wp->pos_14[1] >> 4;
                    wp->repeat_BC = 0;
                }
                else if ((*(uint32 *)&wp->pad_held_B8 & 0x800080) == 0x80)
                {
                    if (wp->repeat_BC >= 13)
                    {
                        wp->choice_71 = wp->pos_14[1] >> 4;
                        wp->repeat_BC = 12;
                    }
                    else
                    {
                        wp->repeat_BC++;
                    }
                }
                else if (wp->pad_pressed_BA & 0x20)
                {
                    wp->choice_71 = wp->pos_14[1] & 0xF;
                    wp->repeat_BC = 0;
                }
                else if ((*(uint32 *)&wp->pad_held_B8 & 0x200020) == 0x20)
                {
                    if (wp->repeat_BC >= 13)
                    {
                        wp->choice_71 = wp->pos_14[1] & 0xF;
                        wp->repeat_BC = 12;
                    }
                    else
                    {
                        wp->repeat_BC++;
                    }
                }
            }
            wp->pos_74 = wp->pos_14 + 3;
            wp->flags_0 |= 0x800000;
            if (old != (sint8)wp->choice_71)
            {
                Sound_call(0x81, 1, 0);
            }
            if ((uint32)Moji_list_count >= 6)
            {
                Game_logo_kill(0);
                Game_logo_kill(1);
                if (!decided)
                {
                    if (Moji_list_top != 0 && Moji_list_count - 5 != Moji_list_top)
                    {
                        Game_logo_set(0, 0x20003);
                        Game_logo_set(1, 0x20004);
                    }
                    else if (Moji_list_top != 0)
                    {
                        Game_logo_set(0, 0x20003);
                    }
                    else if (Moji_list_count - 5 != Moji_list_top)
                    {
                        Game_logo_set(0, 0x20004);
                    }
                }
            }
        }
        if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73)
        {
            wp->bright_78 += 0x30;
            wp->pos_14[3] = 0x60;
        }
    }
    if (Moji_shop_kind == 0)
    {
        Moji_item = Moji_list[Moji_list_top + (sint8)wp->draw_no_73];
    }
    else
    {
        Moji_item = Moji_list[Moji_list_top + (sint8)wp->draw_no_73] + 0x20;
    }
    wp->pos_14[5] = D_800987F8;
    wp->bright_78 += 0x50;
    wp->draw_no_73++;
    wp->pos_14 += 3;
    if (decided)
    {
        if (wp->base_44 != NULL)
        {
            MojiTaskExec(Moji_list_task, wp->base_44, Moji_list_mes);
        }
        else
        {
            MojiTaskExec(Moji_list_task, Moji_mes_tbl[Moji_list_mes], 0xFF);
        }
    }
}

// Player_work +0xB0 is signed; the HP table index is 0x85 - n. The list append is written out in
// each branch (no goto), so loop.c keeps the constant 1 unhoisted. Each script arm stores pos_48
// itself: jump2 then cross-jumps that store into a new label, which its "other jump to the same
// label" search never visits, so the two base_44 paths stay separate as in retail. The unused
// 8-byte local gives the 0x40 frame.
sint32 Moji_cmd_shop_list(MOJI_WORK *wp)
{
    uint8 *have;
    uint8 *seen;
    uint32 base;
    sint32 i;
    sint32 n;
    sint32 unused[2];
    uint8 index;
    uint8 *script;

    base            = Moji_shop_flag_tbl[Moji_shop_kind];
    Moji_list_count = 0;
    Moji_list_top   = Moji_list_top_save;
    have            = &Sce_flag[base >> 3];
    seen            = &Sce_flag[(sint32)(base - 0x80) >> 3];
    if (Player_work.life_max >= 0xA0)
    {
        Shop_parts_price_tbl[0x23] = Shop_life_price_max;
    }
    else
    {
        Shop_parts_price_tbl[0x23] =
            Shop_parts_price_tbl[0x85 - (0xA0 - Player_work.life_max) / 16];
    }
    if (MOJI_GAME->life_refill_max >= 0x12)
    {
        Shop_parts_price_tbl[0x25] = Shop_stock_price_max;
    }
    else
    {
        Shop_parts_price_tbl[0x25] = Shop_stock_price_tbl[MOJI_GAME->life_refill_max];
    }
    for (i = 0; i < Moji_shop_count_tbl[Moji_shop_kind]; i++)
    {
        if (Sce_flag_test(0x2EE) == 0)
        {
            if (!((seen[i >> 3] | ~have[i >> 3]) & (0x80 >> (i & 7))))
            {
                Moji_list[Moji_list_count] = i;
                Moji_list_count++;
            }
            else if (Moji_shop_kind == 1)
            {
                if (i == 3)
                {
                    if (Player_work.life_max != 0xA0)
                    {
                        Moji_list[Moji_list_count] = i;
                        Moji_list_count++;
                    }
                }
                else if (i == 5 && MOJI_GAME->life_refill_max != 0 &&
                         MOJI_GAME->life_refill_max < 0x63)
                {
                    Moji_list[Moji_list_count] = i;
                    Moji_list_count++;
                }
            }
        }
        else if (seen[i >> 3] & have[i >> 3] & (0x80 >> (i & 7)))
        {
            if (Moji_shop_kind == 1)
            {
                Moji_list[Moji_list_count] = i;
                n                          = Moji_list_count++;
                if (i < 0x20 || (uint32)(i - 0x24) < 0x14 || (uint32)(i - 0x4C) < 5)
                {
                    Moji_list_count = n;
                }
            }
            else
            {
                Moji_list[Moji_list_count] = i;
                Moji_list_count++;
            }
        }
    }
    if (Moji_list_count != 0)
    {
        if ((uint32)Moji_list_count < 5)
        {
            index = (wp->pos_6C - Moji_list_count)[7];
            if (index == 0xFF)
            {
                wp->pos_6C += 7;
            }
            else
            {
                wp->mes_no_C2 = index;
                if (wp->base_44 != NULL)
                {
                    script     = wp->base_44 + ((uint16 *)wp->base_44)[index];
                    wp->pos_48 = script;
                }
                else
                {
                    script     = Moji_mes_tbl[index];
                    wp->pos_48 = script;
                }
                wp->pos_6C         = script;
                wp->color_3E       = 0;
                wp->color_start_3C = 0;
                wp->num_72.count   = 0;
            }
        }
        else
        {
            wp->pos_6C += 7;
        }
    }
    else
    {
        index = wp->pos_6C[2];
        if (index == 0xFF)
        {
            wp->pos_6C += 7;
        }
        else
        {
            wp->mes_no_C2 = index;
            if (wp->base_44 != NULL)
            {
                script     = wp->base_44 + ((uint16 *)wp->base_44)[index];
                wp->pos_48 = script;
            }
            else
            {
                script     = Moji_mes_tbl[index];
                wp->pos_48 = script;
            }
            wp->pos_6C         = script;
            wp->color_3E       = 0;
            wp->color_start_3C = 0;
            wp->num_72.count   = 0;
        }
    }
    return 1;
}

sint32 Moji_cmd_exec_if(MOJI_WORK *wp)
{
    uint8 *p;
    uint8 id;
    uint8 index;
    uint8 flag;

    p          = wp->pos_6C;
    id         = p[2];
    index      = p[3];
    flag       = p[1];
    wp->pos_6C = p + 4;
    if ((uint8)Moji_flag == flag)
    {
        if (wp->base_44 != 0)
        {
            MojiTaskExec((sint8)id, wp->base_44, index);
        }
        else
        {
            MojiTaskExec((sint8)id, Moji_mes_tbl[index], 0xFF);
        }
    }
    return 1;
}

// Copies the money (Game_work+0x1C) into money_40.
sint32 Moji_cmd_money_get(MOJI_WORK *wp)
{
    wp->money_40 = Game_work[7];
    wp->pos_6C += 1;
    return 1;
}

// The text twin: copies the money and writes it as digits.
void Moji_text_money(MOJI_WORK *wp)
{
    wp->money_40 = Game_work[7];
    wp->pos_14 += 1;
    num_to_text(0, wp->money_40, wp->pos_14);
}

sint32 Moji_cmd_option_exec(MOJI_WORK *wp)
{
    uint8 *p;
    uint8 a;
    uint8 b;
    uint8 c;
    uint8 d;

    p          = wp->pos_6C;
    a          = p[1];
    b          = p[2];
    c          = p[3];
    d          = p[4];
    wp->pos_6C = p + 5;
    if (*Moji_var_tbl[a] == b)
    {
        if (wp->base_44 != 0)
        {
            MojiTaskExec((sint8)c, wp->base_44, d);
        }
        else
        {
            MojiTaskExec((sint8)c, Moji_mes_tbl[d], 0xFF);
        }
    }
    return 1;
}

sint32 Moji_cmd_shop_check(MOJI_WORK *wp)
{
    Moji_shop_item = Moji_list[Moji_list_top + (sint8)wp->choice_71] + wp->pos_6C[1];
    if (Sce_flag_test(0x2EE) == 0 && Money_check(-Shop_parts_price_tbl[Moji_shop_item]) != 0)
    {
        Moji_shop_can_buy = 1;
    }
    else
    {
        Moji_shop_can_buy = 0;
    }
    wp->pos_6C += 2;
    return 1;
}

sint32 Moji_cmd_shop_trade(MOJI_WORK *wp)
{
    uint8 *next;

    if (Sce_flag_test(0x2EE) != 0)
    {
        Money_add(Shop_parts_price_tbl[Moji_shop_item] >> 2, 0, 0);
        Sce_flag_off(Moji_shop_item | 0x500);
        Sub_screen_rb_parts_set();
    }
    else
    {
        Money_add(-Shop_parts_price_tbl[Moji_shop_item], 0, 0);
        if (Moji_shop_item == 0x23)
        {
            // Player_work + 0xB0 (not yet named in PL_WORK)
            Player_work.life = Player_work.life_max += 0x10;
            Pl_life_refill(1);
        }
        else if (Moji_shop_item == 0x24)
        {
            MOJI_GAME->life_refill_max = MOJI_GAME->life_refill = 3;
        }
        else if (Moji_shop_item == 0x25)
        {
            next                   = &MOJI_GAME->life_refill_max;
            MOJI_GAME->life_refill = ++*next;
        }
        Sce_flag_on(Moji_shop_item | 0x500);
    }
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_jump(MOJI_WORK *wp)
{
    sint32 x;

    if (wp->pos_6C[0] == 0xD5)
    {
        x = wp->pos_6C[rand() % (sint32)wp->pos_6C[1] + 2];
    }
    else
    {
        x = wp->pos_6C[2];
    }
    if ((uint8)x == 0xFF)
    {
        if (wp->pos_6C[0] == 0xD5)
        {
            wp->pos_6C += wp->pos_6C[1] + 2;
        }
        else
        {
            wp->pos_6C += 3;
        }
    }
    else
    {
        wp->mes_no_C2 = x;
        if (wp->base_44 != 0)
        {
            wp->pos_6C = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        }
        else
        {
            wp->pos_6C = wp->pos_48 = Moji_mes_tbl[(uint8)x];
        }
        wp->color_3E       = 0;
        wp->color_start_3C = 0;
        wp->num_72.count   = 0;
    }
    return 1;
}

void Moji_text_jump(MOJI_WORK *wp)
{
    uint8 *p = wp->pos_14;

    if (p[0] == 0xD5)
    {
        wp->pos_14 = p + (p[1] + 2);
    }
    else
    {
        wp->pos_14 = p + 3;
    }
}

void Moji_text_price(MOJI_WORK *wp)
{
    if (Sce_flag_test(0x2EE) != 0)
    {
        if (Moji_shop_kind == 0)
        {
            num_to_text(0,
                        Shop_parts_price_tbl[Moji_list[Moji_list_top +
                                                       (sint8)wp->draw_no_73 - 1]] >> 2,
                        wp->pos_14 + 1);
        }
        else
        {
            num_to_text(0,
                        Shop_item_price_tbl[Moji_list[Moji_list_top +
                                                      (sint8)wp->draw_no_73 - 1]] >> 2,
                        wp->pos_14 + 1);
        }
    }
    else if (Moji_shop_kind == 0)
    {
        num_to_text(0, Shop_parts_price_tbl[Moji_list[Moji_list_top + (sint8)wp->draw_no_73 - 1]],
                    wp->pos_14 + 1);
    }
    else
    {
        num_to_text(0, Shop_item_price_tbl[Moji_list[Moji_list_top + (sint8)wp->draw_no_73 - 1]],
                    wp->pos_14 + 1);
    }
    wp->pos_14 += 1;
}

sint32 Moji_cmd_item_msg(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 1);
    wp->pos_6C                      = Moji_item_name_tbl[Moji_item];
    return 1;
}

void Moji_text_item_msg(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 1);
    wp->pos_14                      = Moji_item_name_tbl[Moji_item];
}

// Branches to message byte 1 when Game_work+0x7C is full (equals +0x7D), else byte 2.
sint32 Moji_cmd_full_branch(MOJI_WORK *wp)
{
    sint32 x;

    if (MOJI_GAME->life_refill_max == MOJI_GAME->life_refill)
    {
        x = wp->pos_6C[1];
    }
    else
    {
        x = wp->pos_6C[2];
    }
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 3;
    }
    else
    {
        wp->mes_no_C2 = x;
        if (wp->base_44 != 0)
        {
            wp->pos_6C = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        }
        else
        {
            wp->pos_6C = wp->pos_48 = Moji_mes_tbl[(uint8)x];
        }
        wp->color_3E       = 0;
        wp->color_start_3C = 0;
        wp->num_72.count   = 0;
    }
    return 1;
}

// Branches on whether the money covers filling +0x7C up to +0x7D at 10 each: byte 1 if it does,
// byte 3 if not but light >= 0x80 and there is some money, else byte 2.
sint32 Moji_cmd_fill_cost_branch(MOJI_WORK *wp)
{
    sint32 x;

    if (Money_check(-((MOJI_GAME->life_refill_max - MOJI_GAME->life_refill) * 10)) == 0)
    {
        x = wp->pos_6C[1];
    }
    else if (MOJI_GAME->light >= 0x80 && Money_check(-1) == 0)
    {
        x = wp->pos_6C[3];
    }
    else
    {
        x = wp->pos_6C[2];
    }
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 4;
    }
    else
    {
        wp->mes_no_C2 = x;
        if (wp->base_44 != 0)
        {
            wp->pos_6C = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        }
        else
        {
            wp->pos_6C = wp->pos_48 = Moji_mes_tbl[(uint8)x];
        }
        wp->color_3E       = 0;
        wp->color_start_3C = 0;
        wp->num_72.count   = 0;
    }
    return 1;
}

// Fills +0x7C up to +0x7D and pays for it: 10 each (byte 1 == 0), or all the money.
sint32 Moji_cmd_fill_pay(MOJI_WORK *wp)
{
    uint8 *next;

    if (wp->pos_6C[1] == 0)
    {
        next = &MOJI_GAME->life_refill_max;
        Money_add(-((*next - MOJI_GAME->life_refill) * 10), 0, 0);
        MOJI_GAME->life_refill = *next;
    }
    else
    {
        Money_add(-MOJI_GAME->money, 0, 0);
        MOJI_GAME->life_refill = MOJI_GAME->life_refill_max;
    }
    wp->pos_6C += 2;
    return 1;
}

// Writes the cost of filling +0x7C up to +0x7D (10 each) as digits.
void Moji_text_fill_cost(MOJI_WORK *wp)
{
    num_to_text(1, (MOJI_GAME->life_refill_max - MOJI_GAME->life_refill) * 10, ++wp->pos_14);
}

sint32 Moji_cmd_item_get(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 1);
    Sce_flag_on(Moji_item | 0x500);
    wp->pos_6C = Moji_item_name_tbl[Moji_item];
    return 1;
}

void Moji_text_item_get(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 1);
    wp->pos_14                      = Moji_item_name_tbl[Moji_item];
}

sint32 Moji_cmd_item_call(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 2);
    wp->pos_6C                      = Moji_item_name_tbl[wp->pos_6C[1]];
    return 1;
}

void Moji_text_item_call(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 2);
    wp->pos_14                      = Moji_item_name_tbl[wp->pos_14[1]];
}

sint32 Moji_cmd_money_add(MOJI_WORK *wp)
{
    Money_add(Moji_amount, 0, 0);
    wp->pos_6C += 1;
    return 1;
}

sint32 Moji_cmd_money_sub(MOJI_WORK *wp)
{
    Money_add(-Moji_amount, 0, 0);
    wp->pos_6C += 1;
    return 1;
}

void Moji_text_amount(MOJI_WORK *wp)
{
    wp->pos_14 += 1;
    num_to_text(1, Moji_amount, wp->pos_14);
}

sint32 Moji_cmd_list_bits(MOJI_WORK *wp)
{
    sint32 count;
    uint32 i;
    sint32 x;
    uint8 *flags;

    flags = Sce_flag_318;
    count = 0;
    for (i = 0; i < 8; i++)
    {
        if (*flags & (0x80 >> i))
        {
            Moji_list[count++] = i;
        }
    }
    Moji_list[count] = 8;
    x                = wp->pos_6C[count];
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 9;
    }
    else
    {
        wp->mes_no_C2 = x;
        if (wp->base_44 != 0)
        {
            wp->pos_6C = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        }
        else
        {
            wp->pos_6C = wp->pos_48 = Moji_mes_tbl[(uint8)x];
        }
        wp->color_3E       = 0;
        wp->color_start_3C = 0;
        wp->num_72.count   = 0;
    }
    return 1;
}

sint32 Moji_cmd_list_call(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 2);
    wp->pos_6C                      = Moji_area_name_tbl[Moji_list[wp->pos_6C[1]]];
    return 1;
}

void Moji_text_list_call(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 2);
    wp->pos_14                      = Moji_area_name_tbl[Moji_list[wp->pos_14[1]]];
}

sint32 Moji_cmd_list_pick(MOJI_WORK *wp)
{
    uint32 index;

    index = Moji_flag & 0xFF;
    Moji_flag &= ~0xFF;
    Moji_flag |= Moji_list[index];
    wp->pos_6C += 1;
    return 1;
}

// Puts the three letters of a ranking record's name (record Moji_weapon) into the command's own
// bytes, for the text that follows.
sint32 Moji_cmd_ranking_name(MOJI_WORK *wp)
{
    uint32 i;

    for (i = 0; i < 3; i++)
    {
        wp->pos_6C[i + 1] = (MOJI_GAME->ranking + Moji_weapon)->name[i];
    }
    wp->pos_6C += 1;
    return 1;
}

void Moji_text_time(MOJI_WORK *wp)
{
    uint8 *p;

    p = wp->pos_14;
    if (p[1] == 0)
    {
        time_to_text(Moji_time, p + 3);
    }
    else if (p[1] == 1)
    {
        time_to_text(MOJI_GAME->ranking[p[2]].score, p + 3);
    }
    else if (p[1] == 2)
    {
        num2_to_text(MOJI_GAME->ranking[p[2]].score, p + 8);
        wp->pos_14[3] = 0xC6;
        wp->pos_14[4] = 0xC6;
        wp->pos_14[5] = 0xC6;
        wp->pos_14[6] = 0xC6;
        wp->pos_14[7] = 0xC6;
    }
    else if (p[1] == 3)
    {
        num2_to_text(Moji_num2, p + 8);
        wp->pos_14[3] = 0xC6;
        wp->pos_14[4] = 0xC6;
        wp->pos_14[5] = 0xC6;
        wp->pos_14[6] = 0xC6;
        wp->pos_14[7] = 0xC6;
    }
    else if (p[1] == 4)
    {
        wp->pos_14[3]  = Clear_time_label[0];
        wp->pos_14[4]  = Clear_time_label[1];
        wp->pos_14[5]  = Clear_time_label[2];
        wp->pos_14[6]  = Clear_time_label[3];
        wp->pos_14[7]  = Clear_time_label[4];
        wp->pos_14[8]  = Clear_time_label[5];
        wp->pos_14[9]  = Clear_time_label[6];
        wp->pos_14[10] = Clear_time_label[7];
    }
    wp->pos_14 += 3;
}

// The name being entered sits in 3-byte records just before the script pointer.
#define NAME_REC(wp, i) ((wp)->pos_6C - ((wp)->num_72.skip - (i)) * 3)
#define NAME_CHAR(wp)   (*(sint16 *)(wp)->unk_86)

// Name entry. Retail's name pointer is the record itself (Game_work+0x84, value4 reached at +4 in
// the store), hence the cast and name[i + 2]. `wp->choice_71 = ++cur` (cur set twice, so GCC no
// longer knows it is a zero-extended byte) gives retail's cursor load order, and the left-arrow
// test reads a copy of the cursor shifted into the top byte (retail's sll 24 in the merge block).
sint32 Moji_cmd_name_entry(MOJI_WORK *wp)
{
    uint8 cur;
    sint32 cur_byte;
    uint32 held;
    uint16 done;
    uint16 i;
    uint16 *name;

    if (!(wp->flags_0 & 0x01000000))
    {
        wp->flags_0 |= 0x01000000;
        wp->repeat_BC   = 0;
        NAME_CHAR(wp)   = 0;
        wp->num_72.skip = wp->pos_6C[1];
        wp->draw_no_73  = 0;
        wp->choice_71   = 0;
        name_blink      = 0x60;
        name_blink_step = 2;
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[2] = Moji_name_char_tbl[0];
        }
    }
    done     = 0;
    cur      = wp->choice_71;
    cur_byte = cur << 24;
    held     = *(uint32 *)&wp->pad_held_B8;
    wp->flags_0 |= 0x10000000;
    if (held & 0x40200000)
    {
        wp->choice_71 = ++cur;
        if ((sint8)wp->choice_71 >= wp->num_72.skip)
        {
            wp->flags_0 &= ~0x01000000;
            name = (uint16 *)(MOJI_GAME->ranking + Moji_weapon);
            for (i = 0; i < wp->num_72.skip; i++)
            {
                name[i + 2] = NAME_REC(wp, i)[2];
            }
            done = 1;
        }
        else
        {
            for (i = 0; i < 0x25; i++)
            {
                if (NAME_REC(wp, (sint8)wp->choice_71)[2] == Moji_name_char_tbl[i])
                {
                    break;
                }
            }
            NAME_CHAR(wp) = i;
        }
        Sound_call(0x82, 1, 0);
    }
    else if (held & 0x10800000)
    {
        if (cur_byte != 0)
        {
            wp->choice_71 = cur - 1;
        }
        Sound_call(0x83, 1, 0);
        for (i = 0; i < 0x25; i++)
        {
            if (NAME_REC(wp, (sint8)wp->choice_71)[2] == Moji_name_char_tbl[i])
            {
                break;
            }
        }
        NAME_CHAR(wp) = i;
    }
    else if (wp->pad_pressed_BA & 0x10)
    {
        wp->repeat_BC = 0;
        NAME_CHAR(wp)++;
        Sound_call(0x81, 1, 0);
    }
    else if ((held & 0x100010) == 0x10)
    {
        if (wp->repeat_BC >= 13)
        {
            wp->repeat_BC = 12;
            NAME_CHAR(wp)++;
            Sound_call(0x81, 1, 0);
        }
        else
        {
            wp->repeat_BC++;
        }
    }
    else if (wp->pad_pressed_BA & 0x40)
    {
        wp->repeat_BC = 0;
        NAME_CHAR(wp)--;
        Sound_call(0x81, 1, 0);
    }
    else if ((held & 0x400040) == 0x40)
    {
        if (wp->repeat_BC >= 13)
        {
            wp->repeat_BC = 12;
            NAME_CHAR(wp)--;
            Sound_call(0x81, 1, 0);
        }
        else
        {
            wp->repeat_BC++;
        }
    }
    if (NAME_CHAR(wp) >= 0x25)
    {
        NAME_CHAR(wp) = 0;
    }
    if (NAME_CHAR(wp) < 0)
    {
        NAME_CHAR(wp) = 0x24;
    }
    if (done == 0)
    {
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[1] = 0x50;
        }
        NAME_REC(wp, (sint8)wp->choice_71)[2] = Moji_name_char_tbl[NAME_CHAR(wp)];
        NAME_REC(wp, (sint8)wp->choice_71)[1] = name_blink;
        name_blink += name_blink_step;
        if (name_blink == 0x90 || name_blink == 0x60)
        {
            name_blink_step = -name_blink_step;
        }
    }
    else
    {
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[1] = 0x80;
        }
        wp->pos_6C += 2;
    }
    wp->flags_0 |= 0x800000;
    return done;
}

sint32 Moji_cmd_level_label(MOJI_WORK *wp)
{
    uint16 *row;
    sint8 *level;
    uint8 *src;
    uint8 index;
    sint32 i;

    index = wp->pos_6C[1];
    row   = Weapon_price_tbl[Moji_weapon][index];
    if (Moji_weapon != 0)
    {
        level = &((sint8(*)[8])((uint8 *)&Player_work + 0x4FC))[Moji_weapon][index];
    }
    else
    {
        level = &((sint8 *)&Player_work + 0x4F4)[index];
    }
    if (row[0] == 0)
    {
        src = Moji_level_none;
    }
    else if (row[*level] == 0)
    {
        src = Moji_level_max;
    }
    else
    {
        Moji_level_digit = Moji_digit_tbl[*level + 1];
        src              = Moji_level_label;
    }
    for (i = 0; i < 8; i++)
    {
        wp->pos_6C[i + 2] = src[i];
    }
    wp->pos_6C += 2;
    return 1;
}

sint32 Moji_cmd_level_branch(MOJI_WORK *wp)
{
    uint16 *row;
    sint8 *level;
    uint8 *base;
    uint8 index;
    uint8 sel;

    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 5);
    index                           = wp->pos_6C[1];
    row                             = Weapon_price_tbl[Moji_weapon][index];
    if (Moji_weapon != 0)
    {
        level = &((sint8(*)[8])((uint8 *)&Player_work + 0x4FC))[Moji_weapon][index];
    }
    else
    {
        level = &((sint8 *)&Player_work + 0x4F4)[index];
    }
    if (row[0] == 0)
    {
        sel = wp->pos_6C[2];
        Moji_flag &= ~0x20000;
    }
    else if (row[*level] == 0)
    {
        sel = wp->pos_6C[3];
        Moji_flag &= ~0x20000;
    }
    else
    {
        sel = wp->pos_6C[4];
        Moji_flag |= 0x20000;
    }
    wp->mes_no_C2 = sel;
    base          = wp->base_44;
    wp->pos_6C    = base + ((uint16 *)base)[sel];
    return 1;
}

void Moji_text_level_branch(MOJI_WORK *wp)
{
    uint8 *base;

    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 5);
    base                            = wp->base_44;
    wp->pos_14                      = base + ((uint16 *)base)[wp->mes_no_C2];
}

// A menu item with a neighbour for each direction (bytes 1-4); the text twin moves the cursor.
sint32 Moji_cmd_grid_item(MOJI_WORK *wp)
{
    wp->flags_0 |= 0x400800;
    wp->num_72.count++;
    wp->pos_6C += 5;
    wp->repeat_BC = 0;
    Moji_flag3 &= ~(0x20000 << (wp - Moji_work));
    return 1;
}

// Draws a grid menu item and, on the cursor's item, moves it to bytes 1-4 (up, down, left,
// right) by the pad, with key repeat.
void Moji_text_grid_item(MOJI_WORK *wp)
{
    uint32 held;
    uint32 pressed;
    sint16 old;

    wp->pos_14[5] = 0xED;
    wp->bright_78 = 0;
    if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73 && !(wp->flags_0 & 0xC00000))
    {
        Moji_flag3 &= ~(0x20000 << (wp - Moji_work));
        old = (sint8)wp->choice_71;
        if ((sint32)Moji_work[0].flags_0 >= 0 && !((pressed = wp->pad_pressed_BA) & 0x4000))
        {
            if (pressed & 0x10)
            {
                wp->choice_71 = wp->pos_14[1];
                wp->repeat_BC = 0;
            }
            else if (((held = *(uint32 *)&wp->pad_held_B8) & 0x100010) == 0x10)
            {
                if (wp->repeat_BC < 13)
                {
                    wp->repeat_BC++;
                }
                else
                {
                    wp->choice_71 = wp->pos_14[1];
                    wp->repeat_BC = 12;
                }
            }
            else if (pressed & 0x40)
            {
                wp->choice_71 = wp->pos_14[2];
                wp->repeat_BC = 0;
            }
            else if ((held & 0x400040) == 0x40)
            {
                if (wp->repeat_BC < 13)
                {
                    wp->repeat_BC++;
                }
                else
                {
                    wp->choice_71 = wp->pos_14[2];
                    wp->repeat_BC = 12;
                }
            }
            else if (pressed & 0x80)
            {
                wp->choice_71 = wp->pos_14[3];
                wp->repeat_BC = 0;
            }
            else if ((held & 0x800080) == 0x80)
            {
                if (wp->repeat_BC < 13)
                {
                    wp->repeat_BC++;
                }
                else
                {
                    wp->choice_71 = wp->pos_14[3];
                    wp->repeat_BC = 12;
                }
            }
            else if (pressed & 0x20)
            {
                wp->choice_71 = wp->pos_14[4];
                wp->repeat_BC = 0;
            }
            else if ((held & 0x200020) == 0x20)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[4];
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
        }
        if (!(Moji_flag & 0x20000))
        {
            wp->pos_14[5] = 0x60;
        }
        else
        {
            wp->pos_14[5] = 0xED;
        }
        wp->bright_78 += 0x30;
        wp->pos_74 = wp->pos_14 + 5;
        wp->flags_0 |= 0x800000;
        if (old != (sint8)wp->choice_71)
        {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << (wp - Moji_work);
        }
    }
    wp->bright_78 += 0x50;
    wp->draw_no_73++;
    wp->pos_14 += 5;
}

// Waits for the grid menu: confirm puts 0x40000000 | cursor in Moji_flag, cancel 0x20000000 |
// the last item.
sint32 Moji_cmd_grid_wait(MOJI_WORK *wp)
{

    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 = (wp->flags_0 | 0x1000000) & ~0x8000;
        wp->timer_4 = 5;
    }
    wp->flags_0 &= ~0x400000;
    if (Moji_flag & 0x8000000)
    {
        Moji_flag |= 0x20000;
    }
    else
    {
        Moji_flag &= ~0x20000;
    }
    if (wp->timer_4 <= 0)
    {
        if (wp->pad_pressed_BA & 0x4000)
        {
            Moji_flag &= ~0xFF;
            Moji_flag |= 0x40000000 | wp->choice_71;
        }
        else if (wp->pad_pressed_BA & 0x1000)
        {
            Moji_flag &= ~0xFF;
            Moji_flag |= 0x20000000 | ((wp->num_72.skip - 1) & 0xFF);
        }
    }
    else
    {
        wp->timer_4--;
    }
    wp->bright_78 = 0x80;
    return 0;
}

sint32 Moji_cmd_ot_set(MOJI_WORK *wp)
{
    wp->ot_3D = wp->pos_6C[1];
    wp->pos_6C += 2;
    return 1;
}

sint32 Moji_cmd_flag_call(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 3);
    if (Sce_flag_test(get_le16(wp->pos_6C + 1)))
    {
        wp->pos_6C = D_8008BAA4[get_le16(wp->pos_6C + 1)];
    }
    else
    {
        wp->pos_6C = Moji_mes_empty;
    }
    return 1;
}

void Moji_text_flag_call(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 3);
    if (Sce_flag_test(get_le16(wp->pos_14 + 1)))
    {
        wp->pos_14 = D_8008BAA4[get_le16(wp->pos_14 + 1)];
    }
    else
    {
        wp->pos_14 = Moji_mes_empty;
    }
}

void Moji_text_locate(MOJI_WORK *wp)
{
    wp->pos_10 = get_le16(wp->pos_14 + 1);
    wp->pos_12 = get_le16(wp->pos_14 + 3);
    wp->pos_14 += 5;
}

sint32 Moji_cmd_list_clear(MOJI_WORK *wp)
{
    sint32 i;
    uint8 *p;
    uint8 value;

    value         = 0xFF;
    i             = 0x7F;
    Moji_list_top = 0;
    wp->pos_6C += 1;
    p = &Moji_list[0x7F];
    for (; i >= 0; i--)
    {
        *p-- = value;
    }
    return 1;
}

void Moji_text_list_from_flags(MOJI_WORK *wp)
{
    uint8 *bits;
    sint32 i;

    bits            = Sce_flag_540;
    Moji_list_count = 0;
    for (i = 0; i < 0x40; i++)
    {
        if (bits[i >> 3] & (0x80 >> (i & 7)))
        {
            Moji_list[Moji_list_count] = i;
            Moji_list_count++;
        }
    }
    for (i = Moji_list_count; i < 0x80; i++)
    {
        Moji_list[i] = 0xFF;
    }
    wp->pos_14++;
}

// A scrolling list item (clears the item picked for swapping).
sint32 Moji_cmd_scroll_item(MOJI_WORK *wp)
{
    wp->flags_0 |= 0x402800;
    wp->num_72.count++;
    wp->pos_6C += 5;
    wp->repeat_BC  = 0;
    Moji_swap_item = 0xFF;
    Moji_flag3 &= ~(0x20000 << (wp - Moji_work));
    return 1;
}

// The grid item for a list that scrolls by two rows at its ends; blinks the item picked for
// swapping.
void Moji_text_scroll_item(MOJI_WORK *wp)
{
    uint32 bit;
    sint16 old;

    if (Moji_swap_item == (sint8)wp->draw_no_73 + Moji_list_top && (Moji_timer & 1))
    {
        wp->pos_14[5] = 0x60;
        wp->bright_78 = 0x10;
    }
    else
    {
        wp->pos_14[5] = 0xED;
        wp->bright_78 = 0;
    }
    if ((sint8)wp->choice_71 == (sint8)wp->draw_no_73 && !(wp->flags_0 & 0xC00000))
    {
        bit = 0x20000 << (wp - Moji_work);
        Moji_flag3 &= ~bit;
        old = (sint8)wp->choice_71;
        if (!(wp->pad_pressed_BA & 0x4000))
        {
            if (wp->pad_pressed_BA & 0x10)
            {
                wp->choice_71 = wp->pos_14[1];
                wp->repeat_BC = 0;
                if (old == (sint8)wp->choice_71 && Moji_list_top != 0)
                {
                    Moji_flag3 |= bit;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top -= 2;
                }
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 1048592) == 0x10)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[1];
                    wp->repeat_BC = 12;
                    if (old == (sint8)wp->choice_71 && Moji_list_top != 0)
                    {
                        Moji_flag3 |= bit;
                        Sound_call(0x81, 1, 0);
                        Moji_list_top -= 2;
                    }
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x40)
            {
                wp->choice_71 = wp->pos_14[2];
                wp->repeat_BC = 0;
                if (old == (sint8)wp->choice_71 && Moji_list_top < Moji_weapon)
                {
                    Moji_flag3 |= bit;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top += 2;
                }
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 4194368) == 0x40)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[2];
                    wp->repeat_BC = 12;
                    if (old == (sint8)wp->choice_71 && Moji_list_top < Moji_weapon)
                    {
                        Moji_flag3 |= bit;
                        Sound_call(0x81, 1, 0);
                        Moji_list_top += 2;
                    }
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x80)
            {
                wp->choice_71 = wp->pos_14[3];
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 8388736) == 0x80)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[3];
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
            else if (wp->pad_pressed_BA & 0x20)
            {
                wp->choice_71 = wp->pos_14[4];
                wp->repeat_BC = 0;
            }
            else if ((*(uint32 *)&wp->pad_held_B8 & 2097184) == 0x20)
            {
                if (wp->repeat_BC >= 13)
                {
                    wp->choice_71 = wp->pos_14[4];
                    wp->repeat_BC = 12;
                }
                else
                {
                    wp->repeat_BC++;
                }
            }
        }
        wp->pos_14[5] = 0x60;
        wp->bright_78 = 0x30;
        wp->pos_74    = wp->pos_14 + 5;
        wp->flags_0 |= 0x800000;
        if (old != (sint8)wp->choice_71)
        {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << (wp - Moji_work);
        }
    }
    wp->bright_78 += 0x50;
    wp->draw_no_73++;
    wp->pos_14 += 5;
}

// Waits for the scrolling list: arrow logos while it can scroll, confirm puts the slot + 0x40
// in Moji_flag.
sint32 Moji_cmd_scroll_wait(MOJI_WORK *wp)
{
    uint32 slot;
    uint32 value;

    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0 = (wp->flags_0 | 0x1000000) & ~0x8000;
        wp->timer_4 = 5;
    }
    wp->flags_0 &= ~0x400000;
    if (wp->timer_4 <= 0)
    {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (wp->pad_pressed_BA & 0x4000)
        {
            Moji_flag &= ~0xFF;
            slot = Moji_list[Moji_list_top + (sint8)wp->choice_71];
            if (slot != 0xFF)
            {
                Moji_flag |= 0x40000000 | (uint8)(slot + 0x40);
            }
            else
            {
                Moji_flag |= 0x400000FF;
            }
        }
        else if (Moji_list_top != 0 && Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x2001A);
            Game_logo_set(1, 0x2001B);
        }
        else if (Moji_list_top != 0)
        {
            Game_logo_set(0, 0x2001A);
        }
        else if (Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x2001B);
        }
    }
    else
    {
        wp->timer_4 -= 1;
    }
    value = Moji_list[Moji_list_top + (sint8)wp->choice_71];
    if (value != 0xFF)
    {
        Moji_flag3 = (uint8)(value + 0x40);
    }
    else
    {
        Moji_flag3 = value;
    }
    wp->bright_78 = 0x80;
    return 0;
}

sint32 Moji_cmd_list_msg(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 1);
    wp->pos_6C = Moji_list_name_tbl[((sint8 *)Moji_list)[Moji_list_top + wp->num_72.skip - 1]];
    return 1;
}

void Moji_text_list_msg(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 1);
    wp->pos_14 =
        Moji_list_name_tbl[((sint8 *)Moji_list)[Moji_list_top + (sint8)wp->draw_no_73 - 1]];
}

sint32 Moji_cmd_part_name(MOJI_WORK *wp)
{
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 3);
    if (wp->pos_6C[1] != 0)
    {
        wp->pos_6C = D_8008CBA0[((sint8 *)&Player_work)[wp->pos_6C[2] + Moji_list_top + 0x454]];
    }
    else
    {
        wp->pos_6C[-1] = 0;
        if ((Moji_flag & 0x20000) && wp->pos_6C[2] == (sint8)wp->choice_71)
        {
            wp->pos_6C[-1] = 3;
        }
        wp->pos_6C = D_8008CBA0[((sint8 *)&Player_work)[wp->pos_6C[2] + 0x450]];
    }
    return 1;
}

void Moji_text_part_name(MOJI_WORK *wp)
{
    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 3);
    if (wp->pos_14[1] != 0)
    {
        wp->pos_14 = D_8008CBA0[((sint8 *)&Player_work)[wp->pos_14[2] + Moji_list_top + 0x454]];
    }
    else
    {
        wp->pos_14[-1] = 0;
        if ((Moji_flag & 0x20000) && wp->pos_14[3] == (sint8)wp->choice_71)
        {
            wp->pos_14[-1] = 3;
        }
        wp->pos_14 = D_8008CBA0[((sint8 *)&Player_work)[wp->pos_14[2] + 0x450]];
    }
}

sint32 Moji_cmd_buster_slot(MOJI_WORK *wp)
{
    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0   = (wp->flags_0 | 0x1000000) & ~0x8000;
        wp->timer_4   = 5;
        wp->choice_71 = wp->choice_prev_79;
    }
    wp->bright_78 = 0x80;
    wp->flags_0 &= ~0x400000;
    Moji_flag3 = ((uint8 *)&Player_work)[(sint8)Moji_work[1].choice_71 + 0x450];
    Moji_flag3 = Moji_flag3 |
                 (((uint8 *)&Player_work)[Moji_list_top + Moji_work[2].choice_prev_79 +
                                          0x454] << 8) |
                 0x10000;
    if (wp->timer_4 <= 0)
    {
        if (*(uint32 *)&wp->pad_held_B8 & 0x10080000)
        {
            Sound_call(0x83, 1, 0);
            wp->flags_0 &= ~0x1000000;
            wp->choice_prev_79 = wp->choice_71;
            MojiTaskExec(wp->pos_6C[3], wp->base_44, wp->pos_6C[4]);
            return 0;
        }
        if (wp->pad_pressed_BA & 0x4000)
        {
            Sound_call(0x82, 1, 0);
            wp->flags_0 &= ~0x1000000;
            MojiTaskExec(wp->pos_6C[1], wp->base_44, wp->pos_6C[2]);
            Moji_flag         |= 0x28000;
            wp->choice_prev_79 = wp->choice_71;
        }
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

// The script hand-off is written out in both confirm branches; GCC cross-jumps the copies.
sint32 Moji_cmd_buster_equip(MOJI_WORK *wp)
{
    uint8 *parts;
    uint8 *script;
    uint8 temp;
    uint8 next;
    uint8 index;

    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0   = (wp->flags_0 | 0x1000000) & ~0x8000;
        wp->timer_4   = 5;
        wp->choice_71 = wp->choice_prev_79;
    }
    wp->flags_0 &= ~0x400000;
    Moji_flag3 = ((uint8 *)&Player_work)[(sint8)Moji_work[1].choice_71 + 0x450];
    parts      = (uint8 *)&Player_work + 0x454;
    Moji_flag3 = Moji_flag3 | (parts[Moji_list_top + (sint8)Moji_work[2].choice_71] << 8);
    if (wp->timer_4 <= 0)
    {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(uint32 *)&wp->pad_held_B8 & 0x10080000)
        {
            Sound_call(0x83, 1, 0);
            script             = wp->base_44;
            wp->choice_prev_79 = wp->choice_71;
            wp->flags_0 &= ~0x1000000;
            Moji_flag    &= ~0x28000;
            index         = wp->pos_6C[4];
            next          = wp->pos_6C[3];
            wp->mes_no_C2 = index;
            MojiTaskExec(wp->pos_6C[1], script, wp->pos_6C[2]);
            MojiTaskExec(next, script, index);
        }
        else if (wp->pad_pressed_BA & 0x4000)
        {
            Sound_call(0x82, 1, 0);
            temp                                     = parts[(sint8)wp->choice_71 + Moji_list_top];
            parts[(sint8)wp->choice_71 + Moji_list_top] =
                ((uint8 *)&Player_work)[Moji_cursor_1 + 0x450];
            ((uint8 *)&Player_work)[Moji_cursor_1 + 0x450] = temp;
            Sub_screen_rb_parts_set();
            script             = wp->base_44;
            wp->choice_prev_79 = wp->choice_71;
            wp->flags_0 &= ~0x1000000;
            Moji_flag    &= ~0x28000;
            index         = wp->pos_6C[4];
            next          = wp->pos_6C[3];
            wp->mes_no_C2 = index;
            MojiTaskExec(wp->pos_6C[1], script, wp->pos_6C[2]);
            MojiTaskExec(next, script, index);
        }
        else if (Moji_list_top != 0 && Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x20018);
            Game_logo_set(1, 0x20019);
        }
        else if (Moji_list_top != 0)
        {
            Game_logo_set(0, 0x20018);
        }
        else if (Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x20019);
        }
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

sint32 Moji_cmd_repair_list(MOJI_WORK *wp)
{
    sint32 count;
    sint32 value;

    count = 0;
    if (Sce_flag_test(0x23D) != 0 && MOJI_GAME->repair_paid_28 != 0x1F4)
    {
        Moji_list[count++] = 0;
    }
    if (Sce_flag_test(0x23E) != 0 && MOJI_GAME->repair_paid_2C != 0xC8)
    {
        Moji_list[count++] = 1;
    }
    if (Sce_flag_test(0x23F) != 0 && MOJI_GAME->repair_paid_30 != 0xFA)
    {
        Moji_list[count++] = 2;
    }
    if (Sce_flag_test(0x240) != 0 && MOJI_GAME->repair_paid_34 != 0xC8)
    {
        Moji_list[count++] = 3;
    }
    if (MOJI_GAME->repair_num_66 * 0x96 != MOJI_GAME->repair_paid_38)
    {
        Moji_list[count++] = 5;
    }
    if (MOJI_GAME->repair_num_67 * 0xB4 != MOJI_GAME->repair_paid_3C)
    {
        Moji_list[count++] = 4;
    }
    Moji_list[count] = 6;
    value            = wp->pos_6C[1] + 6;
    value -= count;
    wp->mes_no_C2 = (uint8)value;
    wp->pos_6C    = wp->pos_48 = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)value];
    wp->color_3E       = 0;
    wp->color_start_3C = 0;
    wp->num_72.count   = 0;
    return 1;
}

sint32 Moji_cmd_repair_cost(MOJI_WORK *wp)
{
    sint32 index;
    uint8 *p;
    uint8 slot;
    sint32 limit;

    p     = wp->pos_6C;
    index = p[1];
    slot  = Moji_list[index];
    limit = Moji_repair_cost_tbl[slot];
    if (slot < 4)
    {
        num_to_text(0, limit - ((sint32 *)((uint8 *)Game_work + 0x28))[slot], p + 7);
    }
    else
    {
        num_to_text(0,
                    ((uint8 *)Game_work)[0x6B - slot] * limit -
                        *(sint32 *)((uint8 *)Game_work + 0x4C - slot * 4),
                    p + 7);
    }
    wp->jump_tbl_4C[wp->depth_C0++] = (uint32)(wp->pos_6C + 2);
    wp->pos_6C                      = Moji_repair_name_tbl[Moji_list[index]];
    return 1;
}

void Moji_text_repair_name(MOJI_WORK *wp)
{
    uint32 idx = wp->pos_14[1];

    wp->jump_tbl_18[wp->depth_BE++] = (uint32)(wp->pos_14 + 2);
    wp->pos_14                      = Moji_repair_name_tbl[Moji_list[idx]];
}

// Number entry. As in Moji_cmd_name_entry, a uint8 cursor plus a copy shifted into the top byte
// (cur << 24) for the left-arrow test gives retail's cursor load and sll; done = 1 written last
// in the two confirm branches gives retail's placement.
// Enters an amount digit by digit into Moji_amount_input, capped at the money and Moji_amount.
sint32 Moji_cmd_amount_entry(MOJI_WORK *wp)
{
    uint8 cur;
    sint32 cur_byte;
    uint16 done;
    uint16 i;
    uint32 limit;

    if (!(wp->flags_0 & 0x01000000))
    {
        wp->flags_0 |= 0x01000000;
        wp->repeat_BC     = 0;
        NAME_CHAR(wp)     = 0;
        wp->num_72.skip   = wp->pos_6C[1];
        wp->draw_no_73    = 0;
        wp->choice_71     = 4;
        wp->timer_4       = 5;
        amount_blink      = 0x60;
        amount_blink_step = 2;
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[2] = Moji_digit_tbl[0];
        }
    }
    cur      = wp->choice_71;
    cur_byte = cur << 24;
    done     = 0;
    wp->flags_0 |= 0x10000000;
    if (wp->timer_4 <= 0)
    {
        if (wp->pad_pressed_BA & 0x4000)
        {
            if (Moji_amount_input != 0)
            {
                Sound_call(0x82, 1, 0);
                wp->flags_0 &= ~0x01000000;
                done = 1;
            }
            else
            {
                Sound_call(0x1C6, 1, 0);
            }
        }
        else if (wp->pad_pressed_BA & 0x1000)
        {
            Sound_call(0x83, 1, 0);
            Moji_amount_input = 0;
            wp->flags_0 &= ~0x01000000;
            done = 1;
        }
        else if (wp->pad_pressed_BA & 0x20)
        {
            wp->choice_71 = cur + 1;
            if ((sint8)wp->choice_71 < wp->num_72.skip - 1)
            {
                for (i = 0; i < 10; i++)
                {
                    if (NAME_REC(wp, (sint8)wp->choice_71)[2] == Moji_digit_tbl[i])
                    {
                        break;
                    }
                }
                NAME_CHAR(wp) = i;
                Sound_call(0x83, 1, 0);
            }
            else
            {
                wp->choice_71 = wp->num_72.skip - 2;
            }
        }
        else if (wp->pad_pressed_BA & 0x80)
        {
            if (cur_byte != 0)
            {
                wp->choice_71 = cur - 1;
            }
            Sound_call(0x83, 1, 0);
            for (i = 0; i < 10; i++)
            {
                if (NAME_REC(wp, (sint8)wp->choice_71)[2] == Moji_digit_tbl[i])
                {
                    break;
                }
            }
            NAME_CHAR(wp) = i;
        }
        else if (wp->pad_pressed_BA & 0x10)
        {
            wp->repeat_BC = 0;
            NAME_CHAR(wp)++;
            Sound_call(0x81, 1, 0);
        }
        else if ((*(uint32 *)&wp->pad_held_B8 & 0x100010) == 0x10)
        {
            if (wp->repeat_BC >= 13)
            {
                wp->repeat_BC = 12;
                NAME_CHAR(wp)++;
                Sound_call(0x81, 1, 0);
            }
            else
            {
                wp->repeat_BC++;
            }
        }
        else if (wp->pad_pressed_BA & 0x40)
        {
            wp->repeat_BC = 0;
            NAME_CHAR(wp)--;
            Sound_call(0x81, 1, 0);
        }
        else if ((*(uint32 *)&wp->pad_held_B8 & 0x400040) == 0x40)
        {
            if (wp->repeat_BC >= 13)
            {
                wp->repeat_BC = 12;
                NAME_CHAR(wp)--;
                Sound_call(0x81, 1, 0);
            }
            else
            {
                wp->repeat_BC++;
            }
        }
    }
    else
    {
        wp->timer_4--;
    }
    if (NAME_CHAR(wp) >= 10)
    {
        NAME_CHAR(wp) = 0;
    }
    if (NAME_CHAR(wp) < 0)
    {
        NAME_CHAR(wp) = 9;
    }
    if (done == 0)
    {
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[1] = 0x50;
        }
        NAME_REC(wp, (sint8)wp->choice_71)[2] = Moji_digit_tbl[NAME_CHAR(wp)];
        NAME_REC(wp, (sint8)wp->choice_71)[1] = amount_blink;
        amount_blink += amount_blink_step;
        if (amount_blink == 0x90 || amount_blink == 0x60)
        {
            amount_blink_step = -amount_blink_step;
        }
        Moji_amount_input = 0;
        for (i = 0; i < wp->num_72.skip - 1; i++)
        {
            Moji_amount_input *= 10;
            Moji_amount_input += NAME_REC(wp, i)[2] - Moji_digit_tbl[0];
        }
        if (Money_check(-Moji_amount) != 0)
        {
            limit = MOJI_GAME->money;
        }
        else
        {
            limit = Moji_amount;
        }
        if (limit < Moji_amount_input)
        {
            num_to_text(2, limit, Moji_list);
            for (i = 0; i < wp->num_72.skip - 1; i++)
            {
                NAME_REC(wp, i)[2] = Moji_list[i + 1];
            }
            Moji_amount_input = limit;
            NAME_CHAR(wp)     = NAME_REC(wp, (sint8)wp->choice_71)[2] - Moji_digit_tbl[0];
        }
    }
    else
    {
        num_to_text(2, Moji_amount_input, Moji_list);
        for (i = 0; i < wp->num_72.skip - 1; i++)
        {
            NAME_REC(wp, i)[2] = Moji_list[i + 1];
        }
        for (i = 0; i < wp->num_72.skip; i++)
        {
            NAME_REC(wp, i)[1] = 0x80;
        }
        wp->pos_6C += 2;
    }
    wp->flags_0 |= 0x800000;
    return done;
}

// Branches on whether Rock's shade (Game_work light, darkened by bad deeds) lies between bytes 1
// and 2: byte 3 if so, else byte 4 (0xFF skips).
sint32 Moji_cmd_light_branch(MOJI_WORK *wp)
{
    sint32 x;
    sint16 value;

    value = ((MOJI_WORK_G *)Game_work)->light;
    if (value >= wp->pos_6C[1] && value <= wp->pos_6C[2])
    {
        x = wp->pos_6C[3];
    }
    else
    {
        x = wp->pos_6C[4];
    }
    if ((uint8)x == 0xFF)
    {
        wp->pos_6C += 5;
    }
    else
    {
        wp->mes_no_C2 = x;
        wp->pos_6C    = wp->base_44 + ((uint16 *)wp->base_44)[(uint8)x];
        wp->pos_48    = wp->pos_6C;
    }
    return 1;
}

sint32 Moji_cmd_parts_sort(MOJI_WORK *wp)
{
    uint8 temp;

    if (!(wp->flags_0 & 0x1000000))
    {
        wp->flags_0    = (wp->flags_0 | 0x1000000) & ~0x8000;
        wp->timer_4    = 5;
        wp->choice_71  = wp->choice_prev_79;
        Moji_swap_item = 0xFF;
    }
    wp->flags_0 &= ~0x400000;
    if (wp->timer_4 <= 0)
    {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(uint32 *)&wp->pad_held_B8 & 0x10080000)
        {
            Sound_call(0x83, 1, 0);
            wp->choice_prev_79 = wp->choice_71;
            wp->flags_0 &= ~0x1000000;
            MojiTaskExec(wp->pos_6C[1], wp->base_44, wp->pos_6C[2]);
            Moji_swap_item = 0xFF;
        }
        else if (wp->pad_pressed_BA & 0x4000)
        {
            Sound_call(0x82, 1, 0);
            if (Moji_swap_item != 0xFF)
            {
                temp = ((uint8 *)&Player_work)[(sint8)wp->choice_71 + Moji_list_top + 0x454];
                ((uint8 *)&Player_work)[(sint8)wp->choice_71 + Moji_list_top + 0x454] =
                    ((uint8 *)&Player_work)[Moji_swap_item + 0x454];
                ((uint8 *)&Player_work)[Moji_swap_item + 0x454] = temp;
                Sub_screen_rb_parts_set();
                wp->choice_prev_79 = wp->choice_71;
                Moji_swap_item     = 0xFF;
            }
            else
            {
                Moji_swap_item = wp->choice_71 + Moji_list_top;
            }
        }
        else if (Moji_list_top != 0 && Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x20018);
            Game_logo_set(1, 0x20019);
        }
        else if (Moji_list_top != 0)
        {
            Game_logo_set(0, 0x20018);
        }
        else if (Moji_list_top < Moji_weapon)
        {
            Game_logo_set(0, 0x20019);
        }
    }
    else
    {
        wp->timer_4 -= 1;
    }
    return 0;
}

void Moji_text_char_space(MOJI_WORK *wp)
{
    wp->pos_10 += 12;
    wp->pos_14 += 1;
}

// The edge tests are written with the moving edge on the left; the reset writes the edges in
// field order.
void Moji_window_fade(MOJI_WORK *wp)
{
    uint32 size;

    switch (wp->win_step_7D)
    {
        case 0:
            wp->open_speed_85 = 8;
            wp->flags_0 |= 0x14000000;
            wp->flag_saved_80 = wp->flags_0 & 0x08000000;
            wp->flags_0 |= 0x08000000;
            size = wp->pos_6C[2];
            wp->win_step_7D++;
            wp->y0_8A       = wp->win_h_7F * 6;
            wp->margin_x_B4 = size;
            wp->y1_8E       = wp->win_h_7F * 6;
            wp->y2_92       = wp->win_h_7F * 6;
            wp->y3_96       = wp->win_h_7F * 6;
            wp->x0_88       = -wp->margin_x_B4;
            wp->margin_y_B6 = size;
            wp->x1_8C       = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->x2_90       = -wp->margin_x_B4;
            wp->x3_94       = wp->margin_x_B4 + wp->win_w_7E * 12;
            break;
        case 1:
            wp->flags_0 |= 0x10000000;
            wp->y0_8A -= wp->open_speed_85;
            wp->y1_8E -= wp->open_speed_85;
            wp->y2_92 += wp->open_speed_85;
            wp->y3_96 += wp->open_speed_85;
            if (wp->win_y_A + wp->y0_8A <= wp->win_y_A - wp->margin_y_B6)
            {
                Moji_flag |= 0x200000;
                wp->x0_88  = -wp->margin_x_B4;
                wp->y0_8A  = -wp->margin_y_B6;
                wp->x1_8C  = wp->margin_x_B4 + wp->win_w_7E * 12;
                wp->y1_8E  = -wp->margin_y_B6;
                wp->x2_90  = -wp->margin_x_B4;
                wp->y2_92  = wp->margin_y_B6 + wp->win_h_7F * 12;
                wp->x3_94  = wp->margin_x_B4 + wp->win_w_7E * 12;
                wp->y3_96  = wp->margin_y_B6 + wp->win_h_7F * 12;
                wp->flags_0 |= 0x12000000;
                wp->flags_0 = (wp->flags_0 & ~0x08000000) | wp->flag_saved_80;
                wp->win_step_7D++;
                wp->pos_6C += 3;
            }
            break;
        case 2:
            wp->flags_0 |= 0x10000000;
            wp->y0_8A += wp->open_speed_85;
            wp->y1_8E += wp->open_speed_85;
            wp->y2_92 -= wp->open_speed_85;
            wp->y3_96 -= wp->open_speed_85;
            if (wp->y0_8A > wp->y2_92)
            {
                wp->flags_0 &= ~0x06000000;
            }
            break;
    }
}

// The flags store comes first, so GCC reloads the counter rather than folding the switch value.
void Moji_window_set(MOJI_WORK *wp)
{
    uint8 size;

    switch (wp->win_step_7D)
    {
        case 0:
            wp->flags_0 |= 0x6000000;
            wp->win_step_7D += 2;
            size            = wp->pos_6C[2];
            wp->margin_x_B4 = wp->margin_y_B6 = size;
            Moji_flag      |= 0x200000;
            wp->pos_6C += 3;
            wp->x0_88 = -wp->margin_x_B4;
            wp->y0_8A = -wp->margin_y_B6;
            wp->x1_8C = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->y1_8E = -wp->margin_y_B6;
            wp->x2_90 = -wp->margin_x_B4;
            wp->y2_92 = wp->margin_y_B6 + wp->win_h_7F * 12;
            wp->x3_94 = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->y3_96 = wp->margin_y_B6 + wp->win_h_7F * 12;
            break;
        case 2:
            wp->flags_0 = (wp->flags_0 | 0x10000000) & ~0x6000000;
            break;
    }
}

void Moji_window_draw(MOJI_WORK *wp)
{
    DR_MODE *mode;
    DR_MODE *mode2;

    wp->x1_8C = wp->margin_x_B4 + wp->win_w_7E * 12;
    wp->x3_94 = wp->margin_x_B4 + wp->win_w_7E * 12;
    moji_window_fill_set(wp, Moji_window_color_tbl[wp->win_type_7C]);
    wp->prim_A0[0]->x0 = wp->win_x_8 + wp->x0_88 - 1;
    wp->prim_A0[0]->y0 = wp->win_y_A + wp->y0_8A - 1;
    wp->prim_A0[0]->x1 = wp->win_x_8 + wp->x1_8C + 1;
    wp->prim_A0[0]->y1 = wp->win_y_A + wp->y1_8E - 1;
    wp->prim_A0[0]->x2 = wp->win_x_8 + wp->x0_88;
    wp->prim_A0[0]->y2 = wp->win_y_A + wp->y0_8A;
    wp->prim_A0[0]->x3 = wp->win_x_8 + wp->x1_8C;
    wp->prim_A0[0]->y3 = wp->win_y_A + wp->y1_8E;
    wp->prim_A0[1]->x0 = wp->win_x_8 + wp->x2_90;
    wp->prim_A0[1]->y0 = wp->win_y_A + wp->y2_92;
    wp->prim_A0[1]->x1 = wp->win_x_8 + wp->x3_94;
    wp->prim_A0[1]->y1 = wp->win_y_A + wp->y3_96;
    wp->prim_A0[1]->x2 = wp->win_x_8 + wp->x2_90 - 1;
    wp->prim_A0[1]->y2 = wp->win_y_A + wp->y2_92 + 1;
    wp->prim_A0[1]->x3 = wp->win_x_8 + wp->x3_94 + 1;
    wp->prim_A0[1]->y3 = wp->win_y_A + wp->y3_96 + 1;
    wp->prim_A0[2]->x0 = wp->win_x_8 + wp->x0_88 - 1;
    wp->prim_A0[2]->y0 = wp->win_y_A + wp->y0_8A - 1;
    wp->prim_A0[2]->x1 = wp->win_x_8 + wp->x0_88;
    wp->prim_A0[2]->y1 = wp->win_y_A + wp->y0_8A;
    wp->prim_A0[2]->x2 = wp->win_x_8 + wp->x2_90 - 1;
    wp->prim_A0[2]->y2 = wp->win_y_A + wp->y2_92 + 1;
    wp->prim_A0[2]->x3 = wp->win_x_8 + wp->x2_90;
    wp->prim_A0[2]->y3 = wp->win_y_A + wp->y2_92;
    wp->prim_A0[3]->x0 = wp->win_x_8 + wp->x1_8C;
    wp->prim_A0[3]->y0 = wp->win_y_A + wp->y1_8E;
    wp->prim_A0[3]->x1 = wp->win_x_8 + wp->x1_8C + 1;
    wp->prim_A0[3]->y1 = wp->win_y_A + wp->y1_8E - 1;
    wp->prim_A0[3]->x2 = wp->win_x_8 + wp->x3_94;
    wp->prim_A0[3]->y2 = wp->win_y_A + wp->y3_96;
    wp->prim_A0[3]->x3 = wp->win_x_8 + wp->x3_94 + 1;
    wp->prim_A0[3]->y3 = wp->win_y_A + wp->y3_96 + 1;
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_A0[0]);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_A0[1]);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_A0[2]);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_A0[3]);
    wp->prim_98->x0 = wp->win_x_8 + wp->x0_88;
    wp->prim_98->y0 = wp->win_y_A + wp->y0_8A;
    wp->prim_98->x1 = wp->win_x_8 + wp->x1_8C;
    wp->prim_98->y1 = wp->win_y_A + wp->y1_8E;
    wp->prim_98->x2 = wp->win_x_8 + wp->x2_90;
    wp->prim_98->y2 = wp->win_y_A + wp->y2_92;
    wp->prim_98->x3 = wp->win_x_8 + wp->x3_94;
    wp->prim_98->y3 = wp->win_y_A + wp->y3_96;
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_98);
    mode                    = *(DR_MODE **)0x1F800070;
    *(DR_MODE **)0x1F800070 = mode + 1;
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), NULL);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], mode);
    wp->prim_9C->x0 = wp->win_x_8 + wp->x0_88;
    wp->prim_9C->y0 = wp->win_y_A + wp->y0_8A;
    wp->prim_9C->x1 = wp->win_x_8 + wp->x1_8C;
    wp->prim_9C->y1 = wp->win_y_A + wp->y1_8E;
    wp->prim_9C->x2 = wp->win_x_8 + wp->x2_90;
    wp->prim_9C->y2 = wp->win_y_A + wp->y2_92;
    wp->prim_9C->x3 = wp->win_x_8 + wp->x3_94;
    wp->prim_9C->y3 = wp->win_y_A + wp->y3_96;
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_9C);
    mode2                   = *(DR_MODE **)0x1F800070;
    *(DR_MODE **)0x1F800070 = mode2 + 1;
    SetDrawMode(mode2, 0, 0, GetTPage(0, 2, 0x3C0, 0x100), NULL);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], mode2);
}

void Moji_fade_set(MOJI_WORK *wp)
{
    switch (wp->win_step_7D)
    {
        case 0:
            wp->x1_8C = 0x140;
            wp->y2_92 = 0xF0;
            wp->x3_94 = 0x140;
            wp->y3_96 = 0xF0;
            wp->r_B0  = 0;
            wp->g_B1  = 0;
            wp->b_B2  = 0;
            wp->x0_88 = 0;
            wp->y0_8A = 0;
            wp->y1_8E = 0;
            wp->x2_90 = 0;
            wp->flags_0 |= 0x14000000;
            wp->flag_saved_80 = wp->flags_0 & 0x08000000;
            wp->win_step_7D++;
            wp->flags_0 |= 0x08000000;
            break;
        case 1:
            wp->flags_0 |= 0x10000000;
            wp->r_B0 += 8;
            wp->g_B1 += 8;
            wp->b_B2 += 8;
            if (wp->r_B0 == 0x80)
            {
                wp->flags_0 |= 0x12000000;
                wp->flags_0 = (wp->flags_0 & 0xF7FFFFFF) | wp->flag_saved_80;
                wp->win_step_7D++;
                wp->pos_6C += 3;
            }
            break;
        case 2:
            wp->flags_0 |= 0x10000000;
            wp->r_B0 -= 8;
            wp->g_B1 -= 8;
            wp->b_B2 -= 8;
            if (wp->r_B0 == 0)
            {
                wp->flags_0 &= 0xF9FFFFFF;
            }
            break;
    }
}

void Moji_fade_draw(MOJI_WORK *wp)
{
    DR_MODE *mode;
    DR_MODE *mode2;
    POLY_F4 *f4;

    f4                      = *(POLY_F4 **)0x1F800070;
    *(POLY_F4 **)0x1F800070 = f4 + 1;
    wp->prim_98             = f4;
    setPolyF4(wp->prim_98);
    wp->prim_98->code |= 2;
    wp->prim_98->r0         = wp->r_B0;
    wp->prim_98->g0         = wp->g_B1;
    wp->prim_98->b0         = wp->b_B2;
    mode                    = *(DR_MODE **)0x1F800070;
    *(DR_MODE **)0x1F800070 = mode + 1;
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), NULL);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], mode);
    wp->prim_98->x0 = wp->x0_88;
    wp->prim_98->y0 = wp->y0_8A;
    wp->prim_98->x1 = wp->x1_8C;
    wp->prim_98->y1 = wp->y1_8E;
    wp->prim_98->x2 = wp->x2_90;
    wp->prim_98->y2 = wp->y2_92;
    wp->prim_98->x3 = wp->x3_94;
    wp->prim_98->y3 = wp->y3_96;
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], wp->prim_98);
    mode2                   = *(DR_MODE **)0x1F800070;
    *(DR_MODE **)0x1F800070 = mode2 + 1;
    SetDrawMode(mode2, 0, 0, GetTPage(0, 2, 0x3C0, 0x100), NULL);
    addPrim(&Disp_env_ptr->ot[(sint8)wp->ot_3D], mode2);
}

// Same code as Moji_window_set.
void Moji_window_set2(MOJI_WORK *wp)
{
    uint8 size;

    switch (wp->win_step_7D)
    {
        case 0:
            wp->flags_0 |= 0x6000000;
            wp->win_step_7D += 2;
            size            = wp->pos_6C[2];
            wp->margin_x_B4 = wp->margin_y_B6 = size;
            Moji_flag      |= 0x200000;
            wp->pos_6C += 3;
            wp->x0_88 = -wp->margin_x_B4;
            wp->y0_8A = -wp->margin_y_B6;
            wp->x1_8C = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->y1_8E = -wp->margin_y_B6;
            wp->x2_90 = -wp->margin_x_B4;
            wp->y2_92 = wp->margin_y_B6 + wp->win_h_7F * 12;
            wp->x3_94 = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->y3_96 = wp->margin_y_B6 + wp->win_h_7F * 12;
            break;
        case 2:
            wp->flags_0 = (wp->flags_0 | 0x10000000) & ~0x6000000;
            break;
    }
}

// The edge tests are written with the moving edge on the left; the reset writes the edges in
// field order.
void Moji_window_open_v(MOJI_WORK *wp)
{
    uint32 size;

    switch (wp->win_step_7D)
    {
        case 0:
            wp->open_speed_85 = 8;
            wp->flags_0 |= 0x14000000;
            wp->flag_saved_80 = wp->flags_0 & 0x08000000;
            wp->flags_0 |= 0x08000000;
            size = wp->pos_6C[2];
            wp->win_step_7D++;
            wp->y0_8A       = wp->win_h_7F * 6;
            wp->margin_x_B4 = size;
            wp->y1_8E       = wp->win_h_7F * 6;
            wp->y2_92       = wp->win_h_7F * 6;
            wp->y3_96       = wp->win_h_7F * 6;
            wp->x0_88       = -wp->margin_x_B4;
            wp->margin_y_B6 = size;
            wp->x1_8C       = wp->margin_x_B4 + wp->win_w_7E * 12;
            wp->x2_90       = -wp->margin_x_B4;
            wp->x3_94       = wp->margin_x_B4 + wp->win_w_7E * 12;
            break;
        case 1:
            wp->flags_0 |= 0x10000000;
            wp->y0_8A -= wp->open_speed_85;
            wp->y1_8E -= wp->open_speed_85;
            wp->y2_92 += wp->open_speed_85;
            wp->y3_96 += wp->open_speed_85;
            if (wp->win_y_A + wp->y0_8A <= wp->win_y_A - wp->margin_y_B6)
            {
                Moji_flag |= 0x200000;
                wp->x0_88  = -wp->margin_x_B4;
                wp->y0_8A  = -wp->margin_y_B6;
                wp->x1_8C  = wp->margin_x_B4 + wp->win_w_7E * 12;
                wp->y1_8E  = -wp->margin_y_B6;
                wp->x2_90  = -wp->margin_x_B4;
                wp->y2_92  = wp->margin_y_B6 + wp->win_h_7F * 12;
                wp->x3_94  = wp->margin_x_B4 + wp->win_w_7E * 12;
                wp->y3_96  = wp->margin_y_B6 + wp->win_h_7F * 12;
                wp->flags_0 |= 0x12000000;
                wp->flags_0 = (wp->flags_0 & ~0x08000000) | wp->flag_saved_80;
                wp->win_step_7D++;
                wp->pos_6C += 3;
            }
            break;
        case 2:
            wp->flags_0 |= 0x10000000;
            wp->y0_8A += wp->open_speed_85;
            wp->y1_8E += wp->open_speed_85;
            wp->y2_92 -= wp->open_speed_85;
            wp->y3_96 -= wp->open_speed_85;
            if (wp->y0_8A > wp->y2_92)
            {
                wp->flags_0 &= ~0x06000000;
            }
            break;
    }
}

void Moji_window_draw_alt(MOJI_WORK *wp)
{
    if (Card_work_save == 1)
    {
        wp->win_type_7C = 0;
    }
    else
    {
        wp->win_type_7C = 4;
    }
    Moji_window_draw(wp);
    wp->win_type_7C = 7;
}

// The G4 loop indexes the shade tables with (i << 2), which keeps loop.c's count low enough to
// hoist the len/code constants and walk four table pointers, as retail does; the colour table is
// uint8[][6] (a flat index * 6 + k leaves orphan address pseudos that take stack slots).
void moji_window_fill_set(MOJI_WORK *wp, sint32 index)
{
    POLY_F4 *f4;
    POLY_G4 *g4;
    sint32 i;

    f4                      = *(POLY_F4 **)0x1F800070;
    *(POLY_F4 **)0x1F800070 = f4 + 1;
    wp->prim_98             = f4;
    *(POLY_F4 **)0x1F800070 = f4 + 2;
    wp->prim_9C             = f4 + 1;
    setPolyF4(wp->prim_98);
    wp->prim_98->code |= 2;
    wp->prim_98->r0 = Moji_window_rgb_tbl[index][0];
    wp->prim_98->g0 = Moji_window_rgb_tbl[index][1];
    wp->prim_98->b0 = Moji_window_rgb_tbl[index][2];
    setPolyF4(wp->prim_9C);
    wp->prim_9C->code |= 2;
    wp->prim_9C->r0 = Moji_window_rgb_tbl[index][3];
    wp->prim_9C->g0 = Moji_window_rgb_tbl[index][4];
    wp->prim_9C->b0 = Moji_window_rgb_tbl[index][5];
    for (i = 0; i < 4; i++)
    {
        g4                      = *(POLY_G4 **)0x1F800070;
        *(POLY_G4 **)0x1F800070 = g4 + 1;
        wp->prim_A0[i]          = g4;
        setPolyG4(wp->prim_A0[i]);
        wp->prim_A0[i]->r0 = Moji_window_shade_3[(i << 2) - 3];
        wp->prim_A0[i]->g0 = Moji_window_shade_3[(i << 2) - 3];
        wp->prim_A0[i]->b0 = Moji_window_shade_3[(i << 2) - 3];
        wp->prim_A0[i]->r1 = Moji_window_shade_1[i << 2];
        wp->prim_A0[i]->g1 = Moji_window_shade_1[i << 2];
        wp->prim_A0[i]->b1 = Moji_window_shade_1[i << 2];
        wp->prim_A0[i]->r2 = Moji_window_shade_2[i << 2];
        wp->prim_A0[i]->g2 = Moji_window_shade_2[i << 2];
        wp->prim_A0[i]->b2 = Moji_window_shade_2[i << 2];
        wp->prim_A0[i]->r3 = Moji_window_shade_3[i << 2];
        wp->prim_A0[i]->g3 = Moji_window_shade_3[i << 2];
        wp->prim_A0[i]->b3 = Moji_window_shade_3[i << 2];
    }
}

void num_to_text(sint32 mode, uint32 value, uint8 *out)
{
    uint32 i;
    uint32 digit;

    for (i = 0; i < 6; i++)
    {
        digit = value / Moji_num_place_tbl[i];
        if (num_started == 1 || digit != 0)
        {
            out[i]      = Moji_digit_tbl[digit];
            num_started = 1;
        }
        else
        {
            out[i] = Moji_num_pad_tbl[mode];
        }
        value %= Moji_num_place_tbl[i];
    }
    num_started = 0;
    out[6]      = Moji_digit_tbl[0];
}

// Frame count as a time string. One index variable serves every digit, as retail's a0.
void time_to_text(uint32 frames, uint8 *out)
{
    uint32 sec;
    uint32 idx;

    sec    = frames / 30;
    idx    = (frames % 3) * 3;
    out[6] = Moji_digit_tbl[idx];
    idx    = (frames % 30) / 3;
    out[5] = Moji_digit_tbl[idx];
    idx    = sec % 10;
    out[3] = Moji_digit_tbl[idx];
    idx    = (sec % 60) / 10;
    out[2] = Moji_digit_tbl[idx];
    idx    = (sec / 60) % 10;
    out[0] = Moji_digit_tbl[idx];
}

void num2_to_text(uint32 value, uint8 *out)
{
    out[0] = Moji_digit_tbl[value / 10];
    out[1] = Moji_digit_tbl[value % 10];
    if (out[0] == Moji_digit_tbl[0])
    {
        out[0] = 0x4F;
    }
}

void Moji_param_exec(sint32 index, sint32 mode, sint32 value, sint32 id)
{
    switch ((uint32)mode)
    {
        case 0:
            Moji_item = value;
            MojiTaskExec(id, D_8008CAD0[Moji_param_mes_tbl[index]], 0xFF);
            break;
        case 1:
            Moji_amount = value;
            MojiTaskExec(id, D_8008CAD4[Moji_param_mes_tbl[index]], 0xFF);
            break;
        case 2:
            MojiTaskExec(id, Moji_mes_tbl[Moji_param_mes_tbl[index]], 0xFF);
            break;
    }
}

void Moji_item_set(sint32 value)
{
    Moji_item = value;
}

void Moji_amount_set(sint32 value)
{
    Moji_amount = value;
}

void Moji_time_set(uint32 value)
{
    Moji_time = value;
}

void Moji_num2_set(uint32 value)
{
    Moji_num2 = value;
}

void Moji_weapon_set(sint32 value)
{
    Moji_weapon = value;
}
