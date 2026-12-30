typedef unsigned int u32;

typedef struct Portrait {
    char pad0[0x98];
    u32 unk98_0 : 8;
    u32 expression : 4;
    u32 unk98_12 : 15;
    u32 unk98_27 : 1;
    u32 unk98_28 : 1;
    u32 unk98_29 : 3;
    u32 unk9c;
} Portrait; /* 0xa0 bytes */

extern Portrait data_ov000_0225d094[];
extern void func_ov000_021c1894(Portrait *portrait);

int func_ov000_021c297c(void) {
    int i;
    Portrait *portrait = data_ov000_0225d094;

    for (i = 0; i < 2; i++, portrait++) {
        portrait->unk98_28 = 0;
        portrait->unk98_27 = 0;
        func_ov000_021c1894(portrait);
    }
    return 1;
}
