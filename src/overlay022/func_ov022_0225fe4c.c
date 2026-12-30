typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10[8];
} Unk_0225f3e4;

typedef struct {
    char pad0[0xc];
    int unkc_0 : 26;
    int unkc_26 : 4;
} UnkScrollBar;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0x24];
    int unk70;
    char pad74[8];
    int unk7c;
    char pad80[8];
    int unk88;
    int unk8c;
    int unk90;
    char pad94[4];
    int unk98;
    char pad9c[0x140];
    UnkScrollBar unk1dc;
    char pad1ec[0x2954];
    Unk_0225f3e4 unk2b40;
} UnkOv022_02267e44;

#define REG_DB_BG1OFS (*(volatile u32 *)0x4001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x4001018)

extern UnkOv022_02267e44 data_ov022_02267e44;

extern void func_ov022_02260474(int row);
extern void func_ov022_02260068(void);
extern void func_ov022_0225f3e4(Unk_0225f3e4 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern int func_ov000_021b6cbc(UnkScrollBar *scrollBar);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern int Wireless_GetState(void);

static inline void SetBg1Offset(int x, int y) {
    REG_DB_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    REG_DB_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void func_ov022_0225fe4c(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int i;

    if (scene->unk48 > 3) {
        return;
    }
    for (i = 0; i < 4; i++) {
        func_ov022_02260474(i + scene->unk88 / 64);
    }
    func_ov022_02260068();
    SetBg1Offset(-10 - scene->unk70 + scene->unk98, (scene->unk88 - 4) & 0xff);
    SetBg2Offset(-12 - scene->unk70 + scene->unk98, (scene->unk88 - 4) & 0xff);
    if (scene->unk70 <= 0x100 && scene->unk7c >= 3) {
        func_ov022_0225f3e4(&scene->unk2b40, 2, 0xe8, 0x40, 2, 0x29);
        func_ov022_0225f3e4(&scene->unk2b40, 2, 0xf0, scene->unk1dc.unkc_26 == 1, 2, 0x18);
        func_ov022_0225f3e4(&scene->unk2b40, 2, 0xf0, func_ov000_021b6cbc(&scene->unk1dc), 2,
                            scene->unk1dc.unkc_26 == 3 ? 0x2a : 0x17);
        func_ov022_0225f3e4(&scene->unk2b40, 2, 0xf0, (scene->unk1dc.unkc_26 == 5) + 0x93, 2, 0x19);
    }
    for (i = 0; i < 7; i++) {
        NNS_G2dTickCellAnimation(scene->unk2b40.unk10[i + 1], 0x1000);
    }
    if (Wireless_GetState() == 3) {
        if (scene->unk70 < 0x200) {
            scene->unk70 += 0x40;
        }
    } else {
        if (scene->unk70 > 0) {
            scene->unk70 -= 0x40;
        }
    }
    scene->unk90 = scene->unk8c;
}
