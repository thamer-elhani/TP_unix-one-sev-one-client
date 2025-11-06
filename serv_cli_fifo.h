#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <error.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <signal.h>


#define NMAX 100 ;

char *path_request ; 
char *path_response ;

mode_t fifo_mode ;  //S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP ;

typedef struct {

    int request_n ;
    int pid ;

}reqstrct ;

typedef struct {

    int response_n ;
    int pid ;

}resstrct ;
