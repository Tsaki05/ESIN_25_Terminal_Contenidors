#include <iostream>
#include "terminal.hpp"
using namespace std;

int main() {
    string inst;
    cout << "instruccio: ";
    try {
    terminal::estrategia e = terminal::estrategia::FIRST_FIT;
    terminal t(2, 5, 3, e);
    while (cin >> inst) {
        
            
            

            if (inst == "a") {
                string m;
                int mida;
                cout << "inrodueix matricula: ";
                cin >> m;
                cout << "inrodueix mida: ";
                cin >> mida;
                contenidor c(m, mida);
                t.insereix_contenidor(c);
                cout << "Contenidor Insertat: " << m << endl;
                cout << "mida: " << t.longitud(m) << endl;
                ubicacio u = t.on(m);
                cout << "ubicació: (" << u.filera() << ", " << u.placa() << ", " << u.pis() << ")" << endl;
            }
            else if (inst == "e") {
                cout << "Matricula a eliminar: ";
                string m;
                cin >> m;
                t.retira_contenidor(m);
                cout << "Contenidor retirat" << endl;
            }
            else if (inst == "m") {
                string m;
                cout << "introduce matricula: ";
                cin >> m;
                cout << "\nContenidor: " << m << endl;
                cout << "mida: " << t.longitud(m);
                ubicacio u = t.on(m);
                cout << "\nubicació: (" << u.filera() << ", " << u.placa() << ", " << u.pis() << ")" << endl;
            }
            else if(inst == "op"){
              cout << "Operacions de grua: " << t.ops_grua() << endl;
            }
            else if(inst == "q"){
              int f, p, a;
              cout << "introdueix la ubicació que vols consultar: ";
              cin >> f >> p >> a;
              string m;
              t.contenidor_ocupa(ubicacio(f,p,a), m);
              cout << "Contenidor a (" << f << ", " << p << ", " << a << "): " << m << endl;
            }
            else if(inst == "fr"){
              cout << "Fragmentació: " << t.fragmentacio() << endl;
            }
            cout << "instruccio: ";
    }
    
    } catch (const error& e) {
        cout << "\nERROR: " << e.what() << " (codi: " << e.codigo() << ")" << endl;
    } catch (const exception& e) {
        cout << "\nExcepció estàndard: " << e.what() << endl;
    } catch (...) {
        cout << "\nExcepció desconeguda." << endl;
    }
}
