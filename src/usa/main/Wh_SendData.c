typedef int BOOL;

BOOL WH_StateInSetMPData(const void *data, int size, void (*done)(BOOL ok));

BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok)) {
    return WH_StateInSetMPData(data, size, done);
}
