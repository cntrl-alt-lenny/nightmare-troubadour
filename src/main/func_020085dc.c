#include "game/owner_info.h"

int func_020085dc(void) {
    OwnerInfo owner;

    OS_GetOwnerInfo(&owner);
    switch (owner.language) {
    case 2:
        return 3;
    case 3:
        return 2;
    case 4:
        return 4;
    case 5:
        return 5;
    case 0:
    case 1:
    default:
        return 1;
    }
}
