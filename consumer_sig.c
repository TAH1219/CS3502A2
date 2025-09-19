#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

volatile sig_atomic_t shutdown_flag=0,stats_flag=0;
void handle_sigint(int s){(void)s;shutdown_flag=1;}
void handle_sigusr1(int s){(void)s;stats_flag=1;}

static void install_handlers(void){
struct sigaction sa;
memset(&sa,0,sizeof sa);
sa.sa_handler=handle_sigint; sigemptyset(&sa.sa_mask); sa.sa_flags=0; sigaction(SIGINT,&sa,NULL);
sa.sa_handler=handle_sigusr1; sigemptyset(&sa.sa_mask); sa.sa_flags=0; sigaction(SIGUSR1,&sa,NULL);
}

int main(int argc,char*argv[]){
int max_lines=-1,verbose=0,opt;
install_handlers();
while((opt=getopt(argc,argv,"n:v"))!=-1){ if(opt=='n') max_lines=atoi(optarg); else if(opt=='v') verbose=1; else return 1; }
char*line=NULL; size_t cap=0; ssize_t len; long line_count=0; size_t char_count=0;
for(;;){
len=getline(&line,&cap,stdin);
if(len==-1) break;
line_count++; char_count+= (size_t)len;
if(verbose) if(fwrite(line,1,(size_t)len,stdout)!=(size_t)len){ free(line); return 1; }
if(max_lines>=0 && line_count>=max_lines) break;
if(stats_flag){ stats_flag=0; fprintf(stderr,"Lines:%ld Chars:%zu\n",line_count,char_count); fflush(stderr); }
if(shutdown_flag) break;
}
if(ferror(stdin)){ free(line); return 1; }
fprintf(stderr,"FINAL Lines:%ld Chars:%zu\n",line_count,char_count);
free(line);
return 0;
}
