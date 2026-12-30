typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;

typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0xc];
    int unk58;
    int unk5c;
    int unk60;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
    u8 unk5cc_6 : 2;
} Struct_02096fa8;

typedef struct {
    char pad0[0xba8];
    char unkba8[2];
} Struct_02094160;

typedef struct {
    int unk0;
    char unk4[2];
    char unk6[2][17];
} GameInfo;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02096fa8 data_02096fa8;
extern Struct_02094160 gSharedState;
extern char data_02094d0a[];
extern char data_02097575[];
extern u8 data_ov022_02267b90[];

extern int Wireless_GetState(void);
extern void Wireless_StartSearch(void);
extern char *strcpy(char *dst, const char *src);
extern void Wh_SetGameInfo(const void *info, BOOL open);
extern void func_02019f38(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_02261630(void) {
    GameInfo info;
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (Wireless_GetState() == 3) {
        Wireless_StartSearch();
        scene->unk48 = 1;
    } else {
        info.unk0 = 1;
        gSharedState.unkba8[0] = data_02096fa8.unk5cc_3;
        info.unk4[0] = gSharedState.unkba8[0];
        strcpy(data_02094d0a, data_02097575);
        strcpy(info.unk6[0], data_02094d0a);
        {
            char *dst = info.unk6[1];
            const u8 *src = data_ov022_02267b90;
            int i;
            for (i = 0; i < 1; i++) {
                *dst++ = *src++;
            }
        }
        Wh_SetGameInfo(&info, 1);
        func_02019f38();
        scene->unk58 = 0;
        scene->unk60 = 0;
        scene->unk5c = 0;
        scene->unk48 = 2;
    }
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
