#include <iostream>
#include "terminal.hpp"
#include "cataleg.hpp"
using namespace std;
 

void mostrar_terminal(const terminal& t){
  
   list<string> a_esp;
  t.area_espera(a_esp); 
  cout << "Area espera: [";
  auto it = a_esp.begin();
  if(it != a_esp.end()){
    cout << *it;
    ++it;
  }
  for(; it != a_esp.end();++it){
    cout << ", " << *it;
  }
  cout << "]  ";
  
  cout << "   Fragmentació: " << t.fragmentacio();
  cout << "      Ops_grua: " << t.ops_grua() << endl << endl;
  
  int fils = t.num_fileres(), placs = t.num_places(), pis = t.num_pisos();
  for(int i=0; i < fils; ++i){
    for(int l=pis-1; l >= 0; --l){
      cout << "Pis: " << l << " ";
      for(int j=0; j < placs; ++j){
        string m;
        t.contenidor_ocupa(ubicacio(i,j,l), m);
        cout << " " << m;
        if(m == "") cout << " ";
      }
      cout << endl;
    }
    cout << endl << endl;
  }
  nat n = t.num_fileres();
}


int main() {
    string inst;
    cout << "instruccio: ";
    try {
    terminal::estrategia e = terminal::estrategia::LLIURE;
    terminal t(1, 6, 3, e);
    while (cin >> inst) {
        
            
            

            if (inst == "i") {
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
            else if (inst == "r") {
                cout << "Matricula a eliminar: ";
                string m;
                cin >> m;
                cout << m << endl;
                t.retira_contenidor(m);
                cout << "Contenidor retirat" << endl;
            }
            else if (inst == "c") {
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
            else if(inst == "ae"){
              list<string> a_esp;
              t.area_espera(a_esp); 
              cout << "Area espera: [";
              auto it = a_esp.begin();
              if(it != a_esp.end()){
                cout << *it;
                ++it;
              }
              for(; it != a_esp.end();++it){
                cout << ", " << *it;
              }
              cout << "]" << endl;
            }
            else if(inst == "m"){
              cout << endl;
              mostrar_terminal(t);
            }
            cout << "\ninstruccio: ";
    }
    
    } catch (const error& e) {
        cout << "\nERROR: " << e.what() << " (codi: " << e.codigo() << ")" << endl;
    } catch (const exception& e) {
        cout << "\nExcepció estàndard: " << e.what() << endl;
    } catch (...) {
        cout << "\nExcepció desconeguda." << endl;
    }
}
/*
#PROVA CATALEG
int main() {
  string inst;
  int m;
  cout << "Mida cataleg: ";
  cin >> m;
  cataleg<int> c(m);
  while(cin >> inst){
    if(inst == "i"){
      string k;
      cout << "clau: ";
      cin >> k;
      c.assig(k, 2); 
    }
    else if(inst == "m"){
      cout << endl;
      int a = c["-1"];
    }
  }
}*/
