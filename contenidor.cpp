#include "contenidor.hpp"

//pre: 'm' no és un string buit i està format per lletres majúscules o dígits, i 'l' és un dels valors {10, 20, 30}
//post: es crea un contenidor amb els atributs 'm' i 'l'
//cost: lineal O(n), on 'n' és la mida del string 'm'
contenidor::contenidor(const string &m, nat l){ 
  //if(m.length() == 0) throw error(MatriculaIncorrecta);
  for(char c:m) if((c < 'A' or c > 'Z') and (c < '0' or c > '9')) throw error(MatriculaIncorrecta);
  if(l != 10 and l != 20 and l != 30) throw error(LongitudIncorrecta);
  mat = m;
  mida = l;
}

//pre: cert
//post: es crea un contenidor amb els mateixos atributs que el contenidor 'u'
//cost: constant O(1)
contenidor::contenidor(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
}

//pre: cert
//post: es substitueixen tots els atributs del paràmetre implícit pels de 'u' i es retorna el paràmetre implícit
//cost: constant O(1)
contenidor& contenidor::operator=(const contenidor &u){
  this->mat = u.mat;
  this->mida = u.mida;
  
  return *this;
}

//pre: cert
//post: es destrueix l'objecte.
//cost: constant O(1)
contenidor::~contenidor() noexcept{}

//pre: cert
//post: retorna la mida del contenidor
//cost: constant O(1)
nat contenidor::longitud() const noexcept{
  return mida; 
}

//pre: cert
//post: retorna la matricula del contenidor
//cost: constant O(1)
string contenidor::matricula() const noexcept{
  return mat;
}
   
//pre: cert
//post: retorna true si la mida i la matrícula del paràmetre implícit són iguals a les del contenidor passat, i false altrament
//cost: constant O(n)
bool contenidor::operator==(const contenidor &c) const noexcept{
  return mida == c.mida and mat == c.mat;
}

//pre: cert
//post: retorna false si la mida i la matrícula del paràmetre implícit són iguals a les del contenidor passat, i true altrament
//cost: constant O(1)
bool contenidor::operator!=(const contenidor &c) const noexcept{
  return mida != c.mida or mat != c.mat;
}

//pre: cert
/*
post: retorna true si la matrícula del paràmetre implícit és menor (alfabèticament) que la del contenidor passat,
      o bé si les matrícules són iguals i la mida del paràmetre implícit és menor;
      retorna false altrament.
*/
//cost: constant O(1)
bool contenidor::operator<(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida < c.mida)) return true;
  else return false;
}

//pre: cert
/*
post: retorna true si la matrícula del paràmetre implícit és menor o igual (alfabèticament) que la del contenidor passat,
      o bé si les matrícules són iguals i la mida del paràmetre implícit és menor o igual;
      retorna false altrament.
*/
//cost: constant O(1)
bool contenidor::operator<=(const contenidor &c) const noexcept{
  if(mat < c.mat or (mat == c.mat and mida <= c.mida)) return true;
  else return false;
}

//pre: cert
/*
post: retorna true si la matrícula del paràmetre implícit és major (alfabèticament) que la del contenidor passat,
      o bé si les matrícules són iguals i la mida del paràmetre implícit és major;
      retorna false altrament.
*/
//cost: constant O(1)
bool contenidor::operator>(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida > c.mida)) return true;
  else return false;
}

//pre: cert
/*
post: retorna true si la matrícula del paràmetre implícit és major o igual (alfabèticament) que la del contenidor passat,
      o bé si les matrícules són iguals i la mida del paràmetre implícit és major o igual;
      retorna false altrament.
*/
//cost: constant O(1)
bool contenidor::operator>=(const contenidor &c) const noexcept{
  if(mat > c.mat or (mat == c.mat and mida >= c.mida)) return true;
  else return false;
}
