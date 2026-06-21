/* ============================================================
 * main.c
 * Sistema de Gestion de Inventario y Clientes (SGIC)
 * Concesionaria "Ruedas de Oro"
 *
 * ISWZ1102 - Programacion 1
 * Ejercicio de programacion - archivos en C
 *
 * Menu principal: enlaza los modulos de Vehiculos, Clientes
 * y Ventas, todos definidos en funciones.c/funciones.h
 * ============================================================ */

#include <stdio.h>
#include "funciones.h"

static void mostrarMenuPrincipal(void) {
    printf("\n===================================================\n");
    printf("   SGIC - Concesionaria \"Ruedas de Oro\"\n");
    printf("===================================================\n");
    printf("1. Gestion de Vehiculos\n");
    printf("2. Gestion de Clientes\n");
    printf("3. Ventas\n");
    printf("4. Salir\n");
}

int main(void) {
    inicializarDatos(); /* crea archivos/datos de ejemplo si no existen */

    int opcion;
    do {
        mostrarMenuPrincipal();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuClientes(); break;
            case 3: menuVentas(); break;
            case 4: printf("\nGracias por usar el SGIC. Hasta pronto!\n"); break;
            default: printf("  >> Opcion invalida, intente de nuevo.\n");
        }
    } while (opcion != 4);

    return 0;
}
