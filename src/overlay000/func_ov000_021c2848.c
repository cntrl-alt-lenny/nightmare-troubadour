typedef unsigned int u32;

typedef struct Portrait {
    char pad0[0x98];
    u32 unk98_0 : 8;
    u32 expression : 4;
    u32 unk98_12 : 13;
    u32 talking : 1;
    u32 unk98_26 : 6;
    u32 unk9c;
} Portrait; /* 0xa0 bytes */

typedef struct {
    char pad0[0x18];
    u32 unk18_0 : 9;
    u32 speaker : 2;
    u32 unk18_11 : 21;
} Script;

extern Script data_ov000_0225d1d4;
extern Portrait data_ov000_0225d094[];

extern u32 func_ov000_021c0094(void);
extern void Ov000_UpdatePortrait(Portrait *portrait);
extern void func_ov000_021c1630(Portrait *portrait);

void func_ov000_021c2848(void) {
    Portrait *portrait;
    u32 i;
    int talking = data_ov000_0225d1d4.speaker;

    for (portrait = data_ov000_0225d094, i = 0; i < 2; i++, portrait++) {
        if (talking & 1) {
            if (func_ov000_021c0094()) {
                portrait->talking = 1;
            } else {
                portrait->talking = 0;
            }
        }
        talking >>= 1;
        Ov000_UpdatePortrait(portrait);
        func_ov000_021c1630(portrait);
    }
}
