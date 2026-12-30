typedef int BOOL;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    UnkOv022Deck unk18;
} UnkOv022Entry;

typedef struct {
    char pad0[0x204];
    int unk204;
    UnkOv022Entry unk208[15];
    int unk1108;
    int unk110c[30];
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x2c];
    int unk2c;
} Struct_02094160;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022Deck data_02094d80[2];
extern int data_02094d00[2];
extern UnkOv022Deck data_020975c0;
extern Struct_02094160 gSharedState;
extern char data_02094d3c[2][0x18];
extern u8 data_02094d3a[2];

extern BOOL Wireless_IsParent(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void func_020125c0(UnkOv022Deck *deck, int id);
extern int func_02012f04(void);
extern void *func_02012c3c(int index);
extern int func_02012b20(UnkOv022Deck *deck, void *id);
extern char *func_ov022_02264b94(int row);
extern char *strcpy(char *dst, const char *src);
extern int func_ov022_02264b38(int row);

void func_ov022_022648d4(int row) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    UnkOv022Deck *deck;
    int index;

    deck = &data_02094d80[Wireless_IsParent() ? 0 : 1];
    data_02094d00[Wireless_IsParent() ? 0 : 1] = 0;
    if (row == 0) {
        Copy32(&data_020975c0, deck, sizeof(UnkOv022Deck));
    } else if (row == 1) {
        func_020125c0(deck, gSharedState.unk2c);
        data_02094d00[Wireless_IsParent() ? 0 : 1] = func_02012f04() + 1;
    } else {
        index = row - 2;
        if (index < scene->unk204) {
            MI_CpuCopyBytes(&scene->unk208[index].unk18, deck, sizeof(UnkOv022Deck));
        } else if (index - scene->unk204 < scene->unk1108) {
            func_02012b20(deck, func_02012c3c(scene->unk110c[index - scene->unk204]));
        }
    }
    strcpy(data_02094d3c[Wireless_IsParent() ? 0 : 1], func_ov022_02264b94(row));
    data_02094d3a[Wireless_IsParent() ? 0 : 1] = func_ov022_02264b38(row);
}
