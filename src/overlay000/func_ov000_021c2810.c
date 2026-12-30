typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x70];
    void *unk70;
    void *unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    char pad88[0x10];
    u32 unk98_0 : 8;
    u32 unk98_8 : 4;
    u32 unk98_12 : 5;
    u32 unk98_17 : 2;
    u32 unk98_19 : 5;
    u32 unk98_24 : 3;
    u32 unk98_27 : 1;
    u32 unk98_28 : 1;
    u32 unk98_29 : 1;
    u32 unk98_30 : 2;
    u16 unk9c;
    u16 unk9e;
} Portrait;

extern Portrait data_ov000_0225d094[];
extern void func_ov000_021c18d4(Portrait *portrait);

void func_ov000_021c2810(void) {
    Portrait *portrait = data_ov000_0225d094;
    u32 i;

    for (i = 0; i < 2; i++, portrait++) {
        func_ov000_021c18d4(portrait);
    }
}
