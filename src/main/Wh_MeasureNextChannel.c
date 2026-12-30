typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MeasureCallback MeasureCallback;

extern int WM_GetAllowedChannel(void);
extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern int Wh_StartMeasuring(void (*callback)(MeasureCallback *), int channel);
extern void Wh_OnChannelMeasured(MeasureCallback *arg);

int Wh_MeasureNextChannel(int channel) {
    int channels = WM_GetAllowedChannel();

    if (channels == 0x8000) {
        Wh_SetError(3);
        Wh_SetState(9);
        return 3;
    }
    if (channels == 0) {
        Wh_SetError(22);
        Wh_SetState(9);
        return 24;
    }
    while (!((1 << (channel - 1)) & channels)) {
        channel = (u16)(channel + 1);
        if ((u32)channel > 16) {
            return 24;
        }
    }
    return (u16)Wh_StartMeasuring(Wh_OnChannelMeasured, channel);
}
