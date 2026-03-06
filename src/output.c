#include "output.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// tamano inicial del buffer y crecimiento
#define BUFFER_INICIAL 1024
#define CRECIMIENTO 512

// escritura segura en el buffer dinamico
typedef struct {
    char *datos;
    size_t tamano;
    size_t usado;
} Buffer;

static void buffer_init(Buffer *b) {
    b->tamano = BUFFER_INICIAL;
    b->usado = 0;
    b->datos = (char*) malloc(b->tamano);
    if (b->datos) b->datos[0] = '\0';
}

static void buffer_append(Buffer *b, const char *formato, ...) {
    if (!b->datos) return;

    va_list args;
    va_start(args, formato);
    int needed = vsnprintf(NULL, 0, formato, args) + 1;
    va_end(args);

    if (b->usado + needed >= b->tamano) {
        b->tamano += (needed > CRECIMIENTO) ? needed : CRECIMIENTO;
        char *nuevo = (char*) realloc(b->datos, b->tamano);
        if (!nuevo) {
            free(b->datos);
            b->datos = NULL;
            return;
        }
        b->datos = nuevo;
    }

    va_start(args, formato);
    vsprintf(b->datos + b->usado, formato, args);
    va_end(args);
    b->usado += needed - 1; // no contar el null
}

static void buffer_free(Buffer *b) {
    free(b->datos);
    b->datos = NULL;
}

char* generar_json(const Parametros *params, const Resultados *res,
                   const Punto *puntos, int num_puntos) {
    Buffer b;
    buffer_init(&b);
    if (!b.datos) return NULL;

    // inicio del objeto
    buffer_append(&b, "{\n");

    // tipo de sistema
    buffer_append(&b, "  \"tipo\": \"%s\",\n",
                  (params->tipo == 1) ? "monofasica" : "trifasica");

    // parametros
    buffer_append(&b, "  \"parametros\": {\n");
    buffer_append(&b, "    \"Vp\": %.3f,\n", params->Vp);
    buffer_append(&b, "    \"Ip\": %.3f,\n", params->Ip);
    buffer_append(&b, "    \"fase_grados\": %.2f,\n", params->fase_grados);
    buffer_append(&b, "    \"frecuencia_Hz\": %.3f,\n", params->freq);
    buffer_append(&b, "    \"t0_s\": %.6f,\n", params->t0);
    buffer_append(&b, "    \"t1_s\": %.6f,\n", params->t1);
    buffer_append(&b, "    \"num_puntos\": %d\n", params->puntos);
    buffer_append(&b, "  },\n");

    // resultados globales
    buffer_append(&b, "  \"resultados\": {\n");
    buffer_append(&b, "    \"potencia_media_W\": %.3f,\n", res->potencia_media);
    buffer_append(&b, "    \"potencia_activa_W\": %.3f,\n", res->potencia_activa);
    buffer_append(&b, "    \"potencia_reactiva_VAr\": %.3f,\n", res->potencia_reactiva);
    buffer_append(&b, "    \"potencia_aparente_VA\": %.3f,\n", res->potencia_aparente);
    buffer_append(&b, "    \"factor_potencia\": %.3f\n", res->factor_potencia);
    buffer_append(&b, "  },\n");

    // datos: arreglo de puntos
    buffer_append(&b, "  \"data\": [\n");
    for (int i = 0; i < num_puntos; i++) {
        buffer_append(&b, "    {\"t\": %.6f, \"p\": %.6f}",
                      puntos[i].t, puntos[i].p);
        if (i < num_puntos - 1)
            buffer_append(&b, ",\n");
        else
            buffer_append(&b, "\n");
    }
    buffer_append(&b, "  ]\n");
    buffer_append(&b, "}\n");

    return b.datos; // el usuario debe hacer free()
}