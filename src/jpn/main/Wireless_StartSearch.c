#define PARENT_MAX 32

extern int gWirelessMode;
extern int gWirelessParentTimers[PARENT_MAX];

void Wireless_StartSearch(void) {
    int i;
    gWirelessMode = 2;
    for (i = 0; i < PARENT_MAX; i++) {
        gWirelessParentTimers[i] = 0;
    }
}
