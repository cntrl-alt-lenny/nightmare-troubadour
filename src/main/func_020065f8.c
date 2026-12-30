typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TouchSample {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TouchSample;

typedef struct TouchState {
    int x, y, previousX, previousY;
    int startX, startY, releaseX, releaseY;
    u32 history;
    u32 held : 1;
    u32 pressed : 1;
    u32 released : 1;
    u32 pending : 1;
} TouchState;

extern TouchState gTouchState;

extern void TP_RequestSamplingAsync(void);
extern int TP_WaitRawResult(TouchSample *out);
extern void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw);

void func_020065f8(void) {
    TouchSample raw;
    TouchSample sample;
    TouchState *state = &gTouchState;

    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(&raw) != 0);
    TP_GetCalibratedPoint(&sample, &raw);
    state->released = 0;
    state->pressed = state->released;
    state->history <<= 1;
    if (sample.touch != 0) {
        switch (sample.validity) {
        case 0:
            if (state->previousX - sample.x > 2 ||
                state->previousX - sample.x < -2 ||
                state->previousX == sample.x) {
                state->previousX = state->x;
                state->x = sample.x;
            }
            if (state->previousY - sample.y > 2 ||
                state->previousY - sample.y < -2 ||
                state->previousY == sample.y) {
                state->previousY = state->y;
                state->y = sample.y;
            }
            break;
        case 1:
        case 2:
        case 3:
            return;
        }
    }
    if (state->held != sample.touch) {
        /* If either coordinate matches the last release, wait one sample. */
        if ((state->releaseX != state->x && state->releaseY != state->y) || state->pending) {
            switch (sample.touch) {
            case 0:
                state->released = 1;
                state->releaseX = state->x;
                state->releaseY = state->y;
                break;
            case 1:
                state->pressed = 1;
                state->history |= 1;
                state->startX = state->x;
                state->startY = state->y;
                break;
            }
            state->held = sample.touch;
            state->pending = 0;
        } else {
            state->pending = 1;
        }
    }
}
