#include "Cita.h"

Cita::Cita(string c, Fecha f, Paciente* p, Medico* m, string mot, string est) {
    codigo = c;
    fecha = f;
    paciente = p;
    medico = m;
    motivo = mot;
    estado = est;
}

string Cita::getCodigo() const { return codigo; }
Fecha Cita::getFecha() const { return fecha; }
Paciente* Cita::getPaciente() const { return paciente; }
Medico* Cita::getMedico() const { return medico; }
string Cita::getMotivo() const { return motivo; }
string Cita::getEstado() const { return estado; }

void Cita::setFecha(Fecha nuevaFecha) { fecha = nuevaFecha; }
void Cita::setMotivo(string nuevoMotivo) { motivo = nuevoMotivo; }
void Cita::setEstado(string nuevoEstado) { estado = nuevoEstado; }

void Cita::mostrar() const {
    cout << codigo << " | " << fecha.aTexto()
         << " | Paciente: " << paciente->getNombre() << " (" << paciente->getDni() << ")"
         << " | Medico: " << medico->getNombre() << " (" << medico->getEspecialidad() << ")"
         << " | Motivo: " << motivo << " | Estado: " << estado << endl;
}

string Cita::aTexto() const {
    return codigo + "|" + to_string(fecha.getDia()) + "|" + to_string(fecha.getMes()) +
           "|" + to_string(fecha.getAnio()) + "|" + to_string(fecha.getHora()) +
           "|" + to_string(fecha.getMinuto()) + "|" + paciente->getDni() +
           "|" + medico->getDni() + "|" + motivo + "|" + estado;
}

bool Cita::esAnterior(const Cita& otra) const {
    if (fecha.esIgual(otra.fecha)) return codigo < otra.codigo;
    return fecha.esAnterior(otra.fecha);
}
