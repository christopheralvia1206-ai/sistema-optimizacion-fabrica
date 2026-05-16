//UNIVERSIDAD DE LAS AMÉRICAS
//PROGRAMACION I - PROGRESO 2
//SISTEMA DE OPTIMIZACION DE FABRICA  
/* INTEGRANTES: Martina Porras
                Keira Anaguano
                Christopher Alvia
                
    FECHA:15-05-2026    */
    

#include <stdio.h>
#include <string.h>
#include <strings.h> // Necesario para strcasecmp

#define MAX_PRODUCTOS 5

// 1. Función de Búsqueda
int buscarProducto(char (*nombres)[50], int cantidad_actual, char *nombre_buscar) {
    for (int i = 0; i < cantidad_actual; i++) {
        if (strcasecmp(*(nombres + i), nombre_buscar) == 0) {
            return i; 
        }
    }
    return -1; 
}

// 2. Función para Ingresar Producto (recibe cantidad_actual como puntero para poder modificarla)
void ingresarProducto(char (*nombres)[50], int *demandas, float *tiempos_fab, int *recursos_req, int *cantidad_actual) {
    if (*cantidad_actual < MAX_PRODUCTOS) {
        printf("Ingrese nombre del producto: ");
        scanf("%s", *(nombres + *cantidad_actual));
        printf("Ingrese cantidad demandada: ");
        scanf("%d", (demandas + *cantidad_actual));
        printf("Ingrese tiempo de fabricacion por unidad: ");
        scanf("%f", (tiempos_fab + *cantidad_actual));
        printf("Ingrese recursos requeridos por unidad: ");
        scanf("%d", (recursos_req + *cantidad_actual));
        
        (*cantidad_actual)++; // Incrementamos el valor en esa dirección de memoria
        printf("Producto ingresado exitosamente.\n");
    } else {
        printf("Limite de %d productos alcanzado.\n", MAX_PRODUCTOS);
    }
}

// 3. Función para Editar Producto
void editarProducto(char (*nombres)[50], int *demandas, float *tiempos_fab, int *recursos_req, int cantidad_actual) {
    char nombre_temp[50];
    printf("Ingrese el nombre del producto a editar: ");
    scanf("%s", nombre_temp);
    
    int idx_editar = buscarProducto(nombres, cantidad_actual, nombre_temp);
    if (idx_editar != -1) {
        printf("Producto encontrado. Ingrese nuevos datos:\n");
        printf("Nuevo nombre: ");
        scanf("%s", *(nombres + idx_editar));
        printf("Nueva demanda: ");
        scanf("%d", (demandas + idx_editar));
        printf("Nuevo tiempo: ");
        scanf("%f", (tiempos_fab + idx_editar));
        printf("Nuevos recursos: ");
        scanf("%d", (recursos_req + idx_editar));
        printf("Producto actualizado.\n");
    } else {
        printf("Producto no encontrado.\n");
    }
}

// 4. Función para Eliminar Producto
void eliminarProducto(char (*nombres)[50], int *demandas, float *tiempos_fab, int *recursos_req, int *cantidad_actual) {
    char nombre_temp[50];
    printf("Ingrese el nombre del producto a eliminar: ");
    scanf("%s", nombre_temp);
    
    int idx_eliminar = buscarProducto(nombres, *cantidad_actual, nombre_temp);
    if (idx_eliminar != -1) {
        for (int i = idx_eliminar; i < (*cantidad_actual) - 1; i++) {
            strcpy(*(nombres + i), *(nombres + i + 1));
            *(demandas + i) = *(demandas + i + 1);
            *(tiempos_fab + i) = *(tiempos_fab + i + 1);
            *(recursos_req + i) = *(recursos_req + i + 1);
        }
        (*cantidad_actual)--;
        printf("Producto eliminado.\n");
    } else {
        printf("Producto no encontrado.\n");
    }
}

// 5. Función para el Dashboard Analítico
void mostrarDashboard(char (*nombres)[50], int *demandas, float *tiempos_fab, int *recursos_req, int cantidad_actual, float tiempo_disponible, int recursos_disponibles) {
    if (cantidad_actual == 0) {
        printf("No hay productos registrados en el sistema.\n");
        return; // Salimos de la función temprano si no hay datos
    } 

    float tiempo_total = 0;
    int recursos_totales = 0;
    
    float max_tiempo_consumido = -1;
    int max_recursos_consumidos = -1;
    int idx_cuello_tiempo = -1;
    int idx_cuello_recursos = -1;

    for (int i = 0; i < cantidad_actual; i++) {
        float tiempo_prod_actual = (*(demandas + i) * *(tiempos_fab + i));
        int recursos_prod_actual = (*(demandas + i) * *(recursos_req + i));
        
        tiempo_total += tiempo_prod_actual;
        recursos_totales += recursos_prod_actual;

        if (tiempo_prod_actual > max_tiempo_consumido) {
            max_tiempo_consumido = tiempo_prod_actual;
            idx_cuello_tiempo = i;
        }
        
        if (recursos_prod_actual > max_recursos_consumidos) {
            max_recursos_consumidos = recursos_prod_actual;
            idx_cuello_recursos = i;
        }
    }

    float pct_tiempo = (tiempo_total / tiempo_disponible) * 100.0;
    float pct_recursos = ((float)recursos_totales / recursos_disponibles) * 100.0;

    printf("\n==========================================\n");
    printf("           DASHBOARD DE CAPACIDADES\n");
    printf("==========================================\n");
    printf("UTILIZACION DE TIEMPO:   %.2f / %.2f (%.1f%%)\n", tiempo_total, tiempo_disponible, pct_tiempo);
    printf("UTILIZACION DE RECURSOS: %d / %d (%.1f%%)\n", recursos_totales, recursos_disponibles, pct_recursos);
    
    int factible = (tiempo_total <= tiempo_disponible && recursos_totales <= recursos_disponibles);

    printf("\n--- ESTADO DE PRODUCCION ---\n");
    if (factible) {
        printf("RESULTADO: Factible . La fabrica cuenta con la capacidad requerida.\n");
    } else {
        printf("RESULTADO: Inviable . La produccion excede las capacidades actuales.\n");
    }

    printf("\n--- ANALISIS DE CUELLOS DE BOTELLA ---\n");
    if (idx_cuello_tiempo != -1) {
        printf("-> Mayor consumidor de TIEMPO:   Producto '%s' (%.2f hrs, %.1f%% del req. total).\n", 
            *(nombres + idx_cuello_tiempo), max_tiempo_consumido, (max_tiempo_consumido / tiempo_total) * 100.0);
    }
    if (idx_cuello_recursos != -1) {
        printf("-> Mayor consumidor de RECURSOS: Producto '%s' (%d unds, %.1f%% del req. total).\n", 
            *(nombres + idx_cuello_recursos), max_recursos_consumidos, ((float)max_recursos_consumidos / recursos_totales) * 100.0);
    }

    if (!factible) {
        printf("\n*** RECOMENDACION DEL SISTEMA ***\n");
        if (tiempo_total > tiempo_disponible) {
            printf("- OPTIMIZACION DE TIEMPO: Se sugiere reducir la demanda del producto '%s' o mejorar su linea de ensamblaje.\n", *(nombres + idx_cuello_tiempo));
        }
        if (recursos_totales > recursos_disponibles) {
            printf("- OPTIMIZACION DE RECURSOS: Se sugiere renegociar inventario o limitar la fabricacion del producto '%s'.\n", *(nombres + idx_cuello_recursos));
        }
    }
    printf("==========================================\n");
}

// --- MAIN ---
int main() {
    char nombres[MAX_PRODUCTOS][50];
    int demandas[MAX_PRODUCTOS];
    float tiempos_fab[MAX_PRODUCTOS];
    int recursos_req[MAX_PRODUCTOS];
    int cantidad_actual = 0;

    float tiempo_disponible;
    int recursos_disponibles;

    printf("--- CONFIGURACION INICIAL DE LA FABRICA ---\n");
    printf("Ingrese el tiempo de produccion total disponible: ");
    scanf("%f", &tiempo_disponible);
    printf("Ingrese la cantidad de recursos totales disponibles: ");
    scanf("%d", &recursos_disponibles);

    int opcion;

    do {
        printf("\n--- SISTEMA DE OPTIMIZACION DE FABRICA ---\n");
        printf("1. Ingresar producto\n");
        printf("2. Editar producto\n");
        printf("3. Eliminar producto\n");
        printf("4. Dashboard Analitico y Factibilidad\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                // Pasamos &cantidad_actual para que la función pueda sumarle 1
                ingresarProducto(nombres, demandas, tiempos_fab, recursos_req, &cantidad_actual);
                break;
            case 2:
                // Aquí pasamos cantidad_actual normal porque no se modifica al editar
                editarProducto(nombres, demandas, tiempos_fab, recursos_req, cantidad_actual);
                break;
            case 3:
                // Pasamos &cantidad_actual para que la función pueda restarle 1
                eliminarProducto(nombres, demandas, tiempos_fab, recursos_req, &cantidad_actual);
                break;
            case 4:
                mostrarDashboard(nombres, demandas, tiempos_fab, recursos_req, cantidad_actual, tiempo_disponible, recursos_disponibles);
                break;
            case 5:
                printf("Cerrando el sistema...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 5);

    return 0;
}