#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "integracion.h"

/*
 * Implementaciones:
 * - integrar_riemann: evalúa rho en el centro de cada celda y acumula:
 *     M += rho * dV
 *     Mx += x_center * rho * dV
 *   Esto evita múltiples integraciones separadas y es eficiente.
 *
 * - integrar_montecarlo: genera nsamples puntos aleatorios dentro del paralelogramo.
 *   Para generar dobles uniformes usamos rand() con conversión a [0,1).
 *
 * NOTA sobre rendimiento:
 * - Estos métodos están escritos de forma simple pero eficiente.
 * - Evitar valores de nx*ny*nz excesivamente grandes (por ejemplo > 1e8)
 *   ya que la memoria/tiempo de CPU seguirán siendo limitantes en una máquina normal.
 */

/* Función auxiliar para obtener double uniforme en [0,1) usando rand() */
static inline double drand0to1() {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

resultado_integral_t integrar_riemann(
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    int nx, int ny, int nz,
    double (*rho)(double,double,double,void*),
    void *rho_params
) {
    resultado_integral_t res = {0.0, 0.0, 0.0, 0.0};
    if (nx <= 0 || ny <= 0 || nz <= 0) return res;

    double dx = (xmax - xmin) / (double)nx;
    double dy = (ymax - ymin) / (double)ny;
    double dz = (zmax - zmin) / (double)nz;
    double dV = dx * dy * dz;

    /* Recorrer en el orden que favorezca localidad de cache: z interno */
    for (int i = 0; i < nx; ++i) {
        double x = xmin + (i + 0.5) * dx;
        for (int j = 0; j < ny; ++j) {
            double y = ymin + (j + 0.5) * dy;
            for (int k = 0; k < nz; ++k) {
                double z = zmin + (k + 0.5) * dz;
                double r = rho(x, y, z, rho_params);
                double contrib = r * dV;
                res.M += contrib;
                res.Mx += x * contrib;
                res.My += y * contrib;
                res.Mz += z * contrib;
            }
        }
    }
    return res;
}

resultado_integral_t integrar_montecarlo(
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    long nsamples,
    double (*rho)(double,double,double,void*),
    void *rho_params
) {
    resultado_integral_t res = {0.0, 0.0, 0.0, 0.0};
    if (nsamples <= 0) return res;

    double vol = (xmax - xmin) * (ymax - ymin) * (zmax - zmin);

    for (long s = 0; s < nsamples; ++s) {
        double ux = drand0to1();
        double uy = drand0to1();
        double uz = drand0to1();
        double x = xmin + ux * (xmax - xmin);
        double y = ymin + uy * (ymax - ymin);
        double z = zmin + uz * (zmax - zmin);
        double r = rho(x, y, z, rho_params);
        double weight = vol / (double)nsamples; /* promedio * volumen */
        res.M += r * weight;
        res.Mx += x * r * weight;
        res.My += y * r * weight;
        res.Mz += z * r * weight;
    }
    return res;
}
