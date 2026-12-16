#ifndef FECHA_H
#define FECHA_H
#include <string>

class Fecha {
private:
    int dia;
    int mes;
    int anio;
    int hora;
    int minuto;

    static bool esBisiesto(int anio);
    static int diasDelMes(int mes, int anio);

public:

    Fecha(int dia = 1, int mes = 1, int anio = 2000, int hora = 0, int minuto = 0);

    int getDia() const;
    int getMes() const;
    int getAnio() const;
    int getHora() const;
    int getMinuto() const;

    bool esValida() const;

    std::string aTexto() const;

    bool operator<(const Fecha& otra) const;
    bool operator==(const Fecha& otra) const;
};

#endif