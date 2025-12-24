
//pre: Valor ha de tenir mètodes de comparació i d'assignació
//post: es crea un catàleg amb un nombre d’elements igual a 'numelems' i s’inicialitzen tots els elements del catàleg com a nuls
//cost: lineal O(numelems), ja que es recorren tots els elements per inicialitzar-los
template <typename Valor>
cataleg<Valor>::cataleg(nat numelems){
    cat = new node* [numelems];
    mida_taula = numelems;
    
    for(int i=0; i < mida_taula; ++i){
        cat[i] = nullptr;
    }
}

//pre: cert
//post: es crea un catàleg amb els mateixos elements que el catàleg 'c'
//cost: lineal O(n) on 'n' és la mida de la taula 
template <typename Valor>
cataleg<Valor>::cataleg(const cataleg& c){
    cat = new node* [c.mida_taula];
    mida_taula = c.mida_taula;
    ocupats = c.ocupats;
    
    for(int i=0; i < mida_taula; ++i){
        cat[i] = nullptr;
        node* aux = cat[i];
        node* aux2;
        node* aux_c = c.cat[i];
        if(aux_c != nullptr){
	aux = new node;
	aux->clau = aux_c->clau;
	aux->val = aux_c->val;
	aux_c = aux_c->seg;
	aux->seg = aux_c;
        }
        cat[i] = aux;
        while(aux_c != nullptr){
	aux2 = new node;
	aux2->clau = aux_c->clau;
	aux2->val = aux_c->val;
	aux->seg = aux2;
        }
    }    
}

//pre: cert
//post: es substitueix tot el catàleg actual pel catàleg 'c'
//cost: lineal O(n + m) on 'n' és la mida de la taula actual i 'm' la suma de nodes del catàleg 'c'.
template <typename Valor>
cataleg<Valor>& cataleg<Valor>::operator=(const cataleg& c){
    if (this != &c) {
        for(int i = 0; i < mida_taula; ++i) {
            node* act = cat[i];
            while (act != nullptr) {
                node* aux = act->seg;
                delete act;
                act = aux;
            }
        }
        delete[] cat;

       
        mida_taula = c.mida_taula;
        ocupats = c.ocupats;
        cat = new node*[mida_taula];

        for(int i=0; i < mida_taula; ++i){
	cat[i] = nullptr;
	node* aux = cat[i];
	node* aux2;
	node*aux_c = c.cat[i];
	if(aux_c != nullptr){
	    aux = new node;
	    aux->clau = aux_c->clau;
	    aux->val = aux_c->val;
	    aux_c = aux_c->seg;
	    aux->seg = aux_c;
	}
	cat[i] = aux;
	while(aux_c != nullptr){
	    aux2 = new node;
	    aux2->clau = aux_c->clau;
	    aux2->val = aux_c->val;
	    aux->seg = aux2;
	}
        }    
    }
    return *this;
}

//pre: cert
//post: destrueix tots els elements del catàleg
//cost: lineal O(n) on 'n' és la mida de la taula.
template <typename Valor>
cataleg<Valor>::~cataleg() noexcept{
    for(int i = 0; i < mida_taula; ++i) {
        node* act = cat[i];
        while (act != nullptr) {
	node* aux = act->seg;
	delete act;
	act = aux;
        }
    }
    delete[] cat;
}

//pre: 'k' no és un string buit i 'v' és un tipus amb assignació
//post: si la clau 'k' ja existia al catàleg se n’actualitza el valor; si no, s’hi afegeix un nou element
/*
cost: constant/lineal O(1) en promig 
      o O(m) on 'm' és la longitud de la llista encadenada de la posició hash.
      En el pitjor cas, tots els elements poden estar a la mateixa posició.
*/
template <typename Valor>
void cataleg<Valor>::assig(const string &k, const Valor &v){
    if(k.length() == 0) throw error(ClauStringBuit);
    nat pos = funcio_hash(k);
    node* act = cat[pos];
    node* ant = nullptr;
    node* post = act;
    if(act != nullptr) post = act->seg;
    while(act != nullptr and act->clau < k){ //busca la posició del node
        ant = act;
        act = post;
        if(post != nullptr) post = post->seg;
    }
 
    if(act != nullptr and act->clau == k){ //si l'element existeix al catàleg actualitza el seu valor.
        act->val = v;
    } else {
        if(ant == nullptr){ //la posició de la hash_table esta buida.
	cat[pos] = new node;
	cat[pos]->clau = k;
	cat[pos]->val = v;
	cat[pos]->seg = act;
        } else {  //en cas de que hi hagin elements a la posició.
	node* aux = new node;
	aux->clau = k;
	aux->val = v;
	ant->seg = aux;
	aux->seg = act;
        }
        ++ocupats;
    }
}

//pre: 'k' és una clau no buida i existent al catàleg
//post: s’elimina l’element amb clau 'k' del catàleg
//cost: constant/lineal O(1) en promig o O(m) en cas pitjor on 'm' és la longitud de la llista encadenada de la posició hash.
template <typename Valor>
void cataleg<Valor>::elimina(const string &k){
    if(k.length() == 0) throw error(ClauStringBuit);
    nat pos = funcio_hash(k);
    if(mida_taula == 0) throw error(ClauInexistent);
    node* act = cat[pos];
    node* ant = act;
    node* post = act;
    if(post != nullptr) post = post->seg; 
    while(act != nullptr and act->clau < k){
        ant = act;
        act = post;
        if(post != nullptr) post = post->seg;
    }
    if(act == nullptr or act->clau != k) throw error(ClauInexistent); //en cas que la clau no existeix
    if(ant == act){ //en cas que la clau sigui la primera en la posició de la taula
        cat[pos] = post; 
    }
    else{   //en cas que la clau no sigui la primera a la seva posició de la taula.
        ant->seg = post;
    }    
    delete act;
    --ocupats;
}

//pre: 'k' és una clau no buida
//post: retorna true si existeix un element amb clau igual a 'k' al catàleg i false en cas contrari.
//cost: constant/lineal O(1) en promig o O(m) en cas pitjor on 'm' és la longitud de la llista encadenada de la posició hash.
template <typename Valor>
bool cataleg<Valor>::existeix(const string &k) const noexcept{
    if(k.length() == 0) throw error(ClauStringBuit);
    nat pos = funcio_hash(k);
    if(mida_taula == 0) return false;
    node* aux = cat[pos];
    while(aux != nullptr and aux->clau < k){
        aux = aux->seg;
    }   
    if(aux == nullptr or aux->clau != k) return false;
    return true;
}

//pre: 'k' és una clau no buida i existent al catàleg
//post: es retorna el valor de l’element amb clau igual a 'k'
//cost: lineal O(m) on 'm' és la longitud de la llista encadenada de la posició hash.
template <typename Valor>
Valor cataleg<Valor>::operator[](const string &k) const{
    //PROVA DE DISTRIUBUCIÓ DE LA FUNCIÓ HASH
    if(k == "-1"){ //CAS PARTICULAR PER PROVES DE EFICIENCIA DE LA TAULA DE DISPERCIÓ.
        int n=1;
        node* r = nullptr;
        for(int i=0; i < mida_taula; ++i){
	std::cout << i+1 << "-   ";
	node* a=cat[i];
	while(a != nullptr){
	    std::cout << "(" << n << ") " << a->clau << "    ";
	    r = a;
	    a = a->seg;
	    ++n;
	}
	std::cout << "\n";
        }
        return r->val;
    } else{ //EXECUSIÓ REAL
        if(k.length() == 0) throw error(ClauStringBuit);
        nat pos = funcio_hash(k);
        if(mida_taula == 0) throw error(ClauInexistent);
        node* aux = cat[pos];
        while(aux != nullptr and aux->clau < k){
	aux = aux->seg;
        }
        if(aux == nullptr or aux->clau != k) throw error(ClauInexistent);
        return aux->val;
    }
}

//pre: cert
//post: retorna el nombre d'elements del catàleg
//cost: constant O(1)
template <typename Valor>
nat cataleg<Valor>::quants() const noexcept{
    return ocupats;
}

//pre: cert
//post: donada una clau, calcula la posició de la taula hash que li correspon i la retorna
//cost: lineal O(n), on 'n' és la mida de la clau
template <typename Valor>
nat cataleg<Valor>::funcio_hash(const string& clau) const { 
    nat num = 0;
    for(int i=0; i < clau.length(); ++i){
        num += int(clau[i])*((i+1)*(i+1));
        num = num*3141592653;
    }
    
    num ^= num << 37;
    num *= num >> 17;
    
    if(mida_taula != 0) num = num%mida_taula;
    return num;
}
