#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "ac_power.h"

// prueba monofasica con valores conocidos
static void test_monofasico() {
    Parametros p = {
        .tipo = 1,
        .Vp = 100.0,
        .Ip = 2.0,
        .fase_grados = 0.0,
        .freq = 50.0,
        .t0 = 0.0,
        .t1 = 0.02,  // un periodo
        .puntos = 100
    };
    Resultados res;
    Punto *pts = calcular_potencia(&p, &res);
    assert(pts != NULL);

    // potencia media debe ser Vp*Ip/2 = 100*2/2 = 100
    assert(fabs(res.potencia_media - 100.0) < 1e-6);
    // factor de potencia = cos(0) = 1
    assert(fabs(res.factor_potencia - 1.0) < 1e-6);

    liberar_puntos(pts);
    printf("test_monofasico PASS\n");
}

// prueba trifasica balanceada
static void test_trifasico() {
    Parametros p = {
        .tipo = 3,
        .Vp = 100.0,
        .Ip = 2.0,
        .fase_grados = 30.0,
        .freq = 50.0,
        .t0 = 0.0,
        .t1 = 0.02,
        .puntos = 100
    };
    Resultados res;
    Punto *pts = calcular_potencia(&p, &res);
    assert(pts != NULL);

    // potencia media trifasica = 3 * (Vp*Ip/2) * cos(phi)
    // = 3 * 100 * 2 / 2 * cos(30) = 300 * 0.8660254 = 259.8076
    double esperado = 300.0 * cos(30.0 * M_PI / 180.0);
    assert(fabs(res.potencia_media - esperado) < 1e-6);

    liberar_puntos(pts);
    printf("test_trifasico PASS\n");
}

int main() {
    test_monofasico();
    test_trifasico();
    printf("Todas las pruebas pasaron.\n");
    return 0;
}