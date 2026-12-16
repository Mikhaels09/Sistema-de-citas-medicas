#include "Agenda.h"

void mostrarMenu() {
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
    Agenda agenda;
    agenda.cargar();

    int opcion = -1;
    while (opcion != 0) {
        mostrarMenu();
        opcion = Agenda::leerEntero("Elija una opcion: ", 0, 11);

        if (opcion == 1) {
            agenda.registrarPersona();
        } else if (opcion == 2) {
            agenda.registrarCita();
        } else if (opcion == 3) {
            Persona* p = agenda.buscarPorDni(Agenda::leerLinea("DNI a buscar: "));
            if (p != NULL) p->mostrar();
            else cout << "No existe una persona con ese DNI.\n";
        } else if (opcion == 4) {
            agenda.listarPersonas();
        } else if (opcion == 5) {
            agenda.listarCitas();
        } else if (opcion == 6) {
            agenda.modificarCita(Agenda::leerLinea("Codigo de la cita a modificar: "));
        } else if (opcion == 7) {
            agenda.eliminarCita(Agenda::leerLinea("Codigo de la cita a eliminar: "));
        } else if (opcion == 8) {
            agenda.ordenarPorFecha();
            agenda.listarCitas();
        } else if (opcion == 9) {
            agenda.eliminarPersona(Agenda::leerLinea("DNI de la persona a eliminar: "));
        } else if (opcion == 10) {
            agenda.generarReporte();
        } else if (opcion == 11) {
            agenda.guardar();
        }
    }

    agenda.guardar();
    cout << "Hasta luego.\n";
    return 0;
}
