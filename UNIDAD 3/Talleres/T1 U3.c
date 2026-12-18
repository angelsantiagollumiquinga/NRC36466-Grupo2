#include <stdio.h>
#include <string.h>

#define N 10

struct duracion {
    int horas, min;
};

struct vuelo {
    struct duracion dur;
    int directo;
};

struct conexiones {
    struct vuelo v[N][N];
    char aeropuerto[N][4];
};

void lista_conexiones(struct conexiones *conec, int aer1, int aer2) {
    int k;
    int horas_total, min_total;
    int opcion = 0;
    int eleccion;

    char rutas[N + 1][20];
    int horas_op[N + 1];
    int min_op[N + 1];

    printf("\n--- VUELOS DISPONIBLES DE %s A %s ---\n",
           conec->aeropuerto[aer1], conec->aeropuerto[aer2]);

    // RF-04: Búsqueda de vuelos directos
    if (conec->v[aer1][aer2].directo == 1) {
        opcion++;
        sprintf(rutas[opcion], "%s - %s", conec->aeropuerto[aer1], conec->aeropuerto[aer2]);
        horas_op[opcion] = conec->v[aer1][aer2].dur.horas;
        min_op[opcion] = conec->v[aer1][aer2].dur.min;

        printf("[%d] %s %dh %d min (Directo)\n",
               opcion, rutas[opcion], horas_op[opcion], min_op[opcion]);
    }

    // RF-05: Búsqueda de vuelos con una escala
    for (k = 0; k < N; k++) {
        if (k != aer1 && k != aer2) {
            if (conec->v[aer1][k].directo == 1 && conec->v[k][aer2].directo == 1) {
                min_total = conec->v[aer1][k].dur.min + conec->v[k][aer2].dur.min;
                horas_total = conec->v[aer1][k].dur.horas + conec->v[k][aer2].dur.horas + (min_total / 60);
                min_total = min_total % 60;

                opcion++;
                sprintf(rutas[opcion], "%s-%s-%s",
                        conec->aeropuerto[aer1],
                        conec->aeropuerto[k],
                        conec->aeropuerto[aer2]);
                horas_op[opcion] = horas_total;
                min_op[opcion] = min_total;

                printf("[%d] %s %dh %d min (1 escala)\n",
                       opcion, rutas[opcion], horas_op[opcion], min_op[opcion]);
            }
        }
    }

    // RF-06: Manejo de rutas sin disponibilidad
    if (opcion == 0) {
        printf("No hay vuelos directos ni con una escala para esta ruta.\n");
        return;
    }

    // RF-07: Selección y confirmación del vuelo
    printf("[0] Cancelar y volver\n");
    do {
        printf("\nSeleccione el numero de vuelo que desea reservar: ");
        scanf("%d", &eleccion);
    } while (eleccion < 0 || eleccion > opcion);

    if (eleccion == 0) {
        printf("Reserva cancelada.\n");
    } else {
        printf("\n=== BOLETO CONFIRMADO ===\n");
        printf("Ruta seleccionada : %s\n", rutas[eleccion]);
        printf("Duracion total    : %dh %d min\n", horas_op[eleccion], min_op[eleccion]);
        printf("=========================\n");
    }
}

int main() {
    struct conexiones conec = {0};
    int total_aeropuertos = 5;
    int i, aer1, aer2, repetir;

    strcpy(conec.aeropuerto[0], "MAD");
    strcpy(conec.aeropuerto[1], "AGP");
    strcpy(conec.aeropuerto[2], "SVQ");
    strcpy(conec.aeropuerto[3], "BCN");
    strcpy(conec.aeropuerto[4], "VLC");

    conec.v[0][2].directo = 1;
    conec.v[0][2].dur.horas = 1;
    conec.v[0][2].dur.min = 10;

    conec.v[0][1].directo = 1;
    conec.v[0][1].dur.horas = 1;
    conec.v[0][1].dur.min = 45;

    conec.v[1][2].directo = 1;
    conec.v[1][2].dur.horas = 2;
    conec.v[1][2].dur.min = 0;

    conec.v[0][3].directo = 1;
    conec.v[0][3].dur.horas = 1;
    conec.v[0][3].dur.min = 20;

    conec.v[3][2].directo = 1;
    conec.v[3][2].dur.horas = 1;
    conec.v[3][2].dur.min = 35;

    conec.v[3][4].directo = 1;
    conec.v[3][4].dur.horas = 0;
    conec.v[3][4].dur.min = 55;

    // RF-08: Repetición de búsquedas (inicio del ciclo)
    do {
        printf("\n====================================\n");
        printf("   SISTEMA DE RESERVA DE VUELOS\n");
        printf("====================================\n");

        // RF-01: Visualización de aeropuertos
        for (i = 0; i < total_aeropuertos; i++) {
            printf("  %d) %s\n", i, conec.aeropuerto[i]);
        }

        // RF-02: Selección y validación de origen
        do {
            printf("\nElija el numero del aeropuerto de ORIGEN (0-%d): ", total_aeropuertos - 1);
            scanf("%d", &aer1);
        } while (aer1 < 0 || aer1 >= total_aeropuertos);

        // RF-03: Selección y validación de destino
        do {
            printf("Elija el numero del aeropuerto de DESTINO (0-%d): ", total_aeropuertos - 1);
            scanf("%d", &aer2);
            if (aer2 == aer1) {
                printf("El destino no puede ser igual al origen.\n");
            }
        } while (aer2 < 0 || aer2 >= total_aeropuertos || aer2 == aer1);

        lista_conexiones(&conec, aer1, aer2);

        // RF-08: Repetición de búsquedas (confirmación para continuar o salir)
        printf("\nDesea buscar otro vuelo? (1 = Si, 0 = No): ");
        scanf("%d", &repetir);
    } while (repetir == 1);

    printf("\nGracias por usar el sistema de vuelos.\n");
    return 0;
}
