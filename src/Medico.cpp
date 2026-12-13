#include <sstream>
#include "Medico.h"

Medico::Medico(const string& d, const string& n, const string& t,
    const string& e, const string& c)
    : Persona(d, n, t) {
    especialidad = e;
    cmp = c;
}

string Medico::getEspecialidad() const { return especialidad; }
string Medico::getCmp() const { return cmp; }

void Medico::setEspecialidad(const string& nuevaEspecialidad) {
    especialidad = nuevaEspecialidad;
}

void Medico::setCmp(const string& nuevoCmp) {
    cmp = nuevoCmp;
}

string Medico::getTipo() const { return "Medico"; }

void Medico::mostrar(ostream& os) const {
    os << "Medico: " << getNombre() << " | DNI: " << getDni()
       << " | Telefono: " << getTelefono()
       << " | Especialidad: " << especialidad << " | CMP: " << cmp;
}

string Medico::aTexto() const {
    ostringstream linea;
    linea << getTipo() << ';' << getDni() << ';' << getNombre() << ';'
    << getTelefono() << ';' << especialidad << ';' << cmp;
    return linea.str();
}