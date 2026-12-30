typedef unsigned short u16;

typedef struct {
    void *unk0;
    int unk4;
} G2dAnimFrame;

typedef struct {
    u16 frameCount;
    u16 loopStartFrame;
    int unk4;
    int unk8;
    G2dAnimFrame *frames;
} G2dAnimSequence;

typedef struct {
    G2dAnimFrame *frame;
    int backwards;
    int unk8;
    int time;
    int speed;
    int unk14;
    G2dAnimSequence *sequence;
} AnimationControl;

void NNS_G2dResetAnimCtrlState(AnimationControl *control) {
    if ((control->speed > 0) ^ control->backwards) {
        control->frame = control->sequence->frames + control->sequence->loopStartFrame;
    } else {
        control->frame = control->sequence->frames + control->sequence->frameCount - 1;
    }
    control->time = 0;
}
