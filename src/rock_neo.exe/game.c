#include "common.h"
#include "game.h"
#include "cd.h"
#include "code_800133d8.h"

void Game_task(void)
{
    GAME_WORK *wp;

    wp                        = &Game_work;
    GAME_SCRATCH_MODE         = 2;
    *(uint32 *)&wp->routine_0 = 0;
    while (1)
    {
        Game_main_tbl[(sint8)wp->routine_0](wp);
        Work_close_apply();
        play_time_count();
        soft_reset_check();
        Thread_wait(1);
    }
}

void Game_init(GAME_WORK *wp)
{
    sint32 mode;
    sint32 i;

    mode               = wp->flags_82 & 1;
    wp->work04.value04 = 0;
    wp->work08.value08 = 0;
    wp->stage_file     = -1;
    wp->room_file      = -1;
    wp->value6c        = -1;
    wp->mode_request   = 0;
    wp->aim_lock       = 0;
    Room_entry_mode    = 0;
    Work_init_all(1);
    if (mode == 0)
    {
        Game_work_new();
    }
    else
    {
        Game_work_load();
    }
    Player_init(mode);
    Sce_flag_init(mode);
    Map_obj_state_reset(mode);
    Automap_reset(mode);
    Records_init(mode);
    Message_event_clear();
    Sound_bgm_tbl_set();
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    for (i = 0; i < 16; i++)
    {
        wp->slots[i] = 0;
    }
    Param_tbl_select();
    Sce_flag_on(0x1FE);
    Sce_flag_on(0x38A);
    Sce_flag_on(0x3C7);
}

void Game_stage_load(GAME_WORK *wp)
{
    ROOM_ENTRY *entry;

    entry = &Room_entry;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            Sce_flag_on(0x527);
            if (!(wp->flags_82 & 1) && wp->difficulty == 0)
            {
                Sce_flag_on(0x510);
                Sce_flag_on(0x522);
                Sce_flag_on(0x446);
                Sce_flag_on(0x448);
            }
            break;
        case 1:
            Sound_fade_wait();
            break;
    }
    if (entry->flags15 == 0)
    {
        wp->stage_no = entry->stage;
        wp->area_no  = entry->room;
        wp->sce_no   = wp->flags_53;
        player_entry_set(&Player_work, entry, 1);
    }
    Sce_stage_load();
    wp->routine_0 = 2;
    wp->routine_1 = 1;
    wp->flags_82 &= 0xFE;
}

void Game_room_load(GAME_WORK *wp)
{
    ROOM_ENTRY *entry;

    entry = &Room_entry;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Room_entry_flags == 0)
            {
                wp->area_no = Room_entry_room;
                wp->sce_no  = wp->flags_53;
                player_entry_set(&Player_work, entry, 1);
            }
            Sound_fade_wait();
            // fall through
        case 1:
            Camera_init();
            Sce_room_load();
            entry->mode   = 0;
            wp->routine_0 = 3;
            wp->routine_1 = 0;
            break;
    }
}

void Game_play(GAME_WORK *wp)
{
    ROOM_ENTRY *entry;
    PL_WORK *player;
    GAME_DELTA delta;

    Sce_update();
    Message_event_update();
    entry  = &Room_entry;
    player = &Player_work;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (Fade_busy == 0)
            {
                if (entry->fade_in == 255)
                {
                    wp->routine_1 += 2;
                }
                else
                {
                    Fade_start(entry->fade_in);
                    wp->routine_1++;
                }
                game_update();
                Camera_work.pos_prev_A8 = Camera_work.pos_98;
                Sound_bgm_start();
            }
            break;
        case 1:
            game_update();
            fade_wait_next(wp);
            break;
        case 2:
            if (entry->mode != 0)
            {
                if (entry->mode == -1)
                {
                    if (Scene_work == 0)
                    {
                        delta.y = 0;
                        delta.x = entry->dest.v.x - player->position.x;
                        delta.z = entry->dest.v.z - player->position.z;
                        Camera_work.pos_98.x += delta.x;
                        Camera_work.pos_98.y += delta.y;
                        Camera_work.pos_98.z += delta.z;
                        Camera_pos_shift(&delta);
                        Obj_work_flag_change(0x200, 0x80);
                        Work_room_change(0x1FE, &delta);
                    }
                    else
                    {
                        Work_room_change(0x1FE, NULL);
                    }
                    wp->area_no = entry->room;
                    wp->sce_no  = wp->flags_53;
                    player_entry_set(player, entry, 0);
                    Sce_room_load();
                    entry->mode = 0;
                }
                else
                {
                    wp->routine_1++;
                    player->flags_bd |= 0x40;
                }
            }
            else if (Scene_work == 0 && Fade_busy == 0 && !(Moji_flag & 0x0F000000) &&
                     player->life >= 0 && (sint8)player->flags_bd == 0 && player->kind == 1)
            {
                if ((Joy1.pressed & 8) || Joy1.type == 255)
                {
                    *(uint32 *)&wp->routine_0 = 4;
                    break;
                }
                if ((Joy1.pressed & 1) && wp->aim_lock == 0)
                {
                    if (Automap_flag != 0)
                    {
                        *(uint32 *)&wp->routine_0 = 7;
                        break;
                    }
                    if (wp->stage_no >= 3 && wp->stage_no != 26)
                    {
                        *(uint32 *)&wp->routine_0 = 8;
                        break;
                    }
                }
            }
            game_update();
            if (wp->mode_request != 0)
            {
                if (wp->mode_request == 1)
                {
                    *(uint32 *)&wp->routine_0 = 5;
                }
                if (wp->mode_request == 2)
                {
                    *(uint32 *)&wp->routine_0 = 6;
                }
                wp->mode_request = 0;
            }
            break;
        case 3:
            game_update();
            Sound_bgm_change_check();
            if (entry->fade_out == 255)
            {
                wp->routine_1 += 2;
                break;
            }
            if (entry->fade_out < 16)
            {
                wp->routine_1++;
            }
            else
            {
                player->invincible_flag  = 0;
                player->invincible_timer = 0;
                player->flags06         |= 3;
                wp->routine_1 += 2;
            }
            Fade_start(entry->fade_out);
            break;
        case 4:
            game_update();
            fade_wait_next2(wp);
            break;
        case 5:
            game_update();
            entry->mode++;
            wp->routine_1++;
            break;
        case 6:
            if (entry->mode == 3)
            {
                if (wp->stage_no != entry->stage)
                {
                    wp->routine_0 = 1;
                    wp->routine_1 = 1;
                }
                else
                {
                    wp->routine_0 = 2;
                    wp->routine_1 = 0;
                }
                Map_obj_state_save();
                MojiTaskKill();
                Game_logo_kill(-1);
                Message_event_clear();
            }
            else
            {
                game_update();
            }
            break;
        case 7:
            game_update();
            wp->routine_0 = 9;
            wp->routine_1 = 0;
            break;
    }
}

void game_update(void)
{
    sint32 index;
    CODE800133D8_LINK *link;

    Stack_scratch_set();
    Play_time_label_set();
    eve_work_move();
    Player_move();
    Obj_player_dist_calc();
    Gauge_update();
    work_5a4_move();
    Em_work_move();
    shl_work_move();
    effect_stage_move();
    work_50_move();
    Solid_check();
    Player_atari_set();
    pl_shl_work_move();
    effect_common_move();
    Camera_update();
    Atari_check();
    Map_obj_break_update();
    Automap_update();
    Map_draw();
    Map_layer_draw();
    Work_draw_all();
    Stack_scratch_restore();
    Em_work_draw();
    index = CODE800133D8_DISPLAY_INDEX;
    link  = Disp_env_ptr;
    setaddr(Ot_buf[index], getaddr(&link->tag));
    setaddr(&link->tag, &Ot_buf[index][0x1000] - 1);
}

void player_entry_set(PL_WORK *wp, ROOM_ENTRY *entry, sint32 reset)
{
    wp->position.x = wp->position_prev.x = entry->dest.v.x;
    wp->position.y = wp->position_prev.y = entry->dest.v.y;
    wp->position.z = wp->position_prev.z = entry->dest.v.z;
    wp->position_fixed.x = wp->position_fixed_prev.x = entry->dest.v.x << 16;
    wp->position_fixed.y = wp->position_fixed_prev.y = entry->dest.v.y << 16;
    wp->position_fixed.z = wp->position_fixed_prev.z = entry->dest.v.z << 16;
    wp->rotation.y = wp->rotation_prev.y = entry->rot;
    if (reset)
    {
        wp->air_flag = wp->air_flag_old = 0;
    }
    if (wp->kind == 3)
    {
        wp->position_saved       = wp->position;
        wp->position_saved_fixed = wp->position_fixed;
        wp->rotation_saved       = wp->rotation;
    }
}

void Game_sub_screen(GAME_WORK *wp)
{
    PL_WORK *player;

    player = &Player_work;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            if (CODE800133D8_DISPLAY_INDEX != 0)
            {
                Disp_ot_skip  = 1;
                Prim_buf_mode = 1;
                MojiTaskKill();
                Game_logo_init();
                Sound_key_off_voice(0x10);
                Sound_key_off_voice(0x16);
                Sound_key_off_voice(0x17);
                Fade_start(0);
                wp->routine_1++;
            }
            break;
        case 1:
            Disp_ot_skip = 0;
            Sub_screen_open();
            Cd_subcmd(0, 1, 0);
            wp->routine_1++;
            break;
        case 2:
            wp->routine_1 += Sub_screen_main();
            break;
        case 3:
            Disp_ot_skip  = 1;
            Prim_buf_mode = 0;
            Sce_pl_parts_load();
            wp->routine_1++;
            break;
        case 4:
            if (Cd_read_sync2() == 0)
            {
                Disp_ot_skip = 0;
                Sub_screen_sound_reinit(player);
                player->flags_bd &= 0xBF;
                MojiTaskKill();
                Game_logo_kill(-1);
                wp->routine_0 = 3;
                wp->routine_1 = 1;
            }
            break;
    }
}

void Game_support(GAME_WORK *wp)
{
    PL_WORK *player;
    sint32 sound;
    sint32 result;

    player = &Player_work;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            player->flags_bd |= 0x40;
            if (Sound_fade_flags == 0)
            {
                if (*(uint16 *)&Game_work.stage_no == 0x603 ||
                    *(uint16 *)&Game_work.stage_no == 0xB13 ||
                    *(uint16 *)&Game_work.stage_no == 0x61B)
                {
                    sound = 0xCF;
                }
                else
                {
                    sound = 0xCE;
                }
                Cd_seek_file(sound);
                Fade_start(0x17);
                Sound_fade_start(0x10);
                wp->routine_1++;
            }
            game_update();
            break;
        case 1:
            if (Disp_ot_skip == 0)
            {
                game_update();
            }
            else
            {
                wp->routine_1++;
            }
            break;
        case 2:
            if (Sound_fade_flags == 0)
            {
                Sound_seq_stop_all();
                Sound_se_stop_all();
                MojiTaskKill();
                Game_logo_init();
                if (*(uint16 *)&Game_work.stage_no == 0x603 ||
                    *(uint16 *)&Game_work.stage_no == 0xB13 ||
                    *(uint16 *)&Game_work.stage_no == 0x61B)
                {
                    sound = 0xCF;
                }
                else
                {
                    sound = 0xCE;
                }
                Cd_read_comb(sound);
                wp->routine_1++;
            }
            break;
        case 3:
            if (Cd_read_sync2() == 0)
            {
                sup_init();
                Light_player_set();
                wp->routine_1++;
            }
            break;
        case 4:
            if (Fade_busy != 0)
            {
                break;
            }
            Fade_start(1);
            wp->routine_1++;
            // fall through
        case 5:
            result = sup_run();
            if (result != 0)
            {
                if (result > 0)
                {
                    Cd_seek_file(0x17);
                    support_warp_set(result);
                    Sound_fade_start(0x10);
                    Fade_start(0x15);
                    wp->routine_1++;
                }
                else
                {
                    wp->routine_1 = 2;
                }
            }
            break;
        case 6:
            if (Sound_fade_flags == 0)
            {
                MojiTaskKill();
                Game_logo_kill(-1);
                Cd_read_comb(0x17);
                wp->routine_1++;
            }
            break;
        case 7:
            if (Fade_busy == 0 && Cd_read_sync2() == 0)
            {
                player->flags_bd &= 0xBF;
                Camera_init();
                if (Room_entry_mode == 0)
                {
                    Fade_start(1);
                    wp->routine_0 = 3;
                    wp->routine_1 = 1;
                    Sound_bgm_start();
                }
                else
                {
                    wp->routine_0 = 3;
                    wp->routine_1 = 6;
                }
            }
            break;
    }
}

void support_warp_set(sint32 mode)
{
    if (mode == 2)
    {
        Room_entry_mode         = 3;
        Room_entry_stage        = 24;
        Room_entry_dest_y       = -1;
        Room_entry_fade_in      = 255;
        Game_work.warp_stage_no = 27;
        Room_entry_room         = 0;
        Room_entry_dest_x       = 0;
        Room_entry_dest_z       = 0;
        Room_entry_rot          = 0;
        Room_entry_flags        = 0;
        Game_work.warp_area_no  = 1;
    }
}

void Game_mem_card(GAME_WORK *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            wp->routine_1 += Card_screen_exec(1);
            break;
        case 1:
            wp->routine_0 = 3;
            wp->routine_1 = 2;
            break;
    }
    game_update();
}

void Game_auto_map(GAME_WORK *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            Automap_scroll_reset();
            PLAYER_WORK_PTR->flags_bd |= 0x40;
            MojiTaskKill();
            Game_logo_init();
            Fade_start(0);
            Sound_key_off_voice(0x10);
            Sound_key_off_voice(0x16);
            Sound_key_off_voice(0x17);
            wp->routine_1++;
            break;
        case 1:
            Automap_screen_update();
            if ((Joy1.pressed & 1) || (Joy1.pressed & 0x1000))
            {
                Sub_screen_sound_reinit(&Player_work);
                PLAYER_WORK_PTR->flags_bd &= 0xBF;
                MojiTaskKill();
                Game_logo_kill(-1);
                wp->routine_0 = 3;
                wp->routine_1 = 1;
            }
            break;
    }
}

void Game_map_screen(GAME_WORK *wp)
{
    PL_WORK *player;

    player = &Player_work;
    switch ((sint8)wp->routine_1)
    {
        case 0:
            player->flags_bd |= 0x40;
            MojiTaskKill();
            Game_logo_init();
            Fade_start(0);
            Sound_key_off_voice(0x10);
            Sound_key_off_voice(0x16);
            Sound_key_off_voice(0x17);
            Cd_read_comb((sint8)wp->sce_no < 9 ? 0x21 : 0x23);
            wp->routine_1++;
            break;
        case 1:
            if (Cd_read_sync2() == 0)
            {
                Map_screen_init();
                wp->routine_1++;
            }
            break;
        case 2:
            if (Map_screen_task())
            {
                player->flags_bd &= 0xBF;
                MojiTaskKill();
                Game_logo_kill(-1);
                wp->routine_1++;
            }
            break;
        case 3:
            Cd_read_comb(0x15);
            wp->routine_1++;
            break;
        case 4:
            if (Cd_read_sync2() == 0)
            {
                Sub_screen_sound_reinit(player);
                wp->routine_0 = 3;
                wp->routine_1 = 1;
            }
            break;
    }
}

void Game_over(GAME_WORK *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            GAME_SCRATCH_MODE = 4;
            game_update();
            Cd_seek_file(0x19);
            Fade_start(11);
            wp->work08.transition_aperture = 120;
            wp->routine_1++;
            break;
        case 1:
            game_update();
            shutter_draw();
            if ((wp->work08.transition_aperture -= 2) < 0)
            {
                wp->work08.transition_aperture = 0;
            }
            goto wait;
        case 2:
            GAME_SCRATCH_MODE = 2;
            Fade_enable       = 0;
            MojiTaskKill();
            Message_event_clear();
            Game_logo_init();
            Cd_subcmd(0, 1, 0);
            Sound_seq_stop_all();
            Sound_se_stop_all();
            Cd_read_comb(0x19);
            Cd_read_sync();
            wp->work04.words.timer06 = 150;
            wp->routine_1++;
#ifdef PORT
            Sound_call(0x41, 0, 0);
#else
            // Retail passes no a1/a2 (whatever Cd_read_sync left); the port passes 0, 0.
            Sound_call(0x41);
#endif
            Fade_start(2);
            break;
        case 3:
            game_over_draw();
            fade_wait_next(wp);
            break;
        case 4:
            game_over_draw();
            if ((Joy1.pressed & 8) || Sound_seq_end_check(0) == 0)
            {
                wp->routine_1++;
                Sound_fade_start(0x10);
                Fade_start(10);
            }
            break;
        case 5:
            game_over_draw();
        wait:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                wp->routine_1++;
            }
            break;
        case 6:
            Sce_flag_off(0x1FE);
            *(uint16 *)&Code800133D8_work.routine_0 = 1;
            Thread_change(Title_task);
            break;
    }
}

// Same as Game_over except the first fade (15, not 11).
void Game_over2(GAME_WORK *wp)
{
    switch ((sint8)wp->routine_1)
    {
        case 0:
            GAME_SCRATCH_MODE = 4;
            game_update();
            Cd_seek_file(0x19);
            Fade_start(15);
            wp->work08.transition_aperture = 120;
            wp->routine_1++;
            break;
        case 1:
            game_update();
            shutter_draw();
            if ((wp->work08.transition_aperture -= 2) < 0)
            {
                wp->work08.transition_aperture = 0;
            }
            goto wait;
        case 2:
            GAME_SCRATCH_MODE = 2;
            Fade_enable       = 0;
            MojiTaskKill();
            Message_event_clear();
            Game_logo_init();
            Cd_subcmd(0, 1, 0);
            Sound_seq_stop_all();
            Sound_se_stop_all();
            Cd_read_comb(0x19);
            Cd_read_sync();
            wp->work04.words.timer06 = 150;
            wp->routine_1++;
#ifdef PORT
            Sound_call(0x41, 0, 0);
#else
            // Retail passes no a1/a2 (whatever Cd_read_sync left); the port passes 0, 0.
            Sound_call(0x41);
#endif
            Fade_start(2);
            break;
        case 3:
            game_over_draw();
            fade_wait_next(wp);
            break;
        case 4:
            game_over_draw();
            if ((Joy1.pressed & 8) || Sound_seq_end_check(0) == 0)
            {
                wp->routine_1++;
                Sound_fade_start(0x10);
                Fade_start(10);
            }
            break;
        case 5:
            game_over_draw();
        wait:
            if (Fade_busy == 0 && Sound_fade_flags == 0)
            {
                wp->routine_1++;
            }
            break;
        case 6:
            Sce_flag_off(0x1FE);
            *(uint16 *)&Code800133D8_work.routine_0 = 1;
            Thread_change(Title_task);
            break;
    }
}

void play_time_count(void)
{
    if (++Game_work.play_time > GAME_TIMER_MAX)
    {
        Game_work.play_time = GAME_TIMER_MAX;
    }
}

void soft_reset_check(void)
{
    if ((sint8)Game_work.routine_0 >= 3 && (sint8)Game_work.routine_0 != 6 && Card_work == 0)
    {
        if ((Joy1.held & 9) == 9)
        {
            if (Game_work.work08.words.value0a++ >= 61)
            {
                GAME_SCRATCH_MODE = 2;
                MojiTaskKill();
                Message_event_clear();
                Game_logo_init();
                Card_screen_init();
                Sound_se_stop_all();
                Sound_seq_stop_all();
                Cd_subcmd(0, 1, 0);
                Fade_enable = 0;
                Fade_start(8);
                Sce_flag_off(0x1FE);
                *(uint16 *)&Code800133D8_work.routine_0 = 1;
                Thread_change(Title_task);
            }
        }
        else
        {
            Game_work.work08.words.value0a = 0;
        }
    }
}

void fade_wait_next(GAME_WORK *wp)
{
    if (Fade_busy == 0)
    {
        wp->routine_1++;
    }
}

// Same code as fade_wait_next.
void fade_wait_next2(GAME_WORK *wp)
{
    if (Fade_busy == 0)
    {
        wp->routine_1++;
    }
}

void Sound_fade_wait(void)
{
    while (Sound_fade_flags != 0)
    {
        Thread_wait(1);
    }
    Sound_se_stop_all();
}

void game_over_draw(void)
{
    POLY_FT4 *p;

    p                        = *CODE800133D8_PACKET_PTR;
    *CODE800133D8_PACKET_PTR = p + 1;
    setPolyFT4(p);
    p->tpage = GetTPage(0, 0, 320, 256);
    p->clut  = GetClut(0, 496);
    p->x0    = 32;
    p->y0    = 56;
    p->x1    = 287;
    p->y1    = 56;
    p->x2    = 32;
    p->y2    = 184;
    p->x3    = 287;
    p->y3    = 184;
    p->u0    = 0;
    p->v0    = 0;
    p->u1    = 255;
    p->v1    = 0;
    p->u2    = 0;
    p->v2    = 128;
    p->u3    = 255;
    p->v3    = 128;
    p->r0    = 128;
    p->g0    = 128;
    p->b0    = 128;
    AddPrim(&Disp_env_ptr->tag78, p);
}

void shutter_draw(void)
{
    POLY_FT4 *packet;
    POLY_F4 *p;

    packet = *CODE800133D8_PACKET_PTR;
    p      = (POLY_F4 *)packet;
    setPolyF4(p);
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 120 - GAME_WORK_PTR->work08.aperture;
    p->x3 = 320;
    p->y3 = 120 - GAME_WORK_PTR->work08.aperture;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code &= ~2;
    AddPrim(&Disp_env_ptr->tag74, packet++);
    p = (POLY_F4 *)packet;
    setPolyF4(p);
    p->x0 = 0;
    p->y0 = 119 + GAME_WORK_PTR->work08.aperture;
    p->x1 = 320;
    p->y1 = 119 + GAME_WORK_PTR->work08.aperture;
    p->x2 = 0;
    p->y2 = 240;
    p->x3 = 320;
    p->y3 = 240;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code &= ~2;
    AddPrim(&Disp_env_ptr->tag74, packet++);
    *CODE800133D8_PACKET_PTR = packet;
}

void Em_work_move(void)
{
    for (Em_work_cur = Em_work_tbl; (uint32)Em_work_cur < (uint32)&Em_work_tbl[16]; Em_work_cur++)
    {
        if (Em_work_cur->flags & Em_work_cur->active & 1)
        {
            Enemy_move_ptr[Em_work_cur->kind][Em_work_cur->id2](Em_work_cur);
        }
    }
}

void work_5a4_move(void)
{
    for (Work_5A4_cur = Work_5A4_tbl; (uint32)Work_5A4_cur < (uint32)&Work_5A4_tbl[4];
         Work_5A4_cur++)
    {
        if (Work_5A4_cur->flags & Work_5A4_cur->active & 1)
        {
            GAME_TABLE_5A4[Work_5A4_cur->kind][Work_5A4_cur->id2](Work_5A4_cur);
        }
    }
}

void pl_shl_work_move(void)
{
    for (Shl_work_cur = Pl_shl_work_tbl; (uint32)Shl_work_cur < (uint32)&Pl_shl_work_tbl[16];
         Shl_work_cur++)
    {
        if (Shl_work_cur->flags & Shl_work_cur->active & 1)
        {
            D_80089820[Shl_work_cur->kind](Shl_work_cur);
        }
    }
}

void shl_work_move(void)
{
    for (Shl_work_cur = Shl_work_tbl; (uint32)Shl_work_cur < (uint32)&Shl_work_tbl[32];
         Shl_work_cur++)
    {
        if (Shl_work_cur->flags & Shl_work_cur->active & 1)
        {
            if (Shl_work_cur->kind < 0x80)
            {
                GAME_TABLE_10C[Shl_work_cur->kind](Shl_work_cur);
            }
            else
            {
                ((GAME_FUNC_10C_RET)D_80089820[Shl_work_cur->kind])(Shl_work_cur);
            }
        }
    }
}

void effect_stage_move(void)
{
    for (Effect_work_cur = Effect_work_tbl; (uint32)Effect_work_cur < (uint32)&Effect_work_tbl[64];
         Effect_work_cur++)
    {
        if (Effect_work_cur->flags & Effect_work_cur->active & 1)
        {
            if (Effect_work_cur->kind < 0x80)
            {
                GAME_TABLE_48[Effect_work_cur->kind](Effect_work_cur);
            }
        }
    }
}

void effect_common_move(void)
{
    for (Effect_work_cur = Effect_work_tbl; (uint32)Effect_work_cur < (uint32)&Effect_work_tbl[64];
         Effect_work_cur++)
    {
        if (Effect_work_cur->flags & Effect_work_cur->active & 1)
        {
            if (Effect_work_cur->kind >= 0x80)
            {
                D_80089858[Effect_work_cur->kind](Effect_work_cur);
            }
        }
    }
}

void eve_work_move(void)
{
    for (Eve_work_cur = Eve_work_tbl; (uint32)Eve_work_cur < (uint32)&Eve_work_tbl[16];
         Eve_work_cur++)
    {
        if (Eve_work_cur->flags & Eve_work_cur->active & 1)
        {
            GAME_TABLE_24[Eve_work_cur->kind](Eve_work_cur);
        }
    }
}

void work_50_move(void)
{
    for (Work_50_cur = Work_50_tbl; (uint32)Work_50_cur < (uint32)&Work_50_tbl[32]; Work_50_cur++)
    {
        if (Work_50_cur->flags & Work_50_cur->active & 1)
        {
            GAME_TABLE_50[Work_50_cur->kind](Work_50_cur);
        }
    }
}
