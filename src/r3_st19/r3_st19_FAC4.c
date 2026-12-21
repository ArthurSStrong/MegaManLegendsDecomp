#include "common.h"
#include "st19.h"

#ifdef __wasm32__
void st19_em41_00_open(void);
#endif

void st19_w48_1b_move(STAGE_OBJ *wp)
{
    st19_w48_1b_variant_tbl[wp->variant_3](wp);
}

void st19_w48_1b_variant_0(STAGE_OBJ *wp)
{
    st19_w48_1b_variant_0_tbl[wp->routine_0](wp);
}

void st19_w48_1b_variant_0_0(ST19_TRAIL *wp)
{
    uint32 i;
    uint8 *trail;

    wp->routine_0 = 1;
    wp->timer_D   = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
    wp->type_F    = 0;
    wp->frame_E   = wp->value_C * 4;
    i             = 0;
    wp->x_1C      = st19_w48_1b_trail_pos_tbl[wp->value_C].x;
    trail         = wp->trail_28[0];
    wp->y_1E      = st19_w48_1b_trail_pos_tbl[wp->value_C].y;
    wp->z_20      = st19_w48_1b_trail_pos_tbl[wp->value_C].z;
    wp->w_24      = 8;
    do
    {
        *trail = i * 8;
        i++;
        trail += 2;
    } while (i < 16);
}

void st19_w48_1b_variant_0_1(ST19_TRAIL *wp)
{
    if (STAGE_FRAME & 1)
    {
        wp->frame_E++;
    }
    if (st19_w48_1b_trail_line_tbl[wp->value_C][0] <= STAGE_SCENE_BYTE(8))
    {
        wp->routine_0 = 2;
    }
}

void st19_w48_1b_variant_0_2(ST19_TRAIL *wp)
{
    if (STAGE_FRAME & 1)
    {
        wp->frame_E++;
    }
    st19_w48_1b_trail_draw(wp);
    if (STAGE_SCENE_BYTE(8) == st19_w48_1b_trail_line_tbl[wp->value_C][1])
    {
        Close_EFFECT_WORK(wp);
    }
}

void st19_w48_1b_trail_draw(ST19_TRAIL *wp)
{
    STCOM23_PACKET *p;
    STCOM_SVECTOR_W pos;
    uint8(*trail)[2];
    uint8 i;
    uint8 shade;
    sint32 angle;
    uint16 radius;
    uint16 size;
    uint8 u;
    uint8 v;

    trail = wp->trail_28;
    i     = 0;
    u     = 0x40;
    v     = 0;
    do
    {
        if (trail[i][0] < 0x80)
        {
            trail[i][0]++;
        }
        else
        {
            trail[i][0] = 0;
        }
        shade   = 0x40 - (trail[i][0] >> 3) * 4;
        radius  = (rsin((wp->frame_E & 0x7F) << 5) * 60 >> 12) + 0x50;
        angle   = trail[i][0] * 8;
        size    = (trail[i][0] >> 1) + 0x14;
        pos.v.x = wp->x_1C + (rsin(angle) * radius >> 12);
        pos.v.z = wp->z_20;
        pos.v.y = wp->y_1E - trail[i][0] * 4;
        i++;
        p          = Billboard_alloc();
        p->code_4  = 0x2E000000 | (shade << 16) | (shade << 8) | shade;
        p->uv_C    = 0x3D480000 | (v << 8) | u;
        p->uv_14   = 0x2E0000 | (v << 8) | (u + 0x1F);
        p->uv_1C   = ((v + 0x1F) << 8) | u;
        p->uv_24   = ((v + 0x1F) << 8) | (u + 0x1F);
        p->xy_8    = pos.words[0];
        p->size_18 = size;
        p->pad_20  = 0;
        p->z_10    = *(uint32 *)&pos.v.z;
    } while (i < 16);
}

void st19_w48_1b_variant_1(STAGE_OBJ *wp)
{
    st19_w48_1b_variant_1_tbl[wp->routine_0](wp);
}

void st19_w48_1b_variant_1_0(ST19_PROP *wp)
{
    STCOM_FIXED_VECTOR scale;
    STCOM_SVECTOR rot;
    ST19_PROP_REC *rec;
    sint32 s;

    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
    wp->value_D   = 0;
    wp->value_E   = 0;
    wp->value_F   = 0;
    rec           = &st19_w48_1b_prop_tbl[wp->index_C];
    rot.x         = rec->rot_x;
    rot.y         = rec->rot_y;
    rot.z         = rec->rot_z;
    RotMatrixYXZ(&rot, &wp->matrix_18.m);
    s       = rec->scale_6;
    scale.y = s;
    scale.z = s;
    scale.x = s;
    ScaleMatrix(&wp->matrix_18.m, &scale);
    wp->pos_38.x = rec->x;
    wp->pos_38.y = rec->y;
    wp->pos_38.z = rec->z;
    wp->color_40 = 0x808080;
    wp->kind_2   = 0x16;
    Model_work_init(wp, rec->variant_E);
    wp->kind_2 = 0x1B;
}

// Starts the effect once the scene reaches its first line.
void st19_w48_1b_variant_1_1(STAGE_FX *wp)
{
    if (st19_w48_1b_prop_line_tbl[wp->value_C][0] <= STAGE_SCENE_BYTE(8))
    {
        wp->routine_0 = 2;
        wp->flags_0 |= 6;
    }
}

// Frees the effect at its last line.
void st19_w48_1b_variant_1_2(STAGE_FX *wp)
{
    if (STAGE_SCENE_BYTE(8) == st19_w48_1b_prop_line_tbl[wp->value_C][1])
    {
        Close_EFFECT_WORK(wp);
    }
}

void st19_w48_1f_move(STAGE_FX *wp)
{
    if (wp->timer_D == 0)
    {
        st19_w48_1f_emitter_tbl[wp->routine_0](wp);
    }
    else
    {
        st19_w48_1f_particle_tbl[wp->routine_0](wp);
    }
}

void st19_w48_1f_emitter(ST19_FX *wp)
{
    ST19_FX *ep;
    sint8 index;

    if (wp->type_F == 1)
    {
        if (!(wp->routine_1 & 7))
        {
            ep = (ST19_FX *)Open_EFFECT_WORK();
            if (ep != NULL)
            {
                index         = wp->value_C + wp->variant_3 * 2;
                ep->flags_0   = 3;
                ep->kind_2    = wp->kind_2;
                ep->variant_3 = wp->variant_3;
                ep->value_C   = wp->value_C;
                ep->timer_D   = 1;
                ep->frame_E   = 0x40;
                ep->type_F    = wp->type_F;
                ep->x_1C      = st19_w48_1f_spawns[index].x - (rand() & 0x7F);
                ep->z_20      = st19_w48_1f_spawns[index].z - (rand() & 0x7F);
                ep->y_1E      = st19_w48_1f_spawns[index].y;
                ep->mode_14   = 0x3D48000E;
                ep->color_18  = 0x2E808080;
                ep->u_22      = 0x40;
                ep->v_23      = 0;
                ep->w_24      = st19_w48_1f_spawns[index].w_8;
            }
        }
        wp->routine_1++;
    }
}

void st19_w48_1f_emitter_close(STCOM_EFFECT *arg0)
{
    Close_EFFECT_WORK(arg0);
}

void st19_w48_1f_particle(ST19_FX *wp)
{
    sint8 index;

    if (wp->frame_E > 0)
    {
        index = wp->value_C + wp->variant_3 * 2;
        wp->x_1C += st19_w48_1f_spawns[index].dx_9 + (st19_w48_1f_spawns[index].mask_x_D & rand());
        wp->y_1E -= st19_w48_1f_spawns[index].dy_A + (st19_w48_1f_spawns[index].mask_y_E & rand());
        wp->z_20 += st19_w48_1f_spawns[index].dz_B + (st19_w48_1f_spawns[index].mask_z_F & rand());
        wp->w_24 += st19_w48_1f_spawns[index].dw_C;
        wp->color_18 += 0xFFFEFEFF;
        wp->frame_E--;
    }
    else
    {
        Close_EFFECT_WORK(wp);
    }
}

void st19_w48_1f_particle_close(STCOM_EFFECT *arg0)
{
    Close_EFFECT_WORK(arg0);
}

void st19_event_41_run(STAGE_ROOM *wp)
{
    st19_event_41_tbl[wp->routine_4](wp);
}

void st19_event_41_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->routine_5)
    {
        case 0:
            Obj_work_flag_change(0x7E, 0x80);
            Sound_se_stop_all();
            Sce_camera_start(0, 0, 0);
            wp->reserved09[1]      = 0x80;
            wp->timer_C            = 0;
            wp->reserved09[2]      = 0;
            Sce_camera_work.cmd_C0 = st19_event_41_camera_0;
            wp->tbl_A4             = st19_event_41_script_0;
            Sce_slot_open(&st19_event_41_slots_2[0]);
            Sce_slot_open(&st19_event_41_slots_2[1]);
            wp->routine_5++;
            break;
        case 1:
            if (Player_control_off(pl) != 0)
            {
                pl->routine_0   = 3;
                pl->routine_1   = 1;
                pl->value_448   = 0x30;
                pl->value_76    = 0;
                pl->value_74    = 0;
                pl->pos_438.x   = 0;
                pl->pos_438.y   = 0;
                pl->pos_438.z   = 0;
                pl->fixed_428.x = 0;
                pl->fixed_428.y = 0;
                pl->fixed_428.z = 0;
                pl->value_440   = 0;
                pl->value_442   = 0;
                pl->value_444   = 0;
                pl->flags_bd |= 0x10;
                pl->flags_0 &= ~2;
                st19_pl_face_set(0);
                wp->routine_5++;
            }
            break;
        case 2:
            if (Fade_busy == 0)
            {
                Cd_xa_play_id(0x20000019);
                wp->routine_5++;
            }
            break;
        case 3:
            if (Sce_cd_reading() != 0)
            {
                Sce_script_timer_clear();
                Sce_camera_work.cmd_C0 = st19_event_41_camera;
                wp->tbl_A4             = st19_event_41_script_1;
                wp->routine_5          = 0;
                wp->routine_6          = 0;
                wp->routine_7          = 0;
                wp->reserved09[1] &= 3;
                wp->routine_4++;
            }
            break;
    }
    if (Sce_skip_check() != 0)
    {
        wp->reserved09[1] |= 1;
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st19_event_41_step_1(STAGE_ROOM *wp)
{
    if (wp->routine_8 == 0xFF)
    {
        Fade_start(10);
        wp->routine_4++;
        wp->routine_5 = 0;
    }
    else
    {
        wp->tbl_A4[1](wp);
        if (Sce_skip_check() != 0 || wp->reserved09[1] == 1)
        {
            Fade_start(10);
            wp->routine_4++;
            wp->routine_5 = 0;
        }
    }
    Sce_camera_script_exec();
    Sce_script_update();
}

void st19_event_41_step_2(STAGE_ROOM *wp)
{
    STCOM_PL_WORK *pl;

    pl = &Player_work;
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Cd_subcmd(0, 1, 0);
                Obj_work_flag_change(0x7E, 0x80);
                wp->routine_5++;
            }
            break;
        case 1:
            Player_control_on(pl);
            pl->value_76 = 0;
            pl->flags_0 |= 3;
            wp->routine_5++;
            break;
        case 2:
            if (wp->reserved09[2] == 0)
            {
                Cd_read_comb(0xB5);
            }
            wp->routine_5++;
            break;
        case 3:
            if (wp->reserved09[2] == 0 && Cd_read_sync2() != 0)
            {
                break;
            }
            wp->routine_5++;
            break;
        case 4:
            Draw_dist_far();
            Camera_work.mode_4 = 1;
            Camera_reset();
            Room_entry_mode     = -1;
            Room_entry_stage    = 0x19;
            Room_entry_dest_x   = -0xCE4;
            Room_entry_dest_y   = -1;
            Room_entry_dest_z   = -0x99C;
            Room_entry_rot      = 0xC00;
            Room_entry_room     = 0;
            Room_entry_flags    = 0;
            Room_entry_fade_out = 0xFF;
            Room_entry_fade_in  = 0xFF;
            wp->routine_5++;
            break;
        case 5:
            Map_obj_remove(0x1B);
            Map_obj_remove(0x1C);
            Map_obj_remove(0x1D);
            Map_obj_remove(0x25);
            Map_obj_remove(0x26);
            Map_obj_remove(0x27);
            st19_em41_00_open();
            Sound_call(0x26, 0, 0);
            Fade_start(2);
            wp->flags_0 = 0;
            break;
    }
    if (wp->reserved09[1] != 0)
    {
        Sce_camera_script_exec();
        Sce_script_update();
    }
}

void st19_event_41_script_1_step_0(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    if (wp->frame_10 == 0xEB)
    {
        STAGE_PL.value_448   = 0x80;
        STAGE_PL.pos_438.x   = -450;
        STAGE_PL.pos_438.z   = 100;
        STAGE_PL.fixed_428.x = -450 << 16;
        STAGE_PL.pos_438.y   = 0;
        STAGE_PL.fixed_428.y = 0;
        STAGE_PL.fixed_428.z = 100 << 16;
        STAGE_PL.value_440   = 0;
        STAGE_PL.value_442   = 0xC00;
        STAGE_PL.value_444   = 0;
        pl->flags_0 |= 2;
    }
    STAGE_PL.pos_438.x += 3;
    STAGE_PL.fixed_428.x = STAGE_PL.pos_438.x << 16;
    if (wp->frame_10 >= 0xEC && !(wp->frame_10 & 0xF))
    {
        Sound_call2(0x90, &pl->pos_438);
    }
    st19_pl_face_update(pl);
}

void st19_event_41_script_1_step_1(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.pos_438.x   = -850;
            STAGE_PL.fixed_428.x = -850 << 16;
            st19_pl_face_set(1);
            break;
        case 0x14:
        case 0x46:
            st19_pl_face_set(2);
            break;
        case 0x3C:
            st19_pl_face_set(3);
            break;
        case 0x5A:
            st19_pl_face_set(4);
            break;
    }
    pl->pos_438.x += 4;
    pl->fixed_428.x = pl->pos_438.x << 16;
    if (!(wp->frame_10 & 0xF))
    {
        Sound_call2(0x90, &STAGE_PL.pos_438);
    }
    st19_pl_face_update(pl);
}

void st19_script_nop(void)
{
}

void st19_event_41_script_1_step_3(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.pos_438.x   = -200;
            STAGE_PL.fixed_428.x = -200 << 16;
            STAGE_PL.value_448   = 0x81;
            st19_pl_face_set(5);
            break;
        case 2:
        case 8:
            Sound_call2(0x90, &STAGE_PL.pos_438);
            break;
        case 10:
            st19_pl_face_set(6);
            break;
        case 0x28:
            st19_pl_face_set(7);
            break;
        case 0x3A:
            st19_pl_face_set(5);
            break;
        case 0x6E:
            STAGE_PL.value_448 = 0x82;
            st19_pl_face_set(8);
            break;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_4(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            wp->child_2C->routine_1 = 1;
            wp->child_2C->routine_2 = 0;
            wp->child_30->routine_1 = 1;
            wp->child_30->routine_2 = 0;
            st19_pl_face_set(9);
            break;
        case 0x3A:
            Sce_slot_open(st19_event_41_slots_0);
            wp->child_24->routine_1 = 0;
            wp->child_24->routine_2 = 0;
            break;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_5(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.y      = -5;
        STAGE_PL.fixed_428.y    = 0xFFFB0000;
        wp->child_24->routine_1 = 2;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_6(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.value_448 = 0x83;
        st19_pl_face_set(10);
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_7(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            wp->child_24->routine_1 = 3;
            wp->child_24->routine_2 = 0;
            st19_pl_face_set(10);
            break;
        case 10:
            STAGE_PL.value_448 = 0x84;
            st19_pl_face_set(0xB);
            break;
        case 0x14:
            st19_pl_face_set(0xC);
            break;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_8(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x      = -300;
        STAGE_PL.fixed_428.x    = -300 << 16;
        wp->child_24->routine_1 = 4;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_9(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -180;
        STAGE_PL.fixed_428.x = -180 << 16;
        st19_pl_face_set(14);
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_10(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 5:
            STAGE_PL.pos_438.y   = -7;
            STAGE_PL.fixed_428.y = -7 << 16;
            STAGE_PL.value_448   = 0x85;
            st19_pl_face_set(0xF);
            wp->child_24->routine_1 = 5;
            wp->child_24->routine_2 = 0;
            break;
        case 10:
            st19_pl_face_set(0x10);
            break;
        case 0x5C:
            st19_pl_face_set(0x11);
            break;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_11(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x      = -300;
        STAGE_PL.fixed_428.x    = -300 << 16;
        wp->child_24->routine_1 = 6;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_12(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -180;
        STAGE_PL.fixed_428.x = -180 << 16;
        STAGE_PL.value_448   = 0x86;
        st19_pl_face_set(0x11);
        wp->child_24->routine_1 = 7;
        wp->child_24->routine_2 = 0;
    }
    if (wp->frame_10 == 0x14)
    {
        st19_pl_face_set(0x12);
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_13(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x      = -300;
        STAGE_PL.fixed_428.x    = -300 << 16;
        wp->child_24->routine_1 = 8;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_14(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.z      = 300;
        STAGE_PL.fixed_428.z    = 300 << 16;
        STAGE_PL.value_448      = 0x84;
        wp->child_24->routine_1 = 9;
        wp->child_24->routine_2 = 0;
        Sce_slot_open(st19_event_41_slots_1);
    }
    if (wp->frame_10 == 0x262)
    {
        Close_WORK_5A4(wp->child_28);
    }
}

void st19_event_41_script_1_step_15(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        STAGE_PL.pos_438.x   = -240;
        STAGE_PL.pos_438.z   = 100;
        STAGE_PL.fixed_428.x = -240 << 16;
        STAGE_PL.fixed_428.z = 100 << 16;
        st19_pl_face_set(0);
        wp->child_24->routine_1 = 10;
        wp->child_24->routine_2 = 0;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_16(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 0xB;
        wp->child_24->routine_2 = 0;
    }
    if (wp->frame_10 == 0x82)
    {
        wp->child_24->routine_1 = 0xC;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_17(STAGE_ROOM *wp)
{
    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.value_448 = 0x87;
            st19_pl_face_set(0x14);
            break;
        case 0x18:
            st19_pl_face_set(0x19);
            break;
        case 0x4A:
        case 0x64:
            st19_pl_face_set(0x15);
            break;
    }
    st19_pl_face_update(&STAGE_PL);
}

void st19_event_41_script_1_step_18(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_24->routine_1 = 0xD;
        wp->child_24->routine_2 = 0;
    }
}

void st19_event_41_script_1_step_19(STAGE_ROOM *wp)
{
    STAGE_FX *fx;

    switch (wp->frame_10)
    {
        case 0:
            wp->child_2C->routine_1 = 2;
            wp->child_2C->routine_2 = 0;
            wp->child_30->routine_1 = 2;
            wp->child_30->routine_2 = 0;
            break;
        case 10:
            fx = (STAGE_FX *)Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0 = 1;
                fx->kind_2  = 5;
                fx->value_C = 5;
                fx->frame_E = 2;
                fx->x_1C    = 0x1C2;
                fx->y_1E    = -0x26E;
                fx->timer_D = 0;
                fx->z_20    = 0x1D;
            }
            fx = (STAGE_FX *)Open_EFFECT_WORK();
            if (fx != NULL)
            {
                fx->flags_0 = 1;
                fx->kind_2  = 5;
                fx->value_C = 5;
                fx->frame_E = 2;
                fx->x_1C    = 0x1C2;
                fx->y_1E    = -0x26E;
                fx->timer_D = 0;
                fx->z_20    = -0x20;
            }
            break;
        case 0x3C:
            wp->routine_6++;
            break;
    }
    if (wp->routine_6 != 0)
    {
        Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 16;
    }
}

void st19_event_41_script_1_step_20(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_2C->flags_0 &= ~2;
        wp->child_30->flags_0 &= ~2;
        st19_entry_set(0, 0);
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 17;
}

void st19_event_41_script_1_step_21(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->frame_10)
    {
        case 0:
            STAGE_PL.value_448 = 0x89;
            st19_pl_face_set(0x16);
            st19_entry_set(1, 1);
            break;
        case 10:
            st19_pl_face_set(0x17);
            break;
        case 0x32:
            STAGE_PL.value_448 = 0x88;
            break;
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 16;
    if (wp->frame_10 >= 0x33)
    {
        pl->pos_438.z += 3;
        pl->fixed_428.z = pl->pos_438.x << 16;
    }
    st19_pl_face_update(pl);
}

void st19_event_41_script_1_step_22(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        wp->child_2C->flags_0 |= 2;
        wp->child_30->flags_0 |= 2;
        wp->child_2C->routine_1 = 1;
        wp->child_2C->routine_2 = 0;
        wp->child_30->routine_1 = 1;
        wp->child_30->routine_2 = 0;
    }
    if (wp->frame_10 == 0x3C)
    {
        wp->child_2C->routine_1 = 3;
        wp->child_2C->routine_2 = 0;
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 17;
}

void st19_event_41_script_1_step_23(STAGE_ROOM *wp)
{
    STAGE_PL_VIEW *pl;

    pl = &STAGE_PL;
    switch (wp->frame_10)
    {
        case 0:
            Close_EM_WORK(wp->child_2C);
            Close_EM_WORK(wp->child_30);
            STAGE_PL.pos_438.z   = -0xD02;
            STAGE_PL.value_448   = 1;
            STAGE_PL.fixed_428.z = STAGE_PL.pos_438.x << 16;
            st19_entry_set(2, 0);
            break;
        case 0x50:
            STAGE_PL.value_448 = 0x30;
            break;
        case 0x55:
            Fade_start(0xE);
            break;
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 17;
    if (wp->frame_10 >= 0x51 && !(rand() & 7))
    {
        Sound_call(0xA1, 0, 0);
    }
    if (wp->frame_10 < 0x64)
    {
        pl->pos_438.z += 0x18;
        pl->fixed_428.z = pl->pos_438.z << 16;
    }
}

void st19_event_41_script_1_step_24(STAGE_ROOM_WORK *wp)
{
    switch (wp->routine_5)
    {
        case 0:
            if (Fade_busy == 0)
            {
                Cd_subcmd(0, 1, 0);
                Obj_work_flag_change(0x5E, 0x80);
                wp->reserved09[1] = 0x80;
                Cd_read_comb(0xB5);
                wp->routine_5++;
            }
            break;
        case 1:
            if (Cd_read_sync2() == 0)
            {
                Cd_xa_play_id(0x2000001C);
                wp->reserved09[2]++;
                wp->routine_5++;
            }
            break;
        case 2:
            if (Sce_cd_reading() != 0)
            {
                Sce_slot_open(&st19_event_41_slots_2[0]);
                Sce_slot_open(&st19_event_41_slots_2[1]);
                STAGE_PL.value_442   = 0xC00;
                STAGE_PL.pos_438.x   = -0xBB8;
                STAGE_PL.pos_438.z   = -0xA00;
                STAGE_PL.fixed_428.x = 0xF4480000;
                STAGE_PL.fixed_428.z = 0xF6000000;
                Map_obj_remove(0x1B);
                Map_obj_remove(0x1C);
                Map_obj_remove(0x1D);
                Map_obj_remove(0x25);
                Map_obj_remove(0x26);
                Map_obj_remove(0x27);
                st19_w48_1f_emitters_open(0);
                Fade_start(6);
                wp->routine_5++;
            }
            break;
        case 3:
            if (Fade_busy == 0)
            {
                wp->frame_10 = 0;
                wp->reserved09[1] &= 1;
                wp->routine_5++;
            }
            break;
        case 4:
            if (wp->frame_10 == 0x8C)
            {
                Sce_script_next();
                Obj_work_flag_change(0x60, 0x80);
                wp->routine_5 = 0;
            }
            break;
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 16;
    if (Sce_skip_check() != 0)
    {
        wp->reserved09[1] |= 1;
    }
}

void st19_event_41_script_1_step_25(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 1)
    {
        st19_w48_1f_emitters_open(1);
        wp->child_2C->routine_1 = 5;
        wp->child_2C->routine_2 = 0;
        wp->child_30->routine_1 = 5;
        wp->child_30->routine_2 = 0;
    }
    Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 17;
}

void st19_event_41_script_1_step_26(STAGE_ROOM *wp)
{
    if (wp->frame_10 == 0)
    {
        Obj_work_flag_change(0x60, 0x80);
        st19_w48_1f_emitters_open(2);
    }
    if (wp->frame_10 == 0x46)
    {
        wp->routine_6          = 0;
        Sce_camera_work.off_A4 = 0;
    }
    if (wp->routine_6 != 0)
    {
        Sce_camera_work.off_A4 = st19_event_41_shake_tbl[STAGE_FRAME & 3] << 15;
    }
}
