#include "terminal.hpp"

//pre: 'n' i 'm' diferents de '0', 'h' diferent de '0' i mes petit que HMAX i st pertany a {FIRST_FIT, LLIURE}
//post: es crea un terminal buit amb mides (n x m x h) amb estrategia st i es recorre tot el terminal per a inicialitzar com a nul.
//cost: exponencial O(n*m*h) recorre tot el terminal per posa a null totes les ubicacions.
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
//cost: exponencial O(n*m*h) on 'n', 'm' i 'h' son les files, places i alçada del terminal 'b'.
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
cost: exponencial O(f*p*a+n*m*h) on 'f', 'p' i 'a' son les files, places i alçada del terminal del paràmetre implicit 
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
//cost: exponencial O(fils*plac*alt) 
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
//cost: 
void terminal::insereix_contenidor(const contenidor &c){
  if(cat.existeix(c.matricula())) throw error(MatriculaDuplicada);
  if(est == estrategia::FIRST_FIT){
    ubicacio ubi = inserir_firstFit(c.longitud());  
    Valor v(ubi,c.longitud());
    cat.assig(c.matricula(), v);
    if(ubi.filera() > -1 and ubi.placa() > -1 and ubi.pis() > -1){
      contenidor *cont = new contenidor(c);
      for(int j=ubi.placa(); j < ubi.placa() + c.longitud()/10; ++j) magatzem[ubi.filera()][j][ubi.pis()] = cont;
      ++ops_gru;
    } else if(ubi.filera() == -1 and ubi.placa() == 0 and ubi.pis() == 0){
      area_esp.push_back(c);
    }
    reinserir_a_magatzem();
  }
  else if(est == estrategia::LLIURE){
    ubicacio ubi = inserir_lliure(c.longitud());  
    Valor v(ubi,c.longitud());
    cat.assig(c.matricula(), v);
    if(ubi.filera() > -1 and ubi.placa() > -1 and ubi.pis() > -1){
      contenidor *cont = new contenidor(c);
      for(int j=ubi.placa(); j < ubi.placa() + c.longitud()/10; ++j) magatzem[ubi.filera()][j][ubi.pis()] = cont;
      ++ops_gru;
    } else if(ubi.filera() == -1 and ubi.placa() == 0 and ubi.pis() == 0){
      auto it = area_esp.begin();
      while(it != area_esp.end() and c.longitud() > it->longitud()){
        ++it;
      }
      area_esp.insert(it, c);
    }
    reinserir_a_magatzem();
  }
}


void terminal::retira_contenidor(const string &m){
  if(!cat.existeix(m)) throw error(MatriculaInexistent); 
  else{
    Valor v = cat[m];
    cat.elimina(m);
    if(v.f == -1){
      for (auto it = area_esp.begin(); it != area_esp.end(); ++it) {
        if (it->matricula() == m) {
          area_esp.erase(it);
          return;
        }
      }
    } else {
      retirar_de_magatzem(v);
      reinserir_a_magatzem();
    }
  }
}


ubicacio terminal::on(const string &m) const noexcept{
  if(cat.existeix(m)){
    Valor v = cat[m];
    return ubicacio(v.f, v.p, v.a);
 } else return ubicacio(-1, -1, -1);
 
}
 
nat terminal::longitud(const string &m) const{
  if(cat.existeix(m)) return cat[m].mida;
  else throw error(MatriculaInexistent);
}


void terminal::contenidor_ocupa(const ubicacio &u, string &m) const{
  if(u.filera() < 0 or u.placa() < 0 or u.pis() < 0) throw error(UbicacioNoMagatzem);
  if(u.filera() >= fils or u.placa() >= plac or u.pis() >= alt) throw error(UbicacioNoMagatzem);
  contenidor* cont = magatzem[u.filera()][u.placa()][u.pis()];
  if(cont == nullptr) m = "";
  else m = cont->matricula();
}

nat terminal::fragmentacio() const noexcept{
  nat frag = 0;
  nat cont = 0;
  for(int i=0; i < fils; ++i){
    for(int j=0; j < plac; ++j){
      for(int l=0; l < alt; ++l){
        if(magatzem[i][j][l] == nullptr){
          if(l == 0 or magatzem[i][j][l-1] != nullptr){
            if(j == 0 and j+1 < plac){
              if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)) ++frag;
            }else if(j-1 >= 0 and j == plac-1){
              if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
            } else if(j+1 < plac and j-1 >= 0){
              if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)){
                if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
              }
            } else if(magatzem[i][j][l] == nullptr or (magatzem[i][j][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] != nullptr)) ++frag;
          } 
        }
      }
    }
  }
  return frag;
}

nat terminal::ops_grua() const noexcept{
  return ops_gru;
}

void terminal::area_espera(list<string> &l) const noexcept{
  l.clear();
  
  for (auto it=area_esp.begin(); it != area_esp.end(); ++it) {
      l.push_back(it->matricula());
  }
  l.sort();
}


nat terminal::num_fileres() const noexcept{ for (auto it = forats.begin(); it != forats.end(); ++it) std::cout << "(" << it->filera << ", " << it->placa << ", " << it->pis << ") -> " << it->mida << "\n";
  return fils;
}

nat terminal::num_places() const noexcept{

  return plac;
}

nat terminal::num_pisos() const noexcept{
  return alt;
}

terminal::estrategia terminal::quina_estrategia() const noexcept{
  return est;
}

ubicacio terminal::inserir_firstFit(nat mida){
  nat cont = 0;
  for(unsigned int i=0; i < fils; ++i){
    for(unsigned int j=0; j < plac; ++j){
      for(unsigned int l=0; l < alt; ++l){
        while(cont < mida/10 and j+cont < plac and magatzem[i][j+cont][l] == nullptr){
          if(l == 0 or magatzem[i][j+cont][l-1] != nullptr) ++cont; 
          else break;
        }
        if(cont == mida/10) return ubicacio(i,j,l);
        cont = 0;
        if(magatzem[i][j][l] == nullptr){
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
  return ubicacio(-1, 0, 0);
} 
 
 
 
ubicacio terminal::inserir_lliure(nat mida){ 

  for (auto it = forats.begin(); it != forats.end(); ++it) {
      if (it->mida >= mida/10) {
          ubicacio u(it->filera, it->placa, it->pis);
          if (it->mida == mida/10){
          forats.erase(it);
          
          } else {
              it->placa += mida/10;
              it->mida -= mida/10;
          }
          if (u.pis() + 1 < alt) {
              Forat nou = {u.filera(), u.placa(), u.pis() + 1, mida/10};
              
              auto it_esq = forats.end();
              auto it_dret = forats.end();

              for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) {
                  if (it2->filera == u.filera() and it2->pis == u.pis()+1) {
                      if (it2->placa + it2->mida == u.placa()) {
                          it_esq = it2;
                      }
                      if (it2->placa == u.placa() + mida/10) {
                          it_dret = it2;
                          break;
                      }
                  }
              }

              if (it_esq != forats.end() and it_dret != forats.end()) {
              
                  it_esq->mida += mida/10 + it_dret->mida;
                  forats.erase(it_dret);

              } else if (it_esq != forats.end()) {
              
                  it_esq->mida += mida/10;
                  
                  
              } else if (it_dret != forats.end()) {
              
                  it_dret->placa = u.placa();
                  it_dret->mida += mida/10;
                  
              } else {
              
                  forats.push_back(nou);
              
              }
              forats.sort();
          }

          return u;
      }
  }
  return ubicacio(-1, 0, 0);
}
 

void terminal::retirar_de_magatzem(Valor v){
  for(int j=v.p; j < v.p+v.mida/10; ++j){  
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){
     
     moure_a_area_espera(*magatzem[v.f][j][v.a+1]);

    }
  }
  if (v.a + 1 < alt) {
      auto it = forats.begin();
      while (it != forats.end()) {
          if (it->filera == v.f and it->pis == v.a + 1) {
              if(it->placa == v.p and it->mida == v.mida/10){
                forats.erase(it);
                break;
              }
              else if(it->placa + it->mida > v.p and v.p >= it->placa){
                if(it->placa == v.p){
                  it->placa += v.mida/10;
                  it->mida -= v.mida/10;
                }
                else if(it->placa + it->mida == v.p+1){
                  it->mida -= v.mida/10;
                } else {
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
    

  Forat nou = {v.f, v.p, v.a, v.mida / 10};

  auto it_esq = forats.end();
  auto it_dret = forats.end();

  for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) {
      if (it2->filera == v.f && it2->pis == v.a) {
          if (it2->placa + it2->mida == v.p) {
              it_esq = it2;
          }
          if (it2->placa == v.p + v.mida/10) {
              it_dret = it2;
              break;
          }
      }
  }

  if (it_esq != forats.end() && it_dret != forats.end()) {
  
      it_esq->mida += v.mida/10 + it_dret->mida;
      forats.erase(it_dret);

  } else if (it_esq != forats.end()) {
  
      it_esq->mida += v.mida/10;
      
  } else if (it_dret != forats.end()) {
  
      it_dret->placa = v.p;
      it_dret->mida += v.mida/10;
      
  } else {
  
      forats.push_back(nou);

  }
  forats.sort();
  delete magatzem[v.f][v.p][v.a];
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  ++ops_gru;
}



void terminal::moure_a_area_espera(const contenidor& c){
  string m = c.matricula();
  Valor v = cat[m];
  for(int j=v.p; j < v.p+c.longitud()/10; ++j){
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){ 
      moure_a_area_espera(*magatzem[v.f][j][v.a+1]);
    }
  }
  if(est == estrategia::LLIURE){
    auto it = area_esp.begin();
    while(it != area_esp.end() and c.longitud() > it->longitud()){
      ++it;
    }
    area_esp.insert(it, c);
    
    if (v.a + 1 < alt) {
        auto it = forats.begin();
        while (it != forats.end()) {
            if (it->filera == v.f and it->pis == v.a + 1) {
                if(it->placa == v.p and it->mida == v.mida/10){
                  forats.erase(it); std::cout << "aqui deberia entrar\n";
                  break;
                }
                else if(it->placa + it->mida > v.p and v.p >= it->placa){
                  if(it->placa == v.p){
                    it->placa += v.mida/10;
                    it->mida -= v.mida/10;
                  }
                  else if(it->placa + it->mida > v.p+1){
                    it->mida -= v.mida/10;
                  } else {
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

    Forat nou = {v.f, v.p, v.a, v.mida/10};
    
    auto it_dret = forats.end();
    auto it_esq = forats.end();
    
    for (auto it2 = forats.begin(); it2 != forats.end(); ++it2) {
        if (it2->filera == v.f && it2->pis == v.a) {
            if (it2->placa + it2->mida == v.p) {
                it_esq = it2;
            }
            if (it2->placa == v.p + v.mida/10) {
                it_dret = it2;
                break;
            }
        }
    }
    
    if (it_esq != forats.end() && it_dret != forats.end()) {
    
      it_esq->mida += v.mida/10 + it_dret->mida;
      forats.erase(it_dret); 
      
    } else if(it_esq != forats.end()) {
    
      it_esq->mida += v.mida/10;
      
    } else if(it_dret != forats.end()) {
    
      it_dret->placa = v.p;
      it_dret->mida += v.mida/10;
      
    } else {
    
      forats.push_back(nou);
      forats.sort();
      
    }
    
  } else if(est == estrategia::FIRST_FIT) area_esp.push_back(c);
  Valor val(ubicacio(-1, 0, 0), c.longitud());
  cat.assig(c.matricula(), val);
  delete magatzem[v.f][v.p][v.a];
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  
  ++ops_gru;
}


void terminal::reinserir_a_magatzem(){
  auto it=area_esp.end();
  --it;
  auto aux = area_esp.begin();
  --aux;
  bool inserit = false;
  nat m_ant = -1;
  while(it != aux){ 
    if(it->longitud() != m_ant){
      ubicacio u(-1,-1,-1);
      if(est == estrategia::FIRST_FIT) u = inserir_firstFit(it->longitud());
      else if(est == estrategia::LLIURE) u = inserir_lliure(it->longitud());
      if(u.filera() > -1 and u.placa() > -1 and u.pis() > -1){
        contenidor *cont = new contenidor(*it);
        for(int j=u.placa(); j < u.placa() + it->longitud()/10; ++j) magatzem[u.filera()][j][u.pis()] = cont;
        Valor v(ubicacio(u.filera(), u.placa(), u.pis()), cont->longitud());
        cat.assig(cont->matricula(),v);
        auto it_aux = it;
        --it;
        area_esp.erase(it_aux);
        ++ops_gru;
        inserit = true;
      } else --it;
      if(inserit){
        reinserir_a_magatzem();
        m_ant = it->longitud();
        it=area_esp.end();
      }
    } else --it;
  }
}
