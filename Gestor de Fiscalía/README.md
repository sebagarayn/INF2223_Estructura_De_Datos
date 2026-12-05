**INF2223 - ESTRUCTURA DE DATOS (1° SEMESTRE 2025)**

**PONTIFICIA UNIVERSIDAD CATÓLICA DE VALPARAÍSO**

---

# Gestor de Fiscalía (C)

Programa de consola escrito en lenguaje C que simula el funcionamiento administrativo y judicial de una fiscalía, permitiendo gestionar denuncias, carpetas investigativas, intervinientes, resoluciones judiciales y reportes estadísticos.

## Funcionalidades principales

- **Gestión de Denuncias:** Registro por RUC, asignación de denunciante y fiscal, consulta por RUC o estado, y cierre sin investigación.
- **Carpetas Investigativas (protegidas por clave):**
  - **Declaraciones y Pruebas:** Registro y activación/desactivación de documentos por RUT.
  - **Resoluciones Judiciales:**
    - _Medidas cautelares y de protección_ (activas/inactivas).
    - _Decisiones_ (con ordenamiento burbuja y búsqueda secuencial por RUT).
    - _Sentencias_ (1ra, 2da y 3ra instancia: absolutorias o condenatorias).
    - _Diligencias_ (planificación, filtrado por prioridad/estado y eliminación mediante Árbol Binario de Búsqueda).
  - **Intervinientes:** Gestión de roles (denunciante, imputado, víctima, defensor, fiscal, testigo) y estado procesal.
- **Reportes:** Causas abiertas, sentencias condenatorias, archivos provisionales, medidas de protección activas, tasa de causas cerradas y reporte general.

## Estructuras de datos utilizadas

- **Listas enlazadas simples:** Denuncias, documentos y medidas.
- **Listas enlazadas circulares:** Intervinientes de cada causa.
- **Árbol Binario de Búsqueda (ABB):** Diligencias ordenadas por ID.
- **Arreglos estáticos:** Decisiones y sentencias.

## Requisitos

- Compilador de C (`gcc`, MinGW o Clang).

## Cómo compilar y ejecutar

1. Clona este repositorio y entra a la carpeta del proyecto:
   ```bash
   git clone https://github.com/sebagarayn/INF2223_Estructura_De_Datos.git
   cd INF2223_Estructura_De_Datos
   cd "Gestor de Fiscalía"
   ```
2. Compila el programa:

   ```bash
   gcc main.c -o fiscalia
   ```

3. Ejecútalo:

- Windows (PowerShell): .\fiscalia.exe
- Linux / macOS: ./fiscalia
