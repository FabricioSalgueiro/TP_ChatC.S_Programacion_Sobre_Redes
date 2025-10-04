#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h> 

#define PUERTO 8080 
#define TAM_BUFFER 256

void error(const char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char buffer[TAM_BUFFER];

    if (argc < 2) {
       fprintf(stderr,"Uso: %s <hostname>\n", argv[0]);
       exit(0);
    }
    
    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr,"ERROR, no se encontró el host\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR al abrir socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, 
         (char *)&serv_addr.sin_addr.s_addr,
         server->h_length);
    serv_addr.sin_port = htons(PUERTO);

    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        error("ERROR al conectar");

    printf("Conectado al servidor. Escribe 'salir' para terminar.\n");

    while(1) {
        printf("Tú: ");
        bzero(buffer, TAM_BUFFER);
        fgets(buffer, TAM_BUFFER, stdin);

        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) error("ERROR escribiendo en socket");

        if (strncmp("salir\n", buffer, 6) == 0) 
            break;
            
        bzero(buffer, TAM_BUFFER);
        n = read(sockfd, buffer, TAM_BUFFER - 1);
        if (n < 0) error("ERROR leyendo del socket");
        if (n == 0) {
            printf("Servidor cerró la conexión.\n");
            break; 
        }

        printf("Servidor: %s", buffer);
        if (strncmp("salir\n", buffer, 6) == 0) 
            break;
    }

    close(sockfd);
    printf("Conexión cerrada. Cliente terminado.\n");
    return 0;
}