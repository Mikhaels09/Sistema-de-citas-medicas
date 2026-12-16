#ifndef PACIENTE_H
#define PACIENTE_H

#include "Persona.h"

class Paciente : public Persona {
private:
    int edad;
    string seguro;

public:
    Paciente(string dni, string nombre, string telefono, int edad, string seguro);

    int getEdad() const;
    string getSeguro() const;

    string getTipo() const;
    void mostrar() const;
    string aTexto() const;
};

#endif
