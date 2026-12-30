typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
    int unkc;
} CategoryVolume;

extern CategoryVolume data_021ab7a4[];
extern int Div(int num, int denom);

void func_0202d31c(int category, int target, int frames) {
    CategoryVolume *entry = &data_021ab7a4[category];
    int value;
    int step;

    if (frames == 0) {
        frames = 1;
    }
    value = target << 8;
    entry->unk4 = value;
    entry->unka = frames;
    if (frames == 0) {
        return;
    }
    step = Div(value - entry->unk0, frames);
    if (step == 0) {
        step = 1;
    }
    entry->unk8 = step;
}
