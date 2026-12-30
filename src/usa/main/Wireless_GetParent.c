#define PARENT_MAX 32

#include "game/wireless_parent.h"

extern ParentInfo gWirelessParents[PARENT_MAX];
extern int gWirelessParentTimers[PARENT_MAX];

ParentInfo *Wireless_GetParent(int i) {
    if (i < 0) return 0;
    if (gWirelessParentTimers[i] != 0) {
        return &gWirelessParents[i];
    } else {
        return 0;
    }
}
