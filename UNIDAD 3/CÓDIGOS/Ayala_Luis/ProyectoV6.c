 // Sistema de Control de Volumen, Creatina y Progreso Multiusuario (ESPE)
// Integracion de Estructuras y Archivos (RF01 - RF08)
// CRUD en archivos: Create (Crear), Read (Leer), Update (Actualizar)
// Nota CRUD: Delete (Eliminar) no se incluye para conservar el historial intacto
// Autor: Luis Mateo Ayala Guala | NRC: 36466

// Librerias
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

// Constantes del sistema
#define CARPETA "GYM_CONTROL"
#define ARCHIVO_PERFILES "GYM_CONTROL/PERFILES_ATLETAS.txt"
#define ARCHIVO_TEMP "GYM_CONTROL/TEMP_PERFILES.txt"
#define ARCHIVO_SESIONES "GYM_CONTROL/HISTORIAL_SESIONES.txt"
#define LIMITE_SERIES 10
#define FACTOR_CREATINA 0.1f
#define FRECUENCIA_PESAJE 7

// Estructura 1: Datos biometricos y suplementacion de cada usuario (RF01)
typedef struct
{
    char id[10];
    char nombre[50];
    float pesoActual;
    float pesoAnterior;
    float dosisCreatina;
    int totalSesiones;
    int sesionesDesdePesaje;
} PerfilAtleta;

// Estructura 2: Registro de cada sesion de entrenamiento asociada a un usuario
typedef struct
{
    char idAtleta[10];
    int numSesion;
    char grupoMuscular[30];
    int numEjercicios;
    int totalSeries;
    int totalReps;
    int margenBasura;
    char estado[20];
    float pesoRegistrado;
    float dosisCreatina;
} SesionEntrenamiento;

// Prototipos de funciones
void limpiarBuffer(void);
void crearCarpeta(void);
void leerTextoValido(const char *mensaje, char destino[], int tam);
float ingresarFloatPositivo(const char *mensaje, float min, float max);
int ingresarEnteroRango(const char *mensaje, int min, int max);
void generarNuevoID(char nuevoID[]);
int cargarPrimerUsuario(PerfilAtleta *perfil);
int buscarUsuarioPorID(const char idBuscado[], PerfilAtleta *encontrado);
void agregarNuevoUsuarioArchivo(const PerfilAtleta *perfil);
void actualizarPerfil(const PerfilAtleta *perfil);
void registrarNuevoUsuario(PerfilAtleta *activo);
void cambiarUsuarioActivo(PerfilAtleta *activo);
void actualizarPesoYCreatina(PerfilAtleta *perfil, int esPeriodico);
int obtenerUltimaSesion(const char idAtleta[], SesionEntrenamiento *ultima);
void guardarSesion(const SesionEntrenamiento *sesion);
void mostrarProgresoFinal(const PerfilAtleta *perfil, const SesionEntrenamiento *actual,
                          int hayAnterior, const SesionEntrenamiento *anterior);
void registrarNuevaSesion(PerfilAtleta *perfil);
void verHistorialSesiones(const PerfilAtleta *perfil);

// Funcion principal
int main(void)
{
    PerfilAtleta atletaActivo = {0};
    int opcion = 0;

    crearCarpeta();

    // [CRUD - READ / CREATE]: Carga el primer usuario registrado o crea uno nuevo
    if (!cargarPrimerUsuario(&atletaActivo))
    {
        registrarNuevoUsuario(&atletaActivo);
    }

    do
    {
        system("cls");
        printf("       Bienvenido a nuestro programa estimado/a usuario\n");
        printf("           Programa realizado por el Grupo 2 \n");
        printf("                       NRC-36466        \n");
        printf("Integrado por: Ayala.L, Llumiquinga.A, Falcon.J, Sanguano.G\n");
        printf("==================================================================\n");
        printf("      CONTROL DE HIPERTROFIA, CREATINA Y PROGRESO (ESPE)\n");
        printf("------------------------------------------------------------------\n");
        printf("  Usuario activo : [%s] %s\n", atletaActivo.id, atletaActivo.nombre);
        printf("  Peso           : %.2f kg | Creatina diaria: %.2f g/dia\n",
               atletaActivo.pesoActual, atletaActivo.dosisCreatina);
        printf("  Sesiones       : %d totales (Faltan %d para proximo pesaje)\n",
               atletaActivo.totalSesiones,
               FRECUENCIA_PESAJE - atletaActivo.sesionesDesdePesaje);
        printf("==================================================================\n");
        printf("  1. Registrar nueva sesion de entrenamiento\n");
        printf("  2. Actualizar peso corporal y recalcular creatina\n");
        printf("  3. Ver historial de sesiones del usuario activo\n");
        printf("  4. Registrar nuevo usuario (Soporte multiusuario)\n");
        printf("  5. Cambiar de usuario / Ver usuarios registrados\n");
        printf("  6. Salir\n");
        printf("------------------------------------------------------------------\n");

        opcion = ingresarEnteroRango("Seleccione una opcion (1-6): ", 1, 6);

        switch (opcion)
        {
            case 1:
                // [CRUD - CREATE / UPDATE]: Crea una sesion y actualiza el usuario activo
                registrarNuevaSesion(&atletaActivo);
                break;
            case 2:
                // [CRUD - UPDATE]: Actualiza peso y dosis de creatina del usuario activo
                actualizarPesoYCreatina(&atletaActivo, 0);
                break;
            case 3:
                // [CRUD - READ]: Lee el historial de sesiones del usuario activo
                verHistorialSesiones(&atletaActivo);
                break;
            case 4:
                // [CRUD - CREATE]: Adiciona un nuevo usuario al archivo sin borrar los demas
                registrarNuevoUsuario(&atletaActivo);
                break;
            case 5:
                // [CRUD - READ]: Lista los usuarios guardados y permite seleccionar otro
                cambiarUsuarioActivo(&atletaActivo);
                break;
            case 6:
                printf("\nSaliendo del sistema. Datos guardados en '%s'.\n", CARPETA);
                break;
        }
    } while (opcion != 6);

    return 0;
}

// Limpia el buffer del teclado
void limpiarBuffer(void)
{
    int c = 0;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

// Crea la carpeta principal del proyecto si no existe (RF07)
void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

// Lee texto validando que no este vacio ni contenga '|'
void leerTextoValido(const char *mensaje, char destino[], int tam)
{
    char buffer[128];
    int valido = 0;
    size_t inicio = 0;
    size_t fin = 0;
    size_t len = 0;

    do
    {
        valido = 1;
        printf("%s", mensaje);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            valido = 0;
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        inicio = 0;
        while (buffer[inicio] != '\0' && isspace((unsigned char)buffer[inicio]))
        {
            inicio++;
        }

        fin = strlen(buffer);
        while (fin > inicio && isspace((unsigned char)buffer[fin - 1]))
        {
            fin--;
        }

        len = fin - inicio;
        if (len == 0 || len >= (size_t)tam)
        {
            printf("  [!] Error: Ingrese entre 1 y %d caracteres.\n", tam - 1);
            valido = 0;
            continue;
        }

        strncpy(destino, buffer + inicio, len);
        destino[len] = '\0';

        if (strchr(destino, '|') != NULL)
        {
            printf("  [!] Error: No se permite el caracter '|'.\n");
            valido = 0;
        }
    } while (!valido);
}

// Valida numeros decimales dentro de un rango
float ingresarFloatPositivo(const char *mensaje, float min, float max)
{
    float valor = 0.0f;
    int valido = 0;

    do
    {
        printf("%s", mensaje);
        valido = scanf("%f", &valor);
        limpiarBuffer();

        if (valido != 1 || valor < min || valor > max)
        {
            printf("  [!] Error: Ingrese un valor entre %.2f y %.2f.\n", min, max);
            valido = 0;
        }
    } while (!valido);

    return valor;
}

// Valida numeros enteros dentro de un rango
int ingresarEnteroRango(const char *mensaje, int min, int max)
{
    int valor = 0;
    int valido = 0;

    do
    {
        printf("%s", mensaje);
        valido = scanf("%d", &valor);
        limpiarBuffer();

        if (valido != 1 || valor < min || valor > max)
        {
            printf("  [!] Error: Ingrese un entero entre %d y %d.\n", min, max);
            valido = 0;
        }
    } while (!valido);

    return valor;
}

// [CRUD - READ]: Genera el siguiente ID correlativo (U00001, U00002, ...) leyendo el archivo
void generarNuevoID(char nuevoID[])
{
    FILE *archivo = fopen(ARCHIVO_PERFILES, "r");
    PerfilAtleta temp = {0};
    char linea[256];
    int maxID = 0;
    int actual = 0;

    if (archivo != NULL)
    {
        while (fgets(linea, sizeof(linea), archivo) != NULL)
        {
            if (sscanf(linea, "%9[^|]|%49[^|]|%f|%f|%f|%d|%d",
                       temp.id,
                       temp.nombre,
                       &temp.pesoActual,
                       &temp.pesoAnterior,
                       &temp.dosisCreatina,
                       &temp.totalSesiones,
                       &temp.sesionesDesdePesaje) == 7)
            {
                actual = atoi(temp.id + 1);
                if (actual > maxID)
                {
                    maxID = actual;
                }
            }
        }
        fclose(archivo);
    }

    sprintf(nuevoID, "U%05d", maxID + 1);
}

// [CRUD - READ]: Carga el primer usuario disponible al iniciar el programa
int cargarPrimerUsuario(PerfilAtleta *perfil)
{
    FILE *archivo = fopen(ARCHIVO_PERFILES, "r");
    char linea[256];

    if (archivo == NULL)
    {
        return 0;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%9[^|]|%49[^|]|%f|%f|%f|%d|%d",
                   perfil->id,
                   perfil->nombre,
                   &perfil->pesoActual,
                   &perfil->pesoAnterior,
                   &perfil->dosisCreatina,
                   &perfil->totalSesiones,
                   &perfil->sesionesDesdePesaje) == 7)
        {
            fclose(archivo);
            return 1;
        }
    }

    fclose(archivo);
    return 0;
}

// [CRUD - READ]: Busca un usuario especifico por su ID en el archivo de perfiles
int buscarUsuarioPorID(const char idBuscado[], PerfilAtleta *encontrado)
{
    FILE *archivo = fopen(ARCHIVO_PERFILES, "r");
    PerfilAtleta temp = {0};
    char linea[256];

    if (archivo == NULL)
    {
        return 0;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%9[^|]|%49[^|]|%f|%f|%f|%d|%d",
                   temp.id,
                   temp.nombre,
                   &temp.pesoActual,
                   &temp.pesoAnterior,
                   &temp.dosisCreatina,
                   &temp.totalSesiones,
                   &temp.sesionesDesdePesaje) == 7)
        {
            if (strcmp(temp.id, idBuscado) == 0)
            {
                *encontrado = temp;
                fclose(archivo);
                return 1;
            }
        }
    }

    fclose(archivo);
    return 0;
}

// [CRUD - CREATE]: Adiciona un nuevo usuario al final del archivo sin borrar los anteriores (RF08)
void agregarNuevoUsuarioArchivo(const PerfilAtleta *perfil)
{
    FILE *archivo = fopen(ARCHIVO_PERFILES, "a");

    if (archivo == NULL)
    {
        printf("  [!] Error: No se pudo registrar el usuario en '%s'.\n", ARCHIVO_PERFILES);
        return;
    }

    fprintf(archivo, "%s|%s|%.2f|%.2f|%.2f|%d|%d\n",
            perfil->id,
            perfil->nombre,
            perfil->pesoActual,
            perfil->pesoAnterior,
            perfil->dosisCreatina,
            perfil->totalSesiones,
            perfil->sesionesDesdePesaje);

    fclose(archivo);
}

// [CRUD - UPDATE]: Actualiza los datos de un usuario especifico dentro del archivo multiusuario
void actualizarPerfil(const PerfilAtleta *perfil)
{
    FILE *original = fopen(ARCHIVO_PERFILES, "r");
    FILE *temporal = fopen(ARCHIVO_TEMP, "w");
    PerfilAtleta temp = {0};
    char linea[256];

    if (original == NULL || temporal == NULL)
    {
        if (original != NULL) fclose(original);
        if (temporal != NULL) fclose(temporal);
        printf("  [!] Error: No se pudo actualizar el archivo de perfiles.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), original) != NULL)
    {
        if (sscanf(linea, "%9[^|]|%49[^|]|%f|%f|%f|%d|%d",
                   temp.id,
                   temp.nombre,
                   &temp.pesoActual,
                   &temp.pesoAnterior,
                   &temp.dosisCreatina,
                   &temp.totalSesiones,
                   &temp.sesionesDesdePesaje) == 7)
        {
            if (strcmp(temp.id, perfil->id) == 0)
            {
                fprintf(temporal, "%s|%s|%.2f|%.2f|%.2f|%d|%d\n",
                        perfil->id,
                        perfil->nombre,
                        perfil->pesoActual,
                        perfil->pesoAnterior,
                        perfil->dosisCreatina,
                        perfil->totalSesiones,
                        perfil->sesionesDesdePesaje);
            }
            else
            {
                fprintf(temporal, "%s|%s|%.2f|%.2f|%.2f|%d|%d\n",
                        temp.id,
                        temp.nombre,
                        temp.pesoActual,
                        temp.pesoAnterior,
                        temp.dosisCreatina,
                        temp.totalSesiones,
                        temp.sesionesDesdePesaje);
            }
        }
    }

    fclose(original);
    fclose(temporal);

    remove(ARCHIVO_PERFILES);
    rename(ARCHIVO_TEMP, ARCHIVO_PERFILES);
}

// [CRUD - CREATE]: Registra un nuevo usuario, lo guarda en disco y lo deja como activo
void registrarNuevoUsuario(PerfilAtleta *activo)
{
    PerfilAtleta nuevo = {0};

    system("cls");
    printf("==================================================================\n");
    printf("                REGISTRO DE NUEVO USUARIO (ATLETA)\n");
    printf("==================================================================\n");

    generarNuevoID(nuevo.id);
    printf("  ID asignado automaticamente : %s\n\n", nuevo.id);

    leerTextoValido("  Ingrese nombre completo     : ", nuevo.nombre, sizeof(nuevo.nombre));
    nuevo.pesoActual = ingresarFloatPositivo("  Ingrese peso corporal (kg)  : ", 20.0f, 300.0f);
    nuevo.pesoAnterior = nuevo.pesoActual;
    nuevo.dosisCreatina = nuevo.pesoActual * FACTOR_CREATINA;
    nuevo.totalSesiones = 0;
    nuevo.sesionesDesdePesaje = 0;

    // [CRUD - CREATE]: Guarda el nuevo usuario al final de PERFILES_ATLETAS.txt
    agregarNuevoUsuarioArchivo(&nuevo);
    *activo = nuevo;

    printf("\n  [OK] Usuario [%s] %s registrado y seleccionado.\n", activo->id, activo->nombre);
    printf("  [OK] Dosis diaria de creatina: %.2f g/dia\n", activo->dosisCreatina);
    printf("\n  Presione Enter para continuar...");
    getchar();
}

// [CRUD - READ]: Lista todos los usuarios registrados y permite cambiar el usuario activo
void cambiarUsuarioActivo(PerfilAtleta *activo)
{
    FILE *archivo = fopen(ARCHIVO_PERFILES, "r");
    PerfilAtleta temp = {0};
    PerfilAtleta seleccionado = {0};
    char linea[256];
    char idIngresado[20];
    int totalUsuarios = 0;

    system("cls");
    printf("================================================================================\n");
    printf("                     LISTA DE USUARIOS REGISTRADOS\n");
    printf("================================================================================\n");

    if (archivo == NULL)
    {
        printf("  No existen usuarios registrados.\n");
        printf("  Presione Enter para volver...");
        getchar();
        return;
    }

    printf("  ID     | Nombre Completo                | Peso     | Creatina | Sesiones\n");
    printf("--------------------------------------------------------------------------------\n");

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%9[^|]|%49[^|]|%f|%f|%f|%d|%d",
                   temp.id,
                   temp.nombre,
                   &temp.pesoActual,
                   &temp.pesoAnterior,
                   &temp.dosisCreatina,
                   &temp.totalSesiones,
                   &temp.sesionesDesdePesaje) == 7)
        {
            printf("  %-6s | %-30s | %6.2fkg | %5.2fg/d | %d\n",
                   temp.id,
                   temp.nombre,
                   temp.pesoActual,
                   temp.dosisCreatina,
                   temp.totalSesiones);
            totalUsuarios++;
        }
    }
    fclose(archivo);

    printf("================================================================================\n");
    printf("  Total de usuarios registrados en el sistema: %d\n", totalUsuarios);
    printf("--------------------------------------------------------------------------------\n");

    leerTextoValido("  Ingrese el ID del usuario a activar (Ej. U00001) o '0' para volver: ",
                    idIngresado, sizeof(idIngresado));

    if (strcmp(idIngresado, "0") == 0)
    {
        return;
    }

    idIngresado[0] = (char)toupper((unsigned char)idIngresado[0]);

    if (buscarUsuarioPorID(idIngresado, &seleccionado))
    {
        *activo = seleccionado;
        printf("\n  [OK] Usuario activo cambiado a: [%s] %s\n", activo->id, activo->nombre);
    }
    else
    {
        printf("\n  [!] No se encontro ningun usuario con el ID '%s'.\n", idIngresado);
    }

    printf("  Presione Enter para continuar...");
    getchar();
}

// [CRUD - UPDATE]: Actualiza el peso corporal (cada 7 sesiones o manual) y recalcula creatina
void actualizarPesoYCreatina(PerfilAtleta *perfil, int esPeriodico)
{
    float nuevoPeso = 0.0f;
    float diferencia = 0.0f;

    printf("\n------------------------------------------------------------------\n");
    if (esPeriodico)
    {
        printf("  CONTROL PERIODICO DE PESO (Cada %d sesiones)\n", FRECUENCIA_PESAJE);
    }
    else
    {
        printf("  ACTUALIZACION MANUAL DE PESO Y CREATINA - [%s]\n", perfil->id);
    }
    printf("------------------------------------------------------------------\n");
    printf("  Peso registrado anteriormente: %.2f kg\n", perfil->pesoActual);

    nuevoPeso = ingresarFloatPositivo("  Ingrese su peso actual (kg)  : ", 20.0f, 300.0f);

    perfil->pesoAnterior = perfil->pesoActual;
    perfil->pesoActual = nuevoPeso;
    perfil->dosisCreatina = perfil->pesoActual * FACTOR_CREATINA;
    perfil->sesionesDesdePesaje = 0;

    diferencia = perfil->pesoActual - perfil->pesoAnterior;

    // [CRUD - UPDATE]: Guarda los cambios del usuario en PERFILES_ATLETAS.txt
    actualizarPerfil(perfil);

    printf("\n  [OK] Peso actualizado: %.2f kg (%+.2f kg respecto al anterior)\n",
           perfil->pesoActual, diferencia);
    printf("  [OK] Nueva dosis diaria de creatina: %.2f g/dia\n",
           perfil->dosisCreatina);

    if (!esPeriodico)
    {
        printf("\n  Presione Enter para volver al menu...");
        getchar();
    }
}

// [CRUD - READ]: Lee la ultima sesion del usuario activo para comparar progreso
int obtenerUltimaSesion(const char idAtleta[], SesionEntrenamiento *ultima)
{
    FILE *archivo = fopen(ARCHIVO_SESIONES, "r");
    SesionEntrenamiento temp = {0};
    char linea[256];
    int encontrada = 0;

    if (archivo == NULL)
    {
        return 0;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%9[^|]|%d|%29[^|]|%d|%d|%d|%d|%19[^|]|%f|%f",
                   temp.idAtleta,
                   &temp.numSesion,
                   temp.grupoMuscular,
                   &temp.numEjercicios,
                   &temp.totalSeries,
                   &temp.totalReps,
                   &temp.margenBasura,
                   temp.estado,
                   &temp.pesoRegistrado,
                   &temp.dosisCreatina) == 10)
        {
            if (strcmp(temp.idAtleta, idAtleta) == 0)
            {
                *ultima = temp;
                encontrada = 1;
            }
        }
    }

    fclose(archivo);
    return encontrada;
}

// [CRUD - CREATE]: Guarda la sesion al final del archivo sin borrar el historial (modo "a")
void guardarSesion(const SesionEntrenamiento *sesion)
{
    FILE *archivo = fopen(ARCHIVO_SESIONES, "a");

    if (archivo == NULL)
    {
        printf("  [!] Error: No se pudo guardar la sesion en '%s'.\n", ARCHIVO_SESIONES);
        return;
    }

    fprintf(archivo, "%s|%d|%s|%d|%d|%d|%d|%s|%.2f|%.2f\n",
            sesion->idAtleta,
            sesion->numSesion,
            sesion->grupoMuscular,
            sesion->numEjercicios,
            sesion->totalSeries,
            sesion->totalReps,
            sesion->margenBasura,
            sesion->estado,
            sesion->pesoRegistrado,
            sesion->dosisCreatina);

    fclose(archivo);
}

// Muestra el resumen de progreso al finalizar la sesion
void mostrarProgresoFinal(const PerfilAtleta *perfil, const SesionEntrenamiento *actual,
                          int hayAnterior, const SesionEntrenamiento *anterior)
{
    float diffPeso = perfil->pesoActual - perfil->pesoAnterior;

    printf("\n==================================================================\n");
    printf("       REPORTE DE PROGRESO - [%s] %s (SESION #%d)\n",
           perfil->id, perfil->nombre, actual->numSesion);
    printf("==================================================================\n");
    printf("  Grupo muscular      : %s\n", actual->grupoMuscular);
    printf("  Ejercicios          : %d\n", actual->numEjercicios);
    printf("  Series efectivas    : %d / %d recomendadas\n", actual->totalSeries, LIMITE_SERIES);
    printf("  Repeticiones totales: %d reps acumuladas\n", actual->totalReps);
    printf("  Estado de volumen   : %s\n", actual->estado);

    if (actual->margenBasura > 0)
    {
        printf("  Margen de seguridad : Estuviste a %d serie(s) del volumen basura.\n",
               actual->margenBasura);
    }
    else if (actual->margenBasura == 0)
    {
        printf("  Margen de seguridad : Estuviste a 0 series (Limite optimo exacto).\n");
    }
    else
    {
        printf("  Exceso detectado    : Te pasaste por %d serie(s) de volumen basura.\n",
               -actual->margenBasura);
    }

    printf("------------------------------------------------------------------\n");
    printf("  Peso actual         : %.2f kg (Cambio ultimo pesaje: %+.2f kg)\n",
           perfil->pesoActual, diffPeso);
    printf("  Creatina recomendada: %.2f g/dia (0.1 g/kg)\n", perfil->dosisCreatina);

    if (hayAnterior)
    {
        printf("------------------------------------------------------------------\n");
        printf("  COMPARATIVA VS. SESION ANTERIOR (#%d - %s)\n",
               anterior->numSesion, anterior->grupoMuscular);
        printf("  Variacion series    : %+d series (%d -> %d)\n",
               actual->totalSeries - anterior->totalSeries,
               anterior->totalSeries, actual->totalSeries);
        printf("  Variacion reps      : %+d reps (%d -> %d)\n",
               actual->totalReps - anterior->totalReps,
               anterior->totalReps, actual->totalReps);
    }
    printf("==================================================================\n");
}

// [CRUD - CREATE & UPDATE]: Flujo de registro de sesion y actualizacion del usuario activo
void registrarNuevaSesion(PerfilAtleta *perfil)
{
    SesionEntrenamiento actual = {0};
    SesionEntrenamiento anterior = {0};
    int hayAnterior = 0;
    int series = 0;
    int repsEjercicio = 0;

    if (perfil->sesionesDesdePesaje >= FRECUENCIA_PESAJE)
    {
        actualizarPesoYCreatina(perfil, 1);
    }

    // [CRUD - READ]: Obtiene la ultima sesion de este usuario para compararla al final
    hayAnterior = obtenerUltimaSesion(perfil->id, &anterior);

    printf("\n==================================================================\n");
    printf("        REGISTRO DE SESION #%d - [%s] %s\n",
           perfil->totalSesiones + 1, perfil->id, perfil->nombre);
    printf("==================================================================\n");
    printf("  Recordatorio creatina hoy: %.2f g (Peso: %.2f kg)\n\n",
           perfil->dosisCreatina, perfil->pesoActual);

    leerTextoValido("Grupo muscular trabajado (Ej. Pecho, Espalda): ",
                    actual.grupoMuscular, sizeof(actual.grupoMuscular));

    printf("\nIngrese las series efectivas por ejercicio (0 para terminar)\n");
    printf("------------------------------------------------------------------\n");

    while (1)
    {
        printf("Ejercicio #%d - Series efectivas (0 = fin): ", actual.numEjercicios + 1);
        series = ingresarEnteroRango("", 0, 50);

        if (series == 0)
        {
            break;
        }

        repsEjercicio = ingresarEnteroRango("  > Repeticiones totales en este ejercicio : ", 1, 500);

        actual.numEjercicios++;
        actual.totalSeries += series;
        actual.totalReps += repsEjercicio;

        if (actual.totalSeries < LIMITE_SERIES)
        {
            printf("  [OK] Acumulado: %d/%d series (Faltan %d para volumen basura).\n\n",
                   actual.totalSeries, LIMITE_SERIES, LIMITE_SERIES - actual.totalSeries);
        }
        else if (actual.totalSeries == LIMITE_SERIES)
        {
            printf("  [!] TOPE ALCANZADO: %d/%d series (0 series de margen).\n\n",
                   actual.totalSeries, LIMITE_SERIES);
        }
        else
        {
            printf("  [!] ALERTA VOLUMEN BASURA: %d/%d series (+%d series basura).\n\n",
                   actual.totalSeries, LIMITE_SERIES, actual.totalSeries - LIMITE_SERIES);
        }
    }

    if (actual.numEjercicios == 0)
    {
        printf("\n  [!] No se registraron ejercicios. Sesion cancelada.\n");
        printf("  Presione Enter para volver...");
        getchar();
        return;
    }

    perfil->totalSesiones++;
    perfil->sesionesDesdePesaje++;

    strcpy(actual.idAtleta, perfil->id);
    actual.numSesion = perfil->totalSesiones;
    actual.margenBasura = LIMITE_SERIES - actual.totalSeries;
    actual.pesoRegistrado = perfil->pesoActual;
    actual.dosisCreatina = perfil->dosisCreatina;

    if (actual.margenBasura > 0)
    {
        strcpy(actual.estado, "OPTIMO");
    }
    else if (actual.margenBasura == 0)
    {
        strcpy(actual.estado, "LIMITE EXACTO");
    }
    else
    {
        strcpy(actual.estado, "EXCEDIDO");
    }

    // [CRUD - CREATE]: Adiciona la sesion al historial general
    guardarSesion(&actual);
    // [CRUD - UPDATE]: Actualiza las estadisticas del usuario en PERFILES_ATLETAS.txt
    actualizarPerfil(perfil);
    mostrarProgresoFinal(perfil, &actual, hayAnterior, &anterior);

    printf("\n  [OK] Sesion guardada en '%s'.\n", ARCHIVO_SESIONES);
    printf("  Presione Enter para continuar...");
    getchar();
}

// [CRUD - READ]: Muestra las sesiones historicas pertenecientes al usuario activo
void verHistorialSesiones(const PerfilAtleta *perfil)
{
    FILE *archivo = fopen(ARCHIVO_SESIONES, "r");
    SesionEntrenamiento s = {0};
    char linea[256];
    int contador = 0;

    system("cls");
    printf("================================================================================\n");
    printf("  HISTORIAL DE SESIONES - [%s] %s (Creatina: %.2f g/dia)\n",
           perfil->id, perfil->nombre, perfil->dosisCreatina);
    printf("================================================================================\n");

    if (archivo == NULL)
    {
        printf("  Aun no existen sesiones registradas.\n");
    }
    else
    {
        printf("  #  | Grupo         | Ej | Series | Reps | Margen Basura | Estado        | Peso\n");
        printf("--------------------------------------------------------------------------------\n");

        while (fgets(linea, sizeof(linea), archivo) != NULL)
        {
            if (sscanf(linea, "%9[^|]|%d|%29[^|]|%d|%d|%d|%d|%19[^|]|%f|%f",
                       s.idAtleta,
                       &s.numSesion,
                       s.grupoMuscular,
                       &s.numEjercicios,
                       &s.totalSeries,
                       &s.totalReps,
                       &s.margenBasura,
                       s.estado,
                       &s.pesoRegistrado,
                       &s.dosisCreatina) == 10)
            {
                if (strcmp(s.idAtleta, perfil->id) == 0)
                {
                    printf("  %-2d | %-13s | %-2d | %-6d | %-4d | %+4d series   | %-13s | %.1fkg\n",
                           s.numSesion,
                           s.grupoMuscular,
                           s.numEjercicios,
                           s.totalSeries,
                           s.totalReps,
                           s.margenBasura,
                           s.estado,
                           s.pesoRegistrado);
                    contador++;
                }
            }
        }
        fclose(archivo);

        if (contador == 0)
        {
            printf("  Este usuario aun no tiene sesiones registradas.\n");
        }
    }

    printf("================================================================================\n");
    printf("  Nota: Margen positivo = series antes del volumen basura; negativo = exceso.\n");
    printf("\n  Presione Enter para volver al menu...");
    getchar();
}  //FIN
