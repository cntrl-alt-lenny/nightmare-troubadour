enum { MODE_STOP, MODE_SHUTDOWN, MODE_RESET, MODE_SEARCH, MODE_PARENT, MODE_CHILD };

extern void VBlank_SetWirelessCallback(void (*callback)(void));
typedef void (*TraceFunc)(const char *format, ...);
extern void Wh_SetLog(TraceFunc callback);

extern int gWirelessMode;

void Wireless_Close(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    gWirelessMode = MODE_STOP;
}
