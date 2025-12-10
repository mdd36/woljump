#ifndef WOLJUMP_H_
#define WOLJUMP_H_
#include <stdlib.h>
void printusage();
int validatemacaddr(char *macaddr);
int macaddrbytes(char *macaddr, uint8_t (*buff)[6]);
int hexdecode(char ch);
#endif
