#include <runtime/string.h>

#define PARENT_MAX 32
#define PARENT_TIMEOUT 150         /* frames until a parent is forgotten */

#include "game/wireless_parent.h"

extern void Wh_ParentStub(ParentInfo *parent);

extern ParentInfo gWirelessParents[PARENT_MAX];
extern int gWirelessParentTimers[PARENT_MAX];

void Wireless_AddParent(ParentInfo *parent) {
    int i;
    int firstEmpty = -1;

    for (i = 0; i < PARENT_MAX; i++) {
        if (gWirelessParentTimers[i] == 0) {
            if (firstEmpty < 0) firstEmpty = i;
        } else if (memcmp(gWirelessParents[i].scanKey, parent->scanKey, sizeof(parent->scanKey)) == 0) {
            gWirelessParents[i] = *parent;
            gWirelessParentTimers[i] = PARENT_TIMEOUT;
            return;
        }
    }
    if (firstEmpty < 0) return;
    Wh_ParentStub(parent);
    gWirelessParents[firstEmpty] = *parent;
    gWirelessParentTimers[firstEmpty] = PARENT_TIMEOUT;
}
