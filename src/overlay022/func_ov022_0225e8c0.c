typedef int BOOL;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x40];
    int unk40;
    int unk44;
    int unk48;
    char pad4c[0x1178];
    int unk11c4[2];
    int unk11cc[2][7];
} UnkOv022_02267e44;

typedef struct {
    u32 unk0;
    u32 unk4;
    char pad8[0xa4];
    u16 unkac[30];
} UnkOv022Deck;

typedef struct {
    char pad0[0xb84];
    int unkB84;
} SharedState;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022Deck data_02094d80[2];
extern SharedState gSharedState;

extern BOOL Wireless_IsConnected(void);
extern int Wireless_GetActivity(void);
extern int func_02007ef8(void);
extern BOOL Wireless_HasActivity(void);
extern void Wireless_SetActivity(int value);

int func_ov022_0225e8c0(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int i;
    int j;

    if (Wireless_IsConnected()) {
        switch (Wireless_GetActivity()) {
        case 4:
            scene->unk40 = 1;
            scene->unk48 = 0x11;
            break;
        case 5:
            scene->unk40 = 1;
            scene->unk48 = 0x14;
            break;
        case 3:
            for (i = 0; i < 2; i++) {
                scene->unk11c4[i] = data_02094d80[i].unk4;
                for (j = 0; j < data_02094d80[i].unk4; j++) {
                    scene->unk11cc[i][j] = data_02094d80[i].unkac[j];
                }
            }
            scene->unk40 = 3;
            scene->unk48 = 0xf;
            break;
        case 1:
            func_02007ef8();
            scene->unk40 = 1;
            scene->unk48 = 4;
            break;
        case 2:
            func_02007ef8();
            scene->unk40 = 1;
            if (gSharedState.unkB84 == 0) {
                scene->unk48 = 7;
            } else {
                scene->unk48 = 4;
            }
            break;
        case 0:
        default:
            scene->unk40 = 1;
            scene->unk48 = 4;
            break;
        }
    } else if (Wireless_HasActivity()) {
        switch (Wireless_GetActivity()) {
        case 1:
        case 2:
            func_02007ef8();
            break;
        }
        scene->unk40 = 0;
        scene->unk48 = 0;
        Wireless_SetActivity(0);
    } else {
        scene->unk40 = 0;
        scene->unk48 = 1;
    }
    scene->unk44 = scene->unk40 == 0;
    return 1;
}
