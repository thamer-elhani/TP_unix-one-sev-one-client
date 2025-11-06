#include "serv_cli_fifo.h" 
#include "Handlers_Cli.h" 
void main(int argc, char *argv[]){ 
/* Déclarations */ 
if (argc < 2)
{
   printf("server id not exist") ;
   exit(0) ;
}

reqstrct req ;
resstrct res ;
srand(getpid()) ;

path_request = malloc((strlen("fifo1")+1)*sizeof(char)) ;
strcpy(path_request, "fifo1") ;

path_response = malloc((strlen("fifo2")+1)*sizeof(char)) ;
strcpy(path_response, "fifo2") ;

int n = rand()%NMAX + 1 ;

/* Ouverture des tubes nommés  */ 
 int fd1 = open(path_request, O_WRONLY) ;
 int fd2 = open(path_response, O_RDONLY) ;
/* Installation des Handlers */ 
 signal(SIGUSR1, hand_reveil) ;
/* Construction et envoi d’une question */ 
printf("preparing request\n") ;
req.request_n = n ;
req.pid = getpid() ;

write(fd1, &req, sizeof(reqstrct)) ;


int arg = atoi(argv[1]) ;
kill(arg, SIGUSR1) ;

printf("send signal\n") ;
/* Attente de la réponse */ 
printf("waiting signal from server\n") ;
fflush(stdout) ;
pause() ;
/* Lecture de la réponse */ 
int table[req.request_n] ;
for (int i = 0; i < req.request_n; i++)
{
   read(fd2, &res, sizeof(resstrct)) ;

   table[i] = res.response_n ;
}
/* Envoi du signal SIGUSR1 au serveur */ 
 //kill(res.pid, SIGUSR1) ;
 /* Traitement local de la réponse */ 
 printf("la reponse recoit :") ;
 for (int i = 0; i < req.request_n; i++)
 {
    printf("%d  ",table[i]) ;
 }
 printf("\n");
 fflush(stdout) ;
 free(path_request) ;
 free(path_response) ;
}