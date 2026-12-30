typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 type;
    u16 value;
} Message;

struct SoundEntry;

extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov021_022604c0(int arg0, int arg1) {
    if (arg1 == 0) {
        Message msg;

        Sound_PlayEffect(0x38, -1, 0, 3);
        if (!Wireless_HasActivity()) {
            return;
        }
        msg.type = 1;
        msg.value = arg0;
        Wireless_Send(4, &msg, sizeof(msg));
    } else {
        Message msg;

        Sound_PlayEffect(0x3a, -1, 0, 1);
        if (!Wireless_HasActivity()) {
            return;
        }
        msg.type = 2;
        msg.value = arg0;
        Wireless_Send(4, &msg, sizeof(msg));
    }
}
