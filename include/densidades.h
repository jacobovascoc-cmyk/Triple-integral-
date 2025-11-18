#ifndef DENSIDADES_H
#define DENSIDADES_H

/* Prototipos de funciones de densidad 3D */
double rho_constante(double x, double y, double z, void *params);
double rho_lineal(double x, double y, double z, void *params);
double rho_gaussiana(double x, double y, double z, void *params);

/* Estructura para parámetros de densidad lineal */
typedef struct {
    double a;
    double b;
    double c;
} params_lineal_t;

#endif /* DENSIDADES_H */
