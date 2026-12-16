#include "Cita.h"
#include <sstream>
#include <stdexcept>

Cita::Cita(const std::string& c, const Fecha& f, Paciente* p, Medico* m,
           const std::string& mot, const std::string& est)
    : codigo(c), fecha(f), paciente(p), medico(m), motivo(mot), estado(est) {
    if (paciente == nullptr || medico == nullptr) {
        throw std::invalid_argument("Una cita necesita paciente y medico");
    }
}

std::string Cita::getCodigo() const { return codigo; }
const Fecha& Cita::getFecha() const { return fecha; }
Paciente* Cita::getPaciente() const { return paciente; }
Medico* Cita::getMedico() const { return medico; }
std::string Cita::getMotivo() const { return motivo; }
std::string Cita::getEstado() const { return estado; }

void Cita::setFecha(const Fecha& nuevaFecha) { fecha = nuevaFecha; }
void Cita::setMotivo(const std::string& nuevoMotivo) { motivo = nuevoMotivo; }
void Cita::setEstado(const std::string& nuevoEstado) { estado = nuevoEstado; }

std::string Cita::aTexto() const {
    std::ostringstream linea;
    linea << codigo << '|' << fecha.getDia() << '|' << fecha.getMes() << '|'
          << fecha.getAnio() << '|' << fecha.getHora() << '|'
          << fecha.getMinuto() << '|' << paciente->getDni() << '|'
          << medico->getDni() << '|' << motivo << '|' << estado;
    return linea.str();
}

bool Cita::operator<(const Cita& otra) const {
    if (fecha == otra.fecha) return codigo < otra.codigo;
    return fecha < otra.fecha;
}

std::ostream& operator<<(std::ostream& os, const Cita& c) {
    os << c.getCodigo() << " | " << c.getFecha().aTexto()
       << " | Paciente: " << c.getPaciente()->getNombre()
       << " (" << c.getPaciente()->getDni() << ")"
       << " | Medico: " << c.getMedico()->getNombre()
       << " (" << c.getMedico()->getEspecialidad() << ")"
       << " | Motivo: " << c.getMotivo()
       << " | Estado: " << c.getEstado();
    return os;
}