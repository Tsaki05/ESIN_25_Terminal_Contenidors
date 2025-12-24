#include "terminal.hpp"

//pre: 'n' i 'm' diferents de '0', 'h' diferent de '0' i més petit que HMAX i st pertany a {FIRST_FIT, LLIURE}
//post: es crea un terminal buit amb mides (n x m x h) amb estrategia st i es recorre tot el terminal per a inicialitzar com a nul.
//cost: cúbica O(n*m*h) recorre tot el terminal per posa a null totes les ubicacions.
terminal::terminal(nat n, nat m, nat h, estrategia st): fils(n), plac(m), alt(h), est(st), ops_gru(0), cat(n * m * h + 10){
  if(n == 0) throw error(NumFileresIncorr);
  if(m == 0) throw error(NumPlacesIncorr);
  if(h == 0 or h > terminal::HMAX) throw error(AlcadaMaxIncorr);
  if(st != estrategia::FIRST_FIT and st != estrategia::LLIURE) throw error(EstrategiaIncorr);
 
  magatzem = new contenidor***[fils];
  for(unsigned int i=0; i < fils; ++i){
    magatzem[i] = new contenidor**[plac];
    if(st == estrategia::LLIURE) forats.push_back({i, 0, 0, plac});
    for(unsigned int j=0; j < plac; ++j){
      magatzem[i][j] = new contenidor*[alt];
      for(unsigned int l=0; l < alt; ++l){
        magatzem[i][j][l] = nullptr;
      }
    }
  }
}

//pre: cert
//post: es crea un terminal amb tots els elements i atributs del terminal 'b'.
//cost: cúbica O(n*m*h) on 'n', 'm' i 'h' son les files, places i alçada del terminal 'b'.
terminal::terminal(const terminal& b): fils(b.fils), plac(b.plac), alt(b.alt), est(b.est), ops_gru(b.ops_gru), cat(b.cat), area_esp(b.area_esp), forats(b.forats){
    magatzem = new contenidor***[fils];
    for(unsigned int i=0; i < fils; ++i){
      magatzem[i] = new contenidor**[plac];
      for(unsigned int j=0; j < plac; ++j){
        magatzem[i][j] = new contenidor*[alt];
        for(unsigned int l=0; l < alt; ++l){
          if(b.magatzem[i][j][l] == nullptr) magatzem[i][j][l] = nullptr;
          else{
            magatzem[i][j][l] = new contenidor(*b.magatzem[i][j][l]);
          }
        }
      }
    }
  
}

//pre: cert
//post: es substitueixen tots els contenidors, el cataleg i la resta d'atributs del parametre implicit pels del terminal 'b'.
/*
cost: cúbica O(f*p*a+n*m*h) on 'f', 'p' i 'a' son les files, places i alçada del terminal del paràmetre implicit 
      i 'n', 'm' i 'h' son les files, places i alçada del terminal 'b'.
*/
terminal& terminal::operator=(const terminal& b){
   if(this != &b){
    for(unsigned int i=0; i < fils; ++i){
      for(unsigned int j=0; j < plac; ++j){
        for(unsigned int l=0; l < alt; ++l){
          if(magatzem[i][j][l] != nullptr){
            delete magatzem[i][j][l];
            for(int k=j; k < j+magatzem[i][j][l]->longitud()/10; ++k){
              magatzem[i][k][l] = nullptr; 
            }
         } 
        }
        delete[] magatzem[i][j];
      }
      delete[] magatzem[i];
    }
    delete[] magatzem;
    
    fils = b.fils;
    plac = b.plac;
    alt = b.alt;
    est = b.est;
    
    ops_gru = b.ops_gru;
    
    cat = b.cat;
    area_esp = b.area_esp;
    forats = b.forats;
    magatzem = new contenidor***[fils];
    for(unsigned int i=0; i < fils; ++i){
      magatzem[i] = new contenidor**[plac];
      for(unsigned int j=0; j < plac; ++j){
        magatzem[i][j] = new contenidor*[alt];
        for(unsigned int l=0; l < alt; ++l){
          if(b.magatzem[i][j][l] == nullptr) magatzem[i][j][l] = nullptr;
          else{
            magatzem[i][j][l] = new contenidor(*b.magatzem[i][j][l]);
          }
        }
      }
    }
  }
  return *this;
}

//pre: cert
//post: es destrueixen tots els elements del terminal
//cost: cúbica O(fils*plac*alt) 
terminal::~terminal() noexcept{
  for(int i=0; i < fils; ++i){
    for(int j=0; j < plac; ++j){
      for(int l=0; l < alt; ++l){
        if(magatzem[i][j][l] != nullptr){
          nat lon = magatzem[i][j][l]->longitud()/10;
          delete magatzem[i][j][l];
          for(int k=j; k < j+lon; ++k){
            magatzem[i][k][l] = nullptr; 
          }
        }  
      }
      delete[] magatzem[i][j];
    }
    delete[] magatzem[i];
  }
  delete[] magatzem;
}

//pre: no hi ha un contenidor al terminal amb la mateixa matricula que 'c'.
//post: s'inserta el contenidor 'c' al magatzem o a l'area d'espera en funció de l'estrategia est
//cost: linial O(n+m) on n és el numero de places que ocupa 'c' i 'm' és la mida de l'area d'espera.
void terminal::insereix_contenidor(const contenidor &c){
  if(cat.existeix(c.matricula())) throw error(MatriculaDuplicada);
  if(est == estrategia::FIRST_FIT){
    ubicacio ubi = inserir_firstFit(c.longitud());  
    Valor v(ubi,c.longitud());
    cat.assig(c.matricula(), v);
    if(ubi.filera() > -1 and ubi.placa() > -1 and ubi.pis() > -1){ //si trobem ubicació al magatzem per mètode first_fit
      contenidor *cont = new contenidor(c);
      //fem que totes les posicions del magatzem ocupades per 'c' apuntin a aquest contenidor.
      for(int j=ubi.placa(); j < ubi.placa() + c.longitud()/10; ++j) magatzem[ubi.filera()][j][ubi.pis()] = cont;
      ++ops_gru;
      reinserir_a_magatzem(); //si hem aconseguit inserir de forma exitosa intentem inserir contenidors de l'area d'espera.
    } else if(ubi.filera() == -1 and ubi.placa() == 0 and ubi.pis() == 0){ 
    //si no aconseguim inserir a magatzem inserim el contenidor al final de l'area d'espera.
      area_esp.push_front(c);
    }
    
  }
  else if(est == estrategia::LLIURE){ //si trobem ubicació al magatzem per mètode lliure
    ubicacio ubi = inserir_lliure(c.longitud());  
    Valor v(ubi,c.longitud());
    cat.assig(c.matricula(), v);
    if(ubi.filera() > -1 and ubi.placa() > -1 and ubi.pis() > -1){
      contenidor *cont = new contenidor(c);
      //fem que totes les posicions del magatzem ocupades per 'c' apuntin a aquest contenidor.
      for(int j=ubi.placa(); j < ubi.placa() + c.longitud()/10; ++j) magatzem[ubi.filera()][j][ubi.pis()] = cont;
      ++ops_gru;
      reinserir_a_magatzem(); //si hem aconseguit inserir de forma exitosa intentem inserir contenidors de l'area d'espera.
    } else if(ubi.filera() == -1 and ubi.placa() == 0 and ubi.pis() == 0){ 
       //si no aconseguim inserir a magatzem, recorrem l'area d'espera per col.locar el nou contenidor.
      auto it = area_esp.begin();
      while(it != area_esp.end() and c.longitud() < it->longitud()){
        ++it;
      }
      area_esp.insert(it, c);
    }
  }
}

//pre: 'm' és una matrícula existent al catàleg.
//post: es retira el contenidor amb matrícula 'm' del magatzem o de l'area d'espera i del catàleg.
/*cost: constant/linial 
  O(1) en cas que el contenidor estigui al magatzem 
  i O(n) on en és la mida de l'area d'espera en cas que el contenidor es trobi aqui.
*/
void terminal::retira_contenidor(const string &m){
  if(!cat.existeix(m)) throw error(MatriculaInexistent); 
  else{
    Valor v = cat[m];
    cat.elimina(m);
    if(v.f == -1){ //si el contenidor està a l'area d'espera
      for (auto it = area_esp.begin(); it != area_esp.end(); ++it) {
        if (it->matricula() == m) {
          area_esp.erase(it);
          return;
        }
      }
    } else { //si el contenidor està al magatzem.
      retirar_de_magatzem(v); 
      reinserir_a_magatzem(); //després d'eliminar el contenidor intentem inserir de l'area d'espera.
    }
  }
}

//pre: cert.
//post: retorna la ubicació del contenidor amb matricula 'm', (-1, 0, 0) si està a l'area d'espera i (-1, -1, -1) si no està a la terminal.
ubicacio terminal::on(const string &m) const noexcept{
  if(cat.existeix(m)){
    Valor v = cat[m];
    return ubicacio(v.f, v.p, v.a);
 } else return ubicacio(-1, -1, -1);
 
}
 
//pre: 'm' és una matriu que existeix a la terminal.
//post: retorna la mida del contenidor amb matricula igual a 'm'
//cost: constant O(1),
nat terminal::longitud(const string &m) const{
  if(cat.existeix(m)) return cat[m].mida;
  else throw error(MatriculaInexistent);
}

//pre: 'u' pertany al magatzem.
//post: modifica 'm' amb la matricula del contenidor que ocupa la posició 'u' al magatzem i si està buida la ubicació 'm' és un string buit.
//cost: constant O(1).
void terminal::contenidor_ocupa(const ubicacio &u, string &m) const{
  if(u.filera() < 0 or u.placa() < 0 or u.pis() < 0) throw error(UbicacioNoMagatzem);
  if(u.filera() >= fils or u.placa() >= plac or u.pis() >= alt) throw error(UbicacioNoMagatzem);
  contenidor* cont = magatzem[u.filera()][u.placa()][u.pis()];
  if(cont == nullptr) m = "";
  else m = cont->matricula();
}

//pre: cert
//post: retorna el número de forats on només hi cap un contenidor de mida 10.
/* cost:
      FIRST_FIT: Cubic O(fils*plac*alt) recorre tot el magatzem buscant els forats.
      LLIURE: linial =(n) on 'n' és la mida de la llista de forats.
*/
nat terminal::fragmentacio() const noexcept{
  nat frag = 0;
  if(est == estrategia::LLIURE){
    //com la llista està ordenada per mida, a la que troba un forat que no sigui de mida 1 ja ha acabat.
    for(auto it = forats.begin(); it != forats.end() and it->mida == 1; ++it) ++frag;
    
    /*BERNARDINO, SOC CONSCIENT QUE HAGUES POGUT FER SERVIR LA LLISTA FORATS PER EVITAR EL COST CUBIC EN EL FIRST_FIT.
      PERO M'HE ADONAT QUAN JA TENIEM PRACTICAMENT TOT EL TREBALL FET I ENTRE FINALS I ALTRES ENTREGUES NO CREC QUE PUGUI CAMBIAR-HO JA
      QUE HAURIA DE MODIFICAR L'INSERCIÓ DE FIRST_FIT FENT QUE AJUSTI TAMBÉ ELS FORATS MODIFICATS, SI SERVEIX D'ALGUNA COSA, TINC EL 
      CONEIXEMNT PER OPTIMITZAR-HO
    */
  } 
  else if(est == estrategia::FIRST_FIT){
    nat cont = 0;
    for(int i=0; i < fils; ++i){
      for(int j=0; j < plac; ++j){
        for(int l=0; l < alt; ++l){
          if(magatzem[i][j][l] == nullptr){
            if(l == 0 or magatzem[i][j][l-1] != nullptr){
              if(j == 0 and j+1 < plac){
                //si és el primer i a la dreta hi ha un contenidor o es un espai flotant
                if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)) ++frag;
              }else if(j-1 >= 0 and j == plac-1){
              //si és l'ultim i a l'esquerra hi ha un contenidor o un espai buit sense contenidor a sota.
                if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
              } else if(j+1 < plac and j-1 >= 0){
                //si a la dreta i a l'esquerra hi han contenidors o espais sense res a sota.
                if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)){
                  if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
                }
              } else if(plac == 1) ++frag;  //cas excepcional que les fileres siguin d'una plaça. 
            } 
          }
        }
      }
    }
  }
  return frag;
}

//pre: cert
//post: retorna el número d'operacions que porta la grua.
//cost: constant O(n).
nat terminal::ops_grua() const noexcept{
  return ops_gru;
}

//pre: 'l' és una llista buida
//post: modifica la llista 'l' omplint-la amb las matricules ordenades dels contenidors que es troben a l'area d'espera.
//cost: linial O(n + n*log(n)) on 'n' és el número de contenidors a l'area d'espera.
void terminal::area_espera(list<string> &l) const noexcept{
  l.clear();
  
  for (auto it=area_esp.begin(); it != area_esp.end(); ++it) {
      l.push_back(it->matricula());
  }
  l.sort();
}

//pre: cert
//post: retorna el número de fileres que té aquesta terminal.
//cost: constant O(n).
nat terminal::num_fileres() const noexcept{
  return fils;
}

//pre: cert
//post: retorna el número de places que té aquesta terminal.
//cost: constant O(n).
nat terminal::num_places() const noexcept{

  return plac;
}

//pre: cert
//post: retorna el número de pisos que pot tenir aquesta terminal.
//cost: constant O(n).
nat terminal::num_pisos() const noexcept{
  return alt;
}

//pre: cert
//post: retorna l'estategia que es fa servir en aquesta terminal.
//cost: constant O(n).
terminal::estrategia terminal::quina_estrategia() const noexcept{
  return est;
}

//pre: cert
/* post: 
      retorna la primera ubicació (filera més petita, plaça més petita i/o pis més petit) al magatzem on hi cap un contenidor de mida 'mida'
     i en cas de no caber retorna (-1, 0, 0) que representa l'area d'espera.
*/
//cost: cubic O(f*p*a) on 'f' és el numero de files del magatzem, 'p' són les places i 'a' el numero de pisos.
ubicacio terminal::inserir_firstFit(nat mida){
  nat cont = 0;
  for(unsigned int i=0; i < fils; ++i){
    for(unsigned int j=0; j < plac; ++j){
      for(unsigned int l=0; l < alt; ++l){
        while(cont < mida/10 and j+cont < plac and magatzem[i][j+cont][l] == nullptr){ //en trobar un forat busca si hi cap el contenidor.
          if(l == 0 or magatzem[i][j+cont][l-1] != nullptr) ++cont; 
          else break;
        }
        if(cont == mida/10) return ubicacio(i,j,l); //hi cap
        cont = 0;
        if(magatzem[i][j][l] == nullptr){ //evitem mirar els pisos superiors si l'actual està buit.
          l = -1;
          if(j < plac-1) ++j;
          else{
            j = 0;
            if(i < fils-1) ++i;
            else return ubicacio(-1, 0, 0);
          }
        }
      }
    }
  }
  return ubicacio(-1, 0, 0); //no hi cap.
} 
 
//pre: cert
/* post:
    busca a la llista de forats el primer forat que hi cap un contenidor de mida 'mida' (de mida més petit per evitar fragemntació
    i pis més petit) retorna la ubicació si hi cap al magatzem i (-1, 0, 0) si no hi cap.
*/
/* cost: linial O(2n)
    on 'n' és la mida de la llista de forats (recorre un cop per buscar el forat on hi cap i torana a recorre per insertar el nou forat
    creat a sobre d'aquest no contenidor inserit).
*/
ubicacio terminal::inserir_lliure(nat mida){ 
  for (auto it = forats.begin(); it != forats.end(); ++it) {
      if (it->mida >= mida/10) {
          ubicacio u(it->filera, it->placa, it->pis);
          if (it->mida == mida/10){ //si el forat és de la mida del contenidor s'elimina el forat.
          forats.erase(it);
          
          } else { //si el forat és més gran que el contenidor reajustem el forat, la mida i l'identificador del forat.
              it->placa += mida/10;
              it->mida -= mida/10;
          }
          if (u.pis() + 1 < alt) { //si no hem arribat el pis maxim inserim el forat de sobre el nou contenidor a la llista.  
              
              auto it_esq = forats.end();
              auto it_dret = forats.end();

              for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) { 
              //busquem si existeix algun forat just a l'esquerra i just a la dreta del nou forat que hem creat per fusionar-los.
                  if (it2->filera == u.filera() and it2->pis == u.pis()+1) {
                      if (it2->placa + it2->mida == u.placa()) { //hem trobat un forat a l'esquerra
                          it_esq = it2;
                      }
                      if (it2->placa == u.placa() + mida/10) { //hem trobat un forat a la dreta                      
                          it_dret = it2;
                          break;
                      }
                  }
              }
              
              if (it_esq != forats.end() and it_dret != forats.end()) { 
                  //si existeix un forat a esquerra i dreta els ajuntem tots al de l'esquerra i eliminem el forat de la dreta
                  it_esq->mida += mida/10 + it_dret->mida;
                  forats.erase(it_dret);

              } else if (it_esq != forats.end()) { 
                  //si nomes hi forat a la esquerra augmentem el forat en mida/10. 
                  it_esq->mida += mida/10;
                  
                  
              } else if (it_dret != forats.end()) {
                  //si trobem només un forat a la dreta augmentem la mida i actualitzem la plaça de l'identificador.
                  it_dret->placa = u.placa();
                  it_dret->mida += mida/10;
                  
              } else {
                  //si no trobem cap forat contigu creem un nou forat i l'afegim a la llista.
                  Forat nou = {u.filera(), u.placa(), u.pis() + 1, mida/10};
                  forats.push_back(nou);
              
              }
               
          }
          forats.sort(); //endressem la llista per mantenir-la endressada.
          return u;
      }
  }
  return ubicacio(-1, 0, 0);
}
 
//pre: 'v' te una ubicació dins del magatzem i una mida valida {10, 20, 30}
//post: retira el contenidor ubicact a la ubicació indicada per 'v'.
/*cost:
    FIRST_FIT: linial O(n) on 'n' és el número de contenidors que hi ha estorbant la retirada del contenidor.
    LLIURE: quadratic O(A + 2B) on 'A' és el cost de moure tots els contenidors que estorvan a l'area d'espera (cost quadratic)
            i 'B' és la mida de la llista 'forats'.
*/
void terminal::retirar_de_magatzem(Valor v){
  for(int j=v.p; j < v.p+v.mida/10; ++j){  
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){
     //recorre l'espai sobre el contenidor per retirar els contenidors que inserceptin a l'area d'espera.
     moure_a_area_espera(*magatzem[v.f][j][v.a+1]);

    }
  }
  if(est == estrategia::LLIURE){ //gestió de forats per a estrategia lliure.
    if (v.a + 1 < alt) {
        auto it = forats.begin();
        while (it != forats.end()) {
            //busca a la llista de forats el que está sobre el contenidor retirat i l'elimina.
            if (it->filera == v.f and it->pis == v.a + 1) {
                if(it->placa == v.p and it->mida == v.mida/10){
                  //el forat ocupa just la mida del contenidor i per tant l'eliminem de la llista.
                  forats.erase(it);
                  break;
                }
                else if(it->placa + it->mida > v.p and v.p >= it->placa){
                  //el forat ocupa més que el "terrat" del contenidor.
                  if(it->placa == v.p){
                    //si el forat comença a la mateixa plaça que el contenidor reduim la mida i actualitzem l'identificador del forat.
                    it->placa += v.mida/10;
                    it->mida -= v.mida/10;
                  }
                  else if(it->placa + it->mida == v.p+v.mida/10){
                    //si el forat acaba on acaba el contenidor unicament reduïm la mida del forat.
                    it->mida -= v.mida/10;
                  } else {
                    //si hi ha un furat que conté el contenidor aleshores el dividim en dos forats i treiem la part de
                    nat ini_f = it->placa;
                    nat ini_c = v.p;
                    nat ini_f2 = ini_c + v.mida/10;
                    nat mida_f2 = (ini_f + it->mida) - ini_f2;
                    
                    it->mida = ini_c - ini_f;
                    Forat nou = {v.f, ini_f2, v.a+1, mida_f2};
                    forats.push_back(nou);
                    
                  }
                  break;
                }
                
            }
            ++it;
        }
    }

    auto it_esq = forats.end();
    auto it_dret = forats.end();

    for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) {
        //busquem si existeix algun forat just a l'esquerra i just a la dreta del nou forat que hem de crear per fusionar-los.
        if (it2->filera == v.f and it2->pis == v.a) {
            if (it2->placa + it2->mida == v.p) {
                //forat contigu a l'esquerra
                it_esq = it2;
            }
            if (it2->placa == v.p + v.mida/10) {
                //forat contigu a la dreta
                it_dret = it2;
                break;
            }
        }
    }

    if (it_esq != forats.end() and it_dret != forats.end()) {
        //si el contenidor està enmig de dos forats sumem la mida de tots al forat de l'esquerra i eliminem el forat de la dreta.
        it_esq->mida += v.mida/10 + it_dret->mida;
        forats.erase(it_dret);

    } else if (it_esq != forats.end()) {
        //si només hi ha un forat a l'esquerra aleshores afegim a la seva mida la mida del contenidor.
        it_esq->mida += v.mida/10;
        
    } else if (it_dret != forats.end()) {
        //si només existeix forat a la dreta sumem les mides i actualitzem la plaça de l'identificador com el de més a l'esquerra.
        it_dret->placa = v.p;
        it_dret->mida += v.mida/10;
        
    } else {
        //si no hi han forats contigus creem un de nou i l'afegim a la llista.
        Forat nou = {v.f, v.p, v.a, v.mida / 10};
        forats.push_back(nou);

    }
    forats.sort();
  } 
  
  //eliminem el contenidor del magatzem.
  delete magatzem[v.f][v.p][v.a];
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  ++ops_gru;
}

//pre: 'c' es un contenidor del magatzem
//post: mou el contenidor c i tots els que son per sobre d'ell evitant la seva retirada a l'area d'espera.
/* cost:
   FIRST_FIT: linial O(n) on 'n' és el número de contenidors que hi ha estorbant la retirada del contenidor.
   LLIURE: quadratica O(n*(a+2b)) on 'n' és el número de contenidors que hi ha estorbant la retirada del contenidor,
           'a' és la mida de l'area d'espera i 'b' és la mida de la llista de forats.
*/
void terminal::moure_a_area_espera(const contenidor& c){
  string m = c.matricula();
  Valor v = cat[m];
  for(int j=v.p; j < v.p+c.longitud()/10; ++j){ 
    //per cada plaça que ocupa el contenidor 'c', si hi ha un contenidor torna a trucar la funció per aquest contenidor.
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){ 
      moure_a_area_espera(*magatzem[v.f][j][v.a+1]);
    }
  }
  if(est == estrategia::LLIURE){
    auto it = area_esp.begin();
    while(it != area_esp.end() and c.longitud() < it->longitud()) ++it;
    
    area_esp.insert(it, c); //inserim el contenidor a la posició que li pertoca.
    
    if (v.a + 1 < alt) { //eliminem el forat de sobre del contenidor ja que deixa d'estar disponible.
        auto it = forats.begin();
        while (it != forats.end()) {
            if (it->filera == v.f and it->pis == v.a + 1) {
                if(it->placa == v.p and it->mida == v.mida/10){ 
                  //si el forat és de la mateixa mida que el contenidor eliminem el forat.
                  forats.erase(it);
                  break;
                }
                else if(it->placa + it->mida > v.p and v.p >= it->placa){
                  //si el forat és més gran que el contenidor i conté l'espai sobre el contenidor.
                  if(it->placa == v.p){
                    //si el forat comença a la plaça del contenidor aleshores reduïm la mida del forat i movem el seu identificador.
                    it->placa += v.mida/10;
                    it->mida -= v.mida/10;
                  }
                  else if(it->placa + it->mida >= v.p+v.mida/10){
                    //si el forat acaba al final del contenidor només disminuïm la mida del forat.
                    it->mida -= v.mida/10;
                  } else {
                    //dividim el forat en dos, el de l'esquerra del contenidor i el de la dreta.
                    nat ini_f = it->placa;
                    nat ini_c = v.p;
                    nat ini_f2 = ini_c + v.mida/10;
                    nat mida_f2 = (ini_f + it->mida) - ini_f2;
                    
                    it->mida = ini_c - ini_f;
                    Forat nou = {v.f, ini_f2, v.a+1, mida_f2};
                    forats.push_back(nou);
                    forats.sort();
                  }
                  break;
                }
                
            }
            ++it;
        }
    }

    
    auto it_dret = forats.end();
    auto it_esq = forats.end();
    
    for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) {
        //busquem si existeix algun forat just a l'esquerra i just a la dreta del nou forat que hem de crear per fusionar-los.
        if (it2->filera == v.f and it2->pis == v.a) {
            if (it2->placa + it2->mida == v.p) {
                //hi ha un forat a l'esquerra.
                it_esq = it2;
            }
            if (it2->placa == v.p + v.mida/10) {
                //hi ha un forat a la dreta.
                it_dret = it2;
                break;
            }
        }
    }
    
    if (it_esq != forats.end() and it_dret != forats.end()) {
      //existeix un forat tant a la dreta com a l'esquerra i per tant els fusionem amb el nou i eliminem el de la dreta
      it_esq->mida += v.mida/10 + it_dret->mida;
      forats.erase(it_dret); 
      
    } else if(it_esq != forats.end()) {
      //només forat esquerra, actualitzem mida.
      it_esq->mida += v.mida/10;
      
    } else if(it_dret != forats.end()) {
      //només forat a dreta, afegim el nou forat i la plaça passa a ser el de mes a l'esquerra.
      it_dret->placa = v.p;
      it_dret->mida += v.mida/10;
      
    } else {
      //si no hi ha forat el creem i l'inserim a la llista.
      Forat nou = {v.f, v.p, v.a, v.mida/10};
      forats.push_back(nou);
      
    }  
    forats.sort();
    
  } else if(est == estrategia::FIRST_FIT) area_esp.push_front(c); //si l'estrategia és FIRST_FIT només l'afegim al final de la llista.
  
  Valor val(ubicacio(-1, 0, 0), c.longitud());
  cat.assig(c.matricula(), val); //actualitzem la posició del contenidor dins el catàleg com a l'area d'espera.
  
  //l'eliminem del magatzem.
  delete magatzem[v.f][v.p][v.a];
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  
  ++ops_gru; 
}

//pre: cert
//post: recorre l'area d'espera inserint contenidors al magatzem i començant des del principi fins que no aconsegueix inserir cap.
/*cost: cubic O(N(N-1)*M) on 'N' és la mida de l'area d'espera  i 'M' és el cost d'inserció (linial en cas de estratègia LLIURE i 
        cubic en cas de FIRST_FIT.
*/
void terminal::reinserir_a_magatzem(){
  bool inserit = true;
  while(inserit){ //bucle per torna a començar a inserir en cas que a l'iteració anterior haguem aconseguit inserir.
    inserit = false;
    for(auto it=area_esp.begin(); it != area_esp.end(); ++it){ //recorrem l'area d'espera intentant inserir al magatzem.
      ubicacio u(-1,-1,-1);
      if(est == estrategia::FIRST_FIT) u = inserir_firstFit(it->longitud());
      else if(est == estrategia::LLIURE) u = inserir_lliure(it->longitud());
      
      if(u.filera() > -1 and u.placa() > -1 and u.pis() > -1){
        //en cas que es pot inserir
        contenidor *cont = new contenidor(*it);
        //inserim el contenidor.
        for(int j=u.placa(); j < u.placa() + it->longitud()/10; ++j) magatzem[u.filera()][j][u.pis()] = cont;
        Valor v(ubicacio(u.filera(), u.placa(), u.pis()), cont->longitud());
        cat.assig(cont->matricula(),v); //actualitzem la seva ubicació.
        auto it_aux = it;
        --it;
        area_esp.erase(it_aux); //eliminem el contenidor de l'area d'espera.
        ++ops_gru;
        inserit = true; 
      } else { 
        int m = it->longitud();
        //Si no hem pogut inserir un contenidor de mida 'm', no podrem inserir cap altre que sigui de la mateixa mida.
        while(it != area_esp.end() and it->longitud() == m) ++it;
         --it;
      }
    }
  }
}
