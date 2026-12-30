/* main 0x0204033c, NNS_SndStrmAllocChannel. Here 1.2 wants the locals in the opposite order to 2.0: with OTHER, the
 * order of the sister project, 2.0 gives these registers and 1.2 gives others. This is not a general rule, see
 * docs/compiler-map.md. */
extern int func_0203f270(int mask);
typedef struct { char pad[0x44]; int mask, count; unsigned char channel[1]; } Stream;

int func_0204033c(Stream *stream, int count, unsigned char *channels) {
#ifndef OTHER
    int mask = 0;
    int i;
#else
    int i;
    int mask = 0;
#endif

    for (i = 0; i < count; i++) {
        stream->channel[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (func_0203f270(mask) == 0) {
        return 0;
    }
    stream->count = count;
    stream->mask = mask;
    return 1;
}
