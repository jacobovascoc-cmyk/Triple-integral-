#include <math.h>
#include "densidades.h"

/*
 * DENSIDADES
 *
 * 1) rho_constante(x,y,z) = 1
 *    - Modelo simple; útil para pruebas y casos con densidad uniforme.
 *
 * 2) rho_lineal(x,y,z) = a*x + b*y + c*z
 *    - Modelo con gradiente lineal. Puede representar, por ejemplo,
 *      variaciones de densidad por temperatura o por gradiente de material.
 *    - Parametros a,b,c se pasan mediante params_lineal_t.
 *
 * 3) rho_gaussiana(x,y,z) = exp(-(x^2 + y^2 + z^2))
 *    - Distribución centrada en origen; útil para cuerpos con densidad
 *      concentrada en el centro (ej. núcleos, gaussiana 3D).
 */

double rho_constante(double x, double y, double z, void *params) {
    (void)x; (void)y; (void)z; (void)params;
    return 1.0;
}

double rho_lineal(double x, double y, double z, void *params) {
    params_lineal_t *p = (params_lineal_t *) params;
    return (p->a) * x + (p->b) * y + (p->c) * z;
}

double rho_gaussiana(double x, double y, double z, void *params) {
    (void)params;
    double r2 = x*x + y*y + z*z;
    return exp(-r2);
}
