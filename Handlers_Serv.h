#include <stdio.h>
#include <stdlib.h>

void hand_reveil(int sig)
{
    // Handler vide pour le reveil
    printf("server received the signal %d\n", sig) ;
}

void fin_serveur(int sig){
    printf("exiting server with signal %d\n", sig) ;
    unlink("fifo1") ;
    unlink("fifo2") ;
    exit(0) ;
}