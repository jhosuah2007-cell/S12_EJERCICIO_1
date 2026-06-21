/* ============================================================
 * funciones.c
 * Sistema de Gestion de Inventario y Clientes (SGIC)
 * Concesionaria "Ruedas de Oro"
 *
 * Implementacion de toda la logica del sistema. Todos los
 * registros (vehiculos, clientes, ventas) se persisten en
 * archivos binarios mediante fread/fwrite.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

/* ============================================================
 * Utilidades generales
 * ============================================================ */

/* Limpia el buffer de entrada tras un scanf, evitando que residuos
 * de '\n' arruinen la siguiente lectura. */
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descartar */
    }
}

int leerEntero(const char *mensaje) {
    int valor;
    int valido = 0;
    do {
        printf("%s", mensaje);
        if (scanf("%d", &valor) == 1) {
            valido = 1;
        } else {
            printf("  >> Entrada invalida. Ingrese un numero entero.\n");
        }
        limpiarBuffer();
    } while (!valido);
    return valor;
}

float leerFlotante(const char *mensaje) {
    float valor;
    int valido = 0;
    do {
        printf("%s", mensaje);
        if (scanf("%f", &valor) == 1 && valor >= 0) {
            valido = 1;
        } else {
            printf("  >> Entrada invalida. Ingrese un numero (>= 0).\n");
        }
        limpiarBuffer();
    } while (!valido);
    return valor;
}

void leerTexto(const char *mensaje, char *destino, int tam) {
    printf("%s", mensaje);
    fgets(destino, tam, stdin);
    /* Eliminar el salto de linea final que deja fgets */
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    }
}

/* Calcula el siguiente ID disponible para un archivo de registros
 * de tamano fijo (tamRegistro). Si el archivo no existe o esta
 * vacio, retorna 1. Es generico: funciona para vehiculos, clientes
 * o ventas porque todos comparten un campo "id" como primer miembro. */
int generarNuevoId(const char *rutaArchivo, size_t tamRegistro) {
    FILE *f = fopen(rutaArchivo, "rb");
    if (f == NULL) {
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long bytes = ftell(f);
    fclose(f);
    if (bytes <= 0) {
        return 1;
    }
    return (int)(bytes / (long)tamRegistro) + 1;
}

/* Crea los archivos de datos si no existen y precarga un inventario
 * inicial de ejemplo (incluye varias camionetas Chevrolet usadas,
 * relevantes para el caso de prueba de la consigna). */
void inicializarDatos(void) {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if (f != NULL) {
        fclose(f);
        return; /* ya existen datos, no se sobreescriben */
    }

    Vehiculo semilla[] = {
        {1, "Chevrolet", "D-Max",      2019, "Camioneta", "Usado", 13500.00, "Disponible"},
        {2, "Chevrolet", "Luv D-Max",  2020, "Camioneta", "Usado", 13900.00, "Disponible"},
        {3, "Chevrolet", "Colorado",   2018, "Camioneta", "Usado", 15800.00, "Disponible"},
        {4, "Chevrolet", "Sail",       2021, "Sedan",     "Usado", 11200.00, "Disponible"},
        {5, "Toyota",    "Hilux",      2020, "Camioneta", "Usado", 14200.00, "Disponible"},
        {6, "Ford",      "Ranger",     2022, "Camioneta", "Nuevo", 28500.00, "Disponible"},
        {7, "Chevrolet", "Onix",       2023, "Sedan",     "Nuevo", 17500.00, "Disponible"},
        {8, "Kia",       "Sportage",   2019, "SUV",       "Usado", 16800.00, "Disponible"}
    };
    int n = (int)(sizeof(semilla) / sizeof(Vehiculo));

    f = fopen(ARCHIVO_VEHICULOS, "wb");
    if (f == NULL) {
        printf("  >> Aviso: no se pudo crear el archivo de vehiculos.\n");
        return;
    }
    fwrite(semilla, sizeof(Vehiculo), n, f);
    fclose(f);
}

/* ============================================================
 * Modulo Vehiculos
 * ============================================================ */

void agregarVehiculo(void) {
    Vehiculo v;
    v.id = generarNuevoId(ARCHIVO_VEHICULOS, sizeof(Vehiculo));

    printf("\n--- Agregar vehiculo (ID asignado: %d) ---\n", v.id);
    leerTexto("Marca: ", v.marca, TAM_MARCA);
    leerTexto("Modelo: ", v.modelo, TAM_MODELO);
    v.anio = leerEntero("Anio: ");
    leerTexto("Tipo (Sedan/Camioneta/SUV/Hatchback/...): ", v.tipo, TAM_TIPO);
    leerTexto("Condicion (Nuevo/Usado): ", v.condicion, TAM_CONDICION);
    v.precio = leerFlotante("Precio: $");
    strcpy(v.estado, "Disponible");

    FILE *f = fopen(ARCHIVO_VEHICULOS, "ab");
    if (f == NULL) {
        printf("  >> Error al abrir el archivo de vehiculos.\n");
        return;
    }
    fwrite(&v, sizeof(Vehiculo), 1, f);
    fclose(f);
    printf("  >> Vehiculo registrado correctamente.\n");
}

static void imprimirEncabezadoVehiculo(void) {
    printf("%-4s %-12s %-14s %-6s %-12s %-9s %-10s %-12s\n",
           "ID", "Marca", "Modelo", "Anio", "Tipo", "Condic.", "Precio", "Estado");
    printf("---------------------------------------------------------------------------------\n");
}

static void imprimirVehiculo(Vehiculo v) {
    printf("%-4d %-12s %-14s %-6d %-12s %-9s $%-9.2f %-12s\n",
           v.id, v.marca, v.modelo, v.anio, v.tipo, v.condicion, v.precio, v.estado);
}

void listarVehiculos(void) {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if (f == NULL) {
        printf("  >> No hay vehiculos registrados todavia.\n");
        return;
    }
    Vehiculo v;
    int total = 0;
    printf("\n--- Inventario de vehiculos ---\n");
    imprimirEncabezadoVehiculo();
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        imprimirVehiculo(v);
        total++;
    }
    fclose(f);
    if (total == 0) {
        printf("  (sin registros)\n");
    }
}

int obtenerVehiculoPorId(int id, Vehiculo *v) {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if (f == NULL) return 0;
    int encontrado = 0;
    while (fread(v, sizeof(Vehiculo), 1, f) == 1) {
        if (v->id == id) {
            encontrado = 1;
            break;
        }
    }
    fclose(f);
    return encontrado;
}

void buscarVehiculoPorId(void) {
    int id = leerEntero("Ingrese el ID del vehiculo a buscar: ");
    Vehiculo v;
    if (obtenerVehiculoPorId(id, &v)) {
        printf("\n--- Vehiculo encontrado ---\n");
        imprimirEncabezadoVehiculo();
        imprimirVehiculo(v);
    } else {
        printf("  >> No existe un vehiculo con ID %d.\n", id);
    }
}

/* Marca un vehiculo con un nuevo estado (ej. "Vendido") sin perder
 * el resto de su informacion. Reescribe el registro en su misma
 * posicion dentro del archivo. */
int actualizarEstadoVehiculo(int id, const char *nuevoEstado) {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "r+b");
    if (f == NULL) return 0;
    Vehiculo v;
    int actualizado = 0;
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        if (v.id == id) {
            strncpy(v.estado, nuevoEstado, TAM_ESTADO - 1);
            v.estado[TAM_ESTADO - 1] = '\0';
            fseek(f, -(long)sizeof(Vehiculo), SEEK_CUR);
            fwrite(&v, sizeof(Vehiculo), 1, f);
            actualizado = 1;
            break;
        }
    }
    fclose(f);
    return actualizado;
}

/* Elimina un vehiculo reescribiendo el archivo completo sin el
 * registro indicado (tecnica estandar para archivos de registros
 * de tamano fijo sin soporte nativo de "borrado"). */
void eliminarVehiculo(void) {
    int id = leerEntero("Ingrese el ID del vehiculo a eliminar: ");

    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if (f == NULL) {
        printf("  >> No hay vehiculos registrados.\n");
        return;
    }
    FILE *temp = fopen("vehiculos.tmp", "wb");
    if (temp == NULL) {
        printf("  >> Error al crear archivo temporal.\n");
        fclose(f);
        return;
    }

    Vehiculo v;
    int encontrado = 0;
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        if (v.id == id) {
            encontrado = 1;
            continue; /* se omite: efecto de eliminacion */
        }
        fwrite(&v, sizeof(Vehiculo), 1, temp);
    }
    fclose(f);
    fclose(temp);

    remove(ARCHIVO_VEHICULOS);
    rename("vehiculos.tmp", ARCHIVO_VEHICULOS);

    if (encontrado) {
        printf("  >> Vehiculo con ID %d eliminado correctamente.\n", id);
    } else {
        printf("  >> No existe un vehiculo con ID %d.\n", id);
    }
}

void menuVehiculos(void) {
    int opcion;
    do {
        printf("\n========== GESTION DE VEHICULOS ==========\n");
        printf("1. Agregar vehiculo\n");
        printf("2. Listar vehiculos\n");
        printf("3. Buscar vehiculo por ID\n");
        printf("4. Eliminar vehiculo\n");
        printf("5. Volver al menu principal\n");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: agregarVehiculo(); break;
            case 2: listarVehiculos(); break;
            case 3: buscarVehiculoPorId(); break;
            case 4: eliminarVehiculo(); break;
            case 5: break;
            default: printf("  >> Opcion invalida.\n");
        }
    } while (opcion != 5);
}

/* ============================================================
 * Modulo Clientes
 * ============================================================ */

void registrarCliente(void) {
    Cliente c;
    c.id = generarNuevoId(ARCHIVO_CLIENTES, sizeof(Cliente));

    printf("\n--- Registrar cliente (ID asignado: %d) ---\n", c.id);
    leerTexto("Nombre: ", c.nombre, TAM_NOMBRE);
    c.edad = leerEntero("Edad: ");
    leerTexto("Telefono: ", c.telefono, TAM_TELEFONO);
    printf("-- Preferencias de busqueda --\n");
    leerTexto("Marca preferida: ", c.marcaPreferida, TAM_MARCA);
    leerTexto("Tipo preferido (Sedan/Camioneta/SUV/...): ", c.tipoPreferido, TAM_TIPO);
    leerTexto("Condicion preferida (Nuevo/Usado): ", c.condicionPreferida, TAM_CONDICION);
    c.presupuesto = leerFlotante("Presupuesto maximo: $");

    FILE *f = fopen(ARCHIVO_CLIENTES, "ab");
    if (f == NULL) {
        printf("  >> Error al abrir el archivo de clientes.\n");
        return;
    }
    fwrite(&c, sizeof(Cliente), 1, f);
    fclose(f);
    printf("  >> Cliente registrado correctamente.\n");
}

void listarClientes(void) {
    FILE *f = fopen(ARCHIVO_CLIENTES, "rb");
    if (f == NULL) {
        printf("  >> No hay clientes registrados todavia.\n");
        return;
    }
    Cliente c;
    int total = 0;
    printf("\n--- Clientes registrados ---\n");
    printf("%-4s %-22s %-5s %-13s %-12s %-12s %-10s %-10s\n",
           "ID", "Nombre", "Edad", "Telefono", "Marca pref.", "Tipo pref.", "Condic.", "Presup.");
    printf("---------------------------------------------------------------------------------------\n");
    while (fread(&c, sizeof(Cliente), 1, f) == 1) {
        printf("%-4d %-22s %-5d %-13s %-12s %-12s %-10s $%-9.2f\n",
               c.id, c.nombre, c.edad, c.telefono, c.marcaPreferida,
               c.tipoPreferido, c.condicionPreferida, c.presupuesto);
        total++;
    }
    fclose(f);
    if (total == 0) {
        printf("  (sin registros)\n");
    }
}

int obtenerClientePorId(int id, Cliente *c) {
    FILE *f = fopen(ARCHIVO_CLIENTES, "rb");
    if (f == NULL) return 0;
    int encontrado = 0;
    while (fread(c, sizeof(Cliente), 1, f) == 1) {
        if (c->id == id) {
            encontrado = 1;
            break;
        }
    }
    fclose(f);
    return encontrado;
}

void menuClientes(void) {
    int opcion;
    do {
        printf("\n========== GESTION DE CLIENTES ==========\n");
        printf("1. Registrar cliente\n");
        printf("2. Listar clientes\n");
        printf("3. Volver al menu principal\n");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: registrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: break;
            default: printf("  >> Opcion invalida.\n");
        }
    } while (opcion != 3);
}

/* ============================================================
 * Modulo Ventas / Busqueda por preferencias
 * ============================================================ */

/* Compara cadenas sin distinguir mayusculas/minusculas. Permite que
 * "chevrolet" y "Chevrolet" se consideren la misma preferencia. */
static int igualesSinMayusculas(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

/* Filtra el inventario segun las preferencias del cliente (marca,
 * tipo, condicion y presupuesto maximo). Solo se consideran
 * vehiculos "Disponibles". Retorna la cantidad de coincidencias y
 * llena el arreglo resultados[] (hasta maxResultados). Esta es la
 * funcion clave del caso de prueba: Jose busca en el sistema todos
 * los vehiculos que calzan con lo que Ruben pide. */
int buscarVehiculosPorPreferencias(Cliente c, Vehiculo resultados[], int maxResultados) {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if (f == NULL) return 0;

    Vehiculo v;
    int total = 0;
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1 && total < maxResultados) {
        if (strcmp(v.estado, "Disponible") != 0) continue;
        if (v.precio > c.presupuesto) continue;
        if (strlen(c.marcaPreferida) > 0 && !igualesSinMayusculas(v.marca, c.marcaPreferida)) continue;
        if (strlen(c.tipoPreferido) > 0 && !igualesSinMayusculas(v.tipo, c.tipoPreferido)) continue;
        if (strlen(c.condicionPreferida) > 0 && !igualesSinMayusculas(v.condicion, c.condicionPreferida)) continue;

        resultados[total] = v;
        total++;
    }
    fclose(f);
    return total;
}

void registrarVenta(void) {
    int idCliente = leerEntero("\nIngrese el ID del cliente que realiza la compra: ");
    Cliente c;
    if (!obtenerClientePorId(idCliente, &c)) {
        printf("  >> No existe un cliente con ID %d. Registrelo primero.\n", idCliente);
        return;
    }

    Vehiculo coincidencias[50];
    int n = buscarVehiculosPorPreferencias(c, coincidencias, 50);

    if (n == 0) {
        printf("  >> No se encontraron vehiculos disponibles que cumplan las\n");
        printf("     preferencias y presupuesto de %s.\n", c.nombre);
        return;
    }

    printf("\n--- Vehiculos disponibles para %s (presupuesto: $%.2f) ---\n", c.nombre, c.presupuesto);
    imprimirEncabezadoVehiculo();
    for (int i = 0; i < n; i++) {
        imprimirVehiculo(coincidencias[i]);
    }

    int idVehiculo = leerEntero("\nIngrese el ID del vehiculo que el cliente desea comprar: ");

    int valido = 0;
    Vehiculo elegido;
    for (int i = 0; i < n; i++) {
        if (coincidencias[i].id == idVehiculo) {
            elegido = coincidencias[i];
            valido = 1;
            break;
        }
    }
    if (!valido) {
        printf("  >> El ID ingresado no corresponde a una opcion mostrada.\n");
        return;
    }

    Venta venta;
    venta.id = generarNuevoId(ARCHIVO_VENTAS, sizeof(Venta));
    venta.idVehiculo = elegido.id;
    venta.idCliente = c.id;
    venta.precioVenta = elegido.precio;
    leerTexto("Fecha de la venta (DD/MM/AAAA): ", venta.fecha, TAM_FECHA);

    FILE *f = fopen(ARCHIVO_VENTAS, "ab");
    if (f == NULL) {
        printf("  >> Error al registrar la venta.\n");
        return;
    }
    fwrite(&venta, sizeof(Venta), 1, f);
    fclose(f);

    actualizarEstadoVehiculo(elegido.id, "Vendido");

    printf("\n  >> Venta registrada con exito.\n");
    printf("     Cliente: %s | Vehiculo: %s %s | Precio: $%.2f\n",
           c.nombre, elegido.marca, elegido.modelo, elegido.precio);
}

void listarVentas(void) {
    FILE *f = fopen(ARCHIVO_VENTAS, "rb");
    if (f == NULL) {
        printf("  >> No hay ventas registradas todavia.\n");
        return;
    }
    Venta venta;
    int total = 0;
    printf("\n--- Historial de ventas ---\n");
    printf("%-4s %-10s %-20s %-22s %-10s %-12s\n",
           "ID", "Fecha", "Cliente", "Vehiculo", "Precio", "IDs (C/V)");
    printf("-----------------------------------------------------------------------------\n");
    while (fread(&venta, sizeof(Venta), 1, f) == 1) {
        Cliente c; Vehiculo v;
        const char *nombreCliente = obtenerClientePorId(venta.idCliente, &c) ? c.nombre : "(desconocido)";
        char descVehiculo[64] = "(desconocido)";
        if (obtenerVehiculoPorId(venta.idVehiculo, &v)) {
            snprintf(descVehiculo, sizeof(descVehiculo), "%s %s", v.marca, v.modelo);
        }
        printf("%-4d %-10s %-20s %-22s $%-9.2f c%d/v%d\n",
               venta.id, venta.fecha, nombreCliente, descVehiculo,
               venta.precioVenta, venta.idCliente, venta.idVehiculo);
        total++;
    }
    fclose(f);
    if (total == 0) {
        printf("  (sin registros)\n");
    }
}

void menuVentas(void) {
    int opcion;
    do {
        printf("\n========== VENTAS ==========\n");
        printf("1. Registrar venta (busqueda por preferencias del cliente)\n");
        printf("2. Listar ventas\n");
        printf("3. Volver al menu principal\n");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: registrarVenta(); break;
            case 2: listarVentas(); break;
            case 3: break;
            default: printf("  >> Opcion invalida.\n");
        }
    } while (opcion != 3);
}
