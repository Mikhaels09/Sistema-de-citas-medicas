#ifndef PERSONA_H
#define PERSONA_H

#include <iostream>
#include <string>
using namespace std;

// Clase base: datos comunes de pacientes y medicos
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
    virtual string aTexto() const = 0;   // linea para guardar en el archivo
};

#endif
