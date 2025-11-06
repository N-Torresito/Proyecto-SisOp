#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>

//Segundos de espera entre solicitud y solicitud de reserva
const int TIEMPO_ESPERA = 2;

int main(int argc, char *argv[]) {
    //Inicialización de variables
    int opt;
    char nombreAgente[256] = "";
    char fileSolicitud[256] = "";
    char nombrePipeRecibe[256] = "";

    // fprintf -> Función que se usa como un printf pero que 
    // permite especificar el flujo de salida (stdout, stderr, archivos, etc.)
    // Curioso

    if (argc < 7) {
        fprintf(stderr, "Uso: %s -s nombre -a fileSolicitud -p pipeRecibe\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Obtener opciones/banderas con sus respectivos argumentos 
    while ((opt = getopt(argc, argv, "s:a:p")) != -1) {
        switch (opt) {
                break;
            case 's':
                strcpy(nombreAgente, optarg);
                break;
            case 'a':
                //TODO
                break;
            case 'p':
                //TODO
                break;
            default:
                fprintf(stderr, "Uso: %s -s nombre -a fileSolicitud -p pipeRecibe\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }


    return 0;
}
