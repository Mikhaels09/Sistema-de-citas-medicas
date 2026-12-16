#include "Agenda.h"
#include <fstream>
#include <cstdlib>

// ---------- Funciones auxiliares ----------

static bool soloDigitos(const string& texto) {
    if (texto.empty()) return false;
    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] < '0' || texto[i] > '9') return false;
    }
    return true;
}

// Separa una linea por el caracter '|'
static vector<string> dividir(const string& linea) {
    vector<string> partes;
    string actual = "";
    for (size_t i = 0; i < linea.size(); i++) {
        if (linea[i] == '|') {
            partes.push_back(actual);
            actual = "";
        } else {
            actual += linea[i];
        }
    }
    partes.push_back(actual);
    return partes;
}

// ---------- Constructor y destructor ----------

Agenda::Agenda() {
    archivoPersonas = "data/personas.txt";
    archivoCitas = "data/citas.txt";
    archivoReporte = "reportes/reporte_citas.txt";
}

Agenda::~Agenda() {
    for (size_t i = 0; i < personas.size(); i++) delete personas[i];
}

// ---------- Lectura por teclado ----------

string Agenda::leerLinea(string mensaje) {
    string texto;
    cout << mensaje;
    if (!getline(cin, texto)) {
        cout << "\nEntrada cerrada. Fin del programa.\n";
        exit(0);
    }
    // quitar espacios al inicio y al final, y cambiar '|' por ' '
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    texto = texto.substr(inicio, fin - inicio + 1);
    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] == '|') texto[i] = ' ';
    }
    return texto;
}

int Agenda::leerEntero(string mensaje, int minimo, int maximo) {
    while (true) {
        string texto = leerLinea(mensaje);
        if (soloDigitos(texto) && texto.size() <= 4) {
            int valor = stoi(texto);
            if (valor >= minimo && valor <= maximo) return valor;
        }
        cout << "  Entrada invalida. Ingrese un numero entre " << minimo
             << " y " << maximo << ".\n";
    }
}

bool Agenda::leerFecha(Fecha& fecha) {
    int dia = leerEntero("  Dia (1-31): ", 1, 31);
    int mes = leerEntero("  Mes (1-12): ", 1, 12);
    int anio = leerEntero("  Anio (2000-2100): ", 2000, 2100);
    int hora = leerEntero("  Hora (0-23): ", 0, 23);
    int minuto = leerEntero("  Minuto (0-59): ", 0, 59);

    fecha = Fecha(dia, mes, anio, hora, minuto);
    if (!fecha.esValida()) {
        cout << "  La fecha ingresada no es valida.\n";
        return false;
    }
    return true;
}

// ---------- Busquedas ----------

Persona* Agenda::buscarPorDni(string dni) {
    for (size_t i = 0; i < personas.size(); i++) {
        if (personas[i]->getDni() == dni) return personas[i];
    }
    return NULL;
}

Paciente* Agenda::buscarPaciente(string dni) {
    Persona* p = buscarPorDni(dni);
    if (p != NULL && p->getTipo() == "Paciente") return (Paciente*)p;
    return NULL;
}

Medico* Agenda::buscarMedico(string dni) {
    Persona* p = buscarPorDni(dni);
    if (p != NULL && p->getTipo() == "Medico") return (Medico*)p;
    return NULL;
}

Cita* Agenda::buscarCita(string codigo) {
    for (size_t i = 0; i < citas.size(); i++) {
        if (citas[i].getCodigo() == codigo) return &citas[i];
    }
    return NULL;
}

// Un medico esta ocupado si ya tiene otra cita no cancelada a la misma hora
bool Agenda::medicoOcupado(string dniMedico, Fecha fecha, string codigoIgnorado) {
    for (size_t i = 0; i < citas.size(); i++) {
        if (citas[i].getCodigo() != codigoIgnorado &&
            citas[i].getMedico()->getDni() == dniMedico &&
            citas[i].getEstado() != "Cancelada" &&
            citas[i].getFecha().esIgual(fecha)) {
            return true;
        }
    }
    return false;
}

bool Agenda::personaTieneCitas(string dni) {
    for (size_t i = 0; i < citas.size(); i++) {
        if (citas[i].getPaciente()->getDni() == dni ||
            citas[i].getMedico()->getDni() == dni) {
            return true;
        }
    }
    return false;
}

// ---------- Personas ----------

void Agenda::registrarPersona() {
    cout << "\n--- Registrar persona ---\n";
    int tipo = leerEntero("Tipo (1 = Paciente, 2 = Medico): ", 1, 2);

    string dni = leerLinea("DNI (8 digitos): ");
    if (dni.size() != 8 || !soloDigitos(dni)) {
        cout << "Error: el DNI debe tener exactamente 8 digitos.\n";
        return;
    }
    if (buscarPorDni(dni) != NULL) {
        cout << "Error: ya existe una persona con ese DNI.\n";
        return;
    }

    string nombre = leerLinea("Nombre completo: ");
    if (nombre.empty()) {
        cout << "Error: el nombre no puede estar vacio.\n";
        return;
    }

    string telefono = leerLinea("Telefono (6 a 12 digitos): ");
    if (!soloDigitos(telefono) || telefono.size() < 6 || telefono.size() > 12) {
        cout << "Error: telefono invalido.\n";
        return;
    }

    if (tipo == 1) {
        int edad = leerEntero("Edad (0-120): ", 0, 120);
        string seguro = leerLinea("Seguro (Enter = Ninguno): ");
        if (seguro.empty()) seguro = "Ninguno";
        personas.push_back(new Paciente(dni, nombre, telefono, edad, seguro));
    } else {
        string especialidad = leerLinea("Especialidad: ");
        string cmp = leerLinea("CMP: ");
        if (especialidad.empty() || cmp.empty()) {
            cout << "Error: especialidad y CMP son obligatorios.\n";
            return;
        }
        personas.push_back(new Medico(dni, nombre, telefono, especialidad, cmp));
    }
    cout << "Persona registrada correctamente.\n";
}

void Agenda::eliminarPersona(string dni) {
    for (size_t i = 0; i < personas.size(); i++) {
        if (personas[i]->getDni() == dni) {
            if (personaTieneCitas(dni)) {
                cout << "No se puede eliminar: la persona tiene citas registradas.\n";
                return;
            }
            delete personas[i];
            personas.erase(personas.begin() + i);
            cout << "Persona eliminada.\n";
            return;
        }
    }
    cout << "No existe una persona con ese DNI.\n";
}

void Agenda::listarPersonas() {
    cout << "\n=== PERSONAS REGISTRADAS ===\n";
    if (personas.empty()) cout << "(no hay personas registradas)\n";
    for (size_t i = 0; i < personas.size(); i++) personas[i]->mostrar();
}

// ---------- Citas ----------

void Agenda::registrarCita() {
    cout << "\n--- Registrar cita ---\n";

    string codigo = leerLinea("Codigo de la cita: ");
    if (codigo.empty()) {
        cout << "Error: el codigo no puede estar vacio.\n";
        return;
    }
    if (buscarCita(codigo) != NULL) {
        cout << "Error: ya existe una cita con ese codigo.\n";
        return;
    }

    string dniPaciente = leerLinea("DNI del paciente: ");
    Paciente* paciente = buscarPaciente(dniPaciente);
    if (paciente == NULL) {
        cout << "Error: no existe un paciente con ese DNI.\n";
        return;
    }

    string dniMedico = leerLinea("DNI del medico: ");
    Medico* medico = buscarMedico(dniMedico);
    if (medico == NULL) {
        cout << "Error: no existe un medico con ese DNI.\n";
        return;
    }

    cout << "Fecha y hora de la cita:\n";
    Fecha fecha;
    if (!leerFecha(fecha)) return;
    if (medicoOcupado(dniMedico, fecha, "")) {
        cout << "Error: el medico ya tiene una cita en esa fecha y hora.\n";
        return;
    }

    string motivo = leerLinea("Motivo de la consulta: ");
    if (motivo.empty()) {
        cout << "Error: el motivo no puede estar vacio.\n";
        return;
    }

    citas.push_back(Cita(codigo, fecha, paciente, medico, motivo, "Pendiente"));
    cout << "Cita registrada correctamente.\n";
}

void Agenda::listarCitas() {
    cout << "\n=== CITAS REGISTRADAS ===\n";
    if (citas.empty()) cout << "(no hay citas registradas)\n";
    for (size_t i = 0; i < citas.size(); i++) citas[i].mostrar();
}

void Agenda::modificarCita(string codigo) {
    Cita* cita = buscarCita(codigo);
    if (cita == NULL) {
        cout << "No existe una cita con el codigo " << codigo << ".\n";
        return;
    }

    cout << "\nCita actual:\n";
    cita->mostrar();
    cout << "1. Cambiar fecha y hora\n2. Cambiar motivo\n3. Cambiar estado\n";
    int opcion = leerEntero("Opcion: ", 1, 3);

    if (opcion == 1) {
        Fecha nueva;
        if (!leerFecha(nueva)) return;
        if (medicoOcupado(cita->getMedico()->getDni(), nueva, codigo)) {
            cout << "Error: el medico ya tiene una cita en esa fecha y hora.\n";
            return;
        }
        cita->setFecha(nueva);
    } else if (opcion == 2) {
        string motivo = leerLinea("Nuevo motivo: ");
        if (motivo.empty()) {
            cout << "Error: el motivo no puede estar vacio.\n";
            return;
        }
        cita->setMotivo(motivo);
    } else {
        cout << "1. Pendiente\n2. Atendida\n3. Cancelada\n";
        int estado = leerEntero("Nuevo estado: ", 1, 3);
        if (estado == 1) cita->setEstado("Pendiente");
        else if (estado == 2) cita->setEstado("Atendida");
        else cita->setEstado("Cancelada");
    }
    cout << "Cita modificada correctamente.\n";
}

void Agenda::eliminarCita(string codigo) {
    for (size_t i = 0; i < citas.size(); i++) {
        if (citas[i].getCodigo() == codigo) {
            citas.erase(citas.begin() + i);
            cout << "Cita eliminada.\n";
            return;
        }
    }
    cout << "No existe una cita con el codigo " << codigo << ".\n";
}

// Ordenamiento burbuja por fecha (si hay empate, por codigo)
void Agenda::ordenar(vector<Cita>& lista) {
    for (size_t i = 0; i < lista.size(); i++) {
        for (size_t j = 0; j + 1 < lista.size() - i; j++) {
            if (lista[j + 1].esAnterior(lista[j])) {
                Cita temporal = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temporal;
            }
        }
    }
}

void Agenda::ordenarPorFecha() {
    ordenar(citas);
    cout << "Citas ordenadas por fecha.\n";
}

// ---------- Archivos ----------

void Agenda::guardar() {
    ofstream salidaPersonas(archivoPersonas.c_str());
    ofstream salidaCitas(archivoCitas.c_str());
    if (!salidaPersonas || !salidaCitas) {
        cout << "Error: no se pudieron abrir los archivos para guardar.\n";
        return;
    }

    for (size_t i = 0; i < personas.size(); i++) {
        salidaPersonas << personas[i]->aTexto() << "\n";
    }
    for (size_t i = 0; i < citas.size(); i++) {
        salidaCitas << citas[i].aTexto() << "\n";
    }

    cout << "Datos guardados: " << personas.size() << " personas y "
         << citas.size() << " citas.\n";
}

void Agenda::cargar() {
    string linea;

    // --- personas ---
    ifstream entradaPersonas(archivoPersonas.c_str());
    if (!entradaPersonas) {
        cout << "Aviso: no existe '" << archivoPersonas << "'. Se inicia sin personas.\n";
    } else {
        while (getline(entradaPersonas, linea)) {
            if (!linea.empty() && linea[linea.size() - 1] == '\r') linea.erase(linea.size() - 1);
            if (linea.empty()) continue;

            vector<string> c = dividir(linea);
            if (c.size() != 6 || c[1].size() != 8 || !soloDigitos(c[1]) ||
                buscarPorDni(c[1]) != NULL) {
                cout << "Aviso: linea de persona ignorada: " << linea << "\n";
                continue;
            }
            if (c[0] == "PACIENTE" && soloDigitos(c[4]) && c[4].size() <= 3) {
                personas.push_back(new Paciente(c[1], c[2], c[3], stoi(c[4]), c[5]));
            } else if (c[0] == "MEDICO") {
                personas.push_back(new Medico(c[1], c[2], c[3], c[4], c[5]));
            } else {
                cout << "Aviso: linea de persona ignorada: " << linea << "\n";
            }
        }
    }

    // --- citas ---
    ifstream entradaCitas(archivoCitas.c_str());
    if (!entradaCitas) {
        cout << "Aviso: no existe '" << archivoCitas << "'. Se inicia sin citas.\n";
    } else {
        while (getline(entradaCitas, linea)) {
            if (!linea.empty() && linea[linea.size() - 1] == '\r') linea.erase(linea.size() - 1);
            if (linea.empty()) continue;

            vector<string> c = dividir(linea);
            bool numerosOk = c.size() == 10;
            for (int k = 1; numerosOk && k <= 5; k++) {
                if (!soloDigitos(c[k]) || c[k].size() > 4) numerosOk = false;
            }
            if (!numerosOk || c[0].empty() || buscarCita(c[0]) != NULL) {
                cout << "Aviso: linea de cita ignorada: " << linea << "\n";
                continue;
            }

            Fecha fecha(stoi(c[1]), stoi(c[2]), stoi(c[3]), stoi(c[4]), stoi(c[5]));
            Paciente* paciente = buscarPaciente(c[6]);
            Medico* medico = buscarMedico(c[7]);
            if (fecha.esValida() && paciente != NULL && medico != NULL) {
                citas.push_back(Cita(c[0], fecha, paciente, medico, c[8], c[9]));
            } else {
                cout << "Aviso: linea de cita ignorada: " << linea << "\n";
            }
        }
    }

    cout << "Datos cargados: " << personas.size() << " personas y "
         << citas.size() << " citas.\n";
}

// ---------- Reporte ----------

void Agenda::generarReporte() {
    ofstream salida(archivoReporte.c_str());
    if (!salida) {
        cout << "Error: no se pudo crear el reporte '" << archivoReporte << "'.\n";
        return;
    }

    int pacientes = 0, medicos = 0;
    for (size_t i = 0; i < personas.size(); i++) {
        if (personas[i]->getTipo() == "Paciente") pacientes++;
        else medicos++;
    }

    int pendientes = 0, atendidas = 0, canceladas = 0;
    for (size_t i = 0; i < citas.size(); i++) {
        if (citas[i].getEstado() == "Pendiente") pendientes++;
        else if (citas[i].getEstado() == "Atendida") atendidas++;
        else if (citas[i].getEstado() == "Cancelada") canceladas++;
    }

    salida << "REPORTE DE AGENDA MEDICA\n"
           << "========================================\n"
           << "Pacientes registrados: " << pacientes << "\n"
           << "Medicos registrados:   " << medicos << "\n"
           << "Citas registradas:     " << citas.size() << "\n\n"
           << "CITAS POR ESTADO\n"
           << "----------------------------------------\n"
           << "  Atendida: " << atendidas << "\n"
           << "  Cancelada: " << canceladas << "\n"
           << "  Pendiente: " << pendientes << "\n\n"
           << "TOTAL DE CITAS: " << citas.size() << "\n\n"
           << "CITAS POR MEDICO (ordenadas por fecha)\n"
           << "----------------------------------------\n";

    // copia ordenada para no alterar el orden de la lista original
    vector<Cita> ordenadas = citas;
    ordenar(ordenadas);

    for (size_t i = 0; i < personas.size(); i++) {
        if (personas[i]->getTipo() != "Medico") continue;
        Medico* medico = (Medico*)personas[i];

        int total = 0;
        for (size_t j = 0; j < ordenadas.size(); j++) {
            if (ordenadas[j].getMedico() == medico) total++;
        }
        salida << medico->getNombre() << " (" << medico->getEspecialidad()
               << ") - " << total << " cita(s)\n";

        for (size_t j = 0; j < ordenadas.size(); j++) {
            if (ordenadas[j].getMedico() != medico) continue;
            salida << "   " << ordenadas[j].getCodigo()
                   << " | " << ordenadas[j].getFecha().aTexto()
                   << " | " << ordenadas[j].getPaciente()->getNombre()
                   << " | " << ordenadas[j].getMotivo()
                   << " | " << ordenadas[j].getEstado() << "\n";
        }
    }

    cout << "Reporte generado en '" << archivoReporte << "'.\n";
}
