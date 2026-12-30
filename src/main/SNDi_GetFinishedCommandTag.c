typedef struct {
    unsigned int finishedTag;
    int unk4;
    unsigned short channelStatus;
    unsigned char pada[0x276];
} SndSharedWork;

extern SndSharedWork *gSndSharedWork;
extern void DC_InvalidateRange(void *p, unsigned int size);

unsigned int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, sizeof(SndSharedWork));
    return gSndSharedWork->finishedTag;
}
