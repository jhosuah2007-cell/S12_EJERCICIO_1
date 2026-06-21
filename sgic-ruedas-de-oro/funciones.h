/* ============================================================
 * funciones.h
 * Sistema de Gestion de Inventario y Clientes (SGIC)
 * Concesionaria "Ruedas de Oro"
 *
 * Declaracion de estructuras, constantes y prototipos.
 * ============================================================ */

#ifndef FUNCIONES_H
#define FUNCIONES_H

/* ---------- Constantes generales ---------- */
#define ARCHIVO_VEHICULOS   "vehiculos.dat"
#define ARCHIVO_CLIENTES    "clientes.dat"
#define ARCHIVO_VENTAS      "ventas.dat"

#define TAM_MARCA       30
#define TAM_MODELO      30
#define TAM_TIPO        20   /* Sedan, Camioneta, SUV, Hatchback, etc. */
#define TAM_CONDICION   10   /* Nuevo / Usado */
#define TAM_ESTADO      15   /* Disponible / Vendido */
#define TAM_NOMBRE      50
#define TAM_TELEFONO    15
#define TAM_FECHA       11   /* DD/MM/AAAA */

/* ---------- Estructuras (registros persistidos en archivo) ---------- */

typedef struct {
    int   id;
    char  marca[TAM_MARCA];
    char  modelo[TAM_MODELO];
    int   anio;
    char  tipo[TAM_TIPO];
    char  condicion[TAM_CONDICION];   /* "Nuevo" o "Usado" */
    float precio;
    char  estado[TAM_ESTADO];         /* "Disponible" o "Vendido" */
} Vehiculo;

typedef struct {
    int   id;
    char  nombre[TAM_NOMBRE];
    int   edad;
    char  telefono[TAM_TELEFONO];
    char  marcaPreferida[TAM_MARCA];
    char  tipoPreferido[TAM_TIPO];
    char  condicionPreferida[TAM_CONDICION];
    float presupuesto;
} Cliente;

typedef struct {
    int   id;
    int   idVehiculo;
    int   idCliente;
    float precioVenta;
    char  fecha[TAM_FECHA];
} Venta;

/* ============================================================
 * Utilidades generales / manejo de archivos
 * ============================================================ */
void inicializarDatos(void);
int  generarNuevoId(const char *rutaArchivo, size_t tamRegistro);
void limpiarBuffer(void);
int  leerEntero(const char *mensaje);
float leerFlotante(const char *mensaje);
void leerTexto(const char *mensaje, char *destino, int tam);

/* ============================================================
 * Modulo Vehiculos
 * ============================================================ */
void menuVehiculos(void);
void agregarVehiculo(void);
void listarVehiculos(void);
void buscarVehiculoPorId(void);
void eliminarVehiculo(void);
int  obtenerVehiculoPorId(int id, Vehiculo *v);
int  actualizarEstadoVehiculo(int id, const char *nuevoEstado);

/* ============================================================
 * Modulo Clientes
 * ============================================================ */
void menuClientes(void);
void registrarCliente(void);
void listarClientes(void);
int  obtenerClientePorId(int id, Cliente *c);

/* ============================================================
 * Modulo Ventas / Busqueda por preferencias
 * ============================================================ */
void menuVentas(void);
int  buscarVehiculosPorPreferencias(Cliente c, Vehiculo resultados[], int maxResultados);
void registrarVenta(void);
void listarVentas(void);

#endif /* FUNCIONES_H */
