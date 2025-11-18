#ifndef INTEGRACION_H
#define INTEGRACION_H

#include "densidades.h"

/* Resultado que contiene masa y momentos (para centro de masa) */
typedef struct {
    double M;      /* masa total */
    double Mx;     /* integral de x * rho */
    double My;     /* integral de y * rho */
    double Mz;     /* integral de z * rho */
} resultado_integral_t;

/* Prototipos */

/* Riemann tridimensional:
   - f: función a integrar (ej. densidad o x*density...)
   - rho: funcion de densidad (se pasa como función que toma x,y,z y params)
   - Si integras f(x,y,z) directamente, usa funcion pointer correspondiente.
   - Pero aquí devolvemos masa y momentos en una sola pasada para eficiencia. */
resultado_integral_t integrar_riemann(
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    int nx, int ny, int nz,
    double (*rho)(double,double,double,void*),
    void *rho_params
);

/* Monte Carlo:
   - nsamples: número de puntos aleatorios.
   - usa rand() para generar muestras.
*/
resultado_integral_t integrar_montecarlo(
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    long nsamples,
    double (*rho)(double,double,double,void*),
    void *rho_params
);

#endif /* INTEGRACION_H */
