#ifndef FECHA_H
#define FECHA_H

#include <string>
using namespace std;

class Fecha {
private:
    int dia, mes, anio, hora, minuto;

public:
    Fecha(int dia = 1, int mes = 1, int anio = 2000, int hora = 0, int minuto = 0);

    int getDia() const;
    int getMes() const;
    int getAnio() const;
    int getHora() const;
    int getMinuto() const;

    bool esValida() const;
    string aTexto() const;                 // dd/mm/aaaa hh:mm
    bool esAnterior(const Fecha& otra) const;
    bool esIgual(const Fecha& otra) const;
};

#endif
