#ifndef BANK_H
#define BANK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_NUM 10
#define PORT 8080
#define MAX_OPERATIONS 100
#define BUFFER_SIZE 1024
#define MAX_CAUSALE 256

// Struttura per rappresentare un'operazione bancaria
typedef struct {
    int id;
    double importo;
    char causale[MAX_CAUSALE];
    int attiva; // 1 se l'operazione è valida, 0 se eliminata
} Operazione;

// Struttura per il database delle operazioni
typedef struct {
    Operazione operazioni[MAX_OPERATIONS];
    int count;
    pthread_mutex_t mutex;
} BankDB;

// Comandi supportati
typedef enum {
    CMD_ADD,
    CMD_DELETE,
    CMD_UPDATE,
    CMD_LIST,
    CMD_INVALID
} Comando;

// Funzioni del database
void init_db(BankDB *db);
int add_operazione(BankDB *db, double importo, const char *causale);
int delete_operazione(BankDB *db, int id);
int update_operazione(BankDB *db, int id, double importo, const char *causale);
char* list_operazioni(BankDB *db);

// Funzioni di utilità
Comando parse_comando(const char *cmd);
void process_request(BankDB *db, const char *request, char *response);

#endif