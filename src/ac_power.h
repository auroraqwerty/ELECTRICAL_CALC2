#ifndef AC_POWER_H
#define AC_POWER_H

// estructura para parametros electricos
typedef struct {
    int tipo;               // 1 monofasica, 3 trifasica
    double Vp;              // tension pico (V)
    double Ip;              // corriente pico (A)
    double fase_grados;     // angulo de fase (grados)
    double freq;            // frecuencia (Hz)
    double t0, t1;          // tiempo inicial y final (s)
    int puntos;             // numero de puntos a calcular
} Parametros;

// estructura para un punto (tiempo, potencia)
typedef struct {
    double t;
    double p;
} Punto;

// estructura para resultados globales
typedef struct {
    double potencia_media;
    double potencia_activa;
    double potencia_reactiva;
    double potencia_aparente;
    double factor_potencia;
} Resultados;

// calcula un arreglo de puntos de potencia instantanea
// devuelve un puntero a Punto (debe liberarse con free)
Punto* calcular_potencia(const Parametros *params, Resultados *res);

// libera la memoria del arreglo de puntos
void liberar_puntos(Punto *p);

#endif