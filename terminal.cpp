#include "terminal.hpp"

terminal::terminal(nat n, nat m, nat h, estrategia st){
  if(n == 0) throw error(NumFileresIncorr);
  if(m == 0) throw error(NumPlacesIncorr);
  if(h == 0 or h > HMAX) throw error(AlcadaMaxIncorr);
  if(st != estrategia::FIRST_FIT or st != estrategia::LLIURE) throw error(EstrategiaIncorr);
  fils = n;
  plac = m;
  alt = h;
  est = st;
  cat(fils*plac*alt + 10);
  
  ops_gru = 0;
  magatzem = new contenidor[fils];
  for(int i=0; i < fils; ++i){
    magatzem[i] = new contenidor[plac];
    for(int j=0; j < plac; ++j){
      magatzem[i][j] = new contenidor[alt];
      for(int l=0; l < alt; ++l){
        magatzem[i][j][l] = nullptr;
      }
    }
  }
}

terminal::terminal(const terminal& b){
  if(this != &b){
    fils = b.fils;
    plac = b.plac;
    alt = b.alt;
    est = b.est;
    
    ops_gru = b.ops_gru;
    
    cat = b.cat;
    area_espera = b.area_espera
    
    magatzem = new contenidor[fils];
    for(int i=0; i < fils; ++i){
      magatzem[i] = new contenidor[plac];
      for(int j=0; j < plac; ++j){
        magatzem[i][j] = new contenidor[alt];
        for(int l=0; l < alt; ++l){
          if(b.magatzem[i][j][l] == nullptr) magatzem[i][j][l] = nullptr;
          else{
            magatzem[i][j][l] = new contenidor(*b.magatzem[i][j][l]);
          }
        }
      }
    }
  }
}

terminal& terminal::operator=(const terminal& b){
   if(this != &b){
    for(int i=0; i < fils; ++i){
      for(int j=0; j < plac; ++j){
        for(int l=0; l < alt; ++l){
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
    area_espera = b.area_espera
    
    magatzem = new contenidor[fils];
    for(int i=0; i < fils; ++i){
      magatzem[i] = new contenidor[plac];
      for(int j=0; j < plac; ++j){
        magatzem[i][j] = new contenidor[alt];
        for(int l=0; l < alt; ++l){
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
  for(int i=0; i < fils; ++i){
    for(int j=0; j < plac; ++j){
      for(int l=0; l < alt; ++l){
        delete magatzem[i][j][l];
      }
      delete[] magatzem[i][j];
    }
    delete[] magatzem[i];
  }
  delete[] magatzem;
}



void terminal::insereix_contenidor(const contenidor &c){
  if(cat.existeix(c.matricula)) throw error(MatriculaDuplicada);
  if(est == FIRST_FIT){
    ubicacio ubi = inserir_firstFit(c.longitud());
    Valor v(ubi,c.longitud());
    cat.assig(c.matricula(), v);
    
    if(ubi.filera() == -1){
      area_esp.push_back(c);
      ++ops_gru;
    } else {
      magatzem[ubi.filera()][ubi.placa()][ubi.pis()] = new contenidor(c);
      ++ops_gru;
    }
  } 
}


void terminal::retira_contenidor(const string &m){}



ubicacio terminal::on(const string &m) const noexcept{
  return cat[m].ubi();
}

nat terminal::longitud(const string &m) const{
  return cat[m].mida();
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
  for(int i=0; i < fils; ++i){
    for(int j=0; j < plac; ++j){
      for(int l=0; l < alt; ++l){
        if(magatzem[i][l][j] == nullptr){
          if(j == 0) ++cont;
          if(magatzem[i][l][j-1] != nullptr) ++cont;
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
  return ops_grua;
}

void terminal::area_espera(list<string> &l) const noexcept;


nat terminal::num_fileres() const noexcept{
  return fils;
}

nat terminal::num_places() const noexcept{
  return plac;
}

nat terminal::num_pisos() const noexcept{
  return alt;
}

estrategia terminal::quina_estrategia() const noexcept{
  return est;
}

static constexpr int NumFileresIncorr = 40;
static constexpr int NumPlacesIncorr  = 41;
static constexpr int AlcadaMaxIncorr  = 42;
static constexpr int EstrategiaIncorr = 43;
static constexpr int MatriculaDuplicada  = 44;
static constexpr int MatriculaInexistent = 45;
static constexpr int UbicacioNoMagatzem  = 46;

ubicacio terminal::insertar_firstFit(nat mida){
  nat cont = 0, aux = 1;
  for(int i=0; i < fils; ++i){
    for(int l=0; l < alt; ++l){
      for(int j=0; j < plac; ++j){
        if(magatzem[i][j][l] == nullptr and (l == 0 or magatzem[i][l-1][j] != nullptr)){
          ++cont;
          if(cont == mida/10) return ubicacio(i, j-mida/10,l);
          ++aux;
        } 
        else if(l == alt or magatzem[i][j][l] == nullptr){
          j -= aux;
          ++j;
          l = 0;
          aux = 0;
        } 
        else if(aux = mida/10){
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
