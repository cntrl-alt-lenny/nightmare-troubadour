#define PARENT_MAX 32

extern int gWirelessParentTimers[PARENT_MAX];

int Wireless_CountParents(void) {
    int count = 0;
    int i;
    for (i = 0; i < PARENT_MAX; i++) {
        if (gWirelessParentTimers[i] != 0) count++;
    }
    return count;
}
