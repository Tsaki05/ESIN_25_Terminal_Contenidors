template <typename Valor>
cataleg<Valor>::cataleg(nat numelems){
    cat = new node* [numelems];
    mida_taula = numelems;
    
    for(int i=0; i < mida_taula; ++i){
        cat[i] = nullptr;
    }
}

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

template <typename Valor>
void cataleg<Valor>::assig(const string &k, const Valor &v){
    if(k.length() == 0) throw error(ClauStringBuit);
    nat pos = funcio_hash(k);
    node* act = cat[pos];
    node* ant = nullptr;
    node* post = act;
    if(act != nullptr) post = act->seg;
    while(act != nullptr and act->clau < k){
        ant = act;
        act = post;
        if(post != nullptr) post = post->seg;
    }
 
    if(act != nullptr and act->clau == k){
        act->val = v;
    } else {
        if(ant == nullptr){
	cat[pos] = new node;
	cat[pos]->clau = k;
	cat[pos]->val = v;
	cat[pos]->seg = act;
        }
        else if(act == nullptr){
	node* aux = new node;
	aux->clau = k;
	aux->val = v;
	aux->seg = nullptr;
	ant->seg = aux;
        } else {  
	node* aux = new node;
	aux->clau = k;
	aux->val = v;
	ant->seg = aux;
	aux->seg = act;
        }
        ++ocupats;
    }
}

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
    if(act == nullptr or act->clau != k) throw error(ClauInexistent);
    if(ant == act){
        cat[pos] = post;
    }
    else{
        ant->seg = post;
    }    
    delete act;
    --ocupats;
}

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

template <typename Valor>
Valor cataleg<Valor>::operator[](const string &k) const{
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

template <typename Valor>
nat cataleg<Valor>::quants() const noexcept{
    return ocupats;
}

template <typename Valor>
nat cataleg<Valor>::funcio_hash(const string& clau) const { 
    nat num = 0;
    for(int i=0; i < clau.length(); ++i){
        num += int(clau[i])*(i+1);
    }
    
    if(mida_taula != 0) num = num%mida_taula;
    return num;
}

