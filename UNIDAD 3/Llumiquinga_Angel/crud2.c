//revisado INg Ruiz J
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

// Constantes fijas para la carpeta y el archivo .txt
#define CARPETA "estudiante"
#define ARCHIVO "estudiante/estudiante.txt"
#define ARCHIVO_TEMP "estudiante/temp.txt"

// RF01: Declaracion de la estructura Estudiante
typedef struct {
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

// Prototipos de funciones
void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);

void ingresarEstudiante(void);
void listarEstudiantes(void);
void modificarEstudiante(void);
void eliminarEstudiante(void);

int main() {
    int opcion;

    // Se crea la carpeta "estudiante" al iniciar el programa
    crearCarpeta();

    do {
        printf("\n========================================\n");
        printf("     MENU - REGISTRO ESTUDIANTE ESPE\n");
        printf("========================================\n");
        printf("1. Ingresar\n");
        printf("2. Listar\n");
        printf("3. Modificar\n");
        printf("4. Eliminar\n");
        printf("5. Salir\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        limpiarBuffer();

        switch (opcion) {
            case 1:
                ingresarEstudiante();
                break;
            case 2:
                listarEstudiantes();
                break;
            case 3:
                modificarEstudiante();
                break;
            case 4:
                eliminarEstudiante();
                break;
            case 5:
                printf("\nSaliendo del programa...\n");
                break;
            default:
                printf("\nERROR: Opcion no valida. Intente de nuevo.\n");
                break;
        }
    } while (opcion != 5);

    return 0;
}

// Crea la carpeta "estudiante" en el directorio del proyecto
void crearCarpeta(void) {
    _mkdir(CARPETA);
}

// Limpia los caracteres sobrantes del bufer de entrada
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Valida longitud 9, inicio con 'L' o 'l' y 8 digitos
int validarID(char id[]) {
    int i;
    if (strlen(id) != 9)
        return 0;
    if (id[0] != 'L' && id[0] != 'l')
        return 0;
    for (i = 1; i < 9; i++) {
        if (!isdigit(id[i]))
            return 0;
    }
    id[0] = 'L';
    return 1;
}

// Valida que exista usuario antes del dominio y termine en @espe.edu.ec
int validarCorreo(char correo[]) {
    char dominio[] = "@espe.edu.ec";
    int lc = strlen(correo);
    int ld = strlen(dominio);
    if (lc <= ld)
        return 0;
    return strcmp(correo + lc - ld, dominio) == 0;
}

// Lee cada nota y valida que este en el rango [0, 20]
float ingresarNota(char mensaje[]) {
    float nota;
    do {
        printf("%s", mensaje);
        scanf("%f", &nota);
        limpiarBuffer();
        if (nota < 0 || nota > 20)
            printf("ERROR: La nota debe estar entre 0 y 20.\n");
    } while (nota < 0 || nota > 20);
    return nota;
}

// Calcula el promedio y asigna APROBADO o NO APROBADO (umbral 14)
void calcularPromedio(Estudiante *e) {
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;
    if (e->promedio >= 14)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

// 1. INGRESAR
void ingresarEstudiante(void) {
    FILE *archivo;
    Estudiante e;

    printf("\n--- INGRESAR ESTUDIANTE ---\n");
    do {
        printf("Ingrese ID (Ej. L00007077): ");
        scanf("%s", e.id);
        limpiarBuffer();
        if (!validarID(e.id))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarID(e.id));

    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';

    do {
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")] = '\0';
        if (!validarCorreo(e.correo))
            printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
    } while (!validarCorreo(e.correo));

    e.notaP1 = ingresarNota("Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("Ingrese Nota P3: ");

    calcularPromedio(&e);
    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);

    crearCarpeta();
    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL) {
        printf("ERROR: No se pudo abrir el archivo %s.\n", ARCHIVO);
        return;
    }

    fprintf(archivo, "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e.id, e.apellidos, e.nombres, e.correo,
            e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);

    fclose(archivo);
    printf("Registro guardado correctamente en: %s\n", ARCHIVO);
}

// 2. LISTAR
void listarEstudiantes(void) {
    FILE *archivo;
    char linea[300];
    int contador = 0;

    printf("\n--- LISTA DE ESTUDIANTES (%s) ---\n", ARCHIVO);
    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("Aun no existen registros guardados.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        printf("%s", linea);
        contador++;
    }

    fclose(archivo);

    if (contador == 0) {
        printf("El archivo esta vacio.\n");
    }
}

// 3. MODIFICAR (por ID)
void modificarEstudiante(void) {
    FILE *archivo, *temp;
    char idBuscar[10];
    char linea[300];
    int encontrado = 0;
    Estudiante e;

    printf("\n--- MODIFICAR REGISTRO ---\n");
    do {
        printf("Ingrese el ID del estudiante a modificar: ");
        scanf("%s", idBuscar);
        limpiarBuffer();
        if (!validarID(idBuscar))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarID(idBuscar));

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de registros.\n");
        return;
    }

    temp = fopen(ARCHIVO_TEMP, "w");
    if (temp == NULL) {
        fclose(archivo);
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (strncmp(linea, idBuscar, 9) == 0) {
            encontrado = 1;
            strcpy(e.id, idBuscar);

            printf("Registro encontrado. Ingrese los nuevos datos:\n");
            printf("Nuevos apellidos: ");
            fgets(e.apellidos, sizeof(e.apellidos), stdin);
            e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

            printf("Nuevos nombres: ");
            fgets(e.nombres, sizeof(e.nombres), stdin);
            e.nombres[strcspn(e.nombres, "\n")] = '\0';

            do {
                printf("Nuevo correo institucional: ");
                fgets(e.correo, sizeof(e.correo), stdin);
                e.correo[strcspn(e.correo, "\n")] = '\0';
                if (!validarCorreo(e.correo))
                    printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
            } while (!validarCorreo(e.correo));

            e.notaP1 = ingresarNota("Nueva Nota P1: ");
            e.notaP2 = ingresarNota("Nueva Nota P2: ");
            e.notaP3 = ingresarNota("Nueva Nota P3: ");
            calcularPromedio(&e);

            fprintf(temp, "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                    e.id, e.apellidos, e.nombres, e.correo,
                    e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
        } else {
            fprintf(temp, "%s", linea);
        }
    }

    fclose(archivo);
    fclose(temp);

    if (encontrado) {
        remove(ARCHIVO);
        rename(ARCHIVO_TEMP, ARCHIVO);
        printf("Registro modificado correctamente.\n");
    } else {
        remove(ARCHIVO_TEMP);
        printf("No se encontro un estudiante con el ID %s.\n", idBuscar);
    }
}

// 4. ELIMINAR (por ID)
void eliminarEstudiante(void) {
    FILE *archivo, *temp;
    char idBuscar[10];
    char linea[300];
    int encontrado = 0;

    printf("\n--- ELIMINAR REGISTRO ---\n");
    do {
        printf("Ingrese el ID del estudiante a eliminar: ");
        scanf("%s", idBuscar);
        limpiarBuffer();
        if (!validarID(idBuscar))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarID(idBuscar));

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de registros.\n");
        return;
    }

    temp = fopen(ARCHIVO_TEMP, "w");
    if (temp == NULL) {
        fclose(archivo);
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (strncmp(linea, idBuscar, 9) == 0) {
            encontrado = 1; // Se omite esta linea para eliminarla
        } else {
            fprintf(temp, "%s", linea);
        }
    }

    fclose(archivo);
    fclose(temp);

    if (encontrado) {
        remove(ARCHIVO);
        rename(ARCHIVO_TEMP, ARCHIVO);
        printf("Registro eliminado correctamente.\n");
    } else {
        remove(ARCHIVO_TEMP);
        printf("No se encontro un estudiante con el ID %s.\n", idBuscar);
    }
}
