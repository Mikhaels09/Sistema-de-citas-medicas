#include "Persona.h"

Persona::Persona(string d, string n, string t) {
    dni = d;
    nombre = n;
    telefono = t;
}

string Persona::getDni() const { return dni; }
string Persona::getNombre() const { return nombre; }
string Persona::getTelefono() const { return telefono; }
