#include "common.h"
#include "st1e.h"

void st1e_w5a4_06_lips_part0_show(STAGE_OBJ *wp)
{
    st1e_w5a4_06_eyes_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x110010, Uv_cell_offset(st1e_w5a4_06_eyes[0]->id, 0x33, 0x37, 5));
}

void st1e_w5a4_06_lips_part1_show(STAGE_OBJ *wp)
{
    st1e_w5a4_06_mouth_timer[0] = 0;
    Model_uv_copy(wp->model_88, 0x130012, Uv_cell_offset(st1e_w5a4_06_mouth[0]->id, 0x33, 0x37, 5));
}

void st1e_w5a4_06_lips_update(STAGE_OBJ *wp)
{
    STAGE_MOUTH *p;
    sint16 count;

    p     = st1e_w5a4_06_eyes_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1e_w5a4_06_eyes[0] += count;
            st1e_w5a4_06_lips_part0_show(wp);
        }
        else if (++st1e_w5a4_06_eyes_timer[0] == p->count)
        {
            st1e_w5a4_06_eyes_S = p + 1;
            st1e_w5a4_06_lips_part0_show(wp);
        }
    }
    p     = st1e_w5a4_06_mouth_S;
    count = p->count;
    if (count != 0)
    {
        if (count < 0)
        {
            st1e_w5a4_06_mouth[0] += count;
            st1e_w5a4_06_lips_part1_show(wp);
        }
        else if (++st1e_w5a4_06_mouth_timer[0] == p->count)
        {
            st1e_w5a4_06_mouth_S = p + 1;
            st1e_w5a4_06_lips_part1_show(wp);
        }
    }
}

void st1e_w5a4_06_lips_cue(STAGE_OBJ *wp)
{
    STAGE_SCENE_WORK *scene;

    scene = &Scene_work;
    if (st1e_w5a4_06_lip_cues.cue_0->u.end != 0xFF &&
        st1e_w5a4_06_lip_cues.cue_0->u.scene == scene->u_8.both &&
        st1e_w5a4_06_lip_cues.cue_0->line == scene->sub_frame_1C)
    {
        st1e_w5a4_06_eyes[0] = st1e_w5a4_06_eyes_tbl[st1e_w5a4_06_lip_cues.cue_0->index];
        st1e_w5a4_06_lips_part0_show(wp);
        st1e_w5a4_06_lip_cues.cue_0++;
    }
    if (st1e_w5a4_06_lip_cues.cue_4->u.end != 0xFF &&
        st1e_w5a4_06_lip_cues.cue_4->u.scene == scene->u_8.both &&
        st1e_w5a4_06_lip_cues.cue_4->line == scene->sub_frame_1C)
    {
        st1e_w5a4_06_mouth[0] = st1e_w5a4_06_mouth_tbl[st1e_w5a4_06_lip_cues.cue_4->index];
        st1e_w5a4_06_lips_part1_show(wp);
        st1e_w5a4_06_lip_cues.cue_4++;
    }
    st1e_w5a4_06_lips_update(wp);
}

void st1e_w5a4_06_init(STAGE_OBJ *wp)
{
    Model_work_init(wp, NULL);
    wp->scale.words[0]          = 0x2000200;
    wp->scale.words[1]          = 0x42100200;
    st1e_w5a4_06_lip_cues.cue_0 = st1e_w5a4_06_eyes_cues;
    st1e_w5a4_06_lip_cues.cue_4 = st1e_w5a4_06_mouth_cues;
    wp->routine_0++;
}

void st1e_w5a4_06_pose_0(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 1, 0);
            wp->routine_2++;
            break;
        case 1:
            break;
        case 2:
            if (*wp->anim_98 == 0)
            {
                EM_Char_Set(wp, 2, 0);
                wp->routine_2++;
            }
            break;
        case 3:
            if (*wp->anim_98 == 0x22)
            {
                EM_Char_Set(wp, 3, 0x23);
                wp->routine_2++;
            }
            break;
        case 4:
            break;
    }
}

void st1e_actor_anim_1_2bb8(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 1, 0);
        wp->routine_2++;
    }
}

void st1e_w5a4_06_pose_2(STAGE_OBJ *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            EM_Char_Set(wp, 4, 0);
            wp->routine_2++;
            break;
        case 1:
            if (*wp->anim_98 == 0x2C)
            {
                EM_Char_Set2(wp, 3, 0x23);
                wp->routine_2++;
            }
            break;
        case 2:
            break;
    }
}

void st1e_actor_anim_5(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 5, 0);
        wp->routine_2++;
    }
}

void st1e_actor_anim_6(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 6, 0);
        wp->routine_2++;
    }
}

void st1e_actor_anim_7(STAGE_OBJ *wp)
{
    if (wp->routine_2 == 0)
    {
        EM_Char_Set(wp, 7, 0);
        wp->routine_2++;
    }
}

void st1e_w5a4_06_main(STAGE_OBJ *wp)
{
    st1e_w5a4_06_pose_tbl[wp->routine_1](wp);
    if (wp->u_C.b.byte_D == 0)
    {
        Obj_pos_adj_round(&wp->position_fixed.v, &wp->position);
        EM_Char_Move(wp);
    }
    st1e_w5a4_06_lips_cue(wp);
}

// The stage's WORK_5A4 table: kind 0x06.
void st1e_w5a4_06_move(STAGE_OBJ *wp)
{
    if (wp->routine_0 == 0)
    {
        st1e_w5a4_06_init(wp);
    }
    st1e_w5a4_06_main(wp);
    if (wp->routine_1 != 0 && wp->routine_1 != 5)
    {
        Model_Shadow_Trans(wp, 0x32, 0x2AB, 0);
    }
}

// A sign panel (WORK_50): model by variant_3, placed at st1e_panel_pos_tbl[variant_3].
void st1e_panel_init(ST1E_PANEL *wp)
{
    STAGE_XYZ *xyz;

    wp->flags_0 |= 6;
    Model_work_init(wp, &wp->variant_3);
    wp->color_40 = 0x808080;
    xyz          = &st1e_panel_pos_tbl[wp->variant_3];
    wp->pos_38.x = xyz->x;
    wp->pos_38.y = xyz->y;
    wp->pos_38.z = xyz->z;
    wp->routine_0++;
}

// Runs a sign panel: a unit matrix scaled to 0x200, and its shadow.
void st1e_panel_move(ST1E_PANEL *wp)
{
    STCOM_FIXED_VECTOR scale;

    if (wp->routine_0 == 0)
    {
        st1e_panel_init(wp);
    }
    wp->matrix.w[0] = 0x1000;
    wp->matrix.w[2] = 0x1000;
    wp->matrix.w[4] = 0x1000;
    wp->matrix.w[1] = 0;
    wp->matrix.w[3] = 0;
    wp->matrix.w[5] = 0;
    wp->matrix.w[6] = 0;
    wp->matrix.w[7] = 0;
    scale.z         = 0x200;
    scale.y         = 0x200;
    scale.x         = 0x200;
    ScaleMatrix(&wp->matrix.m, &scale);
    Pos_Shadow_Trans(&wp->pos_38, 0x32, 0x2AB, 0);
}

// The scrolling text: runs its routine (st1e_text_scroll_tbl).
void st1e_text_scroll_move(STAGE_OBJ *wp)
{
    st1e_text_scroll_tbl[wp->routine_0](wp);
}

// Routine 0: starts at the first line.
void st1e_text_scroll_init(ST1E_SCROLL *wp)
{
    wp->routine_0 = 1;
    wp->routine_1 = 0;
    wp->routine_2 = 0;
    wp->routine_3 = 0;
    wp->value_C   = 0;
    wp->value_D   = 0;
    wp->value_E   = 0;
    wp->value_F   = 0;
    wp->pos.frame = 0;
    wp->pos.line  = 0;
    wp->pos.count = 0;
}

#ifdef __wasm32__
void st1e_text_glyph_draw(uint8 column, uint8 ch, sint16 y);
#endif

// Routine 1: draws the lines on screen, moving up a pixel a frame (a line every 18 frames,
// held for its `hold` count), until line 0xA5.
void st1e_text_scroll_draw(ST1E_SCROLL *wp)
{
    ST1E_SCROLL_POS *pos;
    sint16 line;
    sint16 hold;
    sint16 y;
    sint16 top;

    pos  = &wp->pos;
    line = wp->pos.line;
    hold = wp->pos.count;
    y    = 0x102 - wp->pos.frame % 18;
    while (line >= 0 && y >= -0x11)
    {
        top = y - hold * 18;
        st1e_text_glyph_draw(0, st1e_text_lines[line].ch[0], top);
        st1e_text_glyph_draw(1, st1e_text_lines[line].ch[1], top);
        st1e_text_glyph_draw(2, st1e_text_lines[line].ch[2], top);
        hold = st1e_text_lines[line - 1].hold;
        line--;
        y = top - 18;
    }
    if (++pos->frame % 18 == 0)
    {
        if (st1e_text_lines[pos->line].hold == 0)
        {
            pos->line++;
            pos->count = 0;
        }
        else if (++pos->count == st1e_text_lines[pos->line].hold + 1)
        {
            pos->line++;
            pos->count = 0;
        }
    }
    if (pos->line >= 0xA5)
    {
        wp->routine_0 = 2;
    }
}

// Routine 2: tells the scene the text is done (Scene_work byte 5) and closes.
void st1e_text_scroll_end(STAGE_EFFECT *wp)
{
    STAGE_SCENE_BYTE(5)++;
    Close_EFFECT_WORK(wp);
}

// Draws one glyph of a three-column text line. Each column writes all of its corner
// coordinates itself (jump2 merges the copies); xy holds x0 and then y + 0x10.
void st1e_text_glyph_draw(uint8 column, uint8 ch, sint16 y)
{
    POLY_FT4 *p;
    uint8 u0;
    uint8 v0;
    uint8 u1;
    sint16 x1;
    sint16 xy;

    if (ch != 0)
    {
        u0                = st1e_glyph_tbl[ch].u0;
        v0                = st1e_glyph_tbl[ch].v0;
        u1                = st1e_glyph_tbl[ch].u1;
        p                 = (*STAGE_PACKET_PTR)++;
        *(u_long *)p      = 0x09000000;
        *(u_long *)&p->r0 = 0x2C808080;
        p->clut           = 0x7C00;
        p->tpage          = st1e_glyph_tbl[ch].tpage;
        p->u0             = u0;
        p->v0             = v0;
        p->u1             = u1;
        p->v1             = v0;
        p->u2             = u0;
        p->v2             = v0 + 0xF;
        p->u3             = u1;
        p->v3             = v0 + 0xF;
        switch (column)
        {
            case 0:
                xy    = 0x90 - (u1 - u0);
                p->x0 = xy;
                p->x2 = xy;
                x1    = 0x90;
                xy    = y + 0x10;
                p->y0 = y;
                p->x1 = x1;
                p->y1 = y;
                p->y2 = xy;
                p->x3 = x1;
                p->y3 = xy;
                break;
            case 1:
                xy    = 0x20;
                p->x0 = xy;
                p->x2 = xy;
                x1    = 0x11F;
                xy    = y + 0x10;
                p->y0 = y;
                p->x1 = x1;
                p->y1 = y;
                p->y2 = xy;
                p->x3 = x1;
                p->y3 = xy;
                break;
            case 2:
            default:
                xy    = 0xB0;
                p->x0 = xy;
                p->x2 = xy;
                x1    = 0x12F;
                xy    = y + 0x10;
                p->y0 = y;
                p->x1 = x1;
                p->y1 = y;
                p->y2 = xy;
                p->x3 = x1;
                p->y3 = xy;
                break;
        }
        addPrim(&Disp_env_ptr->ot_78, p);
    }
}
