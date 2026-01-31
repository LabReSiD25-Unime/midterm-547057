# Sistema Bancario Client/Server TCP Multithread

## Descrizione
Sistema client/server per la gestione di operazioni bancarie su conto corrente.
Il server gestisce fino a 10 connessioni concorrenti utilizzando thread POSIX.

## Struttura del Progetto

src/

├── bank.h      # definizioni comuni
├── bank_db.c   # implementazione database e logica
├── server.c    # server TCP multithread
├── client.c    # client TCP
└── Makefile    # script di compilazione


## Compilazione

### Compila tutto: make all

### Compila solo il server: make server

### Compila solo il client: make client


## Esecuzione

### Avvia il server: ./server OPPURE make run_server

### Avvia il client in un altro terminale: ./client OPPURE make run_client


## Esempi d'Uso

## Operazioni possibili

### Aggiungere saldo al conto
banco> ADD <Importo> <Causale>

### Eliminare un'operazione
banco> DELETE <Id>

### Aggiornare un'operazione
banco> UPDATE <Id> <Importo> <Causale>

### Visualizzare operazioni
banco> LIST

### Abbandonare il sistema
banco> QUIT


## Test Multithread

Per testare la gestione multithread, apri più terminali e avvia più client:

- Terminale 1: ./server

- Terminale 2: ./client

- Terminale 3: ./client

- Terminale 4: ./client

- Terminale 5: ./client

- …

- Fino a un massimo di 10 client simultanei

Ogni client può operare simultaneamente sul database condiviso.

## Pulizia

Rimuovi i file compilati: make clean

## Limiti

- Massimo 10 client concorrenti (MAX_NUM)
- Massimo 100 operazioni nel database (MAX_OPERATIONS)
- Causale massimo 256 caratteri (MAX_CAUSALE)
- Buffer 1024 byte per le comunicazioni
