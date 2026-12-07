#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *url = "https://www.youtube.com/watch?v=dQw4w9WgXcQ";
    char command[1024];

    // --vo=tct dibuja con caracteres/bloques en casi cualquier terminal
    snprintf(command, sizeof(command),
             "mpv --vo=tct --ytdl-format=\"best[height<=360]\" \"%s\"", url);

    int status = system(command);
    if (status != 0) {
        fprintf(stderr, "Error al ejecutar mpv o yt-dlp.\n");
        return 1;
    }
    return 0;
}