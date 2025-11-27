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
      for(int i=ubi.placa(); i < ubi.placa() + c.longitud()/10; ++ i) magatzem[ubi.filera()][i][ubi.pis()] = cont;
      ++ops_gru;
    } else if(ubi.filera() == -1 and ubi.placa() == 0 and ubi.pis() == 0){
      area_esp.push_back(c);
    }
    reinserir_a_magatzem();
  } 
}


void terminal::retira_contenidor(const string &m){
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
    retirar_de_magatzem(v);/*for(int i=v.p; i < v.p+v.mida/10; ++i) delete magatzem[v.f][v.p][v.a];*/
    reinserir_a_magatzem();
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
        if(magatzem[i][l][j] == nullptr){
          if(j == 0) ++cont;
          else if(magatzem[i][l][j-1] != nullptr) ++cont;
        } else {
          if(cont == 1) ++frag;
          cont = 0;
        }
      }
    }
  }
  return frag;
}

nat terminal::ops_grua() const noexcept{
  return ops_gru;
}

void terminal::area_espera(list<string> &l) const noexcept{}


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

static constexpr int NumFileresIncorr = 40;
static constexpr int NumPlacesIncorr  = 41;
static constexpr int AlcadaMaxIncorr  = 42;
static constexpr int EstrategiaIncorr = 43;
static constexpr int MatriculaDuplicada  = 44;
static constexpr int MatriculaInexistent = 45;
static constexpr int UbicacioNoMagatzem  = 46;

ubicacio terminal::inserir_firstFit(nat mida){
  nat cont = 0, aux = 1;
  for(unsigned int i=0; i < fils; ++i){
    for(unsigned int l=0; l < alt; ++l){
      for(unsigned int j=0; j < plac; ++j){
        if(magatzem[i][j][l] == nullptr and (l == 0 or magatzem[i][l-1][j] != nullptr)){
          ++cont;
          if(cont == mida/10) return ubicacio(i, j-(aux-1),l);
          ++aux;
        } 
        else if(l == alt or magatzem[i][j][l] == nullptr){
          j -= aux;
          ++j;
          l = 0;
          aux = 0;
        } 
        else if(aux == mida/10){
          j -= aux;
          ++l;
          aux = 0;
        } else{
          ++aux;  
          cont = 0;
        }
      }
    }
  }
  return ubicacio(-1, 0, 0);
}


void terminal::retirar_de_magatzem(Valor v){
  for(int j=v.p; j < v.p+v.mida/10; ++j){
    if(magatzem[v.f][v.p][v.a+1] != nullptr){
      moure_a_area_espera(*magatzem[v.f][v.p][v.a+1]);
      Valor val(ubicacio(-1, 0, 0), magatzem[v.f][v.p][v.a+1]->longitud());
      cat.assig(magatzem[v.f][v.p][v.a+1]->matricula(), val);
      delete magatzem[v.f][v.p][v.a+1];
    }
  }
  cat.elimina(magatzem[v.f][v.p][v.a]->matricula());
  delete magatzem[v.f][v.p][v.a];
  ++ops_gru;
}

void terminal::moure_a_area_espera(const contenidor& c){
  area_esp.push_back(c);
  ++ops_gru;
}

void terminal::reinserir_a_magatzem(){
  for(auto it=area_esp.end(); it != area_esp.begin(); --it){
    ubicacio u = inserir_firstFit(it->longitud());
    if(u.filera() > -1 and u.placa() > -1 and u.pis() > -1){
      contenidor *cont = new contenidor(*it);
      for(int i=u.placa(); i < u.placa() + it->longitud()/10; ++ i) magatzem[u.filera()][i][u.pis()] = cont;
      ++ops_gru;
      area_esp.erase(it);
    }
  }
}
