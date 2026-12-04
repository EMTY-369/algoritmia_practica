#include <iostream>
#include <iomanip>
using namespace std;

void identificarRagero(int * consultaGeneral, int ini, int fin, int * triaje, int num_flujo) {
    if (ini==fin) {
        cout << "Paciente: " << triaje[ini] << endl << "Abandonó después de";
        if (num_flujo==2) cout << "Triaje" << endl;
        if (num_flujo==3) cout << "Consulta General" << endl;
        return;
    }
    int med = (ini+fin)/2;
    if (consultaGeneral[med]==triaje[med]) identificarRagero(consultaGeneral, med+1, fin, triaje, num_flujo);
    else identificarRagero(consultaGeneral, ini, med, triaje, num_flujo);

}

int main() {
    int Triaje[] = {101,102,103,104,105,106};
    int consultaGeneral[] = {101,102, 103,104,105,106};
    int consultaEspecialista[] = {101,102,103,105,106};
    int n_t = sizeof(Triaje) / sizeof(Triaje[0]);
    int n_g = sizeof(consultaGeneral) / sizeof(consultaGeneral[0]);
    int n_e = sizeof(consultaEspecialista) / sizeof(consultaEspecialista[0]);

    if (n_g!=n_t) identificarRagero(consultaGeneral, 0, n_g-1, Triaje, 2);
    else if (n_t!=n_e) identificarRagero(consultaEspecialista, 0, n_e-1, Triaje, 3);
    else cout << "Todos los pacientes registrados en el Triaje completaron flujo." << endl;

    return 0;
}
