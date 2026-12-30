typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xb];
} Ov000Item;

typedef struct {
    u8 pad0[0x648];
    Ov000Item unk648[5];
    u8 pad6ac[0x550];
    u32 unkbfc_0 : 4;
    u32 unkbfc_4 : 4;
    u32 unkbfd : 8;
    u32 unkbfe : 8;
    u32 unkbff : 8;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;
extern char *func_ov000_021b6458(Ov000Item *self);
extern void func_ov000_021b643c(Ov000Item *item);
extern int func_ov000_021bc9f4(int arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov011_0226afc0(void) {
    u32 i;
    Ov011_0227da00 *ptr = &data_ov011_0227da00;

    for (i = 0; i < 5; i++) {
        Ov000Item *item = &ptr->unk648[i];

        if (func_ov000_021b6458(item)) {
            func_ov000_021b643c(item);
            ptr->unkbfc_0 = item->unk8;
            if (i == 0 && func_ov000_021bc9f4(1) + func_ov000_021bc9f4(2) == 0) {
                Sound_PlayEffect(0x46, -1, 0, 1);
                return 0;
            }
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return 1;
        }
    }
    return 0;
}
