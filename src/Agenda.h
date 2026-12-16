#ifndef AGENDA_H
#define AGENDA_H

#include <vector>
#include "Persona.h"
#include "Paciente.h"
#include "Medico.h"
#include "Cita.h"

class Agenda {
private:
    vector<Persona*> personas;   // pacientes y medicos
    vector<Cita> citas;

    string archivoPersonas;
    string archivoCitas;
    string archivoReporte;

    Paciente* buscarPaciente(string dni);
    Medico* buscarMedico(string dni);
    Cita* buscarCita(string codigo);
    bool medicoOcupado(string dniMedico, Fecha fecha, string codigoIgnorado);
    bool personaTieneCitas(string dni);
    void ordenar(vector<Cita>& lista);
    bool leerFecha(Fecha& fecha);

public:
    Agenda();
    ~Agenda();

    // Lectura de datos por teclado (tambien las usa main)
    static string leerLinea(string mensaje);
    static int leerEntero(string mensaje, int minimo, int maximo);

    void registrarPersona();
    void registrarCita();
    Persona* buscarPorDni(string dni);
    void listarPersonas();
    void listarCitas();
    void modificarCita(string codigo);
    void eliminarCita(string codigo);
    void eliminarPersona(string dni);
    void ordenarPorFecha();
    void guardar();
    void cargar();
    void generarReporte();
};

#endif
