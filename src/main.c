#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include "ac_power.h"
#include "output.h"

// funciones de ayuda
static void uso(const char *nombre) {
    fprintf(stderr,
            "Uso: %s --type TIPO --Vp VALOR --Ip VALOR --phase VALOR --freq VALOR --t0 VALOR --t1 VALOR --points N\n"
            "  --type      1 monofasica, 3 trifasica\n"
            "  --Vp        tension pico (V)\n"
            "  --Ip        corriente pico (A)\n"
            "  --phase     angulo de fase (grados)\n"
            "  --freq      frecuencia (Hz)\n"
            "  --t0        tiempo inicial (s)\n"
            "  --t1        tiempo final (s)\n"
            "  --points    numero de puntos a generar\n",
            nombre);
}

int main(int argc, char **argv) {
    // valores por defecto
    Parametros params = {0};
    params.tipo = 1;
    params.Vp = 311.0;
    params.Ip = 5.0;
    params.fase_grados = 30.0;
    params.freq = 50.0;
    params.t0 = 0.0;
    params.t1 = 0.02;
    params.puntos = 100;

    // opciones largas
    static struct option opciones[] = {
        {"type",   required_argument, 0, 't'},
        {"Vp",     required_argument, 0, 'v'},
        {"Ip",     required_argument, 0, 'i'},
        {"phase",  required_argument, 0, 'p'},
        {"freq",   required_argument, 0, 'f'},
        {"t0",     required_argument, 0, '0'},
        {"t1",     required_argument, 0, '1'},
        {"points", required_argument, 0, 'n'},
        {0, 0, 0, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "", opciones, NULL)) != -1) {
        switch (opt) {
            case 't': params.tipo = atoi(optarg); break;
            case 'v': params.Vp = atof(optarg); break;
            case 'i': params.Ip = atof(optarg); break;
            case 'p': params.fase_grados = atof(optarg); break;
            case 'f': params.freq = atof(optarg); break;
            case '0': params.t0 = atof(optarg); break;
            case '1': params.t1 = atof(optarg); break;
            case 'n': params.puntos = atoi(optarg); break;
            default:  uso(argv[0]); return 1;
        }
    }

    if (params.puntos <= 0) {
        fprintf(stderr, "Error: el numero de puntos debe ser positivo\n");
        return 1;
    }

    // calculo
    Resultados res;
    Punto *puntos = calcular_potencia(&params, &res);
    if (!puntos) {
        fprintf(stderr, "Error al calcular la potencia\n");
        return 1;
    }

    // salida JSON
    char *json = generar_json(&params, &res, puntos, params.puntos);
    if (json) {
        printf("%s", json);
        free(json);
    } else {
        fprintf(stderr, "Error al generar JSON\n");
    }

    liberar_puntos(puntos);
    return 0;
}