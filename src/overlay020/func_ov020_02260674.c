typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int player;
    int mode;
    int unk8;
    u32 count;
} Ov020CardList;

typedef struct {
    char pad0[4];
    int unk4;
    char pad8[0x50];
    int *unk58;
    char pad5c[4];
    int *unk60;
} Ov020Dialog;

extern HeapInfo data_02096f64;
extern Ov020CardList gOv020_CardList;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern int func_ov020_021b9e2c(void);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern int func_020275d8(int id);
extern int Card_IsRitualMonster(int id);
extern int Card_IsMonster(int id);

static inline void FreeBlock(void *p) {
    func_02007320(p);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, p);
}

static inline void *AllocBlock(int size) {
    void *p = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, 4);

    if (p != 0) {
        func_02007564(p, 0);
    }
    return p;
}

void func_ov020_02260674(Ov020Dialog *dialog) {
    int id;
    int i;
    int count;
    int written;

    if (dialog->unk58 != 0) {
        FreeBlock(dialog->unk58);
        dialog->unk58 = 0;
    }
    if (dialog->unk60 != 0) {
        FreeBlock(dialog->unk60);
        dialog->unk60 = 0;
    }
    switch (-dialog->unk4) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        count = 0x434;
        dialog->unk60 = AllocBlock(count * 4);
        break;
    default:
        dialog->unk58 = AllocBlock(func_ov020_021b9e2c() * 4);
        for (i = 0; i < func_ov020_021b9e2c(); i++) {
            dialog->unk58[i] = i;
        }
        return;
    }
    written = 0;
    switch (-dialog->unk4) {
    case 0x4a:
        for (i = 1; i < count; i++) {
            id = Card_GetId(i);
            if (!Card_IsToken(id) && func_020275d8(id)) {
                dialog->unk60[written++] = id;
            }
        }
        break;
    case 0x4b:
        for (i = 1; i < count; i++) {
            id = Card_GetId(i);
            if (!Card_IsToken(id) && !Card_IsRitualMonster(id) && func_020275d8(id)) {
                dialog->unk60[written++] = id;
            }
        }
        break;
    case 0x4c:
        for (i = 1; i < count; i++) {
            id = Card_GetId(i);
            if (Card_IsMonster(id) && !Card_IsToken(id) && !Card_IsRitualMonster(id) && func_020275d8(id)) {
                dialog->unk60[written++] = id;
            }
        }
        break;
    }
    gOv020_CardList.count = written;
}
