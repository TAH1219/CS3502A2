#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main () {
int pipe1[2],pipe2[2];pipe(pipe1);pipe(pipe2);
pid_t pid=fork();
if(pid==0){
close(pipe1[1]);close(pipe2[0]);
FILE*in=fdopen(pipe1[0],"r"),*out=fdopen(pipe2[1],"w");
char s[1024];
while(fgets(s,sizeof s,in)){fprintf(out,"child> %s",s);fflush(out);}
return 0;
}else{
close(pipe1[0]);close(pipe2[1]);
FILE*to=fdopen(pipe1[1],"w"),*from=fdopen(pipe2[0],"r");
char s[1024];
while(fgets(s,sizeof s,stdin)){
if(!strcmp(s,"exit\n"))break;
fputs(s,to);fflush(to);
if(!fgets(s,sizeof s,from))break;
fputs(s,stdout);
}
fclose(to);fclose(from);wait(NULL);
return 0;
}}
