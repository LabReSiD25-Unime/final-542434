#include "header.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>

extern const char *mime_type(const char *percorso);

// Invia una risposta HTTP conforme
void invio_risposta(
    int fd,
    int codice,
    const char *mime_t,
    const char *dati,
    size_t lunghezza
) {
    const char *msg;

    switch (codice) {
        case 200: msg = "200 OK"; break;
        case 201: msg = "201 Created"; break;
        case 204: msg = "204 No Content"; break;
        case 400: msg = "400 Bad Request"; break;
        case 401: msg = "401 Unauthorized"; break;
    }

    dprintf(fd,
        "HTTP/1.1 %s\r\n"
        "Tipo di contenuto: %s\r\n"
        "Lunghezza contenuto: %zu\r\n"
        "Connessione: close\r\n"
        "\r\n",
        msg,
        mime_t,
        lunghezza
    );

    if (dati && lunghezza > 0)
        write(fd, dati, lunghezza);
}

// Analisi della richiesta
int analizzare_richiesta(char *buffer, http_request *req) {
    sscanf(buffer, "%7s %255s", req->comando, req->percorso);

    req->lunghezza_client = 0;
    req->dati = strstr(buffer, "\r\n\r\n");

    if (req->dati) {
        req->dati += 4;
        char *cl = strstr(buffer, "Content-Length:");
        if (cl)
            sscanf(cl, "Content-Length: %d", &req->lunghezza_client);
    }

    return 0;
}

// Gestione completa della richiesta HTTP
void gestire_richiesta(int client_fd) {
    char buffer[DIMENSIONE_BUFFER];
    int caratteri_ri = read(client_fd, buffer, sizeof(buffer) - 1);
    if (caratteri_ri <= 0)
        return;

    buffer[caratteri_ri] = '\0';

    http_request req;
    analizzare_richiesta(buffer, &req);

    // Protezione directory
    if (strstr(req.percorso, "..")) {
        invio_risposta(client_fd, 401, "text/plain", "Unauthorized", 12);
        return;
    }

    char percorso_file[512];
    if (strcmp(req.percorso, "/") == 0)
        snprintf(percorso_file, sizeof(percorso_file), "%s/Benvenuto.html", WWW_ROOT);
    else
        snprintf(percorso_file, sizeof(percorso_file), "%s%s", WWW_ROOT, req.percorso);

    // GET
    if (strcmp(req.comando, "GET") == 0) {
        int fd = open(percorso_file, O_RDONLY);
        if (fd < 0) {
            invio_risposta(client_fd, 400, "text/plain", "Bad Request", 11);
            return;
        }

        struct stat st;
        stat(percorso_file, &st);

        char *memoria = malloc(st.st_size);
        read(fd, memoria, st.st_size);
        close(fd);

        invio_risposta(client_fd, 200, mime_type(percorso_file), memoria, st.st_size);
        free(memoria);
    }

    // POST e PUT
    else if (
        strcmp(req.comando, "POST") == 0 ||
        strcmp(req.comando, "PUT") == 0
    ) {
        int esiste = (access(percorso_file, F_OK) == 0);

        int fd = open(percorso_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            invio_risposta(client_fd, 400, "text/plain", "Bad Request", 11);
            return;
        }

        write(fd, req.dati, req.lunghezza_client);
        close(fd);

        invio_risposta(client_fd, esiste ? 200 : 201, "text/plain", "", 0);
    }

    // DELETE
    else if (strcmp(req.comando, "DELETE") == 0) {
        unlink(percorso_file);
        invio_risposta(client_fd, 204, "text/plain", "", 0);
    }

    //Metodo non supportato
    else {
        invio_risposta(client_fd, 400, "text/plain", "Bad Request", 11);
    }
}