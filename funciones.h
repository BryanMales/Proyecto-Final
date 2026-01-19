#ifndef FUNCIONES_H
#define FUNCIONES_H

#define ZONAS 5
#define DIAS 30

typedef struct {
    char nombre[50];
    float co2, so2, no2, pm25;
    float temp, viento, humedad;
    float historico[DIAS];
    float prediccion;
} Zona;

/* Validaciones */
float leerPositivo(char mensaje[]);
void leerTexto(char texto[], int tam);

/* Datos */
void cargarDatosWeb(Zona zonas[]);
void ingresarDatos(Zona zonas[]);

/* Archivos */
void guardarHistorico(Zona zonas[]);
void leerHistorico(Zona zonas[]);

/* Procesos */
void mostrarActual(Zona zonas[]);
void calcularPromedios(Zona zonas[]);
void predecir(Zona zonas[]);
void alertas(Zona zonas[]);
void recomendaciones(Zona zonas[]);
void exportar(Zona zonas[]);

#endif

