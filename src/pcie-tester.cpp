#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>	
#include <unistd.h>
#include <sys/mman.h>


static uint32_t* memory;
static size_t size;
static int offset;
static uint32_t value;


void about() {
	fprintf(stderr,"pcie-tester: ");
} // about()


void procArgs(int argc, char* argv[]) {
	
	if ((argc != 3) && (argc != 5)) {
		about();
		fprintf(
			stderr,
			"pcie-tester <address> <dumpsize> [<offset> <value32>] \n"
		);
		exit(0);
	}
	
	offset = -1;
	if (argc == 5) {
		
		offset = strtol(argv[3], NULL, 0);
		if ((offset == 0) && (argv[3][0] != '0')) {
			fprintf(stderr,"invalid offset: %s \n", argv[3]);
			exit(1);
		}
		
		value = strtol(argv[4], NULL, 0);
		if ((value == 0) && (argv[4][0] != '0')) {
			fprintf(stderr,"invalid value: %s \n", argv[4]);
			exit(1);
		}
		
	} // if write

	uint32_t addressInt = strtol(argv[1], NULL, 0);
	if (addressInt == 0) {
		about();
		fprintf(stderr,"invalid address: %s \n", argv[1]);
		exit(1);
	}

	size = strtol(argv[2], NULL, 0);
	if (size == 0) {
		about();
		fprintf(stderr,"invalid size: %s \n", argv[3]);
		exit(1);
	}
	
	int fd = open("/dev/mem", O_RDWR | O_SYNC);
	if (fd == -1) {
		about();
		fprintf(stderr,"can't open mem file: ");
		perror("");
		exit(1);
	}
	
	void* addressPtr = (void*)addressInt;
	
	memory = (uint32_t*)mmap(
		addressPtr, 
		size, 
		PROT_READ | PROT_WRITE,
		MAP_SHARED,
		fd,
		0
	);
	
	if (memory == MAP_FAILED) {
		about();
		fprintf(stderr,"can't map memory - ");
		perror("");
		exit(2);
	}
	
} // procArgs()


void writeValue() {
	
	if (offset == -1) return;
	
	memory[offset] = value;

} // writeValue()


void readPci() {

	if (offset != -1) {
		printf(
			"mem[ %d ($%X) ] := %d (%02X%02X:%02X%02X) \n"
			,offset
			,offset
			,value
			,(value >> 24) & 0xff
			,(value >> 16) & 0xff
			,(value >> 8) & 0xff
			,(value >> 0) & 0xff			
		);
	}
	
	for (int i = 0; i < size; i++) {

		if ((i % 8) == 0) {
			if (i > 0) printf("\n");
			printf(" %04X: ",i);
		}
		
		uint32_t b = memory[i];
		printf(
			"%02X%02X:%02X%02X "
			,(b >> 24) & 0xff
			,(b >> 16) & 0xff
			,(b >> 8) & 0xff
			,(b >> 0) & 0xff
		);	
		
	}
	printf("\n");
	
} // readPci()


int main(int argc, char* argv[]) {

	procArgs(argc, argv);
	writeValue();
	readPci();

	return 0;
} // main()
