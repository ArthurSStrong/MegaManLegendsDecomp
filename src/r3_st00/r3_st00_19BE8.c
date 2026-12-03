#include "common.h"
#include "st00.h"

void st00_eve21_move(STAGE_EV *wp)
{
    STAGE_OBJ *obj;
    sint32 i;

    for (i = 0x1F; i >= 0; i--)
    {
        obj = Open_WORK_50_index(i);
        if (obj != NULL)
        {
            obj->flags_0 = 1;
            obj->kind_2  = 0;
            break;
        }
    }
    Close_EVE_WORK(wp);
}
