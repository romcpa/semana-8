#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define max_prod 5      /* cinco productos distintos */
#define lon_nombre 30     /* longitud maxima del nombre */

/* ---------- Utilidades de texto (logica propia) ---------- */

int longitud_texto(const char *s) {
    int n = 0;
    while (*(s + n) != '\0') n++;
    return n;
}

char a_minuscula(char c) {
    if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
    return c;
}

/* Devuelve 1 si ambos textos son iguales sin distinguir mayusculas */
int textos_iguales(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (a_minuscula(*a) != a_minuscula(*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

void copiar_texto(char *destino, const char *origen) {
    int i = 0;
    while (*(origen + i) != '\0' && i < lon_nombre - 1) {
        *(destino + i) = *(origen + i);
        i++;
    }
    *(destino + i) = '\0';
}

/* ---------- Lectura segura de datos ---------- */

void leer_texto(const char *mensaje, char *destino) {
    char buffer[100];
    int i;
    do {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            buffer[0] = '\0';
        }
        for (i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '\n') buffer[i] = '\0';
        }
        if (longitud_texto(buffer) == 0) {
            printf("El texto no puede estar vacio.\n");
        }
    } while (longitud_texto(buffer) == 0);
    copiar_texto(destino, buffer);
}

int leer_entero(const char *mensaje, int minimo) {
    char buffer[100];
    int valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL &&
            sscanf(buffer, "%d", &valor) == 1 && valor >= minimo) {
            return valor;
        }
        printf("Valor invalido (entero >= %d).\n", minimo);
    }
}

float leer_float(const char *mensaje, float minimo) {
    char buffer[100];
    float valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL &&
            sscanf(buffer, "%f", &valor) == 1 && valor >= minimo) {
            return valor;
        }
        printf("Valor invalido (numero >= %.0f).\n", minimo);
    }
}

/* ---------- Busqueda propia (secuencial) ---------- */

/* Retorna el indice del producto o -1 si no existe */
int buscar_producto(char (*nombres)[lon_nombre], int cantidad, const char *buscado) {
    for (int i = 0; i < cantidad; i++) {
        if (textos_iguales(*(nombres + i), buscado)) return i;
    }
    return -1;
}

/* ---------- Operaciones del programa ---------- */

void mostrar_menu(void) {
    printf("\n===== OPTIMIZACION DE PRODUCCION =====\n");
    printf("1. Ingresar producto\n");
    printf("2. Editar producto\n");
    printf("3. Eliminar producto\n");
    printf("4. Listar productos\n");
    printf("5. Calcular produccion y verificar factibilidad\n");
    printf("0. Salir\n");
}

void listar_productos(char (*nombres)[lon_nombre], const float *tiempo,
                     const float *recursos, const int *demanda, int cantidad) {
    if (cantidad == 0) {
        printf("No hay productos registrados.\n");
        return;
    }
    printf("\n%-3s %-*s %-12s %-14s %-8s\n", "N", lon_nombre, "Producto",
           "Tiempo/u (h)", "Recursos/u", "Demanda");
    for (int i = 0; i < cantidad; i++) {
        printf("%-3d %-*s %-12.2f %-14.2f %-8d\n", i + 1, lon_nombre, *(nombres + i),
               *(tiempo + i), *(recursos + i), *(demanda + i));
    }
}

void ingresar_producto(char (*nombres)[lon_nombre], float *tiempo, float *recursos,
                      int *demanda, int *cantidad) {
    char nombre[lon_nombre];
    if (*cantidad >= max_prod) {
        printf("Capacidad maxima alcanzada (%d productos).\n", max_prod);
        return;
    }
    leer_texto("Nombre del producto: ", nombre);
    if (buscar_producto(nombres, *cantidad, nombre) != -1) {
        printf("Ese producto ya existe.\n");
        return;
    }
    copiar_texto(*(nombres + *cantidad), nombre);
    *(tiempo + *cantidad) = leer_float("Tiempo de fabricacion por unidad (horas): ", 0);
    *(recursos + *cantidad) = leer_float("Recursos por unidad: ", 0);
    *(demanda + *cantidad) = leer_entero("Cantidad demandada: ", 0);
    (*cantidad)++;
    printf("Producto registrado.\n");
}

void editar_producto(char (*nombres)[lon_nombre], float *tiempo, float *recursos,
                    int *demanda, int cantidad) {
    char buscado[lon_nombre], nuevo[lon_nombre];
    int pos, opcion;

    if (cantidad == 0) {
        printf("No hay productos para editar.\n");
        return;
    }
    leer_texto("Nombre del producto a editar: ", buscado);
    pos = buscar_producto(nombres, cantidad, buscado);
    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }
    printf("1. Nombre  2. Tiempo por unidad  3. Recursos por unidad  4. Demanda\n");
    opcion = leer_entero("Dato a editar: ", 1);
    switch (opcion) {
        case 1:
            leer_texto("Nuevo nombre: ", nuevo);
            if (buscar_producto(nombres, cantidad, nuevo) != -1 &&
                buscar_producto(nombres, cantidad, nuevo) != pos) {
                printf("Ya existe un producto con ese nombre.\n");
                return;
            }
            copiar_texto(*(nombres + pos), nuevo);
            break;
        case 2:
            *(tiempo + pos) = leer_float("Nuevo tiempo por unidad (horas): ", 0);
            break;
        case 3:
            *(recursos + pos) = leer_float("Nuevos recursos por unidad: ", 0);
            break;
        case 4:
            *(demanda + pos) = leer_entero("Nueva demanda: ", 0);
            break;
        default:
            printf("Opcion invalida.\n");
            return;
    }
    printf("Producto actualizado.\n");
}

void eliminar_producto(char (*nombres)[lon_nombre], float *tiempo, float *recursos,
                      int *demanda, int *cantidad) {
    char buscado[lon_nombre];
    int pos;

    if (*cantidad == 0) {
        printf("No hay productos para eliminar.\n");
        return;
    }
    leer_texto("Nombre del producto a eliminar: ", buscado);
    pos = buscar_producto(nombres, *cantidad, buscado);
    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }
    /* Desplaza los elementos siguientes una posicion a la izquierda */
    for (int i = pos; i < *cantidad - 1; i++) {
        copiar_texto(*(nombres + i), *(nombres + i + 1));
        *(tiempo + i) = *(tiempo + i + 1);
        *(recursos + i) = *(recursos + i + 1);
        *(demanda + i) = *(demanda + i + 1);
    }
    (*cantidad)--;
    printf("Producto eliminado.\n");
}

float calcular_tiempo_total(const float *tiempo, const int *demanda, int cantidad) {
    float total = 0;
    for (int i = 0; i < cantidad; i++) {
        total += *(tiempo + i) * *(demanda + i);
    }
    return total;
}

float calcular_recursos_totales(const float *recursos, const int *demanda, int cantidad) {
    float total = 0;
    for (int i = 0; i < cantidad; i++) {
        total += *(recursos + i) * *(demanda + i);
    }
    return total;
}

void calcular_produccion(char (*nombres)[lon_nombre], const float *tiempo,
                        const float *recursos, const int *demanda, int cantidad) {
    float tiempo_disp, recursos_disp, tiempo_total, recursos_total;

    if (cantidad == 0) {
        printf("No hay productos registrados.\n");
        return;
    }
    tiempo_disp = leer_float("Tiempo de produccion disponible (horas): ", 0);
    recursos_disp = leer_float("Recursos disponibles: ", 0);

    tiempo_total = calcular_tiempo_total(tiempo, demanda, cantidad);
    recursos_total = calcular_recursos_totales(recursos, demanda, cantidad);

    printf("\n--- Resultados ---\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%-*s tiempo: %.2f h | recursos: %.2f\n", lon_nombre, *(nombres + i),
               *(tiempo + i) * *(demanda + i), *(recursos + i) * *(demanda + i));
    }
    printf("Tiempo total requerido: %.2f h (disponible: %.2f h)\n", tiempo_total, tiempo_disp);
    printf("Recursos totales requeridos: %.2f (disponibles: %.2f)\n", recursos_total, recursos_disp);

    if (tiempo_total <= tiempo_disp && recursos_total <= recursos_disp) {
        printf("RESULTADO: La fabrica SI puede cumplir con la demanda.\n");
    } else {
        printf("RESULTADO: La fabrica NO puede cumplir con la demanda.\n");
        if (tiempo_total > tiempo_disp)
            printf("  - Faltan %.2f horas.\n", tiempo_total - tiempo_disp);
        if (recursos_total > recursos_disp)
            printf("  - Faltan %.2f recursos.\n", recursos_total - recursos_disp);
    }
}

int main(void) {
    char nombres[max_prod][lon_nombre];
    float tiempo[max_prod], recursos[max_prod];
    int demanda[max_prod];
    int cantidad = 0, opcion;

    do {
        mostrar_menu();
        opcion = leer_entero("Seleccione una opcion: ", 0);
        switch (opcion) {
            case 1: ingresar_producto(nombres, tiempo, recursos, demanda, &cantidad); break;
            case 2: editar_producto(nombres, tiempo, recursos, demanda, cantidad); break;
            case 3: eliminar_producto(nombres, tiempo, recursos, demanda, &cantidad); break;
            case 4: listar_productos(nombres, tiempo, recursos, demanda, cantidad); break;
            case 5: calcular_produccion(nombres, tiempo, recursos, demanda, cantidad); break;
            case 0: printf("Fin del programa.\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while (opcion != 0);
    return 0;
}
