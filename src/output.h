#ifndef OUTPUT_H
#define OUTPUT_H

#include "ac_power.h"

// genera una cadena JSON con los resultados y los puntos
// la cadena debe liberarse con free()
char* generar_json(const Parametros *params, const Resultados *res,
                   const Punto *puntos, int num_puntos);

#endif