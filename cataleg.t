cataleg::explicit cataleg(nat numelems){
    cat = new node* [numelems];
    mida_taula = numelems;
    
    for(int i=0; i < mida_taula; ++i){
        cat[i] = nullptr
    }
}

cataleg::cataleg(const cataleg& c){
    cat = new node* [c.mida_taula];
    mida_taula = c.mida_taula;
    ocupats = c.ocupats;
    
    for(int i=0; i < mida_taula; ++i){
        cat[i] = nullptr;
        node* aux = cat[i];
        node* aux2;
        node*aux_c = c[i];
        if(aux_c != nullptr){
	aux = new node;
	aux->clau = aux_c->clau;
	aux->val = aux_c->val;
	aux_c = aux_c->seg;
	aux->seg = aux_c;
        }
        cat[i] = aux;
        while(aux_c != nullptr){
	aux2 = new node
	aux2->clau = aux_c->clau;
	aux2->val = aux_c->val;
	aux->seg = aux2;
        }
    }    
}

cataleg& cataleg::operator=(const cataleg& c){
    if (this != &c) {
        for(int i = 0; i < mida_taula; ++i) {
            node* act = cat[i];
            while (act != nullptr) {
                node* aux = actual->seg;
                delete actual;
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
	node*aux_c = c[i];
	if(aux_c != nullptr){
	    aux = new node;
	    aux->clau = aux_c->clau;
	    aux->val = aux_c->val;
	    aux_c = aux_c->seg;
	    aux->seg = aux_c;
	}
	cat[i] = aux;
	while(aux_c != nullptr){
	    aux2 = new node
	    aux2->clau = aux_c->clau;
	    aux2->val = aux_c->val;
	    aux->seg = aux2;
	}
        }    
    }
    return *this;
}
cataleg::~cataleg() noexcept{
    for(int i = 0; i < mida_taula; ++i) {
        node* act = cat[i];
        while (act != nullptr) {
	node* aux = actual->seg;
	delete actual;
	act = aux;
        }
    }
    delete[] cat;
}

void cataleg::assig(const string &k, const Valor &v);

void cataleg::elimina(const string &k);

bool cataleg::existeix(const string &k) const noexcept;

Valor cataleg::operator[](const string &k) const;

nat cataleg::quants() const noexcept;

static constexpr int ClauStringBuit = 30;
static constexpr int ClauInexistent = 31;
