typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
} CardRomReader;

extern CardRomReader data_021b55e0;
extern int func_02052a10(CardRomReader *request);
extern void func_02052990(void);

void func_0205259c(void) {
    CardRomReader *request = &data_021b55e0;

    if (func_02052a10(request)) {
        request->read(request);
    }
    func_02052990();
}
