#include <sstream>        
#include "Paciente.h"

Paciente::Paciente(const string& d, const string& n, const string& t,
	int e, const string& s)
    : Persona(d, n, t) {
    edad = e;
    seguro = s;
}

int Paciente::getEdad() const {
    return edad;
}

string Paciente::getSeguro() const {
    return seguro;
}

void Paciente::setEdad(int nuevaEdad) {
    edad = nuevaEdad;
}

void Paciente::setSeguro(const string& nuevoSeguro) {
    seguro = nuevoSeguro;
}

string Paciente::getTipo() const {
    return "Paciente";
}

void Paciente::mostrar(ostream& os) const {
    os << "Paciente: " << getNombre() << " | DNI: " << getDni()
    << " | Telefono: " << getTelefono() << " | Edad: " << edad
    << " | Seguro: " << seguro;
}

string Paciente::aTexto() const {
    ostringstream linea;
    linea << getTipo() << ';' << getDni() << ';' << getNombre() << ';'
    << getTelefono() << ';' << edad << ';' << seguro;
    return linea.str();
}