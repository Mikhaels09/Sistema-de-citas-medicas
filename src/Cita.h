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
