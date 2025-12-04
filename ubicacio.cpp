#include "ubicacio.hpp"

//pre: 'i', 'j' i 'k' són enters positius, o bé la terna (-1, -1, -1) o (-1, 0, 0).
//post: es crea una ubicació amb els paràmetres 'i', 'j' i 'k'.
//cost: constant O(1)
ubicacio::ubicacio(int i, int j, int k){
  if((i > -1 and j > -1 and k > -1) or (i == -1 and (j == -1 or j == 0) and (k == -1 or k == 0))){ 
    fila = i;
    plasa = j;
    alsada = k;
  } else{
    throw error(UbicacioIncorrecta);
  }
} 

//pre: cert
//post: es crea una ubicació amb els paràmetres iguals als de la ubicació donada 'u'.
//cost: constant O(1)
ubicacio::ubicacio(const ubicacio& u){
	fila = u.fila;
	plasa = u.plasa;
	alsada = u.alsada;
}

//pre: cert
//post: es substitueixen els atributs del paràmetre implícit pels de la ubicació 'u'.
//cost: constant O(1)
ubicacio& ubicacio::operator=(const ubicacio& u){
	fila = u.fila;
	plasa = u.plasa;
	alsada = u.alsada;
	return *this;
}

//pre: cert
//post: es destrueix l'objecte.
//cost: constant O(1)
ubicacio::~ubicacio() noexcept{}

//pre: cert
//post: retorna la filera de la ubicació.
//cost: constant O(1)
int ubicacio::filera() const noexcept{
	return fila;
}

//pre: cert
//post: retorna la plaça de la ubicació.
//cost: constant O(1)
int ubicacio::placa() const noexcept{
	return plasa;
}

//pre: cert
//post: retorna el pis de la ubicació.
//cost: constant O(1)
int ubicacio::pis() const noexcept{
	return alsada;
}

//pre: cert
/* 
post: retorna true si tant la fila, com la plaça i el pis del paràmetre implícit 
      són iguals als de la ubicació 'u', i false en cas contrari.
*/
//cost: constant O(1)

bool ubicacio::operator==(const ubicacio &u) const noexcept{
	if(alsada != u.alsada or plasa != u.plasa or fila != u.fila) return false;
	else return true;
}

//pre: cert
/*
post: retorna false si tant la fila, com la plaça i el pis del paràmetre implícit 
      són iguals als de la ubicació 'u', i true si algun dels tres difereix.
*/
//cost: constant O(1)

bool ubicacio::operator!=(const ubicacio &u) const noexcept{
	if(alsada != u.alsada or plasa != u.plasa or fila != u.fila) return true;
	else return false;
}

//pre: cert
/*
post: retorna true si la fila del paràmetre implícit és menor que la de la ubicació passada,
      o si la fila és la mateixa i la plaça és menor,
      o si fila i plaça són iguals i el pis és menor; retorna false altrament.
*/
//cost: constant O(1)

bool ubicacio::operator<(const ubicacio &u) const noexcept{
	if(fila < u.fila) return true;
	else if(fila == u.fila and plasa < u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada < u.alsada)return true;
	else return false;
}

//pre: cert
/*
post: retorna true si la fila del paràmetre implícit és menor o igual que la de la ubicació passada,
      o si la fila és la mateixa i la plaça és menor o igual,
      o si fila i plaça són iguals i el pis és menor o igual; retorna false altrament.
*/
//cost: constant O(1)

bool ubicacio::operator<=(const ubicacio &u) const noexcept{
	if(fila < u.fila) return true;
	else if(fila == u.fila and plasa < u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada <= u.alsada)return true;
	else return false;
}

//pre: cert
/*
post: retorna true si la fila del paràmetre implícit és major que la de la ubicació passada,
      o si la fila és la mateixa i la plaça és major,
      o si fila i plaça són iguals i el pis és major; retorna false altrament.
*/
//cost: constant O(1)

bool ubicacio::operator>(const ubicacio &u) const noexcept{
	if(fila > u.fila) return true;
	else if(fila == u.fila and plasa > u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada > u.alsada)return true;
	else return false;
}

//pre: cert
/*
post: retorna true si la fila del paràmetre implícit és major o igual que la de la ubicació passada,
      o si la fila és la mateixa i la plaça és major o igual,
      o si fila i plaça són iguals i el pis és major o igual; retorna false altrament.
*/
//cost: constant O(1)

bool ubicacio::operator>=(const ubicacio &u) const noexcept{
	if(fila > u.fila) return true;
	else if(fila == u.fila and plasa > u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada >= u.alsada)return true;
	else return false;
}



