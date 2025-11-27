#include "contenidor.hpp"

contenidor::contenidor(const string &m, nat l){ 
  if(m.length() == 0) throw error(MatriculaIncorrecta);
  for(char c:m) if((c < 'A' or c > 'Z') and (c < '0' or c > '9')) throw error(MatriculaIncorrecta);
  if(l != 10 and l != 20 and l != 30) throw error(LongitudIncorrecta);
  mat = m;
  mida = l;
}

contenidor::contenidor(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
}

contenidor& contenidor::operator=(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
  
  return *this;
}
contenidor::~contenidor() noexcept{}



nat contenidor::longitud() const noexcept{
  return mida; 
}

string contenidor::matricula() const noexcept{
  return mat;
}
   
   
   
bool contenidor::operator==(const contenidor &c) const noexcept{
  return mida == c.mida and mat == c.mat;
}

bool contenidor::operator!=(const contenidor &c) const noexcept{
  return mida != c.mida or mat != c.mat;
}

bool contenidor::operator<(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida < c.mida)) return true;
  else return false;
}

bool contenidor::operator<=(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida <= c.mida)) return true;
  else return false;
}

bool contenidor::operator>(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida > c.mida)) return true;
  else return false;
}

bool contenidor::operator>=(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida >= c.mida)) return true;
  else return false;
}
