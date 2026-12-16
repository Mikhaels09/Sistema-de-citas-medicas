#include "Agenda.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <utility>

using namespace std;

Agenda::Agenda(const string& rutaPersonas, const string& rutaCitas,
               const string& rutaReporte)
    : archivoPersonas(rutaPersonas),
      archivoCitas(rutaCitas),
      archivoReporte(rutaReporte) {}

string Agenda::limpiar(string texto) {
    replace(texto.begin(), texto.end(), '|', ' ');
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

string Agenda::leerLinea(const string& mensaje) {
    string linea;
    cout << mensaje;
    if (!getline(cin, linea)) {
        throw runtime_error("Entrada cerrada");
    }
    return limpiar(linea);
}

int Agenda::leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string texto = leerLinea(mensaje);
        try {
            size_t posicion = 0;
            int valor = stoi(texto, &posicion);
            if (posicion == texto.size() && valor >= minimo && valor <= maximo) {
                return valor;
            }
        } catch (const exception&) {

        }
        cout << "  Entrada invalida. Ingrese un numero entre " << minimo
             << " y " << maximo << ".\n";
    }
}

bool Agenda::soloDigitos(const string& texto) {
    return !texto.empty() &&
           all_of(texto.begin(), texto.end(),
                  [](unsigned char c) { return c >= '0' && c <= '9'; });
}

bool Agenda::dniValido(const string& dni) {
    return dni.size() == 8 && soloDigitos(dni);
}

vector<string> Agenda::dividir(const string& linea, char separador) {
    vector<string> partes;
    string actual;
    for (char c : linea) {
        if (c == separador) {
            partes.push_back(actual);
            actual.clear();
        } else {
            actual += c;
        }
    }
    partes.push_back(actual);
    return partes;
}


unique_ptr<Fecha> Agenda::leerFecha() {
    int dia = leerEntero("  Dia (1-31): ", 1, 31);
    int mes = leerEntero("  Mes (1-12): ", 1, 12);
    int anio = leerEntero("  Anio (2000-2100): ", 2000, 2100);
    int hora = leerEntero("  Hora (0-23): ", 0, 23);
    int minuto = leerEntero("  Minuto (0-59): ", 0, 59);

    unique_ptr<Fecha> fecha(new Fecha(dia, mes, anio, hora, minuto));
    if (!fecha->esValida()) {
        cout << "  La fecha ingresada no es valida.\n";
        return nullptr;
    }
    return fecha;
}


bool Agenda::agregarPersona(unique_ptr<Persona> nueva) {
    for (const auto& existente : personas) {
        if (*existente == *nueva) return false;
    }
    personas.push_back(move(nueva));
    return true;
}

Cita* Agenda::buscarCita(const string& codigo) {
    for (auto& cita : citas) {
        if (cita.getCodigo() == codigo) return &cita;
    }
    return nullptr;
}

bool Agenda::medicoOcupado(const string& dniMedico, const Fecha& fecha,
                           const string& codigoIgnorado) const {
    for (const auto& cita : citas) {
        if (cita.getCodigo() == codigoIgnorado) continue;
        if (cita.getMedico()->getDni() == dniMedico &&
            cita.getEstado() != "Cancelada" && cita.getFecha() == fecha) {
            return true;
        }
    }
    return false;
}

bool Agenda::personaTieneCitas(const string& dni) const {
    for (const auto& cita : citas) {
        if (cita.getPaciente()->getDni() == dni ||
            cita.getMedico()->getDni() == dni) {
            return true;
        }
    }
    return false;
}


bool Agenda::registrarPersona() {
    cout << "\n--- Registrar persona ---\n";
    int tipo = leerEntero("Tipo (1 = Paciente, 2 = Medico): ", 1, 2);

    string dni = leerLinea("DNI (8 digitos): ");
    if (!dniValido(dni)) {
        cout << "Error: el DNI debe tener exactamente 8 digitos.\n";
        return false;
    }
    if (buscarPorDni(dni) != nullptr) {
        cout << "Error: ya existe una persona con ese DNI.\n";
        return false;
    }

    string nombre = leerLinea("Nombre completo: ");
    if (nombre.empty()) {
        cout << "Error: el nombre no puede estar vacio.\n";
        return false;
    }

    string telefono = leerLinea("Telefono (6 a 12 digitos): ");
    if (!soloDigitos(telefono) || telefono.size() < 6 || telefono.size() > 12) {
        cout << "Error: telefono invalido.\n";
        return false;
    }

    unique_ptr<Persona> nueva;
    if (tipo == 1) {
        int edad = leerEntero("Edad (0-120): ", 0, 120);
        string seguro = leerLinea("Seguro (Enter = Ninguno): ");
        if (seguro.empty()) seguro = "Ninguno";
        nueva.reset(new Paciente(dni, nombre, telefono, edad, seguro));
    } else {
        string especialidad = leerLinea("Especialidad: ");
        string cmp = leerLinea("CMP: ");
        if (especialidad.empty() || cmp.empty()) {
            cout << "Error: especialidad y CMP son obligatorios.\n";
            return false;
        }
        nueva.reset(new Medico(dni, nombre, telefono, especialidad, cmp));
    }

    if (!agregarPersona(move(nueva))) {
        cout << "Error: la persona ya estaba registrada.\n";
        return false;
    }
    cout << "Persona registrada correctamente.\n";
    return true;
}

Persona* Agenda::buscarPorDni(const string& dni) const {
    for (const auto& persona : personas) {
        if (persona->getDni() == dni) return persona.get();
    }
    return nullptr;
}

bool Agenda::eliminarPersona(const string& dni) {
    for (auto it = personas.begin(); it != personas.end(); ++it) {
        if ((*it)->getDni() == dni) {
            if (personaTieneCitas(dni)) {
                cout << "No se puede eliminar: la persona tiene citas registradas.\n";
                return false;
            }
            personas.erase(it);
            cout << "Persona eliminada.\n";
            return true;
        }
    }
    cout << "No existe una persona con ese DNI.\n";
    return false;
}


void Agenda::listarPersonas() const {
    cout << "\n=== PERSONAS REGISTRADAS ===\n";
    if (personas.empty()) {
        cout << "(no hay personas registradas)\n";
    }
    for (const auto& persona : personas) {
        persona->mostrar(cout);
        cout << "\n";
    }
}

void Agenda::listarCitas() const {
    cout << "\n=== CITAS REGISTRADAS ===\n";
    if (citas.empty()) {
        cout << "(no hay citas registradas)\n";
    }
    for (const auto& cita : citas) {
        cout << cita << "\n";
    }
}

void Agenda::listar() const {
    listarPersonas();
    listarCitas();
}

bool Agenda::registrarCita() {
    cout << "\n--- Registrar cita ---\n";

    string codigo = leerLinea("Codigo de la cita: ");
    if (codigo.empty()) {
        cout << "Error: el codigo no puede estar vacio.\n";
        return false;
    }
    if (buscarCita(codigo) != nullptr) {
        cout << "Error: ya existe una cita con ese codigo.\n";
        return false;
    }

    string dniPaciente = leerLinea("DNI del paciente: ");
    Paciente* paciente = dynamic_cast<Paciente*>(buscarPorDni(dniPaciente));
    if (paciente == nullptr) {
        cout << "Error: no existe un paciente con ese DNI.\n";
        return false;
    }

    string dniMedico = leerLinea("DNI del medico: ");
    Medico* medico = dynamic_cast<Medico*>(buscarPorDni(dniMedico));
    if (medico == nullptr) {
        cout << "Error: no existe un medico con ese DNI.\n";
        return false;
    }

    cout << "Fecha y hora de la cita:\n";
    unique_ptr<Fecha> fecha = leerFecha();
    if (!fecha) return false;

    if (medicoOcupado(dniMedico, *fecha, "")) {
        cout << "Error: el medico ya tiene una cita en esa fecha y hora.\n";
        return false;
    }

    string motivo = leerLinea("Motivo de la consulta: ");
    if (motivo.empty()) {
        cout << "Error: el motivo no puede estar vacio.\n";
        return false;
    }

    citas.emplace_back(codigo, *fecha, paciente, medico, motivo, "Pendiente");
    cout << "Cita registrada correctamente.\n";
    return true;
}

bool Agenda::modificarCita(const string& codigo) {
    Cita* cita = buscarCita(codigo);
    if (cita == nullptr) {
        cout << "No existe una cita con el codigo " << codigo << ".\n";
        return false;
    }

    cout << "\nCita actual:\n" << *cita << "\n";
    cout << "1. Cambiar fecha y hora\n2. Cambiar motivo\n3. Cambiar estado\n";
    int opcion = leerEntero("Opcion: ", 1, 3);

    if (opcion == 1) {
        unique_ptr<Fecha> nueva = leerFecha();
        if (!nueva) return false;
        if (medicoOcupado(cita->getMedico()->getDni(), *nueva, cita->getCodigo())) {
            cout << "Error: el medico ya tiene una cita en esa fecha y hora.\n";
            return false;
        }
        cita->setFecha(*nueva);
    } else if (opcion == 2) {
        string motivo = leerLinea("Nuevo motivo: ");
        if (motivo.empty()) {
            cout << "Error: el motivo no puede estar vacio.\n";
            return false;
        }
        cita->setMotivo(motivo);
    } else {
        cout << "1. Pendiente\n2. Atendida\n3. Cancelada\n";
        int estado = leerEntero("Nuevo estado: ", 1, 3);
        const char* nombres[] = {"Pendiente", "Atendida", "Cancelada"};
        cita->setEstado(nombres[estado - 1]);
    }

    cout << "Cita modificada correctamente.\n";
    return true;
}

bool Agenda::eliminarCita(const string& codigo) {
    for (auto it = citas.begin(); it != citas.end(); ++it) {
        if (it->getCodigo() == codigo) {
            citas.erase(it);
            cout << "Cita eliminada.\n";
            return true;
        }
    }
    cout << "No existe una cita con el codigo " << codigo << ".\n";
    return false;
}

void Agenda::ordenarPorFecha() {
    for (size_t i = 0; i + 1 < citas.size(); ++i) {
        bool huboCambio = false;
        for (size_t j = 0; j + 1 < citas.size() - i; ++j) {
            if (citas[j + 1] < citas[j]) {
                swap(citas[j], citas[j + 1]);
                huboCambio = true;
            }
        }
        if (!huboCambio) break;
    }
    cout << "Citas ordenadas por fecha.\n";
}


bool Agenda::guardar() const {

    error_code ec;
    for (const string& ruta : {archivoPersonas, archivoCitas}) {
        filesystem::path padre = filesystem::path(ruta).parent_path();
        if (!padre.empty()) filesystem::create_directories(padre, ec);
    }

    ofstream salidaPersonas(archivoPersonas);
    ofstream salidaCitas(archivoCitas);
    if (!salidaPersonas || !salidaCitas) {
        cout << "Error: no se pudieron abrir los archivos para guardar.\n";
        return false;
    }

    for (const auto& persona : personas) {
        if (const Paciente* p = dynamic_cast<const Paciente*>(persona.get())) {
            salidaPersonas << "PACIENTE|" << p->getDni() << "|" << p->getNombre()
                           << "|" << p->getTelefono() << "|" << p->getEdad()
                           << "|" << p->getSeguro() << "\n";
        } else if (const Medico* m = dynamic_cast<const Medico*>(persona.get())) {
            salidaPersonas << "MEDICO|" << m->getDni() << "|" << m->getNombre()
                           << "|" << m->getTelefono() << "|" << m->getEspecialidad()
                           << "|" << m->getCmp() << "\n";
        }
    }

    for (const auto& cita : citas) {
        const Fecha& f = cita.getFecha();
        salidaCitas << cita.getCodigo() << "|" << f.getDia() << "|" << f.getMes()
                    << "|" << f.getAnio() << "|" << f.getHora() << "|"
                    << f.getMinuto() << "|" << cita.getPaciente()->getDni() << "|"
                    << cita.getMedico()->getDni() << "|" << cita.getMotivo() << "|"
                    << cita.getEstado() << "\n";
    }

    if (!salidaPersonas || !salidaCitas) {
        cout << "Error: fallo al escribir en los archivos.\n";
        return false;
    }
    cout << "Datos guardados: " << personas.size() << " personas y "
         << citas.size() << " citas.\n";
    return true;
}

bool Agenda::cargar() {
    personas.clear();
    citas.clear();
    bool sinErrores = true;

    ifstream entradaPersonas(archivoPersonas);
    if (!entradaPersonas) {
        cout << "Aviso: no existe '" << archivoPersonas
             << "'. Se inicia sin personas.\n";
    } else {
        string linea;
        int numero = 0;
        while (getline(entradaPersonas, linea)) {
            ++numero;
            if (!linea.empty() && linea.back() == '\r') linea.pop_back();
            if (linea.empty()) continue;

            vector<string> c = dividir(linea, '|');
            bool cargada = false;
            if (c.size() == 6 && dniValido(c[1])) {
                if (c[0] == "PACIENTE") {
                    try {
                        int edad = stoi(c[4]);
                        cargada = agregarPersona(unique_ptr<Persona>(
                            new Paciente(c[1], c[2], c[3], edad, c[5])));
                    } catch (const exception&) {
                    }
                } else if (c[0] == "MEDICO") {
                    cargada = agregarPersona(unique_ptr<Persona>(
                        new Medico(c[1], c[2], c[3], c[4], c[5])));
                }
            }
            if (!cargada) {
                cout << "Aviso: linea " << numero << " de personas ignorada.\n";
                sinErrores = false;
            }
        }
    }

    ifstream entradaCitas(archivoCitas);
    if (!entradaCitas) {
        cout << "Aviso: no existe '" << archivoCitas
             << "'. Se inicia sin citas.\n";
    } else {
        string linea;
        int numero = 0;
        while (getline(entradaCitas, linea)) {
            ++numero;
            if (!linea.empty() && linea.back() == '\r') linea.pop_back();
            if (linea.empty()) continue;

            vector<string> c = dividir(linea, '|');
            bool cargada = false;
            if (c.size() == 10 && !c[0].empty() && buscarCita(c[0]) == nullptr) {
                try {
                    Fecha fecha(stoi(c[1]), stoi(c[2]), stoi(c[3]), stoi(c[4]),
                                stoi(c[5]));
                    Paciente* paciente = dynamic_cast<Paciente*>(buscarPorDni(c[6]));
                    Medico* medico = dynamic_cast<Medico*>(buscarPorDni(c[7]));
                    if (fecha.esValida() && paciente != nullptr && medico != nullptr) {
                        citas.emplace_back(c[0], fecha, paciente, medico, c[8], c[9]);
                        cargada = true;
                    }
                } catch (const exception&) {
                }
            }
            if (!cargada) {
                cout << "Aviso: linea " << numero << " de citas ignorada.\n";
                sinErrores = false;
            }
        }
    }

    cout << "Datos cargados: " << personas.size() << " personas y "
         << citas.size() << " citas.\n";
    return sinErrores;
}

bool Agenda::generarReporte() const {
    error_code ec;
    filesystem::path padre = filesystem::path(archivoReporte).parent_path();
    if (!padre.empty()) filesystem::create_directories(padre, ec);

    ofstream salida(archivoReporte);
    if (!salida) {
        cout << "Error: no se pudo crear el reporte '" << archivoReporte << "'.\n";
        return false;
    }

    int totalPacientes = 0, totalMedicos = 0;
    for (const auto& persona : personas) {
        if (dynamic_cast<const Paciente*>(persona.get())) ++totalPacientes;
        else if (dynamic_cast<const Medico*>(persona.get())) ++totalMedicos;
    }

    map<string, int> porEstado;
    for (const auto& cita : citas) ++porEstado[cita.getEstado()];

    salida << "REPORTE DE AGENDA MEDICA\n";
    salida << "========================================\n";
    salida << "Pacientes registrados: " << totalPacientes << "\n";
    salida << "Medicos registrados:   " << totalMedicos << "\n";
    salida << "Citas registradas:     " << citas.size() << "\n\n";

    salida << "CITAS POR ESTADO\n";
    salida << "----------------------------------------\n";
    if (porEstado.empty()) salida << "(sin citas)\n";
    for (const auto& par : porEstado) {
        salida << "  " << par.first << ": " << par.second << "\n";
    }

    salida << "\nTOTAL DE CITAS: " << citas.size() << "\n";

    salida << "\nCITAS POR MEDICO (ordenadas por fecha)\n";
    salida << "----------------------------------------\n";
    for (const auto& persona : personas) {
        const Medico* medico = dynamic_cast<const Medico*>(persona.get());
        if (medico == nullptr) continue;

        vector<const Cita*> delMedico;
        for (const auto& cita : citas) {
            if (cita.getMedico() == medico) delMedico.push_back(&cita);
        }
        sort(delMedico.begin(), delMedico.end(),
             [](const Cita* a, const Cita* b) { return *a < *b; });

        salida << medico->getNombre() << " (" << medico->getEspecialidad()
               << ") - " << delMedico.size() << " cita(s)\n";
        for (const Cita* cita : delMedico) {
            salida << "   " << cita->getCodigo() << " | "
                   << cita->getFecha().aTexto() << " | "
                   << cita->getPaciente()->getNombre() << " | "
                   << cita->getMotivo() << " | " << cita->getEstado() << "\n";
        }
    }

    cout << "Reporte generado en '" << archivoReporte << "'.\n";
    return true;
}
