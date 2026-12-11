# Sistema de Gestión de Taller Mecánico — Versión 3 (POO y Modularización)

**Asignatura:** Programación 2 (Trimestre 2026-C)  
**Universidad:** Universidad Rafael Urdaneta — Facultad de Ingeniería (Escuela de Ingeniería de Computación)  
**Profesor:** Ing. Victor Kneider  
**Integrantes:** Leonardo Malaguera y María García  

---

## 1. Descripción General

Esta versión evoluciona el sistema de gestión del taller mecánico desde una arquitectura procedural basada en `struct` y funciones sueltas hacia una **arquitectura orientada a objetos (POO) y modularizada por dominio**.

Se preserva al 100% la funcionalidad del Proyecto 2 y la **compatibilidad binaria** con los archivos `.bin` existentes (acceso directo por ID, cabeceras `HeaderArchivo`, borrado lógico, integridad referencial, respaldos y reportes), reorganizando el código en clases encapsuladas, operaciones de dominio separadas y una capa de persistencia genérica mediante *templates* en C++17.

---

## 2. Estructura de Carpetas y Responsabilidades

```text
proyecto fase 1 y 2 y 3/
│
├── taller/
│   ├── taller.hpp / taller.cpp                 # Entidad Taller (datos generales del taller)
│   └── operacionestaller.hpp / .cpp            # Lógica de negocio del taller (inicialización, respaldo)
├── vehiculos/
│   ├── vehiculos.hpp / vehiculos.cpp           # Entidad Vehiculo encapsulada
│   └── operacionesvehiculos.hpp / .cpp         # Reglas de negocio (unicidad de placa, búsqueda, CRUD)
├── mecanicos/
│   ├── mecanico.hpp / mecanico.cpp             # Entidad Mecanico encapsulada
│   └── operacionesmecanicos.hpp / .cpp         # Reglas de negocio (unicidad de cédula, especialidad, CRUD)
├── repuestos/
│   ├── repuestos.hpp / repuestos.cpp           # Entidad Repuesto encapsulada
│   └── operacionesrepuestos.hpp / .cpp         # Reglas de negocio (stock, código único, alertas)
├── ordenes/
│   ├── ordenservicio.hpp / ordenservicio.cpp   # Entidad OrdenServicio (cabecera y estado de la orden)
│   ├── detalleorden.hpp / detalleorden.cpp     # Entidad DetalleOrden (líneas de repuestos por orden)
│   └── operacionesordenes.hpp / .cpp           # Operaciones compuestas (abrir, agregar/quitar línea, cerrar, anular)
├── persistencia/
│   ├── archivoheader.hpp                       # Estructura de metadatos del archivo binario
│   └── gestorarchivos.hpp                      # Plantilla genérica (template) para E/S binaria directa
├── reportes/
│   └── operacionesreportes.hpp / .cpp          # Consultas consolidadas, historial e inventario bajo stock
├── interfaz/
│   └── interfaz.hpp / interfaz.cpp             # Menús, captura de entrada por consola y formateo de tablas
├── utilidades/
│   ├── constantes.hpp                          # Rutas de archivos, límites y tamaños fijos
│   ├── resultado.hpp                           # Enumeraciones de estado y códigos de retorno
│   ├── validaciones.hpp / validaciones.cpp     # Validaciones sintácticas estáticas (no instanciable)
│   └── formatos.hpp / formatos.cpp             # Utilidades estáticas de presentación y fechas (no instanciable)
│
├── datos/                                      # Archivos binarios (.bin) compatibles con el Proyecto 2
├── pruebas/                                    # Entradas, salidas esperadas y resultados de regresión
├── proyecto.cpp                                # Punto de entrada mínimo (inicializa y delega en Interfaz)
├── Makefile                                    # Compilación separada e incremental con -Wall -Wextra
└── README_V3.md                                # Documentación de arquitectura y análisis
```

### Matriz de Responsabilidades y Validación en Tres Niveles

| Módulo / Capa | Responsabilidad Principal | Restricción (Lo que NO hace) |
| :--- | :--- | :--- |
| **Clases de Entidad** (`Taller`, `Vehiculo`, `Mecanico`, `Repuesto`, `OrdenServicio`, `DetalleOrden`) | Proteger sus atributos privados y validar reglas intrínsecas al propio registro mediante *setters* (ej. rangos numéricos, cadenas no vacías). | No abre archivos, no usa `cin`/`cout`, no consulta otros registros. |
| **Operaciones por Dominio** (`Operaciones*`) | Ejecutar reglas de negocio entre múltiples registros o archivos (unicidad de placa/cédula/código, verificación de dependencias antes de borrar, operaciones transaccionales). | No usa `cin`/`cout` ni calcula *offsets* de bytes manualmente. |
| **Persistencia** (`GestorArchivos`) | Leer y escribir encabezados y registros en archivos `.bin` mediante acceso directo por ID y recorrido secuencial genérico. | No conoce reglas de negocio ni tipos concretos de entidades. |
| **Interfaz** (`Interfaz`) | Gestionar los menús interactivos, leer datos del usuario e imprimir tablas y mensajes. | No abre archivos `.bin` ni modifica atributos privados directamente. |
| **Utilidades** (`Validaciones`, `Formatos`) | Proveer funciones estáticas puras de formato y validación sintáctica (placas, fechas, cédulas, rangos). | No se instancian ni conocen entidades o rutas de archivos. |
| **Punto de entrada** (`proyecto.cpp`) | Inicializar los archivos binarios necesarios y ceder el control a `Interfaz`. | No contiene menús, `switch` ni lógica de negocio. |

---

## 3. Instrucciones de Compilación y Ejecución

El proyecto utiliza un `Makefile` configurado para compilar cada unidad `.cpp` de manera independiente hacia su archivo objeto (`.o`) con generación automática de dependencias (`.d`), usando el estándar **C++17** y las banderas estrictas `-Wall -Wextra`.

### Compilar el proyecto (incremental)
```bash
make
```
Genera el ejecutable `proyecto.exe` (en Windows) o `proyecto` (en Linux/macOS) recompilando únicamente los archivos modificados.

### Limpiar archivos compilados (`.o`, `.d` y ejecutable)
```bash
make clean
```

### Ejecutar el sistema
En Windows (PowerShell / CMD):
```powershell
.\proyecto.exe
```
En Linux / macOS:
```bash
./proyecto
```

---

## 4. Firmas Públicas de Clases y Módulos

### 4.1 Clases de Entidad

Todas las entidades cumplen con:
- Atributos `private` con disposición en memoria idéntica a los `struct` del Proyecto 2.
- Constructor por defecto (estado inicial limpio, `eliminado = false`) y constructor parametrizado.
- *Getters* marcados como `const`.
- *Setters* con validación que retornan `bool` (si el valor es inválido, conservan el valor previo).
- Verificación de integridad interna (`estaCompleto() const`) y método estático `tamanio()`.
- Verificaciones en tiempo de compilación con `static_assert` (`sizeof` y `std::is_trivially_copyable`).

#### `Taller` (`taller/taller.hpp`)
```cpp
class Taller {
public:
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;

    bool setNombre(const char* v);
    bool setRif(const char* v);
    bool setDireccion(const char* v);
    bool setTelefono(const char* v);

    bool estaCompleto() const;
    static std::size_t tamanio();
};
```

#### `Vehiculo` (`vehiculos/vehiculos.hpp`)
```cpp
class Vehiculo {
public:
    Vehiculo();
    Vehiculo(int id, const char* placa, const char* marca, const char* modelo, int anio, const char* propietario, const char* telefono);

    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    const char* getPropietario() const;
    const char* getTelefono() const;
    bool isEliminado() const;
    std::time_t getFechaRegistro() const;

    bool setMarca(const char* v);
    bool setModelo(const char* v);
    bool setAnio(int v);
    bool setPropietario(const char* v);
    bool setTelefono(const char* v);
    void setEliminado(bool v);
    void asignarIdentidad(int idNuevo, std::time_t ahora);

    bool estaCompleto() const;
    static std::size_t tamanio();
};
```

#### `Mecanico` (`mecanicos/mecanico.hpp`)
```cpp
class Mecanico {
public:
    Mecanico();
    Mecanico(int id, const char* cedula, const char* nombre, const char* especialidad, const char* telefono);

    int getId() const;
    const char* getCedula() const;
    const char* getNombre() const;
    const char* getEspecialidad() const;
    const char* getTelefono() const;
    bool isEliminado() const;
    std::time_t getFechaRegistro() const;

    bool setNombre(const char* v);
    bool setEspecialidad(const char* v);
    bool setTelefono(const char* v);
    void setEliminado(bool v);
    void asignarIdentidad(int idNuevo, std::time_t ahora);

    bool estaCompleto() const;
    static std::size_t tamanio();
};
```

#### `Repuesto` (`repuestos/repuestos.hpp`)
```cpp
class Repuesto {
public:
    Repuesto();
    Repuesto(int id, const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo);

    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool isEliminado() const;
    std::time_t getFechaRegistro() const;

    bool setNombre(const char* v);
    bool setMarca(const char* v);
    bool setPrecio(float v);
    bool setStock(int v);
    bool setStockMinimo(int v);
    bool agregarStock(int cantidad);
    bool descontarStock(int cantidad);
    bool estaBajoStock() const;
    void setEliminado(bool v);
    void asignarIdentidad(int idNuevo, std::time_t ahora);

    bool estaCompleto() const;
    static std::size_t tamanio();
};
```

#### `OrdenServicio` y `DetalleOrden` (`ordenes/ordenservicio.hpp`, `ordenes/detalleorden.hpp`)
```cpp
class OrdenServicio {
public:
    OrdenServicio();
    OrdenServicio(int id, int idVehiculo, int idMecanico, const char* descripcion);

    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getDescripcion() const;
    EstadoOrden getEstado() const;
    float getCostoManoObra() const;
    float getTotal() const;
    bool isEliminado() const;
    std::time_t getFechaApertura() const;
    std::time_t getFechaCierre() const;

    bool setDescripcion(const char* v);
    bool setCostoManoObra(float v);
    void setTotal(float v);
    ResultadoOrden cerrar(float manoObra, const char* fechaCierre);
    ResultadoOrden anular();
    void setEliminado(bool v);
    void asignarIdentidad(int idNuevo, std::time_t ahora);

    bool estaCompleto() const;
    static std::size_t tamanio();
};

class DetalleOrden {
public:
    DetalleOrden();
    DetalleOrden(int id, int idOrden, int idRepuesto, int cantidad, float precioUnitario);

    int getId() const;
    int getIdOrden() const;
    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;
    float getSubtotal() const;
    bool isEliminado() const;

    bool setCantidad(int v);
    bool agregarCantidad(int extra);
    void setEliminado(bool v);
    void asignarIdentidad(int idNuevo);

    bool estaCompleto() const;
    static std::size_t tamanio();
};
```

### 4.2 Capa de Persistencia (`persistencia/gestorarchivos.hpp`)
```cpp
class GestorArchivos {
public:
    static bool inicializarArchivo(const char* ruta);
    static bool leerHeader(const char* ruta, HeaderArchivo& header);
    static bool actualizarHeader(const char* ruta, const HeaderArchivo& header);

    template <typename T>
    static bool guardar(const char* ruta, T& registro);

    template <typename T>
    static bool leerPorId(const char* ruta, int id, T& registro);

    template <typename T>
    static bool sobrescribir(const char* ruta, const T& registro);

    template <typename T>
    static bool marcarEliminado(const char* ruta, int id);

    template <typename T>
    static int contarActivos(const char* ruta);

    template <typename T, typename Func>
    static void recorrerActivos(const char* ruta, Func callback);
};
```

### 4.3 Módulos de Operaciones por Dominio, Interfaz y Utilidades

- **`OperacionesTaller` (`taller/operacionestaller.hpp`)**:
  - `static bool inicializarSistema();`
  - `static bool guardarTaller(const Taller& taller);`
  - `static bool obtenerTaller(Taller& taller);`
  - `static bool crearRespaldo();`
- **`OperacionesVehiculos` (`vehiculos/operacionesvehiculos.hpp`)**:
  - `static ResultadoOperacion registrar(Vehiculo& vehiculo);`
  - `static bool buscarPorId(int id, Vehiculo& vehiculo);`
  - `static bool buscarPorPlaca(const char* placa, Vehiculo& vehiculo);`
  - `static ResultadoOperacion actualizar(const Vehiculo& vehiculo);`
  - `static ResultadoOperacion eliminar(int id);`
  - `static int listarActivos(Vehiculo* arreglo, int maxElementos);`
- **`OperacionesMecanicos` (`mecanicos/operacionesmecanicos.hpp`)**:
  - `static ResultadoOperacion registrar(Mecanico& mecanico);`
  - `static bool buscarPorId(int id, Mecanico& mecanico);`
  - `static bool buscarPorCedula(const char* cedula, Mecanico& mecanico);`
  - `static ResultadoOperacion actualizar(const Mecanico& mecanico);`
  - `static ResultadoOperacion eliminar(int id);`
  - `static int listarActivos(Mecanico* arreglo, int maxElementos);`
- **`OperacionesRepuestos` (`repuestos/operacionesrepuestos.hpp`)**:
  - `static ResultadoOperacion registrar(Repuesto& repuesto);`
  - `static bool buscarPorId(int id, Repuesto& repuesto);`
  - `static bool buscarPorCodigo(const char* codigo, Repuesto& repuesto);`
  - `static ResultadoOperacion actualizar(const Repuesto& repuesto);`
  - `static ResultadoOperacion ajustarStock(int id, int delta);`
  - `static ResultadoOperacion eliminar(int id);`
  - `static int listarActivos(Repuesto* arreglo, int maxElementos);`
- **`OperacionesOrdenes` (`ordenes/operacionesordenes.hpp`)**:
  - `static ResultadoOrden abrirOrden(OrdenServicio& orden);`
  - `static ResultadoOrden agregarRepuesto(int idOrden, int idRepuesto, int cantidad);`
  - `static ResultadoOrden quitarRepuesto(int idOrden, int idRepuesto);`
  - `static ResultadoOrden cerrarOrden(int idOrden, float costoManoObra, const char* fechaCierre);`
  - `static ResultadoOrden anularOrden(int idOrden);`
  - `static bool buscarPorId(int idOrden, OrdenServicio& orden);`
  - `static int obtenerDetalles(int idOrden, DetalleOrden* detalles, int maxDetalles);`
- **`OperacionesReportes` (`reportes/operacionesreportes.hpp`)**:
  - `static int historialPorVehiculo(int idVehiculo, OrdenServicio* ordenes, int maxOrdenes);`
  - `static int ordenesPorMecanico(int idMecanico, OrdenServicio* ordenes, int maxOrdenes);`
  - `static int repuestosBajoStock(Repuesto* repuestos, int maxRepuestos);`
  - `static float calcularIngresosTotales();`
- **`Interfaz` (`interfaz/interfaz.hpp`)**:
  - `void ejecutar();` (ciclo principal del menú interactivo y delegación hacia los módulos de operaciones).
- **`Validaciones` y `Formatos` (`utilidades/validaciones.hpp`, `utilidades/formatos.hpp`)**:
  - Clases no instanciables (`Validaciones() = delete;`, `Formatos() = delete;`) con métodos `static` (`mayorQue`, `mayorOIgual`, `enRango`, `noVacio`, `placaValida`, `cedulaValida`, `fechaValida`, `formatearFecha`, `igualSinMayusculas`).

---

## 5. Interfaz Mínima Exigida por `GestorArchivos<T>`

Para que la clase plantilla `GestorArchivos` opere de forma genérica sobre cualquier entidad `T` sin conocer sus atributos internos, todo tipo `T` debe cumplir el siguiente contrato mínimo:

| Requisito / Método | Firma esperada | Por qué es necesario en `GestorArchivos<T>` |
| :--- | :--- | :--- |
| **Trivialmente copiable** | `std::is_trivially_copyable<T>::value == true` | Permite serializar y deserializar bytes directamente con `std::fstream::write` y `std::fstream::read` sin invocar constructores ni punteros internos. |
| **Constructor por defecto** | `T::T()` | Permite instanciar un buffer temporal `T registro;` antes de volcar los bytes leídos desde disco o durante el recorrido secuencial. |
| **`getId()`** | `int getId() const` | Permite validar coherencia del ID leído y ubicar el desplazamiento exacto en el archivo mediante `(id - 1) * sizeof(T)`. |
| **`isEliminado()`** | `bool isEliminado() const` | Permite al gestor filtrar registros marcados con borrado lógico en las operaciones `contarActivos` y `recorrerActivos`. |
| **`setEliminado(bool)`** | `void setEliminado(bool)` | Permite implementar la operación genérica `marcarEliminado(ruta, id)` sin conocer el resto de campos de `T`. |
| **`asignarIdentidad(...)`** | `void asignarIdentidad(int id, ...)` | Permite asignar el ID autoincremental proveniente del `HeaderArchivo` al guardar un registro nuevo. |

---

## 6. Diseño de la Orden y su Detalle (Sección 3.3)

En nuestro diseño binario heredado del Proyecto 2, las líneas de repuestos **no forman parte del arreglo interno de `OrdenServicio`**, sino que se almacenan en un archivo separado (`detalles.bin`) mediante la entidad `DetalleOrden`, vinculadas por `idOrden`.

**¿Dónde viven las reglas de las líneas y por qué?**  
Viven en el módulo **`OperacionesOrdenes` (`ordenes/operacionesordenes.cpp`)**.  
- **Justificación:** Un objeto `OrdenServicio` individual en memoria solo conoce su cabecera (`id`, `idVehiculo`, `idMecanico`, `estado`, `costoManoObra`, `total`) y no tiene visibilidad sobre los registros almacenados en `detalles.bin` ni sobre el inventario en `repuestos.bin`. Por lo tanto, operaciones como:
  1. Verificar que la orden esté `ABIERTA`,
  2. Comprobar stock suficiente en `repuestos.bin`,
  3. Acumular la cantidad si el mismo repuesto ya existe en la orden (conservando el precio histórico),
  4. Respetar el límite máximo de líneas por orden, y
  5. Recalcular el `total` de `OrdenServicio` y actualizar el stock en disco,  
  involucran múltiples archivos y entidades, correspondiendo estrictamente a la capa de **Operaciones por Dominio** bajo el principio de responsabilidad única.

---

## 7. Verificación de Casos de Uso y Regresión

- **Caso de Uso 1 (Compatibilidad binaria):** Los archivos `.bin` del Proyecto 2 se colocaron intactos en `datos/`. El sistema lee y lista vehículos, mecánicos, repuestos y órdenes con 4 o más líneas manteniendo sus precios históricos y totales exactos.
- **Caso de Uso 2 (Regresión contra Proyecto 2):** Al ejecutar el flujo de pruebas automatizado (`pruebas/`) y comparar la salida estándar mediante `diff`, los resultados funcionales y cálculos coinciden con el Proyecto 2. Las únicas diferencias son cosméticas (encabezados de menú reorganizados bajo `Interfaz` y mensajes estandarizados desde `ResultadoOrden` / `Validaciones`).
- **Caso de Uso 3 (Encapsulamiento en *setters*):** Al intentar asignar `anio = 1900` en un `Vehiculo`, `setAnio(1900)` retorna `false` y el objeto conserva su año anterior. Al intentar registrar un `Repuesto` con `precio = 0.0f`, `estaCompleto()` / `setPrecio` rechaza la operación antes de tocar el archivo binario.
- **Caso de Uso 4 (Protección con `static_assert`):** Al agregar temporalmente `std::string prueba;` a `Vehiculo`, el compilador detiene la compilación inmediatamente con el mensaje:
  ```text
  error: static assertion failed: Vehiculo debe poder escribirse byte a byte
     static_assert(std::is_trivially_copyable<Vehiculo>::value,
  ```
- **Caso de Uso 5 (Compilación incremental):** Tras `make clean && make`, al modificar únicamente `repuestos/repuestos.cpp` y ejecutar `make`, solo se recompila `repuestos/repuestos.o` y se vuelve a enlazar `proyecto.exe`.
- **Caso de Uso 6 (Utilidades no instanciables):** Al escribir `Validaciones v;` en `proyecto.cpp`, la compilación falla con `error: use of deleted function 'Validaciones::Validaciones()'`.

---

## 8. Preguntas de Análisis

### 1. ¿Por qué los métodos `template` deben implementarse en el `.hpp`?
En C++, una plantilla (*template*) no es una función compilada ni código máquina en sí misma, sino un **molde** que el compilador utiliza para generar código concreto recién cuando encuentra una llamada con tipos específicos (por ejemplo, `GestorArchivos::guardar<Vehiculo>(...)`).

Cuando movimos temporalmente la implementación de `GestorArchivos::guardar` a `gestorarchivos.cpp` y compilamos, ocurrió un **error de enlazado (*linker error*)**:
```text
undefined reference to `bool GestorArchivos::guardar<Vehiculo>(char const*, Vehiculo&)'
```
Esto sucede porque, al compilar `gestorarchivos.cpp` por separado, el compilador no sabe con qué tipos `T` (`Vehiculo`, `Mecanico`, `Repuesto`, etc.) será instanciada la plantilla en otros archivos `.cpp`, por lo que no genera código objeto para esas especializaciones. Y cuando compila `operacionesvehiculos.cpp`, solo ve la declaración en el `.hpp` sin su cuerpo. Al mantener la implementación completa en `gestorarchivos.hpp`, cada unidad de compilación que incluye el encabezado dispone del código fuente de la plantilla para instanciarla con los tipos que utilice.

---

### 2. Además de `std::string`, ¿qué otros dos cambios en una clase de entidad hacen fallar el `static_assert` de `is_trivially_copyable`? ¿Qué pasaría con `read` / `write` si se permitieran?

1. **Agregar una función virtual (`virtual`) o heredar de una clase con métodos virtuales:**  
   Al declarar un método como `virtual`, el compilador inserta ocultamente dentro de cada objeto un puntero oculto (*vptr*) que apunta a la tabla de funciones virtuales (*vtable*) en la memoria del proceso. Eso rompe `std::is_trivially_copyable` (y además aumenta el `sizeof` de la clase).
2. **Definir un destructor personalizado o constructor de copia no trivial (ej. `~Vehiculo() {}`):**  
   Definir explícitamente un destructor o constructor de copia indica al compilador que el ciclo de vida de los recursos del objeto requiere lógica especial, dejando de ser trivialmente copiable.

**¿Qué le pasaría a `read` y `write` si esos cambios se permitieran?**  
`write` volcaría direcciones de memoria del proceso actual (como el *vptr* o punteros internos de memoria dinámica) directamente al archivo `.bin`. Cuando el programa se cierre y se vuelva a abrir en otra ejecución, esas direcciones de memoria ya no existen o apuntan a zonas inválidas; al hacer `read` byte a byte sobre un objeto con *vptr* o punteros corruptos, se produciría corrupción de memoria, fallos de segmentación (*Segmentation Fault*) o ejecución de código arbitrario al invocar métodos.

---

### 3. La regla "placa única entre los vehículos activos" no puede implementarse en el *setter* de `Vehiculo`. ¿Por qué? ¿Dónde la ubicaron?

**¿Por qué no puede estar en el *setter* de `Vehiculo`?**  
Porque un objeto `Vehiculo` representa **una única instancia en memoria** y solo conoce sus propios atributos (`placa`, `marca`, `modelo`, `anio`, etc.). El objeto no tiene acceso al archivo `vehiculos.bin` ni al resto de vehículos registrados en el taller; darle acceso al disco acoplaría la entidad a la capa de persistencia y violaría el principio de responsabilidad única.

**¿Dónde se ubicó?**  
Se ubicó en el módulo de operaciones de dominio **`OperacionesVehiculos` (`vehiculos/operacionesvehiculos.cpp`)**, dentro de la función de registro (`registrar`). Antes de asignar un ID y guardar en disco, `OperacionesVehiculos` utiliza el recorrido genérico de `GestorArchivos` sobre `vehiculos.bin` para verificar que ningún vehículo activo (`!isEliminado()`) posea la misma placa.