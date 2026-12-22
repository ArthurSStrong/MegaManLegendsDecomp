#include "common.h"
#include "player.h"
#include "code_8005c258.h"
#include "code_800133d8.h"
#include "code_80037440.h"

// Small data reached through $gp
sint32 Automap_flag;
sint32 gauge_scene_prev;
sint32 gauge_slide_step;
sint32 gauge_slide_timer;
sint32 automap_x;
sint32 automap_y;
sint32 gauge_slide_on;
sint32 automap_cell_size;
sint16 Automap_scroll_x;
sint16 Automap_scroll_y;
sint32 automap_cell_tbl;
sint32 automap_room_no;
sint32 automap_visited_ptr;
sint32 Gauge_count;
sint32 Gauge_drawn;

void Gauge_init(void)
{
    Mem_clear(Gauge_work, (uint8 *)Gauge_work + 0xD4);
    Gauge_work[0].active_00 = 3;
    Gauge_weapon_active     = 3;
    Gauge_count             = 0;
    gauge_slide_step        = 5;
    Scene_work              = 0;
    gauge_scene_prev        = 0;
    gauge_slide_on          = 0;
}

void Gauge_update(void)
{
    sint32 off;
    uint32 i;

    gauge_weapon_exec((CODE5C_WORK *)&Gauge_work[1]);
    if (Pl_invincible_timer > 0)
    {
        Pl_invincible_timer--;
    }
    if (Pl_invisible_timer > 0)
    {
        Pl_invisible_timer--;
    }
    Gauge_drawn = 0;
    if (gauge_scene_prev != Scene_work)
    {
        if (gauge_scene_prev != 0)
        {
            gauge_slide_step = 3;
        }
        else
        {
            gauge_slide_step = 0;
        }
    }
    gauge_scene_prev = Scene_work;
    switch (gauge_slide_step)
    {
        case 0:
        default:
            gauge_slide_timer          = 10;
            gauge_slide_step           = 1;
            Gauge_work[0].slide_0E     = 1;
            Gauge_work[1].slide_0E     = 1;
            Gauge_work[2].slide_0E     = 1;
            Gauge_work[3].slide_0E     = 1;
            Gauge_work[4].slide_0E     = 1;
            CODE5C_GAUGE_SLOT.slide_0E = 1;
            Gauge_work[0].x_14         = 8;
            Gauge_work[0].y_16         = 0x88;
            Gauge_work[1].x_14         = 0x118;
            Gauge_work[1].y_16         = 0xBE;
            Gauge_work[2].x_14         = 0x120;
            Gauge_work[3].x_14         = 0x120;
            Gauge_work[2].y_16         = 0x10;
            Gauge_work[3].y_16         = 0x10;
            Gauge_work[4].y_16         = 0x10;
            CODE5C_GAUGE_SLOT.y_16     = 0x18;
            Gauge_work[4].x_14         = 0x120;
            CODE5C_GAUGE_SLOT.x_14     = 0;
            automap_x                  = 8;
            automap_y                  = 0x60;
            gauge_slide_on             = 1;
            break;
        case 1:
            if (gauge_slide_timer-- != 0)
            {
                off                    = (10 - gauge_slide_timer) * 8;
                Gauge_work[0].x_14     = 8 - off;
                Gauge_work[1].x_14     = off + 0x118;
                Gauge_work[2].x_14     = off + 0x120;
                Gauge_work[3].x_14     = off + 0x120;
                Gauge_work[4].x_14     = off + 0x120;
                CODE5C_GAUGE_SLOT.x_14 = -off;
                automap_x              = 8 - off;
            }
            else
            {
                gauge_slide_step = 2;
            }
            break;
        case 3:
            gauge_slide_timer          = 10;
            off                        = 0x50;
            gauge_slide_step           = 4;
            Gauge_work[0].slide_0E     = 1;
            Gauge_work[1].slide_0E     = 1;
            Gauge_work[2].slide_0E     = 1;
            Gauge_work[3].slide_0E     = 1;
            Gauge_work[4].slide_0E     = 1;
            CODE5C_GAUGE_SLOT.slide_0E = 1;
            Gauge_work[0].x_14         = 8 - off;
            Gauge_work[0].y_16         = 0x88;
            Gauge_work[1].x_14         = off + 0x118;
            Gauge_work[1].y_16         = 0xBE;
            Gauge_work[2].x_14         = off + 0x120;
            Gauge_work[2].y_16         = 0x10;
            Gauge_work[3].x_14         = off + 0x120;
            Gauge_work[3].y_16         = 0x10;
            Gauge_work[4].y_16         = 0x10;
            Gauge_work[4].x_14         = off + 0x120;
            CODE5C_GAUGE_SLOT.x_14     = -off;
            CODE5C_GAUGE_SLOT.y_16     = 0x18;
            automap_x                  = 8 - off;
            break;
        case 4:
            if (gauge_slide_timer-- != 0)
            {
                off                    = gauge_slide_timer * 8;
                Gauge_work[0].x_14     = 8 - off;
                Gauge_work[1].x_14     = off + 0x118;
                Gauge_work[2].x_14     = off + 0x120;
                Gauge_work[3].x_14     = off + 0x120;
                Gauge_work[4].x_14     = off + 0x120;
                CODE5C_GAUGE_SLOT.x_14 = -off;
                automap_x              = 8 - off;
            }
            else
            {
                gauge_slide_step = 5;
            }
            break;
        case 5:
            Gauge_work[0].slide_0E     = 0;
            Gauge_work[1].slide_0E     = 0;
            Gauge_work[2].slide_0E     = 0;
            Gauge_work[3].slide_0E     = 0;
            Gauge_work[4].slide_0E     = 0;
            CODE5C_GAUGE_SLOT.slide_0E = 0;
            gauge_slide_on             = 0;
            break;
        case 2:
            return;
    }
    if (Gauge_work[0].active_00 & 1)
    {
        gauge_life_exec((CODE5C_WORK *)&Gauge_work[0]);
    }
    if (Gauge_work[0].active_00 & 2)
    {
        gauge_life_draw(&Gauge_work[0]);
    }
    if (Player_work.weapon_left_no != 0 && (Gauge_work[1].active_00 & 2))
    {
        gauge_weapon_draw(&Gauge_work[1]);
    }
    for (i = 0; i < 3; i++)
    {
        if (Gauge_work[i + 2].active_00 & 1)
        {
            gauge_enemy_exec((CODE5C_WORK *)&Gauge_work[i + 2]);
        }
        if (Gauge_work[i + 2].active_00 & 2)
        {
            gauge_enemy_draw(&Gauge_work[i + 2]);
        }
    }
    if (Gauge_work[5].active_00 & 2)
    {
        gauge_boss_draw(&Gauge_work[5]);
    }
}

void gauge_life_exec(CODE5C_WORK *wp)
{
    Gauge_life_routine_tbl[wp->routine_4](wp);
}

void Gauge_life_watch(CODE5C_WATCH *wp)
{
    PL_WORK *pl;

    if (wp->done_0F == 0)
    {
        pl = &Player_work;
        if ((uint8)(wp->mode_0D - 1) < 2)
        {
            wp->count_18 += 1;
            if (wp->active_0C != 0)
            {
                wp->idle_0A += 1;
            }
            else
            {
                wp->idle_0A = 0;
            }
            if (*(uint32 *)&pl->position == *(uint32 *)&pl->position_prev &&
                pl->position.z == pl->position_prev.z)
            {
                wp->still_0B += 1;
            }
            else
            {
                wp->still_0B = 0;
            }
        }
        if ((sint16)wp->count_18 >= 0x96 || (sint8)wp->still_0B >= 0x5A ||
            ((sint8)wp->idle_0A >= 0x3C && (sint8)wp->still_0B >= 0x3C))
        {
            Gauge_hide();
        }
    }
}

void Gauge_life_nop_1(void)
{
}

void Gauge_life_nop_2(void)
{
}

void gauge_weapon_exec(CODE5C_WORK *wp)
{
    Gauge_weapon_routine_tbl[wp->routine_4](wp);
}

void Gauge_buster_recharge(CODE5C_REPEAT *wp)
{
    PL_WORK *pl;
    sint32 target;
    sint32 limit;

    pl     = &Player_work;
    target = Player_weapon_bullet_calc(pl, 1);
    limit  = (pl->weapon_data[Player_work.weapon_left_no].bullet_level != 7) ? 0x11 : 0;
    if (Player_work.weapon_left_no == 1)
    {
        if (Player_work.weapon_data[1].bullet_left == 0)
        {
            if (target < 2)
            {
                return;
            }
        }
        else if (target <= 0)
        {
            return;
        }
        wp->count_0F += 1;
        if (wp->count_0F < limit)
        {
            return;
        }
        wp->count_0F                                    = 0;
        pl->weapon_data[pl->weapon_left_no].bullet_left = target;
    }
}

void gauge_enemy_exec(CODE5C_WORK *wp)
{
    Gauge_enemy_routine_tbl[wp->routine_4](wp);
}

void Gauge_enemy_nop_0(void)
{
}

void gauge_life_draw(CODE5C_SLOT *wp)
{
    sint32 x;
    sint32 y;
    sint32 face;
    sint32 len;
    sint32 hp;
    sint32 rest;
    uint32 n;
    uint32 i;

    Gauge_drawn |= 1;
    if (wp->slide_0E != 0)
    {
        x = wp->x_14;
        y = wp->y_16;
    }
    else
    {
        x = 8;
        y = 0x88;
    }
    if (++wp->anim_08 >= 0xC)
    {
        wp->anim_08 = 0;
    }
    if (wp->byte_0C != 0)
    {
        hud_sprite_draw(&Gauge_life_alert_sprite_tbl[Gauge_life_alert_anim[wp->anim_08]], x, y, 0);
    }
    if (wp->byte_0C == 1)
    {
        wp->byte_0C = 0;
    }
    switch (wp->state_0D)
    {
        case 0:
            face = 0;
            break;
        case 1:
            face = 4;
            break;
        case 2:
            face = Gauge_life_open_anim[wp->timer_09];
            if (--wp->timer_09 == 0)
            {
                wp->state_0D = 1;
            }
            break;
        case 3:
            face = Gauge_life_close_anim[wp->timer_09];
            if (--wp->timer_09 == 0)
            {
                wp->state_0D = 0;
            }
            break;
        default:
            face = 0;
            break;
    }
    len = (Player_work.life_max >> 4) * 5 - 10;
    hud_sprite_draw(&Gauge_life_sprite_tbl[face][0], x, y - len, 0);
    hud_sprite_draw(&Gauge_life_sprite_tbl[face][2], x, y, 0);
    hud_sprite_draw(&Gauge_life_sprite_tbl[face][1], x, y - len,
                    Gauge_life_sprite_tbl[face][1].width | (len << 8));
    hud_sprite_draw(&Gauge_life_sprite_tbl[face][3], x, y, 0);
    hp = Player_work.life;
    if (hp > 0)
    {
        n    = hp >> 4;
        rest = hp - (n << 4);
        for (i = 0; i < n; i++)
        {
            hud_sprite_draw(&Gauge_life_cell_sprite, x, y - i * 5, 0);
        }
        if (rest != 0)
        {
            hud_sprite_draw(&Gauge_life_rest_sprite, x, y - n * 5, 0);
        }
    }
    hud_sprite_draw(&Gauge_life_sprite_tbl[face][4], x, y - len, ((len + 0x10) << 8) | 0x10);
}

// FAKE MATCH: one dead conditional store (`level = 0`), kept only for register allocation.
// The dead store under x != 0x118 matters: flow deletes it, but its jump survives until
// jump2, so the code after the call starts a new block. tbl and lim are then global pseudos
// set before that label: combine can't fold the table address into the load, and the
// condition's temporary (v0) pushes them into a2/a3, where sched2 hoists both to the top.
void gauge_weapon_draw(CODE5C_SLOT *wp)
{
    CODE5C_RECT unused; // retail's frame has 8 unexplained bytes
    PL_WORK *pl;
    sint32 x;
    sint32 y;
    sint32 dy;
    sint32 max;
    sint32 fill;
    sint32 shift;
    sint32 level;
    CODE374_VALUES **tbl;
    sint32 lim;

    Gauge_drawn |= 2;
    pl = &Player_work;
    if (wp->slide_0E != 0)
    {
        x = wp->x_14;
        y = wp->y_16;
    }
    else
    {
        x = 0x118;
        y = 0xBE;
    }
    dy = 0;
    if (wp->state_0D != 0)
    {
        dy = wp->y_1A;
    }
    hud_sprite_draw(&Gauge_weapon_base_sprite, x, y, 0);
    tbl = Weapon_param_tbl;
    lim = 0x7FFF;
    if (x != 0x118)
    {
        level = 0; // dead store; see above
    }
    shift = Weapon_gauge_shift[pl->weapon_right_no].shift;
    level = pl->weapon_data[pl->weapon_right_no].bullet_left - 1;
    max   = tbl[pl->weapon_right_no][pl->weapon_data[pl->weapon_right_no].bullet_level].value1;
    fill  = ((level + ((1 << shift) >> 16)) << 16) >> shift;
    if (max == lim)
    {
        hud_sprite_draw(&Gauge_weapon_inf_sprite, x, y + dy, 0);
    }
    else
    {
        max = (max << 16) >> shift;
        if (fill != 0)
        {
            hud_sprite_draw(&Gauge_weapon_fill_sprite[0], x, y + dy - fill + 1,
                            Gauge_weapon_fill_sprite[0].width | ((fill - 1) << 8));
            hud_sprite_draw(&Gauge_weapon_fill_sprite[1], x, y + dy - fill, 0);
        }
        hud_sprite_draw(&Gauge_weapon_frame_sprite, x, y + dy - max,
                        Gauge_weapon_frame_sprite.width | (max << 8));
    }
    hud_sprite_draw(&Gauge_weapon_top_sprite, x, y + dy - max, 0);
}

void gauge_enemy_draw(CODE5C_SLOT *wp)
{
    sint32 shift;
    sint32 mask;
    sint32 len;
    sint32 full;
    sint32 set;
    sint32 x;
    sint32 y;

    Gauge_drawn |= 4;
    shift = wp->byte_0C >> 4;
    mask  = (1 << shift) - 1;
    if (wp->owner_20->life > 0)
    {
        len = (uint32)(wp->owner_20->life + mask) >> shift;
    }
    else
    {
        len = 0;
    }
    full = wp->owner_20->life_max >> shift;
    set  = wp->byte_0C & 0xF;
    if (wp->slide_0E != 0)
    {
        x = wp->x_14;
        y = wp->y_16;
    }
    else
    {
        x = 0x120;
        y = 0x10;
    }
    if (wp->state_0D != 0)
    {
        x += wp->x_18;
        y += wp->y_1A;
    }
    hud_sprite_draw(&Gauge_enemy_sprite_tbl[set][0], x, y, 0);
    hud_sprite_draw(&Gauge_enemy_sprite_tbl[set][1], x - full, y, 0);
    if (len > 0)
    {
        hud_sprite_draw_color(&Gauge_enemy_sprite_tbl[set][3], x - len + 1, y,
                              (Gauge_enemy_sprite_tbl[set][3].height << 8) | len, wp->word_10);
        hud_sprite_draw_color(&Gauge_enemy_sprite_tbl[set][4], x - len, y,
                              (Gauge_enemy_sprite_tbl[set][4].height << 8) | 1, wp->word_10);
    }
    hud_sprite_draw(&Gauge_enemy_sprite_tbl[set][2], x - full, y,
                    (Gauge_enemy_sprite_tbl[set][2].height << 8) | full);
}

void gauge_boss_draw(CODE5C_SLOT *wp)
{
    sint32 shift;
    sint32 len;
    sint32 full;
    sint32 mask;
    sint32 x;
    sint32 y;

    Gauge_drawn |= 4;
    shift = wp->byte_0C;
    mask  = (1 << shift) - 1;
    if (*(sint16 *)((uint8 *)&Game_work + 0x5C) > 0)
    {
        len = (uint32)(*(sint16 *)((uint8 *)&Game_work + 0x5C) + mask) >> shift;
    }
    else
    {
        len = 0;
    }
    full = *(sint16 *)((uint8 *)&Game_work + 0x5E) >> shift;
    if (wp->slide_0E != 0)
    {
        x = wp->x_14;
        y = wp->y_16;
    }
    else
    {
        x = 0;
        y = 0x18;
    }
    if (wp->state_0D != 0)
    {
        x += wp->x_18;
        y += wp->y_1A;
    }
    hud_sprite_draw(&Hud_sprite_tbl[0], x, y, 0);
    hud_sprite_draw(&Hud_sprite_tbl[1], x + full, y, 0);
    if (len > 0)
    {
        hud_sprite_draw(&Hud_sprite_tbl[3], x - 1, y, (Hud_sprite_tbl[3].height << 8) | len);
        hud_sprite_draw(&Hud_sprite_tbl[4], x + len - 1, y, (Hud_sprite_tbl[4].height << 8) | 1);
    }
    hud_sprite_draw(&Hud_sprite_tbl[2], x, y, (Hud_sprite_tbl[2].height << 8) | full);
}

void hud_sprite_draw(CODE5C_SPRITE *spr, sint16 x, sint16 y, uint16 size)
{
    POLY_FT4 *p;
    sint32 dx;
    sint32 dy;
    sint32 w;
    sint32 h;
    sint32 ww;
    sint32 hh;
    uint8 u;
    uint8 v;

    dx = spr->x_off;
    dy = spr->y_off;
    w  = spr->width;
    h  = spr->height;
    if ((uint16)size != 0)
    {
        ww = size & 0xFF;
        hh = (uint16)size >> 8;
    }
    else
    {
        ww = w;
        hh = h;
    }
    u                        = spr->u;
    v                        = spr->v;
    p                        = *(POLY_FT4 **)0x1F800070;
    *(POLY_FT4 **)0x1F800070 = p + 1;
    *(u_long *)p             = 0x09000000;
    *((u_long *)p + 1)       = spr->color;
    *((u_long *)p + 3)       = *((u_long *)spr + 3);
    p->tpage                 = spr->tpage;
    p->x0                    = x + dx;
    p->y0                    = y + dy;
    p->x1                    = x + dx + ww;
    p->y1                    = y + dy;
    p->x2                    = x + dx;
    p->y2                    = y + dy + hh;
    p->x3                    = x + dx + ww;
    p->y3                    = y + dy + hh;
    p->u1                    = u + w;
    p->v1                    = v;
    p->u2                    = u;
    p->v2                    = v + h;
    p->u3                    = u + w;
    p->v3                    = v + h;
    addPrim(&Disp_env_ptr->tag78, p);
}

void hud_sprite_draw_color(CODE5C_SPRITE *spr, sint16 x, sint16 y, uint16 size, sint32 color)
{
    POLY_FT4 *p;
    sint32 dx;
    sint32 dy;
    sint32 w;
    sint32 h;
    sint32 ww;
    sint32 hh;
    uint8 u;
    uint8 v;

    dx = spr->x_off;
    dy = spr->y_off;
    w  = spr->width;
    h  = spr->height;
    if ((uint16)size != 0)
    {
        ww = size & 0xFF;
        hh = (uint16)size >> 8;
    }
    else
    {
        ww = w;
        hh = h;
    }
    u                        = spr->u;
    v                        = spr->v;
    p                        = *(POLY_FT4 **)0x1F800070;
    *(POLY_FT4 **)0x1F800070 = p + 1;
    *(u_long *)p             = 0x09000000;
    *((u_long *)p + 1)       = (color & 0xFFFFFF) | 0x2C000000;
    *((u_long *)p + 3)       = *((u_long *)spr + 3);
    p->tpage                 = spr->tpage;
    p->x0                    = x + dx;
    p->y0                    = y + dy;
    p->x1                    = x + dx + ww;
    p->y1                    = y + dy;
    p->x2                    = x + dx;
    p->y2                    = y + dy + hh;
    p->x3                    = x + dx + ww;
    p->y3                    = y + dy + hh;
    p->u1                    = u + w;
    p->v1                    = v;
    p->u2                    = u;
    p->v2                    = v + h;
    p->u3                    = u + w;
    p->v3                    = v + h;
    addPrim(&Disp_env_ptr->tag78, p);
}

void Gauge_life_keep(void)
{
    Gauge_life_show[0] = 1;
}

// Sets the life gauge's extra animated sprite to stay on (1 shows it for one frame,
// 0 hides it); called while an enemy chases the player.
void Gauge_life_alert(void)
{
    Gauge_life_show[0] = 2;
}

void Gauge_life_auto_hide(void)
{
    Gauge_life_show[0] = 0;
}

void gauge_show(void)
{
    if (Gauge_life_show[1] == 0)
    {
        Gauge_life_show[1] = 2;
        Gauge_life_timer   = 0x1C;
    }
}

void Gauge_hide(void)
{
    if (Gauge_life_show[3] != 1)
    {
        if ((uint8)(Gauge_life_mode - 1) < 2)
        {
            Gauge_life_mode  = 3;
            Gauge_life_timer = 6;
        }
    }
}

void gauge_open_simple(PL_WORK *owner, sint16 x, sint16 y, uint8 kind)
{
    uint32 i;

    if ((uint32)Gauge_count < 3)
    {
        for (i = 0; i < 3; i++)
        {
            if (Gauge_work[i + 2].active_00 == 0)
            {
                goto found;
            }
        }
    }
    return;

found:
    Gauge_count += 1;
    Gauge_work[i + 2].x_18      = x;
    Gauge_work[i + 2].y_1A      = y;
    Gauge_work[i + 2].owner_20  = owner;
    Gauge_work[i + 2].active_00 = 3;
    Gauge_work[i + 2].byte_0C   = kind;
    Gauge_work[i + 2].state_0D  = 1;
}

// word_10 is indexed from slot 2 (retail recomputes i * 0x24 for it instead of reusing the
// scan offset).
void Gauge_open(PL_WORK *owner, sint16 x, sint16 y, uint8 kind, sint32 value)
{
    uint32 i;

    if ((uint32)Gauge_count < 3)
    {
        for (i = 0; i < 3; i++)
        {
            if (Gauge_work[i + 2].active_00 == 0)
            {
                goto found;
            }
        }
    }
    return;

found:
    Gauge_count += 1;
    Gauge_work[i + 2].x_18      = x;
    Gauge_work[i + 2].y_1A      = y;
    Gauge_work[i + 2].active_00 = 3;
    Gauge_work[i + 2].state_0D  = 1;
    Gauge_work[i + 2].byte_0C   = kind;
    (&Gauge_work[2])[i].word_10 = value;
    Gauge_work[i + 2].owner_20  = owner;
}

void Gauge_close(PL_WORK *owner)
{
    uint32 i;
    uint32 slot;

    for (i = 0, slot = 2; i < 3; i++, slot++)
    {
        if (Gauge_work[slot].active_00 != 0 && Gauge_work[slot].owner_20 == owner)
        {
            goto found;
        }
    }
    return;

found:
    Gauge_count -= 1;
    ((uint32 *)&Gauge_work[slot])[0] = 0;
    ((uint32 *)&Gauge_work[slot])[1] = 0;
    ((uint32 *)&Gauge_work[slot])[2] = 0;
    ((uint32 *)&Gauge_work[slot])[3] = 0;
    ((uint32 *)&Gauge_work[slot])[4] = 0;
    ((uint32 *)&Gauge_work[slot])[5] = 0;
    ((uint32 *)&Gauge_work[slot])[6] = 0;
    ((uint32 *)&Gauge_work[slot])[7] = 0;
}

void Gauge_clear(void)
{
    uint32 i;

    Gauge_count = 0;
    for (i = 0; i < 3; i++)
    {
        ((uint32 *)&Gauge_work[i + 2])[0] = 0;
        ((uint32 *)&Gauge_work[i + 2])[1] = 0;
        ((uint32 *)&Gauge_work[i + 2])[2] = 0;
        ((uint32 *)&Gauge_work[i + 2])[3] = 0;
        ((uint32 *)&Gauge_work[i + 2])[4] = 0;
        ((uint32 *)&Gauge_work[i + 2])[5] = 0;
        ((uint32 *)&Gauge_work[i + 2])[6] = 0;
        ((uint32 *)&Gauge_work[i + 2])[7] = 0;
    }
}

void Gauge_boss_set(sint16 arg0, sint16 arg1, uint8 arg2)
{
    Gauge_boss_active.byte = 3;
    Gauge_boss_x.half      = arg0;
    Gauge_boss_y           = arg1;
    Gauge_boss_shift.byte  = arg2;
    Gauge_boss_offset_on   = 1;
}

void Gauge_boss_clear(void)
{
    Gauge_boss_active.word = 0;
    D_800BBE30             = 0;
    D_800BBE34             = 0;
    Gauge_boss_shift.word  = 0;
    D_800BBE3C             = 0;
    D_800BBE40             = 0;
    Gauge_boss_x.word      = 0;
    D_800BBE48             = 0;
}

sint32 Gauge_life_hit_show(sint32 arg0)
{
    if (Pl_invincible_timer > 0)
    {
    fail:
        return 0;
    }
    switch (Gauge_life_mode)
    {
        case 0:
        case 3:
            if (arg0 == 0)
            {
                goto fail;
            }
            gauge_show();
            Gauge_life_idle  = 0;
            Gauge_life_still = 0;
            Gauge_life_count = 0;
            break;
    }
    return 1;
}

uint8 Gauge_hold_get(void)
{
    if (Pl_invincible_timer > 0)
    {
        return 0;
    }
    return Gauge_life_show[3];
}

sint32 Gauge_hold_state(void)
{
    return Gauge_life_show[3];
}

void gauge_nop_d96c(void)
{
}

void gauge_nop_d974(void)
{
}

// Restarts the buster refill counter (Gauge_work[1].count_0F) after a shot.
void Gauge_buster_recharge_reset(void)
{
    Gauge_buster_count = 0;
}

void Gauge_show_hold(void)
{
    if (Pl_invincible_timer <= 0)
    {
        Gauge_life_show[3] = 1;
        gauge_show();
    }
}

void Gauge_show_release(void)
{
    Gauge_life_show[3] = 0;
    Gauge_hide();
}

void Pl_life_full(void)
{
    Player_work.life = Player_work.life_max;
    Gauge_show_release();
}

sint32 Gauge_hold_end(sint32 arg0)
{
    if (arg0 != 0 && Gauge_life_show[3] != 0)
    {
        Gauge_life_show[3] = 0;
        Gauge_life_mode    = 3;
        Gauge_life_timer   = 6;
        return 0;
    }
    return Gauge_life_show[3] == 0;
}

sint32 Pl_life_refill(sint32 arg0)
{
    sint16 cur;
    sint16 target;

    if (arg0 != 0)
    {
        cur    = Player_work.life;
        target = Player_work.life_max;
        if (cur + 2 >= target)
        {
            Player_work.life = target;
            return 1;
        }
        Player_work.life = cur + 2;
        return 0;
    }
    return Player_work.life == Player_work.life_max;
}

sint32 Pl_energy_refill(sint32 arg0)
{
    PL_WORK *pl;
    sint32 target;
    sint16 cur;

    pl     = &Player_work;
    target = Player_weapon_bullet_calc(pl, Player_work.part_index);
    if (target == 0x7FFF)
    {
        return 1;
    }
    if (arg0 != 0)
    {
        cur = pl->weapon_data[Player_work.part_index].bullet_left;
        if (cur + 0x10 >= target)
        {
            pl->weapon_data[Player_work.part_index].bullet_left = target;
            return 1;
        }
        pl->weapon_data[Player_work.part_index].bullet_left = cur + 0x10;
        return 0;
    }
    return pl->weapon_data[Player_work.part_index].bullet_left == target;
}

void Automap_reset(sint32 arg0)
{
    sint32 i;

    if (arg0 == 0)
    {
        for (i = 0; i < 0x280; i++)
        {
            Automap_visited[i] = -1;
        }
    }
    else
    {
        Mem_copy_blocks(&Save_automap, Automap_visited, 0x50);
    }
}

void Automap_room_set(sint32 arg0)
{
    sint32 i;

    Automap_flag = 0;
    if (arg0 != 0)
    {
        for (i = 0; i < 0x40; i++)
        {
            if (Automap_room_tbl[i].stage == 0xFF)
            {
                return;
            }
            if (Automap_room_tbl[i].stage == Game_work.stage_no &&
                Automap_room_tbl[i].room == (sint8)Game_work.area_no)
            {
                Automap_flag        = 3;
                automap_cell_tbl    = arg0;
                automap_room_no     = i;
                automap_visited_ptr = Automap_room_tbl[i].value;
                return;
            }
        }
    }
}

void Automap_update(void)
{
    automap_visit();
    automap_draw();
}

// The negated room origin comes first so the room x/z loads precede the player loads.
void automap_visit(void)
{
    CODE5C_OFS9 dx;
    CODE5C_OFS9 dz;
    uint32 width;
    uint32 height;
    sint32 px;
    sint32 pz;
    sint32 x;
    sint32 z;
    sint32 i;
    uint8 *map;

    dx = Automap_near_x_tbl;
    dz = Automap_near_z_tbl;
    if (Automap_flag & 1)
    {
        width  = Automap_room_tbl[automap_room_no].width;
        px     = (-Automap_room_tbl[automap_room_no].x + Player_work.position.x) >> 9;
        height = Automap_room_tbl[automap_room_no].height;
        pz     = (-Automap_room_tbl[automap_room_no].z + Player_work.position.z) >> 9;
        for (i = 0; i < 9; i++)
        {
            x = px + dx.v[i];
            z = pz + dz.v[i];
            if ((uint32)x < width && (uint32)z < height)
            {
                map = (uint8 *)automap_visited_ptr + ((sint32)(width * z + x) >> 3);
                *map &= ~(0x80 >> (x & 7));
            }
        }
    }
}

// Statement order sets retail's load/store schedule.
void automap_draw(void)
{
    CODE5C_POINT pos;
    CODE5C_POINT size;
    CODE5C_POINT cell;
    CODE5C_RECT rect;
    sint32 room_x;
    sint32 room_z;

    if (*((sint8 *)&Game_work + 0x59) == 0 && (Automap_flag & 2))
    {
        if (gauge_slide_on == 0)
        {
            automap_x = 8;
            automap_y = 0x60;
        }
        room_x            = Automap_room_tbl[automap_room_no].x;
        room_z            = Automap_room_tbl[automap_room_no].z;
        pos.x             = automap_x;
        cell.x            = ((Player_work.position.x - room_x) >> 9) - 5;
        cell.y            = ((Player_work.position.z - room_z) >> 9) - 5;
        size.x            = 0xB;
        pos.y             = automap_y;
        size.y            = 0xB;
        rect.w            = 0x36;
        rect.h            = 0x36;
        rect.x            = pos.x + 6;
        automap_cell_size = 6;
        rect.y            = pos.y - 0x3C;
        automap_map_draw(&pos, &size, &cell, &rect);
        automap_window_draw(&rect);
    }
}

void Automap_scroll_reset(void)
{
    Automap_scroll_x = 0;
    Automap_scroll_y = 0;
}

void Automap_screen_update(void)
{
    CODE5C_POINT pos;
    CODE5C_POINT size;
    CODE5C_POINT cell;
    CODE5C_RECT rect;
    uint16 pad;
    uint32 scale;
    uint32 w;
    uint32 h;
    uint32 mw;
    uint32 mh;

    if (Automap_flag & 2)
    {
        pad = Joy1.held;
        if (pad & 0x10)
        {
            Automap_scroll_y -= 2;
        }
        if (pad & 0x40)
        {
            Automap_scroll_y += 2;
        }
        if (pad & 0x80)
        {
            Automap_scroll_x -= 2;
        }
        if (pad & 0x20)
        {
            Automap_scroll_x += 2;
        }
        if (Automap_scroll_x < -0x20)
        {
            Automap_scroll_x = -0x20;
        }
        if (Automap_scroll_x > 0x20)
        {
            Automap_scroll_x = 0x20;
        }
        if (Automap_scroll_y < -0x20)
        {
            Automap_scroll_y = -0x20;
        }
        if (Automap_scroll_y > 0x20)
        {
            Automap_scroll_y = 0x20;
        }
        scale             = 6;
        w                 = 0x140 / scale;
        h                 = 0xF0 / scale;
        automap_cell_size = scale;
        size.x = mw = Automap_room_tbl[automap_room_no].width;
        size.y = mh = Automap_room_tbl[automap_room_no].height;
        cell.x      = 0;
        cell.y      = 0;
        rect.x      = 0;
        rect.y      = 0;
        rect.w      = 0x140;
        rect.h      = 0xF0;
        pos.x       = Automap_scroll_x + (((w - mw) * scale >> 1) + 1);
        pos.y       = Automap_scroll_y - (((h - mh) * scale >> 1) - 0xF0);
        automap_map_draw(&pos, &size, &cell, &rect);
        automap_screen_back_draw(&rect);
    }
}

void automap_map_draw(CODE5C_POINT *pos, CODE5C_POINT *size, CODE5C_POINT *cell, CODE5C_RECT *rect)
{
    POLY_G4 *arrow;
    DR_AREA *area;
    CODE5C_FT4_WORDS *p;
    RECT clip;
    uint32 width;
    uint32 height;
    sint32 x;
    sint32 y;
    sint32 angle;
    sint32 i;
    sint32 j;
    uint32 cx;
    sint32 left;
    sint32 right;
    sint32 bottom;
    sint32 top;

    if ((sint16)rect->x + (sint16)rect->w >= 0)
    {
        arrow                = CODE5C_PRIM(POLY_G4);
        width                = Automap_room_tbl[automap_room_no].width;
        height               = Automap_room_tbl[automap_room_no].height;
        CODE5C_PRIM(POLY_G4) = arrow + 1;
        // The tags are stored through plain casts and the colour words through a word
        // view; the different alias classes give retail's load/store order.
        *(uint32 *)arrow                 = 0x08000000;
        ((CODE5C_G4_WORDS *)arrow)->rgb0 = 0x3800FFFF;
        ((CODE5C_G4_WORDS *)arrow)->rgb1 = 0xFFFF;
        ((CODE5C_G4_WORDS *)arrow)->rgb2 = 0xFF;
        ((CODE5C_G4_WORDS *)arrow)->rgb3 = 0xFF;
        angle                            = -Player_work.rotation.y;
        x                                = pos->x +
            (((Player_work.position.x - Automap_room_tbl[automap_room_no].x) >> 9) - cell->x) *
                automap_cell_size +
            ((uint32)automap_cell_size >> 1);
        y = pos->y -
            (((Player_work.position.z - Automap_room_tbl[automap_room_no].z) >> 9) - cell->y) *
                automap_cell_size -
            ((uint32)automap_cell_size >> 1);
        arrow->x0 = ((rsin(angle - 0x40) * 6 + 0x800) >> 12) + x;
        arrow->y0 = ((rcos(angle - 0x40) * 6 + 0x800) >> 12) + y;
        arrow->x1 = ((rsin(angle + 0x40) * 6 + 0x800) >> 12) + x;
        arrow->y1 = ((rcos(angle + 0x40) * 6 + 0x800) >> 12) + y;
        arrow->x2 = ((rsin(angle + 0x600) * 4 + 0x800) >> 12) + x;
        arrow->y2 = ((rcos(angle + 0x600) * 4 + 0x800) >> 12) + y;
        arrow->x3 = ((rsin(angle - 0x600) * 4 + 0x800) >> 12) + x;
        arrow->y3 = ((rcos(angle - 0x600) * 4 + 0x800) >> 12) + y;
        addPrim(&Disp_env_ptr->tag78, arrow);

        area = CODE5C_PRIM(DR_AREA)++;
        SetDrawArea(area, &Automap_draw_area[CODE800133D8_DISPLAY_INDEX]);
        addPrim(&Disp_env_ptr->tag78, area);

        for (j = 0; j < size->y; j++)
        {
            if ((uint32)(cell->y + j) < height)
            {
                for (i = 0; i < size->x; i++)
                {
                    cx = cell->x + i;
                    if (cx < width &&
                        (sint8)(((uint8 *)
                                  automap_visited_ptr)[(sint32)(width * (cell->y + j) + cx) >> 3]
                                << (cx & 7)) >= 0)
                    {
                        p            = CODE5C_PRIM(CODE5C_FT4_WORDS)++;
                        *(uint32 *)p = 0x09000000;
                        p->rgb0      = 0x2EC0C0C0;
                        left         = pos->x + i * automap_cell_size;
                        right        = left + automap_cell_size;
                        bottom       = pos->y - j * automap_cell_size;
                        top          = bottom - automap_cell_size;
                        p->xy0       = (top << 16) | (left & 0xFFFF);
                        p->xy1       = (top << 16) | (right & 0xFFFF);
                        p->xy2       = (bottom << 16) | (left & 0xFFFF);
                        p->xy3       = (bottom << 16) | (right & 0xFFFF);
                        switch (*((uint8 *)automap_cell_tbl + (cell->y + j) * width +
                                  (cell->x + i)))
                        {
                            default:
                            case 0:
                                p->uv0 = 0x3E748109;
                                p->uv1 = 0xD810F;
                                p->uv2 = 0x8709;
                                p->uv3 = 0x870F;
                                break;
                            case 1:
                                p->uv0 = 0x3E748101;
                                p->uv1 = 0xD8107;
                                p->uv2 = 0x8701;
                                p->uv3 = 0x8707;
                                break;
                            case 2:
                                p->uv0 = 0x3E748111;
                                p->uv1 = 0xD8117;
                                p->uv2 = 0x8711;
                                p->uv3 = 0x8717;
                                break;
                            case 3:
                                p->uv0 = 0x3E748119;
                                p->uv1 = 0xD811F;
                                p->uv2 = 0x8719;
                                p->uv3 = 0x871F;
                                break;
                            case 4:
                                p->uv0 = 0x3E748121;
                                p->uv1 = 0xD8127;
                                p->uv2 = 0x8721;
                                p->uv3 = 0x8727;
                                break;
                            case 5:
                                p->uv0 = 0x3E748129;
                                p->uv1 = 0xD812F;
                                p->uv2 = 0x8729;
                                p->uv3 = 0x872F;
                                break;
                            case 6:
                                p->uv0 = 0x3E748131;
                                p->uv1 = 0xD8137;
                                p->uv2 = 0x8731;
                                p->uv3 = 0x8737;
                                break;
                            case 7:
                                p->uv0 = 0x3E748139;
                                p->uv1 = 0xD813F;
                                p->uv2 = 0x8739;
                                p->uv3 = 0x873F;
                                break;
                            case 8:
                                p->uv0 = 0x3E748141;
                                p->uv1 = 0xD8147;
                                p->uv2 = 0x8741;
                                p->uv3 = 0x8747;
                                break;
                            case 9:
                                p->uv0 = 0x3E748149;
                                p->uv1 = 0xD814F;
                                p->uv2 = 0x8749;
                                p->uv3 = 0x874F;
                                break;
                            case 10:
                                p->uv0 = 0x3E748909;
                                p->uv1 = 0xD890F;
                                p->uv2 = 0x8F09;
                                p->uv3 = 0x8F0F;
                                break;
                            case 11:
                                p->uv0 = 0x3E748901;
                                p->uv1 = 0xD8907;
                                p->uv2 = 0x8F01;
                                p->uv3 = 0x8F07;
                                break;
                            case 12:
                                p->uv0 = 0x3E748911;
                                p->uv1 = 0xD8917;
                                p->uv2 = 0x8F11;
                                p->uv3 = 0x8F17;
                                break;
                            case 13:
                                p->uv0 = 0x3E748919;
                                p->uv1 = 0xD891F;
                                p->uv2 = 0x8F19;
                                p->uv3 = 0x8F1F;
                                break;
                            case 14:
                                p->uv0 = 0x3E748921;
                                p->uv1 = 0xD8927;
                                p->uv2 = 0x8F21;
                                p->uv3 = 0x8F27;
                                break;
                            case 15:
                                p->uv0 = 0x3E748929;
                                p->uv1 = 0xD892F;
                                p->uv2 = 0x8F29;
                                p->uv3 = 0x8F2F;
                                break;
                            case 16:
                                p->uv0 = 0x3E748931;
                                p->uv1 = 0xD8937;
                                p->uv2 = 0x8F31;
                                p->uv3 = 0x8F37;
                                break;
                            case 17:
                                p->uv0 = 0x3E748939;
                                p->uv1 = 0xD893F;
                                p->uv2 = 0x8F39;
                                p->uv3 = 0x8F3F;
                                break;
                            case 18:
                                p->uv0 = 0x3E748941;
                                p->uv1 = 0xD8947;
                                p->uv2 = 0x8F41;
                                p->uv3 = 0x8F47;
                                break;
                            case 19:
                                p->uv0 = 0x3E748949;
                                p->uv1 = 0xD894F;
                                p->uv2 = 0x8F49;
                                p->uv3 = 0x8F4F;
                                break;
                        }
                        addPrim(&Disp_env_ptr->tag78, p);
                    }
                }
            }
        }

        area   = CODE5C_PRIM(DR_AREA)++;
        clip.x = rect->x;
        clip.y = rect->y + (CODE800133D8_DISPLAY_INDEX << 8);
        clip.w = rect->w;
        clip.h = rect->h;
        SetDrawArea(area, &clip);
        addPrim(&Disp_env_ptr->tag78, area);
    }
}

void automap_window_draw(CODE5C_RECT *rect)
{
    POLY_F4 *p;

    p                       = *(POLY_F4 **)0x1F800070;
    *(POLY_F4 **)0x1F800070 = p + 1;
    *(u_long *)p            = 0x05000000;
    *((u_long *)p + 1)      = 0x2A808080;
    p->x0 = p->x2 = rect->x;
    p->x1 = p->x3 = rect->x + rect->w;
    p->y0 = p->y1 = rect->y;
    p->y2 = p->y3 = rect->y + rect->h;
    addPrim(&Disp_env_ptr->tag78, p);
}

void automap_screen_back_draw(CODE5C_RECT *rect)
{
    POLY_G4 *p;
    sint32 i;

    for (i = 0; i < 2; i++)
    {
        p                            = CODE5C_PRIM(POLY_G4)++;
        *(u_long *)p                 = 0x08000000;
        ((CODE5C_G4_WORDS *)p)->rgb0 = Automap_back_color_tbl[i].color[0] | 0x38000000;
        ((CODE5C_G4_WORDS *)p)->rgb1 = Automap_back_color_tbl[i].color[1];
        ((CODE5C_G4_WORDS *)p)->rgb2 = Automap_back_color_tbl[i].color[2];
        ((CODE5C_G4_WORDS *)p)->rgb3 = Automap_back_color_tbl[i].color[3];
        p->x0 = p->x2 = 0;
        p->x1 = p->x3 = 0x140;
        p->y0 = p->y1 = i * 0x78;
        p->y2 = p->y3 = (i + 1) * 0x78;
        addPrim(&Disp_env_ptr->tag78, p);
    }
}

void Pl_invincible_set(sint16 arg0)
{
    Pl_invincible_timer = arg0;
}

void Pl_invisible_set(sint16 arg0)
{
    Pl_invisible_timer = arg0;
}

sint16 Pl_invincible_get(void)
{
    return Pl_invincible_timer;
}

sint16 Pl_invisible_get(void)
{
    return Pl_invisible_timer;
}

// Resets the sub-screen state machine and saves the equipped weapon bytes before
// Sub_screen_main runs.
void Sub_screen_open(void)
{
    Sub_screen_work        = 0;
    D_800A38F8             = *((uint8 *)&Player_work + 0x450);
    D_800A38F9             = *((uint8 *)&Player_work + 0x451);
    D_800A38FA             = *((uint8 *)&Player_work + 0x452);
    Sub_screen_weapon_save = Player_work.weapon_right_no;
}
