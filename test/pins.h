/* Connects the bit-banged port to the simulated bus in test.c */
void bus_set(int line, int level);
int  bus_get(int line);
#define HTM_SDA_HI() bus_set(0, 1)
#define HTM_SDA_LO() bus_set(0, 0)
#define HTM_SDA_IN() bus_get(0)
#define HTM_SCL_HI() bus_set(1, 1)
#define HTM_SCL_LO() bus_set(1, 0)
#define HTM_SCL_IN() bus_get(1)
