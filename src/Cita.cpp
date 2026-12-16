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