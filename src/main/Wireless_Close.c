enum { MODE_STOP, MODE_SHUTDOWN, MODE_RESET, MODE_SEARCH, MODE_PARENT, MODE_CHILD };

enum {
    WIRELESS_OFF, WIRELESS_IDLE, WIRELESS_LOOKING = 3, WIRELESS_WAITING, WIRELESS_JOINED
};

extern void VBlank_SetWirelessCallback(void (*callback)(void));
extern void Wh_SetLog(void (*callback)(const char *format, ...));

extern int gWirelessMode;

void Wireless_Close(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    gWirelessMode = MODE_STOP;
}
