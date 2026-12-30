typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern Unk02094c60 data_02094c60;

extern BOOL CardText_Update(void);
extern void func_02028be4(void);

void func_ov022_022674e0(void) {
    if (!CardText_Update()) {
        return;
    }
    if (!(data_02094c60.unk44 & 0x300)) {
        return;
    }
    func_02028be4();
}
