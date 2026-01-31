# Makefile per il Sistema Bancario Client/Server

CC = gcc
CFLAGS = -Wall -Wextra -pthread -g
LIBS = -lpthread

# Target
SERVER = server
CLIENT = client

# File oggetto
SERVER_OBJ = server_bank.o bank_db.o
CLIENT_OBJ = client_bank.o

# File header
HEADERS = bank.h

.PHONY: all clean run_server run_client help

# Compila tutto
all: $(SERVER) $(CLIENT)

# Compila il server
$(SERVER): $(SERVER_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "Server compilato con successo!"

# Compila il client
$(CLIENT): $(CLIENT_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "Client compilato con successo!"

# Regole per i file oggetto
server_bank.o: server_bank.c $(HEADERS)
	$(CC) $(CFLAGS) -c server_bank.c

client_bank.o: client_bank.c $(HEADERS)
	$(CC) $(CFLAGS) -c client_bank.c

bank_db.o: bank_db.c $(HEADERS)
	$(CC) $(CFLAGS) -c bank_db.c

# Esegui il server
run_server: $(SERVER)
	./$(SERVER)

# Esegui il client
run_client: $(CLIENT)
	./$(CLIENT)

# Pulisci i file compilati
clean:
	rm -f $(SERVER) $(CLIENT) *.o
	@echo "File compilati rimossi!"

# Mostra l'help
help:
	@echo "Makefile - Sistema Bancario Client/Server"
	@echo ""
	@echo "Target disponibili:"
	@echo "  make all         - Compila server e client"
	@echo "  make server      - Compila solo il server"
	@echo "  make client      - Compila solo il client"
	@echo "  make run_server  - Compila ed esegue il server"
	@echo "  make run_client  - Compila ed esegue il client"
	@echo "  make clean       - Rimuove i file compilati"
	@echo "  make help        - Mostra questo messaggio"
