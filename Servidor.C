#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PUERTO 8080 
#define TAM_BUFFER 256

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    socklen_t clilen;
    char buffer[TAM_BUFFER];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR al abrir socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY; 
    serv_addr.sin_port = htons(PUERTO);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR en binding");

    listen(sockfd, 1);
    printf("Servidor escuchando en el puerto %d...\n", PUERTO);

    clilen = sizeof(cli_addr);
    
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0)
        error("ERROR en accept");

    printf("Cliente conectado. Iniciando chat. Escribe 'salir' para terminar.\n");

    while (1) {
        bzero(buffer, TAM_BUFFER);
        n = read(newsockfd, buffer, TAM_BUFFER - 1);
        if (n < 0) error("ERROR leyendo del socket");
        if (n == 0) {
            printf("Cliente desconectado.\n");
            break; 
        }

        printf("Cliente: %s", buffer);
        if (strncmp("salir\n", buffer, 6) == 0) 
            break;

        printf("Tú: ");
        bzero(buffer, TAM_BUFFER);
        fgets(buffer, TAM_BUFFER, stdin);

        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0) error("ERROR escribiendo en socket");
        
        if (strncmp("salir\n", buffer, 6) == 0)
            break;
    }

    close(newsockfd);
    close(sockfd);
    
    printf("Conexión cerrada. Servidor terminado.\n");
    return 0;
}