#include "bank.h"

// Database globale condiviso
BankDB global_db;

// Contatore dei thread attivi
int active_threads = 0;
pthread_mutex_t thread_count_mutex = PTHREAD_MUTEX_INITIALIZER;

// Struttura per passare dati ai thread
typedef struct {
    int client_socket;
    struct sockaddr_in client_addr;
} ThreadData;

// Funzione eseguita da ogni thread per gestire un client
void* handle_client(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    int client_socket = data->client_socket;
    char client_ip[INET_ADDRSTRLEN];
    
    inet_ntop(AF_INET, &(data->client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
    
    printf("[Thread %lu] Nuova connessione da %s:%d\n", 
           pthread_self(), client_ip, ntohs(data->client_addr.sin_port));
    
    // Incrementa il contatore dei thread attivi
    pthread_mutex_lock(&thread_count_mutex);
    active_threads++;
    printf("[Server] Thread attivi: %d/%d\n", active_threads, MAX_NUM);
    pthread_mutex_unlock(&thread_count_mutex);
    
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE * 10];
    
    // Messaggio di benvenuto
    const char *welcome = "=== SISTEMA BANCARIO ===\n"
                         "Comandi disponibili:\n"
                         "  ADD <importo> <causale>\n"
                         "  DELETE <id>\n"
                         "  UPDATE <id> <importo> <causale>\n"
                         "  LIST\n"
                         "  QUIT\n"
                         "========================\n";
    send(client_socket, welcome, strlen(welcome), 0);
    
    // Loop per gestire le richieste del client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        memset(response, 0, sizeof(response));
        
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            printf("[Thread %lu] Client disconnesso\n", pthread_self());
            break;
        }
        
        buffer[bytes_received] = '\0';
        
        // Rimuovi newline finale se presente
        char *newline = strchr(buffer, '\n');
        if (newline) *newline = '\0';
        
        printf("[Thread %lu] Richiesta: %s\n", pthread_self(), buffer);
        
        // Controlla comando QUIT
        if (strncmp(buffer, "QUIT", 4) == 0) {
            strcpy(response, "Arrivederci!\n");
            send(client_socket, response, strlen(response), 0);
            break;
        }
        
        // Processa la richiesta
        process_request(&global_db, buffer, response);
        
        // Invia la risposta
        send(client_socket, response, strlen(response), 0);
    }
    
    close(client_socket);
    
    // Decrementa il contatore dei thread attivi
    pthread_mutex_lock(&thread_count_mutex);
    active_threads--;
    printf("[Server] Thread attivi: %d/%d\n", active_threads, MAX_NUM);
    pthread_mutex_unlock(&thread_count_mutex);
    
    free(data);
    pthread_detach(pthread_self());
    
    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Inizializza il database
    init_db(&global_db);
    printf("[Server] Database inizializzato\n");
    
    // Crea il socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Errore creazione socket");
        exit(EXIT_FAILURE);
    }
    
    // Opzione per riutilizzare l'indirizzo
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Errore setsockopt");
        exit(EXIT_FAILURE);
    }
    
    // Configura l'indirizzo del server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Errore bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listen
    if (listen(server_socket, MAX_NUM) < 0) {
        perror("Errore listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("[Server] In ascolto sulla porta %d\n", PORT);
    printf("[Server] Massimo %d connessioni concorrenti\n", MAX_NUM);
    
    // Loop principale per accettare connessioni
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        
        if (client_socket < 0) {
            perror("Errore accept");
            continue;
        }
        
        // Controlla il numero massimo di thread
        pthread_mutex_lock(&thread_count_mutex);
        if (active_threads >= MAX_NUM) {
            pthread_mutex_unlock(&thread_count_mutex);
            const char *msg = "ERRORE: Server al massimo della capacità. Riprova più tardi.\n";
            send(client_socket, msg, strlen(msg), 0);
            close(client_socket);
            printf("[Server] Connessione rifiutata: massimo thread raggiunto\n");
            continue;
        }
        pthread_mutex_unlock(&thread_count_mutex);
        
        // Prepara i dati per il thread
        ThreadData *data = (ThreadData*)malloc(sizeof(ThreadData));
        if (!data) {
            perror("Errore allocazione memoria");
            close(client_socket);
            continue;
        }
        
        data->client_socket = client_socket;
        data->client_addr = client_addr;
        
        // Crea un nuovo thread per gestire il client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)data) != 0) {
            perror("Errore creazione thread");
            free(data);
            close(client_socket);
            continue;
        }
    }
    
    close(server_socket);
    pthread_mutex_destroy(&global_db.mutex);
    pthread_mutex_destroy(&thread_count_mutex);
    
    return 0;
}