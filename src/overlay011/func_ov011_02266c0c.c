typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct SoundEntry;

typedef struct {
    u8 pad0[0x370];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    int unk370_9 : 8;
    u32 unk370_17 : 15;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

typedef struct {
    u8 pad0[0x1a04];
    UnkStruct_0227d0cc unk1a04;
    u8 pad1d88[0x2330 - 0x1d88];
    u32 unk2330_0 : 8;
    u32 unk2330_8 : 1;
    u32 unk2330_9 : 4;
    u32 unk2330_13 : 5;
    u32 unk2330_18 : 5;
    u32 unk2330_23 : 8;
    u32 unk2330_31 : 1;
    u32 unk2334_0 : 8;
    u32 unk2334_8 : 1;
    u32 unk2334_9 : 23;
} UnkStruct_0227b6c8;

typedef struct {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern Unk02094c60 data_02094c60;

extern int Ov000_IsFadeOver(void);
extern int func_ov011_0226a674(void);
extern void func_ov011_0226a278(UnkStruct_0227d0cc *self);
extern void func_ov011_022677c0(void);
extern void func_ov011_02268360(void);
extern void func_ov011_022673e0(void);
extern void func_ov011_02266ff8(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern unsigned int Touch_IsPressed(void);
extern int func_ov011_022670ec(void);
extern void func_ov011_02269ea0(UnkStruct_0227d0cc *self);
extern void func_ov011_0226700c(void);
extern void func_ov011_02267094(void);
extern void func_ov011_0226ac9c(void);

void func_ov011_02266c0c(void) {
    UnkStruct_0227b6c8 *work = &data_ov011_0227b6c8;
    int previous;

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (func_ov011_0226a674()) {
        func_ov011_0226a278(&work->unk1a04);
        func_ov011_022677c0();
        func_ov011_02268360();
        func_ov011_022673e0();
        if (work->unk1a04.unk370_1 == 1 && work->unk1a04.unk370_5 == 0) {
            func_ov011_02266ff8();
        }
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (work->unk2334_8) {
        func_ov011_022673e0();
        work->unk2334_8 = 0;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (Touch_IsHeld() || func_02006590()) {
        switch (work->unk2330_0) {
        case 5:
            return;
        case 6:
            break;
        default:
            return;
        }
        previous = work->unk1a04.unk370_9;
        if (Touch_IsPressed()) {
            if (func_ov011_022670ec()) {
                if (work->unk1a04.unk370_9 != 0 && previous != work->unk1a04.unk370_9) {
                    func_ov011_02269ea0(&work->unk1a04);
                    func_ov011_022677c0();
                    func_ov011_02268360();
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            } else {
                func_ov011_0226700c();
                func_ov011_022677c0();
                func_ov011_02268360();
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
        }
        if (!func_02006590()) {
            return;
        }
        if (!func_ov011_022670ec()) {
            return;
        }
        if (previous != work->unk1a04.unk370_9) {
            func_ov011_02269ea0(&work->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (work->unk1a04.unk370_9 == 0) {
            func_ov011_0226700c();
            func_ov011_022677c0();
            Sound_PlayEffect(0x46, -1, 0, 1);
        } else {
            func_ov011_02269ea0(&work->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            func_ov011_02267094();
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
        return;
    }
    switch (work->unk2330_0) {
    case 5:
        if (data_02094c60.unk44 & 1) {
            func_ov011_022677c0();
            func_ov011_022673e0();
            if (work->unk1a04.unk370_1 == 1 && work->unk1a04.unk370_5 == 0) {
                func_ov011_02266ff8();
            }
            Sound_PlayEffect(0x3a, -1, 0, 1);
        } else if (data_02094c60.unk44 & 2) {
            func_ov011_0226ac9c();
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
        return;
    case 6:
        if (data_02094c60.unk44 & 1) {
            if (work->unk1a04.unk370_9 == 0) {
                func_ov011_0226700c();
                func_ov011_022677c0();
                Sound_PlayEffect(0x46, -1, 0, 1);
            } else {
                func_ov011_02267094();
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            func_ov011_02268360();
        } else if (data_02094c60.unk44 & 2) {
            func_ov011_0226700c();
            func_ov011_022677c0();
            func_ov011_02268360();
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
        return;
    }
}
