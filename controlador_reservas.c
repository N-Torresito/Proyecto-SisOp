#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Para manejo de pipes
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
//Para manejo de opciones por linea de comandos
#include <getopt.h>

int main(int argc, char *argv[]) {
    //Inicialización de variables
    int opt;
    int horaIni = -1;
    int horaFin = -1;
    int segHoras = -1;
    int total = -1;
    char nombrePipeRecibe[256] = "";

    // fprintf -> Función que se usa como un printf pero que 
    // permite especificar el flujo de salida (stdout, stderr, archivos, etc.)
    // Curioso

    if(argc < 11) {
        fprintf(stderr, "Uso: %s -i horaIni -f horaFin -s segHoras -t total -p nombrePipeRecibe\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Obtener opciones/banderas con sus respectivos argumentos 
    while ((opt = getopt(argc, argv, "i:f:s:t:p:")) != -1) {
        switch (opt) {
            case 'i':
                horaIni = atoi(optarg);
                break;
            case 'f':
                horaFin = atoi(optarg);
                break;
            case 's':
                segHoras = atoi(optarg);
                break;
            case 't':
                total = atoi(optarg);
                break;
            case 'p':
                strncpy(nombrePipeRecibe, optarg, sizeof(nombrePipeRecibe) - 1);
                nombrePipeRecibe[sizeof(nombrePipeRecibe) - 1] = '\0';
                break;
            default:
                fprintf(stderr, "Uso: %s -i horaIni -f horaFin -s segHoras -t total -p nombrePipeRecibe\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    //Creación del pipe de recepción
    mkfifo(nombrePipeRecibe, 0666);

    // Apertura del pipe de recepción en modo de solo lectura
    int pipeIngreso = open(nombrePipeRecibe, O_RDONLY);

    // Validaciones de los argumentos ingresados

    //Valida la hora inicial para la simulacion
    if (horaIni < 7 || horaIni > 19) {
        fprintf(stderr, "Error: horaIni (%d) debe estar entre 7 y 19.\n", horaIni);
        exit(EXIT_FAILURE);
    }

    //Valida la hora final para la simulacion
    if (horaFin < 7 || horaFin > 19 || horaFin <= horaIni) {
        fprintf(stderr, "Error: horaFin (%d) debe estar entre 7 y 19 y mayor que horaIni.\n", horaFin);
        exit(EXIT_FAILURE);
    }

    //La cantidad de segundos que representa una hora dentro de la simulacion
    if (segHoras <= 0) {
        fprintf(stderr, "Error: segHoras debe ser un entero positivo.\n");
        exit(EXIT_FAILURE);
    }

    //Valida que el aforo maximo sea un entero positivo, sin incluir cero
    if (total <= 0) {
        fprintf(stderr, "Error: total debe ser un entero positivo.\n");
        exit(EXIT_FAILURE);
    }

    //Valida que el nombre del pipe de recepcion no este vacio
    if (strlen(nombrePipeRecibe) == 0) {
        fprintf(stderr, "Error: nombrePipeRecibe no puede estar vacío.\n");
        exit(EXIT_FAILURE);
    }

    // If all good, print the parsed values
    printf("Configuración de simulación:\n");
    printf("  Hora inicial     : %d\n", horaIni);
    printf("  Hora final       : %d\n", horaFin);
    printf("  Segundos por hora: %d\n", segHoras);
    printf("  Aforo máximo     : %d\n", total);
    printf("  Pipe de recepción: %s\n", nombrePipeRecibe);

    //Buffer de caracteres para el mensaje recibido del pipe
    char mensage[100];

    while( read(pipeIngreso, mensage,100)>0 ){
        if (strcmp(mensage, "FIN") == 0) {
            printf("Recepción finalizada.\n");
            break;
        }


        printf("Mensaje recibido: %s\n", mensage);


    }

    close(pipeIngreso);

    return 0;
}
