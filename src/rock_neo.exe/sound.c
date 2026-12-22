#include "common.h"
#include "game.h"
#include "sound.h"

void Bgm_set_st04(void)
{
    sint32 i;
    sint32 v;

    if (Sce_flag_test(6) == 0 || Sce_flag_test(0x2C) != 0)
    {
        v = 7;
    }
    else
    {
        v = 2;
    }
    for (i = 0; i < 6; i++)
    {
        BGM_ST04_TBL[i] = v;
    }
}

void Bgm_set_st05(void)
{
    sint32 v;

    if (Sce_flag_test(0x204) && !Sce_flag_test(0x206))
    {
        v = 0x39;
    }
    else if (!Sce_flag_test(0x212) || Sce_flag_test(0x213))
    {
        v = 7;
    }
    else
    {
        v = 0x39;
    }
    Bgm_st05_area0 = v;
}

void Bgm_set_st0A(void)
{
    if (GAME_WORK_FLAG53 == 1)
    {
        Bgm_st0A_area0 = 0x29;
    }
    else
    {
        Bgm_st0A_area0 = 0x108;
    }
}

void Bgm_set_st0C(void)
{
    sint32 mode;

    mode = GAME_WORK_FLAG53;
    if (mode < 4)
    {
        if (mode > 0)
        {
            if (Sce_flag_test(0x30))
            {
                Bgm_st0C_area0 = 0x108;
            }
            else
            {
                Bgm_st0C_area0 = 0x16;
            }
        }
        else
        {
            Bgm_st0C_area0 = 0x108;
        }
    }
    else
    {
        Bgm_st0C_area0 = 0x108;
    }
}

void Bgm_set_st10(void)
{
    uint16 value;
    sint32 i;

    value = (GAME_WORK_FLAG53 == 1) ? 0x17 : 0x108;
    for (i = 5; i >= 0; i--)
    {
        BGM_ST10_TBL[i] = value;
    }
}

void Bgm_set_st11(void)
{
    uint16 value;
    sint32 i;

    value = (GAME_WORK_FLAG53 == 1) ? 0x17 : 0x108;
    for (i = 4; i >= 0; i--)
    {
        BGM_ST11_TBL[i] = value;
    }
}

void Bgm_set_st13(void)
{
    if (Sce_flag_test(0x1E1))
    {
        Bgm_st13_area11 = 0x25;
    }
    else
    {
        Bgm_st13_area11 = 0x30;
    }
}

void Bgm_set_st1A(void)
{
    if (Sce_flag_test(0x35))
    {
        Bgm_st1A_area1 = 0x2D;
        Bgm_st1A_area2 = 0x2D;
    }
    else
    {
        Bgm_st1A_area1 = 0xFFFF;
        Bgm_st1A_area2 = 0xFFFF;
    }
}

void Bgm_set_st1B(void)
{
    if (Sce_flag_test(0x1E1))
    {
        Bgm_st03_area6 = 0x25;
    }
    else
    {
        Bgm_st03_area6 = 0x30;
    }
}

void Bgm_set_st1D(sint32 arg)
{
    sint8 idx;

    if (arg == 0)
    {
        idx = Game_work.area_no;
    }
    else
    {
        idx = Room_entry_room;
    }
    switch (idx % 3)
    {
        case 0:
            Bgm_st1D_tbl[idx] = Sce_flag_test(0x616) ? 0xFFFF : 0x3A;
            break;
        case 1:
            Bgm_st1D_tbl[idx] = Sce_flag_test(0x617) ? 0xFFFF : 0x3B;
            break;
        case 2:
            Bgm_st1D_tbl[idx] = Sce_flag_test(0x68) ? 0xFFFF : 0x3C;
            break;
    }
}

void Sound_bgm_change_check(void)
{
    uint16 *tbl;
    uint16 v;
    SOUND_FUNC fn;
    sint32 diff;

    fn = Bgm_set_tbl[Room_entry_stage];
    if (fn != 0)
    {
        fn(1);
    }
    tbl  = Bgm_tbl[Room_entry_stage];
    diff = 0;
    if (tbl == 0)
    {
        diff = 1;
    }
    else
    {
        v = tbl[Room_entry_room];
        if (v == 0xFFFF)
        {
            diff = 1;
        }
        else
        {
            tbl = Bgm_tbl[Game_work.stage_no];
            if (tbl[(sint8)Game_work.area_no] != v)
            {
                diff = 1;
            }
        }
    }
    if (diff)
    {
        Sound_fade_start(0x10);
        Sound_flags |= 0x800;
    }
}

void Sound_bgm_start(void)
{
    uint16 *tbl;
    SOUND_FUNC fn;
    sint32 id;
    sint32 ok;

    fn = Bgm_set_tbl[GAME_WORK_PTR->stage_no];
    if (fn != 0)
    {
        fn(0);
    }
    tbl = Bgm_tbl[GAME_WORK_PTR->stage_no];
    id  = 0;
    ok  = 0;
    if (tbl != 0)
    {
        id = tbl[(sint8)GAME_WORK_PTR->area_no];
        ok = id != 0xFFFF;
    }
    if (ok)
    {
        Sound_call(id, 0, 0);
    }
    else
    {
        Sound_seq_stop_all();
    }
    Sound_flags &= ~0x800;
}

// Store order found by search; neither field order nor source order of the
// assignments reproduces retail's early 0x7F in v1.
void Sound_init(void)
{
    SOUND_SPU_ENV env;
    sint32 i;

    func_8006B594();
    SsSetTableSize(Sound_seq_table_buf, 4, 4);
    SsSetTickMode(1);
    Sound_fade_flags            = 0;
    Sound_call_ptr              = Sound_call_buf;
    Sound_flags                 = 0;
    Sound_work.master_vol_04    = 0x7F;
    Sound_work.se_vol_08        = 0x40;
    Sound_work.seq_vol_0A       = 0x64;
    Sound_fade_speed            = 4;
    Sound_work.cd_vol_06        = 0x7F;
    Sound_work.seq_fade_12      = 0x7F;
    Sound_work.se_fade_10       = 0x7F;
    Sound_work.cd_fade_0E       = 0x7F;
    Sound_work.master_fade_0C   = 0x7F;
    Sound_work.voice_num_18     = 0xF;
    Sound_work.voice_num_set_19 = 0;
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    Sound_work.reverb_step_1A = 0;
    Sound_work.reverb_set_20  = 0;
    Sound_work.reverb_1C      = (uint8 *)Sound_reverb_tbl;
    for (i = 0; i < 5; i++)
    {
        Game_work.sound_1b8[i].vab = -1;
        Game_work.sound_1b8[i].id  = 0xFF;
    }
    for (i = 0; i < 4; i++)
    {
        Sound_seq_kind[i][0]     = -1;
        Sound_seq_data_tbl[i].id = 0xFF;
    }
    p_Player_work = (SOUND_PLAYER *)&Player_work;
    env.mask      = 1;
    env.value     = 0;
    SpuSetEnv(&env);
    SsStart();
    Sound_flags |= 1;
}

void Sound_reverb_set(sint32 index)
{
    Sound_work.reverb_1C = (uint8 *)&Sound_reverb_tbl[index];
}

void Sound_bgm_tbl_set(void)
{
    SOUND_FUNC func;

    func = Bgm_set_tbl[Game_work.stage_no];
    Sound_flags |= 0x800;
    if (func != 0)
    {
        func(0);
    }
}

void Sound_call(sint16 id, uint32 arg1, uint32 arg2)
{
    SOUND_CALL *call;

    if (Sound_call_ptr != Billboard_queue)
    {
        Sound_call_ptr->kind      = 0;
        Sound_call_ptr->id        = id;
        Sound_call_ptr->args.arg1 = arg1;
        Sound_call_ptr->args.arg2 = arg2;
        Sound_call_ptr++;
    }
}

void Sound_call2(sint16 id, SOUND_ARGS *args)
{
    SOUND_CALL *call;

    if (Sound_call_ptr != Billboard_queue)
    {
        Sound_call_ptr->kind = 1;
        call                 = Sound_call_ptr;
        call->id             = id;
        call->args.arg1      = args->arg1;
        call->args.arg2      = args->arg2;
        Sound_call_ptr       = ++call;
    }
}

sint32 Sound_seq_end_check(sint32 i)
{
    sint32 r;

    r = 0;
    if (Sound_seq_kind[i][0] != -1 && Sound_seq_handle[i][0] != -1)
    {
        r = SsIsEos(Sound_seq_handle[i][0], Sound_seq_no[i][0]);
    }
    return r;
}

void Sound_update(void)
{
    sint32 i;
    SOUND_CALL *call;
    SOUND_INFO *info;

    if (Sound_flags != 0)
    {
        sound_volume_update();
        for (i = 0; i < 4; i++)
        {
            Sound_seq_end[i][0] = Sound_seq_end_check(i);
        }
        call = Sound_call_buf;
        if (Sound_call_ptr != call)
        {
            do
            {
                info = &Sound_info_tbl[call->id];
                Sound_play_tbl[info->flags >> 6](call);
                call++;
            } while (call != Sound_call_ptr);
        }
        Sound_call_ptr = Sound_call_buf;
    }
}

sint32 sound_vab_find(sint32 id)
{
    sint32 i;

    for (i = 0; i < 5; i++)
    {
        if (Game_work.sound_1b8[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

sint32 sound_seq_find(sint32 id)
{
    sint32 i;

    for (i = 0; i < 5; i++)
    {
        if (Sound_seq_data_tbl[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

void sound_pan_calc(SOUND_POS *pos, uint32 pan, uint16 *left, uint16 *right, sint16 dist)
{
    uint16 l;
    uint16 r;
    sint32 fade;
    sint32 side;
    uint16 base;
    sint32 angle;

    base = (uint16)pan * 0x81;
    switch (pos->kind_0)
    {
        case 0:
            if ((sint32)((SOUND_CALL *)pos)->args.arg1 > 0)
            {
                *left  = (base * (0x80 - (uint16)((SOUND_CALL *)pos)->args.arg1)) / 128;
                *right = base;
            }
            else
            {
                *left  = base;
                *right = (base * (uint16)(((SOUND_CALL *)pos)->args.arg1 + 0x80)) / 128;
            }
            if (GAME_WORK_FLAG58 != 0)
            {
                l = *left;
                r = *right;
                if (r < l)
                {
                    *right = l;
                }
                else
                {
                    *left = r;
                }
            }
            *left  = (*left * (0x80 - (sint32)((SOUND_CALL *)pos)->args.arg2)) / 128;
            *right = (*right * (0x80 - (sint32)((SOUND_CALL *)pos)->args.arg2)) / 128;
            break;
        case 1:
            if (dist == 0)
            {
                *right = base;
                *left  = base;
                return;
            }
            angle = p_Player_work->rot_56 -
                    Sce_point_angle(p_Player_work->x, p_Player_work->z, pos->x_4, pos->z_8);
            angle &= 0xFFF;
            side = (ccos(angle) << 7) >> 12;
            if (side < 0)
            {
                side = -side;
            }
            if (angle < 0x800)
            {
                *left  = base;
                *right = (base * side) / 128;
            }
            else
            {
                *left  = (base * side) / 128;
                *right = base;
            }
            if (GAME_WORK_FLAG58 != 0)
            {
                l = *left;
                r = *right;
                if (r < l)
                {
                    *right = l;
                }
                else
                {
                    *left = r;
                }
            }
            fade   = 0x1388 - dist;
            *left  = (*left * fade) / 5000;
            *right = (*right * fade) / 5000;
            break;
    }
    *left  = (*left * Sound_work.se_vol_08) / 127;
    *right = (*right * Sound_work.se_vol_08) / 127;
    *left  = (*left * Sound_work.se_fade_10) / 127;
    *right = (*right * Sound_work.se_fade_10) / 127;
}

sint32 sound_pitch_calc(sint32 n)
{
    sint32 f;
    sint32 a;

    a = 0x1000;
    if (n >= 0)
    {
        f = Sound_pitch_up_tbl[n % 12];
        a <<= n / 12;
    }
    else
    {
        n = -n;
        f = Sound_pitch_down_tbl[n % 12];
        a >>= n / 12;
    }
    a *= f;
    return a >> 16;
}

// Interpolates between two pitch steps. Accumulating into lo (set twice) keeps it out of
// sched1's birthing-insn preference, so lo is saved before n + 1 is formed, as in retail.
sint32 sound_pitch_fine(sint32 n, sint32 frac)
{
    sint32 lo;
    sint32 hi;

    lo = sound_pitch_calc(n);
    hi = sound_pitch_calc(n + 1);
    lo += ((hi - lo) * frac) / 128;
    return lo;
}

void sound_se_key_on(sint32 vab, SOUND_VOICE *voice, SOUND_TONE *tone, SOUND_POS *pos)
{
    SOUND_VOICE_ATTR attr;
    sint32 slot;

    slot = voice->voice_3 & 0x1F;
    sound_pan_calc(pos, tone->pan_2, &attr.volume_l, &attr.volume_r, SOUND_DIST_TBL[slot]);
    attr.voice             = 1 << slot;
    attr.mask              = 0x60093;
    attr.addr              = SsUtGetVagAddr((sint16)vab, tone->vag_16);
    attr.pitch             = sound_pitch_fine(tone->note_6 - tone->note_4, tone->frac_5);
    attr.adsr1             = tone->adsr1_10;
    attr.adsr2             = tone->adsr2_12;
    Sound_voice_prio[slot] = voice->priority_2 & 0xF;
    SpuSetKeyOnWithAttr(&attr);
}

sint32 sound_se_voice_check(SOUND_VOICE *voice, SOUND_POS *pos)
{
    sint32 slot;
    sint32 status;
    sint32 dist;
    sint32 dz;
    sint32 dx;

    slot   = voice->voice_3 & 0x1F;
    status = SpuGetKeyStatus(1 << slot);
    if (status == 1 && (voice->priority_2 & 0xF) < Sound_voice_prio[slot])
    {
        return 0;
    }
    if (pos->kind_0 == 1)
    {
        dx   = p_Player_work->x - pos->x_4;
        dz   = p_Player_work->z - pos->z_8;
        dx   = dx * dx;
        dz   = dz * dz;
        dist = SquareRoot0(dx + dz);
        if (dist >= 0x1388)
        {
            return 0;
        }
        if (status == 1 && (voice->priority_2 & 0xF) <= Sound_voice_prio[slot] && dist >= 0xBB9)
        {
            return 0;
        }
        SOUND_DIST_TBL[slot] = dist;
    }
    return 1;
}

void Sound_se_play(SOUND_POS *call)
{
    SOUND_INFO *info;
    sint32 slot;
    sint32 count;
    uint16 voice;
    SOUND_TONE *tone;
    uint16 vab;
    uint8 range;

    info = &Sound_info_tbl[((SOUND_CALL *)call)->id];
    slot = sound_vab_find(info->flags & 0x3F);
    if (slot == -1)
    {
        return;
    }
    range = info->byte_3;
    voice = range & 0x1F;
    tone  = (SOUND_TONE *)(SOUND_TONE_BASE + slot * 0x1820 +
                           (((info->byte_2 >> 4) + ((info->byte_1 & 0x7F) << 4)) << 5));
    count = (range & 0x60) >> 5;
    vab   = GAME_WORK_SLOT_VAB(slot);
    while (count >= 0 && voice < 0x18)
    {
        if (sound_se_voice_check((SOUND_VOICE *)info, call))
        {
            sound_se_key_on(vab, (SOUND_VOICE *)info, tone, call);
        }
        tone++;
        count--;
        voice++;
    }
}

void Sound_seq_play(SOUND_CALL *call)
{
    SOUND_INFO *info;
    SOUND_SEQ *seq;
    sint32 slot;
    sint32 idx;
    SOUND_WORK *sw;

    info = &Sound_info_tbl[call->id];
    slot = sound_vab_find(info->flags & 0x3F);
    if (slot == -1)
    {
        return;
    }
    idx = sound_seq_find(info->byte_1 & 0x7F);
    if (idx == -1)
    {
        return;
    }
    seq = &SOUND_SEQ_TBL[info->byte_2 >> 4];
    if (call->args.arg1 == 0 && seq->flag_5 != 0 && seq->id == call->id)
    {
        return;
    }
    if ((info->byte_2 & 0xF) < seq->prio)
    {
        return;
    }
    if (seq->seq != -1 && seq->kind != -1)
    {
        if (seq->kind == 0)
        {
            func_80070114(seq->seq);
            SsSeqClose(seq->seq);
        }
        else
        {
            func_8007013C(seq->seq, seq->arg_4);
            SsSepClose(seq->seq);
        }
    }
    seq->seq  = SsSeqOpen(Sound_seq_data_addr[idx][0], GAME_WORK_SLOT_VAB(slot));
    seq->prio = info->byte_2 & 0xF;
    seq->kind = 0;
    if (seq->seq != -1)
    {
        sw = &Sound_work; // needed: retail keeps the base in a register
        if (info->byte_1 != 0)
        {
            SsSeqPlay(seq->seq, 1, 0);
        }
        else
        {
            SsSeqPlay(seq->seq, 1, 1);
        }
        sw->seq_fade_12 = 0x7F;
        seq->id         = call->id;
    }
}

void Sound_sep_play(SOUND_CALL *call)
{
    SOUND_INFO *info;
    SOUND_SEQ *seq;
    sint32 slot;
    sint32 idx;
    SOUND_WORK *sw;
    uint8 sep;

    sw   = &Sound_work;
    info = &Sound_info_tbl[call->id];
    slot = sound_vab_find(info->flags & 0x3F);
    if (slot == -1)
    {
        return;
    }
    idx = sound_seq_find(info->byte_1 & 0x7F);
    if (idx == -1)
    {
        return;
    }
    seq = &SOUND_SEQ_TBL[info->byte_2 >> 4];
    if (call->args.arg1 == 0 && seq->flag_5 != 0 && seq->id == call->id)
    {
        sw->seq_fade_12 = 0x7F;
        return;
    }
    if ((info->byte_2 & 0xF) < seq->prio)
    {
        return;
    }
    if (seq->seq != -1 && seq->kind != -1)
    {
        if (seq->kind == 0)
        {
            func_80070114(seq->seq);
            SsSeqClose(seq->seq);
        }
        else
        {
            func_8007013C(seq->seq, seq->arg_4);
            SsSepClose(seq->seq);
        }
    }
    seq->seq =
        SsSepOpen(Sound_seq_data_addr[idx][0], GAME_WORK_SLOT_VAB(slot),
                  Sound_seq_data_tbl[idx].seq_num);
    seq->prio = info->byte_2 & 0xF;
    seq->kind = 1;
    if (seq->seq != -1)
    {
        sep        = info->byte_3 & 0x1F;
        seq->arg_4 = sep;
        if (info->byte_1 & 0x80)
        {
            SsSepPlay(seq->seq, sep, 1, 0);
        }
        else
        {
            SsSepPlay(seq->seq, sep, 1, 1);
        }
        sw->seq_fade_12 = 0x7F;
        seq->id         = call->id;
    }
}

sint32 sound_fade_step(sint32 flags, uint16 *p)
{
    sint32 r;

    r = 0;
    if (flags & 3)
    {
        r = 1;
        if (flags & 1)
        {
            *p -= Sound_fade_speed;
            if ((sint16)*p <= 0)
            {
                *p = 0;
                r  = 0;
            }
        }
        else
        {
            *p += Sound_fade_speed;
            if ((sint16)*p >= 0x7F)
            {
                *p = 0x7F;
                r  = 0;
            }
        }
    }
    return r;
}

// The table base in a local lets loop.c treat tbl[i] as an induction variable (retail strength-
// reduces it after hoisting the -1); indexing Sound_seq_no directly leaves the base unhoisted.
void sound_volume_update(void)
{
    sint32 i;
    sint16 *ph;
    uint8 *pc;
    sint16 vol;
    uint8 *reverb;
    SOUND_WORK *sw;
    uint8(*tbl)[8];

    sw = &Sound_work;
    if (!sound_fade_step(Sound_fade_flags & 3, (uint16 *)&sw->master_fade_0C))
    {
        Sound_fade_flags &= 0xFC;
    }
    if (!sound_fade_step((Sound_fade_flags & 0xC) >> 2, (uint16 *)&sw->se_fade_10))
    {
        Sound_fade_flags &= 0xF3;
    }
    if (!sound_fade_step((Sound_fade_flags & 0x30) >> 4, (uint16 *)&sw->seq_fade_12))
    {
        Sound_fade_flags &= 0xCF;
    }
    Sound_flags |= 0x400;
    if (!sound_fade_step(Sound_fade_flags >> 6, (uint16 *)&sw->cd_fade_0E))
    {
        if (Sound_fade_flags & 0x40)
        {
            Cd_subcmd(0, 1, 0);
        }
        Sound_fade_flags &= 0x3F;
    }
    vol = sw->master_vol_04 * sw->master_fade_0C / 127;
    SsSetMVol(vol, vol);
    if (!(sw->flags & SOUND_FLAG_CD_OFF))
    {
        vol = sw->cd_vol_06 * sw->cd_fade_0E / 127;
        SsSetSerialVol(SS_SERIAL_A, vol, vol);
        if (GAME_WORK_FLAG58)
        {
            sw->atv.val0 = 0x7F;
            sw->atv.val1 = 0x7F;
            sw->atv.val2 = 0x7F;
            sw->atv.val3 = 0x7F;
        }
        else
        {
            sw->atv.val0 = 0x7F;
            sw->atv.val1 = 0;
            sw->atv.val2 = 0x7F;
            sw->atv.val3 = 0;
        }
        CdMix(&sw->atv);
    }
    if (GAME_WORK_FLAG58)
    {
        func_80075AA4();
    }
    else
    {
        func_80075AB8();
    }
    ph  = Sound_seq_handle[0];
    tbl = Sound_seq_no;
    for (i = 0; i < 4; i++, ph += 4)
    {
        pc = tbl[i];
        if (*ph != -1 && ((sint8 *)pc)[-2] != -1)
        {
            vol = sw->seq_vol_0A * sw->seq_fade_12 / 127;
            if (((sint8 *)pc)[-2] == 0)
            {
                func_80070634(*ph, vol, vol);
            }
            else
            {
                func_80070694(*ph, *pc, vol, vol);
            }
        }
    }
    Sound_flags &= ~0x400;
    if (sw->voice_num_18 != sw->voice_num_set_19)
    {
        func_80070974(0);
        SsSetReservedVoice(sw->voice_num_18);
    }
    sw->voice_num_set_19 = sw->voice_num_18;
    reverb               = sw->reverb_1C;
    switch (sw->reverb_step_1A)
    {
        case 0:
            if (reverb != sw->reverb_set_20)
            {
                SsUtSetReverbType(reverb[0]);
                func_800721C4();
                sw->reverb_timer_1B = 30;
                sw->reverb_step_1A++;
            }
            break;
        case 1:
            if (--sw->reverb_timer_1B == 0)
            {
                if (reverb[0])
                {
                    SsUtSetReverbDepth(reverb[2], reverb[2]);
                    SsSetRVol(reverb[1], reverb[1]);
                }
                sw->reverb_step_1A = 0;
                sw->reverb_set_20  = reverb;
            }
            break;
    }
}

void Sound_key_off_voice(sint32 voice)
{
    SsUtKeyOffV(voice);
}

void Sound_se_stop_all(void)
{
    SpuSetKey(0, 0xFF8000);
}

void Sound_seq_stop_all(void)
{
    sint32 i;
    sint16 *ph;
    uint8 *pc;
    sint32 kind;

    ph = Sound_seq_handle[0];
    for (i = 0; i < 4; i++, ph += 4)
    {
        pc = Sound_seq_no[i];
        if (*ph != -1 && (kind = ((sint8 *)pc)[-2]) != -1)
        {
            if (kind == 0)
            {
                func_80070114(*ph);
            }
            else
            {
                func_8007013C(*ph, *pc);
            }
        }
    }
}
