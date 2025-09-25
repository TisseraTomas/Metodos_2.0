#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#define FILAS 20
#define COLUMNAS 20
	
using namespace std;

void fileReader (double m[FILAS][COLUMNAS], int* filas, int* columnas);
void matrizA (double a[FILAS][COLUMNAS], double m[FILAS][COLUMNAS], int filas, int columnas);
void matrizB (double b[FILAS], double m[FILAS][COLUMNAS], int filas, int columnas);
void triangulacion(double a[FILAS][COLUMNAS], double b[FILAS], double x[FILAS], int filas, int *cantPivotes);
void retrostutitucion(double a[FILAS][COLUMNAS], double b[FILAS], double x[FILAS], int filas);
void pivot(double a[FILAS][COLUMNAS], double b[FILAS], int filas, int i, int *cantPivotes);
double determinante(double a[FILAS][COLUMNAS], int filas, int cantPivotes);

int main(int argc, char* argv[])
{
	double m[FILAS][COLUMNAS];
	double a[FILAS][COLUMNAS];
	double b[FILAS];
	int filas = 0, columnas = 0;
	fileReader(m, &filas, &columnas);
	matrizA(a,m,filas, columnas);
	matrizB(b,m,filas, columnas);
	
	// Llamar a la función eliminacionGaussiana
	double* x = (double*)malloc(filas * sizeof(double));
	
	int cantPivotes = 0; // contador de pivoteos
	triangulacion(a, b, x, filas, &cantPivotes);
	
	// Calcular determinante
	double det = determinante(a, filas, cantPivotes);
	printf("\nDeterminante de A = %lf\n", det);
	
	return 0;
}

void fileReader (double m[FILAS][COLUMNAS],int* filas, int* columnas){
	FILE *fp;
	char c;
	fp = fopen("data.txt","r");
	if ( fp == NULL )
	{
		printf("No se puede abrir el archivo");
	}
	int fila=0;
	int columna;
	while((c = fgetc(fp)) != EOF)
	{
		if(c == '\n'){
			fila++;
		}
	}
	
	fclose(fp);
	fp = fopen("data.txt","r");
	
	int i, j;
	for(i = 0; i < fila; i++) {
		j = 0;
		do {
			fscanf(fp, "%lf", &(m[i][j]));
			j++;
		} while((c = fgetc(fp)) != '\n');
	}
	columna = j;
	*columnas = columna;
	*filas = fila;
}
	
	void matrizA (double a[FILAS][COLUMNAS],double m[FILAS][COLUMNAS], int filas, int columnas){
		for(int i = 0 ; i < filas ; i++){
			for (int j = 0 ; j < columnas - 1 ; j++){
				a[i][j] = m[i][j];
			}
		}
	}
		
		void matrizB (double b[FILAS],double m[FILAS][COLUMNAS], int filas, int columnas){
			for(int i = 0 ; i < filas ; i++){
				b[i] = m[i][columnas - 1];
			}
		}
			
			void triangulacion(double a[FILAS][COLUMNAS], double b[FILAS], double x[FILAS], int filas, int *cantPivotes){
				for (int i = 0 ; i < (filas - 1) ; i++){
					pivot(a, b, filas , i, cantPivotes);
					for (int j = i + 1; j < filas; j++) {
						double factor = -a[j][i] / a[i][i];
						for (int k = 0; k < filas; ++k) {
							a[j][k] = a[i][k] * factor + a[j][k];
						}
						b[j] = b[i] * factor + b[j];
					}
				}
				
				double norma = determinante(a, filas, *cantPivotes);
				if(norma == 0.0){
					printf("\n\nMatriz singular\n");
				}else{
					retrostutitucion(a, b, x, filas);
				}
			}
				
				void retrostutitucion(double a[FILAS][COLUMNAS], double b[FILAS], double x[FILAS], int filas){
					double value = 0;
					value = b[filas - 1] / a[filas - 1][filas - 1];
					x[filas - 1] = value;
					for (int i = filas - 2; i >= 0; --i) {
						double sum = 0;
						for (int j = i + 1; j < filas; ++j) {
							sum = sum + a[i][j] * x[j];
						}
						value = (b[i] - sum) / a[i][i];
						x[i] = value;
					}
					printf("Conjunto solucion: \n");
					for (int i = 0; i < filas; ++i) {
						printf("x%d = %lf\n", i + 1, x[i]);
					}
				}
					
					void pivot(double a[FILAS][COLUMNAS], double b[FILAS], int filas, int i, int *cantPivotes){
						if (fabs(a[i][i]) < 0.0001) {    // <-- chequea si el pivote es "casi cero"
							for (int j = i + 1; j < filas; j++) {
								if (fabs(a[j][i]) > fabs(a[i][i])) {   // <-- busca un mejor pivote en filas de abajo
									for (int k = i; k < filas; ++k) {
										printf("Se realizo pivoteo\n");
										double swap = a[i][k];
										a[i][k] = a[j][k];   // <-- intercambio de filas en la matriz A
										a[j][k] = swap;
									}
									double swap = b[i];
									b[i] = b[j];              // <-- intercambio de filas en el vector b
									b[j] = swap;
									
									(*cantPivotes)++;         // <-- cuenta el pivoteo para el determinante
								}
							}
						}
					}
						
						double determinante(double a[FILAS][COLUMNAS], int filas, int cantPivotes){
							double det = 1;
							for(int i = 0; i < filas ; i++){
								det *= a[i][i];
							}
							det *= pow(-1, cantPivotes); // ajustar por pivoteos
							return det;
						}

