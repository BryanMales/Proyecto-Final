#include <stdio.h>
#include <string.h>
#include <math.h>      // NECESARIO para roundf
#include "funciones.h"

/* ================= VALIDACIONES ================= */

float leerPositivo(char mensaje[]){
    float x;
    do{
        printf("%s", mensaje);
        scanf("%f",&x);

        if(x < 0)
            printf("Error: no se permiten valores negativos\n");

    }while(x < 0);

    /* Limitar a maximo 2 decimales */
    x = roundf(x * 100) / 100;

    return x;
}

void leerTexto(char texto[], int tam){
    fflush(stdin);
    fgets(texto, tam, stdin);
    for(int i=0; texto[i]; i++){
        if(texto[i]=='\n'){
            texto[i]='\0';
            break;
        }
    }
}

/* ================= DATOS WEB ================= */

void cargarDatosWeb(Zona zonas[]){
    FILE *f = fopen("datos.html","r");
    if(!f){
        printf("Error: no se encontro datos.html\n");
        return;
    }

    char buffer[200];
    fgets(buffer,200,f); // saltar encabezado

    for(int i=0;i<ZONAS;i++){
        fscanf(f,"%[^,],%f,%f,%f,%f,%f,%f,%f\n",
            zonas[i].nombre,
            &zonas[i].co2,
            &zonas[i].so2,
            &zonas[i].no2,
            &zonas[i].pm25,
            &zonas[i].temp,
            &zonas[i].viento,
            &zonas[i].humedad);

        if(zonas[i].co2 < 0) zonas[i].co2 = 0;
        if(zonas[i].so2 < 0) zonas[i].so2 = 0;
        if(zonas[i].no2 < 0) zonas[i].no2 = 0;
        if(zonas[i].pm25 < 0) zonas[i].pm25 = 0;
    }

    fclose(f);
}

/* ================= INGRESO DE DATOS ================= */

void ingresarDatos(Zona zonas[]){
    int i;

    printf("\nSeleccione la zona:\n");
    for(i=0;i<ZONAS;i++)
        printf("%d. %s\n", i+1, zonas[i].nombre);

    do{
        printf("Opcion: ");
        scanf("%d",&i);
        i--;
    }while(i < 0 || i >= ZONAS);

    zonas[i].pm25    = leerPositivo("PM2.5 actual: ");
    zonas[i].no2     = leerPositivo("NO2 actual: ");
    zonas[i].so2     = leerPositivo("SO2 actual: ");
    zonas[i].co2     = leerPositivo("CO2 actual: ");
    zonas[i].temp    = leerPositivo("Temperatura (C): ");
    zonas[i].viento  = leerPositivo("Velocidad del viento: ");
    zonas[i].humedad = leerPositivo("Humedad (%): ");

    printf("Datos actualizados correctamente\n");
}

/* ================= ARCHIVOS ================= */

void guardarHistorico(Zona zonas[]){
    FILE *f = fopen("historico.dat","ab");
    for(int i=0;i<ZONAS;i++)
        fwrite(&zonas[i].pm25,sizeof(float),1,f);
    fclose(f);
    printf("Historico guardado\n");
}

void leerHistorico(Zona zonas[]){
    FILE *f = fopen("historico.dat","rb");
    if(!f) return;

    for(int d=0; d<DIAS; d++)
        for(int i=0;i<ZONAS;i++)
            fread(&zonas[i].historico[d],sizeof(float),1,f);

    fclose(f);
}

/* ================= PROCESOS ================= */

void mostrarActual(Zona zonas[]){
    for(int i=0;i<ZONAS;i++){
        printf("%s -> PM2.5: %.2f  NO2: %.2f  SO2: %.2f\n",
               zonas[i].nombre,
               zonas[i].pm25,
               zonas[i].no2,
               zonas[i].so2);
    }
}

void calcularPromedios(Zona zonas[]){
    for(int i=0;i<ZONAS;i++){
        float suma = 0;
        for(int d=0; d<DIAS; d++)
            suma += zonas[i].historico[d];

        printf("%s promedio 30 dias PM2.5: %.2f\n",
               zonas[i].nombre, suma/DIAS);
    }
}

void predecir(Zona zonas[]){
    for(int i=0;i<ZONAS;i++){
        float base = zonas[i].pm25*0.5 +
                     zonas[i].historico[DIAS-1]*0.3 +
                     zonas[i].historico[DIAS-2]*0.2;

        float factorClima = (1 + zonas[i].humedad/100.0)
                            - (zonas[i].viento/50.0);

        zonas[i].prediccion = roundf(base * factorClima * 100) / 100;

        printf("%s prediccion 24h: %.2f\n",
               zonas[i].nombre, zonas[i].prediccion);
    }
}

void alertas(Zona zonas[]){
    float LIM_PM = 25, LIM_NO2 = 40, LIM_SO2 = 20;

    for(int i=0;i<ZONAS;i++){
        if(zonas[i].prediccion > LIM_PM)
            printf("ALERTA PM2.5 en %s\n", zonas[i].nombre);
        if(zonas[i].no2 > LIM_NO2)
            printf("ALERTA NO2 en %s\n", zonas[i].nombre);
        if(zonas[i].so2 > LIM_SO2)
            printf("ALERTA SO2 en %s\n", zonas[i].nombre);
    }
}

void recomendaciones(Zona zonas[]){
    for(int i=0;i<ZONAS;i++){
        if(zonas[i].prediccion > 25){
            printf("\n%s:\n", zonas[i].nombre);
            printf("- Reducir trafico vehicular\n");
            printf("- Suspender actividades al aire libre\n");
            printf("- Promover transporte publico\n");
            printf("- Control industrial temporal\n");
        }
    }
}

void exportar(Zona zonas[]){
    FILE *f = fopen("reporte.txt","w");
    fprintf(f,"REPORTE DE CONTAMINACION\n\n");

    for(int i=0;i<ZONAS;i++){
        fprintf(f,"%s\nPM2.5: %.2f\nPrediccion: %.2f\n\n",
                zonas[i].nombre,
                zonas[i].pm25,
                zonas[i].prediccion);
    }

    fclose(f);
    printf("Reporte exportado\n");
}
