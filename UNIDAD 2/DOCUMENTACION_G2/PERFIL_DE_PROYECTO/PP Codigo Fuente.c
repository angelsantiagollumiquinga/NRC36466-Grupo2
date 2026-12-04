#include <stdio.h>

int main() {
    // Bloque 1: Declaracion de variables
    float peso, dosisCreatina;
    int seriesIngresadas, totalSeries = 0, seriesExcedentes = 0;
    const int LIMITE_SERIES = 10;

    printf("====================================================\n");
    printf("   ASISTENTE DE CONTROL DE ENTRENAMIENTO Y CREATINA \n");
    printf("====================================================\n\n");

    // Bloque 2: Validacion biometrica del peso corporal (mayor a 0 kg)
    do {
        printf("Ingrese su peso corporal en kg (mayor a 0): ");
        scanf("%f", &peso);

        if (peso <= 0) {
            printf("[ERROR] El peso debe ser un valor positivo mayor a 0 kg.\n\n");
        }
    } while (peso <= 0);

    // Bloque 3: Calculo de dosis diaria recomendada de creatina (0.1 g por kg)
    dosisCreatina = peso * 0.1;
    printf("\n-> Dosis diaria recomendada de creatina: %.2f gramos.\n", dosisCreatina);
    printf("   (Recuerde no exceder esta dosis diaria).\n\n");

    // Bloque 4: Registro repetitivo de series controlado por centinela (0)
    printf("--- REGISTRO DE SERIES EFECTIVAS (Grupo Muscular) ---\n");
    printf("Limite seguro por sesion: %d series efectivas.\n", LIMITE_SERIES);
    printf("Ingrese las series realizadas (ingrese 0 para finalizar):\n\n");

    while (1) {
        printf("Numero de series a registrar (0 para terminar): ");
        scanf("%d", &seriesIngresadas);

        // Condicion de salida
        if (seriesIngresadas == 0) {
            break;
        }

        // Validacion de series negativas
        if (seriesIngresadas < 0) {
            printf("[AVISO] No puede ingresar series negativas. Intente de nuevo.\n\n");
            continue;
        }

        // Acumular series efectivas
        totalSeries += seriesIngresadas;
        printf("   Series acumuladas en la sesion: %d / %d\n", totalSeries, LIMITE_SERIES);

        // Bloque 5: Control de umbral maximo y alerta de volumen basura
        if (totalSeries > LIMITE_SERIES) {
            seriesExcedentes = totalSeries - LIMITE_SERIES;
            printf("   [ALERTA PREVENTIVA] Has superado el limite de %d series efectivas!\n", LIMITE_SERIES);
            printf("   Estas cayendo en VOLUMEN BASURA. Series excedentes: %d\n", seriesExcedentes);
        } else if (totalSeries == LIMITE_SERIES) {
            printf("   [OPTIMO] Has alcanzado el limite exacto de 10 series efectivas.\n");
        }
        printf("\n");
    }

    // Bloque 6: Resumen final de la sesion
    printf("====================================================\n");
    printf("RESUMEN DE LA SESION:\n");
    printf("- Peso registrado: %.2f kg\n", peso);
    printf("- Creatina diaria recomendada: %.2f g\n", dosisCreatina);
    printf("- Total de series realizadas: %d\n", totalSeries);

    if (totalSeries > LIMITE_SERIES) {
        printf("- Estado: SOBREENTRENAMIENTO (%d series de volumen basura)\n", totalSeries - LIMITE_SERIES);
    } else {
        printf("- Estado: ENTRENAMIENTO SEGURO Y EFECTIVO\n");
    }
    printf("====================================================\n");

    return 0;
}
