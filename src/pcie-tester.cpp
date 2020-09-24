#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>	
#include <unistd.h>
#include <sys/mman.h>


void about() {
	fprintf(stderr,"pcie-tester: ");
} // about()


int main(int argc, char* argv[]) {
	
	if (argc != 3) {
		about();
		fprintf(stderr,"pcie-tester <address> <resource0> \n");
		exit(0);
	}

	uint32_t addressInt = strtol(argv[1], NULL, 0);
	
	if (addressInt == 0) {
		about();
		fprintf(stderr,"invalid address: %s \n", argv[1]);
		exit(1);
	}
	
	int fd = open(argv[2], O_RDWR | O_SYNC);
	if (fd == -1) {
		about();
		fprintf(stderr,"can't open file: %s - ", argv[2]);
		perror("");
		exit(1);
	}
	
	void* addressPtr = (void*)addressInt;
	size_t size = 8;
	
	uint8_t* memory = (uint8_t*)mmap(
		addressPtr, 
		size, 
		PROT_READ | PROT_WRITE,
		MAP_SHARED,
		fd,
		0
	);
	
	if (memory == (uint8_t*)-1) {
		about();
		fprintf(stderr,"can't map memory - ");
		perror("");
		exit(2);
	}
	
	while (true) {
		memory[0] = 'a';
		fprintf(stderr,".");
		sleep(1);
	}

	
	return 0;
} // main()
