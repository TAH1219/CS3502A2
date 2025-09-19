#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
int main(int argc, char *argv[]) {
FILE *input = stdin;
int buffer_size = 4096;
int opt;
while ((opt = getopt(argc, argv, "")) != -1) {
fprintf(stderr, "Invalid: -%c\n", optopt);
return 1;
}
unsigned char *buffer = malloc((size_t)buffer_size);
if (!buffer) return 1;
size_t bytes_read;
while ((bytes_read = fread(buffer, 1, buffer_size, input)) > 0) {
if (fwrite(buffer, 1, bytes_read, stdout) != bytes_read) {
free(buffer);
return 1;
}
}
int error_flag = ferror(input);
free(buffer);
return error_flag ? 1 : 0;
}

