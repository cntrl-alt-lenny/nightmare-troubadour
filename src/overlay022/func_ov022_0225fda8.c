typedef unsigned short u16;

typedef struct {
    char pad0[0xb90];
    int unkb90;
    char padb94[0x14];
    char unkba8[2];
} SharedState;

typedef struct {
    char pad0[0x58];
    int unk58;
    int unk5c;
} UnkOv022_02267e44;

extern SharedState gSharedState;
extern char data_02094d22[];
extern UnkOv022_02267e44 data_ov022_02267e44;

extern int func_0201a42c(int channel, void *buffer);
extern char *strcpy(char *dst, const char *src);

int func_ov022_0225fda8(void) {
    u16 packet[256];

    if (func_0201a42c(2, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case 0:
        gSharedState.unkb90 = packet[1];
        gSharedState.unkba8[1] = packet[2];
        strcpy(data_02094d22, (char *)&packet[3]);
        data_ov022_02267e44.unk58 = 1;
        break;
    case 1:
        data_ov022_02267e44.unk5c = packet[1];
        gSharedState.unkb90 = packet[2];
        break;
    }
    return 1;
}
