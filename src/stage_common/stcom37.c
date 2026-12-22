#include "common.h"
#include "stage_common/stcom37.h"

// Shared stage code, linked into 3 stages: r3_st03, r3_st05 and r3_st06. The names are the same in
// every stage's registry.

// Routines of a villager: freed, standing, and talking.

// Frees the slot.
void stcom37_erase(STCOM37_WORK *wp)
{
    Close_EM_WORK(wp);
}

// Stands still (animation 0).
void stcom37_stand(STCOM37_WORK *wp)
{
    if (wp->routine_2 == 0)
    {
        wp->routine_2++;
        wp->anim_AC = 0;
    }
}

// Talks: animation 8 while a message runs.
void stcom37_talk(STCOM37_WORK *wp)
{
    switch (wp->routine_2)
    {
        case 0:
            wp->routine_2++;
            wp->anim_AC = 0;
            // fall through
        case 1:
            if (Moji_flag & 0x200000)
            {
                wp->anim_AC = 8;
                wp->routine_2++;
            }
            break;
        case 2:
            if (wp->flags_A7 < 0)
            {
                wp->routine_2--;
                wp->anim_AC = 0;
            }
            break;
    }
}
