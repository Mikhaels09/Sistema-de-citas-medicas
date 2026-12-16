#ifndef PERSONA_H
#define PERSONA_H

#include <iostream>
#include <string>
using namespace std;


class Persona {
private:
    string dni;
    string nombre;
    string telefono;

public:
    Persona(string dni, string nombre, string telefono);
    virtual ~Persona() {}

    string getDni() const;
    string getNombre() const;
    string getTelefono() const;

    virtual string getTipo() const = 0;
    virtual void mostrar() const = 0;
    virtual string aTexto() const = 0;   
};

#endif
