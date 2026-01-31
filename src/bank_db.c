#include "bank.h"

// Inizializza il database
void init_db(BankDB *db) {
    db->count = 0;
    pthread_mutex_init(&db->mutex, NULL);
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        db->operazioni[i].attiva = 0;
    }
}

// Aggiunge una nuova operazione
int add_operazione(BankDB *db, double importo, const char *causale) {
    pthread_mutex_lock(&db->mutex);
    
    if (db->count >= MAX_OPERATIONS) {
        pthread_mutex_unlock(&db->mutex);
        return -1; // Database pieno
    }
    
    // Trova il primo slot libero
    int pos = -1;
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        if (!db->operazioni[i].attiva) {
            pos = i;
            break;
        }
    }
    
    if (pos == -1) {
        pthread_mutex_unlock(&db->mutex);
        return -1;
    }
    
    // Genera ID univoco (basato sulla posizione + 1)
    db->operazioni[pos].id = pos + 1;
    db->operazioni[pos].importo = importo;
    strncpy(db->operazioni[pos].causale, causale, MAX_CAUSALE - 1);
    db->operazioni[pos].causale[MAX_CAUSALE - 1] = '\0';
    db->operazioni[pos].attiva = 1;
    db->count++;
    
    int id = db->operazioni[pos].id;
    pthread_mutex_unlock(&db->mutex);
    
    return id;
}

// Elimina un'operazione
int delete_operazione(BankDB *db, int id) {
    pthread_mutex_lock(&db->mutex);
    
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        if (db->operazioni[i].attiva && db->operazioni[i].id == id) {
            db->operazioni[i].attiva = 0;
            db->count--;
            pthread_mutex_unlock(&db->mutex);
            return 0; // Successo
        }
    }
    
    pthread_mutex_unlock(&db->mutex);
    return -1; // Operazione non trovata
}

// Aggiorna un'operazione
int update_operazione(BankDB *db, int id, double importo, const char *causale) {
    pthread_mutex_lock(&db->mutex);
    
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        if (db->operazioni[i].attiva && db->operazioni[i].id == id) {
            db->operazioni[i].importo = importo;
            strncpy(db->operazioni[i].causale, causale, MAX_CAUSALE - 1);
            db->operazioni[i].causale[MAX_CAUSALE - 1] = '\0';
            pthread_mutex_unlock(&db->mutex);
            return 0; // Successo
        }
    }
    
    pthread_mutex_unlock(&db->mutex);
    return -1; // Operazione non trovata
}

// Lista tutte le operazioni
char* list_operazioni(BankDB *db) {
    pthread_mutex_lock(&db->mutex);
    
    char *result = (char*)malloc(BUFFER_SIZE * 10);
    if (!result) {
        pthread_mutex_unlock(&db->mutex);
        return NULL;
    }
    
    strcpy(result, "=== LISTA OPERAZIONI ===\n");
    
    if (db->count == 0) {
        strcat(result, "Nessuna operazione presente.\n");
    } else {
        char temp[512];
        for (int i = 0; i < MAX_OPERATIONS; i++) {
            if (db->operazioni[i].attiva) {
                sprintf(temp, "ID: %d | Importo: %.2f EUR | Causale: %s\n",
                        db->operazioni[i].id,
                        db->operazioni[i].importo,
                        db->operazioni[i].causale);
                strcat(result, temp);
            }
        }
    }
    
    pthread_mutex_unlock(&db->mutex);
    return result;
}

// Parsifica il comando
Comando parse_comando(const char *cmd) {
    if (strncmp(cmd, "ADD", 3) == 0) return CMD_ADD;
    if (strncmp(cmd, "DELETE", 6) == 0) return CMD_DELETE;
    if (strncmp(cmd, "UPDATE", 6) == 0) return CMD_UPDATE;
    if (strncmp(cmd, "LIST", 4) == 0) return CMD_LIST;
    return CMD_INVALID;
}

// Processa una richiesta del client
void process_request(BankDB *db, const char *request, char *response) {
    char cmd[32];
    sscanf(request, "%s", cmd);
    
    Comando comando = parse_comando(cmd);
    
    switch (comando) {
        case CMD_ADD: {
            double importo;
            char causale[MAX_CAUSALE];
            // Formato: ADD <importo> <causale>
            if (sscanf(request, "ADD %lf %[^\n]", &importo, causale) == 2) {
                int id = add_operazione(db, importo, causale);
                if (id > 0) {
                    sprintf(response, "OK: Operazione aggiunta con ID %d\n", id);
                } else {
                    strcpy(response, "ERRORE: Database pieno\n");
                }
            } else {
                strcpy(response, "ERRORE: Formato non valido. Usa: ADD <importo> <causale>\n");
            }
            break;
        }
        
        case CMD_DELETE: {
            int id;
            // Formato: DELETE <id>
            if (sscanf(request, "DELETE %d", &id) == 1) {
                if (delete_operazione(db, id) == 0) {
                    sprintf(response, "OK: Operazione %d eliminata\n", id);
                } else {
                    sprintf(response, "ERRORE: Operazione %d non trovata\n", id);
                }
            } else {
                strcpy(response, "ERRORE: Formato non valido. Usa: DELETE <id>\n");
            }
            break;
        }
        
        case CMD_UPDATE: {
            int id;
            double importo;
            char causale[MAX_CAUSALE];
            // Formato: UPDATE <id> <importo> <causale>
            if (sscanf(request, "UPDATE %d %lf %[^\n]", &id, &importo, causale) == 3) {
                if (update_operazione(db, id, importo, causale) == 0) {
                    sprintf(response, "OK: Operazione %d aggiornata\n", id);
                } else {
                    sprintf(response, "ERRORE: Operazione %d non trovata\n", id);
                }
            } else {
                strcpy(response, "ERRORE: Formato non valido. Usa: UPDATE <id> <importo> <causale>\n");
            }
            break;
        }
        
        case CMD_LIST: {
            char *list = list_operazioni(db);
            if (list) {
                strcpy(response, list);
                free(list);
            } else {
                strcpy(response, "ERRORE: Impossibile recuperare la lista\n");
            }
            break;
        }
        
        default:
            strcpy(response, "ERRORE: Comando non riconosciuto. Comandi disponibili: ADD, DELETE, UPDATE, LIST\n");
            break;
    }
}