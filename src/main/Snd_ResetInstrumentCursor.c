typedef struct {
    int instNo;
    int subNo;
} SndInstCursor;

void Snd_ResetInstrumentCursor(SndInstCursor *cursor) {
    SndInstCursor start;

    start.instNo = 0;
    start.subNo = 0;
    *cursor = start;
}
