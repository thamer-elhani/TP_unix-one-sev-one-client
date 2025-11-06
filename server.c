#include "serv_cli_fifo.h" 
#include "Handlers_Serv.h" 

void main(int argc, char *argv[]){ 
/*Déclarations */ 
  reqstrct req;
  resstrct res ;

  path_request = malloc((strlen("fifo1")+1)*sizeof(char)) ;
  strcpy(path_request, "fifo1") ;

  path_response = malloc((strlen("fifo2")+1)*sizeof(char));
  strcpy(path_response, "fifo2") ;

  fifo_mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP ;
  
/* Création des tubes nommés  */ 
  mkfifo(path_request, fifo_mode) ;
  mkfifo(path_response, fifo_mode) ;

  printf("server is running on this id : %d", getpid()) ;
  fflush(stdout) ;
/*initialisation du générateur de nombres aléatoires*/ 
 srand(getpid()); 
/* Ouverture des tubes nommés  */ 
 int fd1 = open(path_request, O_RDONLY) ;
 int fd2 = open(path_response, O_WRONLY) ;
/* Installation des Handlers */ 

 signal(SIGUSR1, hand_reveil) ;
 signal(SIGINT, fin_serveur) ;
while(1){ 
   /* lecture d’une question */ 
   pause() ;
   read(fd1, &req, sizeof(reqstrct)) ;
   /* construction de la réponse */ 
   int table[req.request_n] ;
   res.pid = getpid() ;
  for (int i = 0; i < req.request_n; i++)
  {
      table[i] = rand()%100 ;
  }
  printf("response ready\n") ;
   
   
   /* envoi de la réponse */ 
   printf("send response\n") ;
   for (int i = 0; i < req.request_n; i++)
  {
      res.response_n = table[i] ;
      write (fd2, &res, sizeof(resstrct)) ;
  }
   /* envoi du signal SIGUSR1 au client concerné */
    kill (req.pid, SIGUSR1) ;
    
    fflush(stdout) ;
} 
}