typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    int unk0;
    int unk4;
} CardTextState;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    int unk0;
} UnkStruct_0227b6b0;

extern UnkStruct_0227b6b0 data_ov011_0227b6b0;
extern HeapInfo data_02096f64;
extern Unk02094c60 data_02094c60;

extern CardTextState *CardText_GetState(void);
extern void *func_02027028(int card);
extern int G2S_GetBG3ScrPtr(void);
extern void func_ov000_021ba878(void *src, int dst);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern void func_02028c58(int card);
extern BOOL CardText_Update(void);
extern void func_02028be4(void);
extern BOOL func_02027ef0(void);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);

void func_ov011_022662f4(void) {
    UnkStruct_0227b6b0 *self = &data_ov011_0227b6b0;
    int card;
    void *map;

    if (CardText_GetState()->unk0 == 0) {
        return;
    }
    card = self->unk0;
    if (card != CardText_GetState()->unk4 && card != 0) {
        map = func_02027028(card);
        func_ov000_021ba878(map, G2S_GetBG3ScrPtr());
        func_02007320(map);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)map);
    }
    func_02028c58(self->unk0);
    if (CardText_Update() && (data_02094c60.unk44 & 0x300)) {
        func_02028be4();
    }
    if (func_02027ef0()) {
        Ov000_ShowPlanes(1, 8);
    } else {
        Ov000_HidePlanes(1, 8);
    }
}
