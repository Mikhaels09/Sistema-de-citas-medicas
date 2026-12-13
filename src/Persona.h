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
    Persona(const string& dni, const string& nombre,
            const string& telefono);

    virtual ~Persona() {}

    string getDni() const;
	string getNombre() const;
    string getTelefono() const;

    
    void setNombre(const string& nuevoNombre);
    void setTelefono(const string& nuevoTelefono);

    virtual string getTipo() const = 0;
    virtual void mostrar(ostream& os) const = 0;
    virtual string aTexto() const = 0;   

    bool operator==(const Persona& otra) const;
};

ostream& operator<<(ostream& os, const Persona& p);

#endif