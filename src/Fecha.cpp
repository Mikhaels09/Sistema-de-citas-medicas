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