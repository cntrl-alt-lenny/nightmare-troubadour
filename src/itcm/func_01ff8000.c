typedef struct {
    short sample;
    unsigned char index;
} AdpcmState;

extern short data_027e0010[][89];
extern signed char gDtcmStart[];

void func_01ff8000(const void *in, short *out, int count, int start, AdpcmState *state) {
    const int *src = in;
    int sample;
    int index;
    int word;
    int diff;
    int i;

    start &= 7;
    sample = state->sample;
    index = state->index;
    i = 0;
    if (start != 0) {
        src = (const int *)((unsigned int)src & ~3);
        word = *src++ >> (start * 4);
        i = start - 8;
        count += i;
    }
    for (; i < count; i++) {
        if ((i & 7) == 0) {
            word = *src++;
        }
        diff = data_027e0010[word & 7][index];
        if (word & 8) {
            sample -= diff;
            if (sample < -0x8000) {
                sample = -0x8000;
            }
        } else {
            sample += diff;
            if (sample > 0x7fff) {
                sample = 0x7fff;
            }
        }
        index += gDtcmStart[word & 0xf];
        if (index < 0) {
            index = 0;
        } else if (index >= 89) {
            index = 88;
        }
        *out++ = sample;
        word >>= 4;
    }
    state->sample = sample;
    state->index = index;
}
