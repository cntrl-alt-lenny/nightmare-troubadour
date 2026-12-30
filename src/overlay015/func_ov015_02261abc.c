typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
} Ov000Item;

typedef struct {
    u8 pad0[0xf00];
    Ov000Item unkF00;
} Ov015Work;

extern Ov015Work data_ov015_0226a4a8;
extern Ov000Item data_ov015_0226b358[];
extern int func_ov000_021b6420(Ov000Item *item);

int func_ov015_02261abc(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (func_ov000_021b6420(&data_ov015_0226b358[i])) {
            return 0;
        }
    }
    return func_ov000_021b6420(&work->unkF00) == 0;
}
