#include <iostream>
#include "terminal.hpp"
using namespace std;



int main(){
  char inst;
  while(cin >> inst){
    terminal::estrategia e = terminal::estrategia::FIRST_FIT;
    terminal t(2, 6, 3, e);
    if(inst == 'a'){
      string m;
      nat mida;
      cout << "introduce matricula: ";
      cin >> m;
      cout << "introduce mida: ";
      cin >> mida;
      contenidor c(m,mida);
      t.insereix_contenidor(c);
      cout << endl << "Contenidor: " << m;
      cout << endl << "mida: " << t.longitud(m);
      ubicacio u = t.on(m);
      cout << endl << "ubicació: (" << u.filera() << ", " << u.placa() << ", " << u.pis() << ")";
    }
    else if(inst == 'e'){
    
    }
    else if(inst == 'm'){
      string m;
      cout << "introduce matricula: ";
      cin >> m;
      cout << endl << "Contenidor: " << m;
      cout << endl << "mida: " << t.longitud(m);
      ubicacio u = t.on(m);
      cout << endl << "ubicació: (" << u.filera() << ", " << u.placa() << ", " << u.pis() << ")";
    }
  }
}
