#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>	
#include <unistd.h>
#include <sys/mman.h>


static uint32_t* memory;


void about() {
	fprintf(stderr,"par-mem: ");
} // about()


void procArgs(int argc, char* argv[]) {
	
	if (argc != 3) {
		about();
		fprintf(stderr, "par-mem <mem_file> <address> \n");
		exit(0);
	}
	
	uint32_t addressInt = strtol(argv[2], NULL, 0);
	if (addressInt == 0) {
		about();
		fprintf(stderr,"invalid address: %s \n", argv[1]);
		exit(1);
	}

	int fd = open(argv[1], O_RDWR | O_SYNC);
	if (fd == -1) {
		about();
		fprintf(stderr,"can't open mem file: ");
		perror("");
		exit(1);
	}
	
	void* addressPtr = (void*)addressInt;
	
	memory = (uint32_t*)mmap(
		addressPtr, 
		4096, 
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


void pwm(int width) {

	*memory = 0xff;
	usleep(width);

	*memory = 0x00;
	usleep(1000 - width);
	
} // pwm()	


int main(int argc, char* argv[]) {
	
	procArgs(argc, argv);

	for (int i = 0; i < 999; i += 4) {
		pwm(i);
	}

	*memory = 0xff;
	usleep(400 * 1000);
	
	for (int i = 999; i > 0; i -= 5) {
		pwm(i);
	}

	return 0;
} // main()
