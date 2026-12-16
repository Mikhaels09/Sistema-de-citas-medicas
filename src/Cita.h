#ifndef CITA_H
#define CITA_H

#include "Fecha.h"
#include "Paciente.h"
#include "Medico.h"

class Cita {
private:
    string codigo;
    Fecha fecha;
    Paciente* paciente;
    Medico* medico;
    string motivo;
    string estado;      // Pendiente, Atendida o Cancelada

public:
    Cita(string codigo, Fecha fecha, Paciente* paciente, Medico* medico,
         string motivo, string estado);

    string getCodigo() const;
    Fecha getFecha() const;
    Paciente* getPaciente() const;
    Medico* getMedico() const;
    string getMotivo() const;
    string getEstado() const;

    void setFecha(Fecha nuevaFecha);
    void setMotivo(string nuevoMotivo);
    void setEstado(string nuevoEstado);

    void mostrar() const;
    string aTexto() const;                  // linea para guardar en el archivo
    bool esAnterior(const Cita& otra) const; // para ordenar por fecha
};

#endif
