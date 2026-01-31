#include "bank.h"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE * 10];
    
    // Determina l'indirizzo del server
    char *server_ip = "127.0.0.1";
    if (argc > 1) {
        server_ip = argv[1];
    }
    
    // Crea il socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Errore creazione socket");
        exit(EXIT_FAILURE);
    }
    
    // Configura l'indirizzo del server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Errore indirizzo non valido");
        close(sock);
        exit(EXIT_FAILURE);
    }
    
    // Connessione al server
    printf("Connessione al server %s:%d...\n", server_ip, PORT);
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Errore connessione");
        close(sock);
        exit(EXIT_FAILURE);
    }
    
    printf("Connesso al server!\n\n");
    
    // Ricevi il messaggio di benvenuto
    memset(response, 0, sizeof(response));
    int bytes = recv(sock, response, sizeof(response) - 1, 0);
    if (bytes > 0) {
        response[bytes] = '\0';
        printf("%s\n", response);
    }
    
    // Loop principale del client
    while (1) {
        printf("banco> ");
        fflush(stdout);
        
        // Leggi il comando dall'utente
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            break;
        }
        
        // Rimuovi il newline finale
        buffer[strcspn(buffer, "\n")] = 0;
        
        // Controlla se l'utente vuole uscire
        if (strlen(buffer) == 0) {
            continue;
        }
        
        // Invia il comando al server
        if (send(sock, buffer, strlen(buffer), 0) < 0) {
            perror("Errore invio");
            break;
        }
        
        // Controlla se è il comando QUIT
        if (strncmp(buffer, "QUIT", 4) == 0) {
            memset(response, 0, sizeof(response));
            bytes = recv(sock, response, sizeof(response) - 1, 0);
            if (bytes > 0) {
                response[bytes] = '\0';
                printf("%s", response);
            }
            break;
        }
        
        // Ricevi la risposta dal server
        memset(response, 0, sizeof(response));
        bytes = recv(sock, response, sizeof(response) - 1, 0);
        
        if (bytes <= 0) {
            printf("Connessione persa con il server\n");
            break;
        }
        
        response[bytes] = '\0';
        printf("%s\n", response);
    }
    
    close(sock);
    printf("Disconnesso dal server.\n");
    
    return 0;
}