#include "terminal.hpp"

terminal::terminal(nat n, nat m, nat h, estrategia st): fils(n), plac(m), alt(h), est(st), ops_gru(0), cat(n * m * h + 10){
  if(n == 0) throw error(NumFileresIncorr);
  if(m == 0) throw error(NumPlacesIncorr);
  if(h == 0 or h > terminal::HMAX) throw error(AlcadaMaxIncorr);
  if(st != estrategia::FIRST_FIT and st != estrategia::LLIURE) throw error(EstrategiaIncorr);
 
  magatzem = new contenidor***[fils];
  for(unsigned int i=0; i < fils; ++i){
    magatzem[i] = new contenidor**[plac];
    for(unsigned int j=0; j < plac; ++j){
      magatzem[i][j] = new contenidor*[alt];
      for(unsigned int l=0; l < alt; ++l){
        magatzem[i][j][l] = nullptr;
      }
    }
  }
}

terminal::terminal(const terminal& b): fils(b.fils), plac(b.plac), alt(b.alt), est(b.est), ops_gru(b.ops_gru), cat(b.cat), area_esp(b.area_esp){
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

terminal& terminal::operator=(const terminal& b){
   if(this != &b){
    for(unsigned int i=0; i < fils; ++i){
      for(unsigned int j=0; j < plac; ++j){
        for(unsigned int l=0; l < alt; ++l){
          delete magatzem[i][j][l];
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

terminal::~terminal() noexcept{
  for(unsigned int i=0; i < fils; ++i){
    for(unsigned int j=0; j < plac; ++j){
      for(unsigned int l=0; l < alt; ++l){
        delete magatzem[i][j][l];
      }
      delete[] magatzem[i][j];
    }
    delete[] magatzem[i];
  }
  delete[] magatzem;
}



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
      std::cout << c.matricula() << " inserit a area d'espera\n";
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
      while(it != area_esp.end() and c.longitud() < it->longitud()){
        ++it;
      }
      area_esp.insert(it, c);
      std::cout << c.matricula() << " inserit a area d'espera\n";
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
      if(est == estrategia::FIRST_FIT) retirar_de_magatzem(v,false);
      else if(est == estrategia::LLIURE) retirar_de_magatzem(v,true);
      reinserir_a_magatzem();
    }
  }
}


ubicacio terminal::on(const string &m) const noexcept{
  return ubicacio(cat[m].f, cat[m].p, cat[m].a);
}

nat terminal::longitud(const string &m) const{
  return cat[m].mida;
}


void terminal::contenidor_ocupa(const ubicacio &u, string &m) const{
  if(u.filera() < 0 or u.placa() < 0 or u.pis() < 0) throw error(UbicacioNoMagatzem);
  contenidor* cont = magatzem[u.filera()][u.placa()][u.pis()];
  if(cont == nullptr) m = "";
  else m = cont->matricula();
}

nat terminal::fragmentacio() const noexcept{
  nat frag = 0;
  nat cont = 0;
  for(unsigned int i=0; i < fils; ++i){
    for(unsigned int j=0; j < plac; ++j){
      for(unsigned int l=0; l < alt; ++l){
        if(magatzem[i][j][l] == nullptr){
          if(l == 0 or magatzem[i][j][l-1] != nullptr){
            if(j == 0){
              if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)) ++frag;
            }else if(j == plac-1){
              if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
            } else {
              if(magatzem[i][j+1][l] != nullptr or (magatzem[i][j+1][l] == nullptr and l > 0 and magatzem[i][j+1][l-1] == nullptr)){
                if(magatzem[i][j-1][l] != nullptr or (magatzem[i][j-1][l] == nullptr and l > 0 and magatzem[i][j-1][l-1] == nullptr)) ++frag;
              }
            }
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


nat terminal::num_fileres() const noexcept{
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
/*
static constexpr int NumFileresIncorr = 40;
static constexpr int NumPlacesIncorr  = 41;
static constexpr int AlcadaMaxIncorr  = 42;
static constexpr int EstrategiaIncorr = 43;
static constexpr int MatriculaDuplicada  = 44;
static constexpr int MatriculaInexistent = 45;
static constexpr int UbicacioNoMagatzem  = 46;*/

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
  nat cont = 0;
  nat bestm = 0;
  ubicacio u(-1, 0, 0);
  bool sortir = false;
  for(unsigned int i=0; !sortir and i < fils; ++i){
    for(unsigned int j=0; !sortir and j < plac; ++j){
      for(unsigned int l=0; !sortir and l < alt; ++l){
        while(j+cont < plac and magatzem[i][j+cont][l] == nullptr){
          if(l == 0 or magatzem[i][j+cont][l-1] != nullptr) ++cont; 
          else break;
        }
        while(j-cont <= 0 and magatzem[i][j-cont][l] == nullptr){
          if(l == 0 or magatzem[i][j-cont][l-1] != nullptr) ++cont; 
          else break;
        }
        if(bestm == 0 or (cont >= mida/10 and (cont < bestm or (cont == bestm and u > ubicacio(i,j,l))))){
          u = ubicacio(i, j, l);
          bestm = cont;
        }
        cont = 0;
        if(magatzem[i][j][l] == nullptr){
          l = -1;
          if(j < plac-1) ++j;
          else{
            j = 0;
            if(i < fils-1) ++i;
            else sortir = true;
          }
        }
      }
    }
  }
  return u;
}
 

void terminal::retirar_de_magatzem(Valor v, bool lliure){
  for(int j=v.p; j < v.p+v.mida/10; ++j){  
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){
     moure_a_area_espera(*magatzem[v.f][j][v.a+1], lliure);
    }
  }
  cat.elimina(magatzem[v.f][v.p][v.a]->matricula());
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  delete magatzem[v.f][v.p][v.a];
  ++ops_gru;
}



void terminal::moure_a_area_espera(const contenidor& c, bool lliure){
  Valor v = cat[c.matricula()];
  for(int j=v.p; j < v.p+c.longitud()/10; ++j){
    if(v.a < alt-1 and magatzem[v.f][j][v.a+1] != nullptr){ 
      moure_a_area_espera(*magatzem[v.f][j][v.a+1], lliure);
    }
  }
  if(lliure){
    auto it = area_esp.begin();
    while(it != area_esp.end() and c.longitud() < it->longitud()){
      ++it;
    }
    area_esp.insert(it, c);
  } else area_esp.push_back(c);std::cout << magatzem[v.f][v.p][v.a]->matricula() << "aqui\n";
  Valor val(ubicacio(-1, 0, 0), magatzem[v.f][v.p][v.a]->longitud());std::cout << magatzem[v.f][v.p][v.a]->matricula() << "antes\n";
  cat.assig(magatzem[v.f][v.p][v.a]->matricula(), val);
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    magatzem[v.f][j][v.a] = nullptr;
  }
  delete magatzem[v.f][v.p][v.a];
  ++ops_gru;
}


void terminal::reinserir_a_magatzem(){
  auto it=area_esp.end();
  --it;
  auto aux = area_esp.begin();
  --aux;
  while(it != aux){ 
    ubicacio u = inserir_firstFit(it->longitud());
    if(u.filera() > -1 and u.placa() > -1 and u.pis() > -1){
      contenidor *cont = new contenidor(*it);
      for(int j=u.placa(); j < u.placa() + it->longitud()/10; ++j) magatzem[u.filera()][j][u.pis()] = cont;
      Valor v(ubicacio(u.filera(), u.placa(), u.pis()), cont->longitud());
      cat.assig(cont->matricula(),v);
      auto it_aux = it;
      --it;
      area_esp.erase(it_aux);
      ++ops_gru;
    } else --it;
  }
}
