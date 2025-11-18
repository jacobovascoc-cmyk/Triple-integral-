# Tarea: Cálculo de masa y centro de masa mediante integración (C)

## Descripción
Proyecto en C que calcula la masa total y el centro de masa de un cuerpo 3D con densidad variable.
Implementa dos métodos numéricos:
- Riemann tridimensional (división en Nx × Ny × Nz subceldas)
- Monte Carlo (Nsamples puntos aleatorios)

Se proporcionan tres modelos de densidad:
1. Constante: ρ(x,y,z) = 1
2. Lineal:   ρ(x,y,z) = a*x + b*y + c*z
3. Gaussiana: ρ(x,y,z) = exp(-(x^2 + y^2 + z^2))

## Estructura
- `include/`: encabezados (densidades.h, integracion.h)
- `src/`: código fuente (main.c, densidades.c, integracion.c)
- `Makefile`: para compilar
- `resultado.csv`: archivo de salida (generado tras ejecutar el programa)

## Compilación
Desde la carpeta `triple_integral/`:
