extern int *data_ov000_0225dcbc;
extern char *data_ov000_0225dcc0;

char *func_ov000_021c408c(int arg0) {
    return data_ov000_0225dcc0 + data_ov000_0225dcbc[arg0 - 1];
}
