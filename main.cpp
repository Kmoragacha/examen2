
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>

using namespace std;

struct Paciente {
    int expediente;
    string nombre;
    string cedula;
    string telefono;
};

struct Medico {
    string nombre;
    string especialidad;
};

struct Consulta {
    int expedientePaciente;
    string nombreMedico;
    string fecha;
    string hora;
};

vector<Paciente> pacientes;
vector<Medico> medicos;
vector<Consulta> consultas;

// ---------------- VALIDACIONES ----------------
bool existePaciente(int expediente) {
    for (size_t i = 0; i < pacientes.size(); i++) {
        if (pacientes[i].expediente == expediente) return true;
    }
    return false;
}

bool existeMedico(const string &nombreMedico) {
    for (size_t i = 0; i < medicos.size(); i++) {
        if (medicos[i].nombre == nombreMedico) return true;
    }
    return false;
}

bool validarFecha(const string &fecha) {
    if (fecha.size() != 10) return false;
    if (!isdigit(fecha[0]) || !isdigit(fecha[1]) || fecha[2] != '/' ||
        !isdigit(fecha[3]) || !isdigit(fecha[4]) || fecha[5] != '/' ||
        !isdigit(fecha[6]) || !isdigit(fecha[7]) || !isdigit(fecha[8]) || !isdigit(fecha[9]))
        return false;
    return true;
}

// ---------------- PACIENTES ----------------
void registrarPaciente() {
    Paciente p;
    cout << "Ingrese nombre del paciente: ";
    getline(cin, p.nombre);
    cout << "Ingrese cedula: ";
    getline(cin, p.cedula);

    for (size_t i = 0; i < pacientes.size(); i++) {
        if (pacientes[i].cedula == p.cedula) {
            cout << "Error: Ya existe un paciente con esa cedula.\n";
            return;
        }
    }

    cout << "Ingrese telefono: ";
    getline(cin, p.telefono);
    p.expediente = pacientes.size() + 1;
    pacientes.push_back(p);
    cout << "Paciente registrado con expediente #" << p.expediente << endl;
}

void editarPaciente() {
    int expediente;
    cout << "Ingrese expediente del paciente a editar: ";
    cin >> expediente;
    cin.ignore();

    for (size_t i = 0; i < pacientes.size(); i++) {
        if (pacientes[i].expediente == expediente) {
            cout << "Nuevo nombre: "; getline(cin, pacientes[i].nombre);
            cout << "Nueva cedula: "; getline(cin, pacientes[i].cedula);
            cout << "Nuevo telefono: "; getline(cin, pacientes[i].telefono);
            cout << "Paciente actualizado.\n";
            return;
        }
    }
    cout << "Paciente no encontrado.\n";
}

void eliminarPaciente() {
    int expediente;
    cout << "Ingrese expediente del paciente a eliminar: ";
    cin >> expediente;
    cin.ignore();

    for (size_t i = 0; i < pacientes.size(); i++) {
        if (pacientes[i].expediente == expediente) {
            char confirm;
            cout << "¿Esta seguro de eliminar este paciente? (s/n): ";
            cin >> confirm;
            cin.ignore();
            if (tolower(confirm) == 's') {
                pacientes.erase(pacientes.begin() + i);
                cout << "Paciente eliminado.\n";
            } else {
                cout << "Operación cancelada.\n";
            }
            return;
        }
    }
    cout << "Paciente no encontrado.\n";
}

void mostrarPacientes() {
    cout << "\n--- Lista de Pacientes ---\n";
    for (size_t i = 0; i < pacientes.size(); i++) {
        cout << "Expediente: " << pacientes[i].expediente
             << ", Nombre: " << pacientes[i].nombre
             << ", Cedula: " << pacientes[i].cedula
             << ", Telefono: " << pacientes[i].telefono << endl;
    }
}

void buscarPaciente() {
    string cedula;
    cout << "Ingrese cedula del paciente: ";
    getline(cin, cedula);
    for (size_t i = 0; i < pacientes.size(); i++) {
        if (pacientes[i].cedula == cedula) {
            cout << "Encontrado: " << pacientes[i].nombre << " (Expediente #" << pacientes[i].expediente << ")\n";
            return;
        }
    }
    cout << "Paciente no encontrado.\n";
}

// ---------------- MÉDICOS ----------------
void registrarMedico() {
    Medico m;
    cout << "Ingrese nombre del medico: ";
    getline(cin, m.nombre);

    for (size_t i = 0; i < medicos.size(); i++) {
        if (medicos[i].nombre == m.nombre) {
            cout << "Error: Ya existe un medico con ese nombre.\n";
            return;
        }
    }

    cout << "Ingrese especialidad: ";
    getline(cin, m.especialidad);
    medicos.push_back(m);
    cout << "Medico registrado.\n";
}

void editarMedico() {
    string nombre;
    cout << "Ingrese nombre del medico a editar: ";
    getline(cin, nombre);

    for (size_t i = 0; i < medicos.size(); i++) {
        if (medicos[i].nombre == nombre) {
            cout << "Nueva especialidad: "; getline(cin, medicos[i].especialidad);
            cout << "Medico actualizado.\n";
            return;
        }
    }
    cout << "Medico no encontrado.\n";
}

void eliminarMedico() {
    string nombre;
    cout << "Ingrese nombre del medico a eliminar: ";
    getline(cin, nombre);

    for (size_t i = 0; i < medicos.size(); i++) {
        if (medicos[i].nombre == nombre) {
            char confirm;
            cout << "¿Esta seguro de eliminar este medico? (s/n): ";
            cin >> confirm;
            cin.ignore();
            if (tolower(confirm) == 's') {
                medicos.erase(medicos.begin() + i);
                cout << "Medico eliminado.\n";
            } else {
                cout << "Operación cancelada.\n";
            }
            return;
        }
    }
    cout << "Medico no encontrado.\n";
}

void mostrarMedicos() {
    cout << "\n--- Lista de Medicos ---\n";
    for (size_t i = 0; i < medicos.size(); i++) {
        cout << "Nombre: " << medicos[i].nombre
             << ", Especialidad: " << medicos[i].especialidad << endl;
    }
}

void buscarMedico() {
    string nombre;
    cout << "Ingrese nombre del medico: ";
    getline(cin, nombre);
    for (size_t i = 0; i < medicos.size(); i++) {
        if (medicos[i].nombre == nombre) {
            cout << "Encontrado: " << medicos[i].nombre << " (" << medicos[i].especialidad << ")\n";
            return;
        }
    }
    cout << "Medico no encontrado.\n";
}

// ---------------- CONSULTAS ----------------
void programarConsulta() {
    Consulta c;
    cout << "Ingrese expediente del paciente: ";
    cin >> c.expedientePaciente;
    cin.ignore();

    if (!existePaciente(c.expedientePaciente)) {
        cout << "Error: El paciente no existe.\n";
        return;
    }

    cout << "Ingrese nombre del medico: ";
    getline(cin, c.nombreMedico);
    if (!existeMedico(c.nombreMedico)) {
        cout << "Error: El medico no existe.\n";
        return;
    }

    cout << "Ingrese fecha (dd/mm/aaaa): ";
    getline(cin, c.fecha);
    if (!validarFecha(c.fecha)) {
        cout << "Error: Formato de fecha incorrecto.\n";
        return;
    }
 cout << "Ingrese Hora (HH:mm): ";
    getline(cin, c.hora);
    consultas.push_back(c);
    cout << "Consulta programada.\n";
}

void editarConsulta() {
    int expediente;
    cout << "Ingrese expediente del paciente: ";
    cin >> expediente;
    cin.ignore();

    for (size_t i = 0; i < consultas.size(); i++) {
        if (consultas[i].expedientePaciente == expediente) {
            string nuevoMedico;
            cout << "Nuevo medico: ";
            getline(cin, nuevoMedico);
            if (!existeMedico(nuevoMedico)) {
                cout << "Error: El medico no existe.\n";
                return;
            }
            consultas[i].nombreMedico = nuevoMedico;

            cout << "Nueva fecha: ";
            getline(cin, consultas[i].fecha);
            if (!validarFecha(consultas[i].fecha)) {
                cout << "Error: Formato incorrecto.\n";
                return;
            }
            cout << "Ingrese Nueva Hora (HH:mm): ";
    getline(cin, consultas[i].hora);
            cout << "Consulta actualizada.\n";
            return;
        }
    }
    cout << "Consulta no encontrada.\n";
}

void eliminarConsulta() {
    int expediente;
    cout << "Ingrese expediente del paciente: ";
    cin >> expediente;
    cin.ignore();

    for (size_t i = 0; i < consultas.size(); i++) {
        if (consultas[i].expedientePaciente == expediente) {
            char confirm;
            cout << "¿Eliminar consulta? (s/n): ";
            cin >> confirm;
            cin.ignore();
            if (tolower(confirm) == 's') {
                consultas.erase(consultas.begin() + i);
                cout << "Consulta eliminada.\n";
            } else {
                cout << "Operacion cancelada.\n";
            }
            return;
        }
    }
    cout << "Consulta no encontrada.\n";
}

void mostrarConsultas() {
    cout << "\n--- Consultas ---\n";
    for (size_t i = 0; i < consultas.size(); i++) {
        cout << "Expediente: " << consultas[i].expedientePaciente
             << ", Medico: " << consultas[i].nombreMedico
             << ", Fecha: " << consultas[i].fecha << endl;
    }
}

void filtrarConsultasPorMedico() {
    string nombre;
    cout << "Ingrese nombre del medico: ";
    getline(cin, nombre);
    cout << "\n--- Consultas del medico " << nombre << " ---\n";
    for (size_t i = 0; i < consultas.size(); i++) {
        if (consultas[i].nombreMedico == nombre) {
            cout << "Paciente expediente: " << consultas[i].expedientePaciente
                 << ", Fecha: " << consultas[i].fecha << endl;
        }
    }
}

void filtrarConsultasPorFecha() {
    string fecha;
    cout << "Ingrese fecha (dd/mm/aaaa): ";
    getline(cin, fecha);
    cout << "\n--- Consultas en fecha " << fecha << " ---\n";
    for (size_t i = 0; i < consultas.size(); i++) {
        if (consultas[i].fecha == fecha) {
            cout << "Paciente expediente: " << consultas[i].expedientePaciente
                 << ", Medico: " << consultas[i].nombreMedico << endl;
        }
    }
}

// ---------------- REPORTES ----------------
void generarReportes() {
    cout << "\n--- Reporte Estadistico ---\n";
    cout << "Total pacientes: " << pacientes.size() << endl;
    cout << "Total medicos: " << medicos.size() << endl;
    cout << "Total consultas: " << consultas.size() << endl;

    map<string, int> contador;
    for (size_t i = 0; i < consultas.size(); i++) contador[consultas[i].nombreMedico]++;
    string medicoTop = "";
    int maxConsultas = 0;
    for (map<string, int>::iterator it = contador.begin(); it != contador.end(); ++it) {
        if (it->second > maxConsultas) {
            maxConsultas = it->second;
            medicoTop = it->first;
        }
    }
    if (!medicoTop.empty())
        cout << "Medico mas consultado: " << medicoTop << " (" << maxConsultas << " consultas)\n";
    else
        cout << "No hay consultas registradas.\n";
}

// ---------------- SUBMENÚS ----------------
void menuPacientes() {
    int op;
    do {
        cout << "\n--- Gestion de Pacientes ---\n";
        cout << "1. Registrar\n";
         cout << "2. Editar\n";
          cout << "3. Eliminar\n";
           cout << "4. Mostrar\n";
            cout << "5. Buscar\n";
             cout << "0. Volver\nOpción: ";
        cin >> op; cin.ignore();
        switch (op) {
            case 1: registrarPaciente(); break;
            case 2: editarPaciente(); break;
            case 3: eliminarPaciente(); break;
            case 4: mostrarPacientes(); break;
            case 5: buscarPaciente(); break;
            case 0: break;
            default: cout << "Opción inválida.\n";
        }
    } while (op != 0);
}

void menuMedicos() {
    int op;
    do {
        cout << "\n--- Gestion de Medicos ---\n";
        cout << "1. Registrar\n";
        cout << "2. Editar\n";
        cout << "3. Eliminar\n";
        cout << "4. Mostrar\n";
        cout << "5. Buscar\n";
        cout << "0. Volver\nOpcion: ";
        cin >> op; cin.ignore();
        switch (op) {
            case 1: registrarMedico(); break;
            case 2: editarMedico(); break;
            case 3: eliminarMedico(); break;
            case 4: mostrarMedicos(); break;
            case 5: buscarMedico(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuConsultas() {
    int op;
    do {
        cout << "\n--- Gestion de Consultas ---\n";
        cout << "1. Programar\n2. Editar\n";
        cout << "2. Editar\n";
        cout << "3. Eliminar\n";
        cout << "4. Mostrar\n";
        cout << "5. Filtrar por Medico\n";
        cout << "6. Filtrar por Fecha\n";
        cout << "0. Volver\nOpción: ";
        cin >> op; cin.ignore();
        switch (op) {
            case 1: programarConsulta(); break;
            case 2: editarConsulta(); break;
            case 3: eliminarConsulta(); break;
            case 4: mostrarConsultas(); break;
            case 5: filtrarConsultasPorMedico(); break;
            case 6: filtrarConsultasPorFecha(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuReportes() {
    int op;
    do {
        cout << "\n--- Reportes ---\n";
        cout << "1. Mostrar Pacientes\n";
         cout << "2. Mostrar Medicos\n";
          cout << "3. Mostrar Consultas\n";
           cout << "4. Reporte Estadístico\n";
            cout << "0. Volver\nOpcion: ";
        cin >> op; cin.ignore();
        switch (op) {
            case 1: mostrarPacientes(); break;
            case 2: mostrarMedicos(); break;
            case 3: mostrarConsultas(); break;
            case 4: generarReportes(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (op != 0);
}

// ---------------- MENÚ PRINCIPAL ----------------
int main() {
    int opcion;
    do {
        cout << "\n=== Sistema Clinica UTC ===\n";
        cout << "1. Gestion de Pacientes\n";
        cout << "2. Gestion de Medicos\n";
        cout << "3. Gestion de Consultas\n";
        cout << "4. Reportes y Estadísticas\n";
        cout << "0. Salir\nOpcion: ";
        cin >> opcion; cin.ignore();
        switch (opcion) {
            case 1: menuPacientes(); break;
            case 2: menuMedicos(); break;
            case 3: menuConsultas(); break;
            case 4: menuReportes(); break;
            case 0: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Opción invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}

