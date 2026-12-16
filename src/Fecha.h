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
}