typedef struct {
    int unk0;
    void *unk4;
    void *unk8;
    void *unkc;
    void *unk10;
    void *unk14;
    char pad18[0x14];
    void *unk2c;
    void *unk30;
    void *unk34;
    void *unk38;
} CardData;

extern CardData *gCardData;
extern const char data_02069b74[];
extern const char data_02069b88[];
extern const char data_02069b9c[];
extern const char data_02069bb0[];
extern const char data_02069bc8[];
extern const char data_02069bdc[];
extern const char data_02069bf0[];
extern const char data_02069c04[];
extern const char data_02069c18[];

extern void func_02027bd4(void);
extern void *func_02006d98(const char *path, int mode);

void func_02027d90(int language) {
    func_02027bd4();
    gCardData->unk30 = func_02006d98(data_02069b74, 4);
    gCardData->unk34 = func_02006d98(data_02069b88, 4);
    gCardData->unk38 = func_02006d98(data_02069b9c, 4);
    gCardData->unk2c = func_02006d98(data_02069bb0, 4);
    if (language < 0) {
        return;
    }
    gCardData->unk0 = language;
    gCardData->unk8 = func_02006d98(data_02069bc8, 4);
    gCardData->unk4 = func_02006d98(data_02069bdc, 4);
    gCardData->unkc = func_02006d98(data_02069bf0, 4);
    gCardData->unk10 = func_02006d98(data_02069c04, 4);
    gCardData->unk14 = func_02006d98(data_02069c18, 4);
}
