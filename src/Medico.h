#ifndef MEDICO_H
#define MEDICO_H

#include "Persona.h"

class Medico : public Persona {
private:
    string especialidad;
    string cmp;

public:
    Medico(string dni, string nombre, string telefono, string especialidad, string cmp);

    string getEspecialidad() const;
    string getCmp() const;

    string getTipo() const;
    void mostrar() const;
    string aTexto() const;
};

#endif
