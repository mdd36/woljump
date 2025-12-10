#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <net/ethernet.h>
#include <sys/socket.h>
#include <string.h>
#include "woljump.h"


int main(int argc, char *argv[]) {
	// struct ifaddrs *ifaddr, *ifa;
	// char host[NI_MAXHOST];

	// if(getifaddrs(&ifaddr) == -1) {
	// 	return 1;
	// }

	// for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
	// 	int s = getnameinfo(
	// 			ifa->ifa_addr, 
	// 			(ifa->ifa_addr->sa_family == AF_INET) ? sizeof(struct sockaddr_in) : sizeof(struct sockaddr_in6),
	// 			host,
	// 			NI_MAXHOST,
	// 			NULL,
	// 			0,
	// 			NI_NUMERICHOST
	// 	);
	// 	if (s != 0) {
	// 		printf("getnameinfo failed\n");
	// 		continue;
	// 	}
	// 	printf("Found interface %s with addr %s\n", ifa->ifa_name, host);
	// }

	// freeifaddrs(ifaddr);

	if (argc < 2) {
		printusage();
		return 1;
	}

	char *macaddr = argv[1];
	if (validatemacaddr(macaddr) != 0) {
		return 1;
	}
	uint8_t addrbytes[6];
	if (macaddrbytes(macaddr, &addrbytes) != 0) {
		printf("byte conversion failed\n");
		return 1;
	}

	uint8_t buff[102];
	for (int i = 0; i < 6; i++) {
		buff[i] = 0xff;
	}
	for (int i = 0; i < 16; i++) {
		size_t offset = 6 + (6 * i);
		memcpy(buff + offset, addrbytes, 6);
	}

	printf("Raw bytes: ");
	for (int i = 0; i < 102; i++) {
		printf("%02X", buff[i]);
	}
	printf("\n");

	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock == -1) {
		printf("create socket failure");
	 	return 1;
	}

	
	return 0;
}

void printusage() {
	printf("what a terrible failure\n");
}

int validatemacaddr(char *macaddr) {
	return 0;
}

int macaddrbytes(char *macaddr, uint8_t (*buff)[6]) {
	char *ch = macaddr;
	const size_t charsize = sizeof(char);
	int upper, lower;

	for (int i = 0; i < 6; i++, ch += 3 * charsize) {
		upper = hexdecode(*ch);
		if (upper < 0) {
			return 1;
		}
		lower = hexdecode(*(ch + charsize));
		if (lower < 0) {
			return 1;
		}

		(*buff)[i] = (upper << 4) + lower;
	}

	return 0;
}

int hexdecode(char ch) {
	if (ch - 48 < 10) {
		return ch - 48;
	} else if (ch - 65 < 6) {
		return 10 + ch - 65;
	} else if (ch - 97 < 6) {
		return 10 + ch - 97;
	}
	printf(stderr, "\"%c\" is not a valid hex character\n", ch);
	return -1;
}

