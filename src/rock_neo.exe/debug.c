#include "common.h"
#include "game.h"
#include "debug.h"
#include "code_800133d8.h"
#include "code_8001786c.h"
#include "cd.h"

// Small data reached through $gp
uint32 debug_repeat_timer;

void Debug_init(void)
{
    *(uint32 *)&Debug_work.routine_0 = 0;
}

void debug_main(void)
{
    DEBUG_WORK *wp;

    wp               = &Debug_work;
    Debug_work.pad_4 = Joy1.pressed;
    Debug_work.pad_6 = Joy1.held;
    Debug_mode_tbl[Debug_work.mode_8](wp);
}

sint32 Debug_menu_open(DEBUG_WORK *wp)
{
    sint32 i;

    *(uint32 *)&wp->routine_0        = 0;
    *(uint32 *)&wp->mode_8           = 0;
    *(uint32 *)&wp->sel_c            = 0;
    *(uint32 *)&wp->entry[0].state_0 = 0;
    *(uint32 *)&wp->entry[1].state_0 = 0;
    *(uint32 *)&wp->entry[2].state_0 = 0;
    *(uint32 *)&wp->entry[3].state_0 = 0;
    *(uint32 *)&wp->entry[4].state_0 = 0;
    for (i = 0; i < 5; i++)
    {
        Debug_item_tbl[i](wp);
    }
    wp->mode_8 = 1;
    MojiTaskExec(0, Moji_mes_tbl[0], -1);
    MojiTaskExec(1, Moji_mes_tbl[1], -1);
    return 0;
}

sint32 Debug_menu_select(DEBUG_WORK *wp)
{
    sint32 i;

    switch (wp->pad_4)
    {
        case 8:
        case 0x4000:
            wp->mode_8 = 2;
            wp->pad_4  = 0;
            break;
        case 0x20:
            wp->sel_9++;
            if (wp->sel_9 >= 5)
            {
                wp->sel_9 = 0;
            }
            goto check;
        case 0x80:
            wp->sel_9--;
            if (wp->sel_9 < 0)
            {
                wp->sel_9 = 4;
            }
        check:
            switch (wp->sel_9)
            {
                case 1:
                    wp->entry[0].state_0 = 2;
                    break;
                case 0:
                    wp->entry[1].state_0 = 2;
                    break;
                case 2:
                    wp->entry[2].state_0 = 2;
                    break;
                case 3:
                    wp->entry[3].state_0 = 2;
                    break;
                default:
                    break;
            }
            break;
    }
    wp->sel_c = wp->sel_9;
    for (i = 0; i < 5; i++)
    {
        Debug_item_tbl[i](wp);
    }
    return 0;
}

sint32 Debug_menu_apply(DEBUG_WORK *wp)
{
    sint32 i;

    *(uint32 *)&wp->routine_0 = 0;
    *(uint32 *)&wp->mode_8    = 0;
    *(uint32 *)&wp->sel_c     = 0;
    wp->entry[0].state_0      = 3;
    wp->entry[1].state_0      = 3;
    wp->entry[2].state_0      = 3;
    wp->entry[3].state_0      = 3;
    wp->entry[4].state_0      = 3;
    for (i = 0; i < 5; i++)
    {
        Debug_item_tbl[i](wp);
    }
    return 1;
}

sint32 Debug_item_weapon_right(DEBUG_WORK *wp)
{
    DEBUG_ENTRY *e;
    sint32 i;
    sint16 idx;
    uint8 *pl;

    pl = (uint8 *)&Player_work;
    e  = &wp->entry[0];
    switch (e->state_0)
    {
        case 0:
            for (i = 0; i < 14; i++)
            {
                Debug_weapon_right_tbl[i].flags &= 0xFFFBFFFF;
            }
            e->index_6 = (sint8)pl[0x170];
            Debug_weapon_right_tbl[(sint16)e->index_6].flags |= 0x40000;
            // fall through
        case 2:
            if (wp->cursor_d >= 14)
            {
                e->select_4 = 13;
            }
            else
            {
                e->select_4 = wp->cursor_d;
            }
            e->state_0 = 1;
            // fall through
        case 1:
            for (i = 13; i >= 0; i--)
            {
                Debug_weapon_right_tbl[i].text[0] = 0x20;
            }
            if (wp->sel_c == 1)
            {
                if (wp->pad_4 & 0x2000)
                {
                    Debug_weapon_right_tbl[e->index_6].flags  &= 0xFFFBFFFF;
                    Debug_weapon_right_tbl[e->select_4].flags |= 0x40000;
                    e->index_6         = e->select_4;
                    debug_repeat_timer = 0;
                }
                else if (wp->pad_4 & 0x10)
                {
                    e->select_4--;
                    debug_repeat_timer = 0;
                }
                else if ((*(uint32 *)&wp->pad_4 & 0x100010) == 0x100000)
                {
                    if (debug_repeat_timer >= 0x10)
                    {
                        e->select_4--;
                    }
                    else
                    {
                        debug_repeat_timer++;
                    }
                }
                else if (wp->pad_4 & 0x40)
                {
                    e->select_4++;
                    debug_repeat_timer = 0;
                }
                else if ((*(uint32 *)&wp->pad_4 & 0x400040) == 0x400000)
                {
                    if (debug_repeat_timer >= 0x10)
                    {
                        e->select_4++;
                    }
                    else
                    {
                        debug_repeat_timer++;
                    }
                }
                if (e->select_4 < 0)
                {
                    e->select_4 = 13;
                }
                if (e->select_4 >= 14)
                {
                    e->select_4 = 0;
                }
                wp->cursor_d                                = e->select_4;
                Debug_weapon_right_tbl[e->select_4].text[0] = 0x3E;
            }
            for (i = 0; i < 14; i++)
            {
                Print_page = 0;
                Print(Debug_weapon_right_tbl[i].flags, Debug_weapon_right_tbl[i].text);
            }
            return 0;
        case 3:
            idx = e->index_6;
            if (idx != (sint8)pl[0x170])
            {
                pl[0x170] = pl[0x172] = idx;
                if (((sint8 *)pl)[0x170] != 0)
                {
                    pl[0x44F] = 1;
                }
                Sce_pl_parts_load();
                Cd_read_sync();
            }
            return 0;
        default:
            return 0;
    }
}

sint32 Debug_item_weapon_left(DEBUG_WORK *wp)
{
    DEBUG_ENTRY *e;
    sint32 i;
    sint16 idx;
    uint8 *pl;

    pl = (uint8 *)&Player_work;
    e  = &wp->entry[1];
    switch (e->state_0)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                Debug_weapon_left_tbl[i].flags &= 0xFFFBFFFF;
            }
            e->index_6 = (sint8)pl[0x171];
            Debug_weapon_left_tbl[(sint16)e->index_6].flags |= 0x40000;
            // fall through
        case 2:
            if (wp->cursor_d >= 2)
            {
                e->select_4 = 1;
            }
            else
            {
                e->select_4 = wp->cursor_d;
            }
            e->state_0 = 1;
            // fall through
        case 1:
            for (i = 1; i >= 0; i--)
            {
                Debug_weapon_left_tbl[i].text[0] = 0x20;
            }
            if (wp->sel_c == 0)
            {
                switch (wp->pad_4)
                {
                    case 0x10:
                        e->select_4--;
                        if (e->select_4 < 0)
                        {
                            e->select_4 = 1;
                        }
                        break;
                    case 0x40:
                        e->select_4++;
                        if (e->select_4 >= 2)
                        {
                            e->select_4 = 0;
                        }
                        break;
                    case 0x2000:
                        Debug_weapon_left_tbl[e->index_6].flags  &= 0xFFFBFFFF;
                        Debug_weapon_left_tbl[e->select_4].flags |= 0x40000;
                        e->index_6 = e->select_4;
                        break;
                }
                wp->cursor_d                               = e->select_4;
                Debug_weapon_left_tbl[e->select_4].text[0] = 0x3E;
            }
            for (i = 0; i < 2; i++)
            {
                Print_page = 0;
                Print(Debug_weapon_left_tbl[i].flags, Debug_weapon_left_tbl[i].text);
            }
            return 0;
        case 3:
            idx = e->index_6;
            if (idx != (sint8)pl[0x171])
            {
                pl[0x171] = pl[0x173] = idx;
                Sce_pl_parts_load();
                Cd_read_sync();
            }
            return 0;
        default:
            return 0;
    }
}

sint32 Debug_item_helmet(DEBUG_WORK *wp)
{
    DEBUG_ENTRY *e;
    sint32 i;
    sint16 idx;
    uint8 *pl;

    pl = (uint8 *)&Player_work;
    e  = &wp->entry[2];
    switch (e->state_0)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                Debug_helmet_tbl[i].flags &= 0xFFFBFFFF;
            }
            e->index_6 = (sint8)pl[0x16A];
            Debug_helmet_tbl[(sint16)e->index_6].flags |= 0x40000;
            // fall through
        case 2:
            if (wp->cursor_d >= 2)
            {
                e->select_4 = 1;
            }
            else
            {
                e->select_4 = wp->cursor_d;
            }
            e->state_0 = 1;
            // fall through
        case 1:
            for (i = 0; i < 2; i++)
            {
                Debug_helmet_tbl[i].text[0] = 0x20;
            }
            if (wp->sel_c == 2)
            {
                switch (wp->pad_4)
                {
                    case 0x10:
                        e->select_4--;
                        if (e->select_4 < 0)
                        {
                            e->select_4 = 1;
                        }
                        break;
                    case 0x40:
                        e->select_4++;
                        if (e->select_4 >= 2)
                        {
                            e->select_4 = 0;
                        }
                        break;
                    case 0x2000:
                        Debug_helmet_tbl[e->index_6].flags  &= 0xFFFBFFFF;
                        Debug_helmet_tbl[e->select_4].flags |= 0x40000;
                        e->index_6 = e->select_4;
                        break;
                }
                wp->cursor_d                          = e->select_4;
                Debug_helmet_tbl[e->select_4].text[0] = 0x3E;
            }
            for (i = 0; i < 2; i++)
            {
                Print_page = 0;
                Print(Debug_helmet_tbl[i].flags, Debug_helmet_tbl[i].text);
            }
            return 0;
        case 3:
            idx = e->index_6;
            if (idx != (sint8)pl[0x16A])
            {
                pl[0x16A] = idx;
                Sce_pl_parts_load();
                Cd_read_sync();
            }
            return 0;
        default:
            return 0;
    }
}

sint32 Debug_item_key_type(DEBUG_WORK *wp)
{
    DEBUG_ENTRY *e;
    sint32 i;
    uint16 idx;

    e = &wp->entry[3];
    switch (e->state_0)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                Debug_key_type_tbl[i].flags &= 0xFFFBFFFF;
            }
            e->index_6 = DEBUG_GAME_54;
            Debug_key_type_tbl[(uint16)e->index_6].flags |= 0x40000;
            // fall through
        case 2:
            if (wp->cursor_d >= 2)
            {
                e->select_4 = 1;
            }
            else
            {
                e->select_4 = wp->cursor_d;
            }
            e->state_0 = 1;
            // fall through
        case 1:
            for (i = 0; i < 2; i++)
            {
                Debug_key_type_tbl[i].text[0] = 0x20;
            }
            if (wp->sel_c == 3)
            {
                switch (wp->pad_4)
                {
                    case 0x10:
                        e->select_4--;
                        if (e->select_4 < 0)
                        {
                            e->select_4 = 1;
                        }
                        break;
                    case 0x40:
                        e->select_4++;
                        if (e->select_4 >= 2)
                        {
                            e->select_4 = 0;
                        }
                        break;
                    case 0x2000:
                        Debug_key_type_tbl[(uint16)e->index_6].flags &= 0xFFFBFFFF;
                        Debug_key_type_tbl[e->select_4].flags |= 0x40000;
                        e->index_6 = e->select_4;
                        break;
                }
                wp->cursor_d                            = e->select_4;
                Debug_key_type_tbl[e->select_4].text[0] = 0x3E;
            }
            for (i = 0; i < 2; i++)
            {
                Print_page = 0;
                Print(Debug_key_type_tbl[i].flags, Debug_key_type_tbl[i].text);
            }
            return 0;
        case 3:
            idx = e->index_6;
            if (idx != DEBUG_GAME_54)
            {
                Pl_key_type_set(&Player_work, idx);
                DEBUG_GAME_54 = wp->entry[3].index_6;
            }
            return 0;
        default:
            return 0;
    }
}

sint32 Debug_item_size(DEBUG_WORK *wp)
{
    DEBUG_ENTRY *e;
    sint32 i;
    sint16 idx;
    uint8 *pl;

    pl = (uint8 *)&Player_work;
    e  = &wp->entry[4];
    switch (e->state_0)
    {
        case 0:
            for (i = 0; i < 2; i++)
            {
                Debug_size_tbl[i].flags &= 0xFFFBFFFF;
            }
            e->index_6 = (sint8)pl[0x16B];
            Debug_size_tbl[(sint16)e->index_6].flags |= 0x40000;
            // fall through
        case 2:
            if (wp->cursor_d >= 2)
            {
                e->select_4 = 1;
            }
            else
            {
                e->select_4 = wp->cursor_d;
            }
            e->state_0 = 1;
            // fall through
        case 1:
            for (i = 1; i >= 0; i--)
            {
                Debug_size_tbl[i].text[0] = 0x20;
            }
            if (4 == wp->sel_c)
            {
                switch (wp->pad_4)
                {
                    case 0x10:
                        e->select_4--;
                        if (e->select_4 < 0)
                        {
                            e->select_4 = 1;
                        }
                        break;
                    case 0x40:
                        e->select_4++;
                        if (e->select_4 >= 2)
                        {
                            e->select_4 = 0;
                        }
                        break;
                    case 0x2000:
                        Debug_size_tbl[e->index_6].flags  &= 0xFFFBFFFF;
                        Debug_size_tbl[e->select_4].flags |= 0x40000;
                        e->index_6 = e->select_4;
                        break;
                }
                wp->cursor_d                        = e->select_4;
                Debug_size_tbl[e->select_4].text[0] = 0x3E;
            }
            for (i = 0; i < 2; i++)
            {
                Print_page = 0;
                Print(Debug_size_tbl[i].flags, Debug_size_tbl[i].text);
            }
            return 0;
        case 3:
            idx = e->index_6;
            if (idx != (sint8)pl[0x16B])
            {
                pl[0x16B] = idx;
                Sce_pl_parts_load();
                Cd_read_sync();
            }
            return 0;
        default:
            return 0;
    }
}

void Message_event_clear(void)
{
    Message_event.word = 0;
    Message_event_task = 0;
    Message_event_pos  = 0;
}

void Message_event_set(sint32 arg0, sint32 arg1, sint32 arg2, sint32 arg3)
{
    MESSAGE_EVENT *fp;

    fp = (MESSAGE_EVENT *)&Message_event;
    if (*(sint8 *)&Game_work == 3)
    {
        Message_event.flag = 1;
        Message_event_mode = arg1;
        if (arg1 & 2)
        {
            Message_event_step = 2;
        }
        else
        {
            Message_event_step = 0;
        }
        fp->value_4 = arg2;
        fp->value_5 = arg3;
        fp->value_6 = 0;
        fp->value_8 = arg0;
    }
}

void Message_event_update(void)
{
    PL_WORK *pl;
    MESSAGE_EVENT *fp;

    pl = &Player_work;
    fp = (MESSAGE_EVENT *)&Message_event;
    if (*(sint8 *)&Message_event == 0)
    {
        return;
    }
    switch (*(sint8 *)&Message_event_step)
    {
        case 0:
            Player_work.routine_1                 = 0x10;
            Player_work.routine_2                 = 0;
            *(uint32 *)&Player_work.table180[0].z = 0;
            Player_work.camera_run_flag           = 0;
            (*(sint8 *)&Message_event_step)++;
            MojiTaskExec2(*(uint8 *)&Message_event_task, Message_event_mes);
            if (Message_event_mode & 0x10)
            {
                Player_work.atari_off_flag = 1;
            }
            break;
        case 1:
            if (Message_event_mode & 1)
            {
                pl->routine_0 &= 0xFD;
            }
            else
            {
                pl->routine_0 |= 2;
            }
            if ((uint32)(pl->routine_1 - 0xB) < 2)
            {
                MojiTaskKill();
            }
            if (!(Moji_flag & Message_event_flag_tbl[(uint8)fp->value_4]))
            {
                if (!(fp->mode_1 & 4))
                {
                    pl->routine_0 |= 2;
                }
                if (!(fp->mode_1 & 8) && pl->routine_1 == 0x10)
                {
                    pl->routine_2++;
                }
                if (fp->mode_1 & 0x10)
                {
                    pl->atari_off_flag = 0;
                }
                fp->flag_0 = 0;
            }
            break;
        case 2:
            *(uint32 *)&Player_work.table180[0].z = 0;
            Player_work.camera_run_flag           = 0;
            (*(sint8 *)&Message_event_step)++;
            MojiTaskExec2(*(uint8 *)&Message_event_task, Message_event_mes);
            break;
        case 3:
            if (Message_event_mode & 1)
            {
                pl->routine_0 &= 0xFD;
            }
            else
            {
                pl->routine_0 |= 2;
            }
            if ((uint32)(pl->routine_1 - 0xB) < 2)
            {
                MojiTaskKill();
            }
            if (!(Moji_flag & Message_event_flag_tbl[(uint8)fp->value_4]))
            {
                fp->flag_0 = 0;
                pl->routine_0 |= 2;
            }
            break;
    }
}

void Game_logo_init(void)
{
    sint32 i;
    LOGO_WORK *wp;

    wp = Game_logo_work;
    for (i = 0; i < 4; i++, wp++)
    {
        *(uint32 *)&wp->active_0    = 0;
        *(uint32 *)&wp->draw_mode_4 = 0;
        wp->sprite_8                = 0;
    }
}

void Game_logo_kill(sint32 index)
{
    sint32 i;
    LOGO_WORK *wp;

    if (index < 0)
    {
        wp = Game_logo_work;
        // The accumulator is the loop counter itself.
        for (i = 0; i < 4; i++)
        {
            i |= wp->flag_1;
            wp++;
        }
        if (i != 0)
        {
            Obj_work_flag_change(0x3FF, 2);
        }
        Game_logo_init();
        return;
    }
    wp           = &Game_logo_work[index];
    wp->active_0 = 0;
    if (wp->flag_1 != 0)
    {
        Obj_work_flag_change(0x3FF, 2);
    }
}

void Game_logo_set(sint32 index, sint32 arg)
{
    LOGO_WORK *wp;

    wp              = &Game_logo_work[index];
    wp->active_0    = 1;
    wp->layer_5     = arg >> 16;
    wp->draw_mode_4 = Game_logo_mode_tbl[arg & 0xFF][0];
    wp->kind_2      = Game_logo_tbl[arg & 0xFF][0];
    wp->sprite_8    = Game_logo_sprite_tbl[arg & 0xFF][0];
    if (arg >= 0)
    {
        wp->flag_1 = 1;
        Obj_work_flag_change(0x3FF, 1);
    }
    else
    {
        wp->flag_1 = 0;
    }
}

void Game_logo_draw(void)
{
    sint32 i;
    LOGO_WORK *wp;

    if (Draw_stop == 0)
    {
        wp = Game_logo_work;
        for (i = 0; i < 4; i++)
        {
            if (wp->active_0 != 0)
            {
                Game_logo_draw_tbl[wp->kind_2](wp);
            }
            wp++;
        }
    }
}

void Game_logo_draw_sprites(LOGO_WORK *wp)
{
    LOGO_SPRITE *rec;
    DEBUG_PRIM *start;
    DEBUG_PRIM *p;
    sint32 d;

    rec   = (LOGO_SPRITE *)wp->sprite_8;
    start = *(DEBUG_PRIM **)0x1F800070;
    p     = start;
    // The first tag store stays: the value_4 load between the two may alias it.
    p->tag  = 0x02000000;
    p->rgbc = (uint32)wp->draw_mode_4 | 0xE1000000;
    p->tag  = (((uint32)(p + 1)) & 0xFFFFFF) | 0x02000000;
    p->xy   = 0;
    p++;
    do
    {
        p->tag     = (((uint32)(p + 1)) & 0xFFFFFF) | 0x04000000;
        p->rgbc    = 0x64808080;
        p->xy      = rec->xy_4;
        p->uv_clut = rec->uv_8;
        p->wh      = rec->wh_c;
        switch ((sint8)(rec->head_0 >> 8))
        {
            case 1:
                if (*(uint16 *)0x1F800002 & 0x10)
                {
                    continue;
                }
                break;
            case 2:
                if (((Game_work.play_time / 15) % 60) & 1)
                {
                    continue;
                }
                break;
            case 3:
                d = Player_work.life_max;
                if (d > 0x50)
                {
                    d = ((d - 0x41) >> 4) * 5;
                    *(uint8 *)&p->uv_clut -= d;
                    *(uint16 *)&p->wh += d;
                }
                break;
        }
        p++;
    } while ((sint16)(++rec)->head_0 >= 0);
    addPrims(&DEBUG_OT[wp->layer_5], start, p - 1);
    *(DEBUG_PRIM **)0x1F800070 = p;
}
