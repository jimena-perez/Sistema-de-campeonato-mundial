#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ================================================================
// PROYECTO PROGRAMADO - SISTEMA DE GESTION DE CAMPEONATO MUNDIAL
// Hecho con logica basica de principiante:
// - struct
// - punteros
// - listas enlazadas simples, dobles y circular
// - menus con do while
// - validaciones con if, while y cin.fail()
// ================================================================

// -------------------------------
// DECLARACION ADELANTADA DE STRUCTS
// -------------------------------
struct Grupo;
struct Sede;
struct Seleccion;
struct Jugador;
struct Partido;
struct Arbitro;
struct Estadistica;
struct Historial;
struct PartidoArbitrado;

// -------------------------------
// LISTA SIMPLE: GRUPOS
// -------------------------------
struct Grupo{
    int idGrupo;
    string nombreGrupo;
    int cantidadSelecciones;
    Grupo *siguiente;
};

// -------------------------------
// LISTA SIMPLE: SEDES
// Insercion ordenada por ciudad
// -------------------------------
struct Sede{
    int idSede;
    string nombreEstadio;
    string ciudad;
    int capacidad;
    Sede *siguiente;
};

// -------------------------------
// LISTA DOBLE: JUGADORES
// Cada seleccion tiene su propia sublista doble de jugadores
// -------------------------------
struct Jugador{
    int idJugador;
    string nombreCompleto;
    int edad;
    string posicion;
    int numeroCamiseta;
    Seleccion *seleccion;
    Jugador *anterior;
    Jugador *siguiente;
};

// -------------------------------
// LISTA SIMPLE: SELECCIONES
// Cada seleccion enlaza a su grupo y tiene sublista de jugadores
// -------------------------------
struct Seleccion{
    int idSeleccion;
    string pais;
    string confederacion;
    string directorTecnico;
    Grupo *grupo;
    Jugador *inicioJugadores;
    Jugador *finJugadores;
    Seleccion *siguiente;
};

// -------------------------------
// SUBLISTA DE PARTIDOS ARBITRADOS
// -------------------------------
struct PartidoArbitrado{
    Partido *partido;
    PartidoArbitrado *siguiente;
};

// -------------------------------
// LISTA DOBLE: ARBITROS
// Cada arbitro tiene una sublista de partidos arbitrados
// -------------------------------
struct Arbitro{
    int idArbitro;
    string nombre;
    string nacionalidad;
    string categoriaFIFA;
    PartidoArbitrado *partidosArbitrados;
    Arbitro *anterior;
    Arbitro *siguiente;
};

// -------------------------------
// LISTA DOBLE: PARTIDOS
// Insercion ordenada por fecha
// -------------------------------
struct Partido{
    int idPartido;
    string fecha; // formato AAAA-MM-DD
    string fase;
    Seleccion *local;
    Seleccion *visitante;
    Sede *sede;
    Arbitro *arbitro;
    int marcadorLocal;
    int marcadorVisitante;
    Partido *anterior;
    Partido *siguiente;
};

// -------------------------------
// LISTA DOBLE: ESTADISTICAS
// Asociada a jugador y partido
// -------------------------------
struct Estadistica{
    int idEstadistica;
    int goles;
    int asistencias;
    int tarjetasAmarillas;
    int tarjetasRojas;
    Jugador *jugador;
    Partido *partido;
    Estadistica *anterior;
    Estadistica *siguiente;
};

// -------------------------------
// LISTA CIRCULAR: HISTORIAL DE RESULTADOS
// Insercion ordenada por fecha
// -------------------------------
struct Historial{
    int idRegistro;
    string fecha;
    Partido *partido;
    Historial *siguiente;
};

// -------------------------------
// PUNTEROS PRINCIPALES DE LAS LISTAS
// -------------------------------
Grupo *inicioGrupos = NULL;
Sede *inicioSedes = NULL;
Seleccion *inicioSelecciones = NULL;
Partido *inicioPartidos = NULL;
Partido *finPartidos = NULL;
Arbitro *inicioArbitros = NULL;
Arbitro *finArbitros = NULL;
Estadistica *inicioEstadisticas = NULL;
Estadistica *finEstadisticas = NULL;
Historial *inicioHistorial = NULL;

// ================================================================
// FUNCIONES DE VALIDACION BASICA
// ================================================================

int leerEntero(string mensaje, int minimo, int maximo){
    int numero;
    bool valido = false;

    do{
        cout << mensaje;
        cin >> numero;

        // Manejo de error basico:
        // Si el usuario escribe letras donde se piden numeros, cin falla.
        // Entonces se limpia el error y se borra lo que quedo escrito.
        if(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: debe ingresar solo numeros.\n";
        }
        else{
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if(numero < minimo || numero > maximo){
                cout << "Error: el numero debe estar entre " << minimo << " y " << maximo << ".\n";
            }
            else{
                valido = true;
            }
        }
    }while(valido == false);

    return numero;
}

string leerTexto(string mensaje){
    string texto;
    do{
        cout << mensaje;
        getline(cin, texto);

        if(texto == ""){
            cout << "Error: no puede dejar este dato vacio.\n";
        }
    }while(texto == "");

    return texto;
}

string leerFecha(){
    string fecha;
    bool valido = false;

    do{
        cout << "Ingrese la fecha en formato AAAA-MM-DD. Ejemplo: 2026-06-20: ";
        getline(cin, fecha);

        // Validacion sencilla de formato.
        // No revisa meses exactos, pero si que tenga 10 caracteres y guiones.
        if(fecha.length() == 10 && fecha[4] == '-' && fecha[7] == '-'){
            valido = true;
        }
        else{
            cout << "Error: formato incorrecto. Use AAAA-MM-DD.\n";
        }
    }while(valido == false);

    return fecha;
}

void pausar(){
    cout << "\nPresione ENTER para continuar...";
    cin.get();
}

// ================================================================
// FUNCIONES DE BUSQUEDA
// ================================================================

Grupo* buscarGrupo(int id){
    Grupo *actual = inicioGrupos;
    while(actual != NULL){
        if(actual->idGrupo == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

Sede* buscarSede(int id){
    Sede *actual = inicioSedes;
    while(actual != NULL){
        if(actual->idSede == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

Seleccion* buscarSeleccion(int id){
    Seleccion *actual = inicioSelecciones;
    while(actual != NULL){
        if(actual->idSeleccion == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

Jugador* buscarJugador(int id){
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            if(jug->idJugador == id){
                return jug;
            }
            jug = jug->siguiente;
        }
        sel = sel->siguiente;
    }
    return NULL;
}

Partido* buscarPartido(int id){
    Partido *actual = inicioPartidos;
    while(actual != NULL){
        if(actual->idPartido == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

Arbitro* buscarArbitro(int id){
    Arbitro *actual = inicioArbitros;
    while(actual != NULL){
        if(actual->idArbitro == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

Estadistica* buscarEstadistica(int id){
    Estadistica *actual = inicioEstadisticas;
    while(actual != NULL){
        if(actual->idEstadistica == id){
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

// ================================================================
// FUNCIONES MOSTRAR BASICAS
// ================================================================

void mostrarGrupos(){
    Grupo *actual = inicioGrupos;
    cout << "\n========== LISTA DE GRUPOS ==========" << endl;

    if(actual == NULL){
        cout << "No hay grupos registrados.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idGrupo << endl;
        cout << "Nombre: " << actual->nombreGrupo << endl;
        cout << "Cantidad de selecciones: " << actual->cantidadSelecciones << endl;
        cout << "-------------------------------------" << endl;
        actual = actual->siguiente;
    }
}

void mostrarSedes(){
    Sede *actual = inicioSedes;
    cout << "\n========== LISTA DE SEDES ==========" << endl;

    if(actual == NULL){
        cout << "No hay sedes registradas.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idSede << endl;
        cout << "Estadio: " << actual->nombreEstadio << endl;
        cout << "Ciudad: " << actual->ciudad << endl;
        cout << "Capacidad: " << actual->capacidad << endl;
        cout << "-----------------------------------" << endl;
        actual = actual->siguiente;
    }
}

void mostrarSelecciones(){
    Seleccion *actual = inicioSelecciones;
    cout << "\n========== LISTA DE SELECCIONES ==========" << endl;

    if(actual == NULL){
        cout << "No hay selecciones registradas.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idSeleccion << endl;
        cout << "Pais: " << actual->pais << endl;
        cout << "Confederacion: " << actual->confederacion << endl;
        cout << "Director tecnico: " << actual->directorTecnico << endl;
        if(actual->grupo != NULL){
            cout << "Grupo: " << actual->grupo->nombreGrupo << endl;
        }
        else{
            cout << "Grupo: Sin grupo" << endl;
        }
        cout << "-----------------------------------------" << endl;
        actual = actual->siguiente;
    }
}

void mostrarArbitros(){
    Arbitro *actual = inicioArbitros;
    cout << "\n========== LISTA DE ARBITROS ==========" << endl;

    if(actual == NULL){
        cout << "No hay arbitros registrados.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idArbitro << endl;
        cout << "Nombre: " << actual->nombre << endl;
        cout << "Nacionalidad: " << actual->nacionalidad << endl;
        cout << "Categoria FIFA: " << actual->categoriaFIFA << endl;
        cout << "--------------------------------------" << endl;
        actual = actual->siguiente;
    }
}

void mostrarPartidosAscendente(){
    Partido *actual = inicioPartidos;
    cout << "\n========== PARTIDOS POR FECHA ASCENDENTE ==========" << endl;

    if(actual == NULL){
        cout << "No hay partidos registrados.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idPartido << endl;
        cout << "Fecha: " << actual->fecha << endl;
        cout << "Fase: " << actual->fase << endl;
        cout << "Local: " << actual->local->pais << " - Visitante: " << actual->visitante->pais << endl;
        cout << "Marcador: " << actual->marcadorLocal << " - " << actual->marcadorVisitante << endl;
        cout << "Sede: " << actual->sede->nombreEstadio << endl;
        cout << "Arbitro: " << actual->arbitro->nombre << endl;
        cout << "--------------------------------------------------" << endl;
        actual = actual->siguiente;
    }
}

void mostrarPartidosDescendente(){
    Partido *actual = finPartidos;
    cout << "\n========== PARTIDOS POR FECHA DESCENDENTE ==========" << endl;

    if(actual == NULL){
        cout << "No hay partidos registrados.\n";
    }

    while(actual != NULL){
        cout << "ID: " << actual->idPartido << endl;
        cout << "Fecha: " << actual->fecha << endl;
        cout << "Fase: " << actual->fase << endl;
        cout << "Local: " << actual->local->pais << " - Visitante: " << actual->visitante->pais << endl;
        cout << "Marcador: " << actual->marcadorLocal << " - " << actual->marcadorVisitante << endl;
        cout << "--------------------------------------------------" << endl;
        actual = actual->anterior;
    }
}

void mostrarEstadisticas(){
    Estadistica *actual = inicioEstadisticas;
    cout << "\n========== LISTA DE ESTADISTICAS ==========" << endl;

    if(actual == NULL){
        cout << "No hay estadisticas registradas.\n";
    }

    while(actual != NULL){
        cout << "ID estadistica: " << actual->idEstadistica << endl;
        cout << "Jugador: " << actual->jugador->nombreCompleto << endl;
        cout << "Partido ID: " << actual->partido->idPartido << endl;
        cout << "Goles: " << actual->goles << endl;
        cout << "Asistencias: " << actual->asistencias << endl;
        cout << "Amarillas: " << actual->tarjetasAmarillas << endl;
        cout << "Rojas: " << actual->tarjetasRojas << endl;
        cout << "------------------------------------------" << endl;
        actual = actual->siguiente;
    }
}

// ================================================================
// INSERTAR GRUPO - LISTA SIMPLE AL FINAL
// ================================================================

void insertarGrupoDirecto(int id, string nombre){
    Grupo *nuevo = new Grupo();
    nuevo->idGrupo = id;
    nuevo->nombreGrupo = nombre;
    nuevo->cantidadSelecciones = 0;
    nuevo->siguiente = NULL;

    if(inicioGrupos == NULL){
        inicioGrupos = nuevo;
    }
    else{
        Grupo *actual = inicioGrupos;
        while(actual->siguiente != NULL){
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }
}

void insertarGrupo(){
    cout << "\n--- INSERTAR GRUPO ---\n";
    cout << "El ID del grupo debe ser numerico y no repetido.\n";

    int id = leerEntero("Ingrese ID del grupo: ", 1, 9999);
    if(buscarGrupo(id) != NULL){
        cout << "Error: ya existe un grupo con ese ID.\n";
        return;
    }

    string nombre = leerTexto("Ingrese nombre del grupo. Ejemplo: Grupo A: ");
    insertarGrupoDirecto(id, nombre);
    cout << "Grupo insertado correctamente.\n";
}

void modificarGrupo(){
    mostrarGrupos();
    int id = leerEntero("Ingrese el ID del grupo que desea modificar: ", 1, 9999);
    Grupo *grupo = buscarGrupo(id);

    if(grupo == NULL){
        cout << "No existe ese grupo.\n";
        return;
    }

    grupo->nombreGrupo = leerTexto("Nuevo nombre del grupo: ");
    cout << "Grupo modificado correctamente.\n";
}

void eliminarGrupo(){
    mostrarGrupos();
    int id = leerEntero("Ingrese ID del grupo a eliminar: ", 1, 9999);

    Seleccion *sel = inicioSelecciones;
    while(sel != NULL){
        if(sel->grupo != NULL && sel->grupo->idGrupo == id){
            cout << "No se puede eliminar. Hay selecciones usando este grupo.\n";
            return;
        }
        sel = sel->siguiente;
    }

    Grupo *actual = inicioGrupos;
    Grupo *anterior = NULL;

    while(actual != NULL && actual->idGrupo != id){
        anterior = actual;
        actual = actual->siguiente;
    }

    if(actual == NULL){
        cout << "No existe ese grupo.\n";
        return;
    }

    if(anterior == NULL){
        inicioGrupos = actual->siguiente;
    }
    else{
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
    cout << "Grupo eliminado correctamente.\n";
}

// ================================================================
// INSERTAR SEDE - LISTA SIMPLE ORDENADA POR CIUDAD
// ================================================================

void insertarSedeDirecto(int id, string estadio, string ciudad, int capacidad){
    Sede *nuevo = new Sede();
    nuevo->idSede = id;
    nuevo->nombreEstadio = estadio;
    nuevo->ciudad = ciudad;
    nuevo->capacidad = capacidad;
    nuevo->siguiente = NULL;

    if(inicioSedes == NULL || ciudad < inicioSedes->ciudad){
        nuevo->siguiente = inicioSedes;
        inicioSedes = nuevo;
    }
    else{
        Sede *actual = inicioSedes;
        while(actual->siguiente != NULL && actual->siguiente->ciudad < ciudad){
            actual = actual->siguiente;
        }
        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
    }
}

void insertarSede(){
    cout << "\n--- INSERTAR SEDE ---\n";
    cout << "El ID debe ser numerico y sin repetir. La capacidad debe ser positiva.\n";

    int id = leerEntero("Ingrese ID de la sede: ", 1, 9999);
    if(buscarSede(id) != NULL){
        cout << "Error: ya existe una sede con ese ID.\n";
        return;
    }

    string estadio = leerTexto("Ingrese nombre del estadio: ");
    string ciudad = leerTexto("Ingrese ciudad: ");
    int capacidad = leerEntero("Ingrese capacidad. Solo numeros positivos: ", 1, 300000);

    insertarSedeDirecto(id, estadio, ciudad, capacidad);
    cout << "Sede insertada correctamente.\n";
}

void modificarSede(){
    mostrarSedes();
    int id = leerEntero("Ingrese ID de la sede a modificar: ", 1, 9999);
    Sede *sede = buscarSede(id);

    if(sede == NULL){
        cout << "No existe esa sede.\n";
        return;
    }

    sede->nombreEstadio = leerTexto("Nuevo nombre del estadio: ");
    sede->ciudad = leerTexto("Nueva ciudad: ");
    sede->capacidad = leerEntero("Nueva capacidad: ", 1, 300000);
    cout << "Sede modificada correctamente.\n";
}

void eliminarSede(){
    mostrarSedes();
    int id = leerEntero("Ingrese ID de la sede a eliminar: ", 1, 9999);

    Partido *part = inicioPartidos;
    while(part != NULL){
        if(part->sede->idSede == id){
            cout << "No se puede eliminar. Hay partidos jugando en esa sede.\n";
            return;
        }
        part = part->siguiente;
    }

    Sede *actual = inicioSedes;
    Sede *anterior = NULL;

    while(actual != NULL && actual->idSede != id){
        anterior = actual;
        actual = actual->siguiente;
    }

    if(actual == NULL){
        cout << "No existe esa sede.\n";
        return;
    }

    if(anterior == NULL){
        inicioSedes = actual->siguiente;
    }
    else{
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
    cout << "Sede eliminada correctamente.\n";
}

// ================================================================
// INSERTAR SELECCION - LISTA SIMPLE AL FINAL
// ================================================================

void insertarSeleccionDirecto(int id, string pais, string confederacion, string dt, int idGrupo){
    Grupo *grupo = buscarGrupo(idGrupo);
    if(grupo == NULL){
        return;
    }

    Seleccion *nuevo = new Seleccion();
    nuevo->idSeleccion = id;
    nuevo->pais = pais;
    nuevo->confederacion = confederacion;
    nuevo->directorTecnico = dt;
    nuevo->grupo = grupo;
    nuevo->inicioJugadores = NULL;
    nuevo->finJugadores = NULL;
    nuevo->siguiente = NULL;

    if(inicioSelecciones == NULL){
        inicioSelecciones = nuevo;
    }
    else{
        Seleccion *actual = inicioSelecciones;
        while(actual->siguiente != NULL){
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }

    grupo->cantidadSelecciones++;
}

void insertarSeleccion(){
    cout << "\n--- INSERTAR SELECCION ---\n";
    cout << "El ID debe ser numerico y sin repetir. Debe elegir un grupo existente.\n";

    int id = leerEntero("Ingrese ID de la seleccion: ", 1, 9999);
    if(buscarSeleccion(id) != NULL){
        cout << "Error: ya existe una seleccion con ese ID.\n";
        return;
    }

    string pais = leerTexto("Ingrese pais de la seleccion: ");
    string conf = leerTexto("Ingrese confederacion. Ejemplo: CONMEBOL, UEFA, CONCACAF: ");
    string dt = leerTexto("Ingrese nombre del director tecnico: ");

    mostrarGrupos();
    int idGrupo = leerEntero("Ingrese ID del grupo al que pertenece: ", 1, 9999);
    if(buscarGrupo(idGrupo) == NULL){
        cout << "Error: no existe ese grupo.\n";
        return;
    }

    insertarSeleccionDirecto(id, pais, conf, dt, idGrupo);
    cout << "Seleccion insertada correctamente.\n";
}

void modificarSeleccion(){
    mostrarSelecciones();
    int id = leerEntero("Ingrese ID de seleccion a modificar: ", 1, 9999);
    Seleccion *sel = buscarSeleccion(id);

    if(sel == NULL){
        cout << "No existe esa seleccion.\n";
        return;
    }

    sel->pais = leerTexto("Nuevo pais: ");
    sel->confederacion = leerTexto("Nueva confederacion: ");
    sel->directorTecnico = leerTexto("Nuevo director tecnico: ");

    cout << "Si desea cambiar el grupo, ingrese el nuevo ID.\n";
    mostrarGrupos();
    int nuevoIdGrupo = leerEntero("ID de grupo: ", 1, 9999);
    Grupo *nuevoGrupo = buscarGrupo(nuevoIdGrupo);

    if(nuevoGrupo == NULL){
        cout << "No existe ese grupo. Se mantiene el grupo anterior.\n";
    }
    else{
        if(sel->grupo != NULL){
            sel->grupo->cantidadSelecciones--;
        }
        sel->grupo = nuevoGrupo;
        nuevoGrupo->cantidadSelecciones++;
    }

    cout << "Seleccion modificada correctamente.\n";
}

void eliminarSeleccion(){
    mostrarSelecciones();
    int id = leerEntero("Ingrese ID de seleccion a eliminar: ", 1, 9999);

    Partido *p = inicioPartidos;
    while(p != NULL){
        if(p->local->idSeleccion == id || p->visitante->idSeleccion == id){
            cout << "No se puede eliminar. Esta seleccion tiene partidos registrados.\n";
            return;
        }
        p = p->siguiente;
    }

    Seleccion *actual = inicioSelecciones;
    Seleccion *anterior = NULL;

    while(actual != NULL && actual->idSeleccion != id){
        anterior = actual;
        actual = actual->siguiente;
    }

    if(actual == NULL){
        cout << "No existe esa seleccion.\n";
        return;
    }

    if(actual->inicioJugadores != NULL){
        cout << "No se puede eliminar. Primero elimine sus jugadores.\n";
        return;
    }

    if(actual->grupo != NULL){
        actual->grupo->cantidadSelecciones--;
    }

    if(anterior == NULL){
        inicioSelecciones = actual->siguiente;
    }
    else{
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
    cout << "Seleccion eliminada correctamente.\n";
}

// ================================================================
// JUGADORES - SUBLISTA DOBLE ORDENADA POR NUMERO DE CAMISETA
// ================================================================

void insertarJugadorDirecto(int id, string nombre, int edad, string posicion, int camiseta, int idSeleccion){
    Seleccion *sel = buscarSeleccion(idSeleccion);
    if(sel == NULL){
        return;
    }

    Jugador *nuevo = new Jugador();
    nuevo->idJugador = id;
    nuevo->nombreCompleto = nombre;
    nuevo->edad = edad;
    nuevo->posicion = posicion;
    nuevo->numeroCamiseta = camiseta;
    nuevo->seleccion = sel;
    nuevo->anterior = NULL;
    nuevo->siguiente = NULL;

    // Insertar ordenado por numero de camiseta para que el reporte salga ordenado.
    if(sel->inicioJugadores == NULL){
        sel->inicioJugadores = nuevo;
        sel->finJugadores = nuevo;
    }
    else if(camiseta < sel->inicioJugadores->numeroCamiseta){
        nuevo->siguiente = sel->inicioJugadores;
        sel->inicioJugadores->anterior = nuevo;
        sel->inicioJugadores = nuevo;
    }
    else{
        Jugador *actual = sel->inicioJugadores;
        while(actual->siguiente != NULL && actual->siguiente->numeroCamiseta < camiseta){
            actual = actual->siguiente;
        }

        nuevo->siguiente = actual->siguiente;
        nuevo->anterior = actual;

        if(actual->siguiente != NULL){
            actual->siguiente->anterior = nuevo;
        }
        else{
            sel->finJugadores = nuevo;
        }

        actual->siguiente = nuevo;
    }
}

bool existeCamisetaEnSeleccion(Seleccion *sel, int camiseta){
    Jugador *actual = sel->inicioJugadores;
    while(actual != NULL){
        if(actual->numeroCamiseta == camiseta){
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

void insertarJugador(){
    cout << "\n--- INSERTAR JUGADOR ---\n";
    cout << "El ID del jugador debe ser unico. La edad y camiseta son solo numeros.\n";

    int id = leerEntero("Ingrese ID del jugador: ", 1, 99999);
    if(buscarJugador(id) != NULL){
        cout << "Error: ya existe un jugador con ese ID.\n";
        return;
    }

    string nombre = leerTexto("Ingrese nombre completo del jugador: ");
    int edad = leerEntero("Ingrese edad. Rango permitido 16 a 50: ", 16, 50);
    string posicion = leerTexto("Ingrese posicion. Ejemplo: Portero, Defensa, Medio, Delantero: ");
    int camiseta = leerEntero("Ingrese numero de camiseta. Rango 1 a 99: ", 1, 99);

    mostrarSelecciones();
    int idSeleccion = leerEntero("Ingrese ID de la seleccion a la que pertenece: ", 1, 9999);
    Seleccion *sel = buscarSeleccion(idSeleccion);

    if(sel == NULL){
        cout << "Error: no existe esa seleccion.\n";
        return;
    }

    if(existeCamisetaEnSeleccion(sel, camiseta) == true){
        cout << "Error: ya existe un jugador con esa camiseta en la misma seleccion.\n";
        return;
    }

    insertarJugadorDirecto(id, nombre, edad, posicion, camiseta, idSeleccion);
    cout << "Jugador insertado correctamente.\n";
}

void mostrarJugadoresDeSeleccion(Seleccion *sel){
    if(sel == NULL){
        cout << "Seleccion no valida.\n";
        return;
    }

    cout << "\nJugadores de " << sel->pais << " ordenados por camiseta:\n";
    Jugador *jug = sel->inicioJugadores;

    if(jug == NULL){
        cout << "Esta seleccion no tiene jugadores.\n";
    }

    while(jug != NULL){
        cout << "ID: " << jug->idJugador
             << " | #" << jug->numeroCamiseta
             << " | " << jug->nombreCompleto
             << " | Edad: " << jug->edad
             << " | Posicion: " << jug->posicion << endl;
        jug = jug->siguiente;
    }
}

void mostrarTodosLosJugadores(){
    Seleccion *sel = inicioSelecciones;
    cout << "\n========== TODOS LOS JUGADORES ==========" << endl;

    while(sel != NULL){
        mostrarJugadoresDeSeleccion(sel);
        cout << "-----------------------------------------" << endl;
        sel = sel->siguiente;
    }
}

void modificarJugador(){
    mostrarTodosLosJugadores();
    int id = leerEntero("Ingrese ID del jugador a modificar: ", 1, 99999);
    Jugador *jug = buscarJugador(id);

    if(jug == NULL){
        cout << "No existe ese jugador.\n";
        return;
    }

    jug->nombreCompleto = leerTexto("Nuevo nombre completo: ");
    jug->edad = leerEntero("Nueva edad 16 a 50: ", 16, 50);
    jug->posicion = leerTexto("Nueva posicion: ");
    cout << "Jugador modificado correctamente.\n";
    cout << "Nota: para mantener simple el programa, la seleccion y camiseta no se modifican aqui.\n";
}

bool jugadorTieneEstadisticas(int idJugador){
    Estadistica *e = inicioEstadisticas;
    while(e != NULL){
        if(e->jugador->idJugador == idJugador){
            return true;
        }
        e = e->siguiente;
    }
    return false;
}

void eliminarJugador(){
    mostrarTodosLosJugadores();
    int id = leerEntero("Ingrese ID del jugador a eliminar: ", 1, 99999);
    Jugador *jug = buscarJugador(id);

    if(jug == NULL){
        cout << "No existe ese jugador.\n";
        return;
    }

    if(jugadorTieneEstadisticas(id) == true){
        cout << "No se puede eliminar. El jugador tiene estadisticas registradas.\n";
        return;
    }

    Seleccion *sel = jug->seleccion;

    if(jug->anterior != NULL){
        jug->anterior->siguiente = jug->siguiente;
    }
    else{
        sel->inicioJugadores = jug->siguiente;
    }

    if(jug->siguiente != NULL){
        jug->siguiente->anterior = jug->anterior;
    }
    else{
        sel->finJugadores = jug->anterior;
    }

    delete jug;
    cout << "Jugador eliminado correctamente.\n";
}

// ================================================================
// ARBITROS - LISTA DOBLE
// ================================================================

void insertarArbitroDirecto(int id, string nombre, string nacionalidad, string categoria){
    Arbitro *nuevo = new Arbitro();
    nuevo->idArbitro = id;
    nuevo->nombre = nombre;
    nuevo->nacionalidad = nacionalidad;
    nuevo->categoriaFIFA = categoria;
    nuevo->partidosArbitrados = NULL;
    nuevo->anterior = NULL;
    nuevo->siguiente = NULL;

    if(inicioArbitros == NULL){
        inicioArbitros = nuevo;
        finArbitros = nuevo;
    }
    else{
        finArbitros->siguiente = nuevo;
        nuevo->anterior = finArbitros;
        finArbitros = nuevo;
    }
}

void agregarPartidoAArbitro(Arbitro *arb, Partido *part){
    PartidoArbitrado *nuevo = new PartidoArbitrado();
    nuevo->partido = part;
    nuevo->siguiente = NULL;

    if(arb->partidosArbitrados == NULL){
        arb->partidosArbitrados = nuevo;
    }
    else{
        PartidoArbitrado *actual = arb->partidosArbitrados;
        while(actual->siguiente != NULL){
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }
}

void quitarPartidoDeArbitro(Arbitro *arb, int idPartido){
    if(arb == NULL){
        return;
    }

    PartidoArbitrado *actual = arb->partidosArbitrados;
    PartidoArbitrado *anterior = NULL;

    while(actual != NULL && actual->partido->idPartido != idPartido){
        anterior = actual;
        actual = actual->siguiente;
    }

    if(actual == NULL){
        return;
    }

    if(anterior == NULL){
        arb->partidosArbitrados = actual->siguiente;
    }
    else{
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
}

int contarPartidosArbitro(Arbitro *arb){
    int contador = 0;
    PartidoArbitrado *actual = arb->partidosArbitrados;
    while(actual != NULL){
        contador++;
        actual = actual->siguiente;
    }
    return contador;
}

void insertarArbitro(){
    cout << "\n--- INSERTAR ARBITRO ---\n";
    int id = leerEntero("Ingrese ID del arbitro: ", 1, 9999);

    if(buscarArbitro(id) != NULL){
        cout << "Error: ya existe un arbitro con ese ID.\n";
        return;
    }

    string nombre = leerTexto("Ingrese nombre del arbitro: ");
    string nacionalidad = leerTexto("Ingrese nacionalidad: ");
    string categoria = leerTexto("Ingrese categoria FIFA. Ejemplo: Internacional: ");

    insertarArbitroDirecto(id, nombre, nacionalidad, categoria);
    cout << "Arbitro insertado correctamente.\n";
}

void modificarArbitro(){
    mostrarArbitros();
    int id = leerEntero("Ingrese ID del arbitro a modificar: ", 1, 9999);
    Arbitro *arb = buscarArbitro(id);

    if(arb == NULL){
        cout << "No existe ese arbitro.\n";
        return;
    }

    arb->nombre = leerTexto("Nuevo nombre: ");
    arb->nacionalidad = leerTexto("Nueva nacionalidad: ");
    arb->categoriaFIFA = leerTexto("Nueva categoria FIFA: ");
    cout << "Arbitro modificado correctamente.\n";
}

void eliminarArbitro(){
    mostrarArbitros();
    int id = leerEntero("Ingrese ID del arbitro a eliminar: ", 1, 9999);
    Arbitro *arb = buscarArbitro(id);

    if(arb == NULL){
        cout << "No existe ese arbitro.\n";
        return;
    }

    if(arb->partidosArbitrados != NULL){
        cout << "No se puede eliminar. El arbitro tiene partidos arbitrados.\n";
        return;
    }

    if(arb->anterior != NULL){
        arb->anterior->siguiente = arb->siguiente;
    }
    else{
        inicioArbitros = arb->siguiente;
    }

    if(arb->siguiente != NULL){
        arb->siguiente->anterior = arb->anterior;
    }
    else{
        finArbitros = arb->anterior;
    }

    delete arb;
    cout << "Arbitro eliminado correctamente.\n";
}

// ================================================================
// HISTORIAL CIRCULAR
// ================================================================

void insertarHistorialDirecto(int idRegistro, string fecha, Partido *partido){
    Historial *nuevo = new Historial();
    nuevo->idRegistro = idRegistro;
    nuevo->fecha = fecha;
    nuevo->partido = partido;
    nuevo->siguiente = NULL;

    if(inicioHistorial == NULL){
        inicioHistorial = nuevo;
        nuevo->siguiente = inicioHistorial;
    }
    else if(fecha < inicioHistorial->fecha){
        Historial *ultimo = inicioHistorial;
        while(ultimo->siguiente != inicioHistorial){
            ultimo = ultimo->siguiente;
        }

        nuevo->siguiente = inicioHistorial;
        ultimo->siguiente = nuevo;
        inicioHistorial = nuevo;
    }
    else{
        Historial *actual = inicioHistorial;
        while(actual->siguiente != inicioHistorial && actual->siguiente->fecha < fecha){
            actual = actual->siguiente;
        }

        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
    }
}

void eliminarHistorialPorPartido(int idPartido){
    if(inicioHistorial == NULL){
        return;
    }

    Historial *actual = inicioHistorial;
    Historial *anterior = NULL;

    do{
        if(actual->partido->idPartido == idPartido){
            break;
        }
        anterior = actual;
        actual = actual->siguiente;
    }while(actual != inicioHistorial);

    if(actual->partido->idPartido != idPartido){
        return;
    }

    if(actual == inicioHistorial && actual->siguiente == inicioHistorial){
        inicioHistorial = NULL;
    }
    else{
        Historial *ultimo = inicioHistorial;
        while(ultimo->siguiente != inicioHistorial){
            ultimo = ultimo->siguiente;
        }

        if(actual == inicioHistorial){
            inicioHistorial = inicioHistorial->siguiente;
            ultimo->siguiente = inicioHistorial;
        }
        else{
            anterior->siguiente = actual->siguiente;
        }
    }

    delete actual;
}

void mostrarHistorial(){
    cout << "\n========== HISTORIAL CIRCULAR DE RESULTADOS ==========" << endl;

    if(inicioHistorial == NULL){
        cout << "No hay historial registrado.\n";
        return;
    }

    Historial *actual = inicioHistorial;
    do{
        cout << "Registro ID: " << actual->idRegistro << endl;
        cout << "Fecha: " << actual->fecha << endl;
        cout << "Partido ID: " << actual->partido->idPartido << endl;
        cout << actual->partido->local->pais << " " << actual->partido->marcadorLocal
             << " - " << actual->partido->marcadorVisitante << " "
             << actual->partido->visitante->pais << endl;
        cout << "-----------------------------------------------------" << endl;
        actual = actual->siguiente;
    }while(actual != inicioHistorial);
}

// ================================================================
// PARTIDOS - LISTA DOBLE ORDENADA POR FECHA
// ================================================================

void insertarPartidoDirecto(int id, string fecha, string fase, int idLocal, int idVisitante, int idSede, int idArbitro, int golLocal, int golVisitante){
    Seleccion *local = buscarSeleccion(idLocal);
    Seleccion *visitante = buscarSeleccion(idVisitante);
    Sede *sede = buscarSede(idSede);
    Arbitro *arbitro = buscarArbitro(idArbitro);

    if(local == NULL || visitante == NULL || sede == NULL || arbitro == NULL){
        return;
    }

    Partido *nuevo = new Partido();
    nuevo->idPartido = id;
    nuevo->fecha = fecha;
    nuevo->fase = fase;
    nuevo->local = local;
    nuevo->visitante = visitante;
    nuevo->sede = sede;
    nuevo->arbitro = arbitro;
    nuevo->marcadorLocal = golLocal;
    nuevo->marcadorVisitante = golVisitante;
    nuevo->anterior = NULL;
    nuevo->siguiente = NULL;

    if(inicioPartidos == NULL){
        inicioPartidos = nuevo;
        finPartidos = nuevo;
    }
    else if(fecha < inicioPartidos->fecha){
        nuevo->siguiente = inicioPartidos;
        inicioPartidos->anterior = nuevo;
        inicioPartidos = nuevo;
    }
    else{
        Partido *actual = inicioPartidos;
        while(actual->siguiente != NULL && actual->siguiente->fecha < fecha){
            actual = actual->siguiente;
        }

        nuevo->siguiente = actual->siguiente;
        nuevo->anterior = actual;

        if(actual->siguiente != NULL){
            actual->siguiente->anterior = nuevo;
        }
        else{
            finPartidos = nuevo;
        }

        actual->siguiente = nuevo;
    }

    agregarPartidoAArbitro(arbitro, nuevo);
    insertarHistorialDirecto(id, fecha, nuevo);
}

void insertarPartido(){
    cout << "\n--- INSERTAR PARTIDO ---\n";
    cout << "Debe elegir selecciones, sede y arbitro existentes.\n";

    int id = leerEntero("Ingrese ID del partido: ", 1, 99999);
    if(buscarPartido(id) != NULL){
        cout << "Error: ya existe un partido con ese ID.\n";
        return;
    }

    string fecha = leerFecha();
    string fase = leerTexto("Ingrese fase. Ejemplo: Grupos, Octavos, Cuartos, Semifinal, Final: ");

    mostrarSelecciones();
    int idLocal = leerEntero("Ingrese ID de seleccion local: ", 1, 9999);
    int idVisitante = leerEntero("Ingrese ID de seleccion visitante: ", 1, 9999);

    if(idLocal == idVisitante){
        cout << "Error: una seleccion no puede jugar contra si misma.\n";
        return;
    }

    if(buscarSeleccion(idLocal) == NULL || buscarSeleccion(idVisitante) == NULL){
        cout << "Error: una de las selecciones no existe.\n";
        return;
    }

    mostrarSedes();
    int idSede = leerEntero("Ingrese ID de sede: ", 1, 9999);
    if(buscarSede(idSede) == NULL){
        cout << "Error: no existe esa sede.\n";
        return;
    }

    mostrarArbitros();
    int idArbitro = leerEntero("Ingrese ID del arbitro: ", 1, 9999);
    if(buscarArbitro(idArbitro) == NULL){
        cout << "Error: no existe ese arbitro.\n";
        return;
    }

    int golLocal = leerEntero("Ingrese goles del local. No negativos: ", 0, 50);
    int golVisitante = leerEntero("Ingrese goles del visitante. No negativos: ", 0, 50);

    insertarPartidoDirecto(id, fecha, fase, idLocal, idVisitante, idSede, idArbitro, golLocal, golVisitante);
    cout << "Partido insertado correctamente.\n";
}

bool partidoTieneEstadisticas(int idPartido){
    Estadistica *e = inicioEstadisticas;
    while(e != NULL){
        if(e->partido->idPartido == idPartido){
            return true;
        }
        e = e->siguiente;
    }
    return false;
}

void modificarPartido(){
    mostrarPartidosAscendente();
    int id = leerEntero("Ingrese ID del partido a modificar: ", 1, 99999);
    Partido *p = buscarPartido(id);

    if(p == NULL){
        cout << "No existe ese partido.\n";
        return;
    }

    p->fase = leerTexto("Nueva fase: ");
    p->marcadorLocal = leerEntero("Nuevo marcador local: ", 0, 50);
    p->marcadorVisitante = leerEntero("Nuevo marcador visitante: ", 0, 50);
    cout << "Partido modificado correctamente.\n";
    cout << "Nota: para mantenerlo simple, la fecha, selecciones, sede y arbitro no se cambian aqui.\n";
}

void eliminarPartido(){
    mostrarPartidosAscendente();
    int id = leerEntero("Ingrese ID del partido a eliminar: ", 1, 99999);
    Partido *p = buscarPartido(id);

    if(p == NULL){
        cout << "No existe ese partido.\n";
        return;
    }

    if(partidoTieneEstadisticas(id) == true){
        cout << "No se puede eliminar. El partido tiene estadisticas registradas.\n";
        return;
    }

    quitarPartidoDeArbitro(p->arbitro, id);
    eliminarHistorialPorPartido(id);

    if(p->anterior != NULL){
        p->anterior->siguiente = p->siguiente;
    }
    else{
        inicioPartidos = p->siguiente;
    }

    if(p->siguiente != NULL){
        p->siguiente->anterior = p->anterior;
    }
    else{
        finPartidos = p->anterior;
    }

    delete p;
    cout << "Partido eliminado correctamente.\n";
}

// ================================================================
// ESTADISTICAS - LISTA DOBLE
// ================================================================

void insertarEstadisticaDirecto(int id, int goles, int asistencias, int amarillas, int rojas, int idJugador, int idPartido){
    Jugador *jug = buscarJugador(idJugador);
    Partido *part = buscarPartido(idPartido);

    if(jug == NULL || part == NULL){
        return;
    }

    Estadistica *nuevo = new Estadistica();
    nuevo->idEstadistica = id;
    nuevo->goles = goles;
    nuevo->asistencias = asistencias;
    nuevo->tarjetasAmarillas = amarillas;
    nuevo->tarjetasRojas = rojas;
    nuevo->jugador = jug;
    nuevo->partido = part;
    nuevo->anterior = NULL;
    nuevo->siguiente = NULL;

    if(inicioEstadisticas == NULL){
        inicioEstadisticas = nuevo;
        finEstadisticas = nuevo;
    }
    else{
        finEstadisticas->siguiente = nuevo;
        nuevo->anterior = finEstadisticas;
        finEstadisticas = nuevo;
    }
}

void insertarEstadistica(){
    cout << "\n--- INSERTAR ESTADISTICA ---\n";
    cout << "Debe asociarse con un jugador y un partido existentes.\n";

    int id = leerEntero("Ingrese ID de la estadistica: ", 1, 99999);
    if(buscarEstadistica(id) != NULL){
        cout << "Error: ya existe una estadistica con ese ID.\n";
        return;
    }

    mostrarTodosLosJugadores();
    int idJugador = leerEntero("Ingrese ID del jugador: ", 1, 99999);
    if(buscarJugador(idJugador) == NULL){
        cout << "Error: no existe ese jugador.\n";
        return;
    }

    mostrarPartidosAscendente();
    int idPartido = leerEntero("Ingrese ID del partido: ", 1, 99999);
    if(buscarPartido(idPartido) == NULL){
        cout << "Error: no existe ese partido.\n";
        return;
    }

    int goles = leerEntero("Goles. Solo numeros de 0 a 20: ", 0, 20);
    int asist = leerEntero("Asistencias. Solo numeros de 0 a 20: ", 0, 20);
    int amarillas = leerEntero("Tarjetas amarillas. Solo numeros de 0 a 2: ", 0, 2);
    int rojas = leerEntero("Tarjetas rojas. Solo numeros de 0 a 1: ", 0, 1);

    insertarEstadisticaDirecto(id, goles, asist, amarillas, rojas, idJugador, idPartido);
    cout << "Estadistica insertada correctamente.\n";
}

void modificarEstadistica(){
    mostrarEstadisticas();
    int id = leerEntero("Ingrese ID de la estadistica a modificar: ", 1, 99999);
    Estadistica *e = buscarEstadistica(id);

    if(e == NULL){
        cout << "No existe esa estadistica.\n";
        return;
    }

    e->goles = leerEntero("Nuevo dato de goles: ", 0, 20);
    e->asistencias = leerEntero("Nuevo dato de asistencias: ", 0, 20);
    e->tarjetasAmarillas = leerEntero("Nuevo dato de amarillas: ", 0, 2);
    e->tarjetasRojas = leerEntero("Nuevo dato de rojas: ", 0, 1);
    cout << "Estadistica modificada correctamente.\n";
}

void eliminarEstadistica(){
    mostrarEstadisticas();
    int id = leerEntero("Ingrese ID de la estadistica a eliminar: ", 1, 99999);
    Estadistica *e = buscarEstadistica(id);

    if(e == NULL){
        cout << "No existe esa estadistica.\n";
        return;
    }

    if(e->anterior != NULL){
        e->anterior->siguiente = e->siguiente;
    }
    else{
        inicioEstadisticas = e->siguiente;
    }

    if(e->siguiente != NULL){
        e->siguiente->anterior = e->anterior;
    }
    else{
        finEstadisticas = e->anterior;
    }

    delete e;
    cout << "Estadistica eliminada correctamente.\n";
}

// ================================================================
// FUNCIONES PARA CONSULTAS
// ================================================================

int golesSeleccion(Seleccion *sel){
    int total = 0;
    Partido *p = inicioPartidos;

    while(p != NULL){
        if(p->local == sel){
            total = total + p->marcadorLocal;
        }
        if(p->visitante == sel){
            total = total + p->marcadorVisitante;
        }
        p = p->siguiente;
    }

    return total;
}

int golesJugador(Jugador *jug){
    int total = 0;
    Estadistica *e = inicioEstadisticas;

    while(e != NULL){
        if(e->jugador == jug){
            total = total + e->goles;
        }
        e = e->siguiente;
    }

    return total;
}

int tarjetasJugador(Jugador *jug, string tipo){
    int total = 0;
    Estadistica *e = inicioEstadisticas;

    while(e != NULL){
        if(e->jugador == jug){
            if(tipo == "amarilla"){
                total = total + e->tarjetasAmarillas;
            }
            else{
                total = total + e->tarjetasRojas;
            }
        }
        e = e->siguiente;
    }

    return total;
}

int tarjetasSeleccion(Seleccion *sel){
    int total = 0;
    Estadistica *e = inicioEstadisticas;

    while(e != NULL){
        if(e->jugador->seleccion == sel){
            total = total + e->tarjetasAmarillas + e->tarjetasRojas;
        }
        e = e->siguiente;
    }

    return total;
}

int golesGrupo(Grupo *grupo){
    int total = 0;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        if(sel->grupo == grupo){
            total = total + golesSeleccion(sel);
        }
        sel = sel->siguiente;
    }

    return total;
}

int partidosSede(Sede *sede){
    int total = 0;
    Partido *p = inicioPartidos;

    while(p != NULL){
        if(p->sede == sede){
            total++;
        }
        p = p->siguiente;
    }

    return total;
}

int contarPartidosFase(string fase){
    int total = 0;
    Partido *p = inicioPartidos;

    while(p != NULL){
        if(p->fase == fase){
            total++;
        }
        p = p->siguiente;
    }

    return total;
}

bool faseYaMostrada(string fases[], int cantidad, string fase){
    for(int i = 0; i < cantidad; i++){
        if(fases[i] == fase){
            return true;
        }
    }
    return false;
}

void consultaSeleccionMasGoles(){
    int mayor = -1;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        int total = golesSeleccion(sel);
        if(total > mayor){
            mayor = total;
        }
        sel = sel->siguiente;
    }

    cout << "\nSeleccion(es) con mas goles: \n";
    sel = inicioSelecciones;
    while(sel != NULL){
        if(golesSeleccion(sel) == mayor){
            cout << sel->pais << " con " << mayor << " goles.\n";
        }
        sel = sel->siguiente;
    }
}

void consultaMaximoGoleador(){
    int mayor = -1;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            int total = golesJugador(jug);
            if(total > mayor){
                mayor = total;
            }
            jug = jug->siguiente;
        }
        sel = sel->siguiente;
    }

    cout << "\nMaximo(s) goleador(es):\n";
    sel = inicioSelecciones;
    while(sel != NULL){
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            if(golesJugador(jug) == mayor){
                cout << jug->nombreCompleto << " de " << sel->pais << " con " << mayor << " goles.\n";
            }
            jug = jug->siguiente;
        }
        sel = sel->siguiente;
    }
}

void consultaArbitroMasPartidos(){
    int mayor = -1;
    Arbitro *arb = inicioArbitros;

    while(arb != NULL){
        int total = contarPartidosArbitro(arb);
        if(total > mayor){
            mayor = total;
        }
        arb = arb->siguiente;
    }

    cout << "\nArbitro(s) con mas partidos dirigidos:\n";
    arb = inicioArbitros;
    while(arb != NULL){
        if(contarPartidosArbitro(arb) == mayor){
            cout << arb->nombre << " con " << mayor << " partidos.\n";
        }
        arb = arb->siguiente;
    }
}

void consultaGrupoMasGoles(){
    int mayor = -1;
    Grupo *grupo = inicioGrupos;

    while(grupo != NULL){
        int total = golesGrupo(grupo);
        if(total > mayor){
            mayor = total;
        }
        grupo = grupo->siguiente;
    }

    cout << "\nGrupo(s) con mas goles anotados:\n";
    grupo = inicioGrupos;
    while(grupo != NULL){
        if(golesGrupo(grupo) == mayor){
            cout << grupo->nombreGrupo << " con " << mayor << " goles.\n";
        }
        grupo = grupo->siguiente;
    }
}

void consultaSedeMasPartidos(){
    int mayor = -1;
    Sede *sede = inicioSedes;

    while(sede != NULL){
        int total = partidosSede(sede);
        if(total > mayor){
            mayor = total;
        }
        sede = sede->siguiente;
    }

    cout << "\nSede(s) con mas partidos:\n";
    sede = inicioSedes;
    while(sede != NULL){
        if(partidosSede(sede) == mayor){
            cout << sede->nombreEstadio << " en " << sede->ciudad << " con " << mayor << " partidos.\n";
        }
        sede = sede->siguiente;
    }
}

void consultaPartidoMasGoles(){
    int mayor = -1;
    Partido *p = inicioPartidos;

    while(p != NULL){
        int total = p->marcadorLocal + p->marcadorVisitante;
        if(total > mayor){
            mayor = total;
        }
        p = p->siguiente;
    }

    cout << "\nPartido(s) con mas goles:\n";
    p = inicioPartidos;
    while(p != NULL){
        int total = p->marcadorLocal + p->marcadorVisitante;
        if(total == mayor){
            cout << "ID " << p->idPartido << ": " << p->local->pais << " " << p->marcadorLocal
                 << " - " << p->marcadorVisitante << " " << p->visitante->pais
                 << " con " << mayor << " goles.\n";
        }
        p = p->siguiente;
    }
}

void consultaSeleccionMasTarjetas(){
    int mayor = -1;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        int total = tarjetasSeleccion(sel);
        if(total > mayor){
            mayor = total;
        }
        sel = sel->siguiente;
    }

    cout << "\nSeleccion(es) con mas tarjetas:\n";
    sel = inicioSelecciones;
    while(sel != NULL){
        if(tarjetasSeleccion(sel) == mayor){
            cout << sel->pais << " con " << mayor << " tarjetas.\n";
        }
        sel = sel->siguiente;
    }
}

void consultaFaseMasPartidos(){
    string fases[100];
    int cantidad = 0;
    int mayor = -1;

    Partido *p = inicioPartidos;
    while(p != NULL){
        if(faseYaMostrada(fases, cantidad, p->fase) == false){
            fases[cantidad] = p->fase;
            cantidad++;
            int total = contarPartidosFase(p->fase);
            if(total > mayor){
                mayor = total;
            }
        }
        p = p->siguiente;
    }

    cout << "\nFase(s) con mas partidos:\n";
    for(int i = 0; i < cantidad; i++){
        if(contarPartidosFase(fases[i]) == mayor){
            cout << fases[i] << " con " << mayor << " partidos.\n";
        }
    }
}

void consultaCantidadJugadoresPorSeleccion(){
    cout << "\nCantidad de jugadores por seleccion:\n";
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        int contador = 0;
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            contador++;
            jug = jug->siguiente;
        }
        cout << sel->pais << ": " << contador << " jugadores.\n";
        sel = sel->siguiente;
    }
}

void consultaJugadorMasTarjetas(string tipo){
    int mayor = -1;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            int total = tarjetasJugador(jug, tipo);
            if(total > mayor){
                mayor = total;
            }
            jug = jug->siguiente;
        }
        sel = sel->siguiente;
    }

    cout << "\nJugador(es) con mas tarjetas " << tipo << "s:\n";
    sel = inicioSelecciones;
    while(sel != NULL){
        Jugador *jug = sel->inicioJugadores;
        while(jug != NULL){
            if(tarjetasJugador(jug, tipo) == mayor){
                cout << jug->nombreCompleto << " de " << sel->pais << " con " << mayor << ".\n";
            }
            jug = jug->siguiente;
        }
        sel = sel->siguiente;
    }
}

// ================================================================
// REPORTES
// ================================================================

void reporteSeleccionesConJugadores(){
    cout << "\n========== REPORTE: SELECCIONES CON JUGADORES ==========" << endl;
    Seleccion *sel = inicioSelecciones;

    while(sel != NULL){
        cout << "\nSeleccion: " << sel->pais << " | Grupo: " << sel->grupo->nombreGrupo << endl;
        mostrarJugadoresDeSeleccion(sel);
        sel = sel->siguiente;
    }
}

void reportePartidosSede(){
    mostrarSedes();
    int id = leerEntero("Ingrese ID de sede para consultar sus partidos: ", 1, 9999);
    Sede *sede = buscarSede(id);

    if(sede == NULL){
        cout << "No existe esa sede.\n";
        return;
    }

    cout << "\nPartidos jugados en " << sede->nombreEstadio << ":\n";
    Partido *p = inicioPartidos;
    bool encontro = false;

    while(p != NULL){
        if(p->sede == sede){
            cout << "ID " << p->idPartido << " | " << p->fecha << " | "
                 << p->local->pais << " " << p->marcadorLocal << " - "
                 << p->marcadorVisitante << " " << p->visitante->pais << endl;
            encontro = true;
        }
        p = p->siguiente;
    }

    if(encontro == false){
        cout << "No hay partidos en esa sede.\n";
    }
}

void reporteArbitrosSinPartidos(){
    cout << "\n========== ARBITROS SIN PARTIDOS ==========" << endl;
    Arbitro *arb = inicioArbitros;
    bool encontro = false;

    while(arb != NULL){
        if(arb->partidosArbitrados == NULL){
            cout << "ID " << arb->idArbitro << " | " << arb->nombre << endl;
            encontro = true;
        }
        arb = arb->siguiente;
    }

    if(encontro == false){
        cout << "Todos los arbitros han dirigido al menos un partido.\n";
    }
}

void reporteEstadisticasJugador(){
    mostrarTodosLosJugadores();
    int id = leerEntero("Ingrese ID del jugador para ver sus estadisticas: ", 1, 99999);
    Jugador *jug = buscarJugador(id);

    if(jug == NULL){
        cout << "No existe ese jugador.\n";
        return;
    }

    cout << "\nEstadisticas completas de " << jug->nombreCompleto << ":\n";
    Estadistica *e = inicioEstadisticas;
    bool encontro = false;

    while(e != NULL){
        if(e->jugador == jug){
            cout << "Partido ID: " << e->partido->idPartido << " | Fecha: " << e->partido->fecha << endl;
            cout << "Goles: " << e->goles << " | Asistencias: " << e->asistencias
                 << " | Amarillas: " << e->tarjetasAmarillas
                 << " | Rojas: " << e->tarjetasRojas << endl;
            cout << "-------------------------------------------" << endl;
            encontro = true;
        }
        e = e->siguiente;
    }

    if(encontro == false){
        cout << "Este jugador no tiene estadisticas registradas.\n";
    }
}

void reportePartidosFase(){
    string fase = leerTexto("Ingrese la fase a consultar. Ejemplo: Grupos, Cuartos, Final: ");
    Partido *p = inicioPartidos;
    bool encontro = false;

    cout << "\nPartidos de la fase " << fase << ":\n";
    while(p != NULL){
        if(p->fase == fase){
            cout << "ID " << p->idPartido << " | " << p->fecha << " | "
                 << p->local->pais << " " << p->marcadorLocal << " - "
                 << p->marcadorVisitante << " " << p->visitante->pais << endl;
            encontro = true;
        }
        p = p->siguiente;
    }

    if(encontro == false){
        cout << "No hay partidos en esa fase.\n";
    }
}

void reporteJugadoresSeleccionOrdenados(){
    mostrarSelecciones();
    int id = leerEntero("Ingrese ID de la seleccion: ", 1, 9999);
    Seleccion *sel = buscarSeleccion(id);

    if(sel == NULL){
        cout << "No existe esa seleccion.\n";
        return;
    }

    mostrarJugadoresDeSeleccion(sel);
}

// ================================================================
// DATOS PRECARGADOS
// ================================================================

void cargarDatosQuemados(){
    // El documento pide datos precargados coherentes y al menos 5 datos por lista.
    // Por eso se cargan 5 grupos, 5 sedes, 5 selecciones, 10 jugadores,
    // 5 arbitros, 5 partidos y 10 estadisticas.

    insertarGrupoDirecto(1, "Grupo A");
    insertarGrupoDirecto(2, "Grupo B");
    insertarGrupoDirecto(3, "Grupo C");
    insertarGrupoDirecto(4, "Grupo D");
    insertarGrupoDirecto(5, "Grupo E");

    insertarSedeDirecto(1, "Estadio Nacional", "San Jose", 35000);
    insertarSedeDirecto(2, "Arena Central", "Alajuela", 28000);
    insertarSedeDirecto(3, "Estadio del Pacifico", "Puntarenas", 22000);
    insertarSedeDirecto(4, "Estadio Norte", "Liberia", 25000);
    insertarSedeDirecto(5, "Estadio Caribe", "Limon", 20000);

    insertarSeleccionDirecto(1, "Costa Rica", "CONCACAF", "Luis Ramirez", 1);
    insertarSeleccionDirecto(2, "Brasil", "CONMEBOL", "Carlos Silva", 1);
    insertarSeleccionDirecto(3, "Argentina", "CONMEBOL", "Mario Lopez", 2);
    insertarSeleccionDirecto(4, "Espana", "UEFA", "Fernando Ruiz", 2);
    insertarSeleccionDirecto(5, "Japon", "AFC", "Kenji Tanaka", 3);

    insertarJugadorDirecto(1, "Kevin Mora", 28, "Portero", 1, 1);
    insertarJugadorDirecto(2, "Andres Soto", 24, "Delantero", 9, 1);
    insertarJugadorDirecto(3, "Joao Pereira", 26, "Delantero", 10, 2);
    insertarJugadorDirecto(4, "Lucas Almeida", 25, "Medio", 8, 2);
    insertarJugadorDirecto(5, "Mateo Garcia", 29, "Delantero", 10, 3);
    insertarJugadorDirecto(6, "Nicolas Diaz", 27, "Defensa", 4, 3);
    insertarJugadorDirecto(7, "Pablo Torres", 23, "Medio", 6, 4);
    insertarJugadorDirecto(8, "Sergio Ramos", 30, "Defensa", 5, 4);
    insertarJugadorDirecto(9, "Hiro Nakamura", 22, "Delantero", 11, 5);
    insertarJugadorDirecto(10, "Daichi Sato", 24, "Medio", 7, 5);

    insertarArbitroDirecto(1, "Pedro Martinez", "Mexico", "Internacional");
    insertarArbitroDirecto(2, "John Smith", "Estados Unidos", "Internacional");
    insertarArbitroDirecto(3, "Marco Rossi", "Italia", "Internacional");
    insertarArbitroDirecto(4, "Luis Fernandez", "Colombia", "Internacional");
    insertarArbitroDirecto(5, "Akira Ito", "Japon", "Internacional");

    insertarPartidoDirecto(1, "2026-06-10", "Grupos", 1, 2, 1, 1, 2, 3);
    insertarPartidoDirecto(2, "2026-06-11", "Grupos", 3, 4, 2, 2, 1, 1);
    insertarPartidoDirecto(3, "2026-06-12", "Grupos", 5, 1, 3, 3, 0, 2);
    insertarPartidoDirecto(4, "2026-06-15", "Cuartos", 2, 3, 4, 1, 4, 2);
    insertarPartidoDirecto(5, "2026-06-20", "Final", 2, 4, 5, 4, 3, 1);

    insertarEstadisticaDirecto(1, 0, 0, 0, 0, 1, 1);
    insertarEstadisticaDirecto(2, 2, 0, 1, 0, 2, 1);
    insertarEstadisticaDirecto(3, 3, 1, 0, 0, 3, 1);
    insertarEstadisticaDirecto(4, 1, 0, 1, 0, 5, 2);
    insertarEstadisticaDirecto(5, 1, 1, 0, 0, 7, 2);
    insertarEstadisticaDirecto(6, 2, 0, 0, 0, 2, 3);
    insertarEstadisticaDirecto(7, 0, 0, 1, 0, 9, 3);
    insertarEstadisticaDirecto(8, 4, 0, 0, 0, 3, 4);
    insertarEstadisticaDirecto(9, 2, 1, 1, 0, 5, 4);
    insertarEstadisticaDirecto(10, 3, 1, 0, 0, 3, 5);
}

// ================================================================
// MENUS SECUNDARIOS
// ================================================================

void menuGrupos(){
    int opcion;
    do{
        cout << "\n========== MENU GRUPOS ==========" << endl;
        cout << "1. Insertar grupo" << endl;
        cout << "2. Mostrar grupos" << endl;
        cout << "3. Buscar grupo por ID" << endl;
        cout << "4. Modificar grupo" << endl;
        cout << "5. Eliminar grupo" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarGrupo(); }
        else if(opcion == 2){ mostrarGrupos(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 9999);
            Grupo *g = buscarGrupo(id);
            if(g != NULL){ cout << "Encontrado: " << g->nombreGrupo << endl; }
            else{ cout << "No encontrado.\n"; }
        }
        else if(opcion == 4){ modificarGrupo(); }
        else if(opcion == 5){ eliminarGrupo(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuSedes(){
    int opcion;
    do{
        cout << "\n========== MENU SEDES ==========" << endl;
        cout << "1. Insertar sede" << endl;
        cout << "2. Mostrar sedes" << endl;
        cout << "3. Buscar sede por ID" << endl;
        cout << "4. Modificar sede" << endl;
        cout << "5. Eliminar sede" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarSede(); }
        else if(opcion == 2){ mostrarSedes(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 9999);
            Sede *s = buscarSede(id);
            if(s != NULL){ cout << "Encontrada: " << s->nombreEstadio << " en " << s->ciudad << endl; }
            else{ cout << "No encontrada.\n"; }
        }
        else if(opcion == 4){ modificarSede(); }
        else if(opcion == 5){ eliminarSede(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuSelecciones(){
    int opcion;
    do{
        cout << "\n========== MENU SELECCIONES ==========" << endl;
        cout << "1. Insertar seleccion" << endl;
        cout << "2. Mostrar selecciones" << endl;
        cout << "3. Buscar seleccion por ID" << endl;
        cout << "4. Modificar seleccion" << endl;
        cout << "5. Eliminar seleccion" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarSeleccion(); }
        else if(opcion == 2){ mostrarSelecciones(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 9999);
            Seleccion *s = buscarSeleccion(id);
            if(s != NULL){ cout << "Encontrada: " << s->pais << endl; }
            else{ cout << "No encontrada.\n"; }
        }
        else if(opcion == 4){ modificarSeleccion(); }
        else if(opcion == 5){ eliminarSeleccion(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuJugadores(){
    int opcion;
    do{
        cout << "\n========== MENU JUGADORES ==========" << endl;
        cout << "1. Insertar jugador" << endl;
        cout << "2. Mostrar todos los jugadores" << endl;
        cout << "3. Buscar jugador por ID" << endl;
        cout << "4. Modificar jugador" << endl;
        cout << "5. Eliminar jugador" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarJugador(); }
        else if(opcion == 2){ mostrarTodosLosJugadores(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 99999);
            Jugador *j = buscarJugador(id);
            if(j != NULL){ cout << "Encontrado: " << j->nombreCompleto << " de " << j->seleccion->pais << endl; }
            else{ cout << "No encontrado.\n"; }
        }
        else if(opcion == 4){ modificarJugador(); }
        else if(opcion == 5){ eliminarJugador(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuArbitros(){
    int opcion;
    do{
        cout << "\n========== MENU ARBITROS ==========" << endl;
        cout << "1. Insertar arbitro" << endl;
        cout << "2. Mostrar arbitros" << endl;
        cout << "3. Buscar arbitro por ID" << endl;
        cout << "4. Modificar arbitro" << endl;
        cout << "5. Eliminar arbitro" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarArbitro(); }
        else if(opcion == 2){ mostrarArbitros(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 9999);
            Arbitro *a = buscarArbitro(id);
            if(a != NULL){ cout << "Encontrado: " << a->nombre << endl; }
            else{ cout << "No encontrado.\n"; }
        }
        else if(opcion == 4){ modificarArbitro(); }
        else if(opcion == 5){ eliminarArbitro(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuPartidos(){
    int opcion;
    do{
        cout << "\n========== MENU PARTIDOS ==========" << endl;
        cout << "1. Insertar partido" << endl;
        cout << "2. Mostrar partidos ascendente" << endl;
        cout << "3. Mostrar partidos descendente" << endl;
        cout << "4. Buscar partido por ID" << endl;
        cout << "5. Modificar partido" << endl;
        cout << "6. Eliminar partido" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 6);

        if(opcion == 1){ insertarPartido(); }
        else if(opcion == 2){ mostrarPartidosAscendente(); }
        else if(opcion == 3){ mostrarPartidosDescendente(); }
        else if(opcion == 4){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 99999);
            Partido *p = buscarPartido(id);
            if(p != NULL){ cout << "Encontrado: " << p->local->pais << " vs " << p->visitante->pais << endl; }
            else{ cout << "No encontrado.\n"; }
        }
        else if(opcion == 5){ modificarPartido(); }
        else if(opcion == 6){ eliminarPartido(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuEstadisticas(){
    int opcion;
    do{
        cout << "\n========== MENU ESTADISTICAS ==========" << endl;
        cout << "1. Insertar estadistica" << endl;
        cout << "2. Mostrar estadisticas" << endl;
        cout << "3. Buscar estadistica por ID" << endl;
        cout << "4. Modificar estadistica" << endl;
        cout << "5. Eliminar estadistica" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        if(opcion == 1){ insertarEstadistica(); }
        else if(opcion == 2){ mostrarEstadisticas(); }
        else if(opcion == 3){
            int id = leerEntero("Ingrese ID a buscar: ", 1, 99999);
            Estadistica *e = buscarEstadistica(id);
            if(e != NULL){ cout << "Encontrada para jugador: " << e->jugador->nombreCompleto << endl; }
            else{ cout << "No encontrada.\n"; }
        }
        else if(opcion == 4){ modificarEstadistica(); }
        else if(opcion == 5){ eliminarEstadistica(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuGestion(){
    int opcion;
    do{
        cout << "\n========== MENU DE GESTION ==========" << endl;
        cout << "1. Gestionar grupos" << endl;
        cout << "2. Gestionar sedes" << endl;
        cout << "3. Gestionar selecciones" << endl;
        cout << "4. Gestionar jugadores" << endl;
        cout << "5. Gestionar arbitros" << endl;
        cout << "6. Gestionar partidos" << endl;
        cout << "7. Gestionar estadisticas" << endl;
        cout << "0. Volver al menu principal" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 7);

        if(opcion == 1){ menuGrupos(); }
        else if(opcion == 2){ menuSedes(); }
        else if(opcion == 3){ menuSelecciones(); }
        else if(opcion == 4){ menuJugadores(); }
        else if(opcion == 5){ menuArbitros(); }
        else if(opcion == 6){ menuPartidos(); }
        else if(opcion == 7){ menuEstadisticas(); }
    }while(opcion != 0);
}

void menuConsultas(){
    int opcion;
    do{
        cout << "\n========== MENU CONSULTAS ==========" << endl;
        cout << "1. Seleccion que anoto mas goles" << endl;
        cout << "2. Jugador maximo goleador" << endl;
        cout << "3. Arbitro que dirigio mas partidos" << endl;
        cout << "4. Grupo con mas goles anotados" << endl;
        cout << "5. Sede donde se jugaron mas partidos" << endl;
        cout << "6. Partido con mas goles" << endl;
        cout << "7. Seleccion que recibio mas tarjetas" << endl;
        cout << "8. Fase con mas partidos" << endl;
        cout << "9. Cantidad de jugadores por seleccion" << endl;
        cout << "10. Jugador con mas tarjetas amarillas" << endl;
        cout << "11. Jugador con mas tarjetas rojas" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 11);

        if(opcion == 1){ consultaSeleccionMasGoles(); }
        else if(opcion == 2){ consultaMaximoGoleador(); }
        else if(opcion == 3){ consultaArbitroMasPartidos(); }
        else if(opcion == 4){ consultaGrupoMasGoles(); }
        else if(opcion == 5){ consultaSedeMasPartidos(); }
        else if(opcion == 6){ consultaPartidoMasGoles(); }
        else if(opcion == 7){ consultaSeleccionMasTarjetas(); }
        else if(opcion == 8){ consultaFaseMasPartidos(); }
        else if(opcion == 9){ consultaCantidadJugadoresPorSeleccion(); }
        else if(opcion == 10){ consultaJugadorMasTarjetas("amarilla"); }
        else if(opcion == 11){ consultaJugadorMasTarjetas("roja"); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuReportes(){
    int opcion;
    do{
        cout << "\n========== MENU REPORTES ==========" << endl;
        cout << "1. Imprimir selecciones con su lista de jugadores" << endl;
        cout << "2. Mostrar partidos ordenados por fecha ascendente" << endl;
        cout << "3. Mostrar partidos ordenados por fecha descendente" << endl;
        cout << "4. Imprimir partidos jugados en una sede especifica" << endl;
        cout << "5. Mostrar historial completo de resultados" << endl;
        cout << "6. Listar arbitros que no han dirigido ningun partido" << endl;
        cout << "7. Mostrar estadisticas completas de un jugador" << endl;
        cout << "8. Imprimir partidos de una fase especifica" << endl;
        cout << "9. Mostrar jugadores de una seleccion ordenados por camiseta" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 9);

        if(opcion == 1){ reporteSeleccionesConJugadores(); }
        else if(opcion == 2){ mostrarPartidosAscendente(); }
        else if(opcion == 3){ mostrarPartidosDescendente(); }
        else if(opcion == 4){ reportePartidosSede(); }
        else if(opcion == 5){ mostrarHistorial(); }
        else if(opcion == 6){ reporteArbitrosSinPartidos(); }
        else if(opcion == 7){ reporteEstadisticasJugador(); }
        else if(opcion == 8){ reportePartidosFase(); }
        else if(opcion == 9){ reporteJugadoresSeleccionOrdenados(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

void menuMostrarTodo(){
    int opcion;
    do{
        cout << "\n========== MENU MOSTRAR LISTAS ==========" << endl;
        cout << "1. Mostrar grupos" << endl;
        cout << "2. Mostrar sedes" << endl;
        cout << "3. Mostrar selecciones" << endl;
        cout << "4. Mostrar jugadores" << endl;
        cout << "5. Mostrar arbitros" << endl;
        cout << "6. Mostrar partidos" << endl;
        cout << "7. Mostrar estadisticas" << endl;
        cout << "8. Mostrar historial circular" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 8);

        if(opcion == 1){ mostrarGrupos(); }
        else if(opcion == 2){ mostrarSedes(); }
        else if(opcion == 3){ mostrarSelecciones(); }
        else if(opcion == 4){ mostrarTodosLosJugadores(); }
        else if(opcion == 5){ mostrarArbitros(); }
        else if(opcion == 6){ mostrarPartidosAscendente(); }
        else if(opcion == 7){ mostrarEstadisticas(); }
        else if(opcion == 8){ mostrarHistorial(); }

        if(opcion != 0){ pausar(); }
    }while(opcion != 0);
}

// ================================================================
// MENU PRINCIPAL
// ================================================================

int main(){
    int opcion;

    cargarDatosQuemados();

    do{
        cout << "\n==================================================" << endl;
        cout << "      SISTEMA DE GESTION CAMPEONATO MUNDIAL       " << endl;
        cout << "==================================================" << endl;
        cout << "1. Gestionar datos del sistema" << endl;
        cout << "   Insertar, buscar, modificar, eliminar y mostrar." << endl;
        cout << "2. Consultas del campeonato" << endl;
        cout << "   Mejores selecciones, goleadores, arbitros y mas." << endl;
        cout << "3. Reportes del sistema" << endl;
        cout << "   Reportes solicitados en el documento del proyecto." << endl;
        cout << "4. Mostrar listas principales" << endl;
        cout << "   Ver rapidamente todos los datos cargados." << endl;
        cout << "0. Salir" << endl;
        cout << "==================================================" << endl;

        opcion = leerEntero("Seleccione una opcion del menu principal: ", 0, 4);

        if(opcion == 1){
            menuGestion();
        }
        else if(opcion == 2){
            menuConsultas();
        }
        else if(opcion == 3){
            menuReportes();
        }
        else if(opcion == 4){
            menuMostrarTodo();
        }
        else if(opcion == 0){
            cout << "Gracias por usar el sistema.\n";
        }

    }while(opcion != 0);

    return 0;
}
