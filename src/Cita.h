#ifndef CITA_H
#define CITA_H

#include <iostream>
#include <string>

#include "Fecha.h"
#include "Paciente.h"
#include "Medico.h"

class Cita {
private:
    std::string codigo;
    Fecha fecha;
    Paciente* paciente;
    Medico* medico;
    std::string motivo;
    std::string estado;

public:
    Cita(const std::string& codigo, const Fecha& fecha,
         Paciente* paciente, Medico* medico,
         const std::string& motivo, const std::string& estado = "Pendiente");
 
    std::string getCodigo() const;
    const Fecha& getFecha() const;
    Paciente* getPaciente() const;
    Medico* getMedico() const;
    std::string getMotivo() const;
    std::string getEstado() const;

    void setFecha(const Fecha& nuevaFecha);
    void setMotivo(const std::string& nuevoMotivo);
    void setEstado(const std::string& nuevoEstado);

    std::string aTexto() const;

    bool operator<(const Cita& otra) const;
};

std::ostream& operator<<(std::ostream& os, const Cita& c);

#endif