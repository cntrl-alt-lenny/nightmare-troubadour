typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    char pad0[0xf4];
    u16 unkf4;
} Unk_020974a8;

typedef struct {
    char pad0[0xba8];
    char unkba8[2];
} SharedState;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
} UnkOv022_02267e44;

typedef struct {
    int unk0;
    char unk4[2];
    char unk6[2][17];
} GameInfo;

struct SoundEntry;

extern Unk_020974a8 data_020974a8;
extern SharedState gSharedState;
extern char data_02094d0a[];
extern char data_02094d22[];
extern UnkOv022_02267e44 data_ov022_02267e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern char *strcpy(char *dst, const char *src);
extern void Wh_SetGameInfo(const void *info, BOOL open);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov022_02261574(void) {
    u16 packet[3];
    GameInfo info;

    packet[0] = 1;
    packet[1] = 1;
    packet[2] = data_020974a8.unkf4;
    Wireless_Send(2, packet, sizeof(packet));
    info.unk0 = 2;
    info.unk4[0] = gSharedState.unkba8[0];
    info.unk4[1] = gSharedState.unkba8[1];
    strcpy(info.unk6[0], data_02094d0a);
    strcpy(info.unk6[1], data_02094d22);
    Wh_SetGameInfo(&info, 0);
    data_ov022_02267e44.unk40 = 1;
    data_ov022_02267e44.unk48++;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
