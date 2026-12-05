#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_DECISIONES 100

/*==============================================DEFINICION DE ESTADOS=================================================*/

/*====================================================ESTADO CAUSA====================================================*/
#define EN_INVESTIGACION 1
#define EN_JUICIO 2
#define ARCHIVADA_PROVISIONALMENTE 3
#define CERRADA 4
#define CERRADA_SIN_INVESTIGACION 5

/*=====================================================ESTADO PROCESAL================================================*/
#define SIN_ESTADO_PROCESAL 1
#define ESTADO_PROCESAL_FORMALIZADO 2
#define ESTADO_PROCESAL_CONDENADO 3
#define ESTADO_PROCESAL_SOBRESEIDO 4

/*=====================================================DECISIONES======================================================*/
#define ACUSACIONES 1
#define SOBRESEIMIENTOS 2
#define ACUERDOS_REPARATORIOS 3
#define ARCHIVO 4
#define OTROS 5

/*=================================================TIPOS ARCHIVOS=====================================================*/
#define TIPO_DECLARACION 1
#define TIPO_PRUEBA 2
#define TIPO_DECISION 3
#define TIPO_SENTENCIA 4
#define TIPO_MEDIDA_CAUTELAR 5
#define TIPO_MEDIDA_PROTECCION 6

#define ARCHIVO_ACTIVO 1
#define ARCHIVO_INACTIVO 0

/*=================================================ROL INTERVINIENTES=================================================*/
#define ROL_DENUNCIANTE 1
#define ROL_IMPUTADO 2
#define ROL_VICTIMA 3
#define ROL_DEFENSOR 4
#define ROL_FISCAL 5
#define ROL_TESTIGO 6

/*===============================================PRIORIDAD DILIGENCIAS================================================*/
#define PRIORIDAD_BAJA 4
#define PRIORIDAD_MEDIA 3
#define PRIORIDAD_ALTA 2
#define PRIORIDAD_URGENTE 1

/*=================================================ESTADO DILIGENCIAS=================================================*/
#define DILIGENCIA_PENDIENTE 1
#define DILIGENCIA_EN_PROCESO 2
#define DILIGENCIA_TERMINADA 3

/*====================================================SENTENCIAS======================================================*/
#define SENTENCIA_ABSOLUTORIA 1
#define SENTENCIA_CONDENATORIA 2

/*====================================================ESTRUCTURAS=====================================================*/
#define SENTENCIA_PRIMERAINSTANCIA 1
#define SENTENCIA_SEGUNDAINSTANCIA 2
#define SENTENCIA_TERCERAINSTANCIA 3

/*=====================================================================================================================*/

/*Usa arbol binario*/
struct Diligencia {
    int idDiligencia;
    int prioridad;
    int estado;
    char *descripcion;
};

/*Nodo diligencias para el arbol*/
struct NodoDiligencia {
    struct Diligencia *datosDiligencia;
    struct NodoDiligencia *izq, *der;
};

/*Diferentes personas partes del proceso*/
struct Interviniente {
    int rol;
    int estadoProcesal;
    char *rut;
};

struct NodoInterviniente {
    struct Interviniente *intervinientes;
    struct NodoInterviniente *sig;
};

/*Para medidas, decisiones, sentencias y diligencias*/
struct Archivo {
    int estadoDocumento;
    int tipo;
    char *rut;
    char *descripcion;
};

/*Contiene medidas, decisiones, sentencias y diligencias*/
struct ResolucionJudicial {
    struct NodoMedida *medidas;
    struct Archivo *decisiones[MAX_DECISIONES];
    int cantidadDecisiones;
    struct Archivo *sentencias[3];
    int cantidadSentencias;
    struct NodoDiligencia *diligencia;
};

struct NodoDocumento {
    struct Archivo *documentos;
    struct NodoDocumento *sig;
};

struct NodoMedida {
    struct Archivo *medida;
    struct NodoMedida *sig;
};

/*Trabajaremos la cuasa como simil de la carpeta investigativa por que estan muy ligadas*/
struct Causa {
    int estadoCausa;
    char *RUC;
    char *clave;
    struct ResolucionJudicial *resolucionJudicial;
    struct NodoDocumento *documentos;
    struct NodoInterviniente *intervinientes;
};

struct Denuncia {
    int estadoSinCarpeta;
    char *RUC;
    char *descripcion;
    char *fecha;
    struct Interviniente *denunciante;
    struct Interviniente *fiscal;
    struct Causa *carpetaInvestigativa;
};

struct NodoDenuncia {
    struct Denuncia *denuncia;
    struct NodoDenuncia *sig;
};

struct Fiscalia {
    struct NodoDenuncia *denuncias;
};

/*===============================================FUNCIONES MOSTRADORAS================================================*/

/*Estas funciones sirven para devolver texto segun el numero asignado en las funciones, como un numero que represente rol*/

char *mostrarEstadoCausa(int estadoCausa) {
    switch (estadoCausa) {
        case EN_INVESTIGACION: {
            return "En investigacion";
        }
        case EN_JUICIO: {
            return "En juicio";
        }
        case ARCHIVADA_PROVISIONALMENTE: {
            return "Archivada provisionalmente";
        }
        case CERRADA: {
            return "Cerrada";
        }
        case CERRADA_SIN_INVESTIGACION: {
            return "Cerrada sin investigacion";
        }
        default: {
            return "ERROR";
        }
    }
}

char *mostrarEstadoDocumento(int estadoDocumento) {
    switch (estadoDocumento) {
        case ARCHIVO_ACTIVO: {
            return "Archivo activo";
        }
        case ARCHIVO_INACTIVO: {
            return "Archivo inactivo";
        }
        default: {
            return "ERROR";
        }
    }
}

char *mostrarTipoArchivo(int tipo) {
    switch (tipo) {
        case 5: {
            return "Medida Cautelar";
        }
        case 6: {
            return "Medida Proteccion";
        }
        default: {
            return "ERROR";
        }
    }
}

char *mostrarRolInterviniente(int rol) {
    switch (rol) {
        case ROL_DENUNCIANTE: {
            return "Denunciante";
        }
        case ROL_IMPUTADO: {
            return "Imputado";
        }
        case ROL_VICTIMA: {
            return "Victima";
        }
        case ROL_DEFENSOR: {
            return "Defensor";
        }
        case ROL_FISCAL: {
            return "Fiscal";
        }
        case ROL_TESTIGO: {
            return "Testigo";
        }
        default: {
            return "ERROR";
        }
    }
}

char *mostrarEstadoProcesal(int estadoProcesal) {
    switch (estadoProcesal) {
        case SIN_ESTADO_PROCESAL: {
            return "Sin estado procesal";
        }
        case ESTADO_PROCESAL_FORMALIZADO: {
            return "Formalizado";
        }
        case ESTADO_PROCESAL_CONDENADO: {
            return "Condenado";
        }
        case ESTADO_PROCESAL_SOBRESEIDO: {
            return "Sobreseido";
        }
        default: {
            return "error";
        }
    }
}

char *mostrarTipoDecision(int tipoDecision) {
    switch (tipoDecision) {
        case ACUSACIONES: {
            return "Acusacion";
        }
        case SOBRESEIMIENTOS: {
            return "Sobreseimiento";
        }
        case ACUERDOS_REPARATORIOS: {
            return "Acuerdo reparatorio";
        }
        case ARCHIVO: {
            return "Archivo";
        }
        case OTROS: {
            return "Otros";
        }
        default: {
            return "Error";
        }
    }
}

char *mostrarInstancia (int tipoInstancia) {
    switch (tipoInstancia) {
        case SENTENCIA_PRIMERAINSTANCIA: {
            return "Primera instancia";
        }
        case SENTENCIA_SEGUNDAINSTANCIA: {
            return "Segunda instancia";
        }
        case SENTENCIA_TERCERAINSTANCIA: {
            return "Tercera instancia";
        }
        default: {
            return "Error";
        }
    }
}

char *mostrarSentencia (int tipoSentencia) {
    switch (tipoSentencia) {
        case SENTENCIA_CONDENATORIA: {
            return "Sentencia condenatoria";
        }
        case SENTENCIA_ABSOLUTORIA: {
            return "Sentencia absolutoria";
        }
        default: {
            return "Error";
        }
    }
}

/*=====================================FUNCIONES DE ORDENAMINETO Y BUSQUEDA===========================================*/

/*Metodo de intercambio o burbuja aplicado a decisiones*/
void ordenamientoBurbuja(struct Archivo *decisiones[], int cantidad) { /*[] es para declarar el arreglo sin el tamaño exacto*/
    int i, j;
    struct Archivo *aux;
    for (i = 0 ; i < cantidad - 1 ; i ++) {
        for (j = 0 ; j < cantidad - 1 - i ; j ++) {
            if (strcmp(decisiones[j]->rut, decisiones[j + 1]->rut) > 0) { /*Aca modificar si quiero comparar por otra cosa*/
                aux = decisiones[j];
                decisiones[j] = decisiones[j + 1];
                decisiones[j + 1] = aux;
            }
        }
    }
}

/*Metodo de busqueda secuencial aplicado a decisiones*/
void busquedaSecuencial(struct Archivo *decisiones[], int cantidad, char *rutBuscado) {
    int i, enc;
    i = cantidad - 1; /*Para ir de atras para adelante y obtener la ultima aparicion*/
    enc = 0;
    while ((!enc) && (i >= 0)) {
        if (strcmp(decisiones[i]->rut, rutBuscado) == 0) {
            enc = 1;
        }
        else {
            i --;
        }
    }
    if (enc) {
        printf("RUT: %s, la ultima decision asociada corresponde a: %s\n\n", rutBuscado, mostrarTipoDecision(decisiones[i]->tipo));
    }
    else {
        printf("RUT no encontrado\n\n");
    }
}

/*============================================FUNCIONES AUXILIARES====================================================*/

/*Para duplicar los char de forma dinamica*/
char *auxStrdup(char *str) {
    char *dup;
    dup = (char *)malloc(strlen(str) + 1);
    if (dup != NULL) {
        strcpy(dup, str);
    }
    return dup;
}

/*Para leer un char directamente de la entrada y luego utlizar auxStrdup*/
char *auxStread (const char *cadena) {
    char buffer[100];
    printf("%s", cadena);
    scanf(" %[^\n]", buffer);
    return auxStrdup(buffer);
}

/*Para validar la clave de acceso a las carpetas investigativas*/
int validacionClave(struct Causa *carpetaInvestigativa) {
    char *claveIngresada;
    claveIngresada = auxStread("Ingrese clave de la carpeta para continuar: ");
    if (strcmp(claveIngresada, carpetaInvestigativa->clave) == 0) {
        free(claveIngresada);
        return 1;
    }
    free(claveIngresada);
    return 0;
}

/*Para obtener el estado de una denuncia, esto es porque existen denuncias que no se les crea carpeta e igual tiene estado*/
int obtenerEstadoDenuncia(struct Denuncia *denuncia) {
    if (denuncia->carpetaInvestigativa) {
        return denuncia->carpetaInvestigativa->estadoCausa;
    }
    else {
        return denuncia->estadoSinCarpeta;
    }
}

/*=============================================FUNCIONES DILIGENCIA===================================================*/

/*Para crear una nueva diligencia*/
struct Diligencia *crearDiligencia(char *descripcion, int estado, int id, int prioridad) {
    struct Diligencia *nuevaDiligencia;
    nuevaDiligencia = (struct Diligencia *)malloc(sizeof(struct Diligencia));
    if (nuevaDiligencia == NULL) {
        return NULL;
    }
    nuevaDiligencia->idDiligencia = id;
    nuevaDiligencia->descripcion = auxStrdup(descripcion);
    nuevaDiligencia->estado = estado;
    nuevaDiligencia->prioridad = prioridad;
    return nuevaDiligencia;
}

/*Para crear nodo para el árbol de las dilgencias*/
struct NodoDiligencia *crearNodoDiligencia(struct Diligencia *nuevaDiligencia) {
    struct NodoDiligencia *nuevoNodoDiligencia;
    if (nuevaDiligencia == NULL) {
        return NULL;
    }
    nuevoNodoDiligencia = (struct NodoDiligencia *)malloc(sizeof(struct NodoDiligencia));
    if (nuevoNodoDiligencia == NULL) {
        return NULL;
    }
    nuevoNodoDiligencia->datosDiligencia = nuevaDiligencia;
    nuevoNodoDiligencia->izq = NULL;;
    nuevoNodoDiligencia->der = NULL;
    return nuevoNodoDiligencia;
}

/*Para comparar el id de las diligencias, es importante para el uso del arbol e insertar bien los nodos*/
int compararIdDiligencia(struct Diligencia *a, struct Diligencia *b) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    return a->idDiligencia - b->idDiligencia; /*Compara los id de las diligencias*/
}

/*Insertar nodo en el arbol de diligencias aplicando la logica y orden de los arboles*/
struct NodoDiligencia *agregarNodoDiligencia(struct NodoDiligencia *raiz, struct Diligencia *nuevaDiligencia) {
    if (raiz == NULL) {
        return crearNodoDiligencia(nuevaDiligencia); /*Si es el primer nodo, corresponde a la raiz*/
    }
    if (compararIdDiligencia(nuevaDiligencia, raiz->datosDiligencia) < 0) {
        raiz->izq = agregarNodoDiligencia(raiz->izq, nuevaDiligencia); /*Si id es menor, por la izquierda*/
    }
    else{
        raiz->der = agregarNodoDiligencia(raiz->der, nuevaDiligencia); /*Si id es mayor, por la derecha*/
    }
    return raiz;
}

/*Para buscar nodo por id en el arbol, no tiene un orden simplemente busca de forma optimizada*/
struct NodoDiligencia *buscarNodoDiligenciaPorId(struct NodoDiligencia *raiz,int idDiligencia) {
    if (raiz == NULL) {
        return NULL;
    }
    if (raiz->datosDiligencia->idDiligencia == idDiligencia) { /*Si el buscado corresponde a la raiz*/
        return raiz;
    }
    if (idDiligencia < raiz->datosDiligencia->idDiligencia) { /*Si buscado es menor que raiz se va por la izquierda*/
        return buscarNodoDiligenciaPorId(raiz->izq, idDiligencia);
    }
    return buscarNodoDiligenciaPorId(raiz->der, idDiligencia); /*Si buscado es mayor que raiz se va por la derecha*/
}

/*Agrega una diligencia a la causa/carpeta siempre y cuando no exista el id*/
int agregarDiligencia(struct Causa *carpetaInvestigativa, struct Diligencia *nuevaDiligencia) {
    if (buscarNodoDiligenciaPorId(carpetaInvestigativa->resolucionJudicial->diligencia, nuevaDiligencia->idDiligencia)) {
        return 0; /*Ya existe el id*/
    }
    carpetaInvestigativa->resolucionJudicial->diligencia = agregarNodoDiligencia(carpetaInvestigativa->resolucionJudicial->diligencia, nuevaDiligencia);
    return 1; /*Se agrega*/
}

/*Muestra todas las diligencias en orden, usamos IN-ORDEN*/
void mostrarDiligencias(struct NodoDiligencia *raiz) { /*IN-ORDEN*/
    if (raiz == NULL) return;
    mostrarDiligencias(raiz->izq); /*Primero: SubArbol de la izquierda*/
    printf("ID diligencia: %d |", raiz->datosDiligencia->idDiligencia); /*Segundo: Nodo actual*/
    if (raiz->datosDiligencia->prioridad == PRIORIDAD_URGENTE) {
        printf(" Prioridad: Urgente |");
    }
    if (raiz->datosDiligencia->prioridad == PRIORIDAD_ALTA) {
        printf(" Prioridad: Alta |");
    }
    if (raiz->datosDiligencia->prioridad == PRIORIDAD_MEDIA) {
        printf(" Prioridad: Media |");
    }
    if (raiz->datosDiligencia->prioridad == PRIORIDAD_BAJA) {
        printf(" Prioridad: Baja |");
    }
    printf(" Info: %s |",raiz->datosDiligencia->descripcion);
    if (raiz->datosDiligencia->estado == DILIGENCIA_PENDIENTE){
        printf(" Estado: Pendiente\n");
    }
    if (raiz->datosDiligencia->estado == DILIGENCIA_EN_PROCESO){
        printf(" Estado: En proceso\n");
    }
    if (raiz->datosDiligencia->estado == DILIGENCIA_TERMINADA){
        printf(" Estado: Cerrado\n");
    }
    mostrarDiligencias(raiz->der); /*Tercero: Subarbol de la izquierda*/
}

/*Muestra todas las diligencias con la prioridad que se indique, también usa IN-ORDEN*/
void mostrarDiligenciasPorPrioridad(struct NodoDiligencia *raiz, int prioridad) { /*IN-ORDEN*/
    if (raiz == NULL) {
        return;
    }
    mostrarDiligenciasPorPrioridad(raiz->izq, prioridad);
    if (raiz->datosDiligencia->prioridad == prioridad) {
        printf("ID diligencia: %d |", raiz->datosDiligencia->idDiligencia);
        printf(" Info: %s |",raiz->datosDiligencia->descripcion);
        printf(" Estado: ");
        if (raiz->datosDiligencia->estado == DILIGENCIA_PENDIENTE) {
            printf("Pendiente\n");
        }
        if (raiz->datosDiligencia->estado == DILIGENCIA_EN_PROCESO) {
            printf("En proceso\n");
        }
        if (raiz->datosDiligencia->estado == DILIGENCIA_TERMINADA) {
            printf("Teriminada\n");
        }
    }
    mostrarDiligenciasPorPrioridad(raiz->der, prioridad);
}


/*Mostrar todas las diligencias con el estado que se indique, tambien usa IN_ORDEN*/
void mostrarDiligenciasPorEstado(struct NodoDiligencia *raiz, int estado) { /*IN-ORDEN*/
    if (raiz == NULL) {
        return;
    }
    mostrarDiligenciasPorEstado(raiz->izq, estado);
    if (raiz->datosDiligencia->estado == estado) {
        printf("ID diligencia: %d |", raiz->datosDiligencia->idDiligencia);
        printf(" Info: %s |", raiz->datosDiligencia->descripcion);
        printf(" Prioridad: ");
        if (raiz->datosDiligencia->prioridad == PRIORIDAD_URGENTE) {
            printf("Urgente\n");
        }
        if (raiz->datosDiligencia->prioridad == PRIORIDAD_ALTA) {
            printf("Alta\n");
        }
        if (raiz->datosDiligencia->prioridad == PRIORIDAD_MEDIA) {
            printf("Media\n");
        }
        if (raiz->datosDiligencia->prioridad == PRIORIDAD_BAJA) {
            printf("Baja\n");
        }
    }
    mostrarDiligenciasPorEstado(raiz->der, estado);
}

/*Funcion para buscar usarndo el id que debe ser unico*/
struct NodoDiligencia *buscar(struct NodoDiligencia *arbol, struct NodoDiligencia **ant, int idBuscado) {
    int encontrado = 0;
    while (!encontrado && (arbol)) {
        if (arbol->datosDiligencia->idDiligencia == idBuscado) {
            encontrado = 1;
        }
        else {
            *ant = arbol;
            if (idBuscado < arbol->datosDiligencia->idDiligencia) {
                arbol = arbol->izq;
            }
            else
                arbol = arbol->der;
        }
    }
    return arbol;
}

/*Determina si el nodo es una hoja o no*/
int esHoja(struct NodoDiligencia *ptr) {
    if (!ptr->der && !ptr->izq) {
        return 1;
    }
    return 0;
}

/*Para borrar nodo del arbol de diligencias por ID*/
void borrar(struct NodoDiligencia **abb, int idBuscado) {
    struct NodoDiligencia *padre = NULL, *actual = NULL, *nodo = NULL;
    struct Diligencia *aux;
    actual = buscar(*abb, &padre, idBuscado);
    while (actual) {
        if (esHoja(actual)) {
            if (padre) {
                if (padre->der == actual) {
                    padre->der = NULL;
                }
                else
                    padre->izq = NULL;
            }
            else {
                *abb = NULL; /*Se elimina la raiz*/
            }
            free(actual->datosDiligencia);
            free(actual);
            actual = NULL;
            return;
        }
        else {
            padre = actual;
            if (actual->der) {
                /*buscar nodo a la izquierda del subarbol derecho*/
                nodo = actual->der;
                while (nodo->izq) {
                    padre = nodo;
                    nodo = nodo->izq;
                }
            }
            else {
                /*BUSCAR NODO A LA DERECHA DEL SUBARBOL IZQUIERDO*/
                nodo = actual->izq;
                while (nodo->der) {
                    padre = nodo;
                    nodo = nodo->der;
                }
            }
            /*intercambio*/
            aux = actual->datosDiligencia;
            actual->datosDiligencia = nodo->datosDiligencia;
            nodo->datosDiligencia = aux;
            actual = nodo;
        }
    }
}

/*=============================================FUNCION DECLARACIONES=====================================================*/

/*Para mostrar una declaracion*/
void mostrarDeclaracion(struct Archivo *declaracion) {
    printf("Rut autor: %s | %s\n", declaracion->rut, mostrarEstadoDocumento(declaracion->estadoDocumento));
    printf("Descripcion: %s\n\n", declaracion->descripcion);
}

/*Para mostrar una declaracion segun el estado que se indique*/
void mostrarDeclaracionesPorEstado(struct Causa *causa, int estadoDocumento) {
    int indice;
    struct NodoDocumento *rec;
    rec = causa->documentos;
    indice = 1;
    while (rec != NULL) {
        if (rec->documentos->tipo == TIPO_DECLARACION && rec->documentos->estadoDocumento == estadoDocumento) {
            printf("Declaracion #%d\n", indice ++);
            mostrarDeclaracion(rec->documentos);
        }
        rec = rec->sig;
    }
    if (indice == 1) {
        printf("No existen declaraciones con estado %s\n\n", mostrarEstadoDocumento(estadoDocumento));
    }
}

/*Esta funcion es para modificar el estado de una declaracion, se debe buscar por rut*/
void modificadorEstadoDeclaraciones(struct Causa *causa, char *rut) {
    int opcion, indice;
    struct NodoDocumento *rec;
    rec = causa->documentos;
    indice = 1;
    while (rec != NULL) {
        if (rec->documentos->tipo == TIPO_DECLARACION && strcmp(rec->documentos->rut, rut) == 0) {
            printf("Declaracion #%d", indice ++);
            mostrarDeclaracion(rec->documentos);
            do {
                printf("Desea modificar el estado (Activo/Inactivo) del archivo?\n\n");
                printf("1. Si\n");
                printf("2. No\n\n");
                printf("Seleccione una opcion: ");
                if (scanf("%d", &opcion) != 1) {
                    printf("Error, debe ingresar un numero\n\n");
                    while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                    opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                    continue;
                }
                if (opcion != 1 && opcion != 2) {
                    printf("Opcion invalida, intentelo nuevamente\n\n");
                }
            } while (opcion != 1 && opcion != 2);
            if (opcion == 1) {
                if (rec->documentos->estadoDocumento == ARCHIVO_ACTIVO) {
                    rec->documentos->estadoDocumento = ARCHIVO_INACTIVO;
                    printf("El estado del archivo ahora es inactivo\n\n");
                }
                else {
                    rec->documentos->estadoDocumento = ARCHIVO_ACTIVO;
                    printf("El estado del archivo ahora es activo\n\n");
                }
            }
        }
        rec = rec->sig;
    }
    printf("Todas las declaraciones del interviniente fueron actualizadas\n\n");
}

/*Para mostrar las declaraciones que estan asociadas a un rut*/
void consultarDeclaracionesPorRUT(struct Causa *carpetaInvestigativa) {
    int cantDeclaraciones = 0;
    char *rut;
    struct NodoDocumento *rec;
    struct Archivo *documento;

    rut = auxStread("Ingrese el RUT a consultar: ");
    rec = carpetaInvestigativa->documentos;

    while (rec != NULL) {
        documento = rec->documentos;
        if (documento->tipo == TIPO_DECLARACION && strcmp(documento->rut, rut) == 0) {
            cantDeclaraciones ++;
            printf("Declaracion %d\n", cantDeclaraciones);
            mostrarDeclaracion(rec->documentos);
        }
        rec = rec->sig;
    }
    if (cantDeclaraciones == 0) {
        printf("No se encontraron declaraciones asociadas al RUT\n\n");
    }
    free(rut);
}

/*==============================================FUNCIONES PRUEBA======================================================*/

/*Para mostrar una prueba*/
void mostrarPrueba(struct Archivo *prueba) {
    printf("%s\n", mostrarEstadoDocumento(prueba->estadoDocumento));
    printf("Descripcion: %s\n\n", prueba->descripcion);
}

/*Para mostrar pruebas segun estado, ya sea activo o inactivo*/
void mostrarPruebasPorEstado(struct Causa *causa, int estadoDocumento) {
    int indice;
    struct NodoDocumento *rec;
    rec = causa->documentos;
    indice = 1;
    while (rec != NULL) {
        if (rec->documentos->tipo == TIPO_PRUEBA && rec->documentos->estadoDocumento == estadoDocumento) {
            printf("Prueba #%d\n", indice ++);
            mostrarPrueba(rec->documentos);
        }
        rec = rec->sig;
    }
    if (indice == 1) {
        printf("No existen pruebas con estado %s\n\n", mostrarEstadoDocumento(estadoDocumento));
    }
}

/*Para modificar el estado de las pruebas, ya sea activo o inactivo*/
void modificarEstadoPruebas(struct Causa *causa) {
    int opcion, indice;
    struct NodoDocumento *rec;
    rec = causa->documentos;
    indice = 1;
    while (rec != NULL) {
        if (rec->documentos->tipo == TIPO_PRUEBA) {
            printf("Prueba #%d\n", indice ++);
            mostrarPrueba(rec->documentos);
        }
        do {
            printf("Desea modificar el estado (Activo/Inactivo) del archivo?\n\n");
            printf("1. Si\n");
            printf("2. No\n\n");
            printf("Seleccione una opcion: ");
            if (scanf("%d", &opcion) != 1) {
                printf("Error, debe ingresar un numero\n\n");
                while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                continue;
            }
            if (opcion != 1 && opcion != 2) {
                printf("Opcion invalida, intentelo nuevamente\n\n");
            }
        } while (opcion != 1 && opcion != 2);
        if (opcion == 1) {
            if (rec->documentos->estadoDocumento == ARCHIVO_ACTIVO) {
                rec->documentos->estadoDocumento = ARCHIVO_INACTIVO;
                printf("El estado del archivo ahora es inactivo\n\n");
            }
            else {
                rec->documentos->estadoDocumento = ARCHIVO_ACTIVO;
                printf("El estado del archivo ahora es activo\n\n");
            }
        }
        rec = rec->sig;
    }
    printf("Todas las pruebas fueron actualizadas\n\n");
}

/*==========================================FUNCIONES DOCUMENTOS======================================================*/

/*Para agregar un documento, declaracion, prueba, etc*/
void agregarDocumento(struct Causa *carpetaInvestigativa, struct Archivo *archivo) {
    struct NodoDocumento *nuevoNodo;
    struct NodoDocumento *rec;
    nuevoNodo = (struct NodoDocumento *)malloc(sizeof(struct NodoDocumento));
    if (nuevoNodo == NULL) {
        return;
    }
    nuevoNodo->documentos = archivo;
    nuevoNodo->sig = NULL;
    if (carpetaInvestigativa->documentos == NULL) {
        carpetaInvestigativa->documentos = nuevoNodo;
    }
    else {
        rec = carpetaInvestigativa->documentos;
        while (rec->sig) rec = rec->sig;
        rec->sig = nuevoNodo;
    }
}

/*Para crear un documento, como una declaracion, prueba, etc*/
struct Archivo *crearDocumento(char *rut, int tipo, char *descripcion, int estadoDocumento) {
    struct Archivo *archivo;
    archivo = (struct Archivo *)malloc(sizeof(struct Archivo));
    if (archivo == NULL) {
        return NULL;
    }
    archivo->rut = auxStrdup(rut);
    archivo->tipo = tipo;
    archivo->descripcion = auxStrdup(descripcion);
    archivo->estadoDocumento = estadoDocumento;
    return archivo;
}

/*===============================================FUNCIONES DECISION===================================================*/

/*Para crear una decision*/
struct Archivo *crearDecision(char *rut, int tipo, char *descripcion) {
    struct Archivo *nuevaDecision;
    nuevaDecision = (struct Archivo *)malloc(sizeof(struct Archivo));
    if (nuevaDecision == NULL) {
        return NULL;
    }
    nuevaDecision->rut = auxStrdup(rut);
    nuevaDecision->tipo = tipo;
    nuevaDecision->descripcion = auxStrdup(descripcion);
    return nuevaDecision;
}

/*Para agregar una decision a la resolucion judicial*/
void agregarDecision(struct ResolucionJudicial *resolucionJudicial, struct Archivo *nuevaDecision) {
    if (resolucionJudicial == NULL || nuevaDecision == NULL) {
        return;
    }
    if (resolucionJudicial->cantidadDecisiones >= MAX_DECISIONES) {
        printf("No se pueden agregar más decisiones. Límite alcanzado.\n");
        return;
    }
    resolucionJudicial->decisiones[resolucionJudicial->cantidadDecisiones] = nuevaDecision;
    resolucionJudicial->cantidadDecisiones ++;
}

/*Para mostrar una decision*/
void mostrarDecision(struct Archivo *decision, int numero) {
    if (decision == NULL) {
        return;
    }
    printf("Decision %d\n", numero);
    if (strcmp(decision->rut, "0") == 0) {
        printf("No aplica | ");
    }
    else {
        printf("RUT: %s |", decision->rut);
    }
    printf(" Descripcion: %s | Tipo: %s\n\n", decision->descripcion, mostrarTipoDecision(decision->tipo));
}

/*Para mostrar todas las decisiones*/
void mostrarTodasDecisiones(struct ResolucionJudicial *resolucionJudicial) {
    int i;
    if (resolucionJudicial == NULL || resolucionJudicial->cantidadDecisiones == 0) {
        printf("No hay decisiones registradas\n");
        return;
    }
    ordenamientoBurbuja(resolucionJudicial->decisiones, resolucionJudicial->cantidadDecisiones); /*TESTEANDO*/
    printf("Lista de Decisiones:\n\n");
    for (i = 0 ; i < resolucionJudicial->cantidadDecisiones ; i ++) {
        mostrarDecision(resolucionJudicial->decisiones[i], i + 1);
    }
}

/*Para mostrar todas las decisiones asociadas a unr rut si es que lo esta*/
void mostrarDecisionesPorRut(struct ResolucionJudicial *resolucionJudicial, char *rut) {
    int i, encontradas = 0;
    struct Archivo *decision;
    if (resolucionJudicial == NULL || resolucionJudicial->cantidadDecisiones == 0) {
        printf("No hay decisiones registradas\n\n");
        return;
    }
    for (i = 0 ; i < resolucionJudicial->cantidadDecisiones ; i ++) {
        decision = resolucionJudicial->decisiones[i];
        if (decision && decision->rut && strcmp(decision->rut, rut) == 0) {
            mostrarDecision(decision, i + 1);
            encontradas ++;
        }
    }
    if (encontradas == 0) {
        printf("No hay decisiones registradas para ese RUT\n\n");
    }
}

/*Aca uso el ordenamiento y la busqueda, asi obtenemos la ultima decision ingresada asociada al rut*/
void mostrarUltimaDecisionPorRut(struct ResolucionJudicial *resolucionJudicial, char *rut) {
    if (resolucionJudicial == NULL || resolucionJudicial->cantidadDecisiones == 0) {
        printf("No hay decisiones registradas\n\n");
        return;
    }
    ordenamientoBurbuja(resolucionJudicial->decisiones, resolucionJudicial->cantidadDecisiones);
    busquedaSecuencial(resolucionJudicial->decisiones, resolucionJudicial->cantidadDecisiones, rut);
}

/*============================================FUNCIONES SENTENCIAS====================================================*/

/*Para crear una sentencia*/
struct Archivo *crearSentencia(char *rut, int instancia, char *descripcion,int sentencia) {
    struct Archivo *sentenciaNueva;
    sentenciaNueva = (struct Archivo *)malloc(sizeof(struct Archivo));
    if (sentenciaNueva == NULL) {
        return NULL;
    }
    sentenciaNueva->rut = auxStrdup(rut);
    sentenciaNueva->tipo = instancia;
    sentenciaNueva->descripcion = auxStrdup(descripcion);
    sentenciaNueva->estadoDocumento = sentencia;
    return sentenciaNueva;
}

/*Para agregar una sentencia a las resoluciones judiciales*/
void agregarSentencia(struct ResolucionJudicial *resolucionJudicial, struct Archivo *nuevaSentencia) {
    if (resolucionJudicial == NULL || nuevaSentencia == NULL) {
        return;
    }
    resolucionJudicial->sentencias[resolucionJudicial->cantidadSentencias] = nuevaSentencia;
    resolucionJudicial->cantidadSentencias ++;
}

/*Para mostrar las sentencias ingresadas, estas pueden ser 3*/
void mostrarSentencias(struct ResolucionJudicial *resolucionJudicial) {
    int i;
    struct Archivo *sentencia;
    if (resolucionJudicial == NULL || resolucionJudicial->cantidadSentencias == 0) {
        printf("No hay sentencias registradas\n\n");
        return;
    }
    printf("===== SENTENCIAS REGISTRADAS =====\n\n");
    for (i = 0; i < resolucionJudicial->cantidadSentencias ; i++) {
        sentencia = resolucionJudicial->sentencias[i];
        if (sentencia != NULL) {
            printf("Sentencia de %s:", mostrarInstancia(resolucionJudicial->sentencias[i]->tipo));
            printf(" %s\n", mostrarSentencia(resolucionJudicial->sentencias[i]->estadoDocumento));
            printf("RUT: %s\n",sentencia->rut);
            printf("Descripcion: %s\n\n",sentencia->descripcion);
        }
    }
}

/*===============================================FUNCIONES MEDIDAS====================================================*/

/*Para mostrar una medida*/
void mostrarMedida(struct Archivo *medida) {
    printf("RUT: %s | Medida: %s, %s | Estado: %s\n", medida->rut, mostrarTipoArchivo(medida->tipo), medida->descripcion, mostrarEstadoDocumento(medida->estadoDocumento));
}

/*Para mostrar todas las medidas*/
void mostrarTodoMedidas(struct ResolucionJudicial *resolucionJudicial) {
    struct NodoMedida *medida;
    medida = resolucionJudicial->medidas;
    if (medida == NULL) {
        printf("No existen medidas registradas\n");
    }
    while (medida != NULL) {
        mostrarMedida(medida->medida);
        medida = medida->sig;
    }
}

/*Mostrar las medidas asociadas a un rut*/
void mostrarMedidaPorRut(struct ResolucionJudicial *resolucionJudicial, char *rut) {
    struct NodoMedida *medida;
    medida = resolucionJudicial->medidas;
    if (medida == NULL) {
        printf("No existen medidas asociadas a este RUT\n");
    }
    while (medida != NULL) {
        if (strcmp(medida->medida->rut, rut) == 0) {
            mostrarMedida(medida->medida);
        }
        medida = medida->sig;
    }
}

/*Para modificar el estado de una medida*/
void editarEstadoMedida(struct ResolucionJudicial *resolucionJudicial, char *rut) {
    struct NodoMedida *rec;
    int nuevaOpcion;
    int encontrada = 0;
    if (!resolucionJudicial || !rut) {
        printf("Error: parámetros invalidos.\n");
        return;
    }
    rec = resolucionJudicial->medidas;

    while (rec != NULL) {
        if (rec->medida != NULL && rec->medida->rut != NULL && strcmp(rec->medida->rut, rut) == 0) {
            encontrada = 1;
            printf("Medida encontrada:\n");
            printf("RUT: %s | Tipo: %s | Descripcion: %s | Estado actual: ", rec->medida->rut, mostrarTipoArchivo(rec->medida->tipo), rec->medida->descripcion);
            if (rec->medida->estadoDocumento == ARCHIVO_ACTIVO) {
                printf("Activa\n\n");
            } else {
                printf("Inactiva\n\n");
            }
            do {
                printf("Seleccione el nuevo estado:\n");
                printf("1. Activa\n");
                printf("0. Inactiva\n\n");
                printf("Seleccion una opcion: ");
                if (scanf("%d", &nuevaOpcion) != 1) { /*Valida que sea un numero*/
                    while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                    nuevaOpcion = -1;
                }
                if (nuevaOpcion != ARCHIVO_ACTIVO && nuevaOpcion != ARCHIVO_INACTIVO) {
                    printf("Opcion invalida, intente nuevamente\n\n");
                }
            } while (nuevaOpcion != ARCHIVO_ACTIVO && nuevaOpcion != ARCHIVO_INACTIVO);

            rec->medida->estadoDocumento = nuevaOpcion;
            printf("Estado actualizado correctamente\n\n");
        }
        rec = rec->sig;
    }

    if (!encontrada) {
        printf("No se encontro una medida con ese RUT\n\n");
    }
}

/*Para agregar une medida ya sea cautelar o de proteccion*/
void agregarMedida (struct ResolucionJudicial *resolucionJudicial, struct Archivo *medida) {
    struct NodoMedida *nuevoNodo;
    struct NodoMedida *rec;
    nuevoNodo = (struct NodoMedida *)malloc(sizeof(struct NodoMedida));
    if (nuevoNodo == NULL) {
        return;
    }
    nuevoNodo->medida = medida;
    nuevoNodo->sig = NULL;
    if (resolucionJudicial->medidas == NULL) {
        resolucionJudicial->medidas = nuevoNodo;
    }
    else {
        rec = resolucionJudicial->medidas;
        while (rec->sig != NULL) {
            rec = rec->sig;
        }
        rec->sig = nuevoNodo;
    }
}

/*Para crear una medida*/
struct Archivo *crearMedida (char *rut, int tipo, char *descripcion, int estado) {
    struct Archivo *nuevaMedida;
    nuevaMedida = (struct Archivo *)malloc(sizeof(struct Archivo));
    if (nuevaMedida == NULL) {
        return NULL;
    }
    nuevaMedida->rut = auxStrdup(rut);
    nuevaMedida->tipo = tipo;
    nuevaMedida->descripcion = auxStrdup(descripcion);
    nuevaMedida->estadoDocumento = estado;
    return nuevaMedida;
}

/*==============================================FUNCIONES INTERVINIENTES==============================================*/

/*Revisa en la lista de los intervinientes, si es que hay un condenado*/
int tieneCondenado(struct NodoInterviniente *listaIntervinientes) {
    struct Interviniente *imputado;
    while (listaIntervinientes != NULL) {
        imputado = listaIntervinientes->intervinientes;
        if (imputado->rol == ROL_IMPUTADO && imputado->estadoProcesal == ESTADO_PROCESAL_CONDENADO) {
            return 1;
        }
        listaIntervinientes = listaIntervinientes->sig;
    }
    return 0;
}

/*Funcion Mostrar: Para mostrar un interviniente de la lista*/
void mostrarInterviniente (struct Interviniente *interviniente) {
    printf("RUT: %s | Rol: %s | Estado Procesal: %s\n", interviniente->rut, mostrarRolInterviniente(interviniente->rol), mostrarEstadoProcesal(interviniente->estadoProcesal));
}

/*Funcion Mostrar: Para mostrar todos los intervinientes en la lista*/
void mostrarTodoIntervinientes (struct Causa *carpetaInvestigativa) {
    struct NodoInterviniente *rec, *head;
    rec = carpetaInvestigativa->intervinientes;
    head = carpetaInvestigativa->intervinientes;
    do {
        mostrarInterviniente(rec->intervinientes);
        rec = rec->sig;
    } while (rec != head);
    printf("\n");
}

/*Funcion Buscar: Para buscar en la lista de intervinientes uno especifico por rut*/
struct Interviniente *buscarIntervinientePorRUT (struct Causa *carpetaInvestigativa, char *rut) {
    struct NodoInterviniente *rec, *head;
    rec = carpetaInvestigativa->intervinientes;
    head = carpetaInvestigativa->intervinientes;
    do {
        if (strcmp(rec->intervinientes->rut, rut) == 0) {
            return rec->intervinientes;
        }
        rec = rec->sig;
    } while (rec != head);
    return NULL;
}

/*Funcion Agregar: Para agregar el struct invterviniente previamente creado a la lista circular de intervinientes*/
void agregarInterviniente (struct Causa *carpetaInvestigativa, struct Interviniente *interviniente) {
    struct NodoInterviniente *nuevoNodo;
    struct NodoInterviniente *rec;
    nuevoNodo = (struct NodoInterviniente *)malloc(sizeof(struct NodoInterviniente));
    if (nuevoNodo == NULL) {
        return;
    }
    nuevoNodo->intervinientes = interviniente;
    if (carpetaInvestigativa->intervinientes == NULL) {
        nuevoNodo->sig = nuevoNodo;
        carpetaInvestigativa->intervinientes = nuevoNodo;
    }
    else {
        rec = carpetaInvestigativa->intervinientes;
        while (rec->sig != carpetaInvestigativa->intervinientes) {
            rec = rec->sig;
        }
        rec->sig = nuevoNodo;
        nuevoNodo->sig = carpetaInvestigativa->intervinientes;
    }
}

/*Funcion Crear: Para la creacion del struct interviniente, usando rut y rol (Imputado, Fiscal, Denunciante, etc.)*/
struct Interviniente *crearInterviniente(char *rut, int rol, int estadoProcesal) {
    struct Interviniente *interviniente;
    interviniente = (struct Interviniente *)malloc(sizeof(struct Interviniente));
    if (interviniente == NULL) {
        return NULL;
    }
    interviniente->rut = auxStrdup(rut);
    interviniente->estadoProcesal = estadoProcesal;
    interviniente->rol = rol;
    return interviniente;
}

/*==================================================FUNCIONES CAUSA===================================================*/

/*Determina si es una causa cerrada*/
int esCausaCerrada(struct Denuncia *denuncia) {
    if (denuncia == NULL) {
        return 0;
    }
    if (denuncia->carpetaInvestigativa && denuncia->carpetaInvestigativa->estadoCausa == CERRADA) {
        return 1;
    }
    return 0;
}

/*Para crear una carpeta investigativa*/
struct Causa *crearCarpetaInvestigativa(struct Denuncia *denuncia) {
    int i;
    struct Causa *carpetaInvestigativa;
    if (denuncia == NULL) {
        return NULL;
    }
    carpetaInvestigativa = (struct Causa *)malloc(sizeof(struct Causa));
    if (carpetaInvestigativa == NULL) {
        return NULL;
    }
    carpetaInvestigativa->RUC = auxStrdup(denuncia->RUC); /*Puede que sea necesario nose estoy viendo*/
    carpetaInvestigativa->clave = NULL;
    carpetaInvestigativa->estadoCausa = EN_INVESTIGACION;
    carpetaInvestigativa->documentos = NULL;
    carpetaInvestigativa->intervinientes = NULL;

    /*PARA RESOLUCION JUDICIAL*/
    carpetaInvestigativa->resolucionJudicial = (struct ResolucionJudicial *)malloc(sizeof(struct ResolucionJudicial));
    if (carpetaInvestigativa->resolucionJudicial == NULL) {
        free(carpetaInvestigativa->RUC);
        free(carpetaInvestigativa);
        return NULL;
    }

    carpetaInvestigativa->resolucionJudicial->medidas = NULL;
    carpetaInvestigativa->resolucionJudicial->diligencia = NULL;
    carpetaInvestigativa->resolucionJudicial->cantidadDecisiones = 0;
    carpetaInvestigativa->resolucionJudicial->cantidadSentencias = 0;

    for ( i = 0 ; i < MAX_DECISIONES; i ++) {
        carpetaInvestigativa->resolucionJudicial->decisiones[i] = NULL;
    }
    for (i = 0 ; i < 3 ; i ++) {
        carpetaInvestigativa->resolucionJudicial->sentencias[i] = NULL;
    }
    denuncia->carpetaInvestigativa = carpetaInvestigativa;
    return carpetaInvestigativa;
}

/*==============================================FUNCIONES DENUNCIA====================================================*/

/*Para mostrar una denuncia*/
void mostrarDenuncia(struct Denuncia *denuncia) {
    printf("RUC: %s\n", denuncia->RUC);
    printf("Estado: %s\n", mostrarEstadoCausa(obtenerEstadoDenuncia(denuncia)));
    printf("Descripcion: %s\n", denuncia->descripcion);
    printf("Fecha: %s\n", denuncia->fecha);
    printf("\n");
}

/*Para mostrar denuncias con el estado indicado*/
void mostrarDenunciaPorEstadoDenuncia(struct Fiscalia *fiscalia, int estadoDenuncia) {
    struct NodoDenuncia *rec;
    int existe = 0;
    rec = fiscalia->denuncias;
    printf("Denuncias con ese estado:\n\n");
    while (rec != NULL) {
        if (obtenerEstadoDenuncia(rec->denuncia) == estadoDenuncia) {
            printf("DENUNCIA #%d\n\n", existe + 1);
            mostrarDenuncia(rec->denuncia);
            existe ++;
        }
        rec = rec->sig;
    }
    if (existe == 0) {
        printf("No se encontraron denuncias con ese estado\n\n");
    }
}

/*Para mostrar una denuncia por RUC*/
void mostrarDenunciaPorRUC(struct Fiscalia *fiscalia, const char *rucBuscado) {
    struct NodoDenuncia *rec;
    int existen = 0;
    rec = fiscalia->denuncias;
    while (rec != NULL) {
        if (strcmp(rec->denuncia->RUC, rucBuscado) == 0) {
            mostrarDenuncia(rec->denuncia);
            existen = 1;
        }
        rec = rec->sig;
    }
    if (existen == 0) {
        printf("No existe denuncia con ese RUC\n\n");
    }
}

/*Para buscar una denuncia por RUC*/
struct Denuncia *buscarDenunciaPorRUC(struct Fiscalia *fiscalia, char *RUCBuscado) {
    struct NodoDenuncia *rec;
    rec = fiscalia->denuncias;
    while (rec != NULL) {
        if (strcmp(rec->denuncia->RUC, RUCBuscado) == 0) {
            return rec->denuncia;
        }
        rec = rec->sig;
    }
    return NULL;
}

/*Para agregar una denuncia*/
void agregarDenuncia(struct Fiscalia *fiscalia, struct Denuncia *denuncia) {
    struct NodoDenuncia *rec;
    struct NodoDenuncia *nuevoNodo;
    nuevoNodo = (struct NodoDenuncia *)malloc(sizeof(struct NodoDenuncia));
    if (nuevoNodo == NULL) {
        return;
    }
    nuevoNodo->denuncia = denuncia;
    nuevoNodo->sig = NULL;
    if (fiscalia->denuncias == NULL) {
        fiscalia->denuncias = nuevoNodo;
    }
    else {
        rec = fiscalia->denuncias;
        while (rec->sig) rec = rec->sig;
        rec->sig = nuevoNodo;
    }
}

/*Para crear una denuncia*/
struct Denuncia *crearDenuncia(char *RUC, char *descripcion, char *fecha) {
    struct Denuncia *denuncia;
    denuncia = (struct Denuncia *)malloc(sizeof(struct Denuncia));
    if (denuncia == NULL) {
        return NULL;
    }
    denuncia->RUC = auxStrdup(RUC);
    denuncia->descripcion = auxStrdup(descripcion);
    denuncia->fecha = auxStrdup(fecha);
    denuncia->denunciante = NULL;
    denuncia->fiscal = NULL;
    denuncia->carpetaInvestigativa = NULL;
    denuncia->estadoSinCarpeta = ARCHIVADA_PROVISIONALMENTE;
    return denuncia;
}

/*--------------------------------------------------FUNCIONES EXTRAS--------------------------------------------------*/

/*Mostrar cuantas veces una persona ha sido victima*/
void mostrarVecesVictima(struct Fiscalia *fiscalia) {
    char *rut;
    int contador = 0;
    struct NodoDenuncia *nodoDenuncia;
    struct Denuncia *denuncia;
    struct Causa *causa;
    struct NodoInterviniente *rec, *head;

    rut = auxStread("Ingrese el RUT que desea consultar como victima: ");
    nodoDenuncia = fiscalia->denuncias;

    while (nodoDenuncia != NULL) {
        denuncia = nodoDenuncia->denuncia;
        if (denuncia != NULL && denuncia->carpetaInvestigativa != NULL) {
            causa = denuncia->carpetaInvestigativa;
            rec = causa->intervinientes;
            if (rec != NULL) {
                head = rec;
                do {
                    if (rec->intervinientes != NULL &&
                        rec->intervinientes->rol == ROL_VICTIMA &&
                        strcmp(rec->intervinientes->rut, rut) == 0) {
                        contador++;
                        }
                    rec = rec->sig;
                } while (rec != NULL && rec != head);
            }
        }
        nodoDenuncia = nodoDenuncia->sig;
    }

    printf("La persona con RUT %s ha sido victima en %d causa(s).\n", rut, contador);
    free(rut);
}

/*Mostrar tasa de causas cerradas, cuantas son condenatorias*/
void imprimirReporteCausasCerradas(int total, int condenadas) {
    float tasa;
    printf("\n===== REPORTE DE CAUSAS CERRADAS =====\n");
    printf("Total de causas cerradas: %d\n", total);
    printf("Causas con sentencia condenatoria: %d\n", condenadas);
    if (total > 0) {
        tasa = ((float)condenadas / (float)total) * 100.0f; /*ERROR 01: Double to float, possible loss of data*/
        printf("Tasa de causas condenatorias: %.2f%%\n", tasa);
    } else {
        printf("No hay causas cerradas registradas.\n");
    }
}

/*Relacionada con la funcion de arriba*/
void generarReporteCausasCerradas(struct Fiscalia *fiscalia) {
    int totalCausasCerradas = 0;
    int causasCondenatorias = 0;
    struct NodoDenuncia *actual;
    struct Denuncia *denuncia;
    struct Causa *causa;
    actual = fiscalia->denuncias;
    while (actual != NULL) {
        denuncia = actual->denuncia;
        if (esCausaCerrada(denuncia)) {
            causa = denuncia->carpetaInvestigativa;
            totalCausasCerradas++;
            if (tieneCondenado(causa->intervinientes)) {
                causasCondenatorias++;
            }
        }
        actual = actual->sig;
    }
    imprimirReporteCausasCerradas(totalCausasCerradas, causasCondenatorias);
}

/*Reporte General, funciona pero hay que modificarla para que se vea bien*/
void reporteGeneral(struct Fiscalia *fiscalia) {
    int cantidadIntervinientes;
    struct NodoDenuncia *recDenuncias;
    struct NodoInterviniente *recInterviniente, *head;
    printf("===== REPORTE GENERAL DE LAS DENUNCIAS REGISTRADAS =====\n\n");
    printf("%-6s %-12s %-20s %-3s %-6s\n", "RUC", "Fecha", "Estado Procesal", "RUT Fiscal", "Cantidad Intervinientes");
    recDenuncias = fiscalia->denuncias;
    while (recDenuncias != NULL) {
        cantidadIntervinientes = 0;
        recInterviniente = recDenuncias->denuncia->carpetaInvestigativa->intervinientes;
        head = recDenuncias->denuncia->carpetaInvestigativa->intervinientes;
        do {
            cantidadIntervinientes ++;
            recInterviniente = recInterviniente->sig;
        } while (recInterviniente != head);
        printf("%-6s %-6s %-6s %-6s %-6d", recDenuncias->denuncia->RUC, recDenuncias->denuncia->fecha, mostrarEstadoCausa(obtenerEstadoDenuncia(recDenuncias->denuncia)), recDenuncias->denuncia->fiscal->rut, cantidadIntervinientes);
        recDenuncias = recDenuncias->sig;
    }
    printf("\n\n");
}

/*========================================FUNCIONES REPORTE CAUSAS ABIERTAS===========================================*/

/*Para contar el total de denuncias registradas*/
int contarTotalDenuncias(struct Fiscalia *fiscalia) {
    struct NodoDenuncia *actual;
    int total = 0;
    actual = fiscalia->denuncias;
    while (actual != NULL) {
        total++;
        actual = actual->sig;
    }
    return total;
}

/*Para contar las causas en una investigacion que tengan el estado causal: en investigacion*/
int contarCausasEnInvestigacion(struct Fiscalia *fiscalia) {
    int enInvestigacion = 0;
    struct NodoDenuncia *actual;
    actual = fiscalia->denuncias;
    while (actual != NULL) {
        if (actual->denuncia != NULL && obtenerEstadoDenuncia(actual->denuncia) == EN_INVESTIGACION){
            enInvestigacion ++;
        }
        actual = actual->sig;
    }
    return enInvestigacion;
}

/*Para contar las causas en una investigacion que tengan el estado causal: en juicio*/
int contarCausasEnJuicio(struct Fiscalia *fiscalia) {
    int enJuicio = 0;
    struct NodoDenuncia *actual;
    actual = fiscalia->denuncias;
    while (actual != NULL) {
        if (actual->denuncia != NULL && obtenerEstadoDenuncia(actual->denuncia) == EN_JUICIO){
            enJuicio ++;
        }
        actual = actual->sig;
    }
    return enJuicio;
}

/*Para generar un reporte de las causas abiertas*/
void reporteCausasAbiertas(struct Fiscalia *fiscalia) {
    float porcentajeInvestigacion, porcentajeJuicio;
    int total, enInvestigacion, enJuicio;
    if (fiscalia == NULL || fiscalia->denuncias == NULL) {
        printf("No hay denuncias registradas\n\n");
        return;
    }
    printf("===== REPORTE DE CAUSAS ABIERTAS =====\n\n");
    total = contarTotalDenuncias(fiscalia);
    printf("Total de denuncias registradas: %d\n\n",total);
    if (total > 0) {
        enInvestigacion = contarCausasEnInvestigacion(fiscalia);
        if (enInvestigacion > 0) {
            porcentajeInvestigacion = ((float)enInvestigacion / (float)total) * 100.0f; /*Corregido: int to float*/
            printf("Total de causas en investigacion: %d (%.2f %%)\n", enInvestigacion, porcentajeInvestigacion);
        }
        else {
            printf("Total de causas en investigacion: 0 (0.00 %%)\n\n");
        }
        enJuicio = contarCausasEnJuicio(fiscalia);
        if (enJuicio > 0) {
            porcentajeJuicio = ((float)enJuicio / (float)total) * 100.0f; /*Corregido: int to float*/
            printf("Total de causas en juicio: %d (%.2f %%)\n\n", enJuicio, porcentajeJuicio);
        }
        else {
            printf("Total de causas en juicio: 0 (0.00 %%)\n\n");
        }
    }else {
        printf("No hay denuncias registradas, no se puede calcular porcentaje\n\n");
    }
}

/*=================================FUNCIONES REPORTE MEDIDAS DE PROTECCION ACTIVAS====================================*/

/*Funcion para dar un reporte de las medidas de proteccion que se encuentran activas*/
void reporteMedidasProteccionActivas(struct Fiscalia *fiscalia) {
    struct NodoDenuncia *nodoDenuncia;
    struct Denuncia *denuncia;
    struct NodoMedida *medida;
    struct Archivo *archivo;
    int contadorActivas = 0, contadorInactivas = 0, total;
    printf("===== REPORTE DE MEDIDAS DE PROTECCION ACTIVAS =====\n\n");
    nodoDenuncia = fiscalia->denuncias;
    while (nodoDenuncia != NULL) {
        denuncia = nodoDenuncia->denuncia;
        if (denuncia->carpetaInvestigativa && denuncia->carpetaInvestigativa->resolucionJudicial) {
            medida = denuncia->carpetaInvestigativa->resolucionJudicial->medidas;
            while (medida != NULL) {
                archivo = medida->medida;
                if (archivo->tipo == TIPO_MEDIDA_PROTECCION && archivo->estadoDocumento == ARCHIVO_ACTIVO) {
                    contadorActivas++;
                    printf("Medida %d:\n", contadorActivas);
                    printf("RUC Denuncia: %s\n", denuncia->RUC);
                    printf("Descripcion: %s\n", archivo->descripcion);
                    printf("Estado: Activa\n\n");
                }
                if (archivo->tipo == TIPO_MEDIDA_PROTECCION && archivo->estadoDocumento == ARCHIVO_INACTIVO) {
                    contadorInactivas ++;
                }
                medida = medida->sig;
            }
        }
        nodoDenuncia = nodoDenuncia->sig;
    }
    total = contadorActivas + contadorInactivas;
    if (total > 0) {
        printf("Total de medidas de proteccion: %d\n", total);
        printf("Cantidad activas: %d (%.2f %%)\n", contadorActivas, ((float)contadorActivas / (float)total) * 100.0f); /*Corregido: int to float*/
        printf("Cantidad inactivas: %d (%.2f %%)\n\n", contadorInactivas, ((float)contadorInactivas / (float)total) * 100.0f); /*Corregido: int to float*/
    }
    if (contadorActivas == 0) {
        printf("No se encontraron medidas de proteccion activas\n\n");
    }
}

/*======================================FUNCIONES REPORTES SENTENCIAS=================================================*/

/*Para imprimir las sentencia condenatoria*/
void imprimirSentenciaCondenatoria(struct Archivo *sentencia, struct Denuncia *denuncia, int numero) {
    printf("Sentencia Condenatoria #%d:\n", numero + 1);
    printf("RUC Denuncia: %s\n", denuncia->RUC);
    printf("RUT Involucrado: %s\n", sentencia->rut);
    printf("Descripcion: %s\n", sentencia->descripcion);
    printf("-------------------------------------------\n");
}

/*Verifica si es una sentencia condenatoria*/
int esSentenciaCondenatoria(struct Archivo *sentencia) {
    if (sentencia == NULL) {
        return 0;
    }
    if (sentencia->tipo != SENTENCIA_PRIMERAINSTANCIA && sentencia->tipo != SENTENCIA_SEGUNDAINSTANCIA && sentencia->tipo != SENTENCIA_TERCERAINSTANCIA) {
        return 0;
    }
    if (sentencia->estadoDocumento != SENTENCIA_ABSOLUTORIA && sentencia->estadoDocumento != SENTENCIA_CONDENATORIA) {
        return 0;
    }
    return 1;
}

/*Para contar la cantidad de sentencias*/
int ContarSentencias(struct ResolucionJudicial *res, struct Denuncia *denuncia, int contador) {
    int i;
    struct Archivo *sentencia;
    if (res == NULL) return contador;
    for (i = 0; i < 3; i++) {
        sentencia = res->sentencias[i];
        if (esSentenciaCondenatoria(sentencia)) {
            imprimirSentenciaCondenatoria(sentencia, denuncia, contador);
            contador ++;
        }
    }
    return contador;
}

/*Para dar un reporte de las sentencias condenatorias ingresadas*/
void reporteSentenciasCondenatorias(struct Fiscalia *fiscalia) {
    int total = 0;
    struct NodoDenuncia *rec;
    struct Denuncia *denuncia;
    rec = fiscalia->denuncias;
    if (fiscalia == NULL || fiscalia->denuncias == NULL) {
        return;
    }
    while (rec != NULL) {
        denuncia = rec->denuncia;
        if (denuncia != NULL && denuncia->carpetaInvestigativa != NULL && denuncia->carpetaInvestigativa->resolucionJudicial != NULL) {
            total = ContarSentencias(denuncia->carpetaInvestigativa->resolucionJudicial, denuncia, total);
        }
        rec = rec->sig;
    }
    if (total == 0) {
        printf("No hay sentencias condenatorias activas\n\n");
    }
    else {
        printf("Total de sentencias condenatorias activas: %d\n\n", total);
    }

}

/*=================================FUNCIONES REPORTE ARCHIVOS PROVISIONALES===========================================*/

/*Para hacer un reporte de los archivos provisionales*/
void reporteArchivosProvisionales(struct Fiscalia *fiscalia) {
    struct NodoDenuncia *nodoDenuncia;
    struct NodoDocumento *documento;
    struct Archivo *archivo;
    struct Denuncia *denuncia;
    int totalCausas = 0;
    int totalCausasArchivadas = 0;
    int totalDeclaraciones = 0;
    int totalPruebas = 0;
    int totalMedidasCautelares = 0;
    int totalMedidasProteccion = 0;
    int totalDecisiones = 0;
    int totalOtros = 0;
    float porcentajeArchivadas = 0.0f; /*ERROR 02: Double to float*/

    printf("===== REPORTE DE ARCHIVOS PROVISIONALES =====\n\n");
    nodoDenuncia = fiscalia->denuncias;
    while (nodoDenuncia != NULL) {
        denuncia = nodoDenuncia->denuncia;
        if (denuncia != NULL && denuncia->carpetaInvestigativa != NULL) {
            totalCausas ++;
            if (denuncia->carpetaInvestigativa->estadoCausa == ARCHIVADA_PROVISIONALMENTE) {
                totalCausasArchivadas ++;
                documento = denuncia->carpetaInvestigativa->documentos;
                while (documento != NULL) {
                    archivo = documento->documentos;
                    switch (archivo->tipo) {
                        case TIPO_DECLARACION: {
                            totalDeclaraciones ++;
                            break;
                        }
                        case TIPO_PRUEBA: {
                            totalPruebas ++;
                            break;
                        }
                        case TIPO_MEDIDA_CAUTELAR: {
                            totalMedidasCautelares ++;
                            break;
                        }
                        case TIPO_MEDIDA_PROTECCION: {
                            totalMedidasProteccion ++;
                            break;
                        }
                        case TIPO_DECISION: {
                            totalDecisiones ++;
                            break;
                        }
                        default: {
                            totalOtros++;
                            break;
                        }
                    }
                    documento = documento->sig;
                }
            }
        }
        nodoDenuncia = nodoDenuncia->sig;
    }
    printf("Total causas con carpeta: %d\n", totalCausas);
    printf("Total causas archivadas provisionalmente: %d\n\n", totalCausasArchivadas);

    if (totalCausasArchivadas > 0) {
        printf("Promedio de declaraciones por causa archivada: %.2f\n", (float)totalDeclaraciones / (float)totalCausasArchivadas); /*Corregido: int to float*/
        printf("Promedio de pruebas por causa archivada: %.2f\n", (float)totalPruebas / (float)totalCausasArchivadas); /*Corregido: int to float*/
        printf("Promedio de medidas cautelares por causa archivada: %.2f\n", (float)totalMedidasCautelares / (float)totalCausasArchivadas); /*Corregido: int to float*/
        printf("Promedio de medidas de protección por causa archivada: %.2f\n", (float)totalMedidasProteccion / (float)totalCausasArchivadas); /*Corregido: int to float*/
        printf("Promedio de decisiones: %.2f\n", (float)totalDecisiones / (float)totalCausasArchivadas); /*Corregido: int to float*/
    } else {
        printf("No hay causas archivadas provisionalmente para calcular promedios.\n");
    }
    if (totalCausas > 0) {
        porcentajeArchivadas = ((float)totalCausasArchivadas / (float)totalCausas) * 100.0f; /*ERROR 02: Double to float*/
        printf("Porcentaje de causas archivadas provisionalmente respecto al total: %.2f %% \n\n", porcentajeArchivadas);
    } else {
        printf("No hay causas registradas\n\n");
    }
}

/*=================================================FUNCIONES FISCALIA=================================================*/

/*Funcion para inicializar la fiscalia*/
struct Fiscalia *crearFiscalia() {
    struct Fiscalia *fiscalia;
    fiscalia = (struct Fiscalia *)malloc(sizeof(struct Fiscalia));
    if (fiscalia == NULL) {
        return NULL;
    }
    fiscalia->denuncias = NULL;
    return fiscalia;
}

/*====================================================MENU EXTRAS=====================================================*/

void menuExtras(struct Fiscalia *fiscalia) {
    int opcion;
    do {
        printf("===== MENU FUNCIONES EXTRAS =====\n\n");
        printf("1. Mostrar cuantas veces una persona ha sido victima\n");
        printf("2. Tasa de causas cerradas y cuantas son condenatorias\n");
        printf("3. Reporte general\n");
        printf("0. Volver\n\n");
        printf("Selecciona una opcion:\n");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                mostrarVecesVictima(fiscalia);
                break;
            }
            case 2: {
                generarReporteCausasCerradas(fiscalia);
                break;
            }
            case 3: {
                reporteGeneral(fiscalia);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
            }
        }
    } while (opcion != 0);
}

/*===================================================MENU REPORTES====================================================*/

void menuReportes(struct Fiscalia *fiscalia) {
    int opcion;
    do {
        printf("===== MENU REPORTES =====\n\n");
        printf("1. Reporte de causas abiertas\n");
        printf("2. Reporte de sentencias condenatorias\n");
        printf("3. Reporte de archivos provisionales\n");
        printf("4. Reporte de medidas de proteccion activas\n");
        printf("0. Volver\n\n");
        printf("Selecciona una opcion:\n");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                reporteCausasAbiertas(fiscalia);
                break;
            }
            case 2: {
                reporteSentenciasCondenatorias(fiscalia);
                break;
            }
            case 3: {
                reporteArchivosProvisionales(fiscalia);
                break;
            }
            case 4: {
                reporteMedidasProteccionActivas(fiscalia);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
            }
        }
    } while (opcion != 0);
}

/*=============================================MENU SEGUIMIENTO DILIGENCIAS===========================================*/

void menuSeguimientoDiligencias(struct Causa *carpetaInvestigativa) {
    int opcion, prioridad, id, estado, nuevoEstado;
    char *descripcion;
    struct Diligencia *nuevaDiligencia;
    struct NodoDiligencia *padre;
    struct NodoDiligencia *idBuscado;
    struct NodoDiligencia *encontrado;
    do {
        printf("===== MENU SEGUIMIENTO DE DILIGENCIAS =====\n\n");
        printf("1. Planificar nueva diligencia\n");
        printf("2. Mostrar todas las diligencias\n");
        printf("3. Mostrar diligencias por prioridad\n");
        printf("4. Mostrar diligencias por estado\n");
        printf("5. Actualizar estado de diligencia\n");
        printf("6. Eliminar Diligencia\n");
        printf("0. Volver\n\n");
        printf("Ingrese opcion:");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                printf("===== INGRESANDO NUEVA DILIGENCIA =====\n\n");
                printf("Ingrese id de la diligencia:");
                if (scanf("%d", &id) != 1) {
                    printf("Error, debe ingresar un numero\n\n");
                    while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                    continue;
                }
                do {
                    printf("Ingrese la prioridad de la diligencia:\n\n" );
                    printf("%d. Urgente\n",PRIORIDAD_URGENTE);
                    printf("%d. Alta\n",PRIORIDAD_ALTA);
                    printf("%d. Media\n",PRIORIDAD_MEDIA);
                    printf("%d. Baja\n\n",PRIORIDAD_BAJA);
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &prioridad) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        prioridad = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (prioridad < 1 || prioridad > 4) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (prioridad < 1 || prioridad > 4);
                descripcion =  auxStread("Ingrese la descripcion de la diligencia:");
                do {
                    printf("Ingrese el estado de la diligencia: \n\n");
                    printf("%d. Pendiente\n", DILIGENCIA_PENDIENTE);
                    printf("%d. En proceso\n", DILIGENCIA_EN_PROCESO);
                    printf("%d. Terminada\n\n", DILIGENCIA_TERMINADA);
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &estado) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        estado = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (estado < 1 || estado > 3) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (estado < 1 || estado > 3);
                nuevaDiligencia = crearDiligencia(descripcion,estado,id,prioridad);
                free(descripcion);
                if (nuevaDiligencia == NULL) {
                    printf("Errro al crear la diligencia\n\n");
                }else if (agregarDiligencia(carpetaInvestigativa, nuevaDiligencia) == 0) {
                    printf("Ya existe una diligencia con ese ID o prioridad\n\n");
                }
                else {
                    printf("Diligencia agregada con exito\n\n");
                }
                break;
            }
            case 2: {
                if (carpetaInvestigativa->resolucionJudicial == NULL || carpetaInvestigativa->resolucionJudicial->diligencia == NULL) {
                    printf("No hay diligencias registradas\n\n");
                    break;
                }
                printf("===== DILIGENCIAS REGISTRADAS =====\n\n");
                mostrarDiligencias(carpetaInvestigativa->resolucionJudicial->diligencia);
                printf("\n");
                break;
            }
            case 3: {
                do {
                    printf("Ingrese la prioridad para filtrar:\n\n" );
                    printf("1. Urgente\n");
                    printf("2. Alta\n");
                    printf("3. Media\n");
                    printf("4. Baja\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &prioridad) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        prioridad = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (prioridad < 1 || prioridad > 4) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (prioridad < 1 || prioridad > 4);
                mostrarDiligenciasPorPrioridad(carpetaInvestigativa->resolucionJudicial->diligencia, prioridad);
                break;
            }
            case 4: {
                do {
                    printf("Ingrese el estado para filtrar:\n\n");
                    printf("1. Pendiente\n");
                    printf("2. En proceso\n");
                    printf("3. Terminada\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &estado) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        estado = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (estado < 1 || estado > 3) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (estado < 1 || estado > 3);
                mostrarDiligenciasPorEstado(carpetaInvestigativa->resolucionJudicial->diligencia, estado);
                break;
            }
            case 5: {
                if (carpetaInvestigativa->resolucionJudicial == NULL || carpetaInvestigativa->resolucionJudicial->diligencia == NULL) {
                    printf("No hay diligencias registradas\n\n");
                    break;
                }
                printf("Ingrese ID de la diligencia:");
                if (scanf("%d", &id) != 1) {
                    printf("Error, debe ingresar un numero\n\n");
                    while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                    break;
                }
                padre = NULL;
                idBuscado = buscar(carpetaInvestigativa->resolucionJudicial->diligencia, &padre,id);
                if (idBuscado == NULL) {
                    printf("No existe diligencia con ID %d\n",id);
                    break;
                }
                do {
                    printf("Seleccione un nuevo estado: \n");
                    printf("%d. Pendiente\n",DILIGENCIA_PENDIENTE);
                    printf("%d. En proceso\n",DILIGENCIA_EN_PROCESO);
                    printf("%d. Terminada\n\n",DILIGENCIA_TERMINADA);
                    printf("Seleccione una opcion:");
                    if (scanf("%d", &nuevoEstado) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        nuevoEstado = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (nuevoEstado < 1 || nuevoEstado > 3) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (nuevoEstado < 1 || nuevoEstado > 3);
                idBuscado->datosDiligencia->estado = nuevoEstado;
                printf("Estado actualizado con exito \n\n");
                break;
            }
            case 6: {
                if (carpetaInvestigativa->resolucionJudicial == NULL || carpetaInvestigativa->resolucionJudicial->diligencia == NULL) {
                    printf("No se encontraron diligencias\n\n");
                    break;
                }
                printf("Ingrese id a eliminar:");
                if (scanf("%d", &id) != 1) {
                    printf("Error, debe ingresar un numero\n\n");
                    while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                    continue;
                }
                /*Aca se verifica la existencia del nodo a eliminar*/
                padre = NULL;
                encontrado = buscar(carpetaInvestigativa->resolucionJudicial->diligencia, &padre,id);
                if (encontrado == NULL) {
                    printf("No existe una diligencia con ID %d\n\n",id);
                    break;
                }
                borrar(&carpetaInvestigativa->resolucionJudicial->diligencia, id);
                printf("Diligencia borrada exitosamente\n\n");
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
                break;
            }
        }
    }while (opcion != 0);
}

/*====================================================MENU MEDIDAS====================================================*/

void menuMedidas(struct ResolucionJudicial *resolucionJudicial) {
    int opcion, eleccionEstado, eleccionTipo;
    char *rut, *descripcion;
    struct Archivo *medidaCautelar;
    do {
        printf("===== MENU MEDIDAS CAUTELARES =====\n\n");
        printf("1. Agregar Medida\n");
        printf("2. Ver Todas las Medidas\n");
        printf("3. Buscar medidas cautelares asociadas a un RUT\n");
        printf("4. Editar Estado de la Medida\n");
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                rut = auxStread("Ingrese RUT: ");
                do {
                    printf("Seleccione tipo de medida:\n\n");
                    printf("1. Medida Cautelar\n");
                    printf("2. Medida de Proteccion\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &eleccionTipo) != 1) {
                        while (getchar() != '\n'); /*Por si ponen letras, limpia el buffer*/
                        eleccionTipo = 0; /*Para repetir el ciclo*/
                    }
                    if (eleccionTipo != 1 && eleccionTipo != 2) {
                        printf("Ingrese una de las opciones\n\n");
                    }
                } while (eleccionTipo != 1 && eleccionTipo != 2);
                descripcion = auxStread("Ingrese descripcion de la medida: ");
                do {
                    printf("Ingrese el estado de la medida:\n\n");
                    printf("1. Activa\n");
                    printf("0. No Activa\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &eleccionEstado) != 1) {
                        while (getchar() != '\n');
                        eleccionEstado = -1;
                    }
                    if (eleccionEstado != 0 && eleccionEstado != 1) {
                        printf("Ingrese una de las opciones\n\n");
                    }
                } while (eleccionEstado != 0 && eleccionEstado != 1);
                medidaCautelar = crearMedida(rut, (eleccionTipo + 4), descripcion, eleccionEstado);
                agregarMedida(resolucionJudicial, medidaCautelar);
                free(rut);
                free(descripcion);
                break;
            }
            case 2: {
                mostrarTodoMedidas(resolucionJudicial);
                printf("\n");
                break;
            }
            case 3: {
                rut = auxStread("Ingrese RUT: ");
                mostrarMedidaPorRut(resolucionJudicial, rut);
                printf("\n");
                free(rut);
                break;
            }
			case 4: {
                rut = auxStread("Ingrese RUT asociado a la medida a editar: ");
                editarEstadoMedida(resolucionJudicial, rut);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior...\n\n");
                break;
            }
            default : {
                printf("Ingrese una de las opciones mostradas en pantalla por favor...\n\n");
            }
        }
    } while (opcion != 0);
}

/*===================================================MENU SENTENCIAS==================================================*/

void menuSentencias(struct ResolucionJudicial *resolucionJudicial) {
    char *rut, *descripcion;
    int opcion, instancia, sentencia;
    struct Archivo *nuevaSentencia;
    do {
        printf("===== MENU SENTENCIAS =====\n\n");
        printf("1. Agregar sentencia\n");
        printf("2. Mostrar sentencias\n");
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                if (resolucionJudicial->cantidadSentencias >= 3) {
                    printf("Ya se han registrado las tres instancias de sentencia\n\n");
                    break;
                }
                rut = auxStread("Ingrese RUT asociado a la sentencia: ");
                instancia = resolucionJudicial->cantidadSentencias + 1;
                do {
                    printf("Seleccione sentencia:\n\n");
                    printf("1. Absolutoria\n");
                    printf("2. Condenatoria\n\n");
                    printf("Ingrese una opcion: ");
                    if (scanf("%d", &sentencia) != 1) {
                        printf("Entrada inválida. Intente de nuevo\n\n");
                        while (getchar() != '\n');
                        sentencia = 0;
                    }
                } while (sentencia < 1 || sentencia > 2);
                descripcion = auxStread("Ingrese descripcion de la sentencia: ");
                nuevaSentencia = crearSentencia(rut, instancia, descripcion, sentencia);
                free(rut);
                free(descripcion);
                if (nuevaSentencia != NULL) {
                    agregarSentencia(resolucionJudicial, nuevaSentencia);
                    printf("Sentencia agregada correctamente\n\n");
                } else {
                    printf("Error al crear la sentencia\n\n");
                }
                break;
            }
            case 2: {
                mostrarSentencias(resolucionJudicial);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior...\n");
                break;
            }
            default : {
                printf("Ingrese una de las opciones mostradas en pantalla por favor...\n\n");
            }
        }
    } while (opcion != 0);
}

/*===============================================MENU DECISIONES======================================================*/

void menuDecisiones(struct ResolucionJudicial *resolucionJudicial) {
    int opcion, tipoDecision;
    char *rut, *descripcion;
    struct Archivo *nuevaDecision;
    do {
        printf("===== MENU DECISIONES =====\n\n");
        printf("1. Agregar decision\n");
        printf("2. Mostrar todas las decisiones\n");
        printf("3. Mostrar decisiones por RUT\n");
        printf("4. Mostrar ultima decision asociada a un RUT\n"); /*BUSQUEDA LINEAL*/
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                rut = auxStread("Ingrese RUT asociado si corresponde , 0 en caso contrario: ");
                do {
                    printf("Seleccione el tipo de decision:\n\n");
                    printf("1. Acusacion\n");
                    printf("2. Sobreseimiento\n");
                    printf("3. Acuerdo reparatorio\n");
                    printf("4. Archivo\n");
                    printf("5. Otros\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &tipoDecision) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        tipoDecision = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (tipoDecision < 1 || tipoDecision > 5) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (tipoDecision < 1 || tipoDecision > 5);
                descripcion = auxStread("Ingrese descripcion de la decision: ");
                nuevaDecision = crearDecision(rut, tipoDecision, descripcion);
                free(rut);
                free(descripcion);
                if (nuevaDecision != NULL) {
                    agregarDecision(resolucionJudicial, nuevaDecision);
                    printf("Decision agregada correctamente\n\n");
                } else {
                    printf("Error al crear la decision\n\n");
                }
                break;
            }
            case 2: {
                mostrarTodasDecisiones(resolucionJudicial);
                break;
            }
            case 3: {
                rut = auxStread("Ingrese RUT a consultar:");
                mostrarDecisionesPorRut(resolucionJudicial, rut);
                break;
            }
            case 4: {
                rut = auxStread("Ingrese RUT a consultar:");
                mostrarUltimaDecisionPorRut(resolucionJudicial, rut);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior...\n\n");
                break;
            }
            default : {
                printf("Ingrese una de las opciones mostradas en pantalla por favor...\n\n");
            }
        }
    } while (opcion != 0);
}

/*==============================================MENU RESOLUCIONES=====================================================*/

void menuResoluciones(struct Causa *carpetaInvestigativa) {
    int opcion;
    do {
        printf("===== MENU RESOLUCION JUDICIAL =====\n\n");
        printf("1. Gestionar medidas\n");
        printf("2. Gestionar decisiones\n");
        printf("3. Gestionar sentencias\n");
        printf("4. Gestionar diligencias\n");
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        if (opcion >= 1 && opcion <= 4) {
            if (carpetaInvestigativa->resolucionJudicial == NULL) {
                carpetaInvestigativa->resolucionJudicial = malloc(sizeof(struct ResolucionJudicial));
                if (carpetaInvestigativa->resolucionJudicial == NULL) {
                    printf("Error al asignar memoria para la resolución judicial.\n");
                    break;
                }
                carpetaInvestigativa->resolucionJudicial->cantidadSentencias = 0;
                carpetaInvestigativa->resolucionJudicial->cantidadDecisiones = 0;
            }
        }
        switch (opcion) {
            case 1: {
                menuMedidas(carpetaInvestigativa->resolucionJudicial);
                break;
            }
            case 2: {
                menuDecisiones(carpetaInvestigativa->resolucionJudicial);
                break;
            }
            case 3: {
                menuSentencias(carpetaInvestigativa->resolucionJudicial);
                break;
            }
            case 4: {
                menuSeguimientoDiligencias(carpetaInvestigativa);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior...\n");
                break;
            }
            default : {
                printf("Ingrese una de las opciones mostradas en pantalla por favor...\n\n");
            }
        }
    } while (opcion != 0);
}

/*=================================================MENU INTERVINIENTES================================================*/

void menuIntervinientes(struct Causa *carpetaInvestigativa) {
    int opcion, eleccion, rolInterviniente, estadoProcesal;
    char *rut, *descripcion;
    struct Interviniente *interviniente;
    struct Archivo *documento;
    struct NodoInterviniente *rec;
    struct NodoInterviniente *head;
    struct NodoInterviniente *ultimo;
    do {
        printf("===== MENU INTERVINIENTES =====\n\n");
        printf("1. Agregar interviniente\n");
        printf("2. Consultar interviniente por RUT\n");
        printf("3. Consultar intervinientes en causa\n");
        printf("4. Gestionar interviniente\n");
        printf("0. Volver\n\n");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                printf("===== AGREGANDO INTERVINIENTE =====\n\n");
                rut = auxStread("Ingrese el RUT del interviniente: ");
                if (buscarIntervinientePorRUT(carpetaInvestigativa, rut)) {
                    printf("Ya existe un interviniente con ese RUT\n\n");
                    free(rut);
                    break;
                }
                do {
                    printf("Seleccione el rol del interviniente:\n\n");
                    printf("1. Denunciante\n");
                    printf("2. Imputado\n");
                    printf("3. Victima\n");
                    printf("4. Defensor\n");
                    printf("5. Fiscal\n");
                    printf("6. Testigo\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &rolInterviniente) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        rolInterviniente = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (rolInterviniente < 1 || rolInterviniente > 6) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (rolInterviniente < 1 || rolInterviniente > 6);
                interviniente = crearInterviniente(rut, rolInterviniente, SIN_ESTADO_PROCESAL);
                agregarInterviniente(carpetaInvestigativa, interviniente);
                printf("El interviniente ha sido agregado exitosamente sin estado procesal\n\n");
                do {
                    printf("Desea hacer alguna de las siguientes acciones con respecto al interviniente?\n\n");
                    printf("1. Registrar declaracion\n");
                    printf("2. Registrar medida cautelar\n");
                    printf("3. Registrar estado procesal\n");
                    printf("4. Ahora no\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &eleccion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        eleccion = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (eleccion == 1) {
                        printf("===== REGISTRANDO DECLARACION =====\n\n");
                        descripcion = auxStread("Ingrese declaracion: ");
                        documento = crearDocumento(rut, TIPO_DECLARACION, descripcion, ARCHIVO_ACTIVO);
                        agregarDocumento(carpetaInvestigativa, documento);
                        printf("Declaracion del interviniente registrada correctamente\n\n");
                        free(descripcion);
                    }
                    if (eleccion == 2) {
                        printf("===== REGISTRANDO MEDIDA CAUTELAR =====\n\n");
                        descripcion = auxStread("Ingrese medida cautelar: ");
                        documento = crearDocumento(rut, TIPO_MEDIDA_CAUTELAR, descripcion, ARCHIVO_ACTIVO);
                        agregarDocumento(carpetaInvestigativa, documento);
                        printf("Medida cautelar del interviniente registrada correctamente\n\n");
                        free(descripcion);
                    }
                    if (eleccion == 3) {
                        do {
                            printf("===== REGISTRANDO ESTADO PROCESAL =====\n\n");
                            printf("Seleccione estado procesal:\n\n");
                            printf("1. Sin estado procesal\n");
                            printf("2. Formalizado\n");
                            printf("3. Condenado\n");
                            printf("4. Sobreseido\n\n");
                            printf("Seleccione una opcion: ");
                            if (scanf("%d", &estadoProcesal) != 1) {
                                printf("Error, debe ingresar un numero\n\n");
                                while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                                estadoProcesal = 0; /*Para que vuelva a preguntar, si no continua*/
                                continue;
                            }
                            if (estadoProcesal < 1 || estadoProcesal > 4) {
                                printf("Opcion invalida, intentelo nuevamente\n\n");
                            }
                        } while (estadoProcesal < 1 || estadoProcesal > 4);
                        interviniente->estadoProcesal = estadoProcesal;
                        printf("Estado procesal del interviniente actualizado correctamente\n\n");
                    }
                    if (eleccion == 4) {
                        break;
                    }
                } while (eleccion < 1 || eleccion > 4);
                free(rut);
                break;
            }
            case 2: {
                rut = auxStread("Ingrese el RUT que desea consultar: ");
                interviniente = buscarIntervinientePorRUT (carpetaInvestigativa, rut);
                if (interviniente == NULL) {
                    printf("No se encontro el interviniente\n\n");
                    break;
                }
                mostrarInterviniente (interviniente);
                free(rut);
                break;
            }
            case 3: {
                mostrarTodoIntervinientes(carpetaInvestigativa);
                break;
            }
            case 4: {
                rut = auxStread("Ingrese el RUT del interviniente que desea gestionar: ");
                interviniente = buscarIntervinientePorRUT (carpetaInvestigativa, rut);
                if (interviniente == NULL) {
                    printf("No se encontro el interviniente\n\n");
                    break;
                }
                mostrarInterviniente (interviniente);
                printf("\n");
                do {
                    printf("Eliga una de las siguientes opciones:\n\n");
                    printf("1. Modificar rol\n");
                    printf("2. Modificar estado causal\n");
                    printf("3. Eliminar al interviniente (Irreversible)\n");
                    printf("4. Salir\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &eleccion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        eleccion = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (eleccion < 1 || eleccion > 3) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (eleccion < 1 || eleccion > 6);
                if (eleccion == 1) {
                    do {
                        printf("Seleccione el nuevo rol del interviniente:\n\n");
                        printf("1. Denunciante\n");
                        printf("2. Imputado\n");
                        printf("3. Victima\n");
                        printf("4. Defensor\n");
                        printf("5. Fiscal\n");
                        printf("6. Testigo\n\n");
                        printf("Seleccione una opcion: ");
                        if (scanf("%d", &rolInterviniente) != 1) {
                            printf("Error, debe ingresar un numero\n\n");
                            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                            rolInterviniente = 0; /*Para que vuelva a preguntar, si no continua*/
                            continue;
                        }
                        if (rolInterviniente < 1 || rolInterviniente > 6) {
                            printf("Opcion invalida, intentelo nuevamente\n\n");
                        }
                    } while (rolInterviniente < 1 || rolInterviniente > 6);
                    interviniente->rol = rolInterviniente;
                    continue;
                }
                if (eleccion == 2) {
                    do {
                        printf("Seleccione nuevo estado procesal:\n\n");
                        printf("1. Sin estado procesal\n");
                        printf("2. Formalizado\n");
                        printf("3. Condenao\n");
                        printf("4. Sobreseido\n\n");
                        printf("Seleccione una opcion: ");
                        if (scanf("%d", &estadoProcesal) != 1) {
                            printf("Error, debe ingresar un numero\n\n");
                            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                            estadoProcesal = 0; /*Para que vuelva a preguntar, si no continua*/
                            continue;
                        }
                        if (estadoProcesal < 1 || estadoProcesal > 4) {
                            printf("Opcion invalida, intentelo nuevamente\n\n");
                        }
                    } while (estadoProcesal < 1 || estadoProcesal > 4);
                    interviniente->estadoProcesal = estadoProcesal;
                    continue;
                }
                if (eleccion == 3) {
                    rec = carpetaInvestigativa->intervinientes;
                    head = carpetaInvestigativa->intervinientes;
                    ultimo = NULL;
                    do {
                        ultimo = rec;
                        rec = rec->sig;
                    } while (rec != head);
                    rec = head;
                    do {
                        if (strcmp(rec->intervinientes->rut, rut) == 0) {
                            if (rec->sig == head) {
                                carpetaInvestigativa->intervinientes = NULL;
                            }
                            if (rec == head) {
                                ultimo->sig = rec->sig;
                                carpetaInvestigativa->intervinientes = rec->sig;
                            }
                            else {
                                ultimo->sig = rec->sig;
                            }
                            printf("Interviniente eliminado correctamente\n");
                            return;
                        }
                        ultimo = rec;
                        rec = rec->sig;
                    } while (rec != head);
                }
                if (eleccion == 4) {
                    break;
                }
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior...\n");
                break;
            }
            default : {
                printf("Ingrese una de las opciones mostradas en pantalla por favor...\n");
                printf("\n");
            }
        }
    } while (opcion != 0);
}

/*====================================================MENU PRUEBAS====================================================*/

void menuPruebas(struct Causa *carpetaInvestigativa) {
    int opcion;
    char *descripcion;
    struct Archivo *prueba;
    do {
        printf("===== MENU PRUEBAS =====\n\n");
        printf("1. Agregar prueba\n");
        printf("2. Gestionar pruebas\n");
        printf("3. Mostrar pruebas activas\n");
        printf("4. Mostrar pruebas inactivas\n");
        printf("0. Volver al menu anterior\n\n");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                descripcion = auxStread("Ingrese la descripcion del elemento o hecho: ");
                prueba = crearDocumento("", TIPO_PRUEBA, descripcion, ARCHIVO_ACTIVO);
                free(descripcion);
                agregarDocumento(carpetaInvestigativa, prueba);
                printf("Prueba ingresada correctamente, se encuentra en estado Activo\n\n");
                break;
            }
            case 2: {
                modificarEstadoPruebas(carpetaInvestigativa);
                break;
            }
            case 3: {
                mostrarPruebasPorEstado(carpetaInvestigativa, ARCHIVO_ACTIVO);
                break;
            }
            case 4: {
                mostrarPruebasPorEstado(carpetaInvestigativa, ARCHIVO_INACTIVO);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n");
                break;
            }
            default: {
                printf("Opcion invalida.\n");
                break;
            }
        }
    } while (opcion != 0);
}

/*=================================================MENU DECLARACIONES=================================================*/

void menuDeclaraciones(struct Causa *carpetaInvestigativa) {
    int opcion, rolInterviniente, estadoProcesal;
    char *rut, *descripcion;
    struct Archivo *documento;
    struct Interviniente *interviniente;
    do {
        printf("===== MENU DECLARACIONES =====\n\n");
        printf("1. Agregar declaracion\n");
        printf("2. Consultar & Gestionar declaraciones por RUT\n");
        printf("3. Mostrar declaraciones activas\n");
        printf("4. Mostrar declaraciones inactivas\n");
        printf("0. Volver\n\n");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                rut = auxStread("Ingrese RUT del autor de la declaracion: ");
                interviniente = buscarIntervinientePorRUT(carpetaInvestigativa, rut);
                if (interviniente == NULL) {
                    do {
                        printf("No existe un interviniente con ese rut, desea agregarlo?\n\n");
                        printf("1. Si\n");
                        printf("2. No\n\n");
                        printf("Seleccione una opcion: ");
                        if (scanf("%d", &opcion) != 1) {
                            printf("Error, debe ingresar un numero\n\n");
                            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                            opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                            continue;
                        }
                        if (opcion != 1 && opcion != 2) {
                            printf("Opcion invalida, intentelo nuevamente\n\n");
                        }
                    } while (opcion != 1 && opcion != 2);
                    if (opcion == 1) {
                        /*Se crea y agrega un interviniente*/
                        printf("===== AGREGANDO INTERVINIENTE =====\n\n");
                        printf("Seleccione el rol del interviniente:\n\n");
                        printf("1. Denunciante\n");
                        printf("2. Imputado\n");
                        printf("3. Victima\n");
                        printf("4. Defensor\n");
                        printf("5. Fiscal\n");
                        printf("6. Testigo\n\n");
                        printf("Ingrese opcion: ");
                        if (scanf("%d", &rolInterviniente) != 1) {
                            printf("Error, debe ingresar un numero\n\n");
                            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                            rolInterviniente = 0; /*Para que vuelva a preguntar, si no continua*/
                            continue;
                        }

                        estadoProcesal = 1;
                        if (rolInterviniente == ROL_IMPUTADO) {
                            printf("Seleccione estado procesal:\n\n");
                            printf("1. Sin estado procesal\n");
                            printf("2. Formalizado\n");
                            printf("3. Condenado\n");
                            printf("4. Sobreseido\n\n");
                            printf("Ingrese opcion:");
                            if (scanf("%d", &estadoProcesal) != 1) {
                                printf("Error, debe ingresar un numero\n\n");
                                while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                                estadoProcesal = 0; /*Para que vuelva a preguntar, si no continua*/
                                continue;
                            }
                        }
                        interviniente = crearInterviniente(rut, rolInterviniente, estadoProcesal);
                        agregarInterviniente(carpetaInvestigativa, interviniente);
                    }
                    else {
                        break;
                    }
                }
                descripcion = auxStread("Ingrese declaracion: ");
                documento = crearDocumento(rut, TIPO_DECLARACION, descripcion, ARCHIVO_ACTIVO);
                free(rut);
                free(descripcion);
                agregarDocumento(carpetaInvestigativa, documento);
                printf("Declaracion ingresada correctamente, se encuentra en estado Activo\n\n");
                break;
            }
            case 2: {
                consultarDeclaracionesPorRUT(carpetaInvestigativa);
                do {
                    printf("Desea modificar el estado de las declaraciones?\n\n");
                    printf("1. Si\n");
                    printf("2. No\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &opcion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n');
                        opcion = 0;
                        continue;
                    }
                    if (opcion != 1 && opcion != 2) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (opcion != 1 && opcion != 2);
                if (opcion == 1) {
                    rut = auxStread("Ingrese nuevamente el rut por favor:");
                    modificadorEstadoDeclaraciones(carpetaInvestigativa, rut);
                }
                break;
            }
            case 3: {
                mostrarDeclaracionesPorEstado(carpetaInvestigativa, ARCHIVO_ACTIVO);
                break;
            }
            case 4: {
                mostrarDeclaracionesPorEstado(carpetaInvestigativa, ARCHIVO_INACTIVO);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n");
                break;
            }
            default: {
                printf("Opcion invalida.\n");
                break;
            }
        }
    } while (opcion != 0);
}

/*============================================MENU CARPETA INVESTIGATIVA==============================================*/

/*Este menu es para actualizar el estado de la causa directamente en la carpeta investigativa*/
void menuActualizarEstadoCausa(struct Denuncia *denuncia) {
    int opcion;
    do {
        printf("===== MENU ACTUALIZAR ESTADO CAUSA =====\n\n");
        printf("Actualizar el estado de la causa %s a:\n\n", mostrarEstadoCausa(denuncia->carpetaInvestigativa->estadoCausa));
        printf("1. En investigacion\n");
        printf("2. En juicio\n");
        printf("3. Archivada provisionalmente\n");
        printf("4. Cerrada\n");
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) { /*Para validar que la entrada sea numerica*/
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                denuncia->carpetaInvestigativa->estadoCausa = EN_INVESTIGACION;
                printf("ATENCION: Se ha modificado el estado de la causa - En investigacion\n\n");
                break;
            }
            case 2: {
                denuncia->carpetaInvestigativa->estadoCausa = EN_JUICIO;
                printf("ATENCION: Se ha modificado el estado de la causa - En juicio\n\n");
                break;
            }
            case 3: {
                denuncia->carpetaInvestigativa->estadoCausa = ARCHIVADA_PROVISIONALMENTE;
                printf("ATENCION: Se ha modificado el estado de la causa - Archivada provisionalmente\n\n");
                break;
            }
            case 4: {
                denuncia->carpetaInvestigativa->estadoCausa = CERRADA;
                printf("ATENCION: Se ha modificado el estado de la causa - Cerrada\n\n");
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
                break;
            }
        }
    } while (opcion != 0);
}

void menuCarpetasInvestigativas(struct Denuncia *denuncia) {
    int opcion;
    /*VALIDACION DE LA CLAVE DE LA CARPETA INVESTIGATIVA*/
    if (!validacionClave(denuncia->carpetaInvestigativa)) {
        printf("Clave incorrecta\n");
        return;
    }
    do {
        printf("===== MENU CARPETAS INVESTIGATIVAS =====\n\n");
        printf("1. Gestionar declaraciones\n");
        printf("2. Gestionar pruebas\n");
        printf("3. Gestionar resoluciones judiciales\n");
        printf("4. Gestionar Intervinientes\n");
        printf("5. Actualizar estado de la causa\n"); /*En veremos, lo de cerrar la causa debiera ser automatico al dar sentencias*/
        printf("0. Volver\n\n");
        printf("Ingrese opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                menuDeclaraciones(denuncia->carpetaInvestigativa);
                break;
            }
            case 2: {
                menuPruebas(denuncia->carpetaInvestigativa);
                break;
            }
            case 3: {
                menuResoluciones(denuncia->carpetaInvestigativa);
                break;
            }
            case 4: {
                menuIntervinientes(denuncia->carpetaInvestigativa);
                break;
            }
            case 5: {
                menuActualizarEstadoCausa(denuncia);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n");
                break;
            }
            default: {
                printf("Opcion invalida\n");
            }
        }
    } while (opcion != 0);
}

/*===================================================MENU DENUNCIAS===================================================*/

void menuDenuncias(struct Fiscalia *fiscalia) {
    int opcion;
    char *RUC, *rut, *descripcion, *fecha;
    struct Denuncia *denuncia;
    struct Interviniente *denunciante, *fiscal;
    do {
        printf("===== MENU DENUNCIAS =====\n\n");
        printf("1. Ingresar nueva denuncia\n"); /*Validar que fiscal y denunciante no tengan mismo rut*/
        printf("2. Consultar denuncia por RUC\n");
        printf("3. Consultar denuncia por estado\n");
        printf("0. Volver\n\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) { /*Para validar que la entrada sea numerica*/
            printf("Error, debe ingresar un numero\n\n");
            while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
            continue;
        }
        switch (opcion) {
            case 1: {
                printf("===== INGRESANDO DENUNCIA =====\n\n");
                /*INGRESANDO EL RUC*/
                RUC = auxStread("Ingrese el RUC de la denuncia: ");
                if (buscarDenunciaPorRUC(fiscalia, RUC)) { /*Para que no se repitan denuncias con igual RUC*/
                    printf("Ya existe denuncia asociada a ese RUC\n\n");
                    free(RUC);
                    break;
                }
                /*INGRESANDO LA DESCRIPCION*/
                descripcion = auxStread("Ingrese la descripcion de la denuncia: ");
                /*INGRESANDO LA FECHA*/
                fecha = auxStread("Ingrese la fecha de la denuncia: ");
                /*CREANDO LA DENUNCIA*/
                denuncia = crearDenuncia(RUC, descripcion, fecha);
                /*LIBERACION DE MEMORIA*/
                free(RUC);
                free(descripcion);
                free(fecha);
                /*ERROR AL CREAR DENUNCIA*/
                if (denuncia == NULL) {
                    printf("Error al crear denuncia\n\n");
                    break;
                }
                /*AGREGANDO AL DENUNCIANTE A LA LISTA DE INTERVINIENTES*/
                rut = auxStread("Ingrese el RUT del denunciante: ");
                denunciante = crearInterviniente(rut, ROL_DENUNCIANTE, SIN_ESTADO_PROCESAL);
                free(rut);
                denuncia->denunciante = denunciante;
                /*AGREGANDO AL FISCAL A LA LISTA DE INTERVINIENTES*/
                rut = auxStread("Ingrese el RUT del fiscal que registra le denuncia: ");
                fiscal = crearInterviniente(rut, ROL_FISCAL, SIN_ESTADO_PROCESAL);
                free(rut);
                denuncia->fiscal = fiscal;
                /*SUBMENU #1 - CREAR CARPETA INVESTIGATIVA*/
                do {
                    printf("Desea crear una carpeta investigativa para esta denuncia ahora?\n\n");
                    printf("1. Si\n");
                    printf("2. No\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &opcion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (opcion != 1 && opcion != 2) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (opcion != 1 && opcion != 2);
                /*SUBMENU #1 - CREAR CARPETA INVESTIGATIVA - OPCION SI*/
                if (opcion == 1) {
                    denuncia->carpetaInvestigativa = crearCarpetaInvestigativa(denuncia);
                    agregarInterviniente(denuncia->carpetaInvestigativa, denunciante);
                    agregarInterviniente(denuncia->carpetaInvestigativa, fiscal);
                    denuncia->carpetaInvestigativa->clave = auxStread("Cree clave para la carpeta (Recomendacion: 4 digitos): ");
                    denuncia->carpetaInvestigativa->estadoCausa = EN_INVESTIGACION;
                    printf("ATENCION: Se ha modificado el estado de la causa - En investigacion\n\n");
                    printf("Carpeta investigativa creada e intervinentes agregados\n\n");
                    /*SUBMENU #1.2 - GESTIONAR LA CARPETA INVESTIGATIVA*/
                    printf("Desea gestionar la carpeta investigativa ahora?\n\n");
                    printf("1. Si\n");
                    printf("2. No\n\n");
                    printf("Seleccione una opcion: ");
                    if (scanf("%d", &opcion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    /*SUBMENU #1.2.1 - GESTIONAR LA CARPETA INVESTIGATIVA - SI*/
                    if (opcion == 1) {
                        menuCarpetasInvestigativas(denuncia);
                    }
                }
                /*SUBEMENU #1 - CREAR CARPETA INVESTIGATIVA - NO*/
                else {
                    denuncia->estadoSinCarpeta = ARCHIVADA_PROVISIONALMENTE;
                    printf("ATENCION: La denuncia ha sido archivada provisionalmente\n\n");
                    printf("Denuncia registrada sin carpeta investigativa\n\n");
                }
                /*SE AGREGA LA DENUNCIA A FISCALIA*/
                agregarDenuncia(fiscalia, denuncia);
                printf("Denuncia agregada correctamente\n\n");
                break;
            }
            case 2: {
                printf("===== CONSULTANDO DENUNCIA =====\n\n");
                /*INGRESANDO EL RUC A CONSULTAR*/
                RUC = auxStread("Ingrese el RUC a consultar: ");
                /*MOSTRANO LA DENUNCIA DEL RUC ASOCIADO SI ES QUE EXISTE Y SI ES QUE NO EXISTE MUESTRA MENSAJE*/
                mostrarDenunciaPorRUC(fiscalia, RUC);
                /*FUNCION DE BUSCAR PARA ASIGNAR Y TENER ACCESO A LA DENUNCIA CONSULTADA*/
                denuncia = buscarDenunciaPorRUC(fiscalia, RUC);
                if (denuncia != NULL) { /*SI EXISTE LA DENUNCIA CONSULTADA*/
                    if (denuncia->estadoSinCarpeta == ARCHIVADA_PROVISIONALMENTE) { /*SI LA DENUNCIA CONSULTADA ESTA ARCHIVADA PROVISIONALMENTE SE ABRE ESTE SUBMENU*/
                        do {
                            /*SUBMENU #1 - PARA TERMINAR UNA DENUNCIA SIN INVESTIGARLA*/
                            printf("Si considera que la denuncia no constituye un delito y es usted el fiscal a cargo puede darla por terminada sin investigarla, quiere hacer eso?\n\n");
                            printf("1. Si\n");
                            printf("2. No\n\n");
                            printf("Seleccione una opcion: ");
                            if (scanf("%d", &opcion) != 1) {
                                printf("Error, debe ingresar un numero\n\n");
                                while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                                opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                                continue;
                            }
                            /*SUBEMENU #1.1 - PARA TERMINAR UNA DENUNCIA SIN INVESTIGARLA - SI*/
                            if (opcion == 1) {
                                rut = auxStread("Ingrese su RUT para corroborar su autoria: "); /*SE PIDE EL RUT DEL FISCAL*/
                                if (strcmp(denuncia->fiscal->rut, rut) == 0) { /*SE VERIFICA SI ES EL MISMO QUE INGRESO DENUNCIA*/
                                    denuncia->estadoSinCarpeta = CERRADA_SIN_INVESTIGACION;
                                    printf("ATENCION: Se ha modificado el estado de la causa - Cerrada sin investigacion\n\n");
                                    free(rut);
                                }
                                /*SI NO SE INGRESA EL RUT EQUIVOCADO, NO SE PERMITE EL INGRESO*/
                                else {
                                    printf("RUT equivocado, no se ha podido corroborar su identidad\n\n");
                                    free(rut);
                                }
                                break;
                            }
                            if (opcion != 1 && opcion != 2) {
                                printf("Opcion invalida, intentelo nuevamente\n\n");
                            }
                        } while (opcion != 1 && opcion != 2);
                    }
                }
                free(RUC);
                break;
            }
            case 3: {
                printf("===== CONSULTANDO DENUNCIA =====\n\n");
                do {
                    printf("Seleccione el estado de la denuncia a consultar:\n\n");
                    printf("1. En investigacion\n");
                    printf("2. En juicio\n");
                    printf("3. Archivada provisionalmente\n");
                    printf("4. Cerrada\n");
                    printf("5. Cerrada sin investigacion\n\n");
                    printf("Ingrese opcion: ");
                    if (scanf("%d", &opcion) != 1) {
                        printf("Error, debe ingresar un numero\n\n");
                        while (getchar() != '\n'); /*Limpia el buffer de la entrada*/
                        opcion = 0; /*Para que vuelva a preguntar, si no continua*/
                        continue;
                    }
                    if (opcion != 1 && opcion != 2 && opcion != 3 && opcion != 4 && opcion != 5) {
                        printf("Opcion invalida, intentelo nuevamente\n\n");
                    }
                } while (opcion != 1 && opcion != 2 && opcion != 3 && opcion != 4 && opcion != 5);
                /*DEPENDIENDO DE LA OPCION INGRESADA SE MUESTRAN LAS DENUNCIAS CON EL ESTADO CORRESPONDIENTE*/
                mostrarDenunciaPorEstadoDenuncia(fiscalia, opcion);
                break;
            }
            case 0: {
                printf("Volviendo al menu anterior\n\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
                break;
            }
        }
    } while (opcion != 0);
}

/*===================================================MENU PRINCIPAL===================================================*/

void menuPrincipal(struct Fiscalia *fiscalia) {
    int opcion, opcionCrear;
    char *RUC;
    struct Denuncia *denuncia;
    do {
        printf("===== MENU PRINCIPAL =====\n\n");
        printf("1. Gestionar denuncias\n");
        printf("2. Gestionar carpetas investigativas\n");
        printf("3. Generar reportes\n");
        printf("4. Funciones extras\n");
        printf("0. Salir del programa\n\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        switch (opcion) {
            case 1: {
                menuDenuncias(fiscalia);
                break;
            }
            case 2: {
                printf("===== GESTIONANDO CARPETAS INVESTIGATIVAS =====\n");
                printf("\n");
                RUC = auxStread("Ingrese el RUC de la denuncia para gestionar su carpeta: ");
                denuncia = buscarDenunciaPorRUC(fiscalia, RUC);
                free(RUC);
                if (denuncia == NULL) {
                    printf("No existe denuncia con ese RUC\n");
                    break;
                }
                if (denuncia->carpetaInvestigativa == NULL) {
                    printf("La denuncia no tiene carpeta investigativa\n\n");
                    printf("Desea crear una carpeta investigativa para esta denuncia ahora?\n");
                    printf("\n");
                    printf("1. Si\n");
                    printf("2. No\n");
                    printf("\n");
                    printf("Seleccione una opcion: ");
                    scanf("%d", &opcionCrear);
                    if (opcionCrear == 1) {
                        denuncia->carpetaInvestigativa = crearCarpetaInvestigativa(denuncia);
                        agregarInterviniente(denuncia->carpetaInvestigativa, denuncia->denunciante);
                        agregarInterviniente(denuncia->carpetaInvestigativa, denuncia->fiscal);
                        denuncia->carpetaInvestigativa->clave = auxStread("Ingrese clave para la carpeta (4 digitos): ");
                        denuncia->carpetaInvestigativa->estadoCausa = EN_INVESTIGACION;
                        printf("ATENCION: Se ha modificado el estado de la causa - En investigacion\n\n");
                        printf("Carpeta investigativa creada e intervinentes agregados\n");
                        printf("\n");
                        menuCarpetasInvestigativas(denuncia);
                    }
                    else {
                        printf("No se creo ninguna carpeta investigativa\n");
                    }
                    break;
                }
                else {
                    menuCarpetasInvestigativas(denuncia);
                }
                break;
            }
            case 3: {
                menuReportes(fiscalia);
                break;
            }
            case 4:{
            	menuExtras(fiscalia);
                break;
            }
            case 0: {
                printf("Saliendo del programa...\n");
                break;
            }
            default: {
                printf("Opcion invalida\n\n");
            }
        }
    }while (opcion != 0);
}

/*========================================================MAIN========================================================*/

int main() {
    struct Fiscalia *fiscalia;
    fiscalia = crearFiscalia();
    if (fiscalia == NULL) {
        printf("Error\n");
        return 1;
    }
    menuPrincipal(fiscalia);
    free(fiscalia);
    return 0;
}