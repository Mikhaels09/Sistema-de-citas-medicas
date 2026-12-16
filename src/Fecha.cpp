#include "Fecha.h"

Fecha::Fecha(int d, int m, int a, int h, int min) {
    dia = d;
    mes = m;
    anio = a;
    hora = h;
    minuto = min;
}

int Fecha::getDia() const { return dia; }
int Fecha::getMes() const { return mes; }
int Fecha::getAnio() const { return anio; }
int Fecha::getHora() const { return hora; }
int Fecha::getMinuto() const { return minuto; }

bool Fecha::esValida() const {
    if (anio < 2000 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    if (hora < 0 || hora > 23) return false;
    if (minuto < 0 || minuto > 59) return false;

    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    int maxDias = diasPorMes[mes - 1];
    if (mes == 2 && bisiesto) maxDias = 29;

    return dia >= 1 && dia <= maxDias;
}

// Agrega un cero a la izquierda si el numero tiene un solo digito
static string dosDigitos(int n) {
    if (n < 10) return "0" + to_string(n);
    return to_string(n);
}

string Fecha::aTexto() const {
    return dosDigitos(dia) + "/" + dosDigitos(mes) + "/" + to_string(anio) +
           " " + dosDigitos(hora) + ":" + dosDigitos(minuto);
}

bool Fecha::esAnterior(const Fecha& otra) const {
    if (anio != otra.anio) return anio < otra.anio;
    if (mes != otra.mes) return mes < otra.mes;
    if (dia != otra.dia) return dia < otra.dia;
    if (hora != otra.hora) return hora < otra.hora;
    return minuto < otra.minuto;
}

bool Fecha::esIgual(const Fecha& otra) const {
    return anio == otra.anio && mes == otra.mes && dia == otra.dia &&
           hora == otra.hora && minuto == otra.minuto;
}
