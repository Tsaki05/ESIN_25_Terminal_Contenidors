#include "ubicacio.hpp"

ubicacio::ubicacio(int i, int j, int k){
  if((i > -1 and j > -1 and k > -1) or (i == -1 and (j == -1 or j == 0) and (k == -1 or k == 0))){ 
    fila = i;
    plasa = j;
    alsada = k;
  } else{
    throw error(UbicacioIncorrecta);
  }
} 

ubicacio::ubicacio(const ubicacio& u){
	fila = u.fila;
	plasa = u.plasa;
	alsada = u.alsada;
}

ubicacio& ubicacio::operator=(const ubicacio& u){
	fila = u.fila;
	plasa = u.plasa;
	alsada = u.alsada;
	return *this;
}

ubicacio::~ubicacio() noexcept{}

int ubicacio::filera() const noexcept{
	return fila;
}

int ubicacio::placa() const noexcept{
	return plasa;
}

int ubicacio::pis() const noexcept{
	return alsada;
}


bool ubicacio::operator==(const ubicacio &u) const noexcept{
	if(alsada != u.alsada or plasa != u.plasa or fila != u.fila) return false;
	else return true;
}

bool ubicacio::operator!=(const ubicacio &u) const noexcept{
	if(alsada != u.alsada or plasa != u.plasa or fila != u.fila) return true;
	else return false;
}

bool ubicacio::operator<(const ubicacio &u) const noexcept{
	if(fila < u.fila) return true;
	else if(fila == u.fila and plasa < u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada < u.alsada)return true;
	else return false;
}

bool ubicacio::operator<=(const ubicacio &u) const noexcept{
	if(fila < u.fila) return true;
	else if(fila == u.fila and plasa < u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada <= u.alsada)return true;
	else return false;
}

bool ubicacio::operator>(const ubicacio &u) const noexcept{
	if(fila > u.fila) return true;
	else if(fila == u.fila and plasa > u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada > u.alsada)return true;
	else return false;
}

bool ubicacio::operator>=(const ubicacio &u) const noexcept{
	if(fila > u.fila) return true;
	else if(fila == u.fila and plasa > u.plasa) return true;
	else if(fila == u.fila and plasa == u.plasa and alsada >= u.alsada)return true;
	else return false;
}



