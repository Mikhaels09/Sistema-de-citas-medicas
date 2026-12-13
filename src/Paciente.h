#ifndef PACIENTE_H
#define PACIENTE_H
#include "Persona.h"

class Paciente : public Persona {
private:
    int edad;       
    string seguro;

public:
    Paciente(const string& d, const string& n, const string& t,
    int e, const string& s);

    int getEdad() const;
    string getSeguro() const;
    void setEdad(int nuevaEdad);
    void setSeguro(const string& nuevoSeguro);

    string getTipo() const;
    void mostrar(ostream& os) const;
    string aTexto() const;
};

#endif