#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	char buf[4096];
	int fd = open("/home/jd/trace-data.bin", O_RDONLY);
	ssize_t n = read(fd, buf, sizeof(buf));
	printf("read %zd bytes, first byte 0x%02x\n", n, (unsigned char)buf[0]);
	close(fd);
	return 0;
}
