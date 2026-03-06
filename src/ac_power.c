#include "ac_power.h"
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// funciones auxiliares
static double grados_a_radianes(double grados) {
    return grados * M_PI / 180.0;
}

// calculo monofasico
static void calcular_monofasico(const Parametros *p, Punto *puntos, Resultados *res) {
    double w = 2.0 * M_PI * p->freq;
    double phi = grados_a_radianes(p->fase_grados);
    double dt = (p->t1 - p->t0) / (p->puntos - 1);
    double suma = 0.0;

    for (int i = 0; i < p->puntos; i++) {
        double t = p->t0 + i * dt;
        double v = p->Vp * cos(w * t);
        double i_corriente = p->Ip * cos(w * t - phi);
        double p_inst = v * i_corriente;
        puntos[i].t = t;
        puntos[i].p = p_inst;
        suma += p_inst;
    }

    // potencia media (activa)
    res->potencia_media = suma / p->puntos;
    res->potencia_activa = res->potencia_media;

    // valores RMS
    double Vrms = p->Vp / sqrt(2.0);
    double Irms = p->Ip / sqrt(2.0);
    res->potencia_aparente = Vrms * Irms;
    res->factor_potencia = cos(phi);
    res->potencia_reactiva = res->potencia_aparente * sin(phi);
}

// calculo trifasico balanceado
static void calcular_trifasico(const Parametros *p, Punto *puntos, Resultados *res) {
    double w = 2.0 * M_PI * p->freq;
    double phi = grados_a_radianes(p->fase_grados);
    double dt = (p->t1 - p->t0) / (p->puntos - 1);
    double suma = 0.0;

    for (int i = 0; i < p->puntos; i++) {
        double t = p->t0 + i * dt;
        // tensiones y corrientes de las tres fases
        double va = p->Vp * cos(w * t);
        double vb = p->Vp * cos(w * t - 2.0*M_PI/3.0);
        double vc = p->Vp * cos(w * t - 4.0*M_PI/3.0);

        double ia = p->Ip * cos(w * t - phi);
        double ib = p->Ip * cos(w * t - 2.0*M_PI/3.0 - phi);
        double ic = p->Ip * cos(w * t - 4.0*M_PI/3.0 - phi);

        double p_inst = va*ia + vb*ib + vc*ic;
        puntos[i].t = t;
        puntos[i].p = p_inst;
        suma += p_inst;
    }

    res->potencia_media = suma / p->puntos;      // potencia total trifasica
    res->potencia_activa = res->potencia_media;

    // valores RMS (fase)
    double Vrms_fase = p->Vp / sqrt(2.0);
    double Irms_fase = p->Ip / sqrt(2.0);
    // potencia aparente trifasica = 3 * Vrms_fase * Irms_fase
    res->potencia_aparente = 3.0 * Vrms_fase * Irms_fase;
    res->factor_potencia = cos(phi);
    res->potencia_reactiva = res->potencia_aparente * sin(phi);
}

// implementacion principal
Punto* calcular_potencia(const Parametros *params, Resultados *res) {
    if (params->puntos <= 0) return NULL;

    Punto *puntos = (Punto*) malloc(params->puntos * sizeof(Punto));
    if (!puntos) return NULL;

    if (params->tipo == 1) {
        calcular_monofasico(params, puntos, res);
    } else {
        // asumimos trifasica para cualquier otro valor (incluyendo 3)
        calcular_trifasico(params, puntos, res);
    }

    return puntos;
}

void liberar_puntos(Punto *p) {
    free(p);
}