typedef unsigned short u16;
typedef unsigned int u32;

typedef struct G2dAnimFrame {
    void *content;
    u32 unk4;
} G2dAnimFrame;

typedef struct G2dAnimSequence {
    u16 frameCount;
    u16 unk2;
    u32 unk4;
    u32 unk8;
    G2dAnimFrame *frames;
} G2dAnimSequence;

typedef struct AnimationBank {
    u16 count;
    u16 unk2;
    G2dAnimSequence *sequences;
    G2dAnimFrame *frames;
    void *contents;
} AnimationBank;

/* Turns the offsets of a loaded animation bank into pointers. */
void NNS_G2dUnpackNAN(AnimationBank *file) {
    u16 i, j;
    G2dAnimSequence *sequences;
    char *frames, *contents;

    file->sequences = (G2dAnimSequence *)((u32)file->sequences + (u32)file);
    file->frames = (G2dAnimFrame *)((u32)file->frames + (u32)file);
    file->contents = (void *)((u32)file->contents + (u32)file);
    sequences = file->sequences;
    frames = (char *)file->frames;
    contents = (char *)file->contents;
    for (i = 0; i < file->count; i++) {
        sequences[i].frames = (G2dAnimFrame *)(frames + (u32)sequences[i].frames);
        for (j = 0; j < sequences[i].frameCount; j++) {
            sequences[i].frames[j].content = contents + (u32)sequences[i].frames[j].content;
        }
    }
}
