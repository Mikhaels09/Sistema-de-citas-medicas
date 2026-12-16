#include "Medico.h"

Medico::Medico(string d, string n, string t, string e, string c)
    : Persona(d, n, t) {
    especialidad = e;
    cmp = c;
}

string Medico::getEspecialidad() const { return especialidad; }
string Medico::getCmp() const { return cmp; }

string Medico::getTipo() const { return "Medico"; }

void Medico::mostrar() const {
    cout << "Medico: " << getNombre() << " | DNI: " << getDni()
         << " | Telefono: " << getTelefono()
         << " | Especialidad: " << especialidad << " | CMP: " << cmp << endl;
}

string Medico::aTexto() const {
    return "MEDICO|" + getDni() + "|" + getNombre() + "|" + getTelefono() +
           "|" + especialidad + "|" + cmp;
}
