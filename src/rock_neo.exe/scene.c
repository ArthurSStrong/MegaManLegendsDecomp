#include "common.h"
#include "cd.h"
#include "rock_neo.exe/system.h"
#include "rock_neo.exe/scene.h"

#ifdef __wasm32__
void Work_close_apply(void);
void Solid_init(void);
void Atari_init(void);
void Debug_init(void);
void Draw_list_clear(void);
void Obj_work_flag_change(sint32 arg, sint32 flags);
#endif

// Small data reached through $gp
static SCENE_HALF_BYTES half_buf;

void Sound_fade_start(uint8 arg)
{
    if (Sound_fade_flags == 0)
    {
        Sound_fade_flags = arg;
    }
}

uint32 Sce_cd_reading(void)
{
    return Cd_drive_status & 0x20;
}

void Sce_cd_read_wait(sint32 arg)
{
    while (Cd_read_sync2())
    {
        Thread_wait(1);
    }
}

void Sce_flag_init(sint32 arg)
{
    sint32 i;
    uint32 *p;

    if (arg == 0)
    {
        p = (uint32 *)Sce_flag;
        for (i = 0; i < 0x40; i++)
        {
            *p++ = 0;
        }
        Sce_flag_580_init();
        Sce_flag_4C0_on();
    }
    else
    {
        Mem_copy_blocks(Save_sce_flag, Sce_flag, 8);
    }
}

void sce_work_reset(sint32 arg)
{
    sint32 i;
    uint32 *p;

    if (arg == 0)
    {
        p = Sce_flag_600;
        for (i = 15; i >= 0; i--)
        {
            *p++ = 0;
        }
    }
    *(uint32 *)&Scene_work = 0;
    Room_work              = 0;
    Room_work_1            = 0;
    Room_work_2            = 0;
}

void Sce_no_advance(void)
{
    Game_work.flags_53++;
}

void Sce_update(void)
{
    SCENE_WORK *wp;

    wp = &Scene_work;
    if (wp->event_on_0 == 0)
    {
        if (Room_entry_mode == 0)
        {
            Sce_stage_script_tbl[Game_work.stage_no]();
        }
    }
    if (wp->event_on_0 != 0)
    {
        if (wp->event_no_1 != 0xFF)
        {
            Event_scene_tbl[wp->event_no_1](wp);
        }
        if (wp->event_on_0 == 0)
        {
            Sce_flag_on(wp->event_no_1 + 0x380);
        }
    }
}

uint32 Sce_flag_test(uint32 flag)
{
    uint8 unused[8];
    sint32 bit;
    uint32 idx;
    sint32 mask;

    bit  = flag & 7;
    idx  = flag >> 3;
    mask = 0x80 >> bit;
    return (Sce_flag[idx] & mask) != 0;
}

void Sce_flag_on(uint32 flag)
{
    uint8 *p;
    sint32 i;
    sint32 mask;

    p = Sce_flag;
    p += flag >> 3;
    mask = 0x80;
    mask >>= flag & 7;
    *p |= mask;
    if (flag - 0x500 < 0x20)
    {
        for (i = 0; i < 0x20; i++)
        {
            if (Player_work.slots_454[i] == 0)
            {
                Player_work.slots_454[i] = flag + 1;
                break;
            }
        }
    }
    if (*((sint8 *)&Player_work + 0x16C) != 0 && flag - 0x53A < 3)
    {
        *((uint8 *)&Player_work + 0x16C) =
            Sce_flag_test(0x53A) + Sce_flag_test(0x53B) + Sce_flag_test(0x53C);
    }
    if (flag - 0x500 < 0x80)
    {
        if (flag - 0x500 < 0x20)
        {
            Sce_flag_on(flag + 0x80);
        }
        else if (flag - 0x520 < 0x20)
        {
            if (flag == 0x528)
            {
                Sce_flag_on(0x582);
                Sce_flag_on(0x583);
                Sce_flag_on(0x584);
                Sce_flag_on(0x585);
                Sce_flag_on(0x586);
                Sce_flag_on(0x587);
                Sce_flag_on(0x5C1);
                Sce_flag_on(0x5C2);
            }
            if (flag == 0x53A)
            {
                Sce_flag_off(0x5BA);
                Sce_flag_on(0x5BB);
            }
            if (flag == 0x53B)
            {
                Sce_flag_off(0x5BB);
                Sce_flag_on(0x5BC);
            }
            if (flag == 0x53C)
            {
                Sce_flag_off(0x5BC);
            }
            return;
        }
        else if (flag - 0x540 < 4)
        {
            Sce_flag_on(flag + 0x80);
        }
        else if (flag - 0x544 < 0x14)
        {
            return;
        }
        else if (flag - 0x558 < 0x28)
        {
            Sce_flag_on(flag + 0x80);
        }
    }
    if (flag == 0x2A)
    {
        Sce_flag_on(0x580);
        Sce_flag_on(0x581);
        Sce_flag_on(0x5C3);
    }
    if (flag == 0x51)
    {
        Sce_flag_on(0x5BA);
        Sce_flag_on(0x588);
        Sce_flag_on(0x589);
    }
}

void Sce_flag_off(uint32 flag)
{
    uint8 *p;
    sint32 i;
    sint32 mask;

    p = Sce_flag;
    p += flag >> 3;
    mask = 0x80;
    mask >>= flag & 7;
    *p &= ~mask;
    if (flag - 0x500 < 0x20)
    {
        for (i = 0; i < 0x20; i++)
        {
            if (Player_work.slots_454[i] == flag - 0x4FF)
            {
                Player_work.slots_454[i] = 0;
                break;
            }
        }
        for (i = 0; i < 3; i++)
        {
            if (Player_work.slots_450[i] == flag - 0x4FF)
            {
                Player_work.slots_450[i] = 0;
                break;
            }
        }
    }
}

sint16 half_get_next(void)
{
    half_buf.byte[0] = Half_ptr[0];
    half_buf.byte[1] = Half_ptr[1];
    Half_ptr += 2;
    return half_buf.half;
}

sint16 half_get(uint8 *p)
{
    half_buf.byte[0] = p[0];
    half_buf.byte[1] = p[1];
    return half_buf.half;
}

void Sce_event_start(uint8 arg)
{
    SCENE_WORK *wp;
    sint32 i;

    if (Player_work.life >= 0)
    {
        wp                        = &Scene_work;
        wp->event_on_0            = 1;
        Scene_work.sub_no_9       = 0;
        Scene_work.cut_no_8       = 0;
        Scene_work.event_no_1     = arg;
        Scene_work.frame_10       = 0;
        Scene_work.work_C         = 0;
        Scene_work.sub_frame_1C   = 0;
        Scene_work.cut_frame_18   = 0;
        Scene_work.frame_total_14 = 0;
        Scene_work.cmds_4         = 0;
        Scene_work.work_B         = 0;
        Scene_work.work_A         = 0;
        Scene_work.script_A4      = 0;
        for (i = 0xF; i >= 0; i--)
        {
            wp->slot_24[i] = 0;
        }
    }
}

uint32 Sce_skip_check(void)
{
    if (Game_work.option_5A != 0 || Sce_flag_test(Scene_work.event_no_1 + 0x380) != 0)
    {
        if (Joy1.pressed & 8)
        {
            return 1;
        }
    }
    return 0;
}

void sce_nop_dedc(void)
{
}

void Sce_slot_list_clear(void)
{
    sint32 i;

    Sce_slot_flag = 0;
    for (i = 31; i >= 0; i--)
    {
        Sce_slot_ptr_31[i - 31] = 0;
    }
}

void Sce_slot_open_list(SCENE_CMD_LIST *list)
{
    sint16 i;
    uint32 slot;

    for (i = 0; i < list->count; i++)
    {
        slot = list->cmds_4[i].slot_0;
        Sce_slot_open(&list->cmds_4[i]);
        Sce_slot_ptr_tbl[slot] = Scene_work.slot_24[slot];
        Sce_slot_ptr_tbl[slot]->flags_6 &= 0xDF;
        Sce_slot_flag |= 0x80000000 >> slot;
    }
}

void slot_open_index(SCENE_CMD_LIST *work, sint32 index)
{
    uint32 slot;

    slot = work->cmds_4[index].slot_0;
    Sce_slot_open(&work->cmds_4[index]);
    Sce_slot_ptr_tbl[slot] = Scene_work.slot_24[slot];
    Sce_slot_flag |= 0x80000000 >> slot;
}

void Sce_slot_close_all(void)
{
    SCENE_SLOT *slot;
    sint32 i;

    i = 0;
    while (Sce_slot_flag != 0)
    {
        if (Sce_slot_flag & (0x80000000U >> i))
        {
            slot = Sce_slot_ptr_tbl[i];
            switch ((sint32)Obj_id_class(slot->id_1))
            {
                case 0x40:
                    slot->routine_8 = 2;
                    SCENE_TBL_5C[slot->kind_2][slot->handler_4](slot);
                    break;
                case 0x20:
                    if (slot->kind_2 != 0x10)
                    {
                        slot->routine_8 = 2;
                        SCENE_TBL_58[slot->kind_2][slot->handler_4](slot);
                    }
                    else
                    {
                        Close_EM_WORK(slot);
                    }
                    break;
                case 0x60:
                    slot->routine_8 = 2;
                    SCENE_TBL_60[slot->kind_2](slot);
                    break;
                case 0xE0:
                    slot->routine_8 = 2;
                    SCENE_TBL_6C[slot->kind_2](slot);
                    break;
            }
            Sce_slot_flag &= ~(0x80000000U >> i);
        }
        i++;
    }
}

void Sce_slot_close(sint8 index)
{
    SCENE_SLOT *slot;

    if (Sce_slot_flag & (0x80000000U >> index))
    {
        slot = Sce_slot_ptr_tbl[index];
        switch ((sint32)Obj_id_class(slot->id_1))
        {
            case 0x40:
                slot->routine_8 = 2;
                SCENE_TBL_5C[slot->kind_2][slot->handler_4](slot);
                break;
            case 0x20:
                if (slot->kind_2 != 0x10)
                {
                    slot->routine_8 = 2;
                    SCENE_TBL_58[slot->kind_2][slot->handler_4](slot);
                }
                else
                {
                    Close_EM_WORK(slot);
                }
                break;
            case 0x60:
                slot->routine_8 = 2;
                SCENE_TBL_60[slot->kind_2](slot);
                break;
            case 0xE0:
                slot->routine_8 = 2;
                SCENE_TBL_6C[slot->kind_2](slot);
                break;
        }
        Sce_slot_flag &= ~(0x80000000U >> index);
    }
}

void Sce_flag_select(sint32 arg)
{
    uint32 i;

    for (i = 0x2E0; i < 0x2EC; i++)
    {
        if (arg == i)
        {
            Sce_flag_on(i);
        }
        else
        {
            Sce_flag_off(i);
        }
    }
}

void Sce_light_add(sint32 arg)
{
    sint16 *value = &Game_work.light;

    arg = (sint16)arg * 2;
    *value += *(uint16 *)((uint8 *)Sce_light_tbl + arg);
    if (*value < 0)
    {
        *value = 0;
    }
    else if (*value >= 0x100)
    {
        *value = 0xFF;
    }
#ifdef __wasm32__
    Clut_light_apply();
#else
    Clut_light_apply(arg, value);
#endif
}

void Sce_exit_lock(sint32 arg0, sint32 arg1, sint32 arg2)
{
    if (arg1 != 0)
    {
        Sce_flag_on(arg0 + 0x7E0);
        if (arg2 != 0)
        {
            Sce_flag_on(arg0 + 0x7C0);
            return;
        }
    }
    else
    {
        Sce_flag_off(arg0 + 0x7E0);
    }
    Sce_flag_off(arg0 + 0x7C0);
}

// The flags cursor is a local copy: walking the parameter itself swaps its register with i.
void Sce_exit_lock_list(uint8 *ids, uint8 *flags)
{
    sint32 i;
    uint8 *flag;

    flag = flags;
    for (i = 0; i < 8 && *ids != 0; i++, flag++, ids++)
    {
        if (*flag != 0xFF)
        {
            Sce_exit_lock(*ids, *flag & 1, (*flag >> 1) & 1);
        }
    }
}

void Sce_camera_apply(void)
{
    sint32 pos[3];
    sint32 target[3];
    SCENE_SLOT *slot;
    SCENE_CAM *cam;

    cam = &Sce_camera_work;
    if (Sce_camera_work.follow_3 == 0)
    {
        pos[0] = (Sce_camera_work.pos_10 + Sce_camera_work.off_A0) >> 16;
        pos[1] = (Sce_camera_work.pos_14 + Sce_camera_work.off_A4) >> 16;
        pos[2] = (Sce_camera_work.pos_18 + Sce_camera_work.off_A8) >> 16;
    }
    else
    {
        slot                   = Scene_work.slot_24[Sce_camera_work.index_9];
        Sce_camera_work.pos_10 = slot->pos_1C + Sce_camera_work.ofs_x_B0;
        Sce_camera_work.pos_14 = slot->pos_20 + Sce_camera_work.ofs_y_B4;
        Sce_camera_work.pos_18 = slot->pos_24 + Sce_camera_work.ofs_z_B8;
        pos[0]                 = Sce_camera_work.pos_10 >> 16;
        pos[1]                 = Sce_camera_work.pos_14 >> 16;
        pos[2]                 = Sce_camera_work.pos_18 >> 16;
    }
    if (cam->mode_8 == 0)
    {
        Camera_pos_set(pos, cam->rot_48.h.i, cam->rot_40.h.i, cam->rot_44.h.i);
        return;
    }
    target[0] = (cam->pos_70 + cam->off_A0) >> 16;
    target[1] = (cam->pos_74 + cam->off_A4) >> 16;
    target[2] = (cam->pos_78 + cam->off_A8) >> 16;
    ((SCENE_CAM_FUNC)Camera_look_at2)(pos, target);
}

void Sce_camera_start(sint32 arg0, sint32 arg1, sint32 arg2)
{
    Sce_camera_work.off_A0 = arg0 << 16;
    Camera_work.mode_4     = 3;
    Sce_camera_work.off_A4 = arg1 << 16;
    Sce_camera_work.off_A8 = arg2 << 16;

    Sce_camera_work.vel_20 = Sce_camera_work.vel_24 = Sce_camera_work.vel_28 = 0;
    Sce_camera_work.rot_vel_50 = Sce_camera_work.rot_vel_54 = Sce_camera_work.rot_vel_58 = 0;
    Sce_camera_work.vel_80 = Sce_camera_work.vel_84 = Sce_camera_work.vel_88 = 0;

    Sce_camera_work.mode_8   = 0;
    Sce_camera_work.pos_10   = Camera_work.pos_48.x << 16;
    Sce_camera_work.pos_14   = Camera_work.pos_48.y << 16;
    Sce_camera_work.pos_18   = Camera_work.pos_48.z << 16;
    Sce_camera_work.rot_40.w = (Camera_work.rot_10 & 0xFFF) << 16;
    Sce_camera_work.rot_44.w = (Camera_work.height_14 & 0xFFF) << 16;
    Sce_camera_work.rot_48.w = (Camera_work.dist_0C & 0xFFF) << 16;
    Swing_Camera(0);
}

void camera_pos_set(sint32 a, sint32 b, sint32 c)
{
    Sce_camera_work.pos_10 = a << 16;
    Sce_camera_work.pos_14 = b << 16;
    Sce_camera_work.pos_18 = c << 16;
}

void camera_rot_set(sint32 a, sint32 b, sint32 c)
{
    Sce_camera_work.rot_40.w = a << 16;
    Sce_camera_work.rot_44.w = b << 16;
    Sce_camera_work.rot_48.w = c << 16;
}

sint32 Sce_point_angle(sint16 x0, sint16 y0, sint16 x1, sint16 y1)
{
    sint32 dx;
    sint32 dy;
    sint32 quad;

    dx   = x1 - x0;
    dy   = (y1 - y0) << 12;
    quad = 0;
    if (dx < 0)
    {
        dx   = -dx;
        quad = 2;
    }
    if (dy < 0)
    {
        dy = -dy;
        quad += 1;
    }
    if (dx == 0)
    {
        return (1 - quad) << 11;
    }
    if (quad == 0 || quad == 3)
    {
        return Quad_angle_tbl[quad] - catan(dy / dx);
    }
    return catan(dy / dx) + Quad_angle_tbl[quad];
}

// The type 0xE0 slot shares the table store with the others, and an unknown type jumps to the
// common return: one assignment and one return of slot keep its priority below pos.
SCENE_SLOT *slot_alloc(sint32 index, sint32 kind, sint32 type, SCENE_POS *pos)
{
    SCENE_SLOT *slot;
    SCENE_SLOT *wp;

    slot = 0;
    switch (type)
    {
        case 0x20:
            wp = Open_EM_WORK();
            break;
        case 0x40:
            wp = Open_WORK_5A4();
            break;
        case 0xE0:
            wp = Open_WORK_50();
            if (wp != 0)
            {
                wp->flags_0 = 1;
                wp->kind_2  = kind;
                wp->flags_6 |= 0x20;
                wp->word_38 = *(uint32 *)&pos->x_0;
                slot        = wp;
                wp->word_3C = *(uint32 *)&pos->z_4;
                goto set;
            }
            break;
        case 0x60:
            wp = Open_SHL_WORK();
            break;
        default:
            goto end;
    }
    if (wp != 0)
    {
        wp->flags_0 = 1;
        wp->kind_2  = kind;
        wp->flags_6 |= 0x20;
        wp->word_14 = *(uint32 *)&pos->x_0;
        wp->half_18 = pos->z_4;
        wp->half_54 = 0;
        wp->half_58 = 0;
        wp->half_56 = pos->w_6;
        wp->pos_1C  = pos->x_0 << 16;
        wp->pos_20  = pos->y_2 << 16;
        slot        = wp;
        wp->pos_24  = pos->z_4 << 16;
    set:
        Scene_work.slot_24[index] = slot;
    }
end:
    return slot;
}

SCENE_SLOT *Sce_slot_open(SCENE_CMD *cmd)
{
    SCENE_SLOT *slot;

    slot = slot_alloc(cmd->slot_0, cmd->kind_1, cmd->type_3, (SCENE_POS *)&cmd->word_C);
    if (slot == 0)
    {
        return 0;
    }
    switch (cmd->type_3)
    {
        case 0x40:
        case 0x20:
        case 0x60:
        case 0xE0:
            slot->value_3   = cmd->value_4;
            slot->handler_4 = cmd->value_2;
            slot->word_C    = cmd->word_8;
            break;
    }
    return slot;
}

SCENE_SLOT *Sce_slot_open_keep(SCENE_CMD *cmd)
{
    SCENE_SLOT *saved;
    SCENE_SLOT *slot;

    saved = Scene_work.slot_24[cmd->slot_0];
    slot  = Sce_slot_open(cmd);
    slot->flags_6 &= 0xDF;
    Scene_work.slot_24[cmd->slot_0] = saved;
    return slot;
}

void Sce_camera_script_exec(void)
{
    SCENE_CAM *cam;
    SCENE_WORK *sw;
    uint32 cmd;
    sint32 done;

    sw  = &Scene_work;
    cam = &Sce_camera_work;
    if ((sint32)Sce_camera_work.cmd_C0[0] != -1)
    {
        done = 0;
        do
        {
            cmd = cam->cmd_C0[0];
            switch (cmd >> 24)
            {
                case 0:
                    if (sw->frame_total_14 < (cam->cmd_C0[0] & 0xFFFFFF))
                    {
                        done = 1;
                        break;
                    }
                    cam->cmd_C0++;
                    break;
                case 1:
                    if (sw->cut_no_8 == (cmd & 0xFF0000) >> 16)
                    {
                        if (sw->cut_frame_18 == (cmd & 0xFFFF))
                        {
                            cam->cmd_C0++;
                        }
                        else
                        {
                            done = 1;
                        }
                    }
                    else
                    {
                        done = 1;
                    }
                    break;
                case 2:
                    if (sw->sub_no_9 == (cmd & 0xFF0000) >> 16)
                    {
                        if (sw->sub_frame_1C == (cmd & 0xFFFF))
                        {
                            cam->cmd_C0++;
                        }
                        else
                        {
                            done = 1;
                        }
                    }
                    else
                    {
                        done = 1;
                    }
                    break;
                case 3:
                    cam->mode_8 = 0;
                    cam->cmd_C0++;
                    break;
                case 4:
                    cam->mode_8 = 1;
                    cam->cmd_C0++;
                    break;
                case 5:
                    cam->follow_3 = 0;
                    cam->cmd_C0++;
                    break;
                case 6:
                    cam->follow_3 = 1;
                    cam->cmd_C0++;
                    break;
                case 0x10:
                    cam->follow_3 = 0;
                    cam->pos_10   = cam->cmd_C0[1];
                    cam->pos_14   = cam->cmd_C0[2];
                    cam->pos_18   = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x11:
                    cam->rot_40.w = cam->cmd_C0[1];
                    cam->rot_44.w = cam->cmd_C0[2];
                    cam->rot_48.w = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x12:
                    cam->vel_20 = cam->cmd_C0[1];
                    cam->vel_24 = cam->cmd_C0[2];
                    cam->vel_28 = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x13:
                    cam->rot_vel_50 = cam->cmd_C0[1];
                    cam->rot_vel_54 = cam->cmd_C0[2];
                    cam->rot_vel_58 = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x14:
                    cam->follow_3 = 1;
                    cam->index_9  = (cam->cmd_C0[0] & 0xFF0000) >> 16;
                    cam->ofs_x_B0 = cam->cmd_C0[1];
                    cam->ofs_y_B4 = cam->cmd_C0[2];
                    cam->ofs_z_B8 = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x15:
                    cam->pos_70 = cam->cmd_C0[1];
                    cam->pos_74 = cam->cmd_C0[2];
                    cam->pos_78 = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x16:
                    cam->vel_80 = cam->cmd_C0[1];
                    cam->vel_84 = cam->cmd_C0[2];
                    cam->vel_88 = cam->cmd_C0[3];
                    cam->cmd_C0 += 4;
                    break;
                case 0x20:
                    Draw_dist_far();
                    cam->cmd_C0++;
                    break;
                case 0x21:
                    Draw_dist_mid();
                    cam->cmd_C0++;
                    break;
                case 0x22:
                    Draw_dist_near();
                    cam->cmd_C0++;
                    break;
                case 0xFF:
                    done = 1;
                    break;
            }
        } while (done == 0);
    }
    cam->pos_10 += cam->vel_20;
    cam->pos_14 += cam->vel_24;
    cam->pos_18 += cam->vel_28;
    cam->rot_40.w += cam->rot_vel_50;
    cam->rot_44.w += cam->rot_vel_54;
    cam->rot_48.w += cam->rot_vel_58;
    cam->pos_70 += cam->vel_80;
    cam->pos_74 += cam->vel_84;
    cam->pos_78 += cam->vel_88;
}

void Sce_script_update(void)
{
    uint8 *script;
    sint16 time;

    SCENE_WORK_FIXED.frame_total_14++;
    SCENE_WORK_FIXED.cut_frame_18++;
    SCENE_WORK_FIXED.sub_frame_1C++;
    SCENE_WORK_FIXED.frame_10++;
    script = SCENE_WORK_FIXED.script_A4;
    time   = *(sint16 *)(script + 2);
    if (time != -1 && time == SCENE_WORK_FIXED.frame_10)
    {
        SCENE_WORK_FIXED.script_A4 = script + 8;
        if (SCENE_WORK_FIXED.cut_no_8 != script[8])
        {
            SCENE_WORK_FIXED.cut_frame_18 = 0;
            SCENE_WORK_FIXED.sub_frame_1C = 0;
        }
        SCENE_WORK_FIXED.cut_no_8 = script[8];
        if (SCENE_WORK_FIXED.sub_no_9 != script[9])
        {
            SCENE_WORK_FIXED.sub_frame_1C = 0;
        }
        SCENE_WORK_FIXED.sub_no_9 = script[9];
        SCENE_WORK_FIXED.frame_10 = 0;
    }
}

void Sce_script_next(void)
{
    uint8 *script;

    script = SCENE_WORK_FIXED.script_A4;
    SCENE_WORK_FIXED.script_A4 += 8;
    if (SCENE_WORK_FIXED.cut_no_8 != script[8])
    {
        SCENE_WORK_FIXED.cut_frame_18 = 0;
        SCENE_WORK_FIXED.sub_frame_1C = 0;
    }
    SCENE_WORK_FIXED.cut_no_8 = script[8];
    if (SCENE_WORK_FIXED.sub_no_9 != script[9])
    {
        SCENE_WORK_FIXED.sub_frame_1C = 0;
    }
    SCENE_WORK_FIXED.sub_no_9 = script[9];
    SCENE_WORK_FIXED.frame_10 = 0;
}

void Sce_script_timer_clear(void)
{
    Scene_work.frame_10     = 0;
    Scene_work.cut_frame_18 = 0;
    Scene_work.sub_frame_1C = 0;
    Scene_work.cut_no_8     = 0;
    Scene_work.sub_no_9     = 0;
}

void Sce_script_set(uint8 *script, uint32 *camera)
{
    Sce_camera_work.cmd_C0 = camera;
    Scene_work.script_A4   = script;
    Scene_work.cut_no_8    = script[0];
    Scene_work.sub_no_9    = script[1];
}

sint32 Sce_stage_load(void)
{
    SCENE_GAME_VIEW *gw;
    sint32 routine;
    sint32 sub;
    sint32 id; // the sound id, then the scene's CD file
    sint32 cur;
    sint32 next;

    routine = SCENE_GAME_FIXED.stage_no;
    sub     = SCENE_GAME_FIXED.area_no;
    sce_stage_init();
    id = Sce_stage_reverb_tbl[routine];
    Sound_reverb_set(id);
    cur = SCENE_GAME_FIXED.stage_file;
    id  = Sce_stage_file_tbl[routine][0];
    gw  = &Game_work;
    if (cur != id)
    {
        SCENE_GAME_FIXED.stage_file = id;
        Mem_clear((void *)0x8015C000, (void *)0x80161FFC);
        Cd_read_comb(id);
        next                       = Sce_stage_file_tbl[routine][sub + 1];
        SCENE_GAME_FIXED.room_file = next;
        if (next >= 0)
        {
            Cd_read_comb(next);
        }
        Sce_cd_read_wait(0);
        Light_stage_init();
        Map_obj_state_load();
    }
    Sce_slot_tbl_set_tbl[routine]();
    sce_work_reset(SCENE_GAME_FIXED.flags_82 & 1);
    gw->room_loads++;
    if ((uint32)((uint8)gw->stage_no - 5) >= 2 && gw->stage_no != 0xF)
    {
        gw->flag_65 = 1;
        gw->flag_64 = 1;
    }
    // The routine index is reused as the loop counter (retail keeps both in s1)
    for (routine = 0; routine < 8; routine++)
    {
        ((uint32 *)((uint8 *)gw + 0x174))[routine] = 0;
    }
    Clut_buf_stp_set();
    return 0;
}

sint32 Sce_room_load(void)
{
    SCENE_GAME_VIEW *gw;
    uint8 *pw;
    sint32 routine;
    sint32 sub;
    sint32 cd;

    routine = SCENE_GAME_FIXED.stage_no;
    sub     = SCENE_GAME_FIXED.area_no;
    sce_stage_init();
    gw = &Game_work;
    pw = (uint8 *)&Player_work;
    if (Room_entry_mode != -1)
    {
        cd = Sce_stage_file_tbl[routine][sub + 1];
        if (cd >= 0 && SCENE_GAME_FIXED.room_file != cd)
        {
            Cd_read_comb(cd);
            SCENE_GAME_FIXED.room_file = cd;
        }
        Sce_pl_parts_load();
        Sce_cd_read_wait(0);
        Obj_work_flag_change(0x3FE, 0x80);
        Work_close_apply();
    }
    Sce_room_init_tbl[routine]();
    if (Scene_work.event_on_0 == 0)
    {
        *(uint8 *)0x1F800074 = 0;
        if (Room_entry_mode != -1)
        {
            *(uint32 *)(pw + 8) = 0;
            pw[0xBD] &= 0xBF;
        }
    }
    if (((sint8 *)pw)[0x44E] >= 0)
    {
        if (((sint8 *)pw)[0x44E] != 0)
        {
            if (((sint8 *)pw)[0x44F] != 0)
            {
                pw[0x170] = pw[0x172];
            }
            else
            {
                pw[0x170] = 0;
            }
            pw[0x171] = pw[0x173];
        }
        else
        {
            pw[0x170] = 0;
            pw[0x171] = 0;
        }
    }
    Draw_list_clear();
    Solid_init();
    Atari_init();
    Debug_init();
    ((SCENE_FUNC)Clut_light_apply)(); // retail passes no arguments here
    ((uint8 *)gw)[0x7E] = 0;
    Sce_flag_off(0x1FF);
    return 0;
}

void Sce_file_read(sint16 arg0, sint32 arg1, sint32 arg2)
{
    if (arg1 != 0)
    {
        Work_stage_close();
    }
    if (arg2 != 0)
    {
        Game_work.room_file = arg0;
    }
    Cd_read_comb(arg0);
}

void Sce_pl_parts_load(void)
{
    sint32 value;
    sint32 idx;

    value = Sce_helmet_file_tbl[Player_work.helmet];
    if (Game_work.helmet_file != value)
    {
        Game_work.helmet_file = value;
        Cd_read_comb(value);
    }
    value = Sce_foot_file_tbl[(sint8)Player_work.foot_flags >> 1];
    if (Game_work.foot_file != value)
    {
        Game_work.foot_file = value;
        Cd_read_comb(value);
    }
    idx = Player_work.part_index;
    if (idx >= 2)
    {
        value = Sce_weapon_file_tbl[idx];
        if (Game_work.weapon_file != value)
        {
            Game_work.weapon_file = value;
            Cd_read_comb(value);
        }
    }
}

void Sce_stage_file_seek(void)
{
    sint16 *tbl;
    sint32 value;
    uint32 sub;

    tbl   = Sce_stage_file_tbl[Room_entry_stage];
    value = tbl[0];
    sub   = Room_entry_room;
    if (Game_work.stage_file != value ||
        ((value = tbl[sub + 1]) >= 0 && Game_work.room_file != value))
    {
        Cd_seek_file(value);
    }
}

void sce_stage_init(void)
{
    sce_stage_file_reset(Game_work.stage_no);
    Sce_stage_init_tbl[Game_work.stage_no]();
}

void sce_stage_file_reset(sint32 arg)
{
    sint32 i;

    for (i = 0; i < Sce_stage_file_def_tbl[arg].count; i++)
    {
        Sce_stage_file_def_tbl[arg].dst[i] = Sce_stage_file_def_tbl[arg].src[i];
    }
}

void Sce_stage_init_none(void)
{
}
