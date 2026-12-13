#include "Persona.h"   

Persona::Persona(const string& d, const string& n, const string& t) {
    dni = d;
    nombre = n;
    telefono = t;
}
string Persona::getDni() const {
    return dni;
}

string Persona::getNombre() const {
    return nombre;
}

string Persona::getTelefono() const {
    return telefono;
}

void Persona::setNombre(const string& nuevoNombre) {
    nombre = nuevoNombre;
}

void Persona::setTelefono(const string& nuevoTelefono) {
    telefono = nuevoTelefono;
}

bool Persona::operator==(const Persona& otra) const {
    return dni == otra.dni;
}

ostream& operator<<(ostream& os, const Persona& p) {
    p.mostrar(os);
    return os;
}