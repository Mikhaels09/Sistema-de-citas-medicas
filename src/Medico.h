#ifndef MEDICO_H
#define MEDICO_H
#include "Persona.h"     

class Medico : public Persona {
private:
    string especialidad;
    string cmp;          

public:
    Medico(const string& d, const string& n, const string& t,
    const string& e, const string& c);

    string getEspecialidad() const;
    string getCmp() const;
    void setEspecialidad(const string& nuevaEspecialidad);
    void setCmp(const string& nuevoCmp);

    string getTipo() const;
    void mostrar(ostream& os) const;
    string aTexto() const;
};

#endif