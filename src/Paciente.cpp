#include "Paciente.h"

Paciente::Paciente(string d, string n, string t, int e, string s)
    : Persona(d, n, t) {
    edad = e;
    seguro = s;
}

int Paciente::getEdad() const { return edad; }
string Paciente::getSeguro() const { return seguro; }

string Paciente::getTipo() const { return "Paciente"; }

void Paciente::mostrar() const {
    cout << "Paciente: " << getNombre() << " | DNI: " << getDni()
         << " | Telefono: " << getTelefono() << " | Edad: " << edad
         << " | Seguro: " << seguro << endl;
}

string Paciente::aTexto() const {
    return "PACIENTE|" + getDni() + "|" + getNombre() + "|" + getTelefono() +
           "|" + to_string(edad) + "|" + seguro;
}
