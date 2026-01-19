#include <stdio.h>
#include "funciones.h"

int main(){
    Zona zonas[ZONAS];
    int op;

    cargarDatosWeb(zonas);
    leerHistorico(zonas);

    do{
        printf("\n==== SISTEMA DE MONITOREO ====\n");
        printf("1. Mostrar datos base (web)\n");
        printf("2. Ingresar mediciones actuales\n");
        printf("3. Calcular promedios historicos\n");
        printf("4. Predecir niveles 24h\n");
        printf("5. Mostrar alertas\n");
        printf("6. Recomendaciones\n");
        printf("7. Exportar reporte\n");
        printf("8. Guardar historico\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d",&op);

        switch(op){
            case 1: mostrarActual(zonas); break;
            case 2: ingresarDatos(zonas); break;
            case 3: calcularPromedios(zonas); break;
            case 4: predecir(zonas); break;
            case 5: alertas(zonas); break;
            case 6: recomendaciones(zonas); break;
            case 7: exportar(zonas); break;
            case 8: guardarHistorico(zonas); break;
        }

    }while(op != 0);

    return 0;
}



