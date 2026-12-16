#ifndef AGENDA_H
#define AGENDA_H

#include <memory>
#include <string>
#include <vector>

#include "Fecha.h"
#include "Persona.h"
#include "Paciente.h"
#include "Medico.h"
#include "Cita.h"

/*
 * Agenda: clase central del sistema de gestion de citas medicas.
 *
 * - COMPOSICION con Persona: la Agenda es duena de los pacientes y medicos
 *   (vector<unique_ptr<Persona>>); si la Agenda desaparece, ellos tambien.
 * - COMPOSICION con Cita: las citas viven dentro de la Agenda.
 * - POLIMORFISMO: se recorre vector<unique_ptr<Persona>> y se llama a
 *   mostrar() sin saber si es Paciente o Medico.
 * - Cada Cita apunta (asociacion) a un Paciente y a un Medico que viven en
 *   'personas'; por eso no se permite eliminar a quien tenga citas.
 */
class Agenda {
private:
    std::vector<std::unique_ptr<Persona>> personas;
    std::vector<Cita> citas;

    std::string archivoPersonas;
    std::string archivoCitas;
    std::string archivoReporte;

    // ---- utilidades de entrada y texto ----
    static std::string limpiar(std::string texto);
    static std::string leerLinea(const std::string& mensaje);
    static int leerEntero(const std::string& mensaje, int minimo, int maximo);
    static bool soloDigitos(const std::string& texto);
    static bool dniValido(const std::string& dni);
    static std::vector<std::string> dividir(const std::string& linea, char separador);
    static std::unique_ptr<Fecha> leerFecha();

    // ---- ayudas internas ----
    bool agregarPersona(std::unique_ptr<Persona> nueva);
    Cita* buscarCita(const std::string& codigo);
    bool medicoOcupado(const std::string& dniMedico, const Fecha& fecha,
                       const std::string& codigoIgnorado) const;
    bool personaTieneCitas(const std::string& dni) const;

public:
    explicit Agenda(const std::string& rutaPersonas = "data/personas.txt",
                    const std::string& rutaCitas = "data/citas.txt",
                    const std::string& rutaReporte = "reportes/reporte_citas.txt");

    // La Agenda contiene unique_ptr: no se puede copiar.
    Agenda(const Agenda&) = delete;
    Agenda& operator=(const Agenda&) = delete;

    // ---- operaciones del diagrama de clases ----
    bool registrarPersona();
    bool registrarCita();
    Persona* buscarPorDni(const std::string& dni) const;
    void listarPersonas() const;
    void listarCitas() const;
    void listar() const;  // personas + citas
    bool modificarCita(const std::string& codigo);
    bool eliminarCita(const std::string& codigo);
    void ordenarPorFecha();
    bool guardar() const;
    bool cargar();
    bool generarReporte() const;

    // ---- extra: evita punteros colgantes en Cita ----
    bool eliminarPersona(const std::string& dni);
};

#endif // AGENDA_H
