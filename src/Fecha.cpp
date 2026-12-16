#include "Fecha.h"

#include <iomanip>
#include <sstream>

Fecha::Fecha(int d, int m, int a, int h, int min)
    : dia(d), mes(m), anio(a), hora(h), minuto(min) {}

int Fecha::getDia() const { return dia; }
int Fecha::getMes() const { return mes; }
int Fecha::getAnio() const { return anio; }
int Fecha::getHora() const { return hora; }
int Fecha::getMinuto() const { return minuto; }

bool Fecha::esBisiesto(int a) {
    return (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
}

int Fecha::diasDelMes(int m, int a) {
    switch (m) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return esBisiesto(a) ? 29 : 28;
        default:
            return 0;
    }
}

bool Fecha::esValida() const {
    if (anio < 2000 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    if (dia < 1 || dia > diasDelMes(mes, anio)) return false;
    if (hora < 0 || hora > 23) return false;
    if (minuto < 0 || minuto > 59) return false;
    return true;
}

std::string Fecha::aTexto() const {
    std::ostringstream texto;
    texto << std::setfill('0')
          << std::setw(2) << dia << '/'
          << std::setw(2) << mes << '/'
          << std::setw(4) << anio << ' '
          << std::setw(2) << hora << ':'
          << std::setw(2) << minuto;
    return texto.str();
}

bool Fecha::operator<(const Fecha& otra) const {
    if (anio != otra.anio) return anio < otra.anio;
    if (mes != otra.mes) return mes < otra.mes;
    if (dia != otra.dia) return dia < otra.dia;
    if (hora != otra.hora) return hora < otra.hora;
    return minuto < otra.minuto;
}

bool Fecha::operator==(const Fecha& otra) const {
    return anio == otra.anio && mes == otra.mes && dia == otra.dia &&
           hora == otra.hora && minuto == otra.minuto;
}