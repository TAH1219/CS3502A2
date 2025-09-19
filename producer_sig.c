#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

volatile sig_atomic_t shutdown_flag = 0, stats_flag = 0;

void handle_sigint(int s) { (void)s; shutdown_flag = 1; }
void handle_sigusr1(int s) { (void)s; stats_flag = 1; }

static void install_handlers(void) {
struct sigaction sa;
memset(&sa, 0, sizeof sa);
sa.sa_handler = handle_sigint;
sigemptyset(&sa.sa_mask);
sa.sa_flags = 0;
sigaction(SIGINT, &sa, NULL);
sa.sa_handler = handle_sigusr1;
sigemptyset(&sa.sa_mask);
sa.sa_flags = 0;
sigaction(SIGUSR1, &sa, NULL);
}

int main(int argc, char **argv) {
(void)argc; (void)argv;
install_handlers();
FILE *in = stdin;
size_t bs = 4096;
unsigned char *buf = malloc(bs);
if (!buf) return 1;
size_t total = 0;
long reads = 0;
for (;;) {
size_t n = fread(buf, 1, bs, in);
if (n > 0) { total += n; reads++; if (fwrite(buf, 1, n, stdout) != n) break; }
if (ferror(in)) break;
if (n == 0) break;
if (stats_flag) { stats_flag = 0; fprintf(stderr, "Reads: %ld  Bytes: %zu\n", reads, total); fflush(stderr); }
if (shutdown_flag) break;
}
fprintf(stderr, "FINAL  Reads: %ld  Bytes: %zu\n", reads, total);
free(buf);
return ferror(in) ? 1 : 0;
}
