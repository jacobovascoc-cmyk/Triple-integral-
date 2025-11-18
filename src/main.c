#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "densidades.h"
#include "integracion.h"

/*
 * Programa principal:
 * - Solicita límites (xmin..zmax)
 * - Pide método (Riemann o Monte Carlo)
 * - Pide densidad (constante, lineal, gaussiana)
 * - Pide parámetros necesarios (nx,ny,nz para Riemann; nsamples para MC; a,b,c para lineal)
 * - Calcula masa y centro de masa
 * - Escribe resultado en resultado.csv (sobrescribe si no existe)
 *
 * Consideraciones de rendimiento:
 * - Evitar nx*ny*nz extremadamente grande.
 * - Para Monte Carlo el número de muestras (nsamples) puede ser grande pero aumentará tiempo linealmente.
 *
 * Uso:
 *   ./triple_integral
 *
 * Archivo de salida:
 *   resultado.csv (columns: Metodo, Densidad, Nx, Ny, Nz, Nsamples, M, x_bar, y_bar, z_bar, Tiempo)
 */

#define CSV_FILE "resultado.csv"

static void escribir_csv_header_if_needed(FILE *f) {
    /* Asumimos que fopen en "a" ya posiciona al final. Escribimos header si archivo vacío */
    fseek(f, 0, SEEK_END);
    long pos = ftell(f);
    if (pos == 0) {
        fprintf(f, "Metodo,Densidad,Nx,Ny,Nz,Nsamples,M,x_bar,y_bar,z_bar,Tiempo\n");
    }
}

int main(void) {
    double xmin, xmax, ymin, ymax, zmin, zmax;
    printf("Integracion triple - calculo de masa y centro de masa\n");
    printf("Ingrese xmin xmax: ");
    if (scanf("%lf %lf", &xmin, &xmax) != 2) { fprintf(stderr, "Entrada invalida\n"); return 1; }
    printf("Ingrese ymin ymax: ");
    if (scanf("%lf %lf", &ymin, &ymax) != 2) { fprintf(stderr, "Entrada invalida\n"); return 1; }
    printf("Ingrese zmin zmax: ");
    if (scanf("%lf %lf", &zmin, &zmax) != 2) { fprintf(stderr, "Entrada invalida\n"); return 1; }

    printf("Seleccione metodo (1 = Riemann, 2 = Monte Carlo): ");
    int metodo = 0;
    if (scanf("%d", &metodo) != 1) { fprintf(stderr, "Entrada invalida\n"); return 1; }

    printf("Seleccione densidad (1 = constante, 2 = lineal, 3 = gaussiana): ");
    int dens = 0;
    if (scanf("%d", &dens) != 1) { fprintf(stderr, "Entrada invalida\n"); return 1; }

    /* Variables para integracion */
    int nx = 0, ny = 0, nz = 0;
    long nsamples = 0;
    params_lineal_t pl = {0.0, 0.0, 0.0};

    if (metodo == 1) {
        printf("Ingrese Nx Ny Nz (enteros positivos, ejemplo: 100 100 100): ");
        if (scanf("%d %d %d", &nx, &ny, &nz) != 3) { fprintf(stderr, "Entrada invalida\n"); return 1; }
    } else if (metodo == 2) {
        printf("Ingrese Nsamples (ej: 1000000): ");
        if (scanf("%ld", &nsamples) != 1) { fprintf(stderr, "Entrada invalida\n"); return 1; }
    } else {
        fprintf(stderr, "Metodo desconocido\n");
        return 1;
    }

    if (dens == 2) {
        printf("Ingrese parametros a b c para la densidad lineal (rho = a*x + b*y + c*z): ");
        if (scanf("%lf %lf %lf", &pl.a, &pl.b, &pl.c) != 3) { fprintf(stderr, "Entrada invalida\n"); return 1; }
    }

    /* Seleccionar función de densidad */
    double (*rho_fun)(double,double,double,void*) = NULL;
    const char *dens_name = NULL;
    void *rho_params = NULL;

    if (dens == 1) {
        rho_fun = rho_constante;
        dens_name = "constante";
        rho_params = NULL;
    } else if (dens == 2) {
        rho_fun = rho_lineal;
        dens_name = "lineal";
        rho_params = &pl;
    } else if (dens == 3) {
        rho_fun = rho_gaussiana;
        dens_name = "gaussiana";
        rho_params = NULL;
    } else {
        fprintf(stderr, "Densidad desconocida\n");
        return 1;
    }

    /* seed aleatoria */
    srand((unsigned int) time(NULL));

    resultado_integral_t res;
    clock_t tstart = clock();

    if (metodo == 1) {
        res = integrar_riemann(xmin, xmax, ymin, ymax, zmin, zmax, nx, ny, nz, rho_fun, rho_params);
    } else {
        res = integrar_montecarlo(xmin, xmax, ymin, ymax, zmin, zmax, nsamples, rho_fun, rho_params);
    }

    clock_t tend = clock();
    double tiempo = (double)(tend - tstart) / (double) CLOCKS_PER_SEC;

    double xbar = 0.0, ybar = 0.0, zbar = 0.0;
    if (res.M != 0.0) {
        xbar = res.Mx / res.M;
        ybar = res.My / res.M;
        zbar = res.Mz / res.M;
    } else {
        fprintf(stderr, "Advertencia: masa total = 0 -> centro de masa indefinido (se devuelve 0,0,0)\n");
    }

    /* Mostrar en pantalla */
    printf("\nRESULTADOS\n");
    printf("Metodo: %s\n", (metodo==1) ? "Riemann" : "MonteCarlo");
    printf("Densidad: %s\n", dens_name);
    if (metodo == 1) {
        printf("Nx Ny Nz: %d %d %d\n", nx, ny, nz);
    } else {
        printf("Nsamples: %ld\n", nsamples);
    }
    printf("M = %.12g\n", res.M);
    printf("x_bar = %.12g, y_bar = %.12g, z_bar = %.12g\n", xbar, ybar, zbar);
    printf("Tiempo (s) = %.6f\n", tiempo);

    /* Escribir CSV */
    FILE *f = fopen(CSV_FILE, "a");
    if (!f) {
        fprintf(stderr, "No se pudo abrir %s para escritura\n", CSV_FILE);
        return 1;
    }
    escribir_csv_header_if_needed(f);
    if (metodo == 1) {
        fprintf(f, "Riemann,%s,%d,%d,%d,%ld,%.12g,%.12g,%.12g,%.12g,%.6f\n",
            dens_name, nx, ny, nz, 0L, res.M, xbar, ybar, zbar, tiempo);
    } else {
        fprintf(f, "MonteCarlo,%s,%d,%d,%d,%ld,%.12g,%.12g,%.12g,%.12g,%.6f\n",
            dens_name, 0, 0, 0, nsamples, res.M, xbar, ybar, zbar, tiempo);
    }
    fclose(f);

    printf("Resultado guardado en %s\n", CSV_FILE);

    return 0;
}
