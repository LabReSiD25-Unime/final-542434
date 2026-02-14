#include <string.h>

// Ritorna un MIME type in base all’estensione
const char *mime_type(const char *percorso) {
    if (strstr(percorso, ".html")) return "text/html";
    if (strstr(percorso, ".txt"))  return "text/plain";
    if (strstr(percorso, ".jpg"))  return "image/jpeg";
    return "application/octet-stream";
}