#include <iostream>
#include <stdexcept>
#include <string>

#include "Agenda.h"

using namespace std;

// ----------------------------------------------------------------------
// Lectura segura desde teclado (no se rompe si el usuario escribe letras).
// ----------------------------------------------------------------------
static string leerTexto(const string& mensaje) {
    string linea;
    cout << mensaje;
    if (!getline(cin, linea)) {
        throw runtime_error("Entrada cerrada");
    }
    size_t inicio = linea.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = linea.find_last_not_of(" \t\r\n");
    return linea.substr(inicio, fin - inicio + 1);
}

static int leerOpcion(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string texto = leerTexto(mensaje);
        try {
            size_t posicion = 0;
            int valor = stoi(texto, &posicion);
            if (posicion == texto.size() && valor >= minimo && valor <= maximo) {
                return valor;
            }
        } catch (const exception&) {
            // cae al mensaje de error
        }
        cout << "Opcion invalida. Escriba un numero entre " << minimo << " y "
             << maximo << ".\n";
    }
}

static void mostrarMenu() {
    cout << "\n========== AGENDA DE CITAS MEDICAS ==========\n"
         << " 1. Registrar persona (paciente o medico)\n"
         << " 2. Registrar cita\n"
         << " 3. Buscar persona por DNI\n"
         << " 4. Listar personas\n"
         << " 5. Listar citas\n"
         << " 6. Modificar cita\n"
         << " 7. Eliminar cita\n"
         << " 8. Ordenar citas por fecha\n"
         << " 9. Eliminar persona\n"
         << "10. Generar reporte\n"
         << "11. Guardar datos\n"
         << " 0. Salir (guarda automaticamente)\n"
         << "=============================================\n";
}

int main() {
    Agenda agenda;  // usa data/personas.txt, data/citas.txt y reportes/reporte_citas.txt

    // Al iniciar: cargar lo guardado (si no hay archivos, empieza vacia).
    agenda.cargar();

    try {
        int opcion = -1;
        while (opcion != 0) {
            mostrarMenu();
            opcion = leerOpcion("Elija una opcion: ", 0, 11);

            switch (opcion) {
                case 1:
                    agenda.registrarPersona();
                    break;
                case 2:
                    agenda.registrarCita();
                    break;
                case 3: {
                    string dni = leerTexto("DNI a buscar: ");
                    Persona* encontrada = agenda.buscarPorDni(dni);
                    if (encontrada != nullptr) {
                        encontrada->mostrar(cout);
                        cout << "\n";
                    } else {
                        cout << "No existe una persona con ese DNI.\n";
                    }
                    break;
                }
                case 4:
                    agenda.listarPersonas();
                    break;
                case 5:
                    agenda.listarCitas();
                    break;
                case 6:
                    agenda.modificarCita(leerTexto("Codigo de la cita a modificar: "));
                    break;
                case 7:
                    agenda.eliminarCita(leerTexto("Codigo de la cita a eliminar: "));
                    break;
                case 8:
                    agenda.ordenarPorFecha();
                    agenda.listarCitas();
                    break;
                case 9:
                    agenda.eliminarPersona(leerTexto("DNI de la persona a eliminar: "));
                    break;
                case 10:
                    agenda.generarReporte();
                    break;
                case 11:
                    agenda.guardar();
                    break;
                default:
                    break;
            }
        }
    } catch (const exception& e) {
        // Entrada cerrada (Ctrl+D / Ctrl+Z): se guarda igual antes de salir.
        cout << "\nSe cerro la entrada. Guardando antes de salir...\n";
    }

    // Al salir: guardar.
    agenda.guardar();
    cout << "Hasta luego.\n";
    return 0;
}
