
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <time.h>

int main (int argc , char * argv []) {
int max_lines = -1; // -1 means unlimited
int verbose = 0;
int opt;
while((opt=getopt(argc,argv,"n:v"))!=-1){
if(opt=='n') max_lines=atoi(optarg);
else if(opt=='v') verbose=1;
else return 1;
}
char*line=NULL;
size_t cap=0;
ssize_t len;
long line_count=0;
size_t char_count=0;
while((len=getline(&line,&cap,stdin))!=-1){
line_count++;
char_count+=len;
if(verbose) fwrite(line,1,len,stdout);
if(max_lines>=0&&line_count>=max_lines) break;
}
if(ferror(stdin)){
free(line);
return 1;
}
fprintf(stderr,"Lines:%ld\n",line_count);
fprintf(stderr,"Chars:%zu\n",char_count);
free(line);
return 0;
}
