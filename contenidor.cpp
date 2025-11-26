#include "contenidor.hpp"

Contenidor::contenidor(const string &m, nat l){
  if(m.lenght() == 0) throw error(MatriculaIncorrecta);
  for(char c:m) if((c < 'A' or c > 'Z') or (c < '0' or c > '9')) throw error(MatriculaIncorrecta);
  if(l != 10 and l != 20 and l != 30) throw error(LongitudIncorrecta);
  mat = m;
  mida = l;
}

Contenidor::contenidor(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
}

contenidor& Contenidor::operator=(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
  
  return *this;
}
Contenidor::~contenidor() noexcept{}



nat Contenidor::longitud() const noexcept{
  return mida; 
}

string Contenidor::matricula() const noexcept{
  return mat;
}
   
   
   
bool Contenidor::operator==(const contenidor &c) const noexcept{
  return mida == c.mida and mat == c.mat;
}

bool Contenidor::operator!=(const contenidor &c) const noexcept{
  return mida != c.mida or mat != c.mat;
}

bool Contenidor::operator<(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida < c.mida)) return true;
  else return false;
}

bool Contenidor::operator<=(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida <= c.mida)) return true;
  else return false;
}

bool Contenidor::operator>(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida > c.mida)) return true;
  else return false;
}

bool Contenidor::operator>=(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida >= c.mida)) return true;
  else return false;
}
