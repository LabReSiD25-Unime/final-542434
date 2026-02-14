#ifndef HEADER_H
#define HEADER_H
#include <stdio.h>
#define DIMENSIONE_BUFFER 10240
#define WWW_ROOT "./www"

typedef struct {
    char comando[8];
    char percorso[256];
    int lunghezza_client;
    char *dati;
} http_request;

// Gestisce una singola richiesta HTTP
void gestire_richiesta(int client_fd);

// Analisi della richiesta HTTP
int analizzare_richiesta(char *buffer, http_request *req);

// Invio risposta HTTP completa
void invio_risposta(
    int fd,
    int codice,
    const char *tipo_di_contenuto,
    const char *dati,
    size_t lunghezza_dati
);

#endif