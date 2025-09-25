#include <stdio.h>
#include <math.h>

// =====================================
// Definir aquí la función g(x) y su derivada
// =====================================

// Caso 1: g(x) = x^5 - 3x^3 - 2x^2 + 2
/*
double g(double x) {
	return pow(x, 5) - 3 * pow(x, 3) - 2 * pow(x, 2) + 2;
}
double g_derivada(double x) {
	return 5 * pow(x, 4) - 9 * pow(x, 2) - 4 * x;
}*/

// Caso 2: g(x) = cos(sin(x))

double g(double x) {
	return cos(sin(x));
}
double g_derivada(double x) {
    return -cos(x) * sin(sin(x));
}

// Caso 3: g(x) = n^(n - cos(n))
// double g(double x) {
//     return pow(x, x - cos(x));
// }
// double g_derivada(double x) {
//     double expo = x - cos(x);
//     double base = x;
//     return pow(base, expo) * (log(base) * (1 + sin(x)) + (expo / base));
// }

void PuntoFijo(double x0, double tol, int iterMax) {
	double xViejo = x0;
	double xNuevo;
	double error;
	int contador = 0;
	
	printf("\nIteración | x_n\t\t\tError aprox\n");
	printf("---------------------------------------------\n");
	
	do {
		contador++;
		xNuevo = g(xViejo);
		error = fabs(xNuevo - xViejo);
		
		printf("%4d\t | %.12f\t %.12e\n", contador, xNuevo, error);
		
		if (error < tol) break;
		xViejo = xNuevo;
		
	} while (contador < iterMax);
	
	if (error < tol) {
		printf("\nPunto fijo aproximado: %.12f\n", xNuevo);
		printf("Error final: %.12e\n", error);
		printf("Iteraciones: %d\n", contador);
		
		// Verificación de criterio de convergencia
		double derivada = g_derivada(xNuevo);
		printf("g'(x) en el punto fijo = %.12f\n", derivada);
		if (fabs(derivada) < 1) {
			printf("Cumple el criterio de convergencia (|g'(x)| < 1).\n");
		} else {
			printf("No cumple el criterio de convergencia (|g'(x)| >= 1).\n");
		}
	} else {
		printf("\nEl método no convergió en %d iteraciones.\n", iterMax);
	}
}

int main() {
	double tol, x0;
	int iterMax;
	
	printf("Ingrese la tolerancia: ");
	scanf("%lf", &tol);
	printf("Ingrese el punto inicial: ");
	scanf("%lf", &x0);
	printf("Ingrese el número máximo de iteraciones: ");
	scanf("%d", &iterMax);
	
	PuntoFijo(x0, tol, iterMax);
	return 0;
}
