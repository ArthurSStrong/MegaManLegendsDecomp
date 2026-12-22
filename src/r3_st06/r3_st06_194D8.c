#include "common.h"
#include "st06.h"

// The crab fight (WORK_50 slot): runs its routine (st06_crab_mgr_tbl).
void st06_crab_mgr_move(STAGE_OBJ *wp)
{
    st06_crab_mgr_tbl[wp->routine_0](wp);
}

// Routine 0: opens the seven crabs (st06_crab_open_tbl) and waits out the scene.
void st06_crab_mgr_open(STAGE_OBJ *wp)
{
    ST06_CRAB_START *start;
    ST06_CRAB *crab;
    sint32 i;

    switch (wp->routine_1)
    {
        case 0:
            wp->routine_1++;
            for (i = 0; i < 7; i++)
            {
                crab = (ST06_CRAB *)Open_EM_WORK();
                if (crab != NULL)
                {
                    start                       = &st06_crab_open_tbl[i];
                    st06_crab_tbl[i]            = crab;
                    crab->flags_0               = start->flags_0;
                    crab->kind_2                = start->kind_1;
                    crab->value_4               = start->value_2;
                    crab->variant_3             = start->variant_3;
                    *(uint32 *)&crab->routine_0 = 0;
                    *(sint32 *)&crab->u_C       = start->value_4;
                    crab->u_C.b.byte_C |= 0x10;
                    crab->position.x         = start->pos_8.x;
                    crab->position.y         = start->pos_8.y;
                    crab->position.z         = start->pos_8.z;
                    crab->position_fixed.v.x = start->pos_8.x << 16;
                    crab->position_fixed.v.y = start->pos_8.y << 16;
                    crab->position_fixed.v.z = start->pos_8.z << 16;
                    crab->rotation.x         = 0;
                    crab->rotation.y         = start->pos_8.pad;
                    crab->rotation.z         = 0;
                    if (i != 5)
                    {
                        crab->ctl.owner_0 = NULL;
                    }
                    else
                    {
                        crab->ctl.owner_0 = (STAGE_OBJ *)st06_crab_tbl[1];
                    }
                }
            }
            break;
        case 1:
            if (STAGE_SCENE_BYTE(0) != 0)
            {
                wp->routine_1++;
                *(uint16 *)&wp->routine_2 = 0;
            }
            break;
        case 2:
            if (STAGE_SCENE_BYTE(0) == 0)
            {
                wp->routine_1             = 0;
                *(uint16 *)&wp->routine_2 = 0;
                wp->routine_0++;
            }
            break;
    }
}

// Routine 1: puts the crabs back at their starting points (st06_crab_start_tbl), all alive.
void st06_crab_mgr_reset(STAGE_OBJ *wp)
{
    ST06_CRAB_START *start;
    ST06_CRAB *crab;
    sint32 i;

    st06_crab_shot_count = 0;
    st06_crab_kills      = 0;
    st06_crab_alive      = 0;
    for (i = 0; i < 7; i++)
    {
        crab  = st06_crab_tbl[i];
        start = &st06_crab_start_tbl[i];
        st06_crab_alive |= 1 << i;
        *(uint32 *)&crab->routine_0 = 0;
        *(sint32 *)&crab->u_C       = start->value_4;
        crab->position.x            = start->pos_8.x;
        crab->position.y            = start->pos_8.y;
        crab->position.z            = start->pos_8.z;
        crab->position_fixed.v.x    = start->pos_8.x << 16;
        crab->position_fixed.v.y    = start->pos_8.y << 16;
        crab->position_fixed.v.z    = start->pos_8.z << 16;
        crab->rotation.x            = 0;
        crab->rotation.y            = start->pos_8.pad;
        crab->rotation.z            = 0;
        crab->ctl.owner_0           = NULL;
    }
    wp->routine_0++;
}

// Routine 2: runs the fight; a crab that is done leaves st06_crab_alive, and flag 0x627 is set
// once three kind-0x20 crabs are done; ends when none is left.
void st06_crab_mgr_main(STAGE_OBJ *wp)
{
    ST06_CRAB_CTL *ctl;
    ST06_CRAB_CTL *track;
    ST06_CRAB *crab;
    ST06_CRAB *other;
    sint16 busy;
    sint16 i;
    sint16 j;
    uint8 variant;

    busy = st06_crab_mgr_pick(wp);
    for (i = 0; i < 7; i++)
    {
        if ((st06_crab_alive >> i) & 1)
        {
            crab = st06_crab_tbl[i];
            ctl  = &crab->ctl;
            if (crab->kind_2 == 0x23)
            {
                track = &crab->ctl;
                if (((wp->u_E.b.byte_F >> i) & 1) && busy == 0)
                {
                    crab->ctl.flags_4 = (crab->ctl.flags_4 & ~0x80) | 0x100;
                }
                else
                {
                    ctl->flags_4 = (ctl->flags_4 | 0x80) & ~0x100;
                }
                if (crab->u_C.b.byte_C & 2)
                {
                    crab->u_C.b.byte_C &= ~2;
                    variant = 0;
                    if (track->u_3C.b.spot_no_7 >= 2 && track->u_3C.b.spot_no_7 < 6 &&
                        (track->random_6 & 3))
                    {
                        variant = !Sce_flag_test(0x625);
                    }
                    for (j = 3; j < 7; j++)
                    {
                        if (!((st06_crab_alive >> j) & 1))
                        {
                            st06_crab_part_open(crab, j, variant);
                            break;
                        }
                    }
                }
                if (crab->u_C.b.byte_C & 8)
                {
                    crab->u_C.b.byte_C &= ~8;
                    if (ctl->owner_0 != NULL)
                    {
                        ctl->owner_0->routine_1 = 1;
                        other                   = (ST06_CRAB *)crab->ctl.owner_0;
                        crab->ctl.owner_0       = NULL;
                        ctl                     = &other->ctl;
                        other->ctl.owner_0      = NULL;
                    }
                }
                if (crab->u_C.b.byte_C & 4)
                {
                    crab->u_C.b.byte_C &= ~4;
                    if (ctl->owner_0 != NULL)
                    {
                        ctl->owner_0->routine_1 = 2;
                    }
                    st06_crab_shot_count++;
                }
            }
            if ((crab->u_C.b.byte_C & 1) && crab->flags_0 != 0)
            {
                crab->flags_0      = 0;
                other              = (ST06_CRAB *)ctl->owner_0;
                ctl->owner_0       = NULL;
                other->ctl.owner_0 = NULL;
                if (crab->kind_2 == 0x20)
                {
                    st06_crab_kills++;
                }
                if (i >= 3)
                {
                    Close_EM_WORK(st06_crab_tbl[i]);
                }
                st06_crab_alive &= ~(1 << i);
            }
        }
    }
    if (st06_crab_kills == 3 && st06_crab_shot_count < 3)
    {
        Sce_flag_on(0x627);
    }
    if (st06_crab_alive == 0)
    {
        wp->routine_1 = 0;
        wp->routine_0++;
    }
}

// Routine 3: fades the music, and 300 frames later sets scene flag 0x628 and closes.
void st06_crab_mgr_end(ST06_WAIT *wp)
{
    if (wp->routine_1 == 0)
    {
        Sound_work.volume_6 = 0x7F;
        Sound_fade_start(0x10);
        wp->timer_14 = 300;
        wp->routine_1++;
    }
    else if (--wp->timer_14 == 0)
    {
        Sce_flag_on(0x628);
        Close_WORK_50(wp);
    }
}

void st06_crab_part_open(ST06_CRAB *wp, sint16 slot, uint8 variant)
{
    ST06_CRAB *part;

    part = (ST06_CRAB *)Open_EM_WORK();
    if (part != NULL)
    {
        st06_crab_tbl[slot] = part;
        st06_crab_alive |= 1 << slot;
        part->flags_0            = 1;
        part->kind_2             = 0x20;
        part->u_C.b.byte_C       = 2;
        part->value_4            = 0;
        part->variant_3          = variant;
        part->u_C.b.byte_D       = slot - 3;
        part->u_E.b.byte_E       = 0;
        part->u_E.b.byte_F       = 1;
        part->ctl.owner_0        = (STAGE_OBJ *)wp;
        wp->ctl.owner_0          = (STAGE_OBJ *)part;
        part->position.x         = wp->position.x;
        part->position.y         = wp->position.y;
        part->position.z         = wp->position.z;
        part->position_fixed.v.x = wp->position_fixed.v.x;
        part->position_fixed.v.y = wp->position_fixed.v.y;
        part->position_fixed.v.z = wp->position_fixed.v.z;
        part->rotation.y         = wp->rotation.y;
        part->rotation.z         = 0;
        part->rotation.x         = 0;
    }
}

sint32 st06_crab_mgr_pick(STAGE_OBJ *wp)
{
    uint32 dist[3];
    ST06_CRAB *crab;
    sint16 i;
    sint16 near;
    sint16 count;
    sint16 j;
    sint16 chase;

    chase            = 0;
    near             = 0;
    count            = 0;
    wp->u_E.b.byte_F = 0;
    for (i = 0; i < 3; i++)
    {
        if ((st06_crab_alive >> i) & 1)
        {
            crab = st06_crab_tbl[i];
            if (crab->ctl.flags_4 & 0x400)
            {
                count++;
                near++;
                wp->u_E.b.byte_F |= 1 << i;
                dist[i] = 0;
            }
            else
            {
                chase   = 1;
                dist[i] = crab->dist_80;
            }
        }
        else
        {
            dist[i] = 0;
        }
    }
    if (near < 2)
    {
        for (i = 3; i < 7; i++)
        {
            if ((st06_crab_alive >> i) & 1)
            {
                crab = st06_crab_tbl[i];
                if (!(crab->routine_0 == 4 && crab->routine_1 == 0))
                {
                    count++;
                }
            }
        }
        if (count < 4)
        {
            if (count == 3)
            {
                j = dist[0] <= dist[1];
                if (dist[j] < dist[2])
                {
                    j = 2;
                }
                wp->u_E.b.byte_F |= 1 << j;
            }
            else
            {
                j = dist[0] >= dist[1];
                if (dist[j] > dist[2])
                {
                    j = 2;
                }
                wp->u_E.b.byte_F = (1 << j) ^ 7;
            }
        }
    }
    if (chase)
    {
        Gauge_life_alert();
    }
    else
    {
        Gauge_life_auto_hide();
    }
    return st06_crab_kills >= 0x12;
}
