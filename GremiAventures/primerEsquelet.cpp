#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Objecte {
private:
	string nom;
	string tipus;
	int bonusPoder;

public:
	Objecte(string nom, string tipus, int bonusPoder)
		:nom(nom),
		tipus(tipus),
		bonusPoder(bonusPoder) {
	}

	int getBonusPoder() const{
		return bonusPoder;
	}
	string getNom() const {
		return nom;
	}

	string getTipus() const {
		return tipus;
	}

	void mostrar() {
		cout << nom << "(+" << bonusPoder << ")" << endl;
	}
};


class Aventurer {
private:
	string nom;
	int nivell;
	int vida;
	float experiencia;
	vector<Objecte> objectes;
	bool enGrup;
	string nomGrup;

protected:
	int bonusObjectes() {
		int total = 0;
		for (Objectes& o : objectes) {
			if (o.getTipus() != "pocio") {
				total += o.getBonusPoder();
			}
		}
		return total;
	}
	int atributSegonsNivell() {
		return 50 + (nivell - 1) * 10;
	}

public:
	Aventurer(string nom)
		:nom(nom),
		nivell(nivell),
		vida(100),
		experiencia(0),
		enGrup(false),
		nomGrup(""){
	}
	
	virtual ~Aventurer() {
		cout << "Aventurer " << nom << " eliminat" << endl;
	}

	virtual int calcularPoder() = 0;
	virtual string getTipus() = 0;
	virtual string mostrarAtac() = 0;
	
	virtual void mostrarInfo() {
		if (vida < 100) {
			cout << ", vida " << vida << "/100";
		}if (enGrup) {
			cout << ", grup " << nomGrup << ".";
		}
		else {
			cout << ", sense grup.";
		}
	
		int numeroObjectes = 0;
		for (Objectes & 0 : objectes) {
			if (numeroObjectes == 0) {
				cout << "Porta: ";
			}
			else {
				cout << ",";
				o.mostrar();
				numeroObjectes++;
				cout << endl;
			}
		}
		
	}
	virtual void pujarNivell() {
		if (nivell < 6) {
			nivell++;
		}
	}
	
	string getNom() const {
		return nom;
	}

	int getNivell() const {
		return nivell;
	}

	int getVida() const {
		return vida;
	}

	float getExperiencia() const {
		return experiencia;
	}

	bool estaEnGrup() const {
		return enGrup;
	}

	string getNomGrup() const {
		return nomGrup;
	}

	int getNumObjectes(){
		int numeroObjectes = 0;
		for (Objecte & 0 : objectes) {
			if (o.getNom() != "") {
				numeroObjectes++;
			}
		}
		return numeroObjectes;
	}

	void setNom(strin nouNom) {
		nou = nouNom;
	}

	void entrarGrup(string nouGrup) {
		nomGrup = nouGrup;
		enGrup = true;
	}

	void sortirGrup() {
		nomGrup = "";
		enGrup = false;
	}

	bool afegirObjecte(Objecte objecte) {
		if (getNumObjectes() >= 5) {
			retrun false;
		}
		objectes.push_back(objecte);
		return true;
	}

	bool eliminarObjecte(strin nomObjecte) {
		vector<Objecte> queden;
		bool trobat = false;
		for (Objecte& o : objectes) {
			if (!trobat && o.getNom() == nomObjecte) {
				trobat = true;
			}
			else {
				queden.push_back(o);
			}
		}
		objectes = queden;
		return trobat;
	}

	void utilitzarPocio() {
		vector<Objecte> queden;
		int recuperada = 0;
		bool gastada = false;
		for (Objecte& o : objectes) {
			if (!gastada && o.getTipus() == "pocio") {
				int vidaAbans = vida;
				vida += o.getBonusPoder();
				if (vida > 100) {
					vida = 100;
				}
				recuperada = vida - vidaAbans;
				gastada = true;
			}
			else {
				queden.push_back(o);
			}
		}
		objectes = queden;
		return recuperada;
	}

	void guanyarExperiencia(float exp) {
		experiencia += exp;
		bool haPujat = false;
		while (nivell < 6 && experiencia >= nivell *30) {
			experiencia -= nivell *30;
			pujarNivell();
			haPujat = true;
		}
		return haPujat;
	}

	void rebreDany(int dany) {
		vida -= dany;
		if (vida < 0) {
			vida = 0;
		}
	}
};

class Guerrer : public Aventurer {
private:
	int forca;

public:
	Guerrer(string nom, int nivell = 1)
		: Aventurer(nom, nivell),
		forca(atributSegonsNivell()) {
	}

	int calcularPoder() override {
		return forca*2  + bonusObjectes();
	}

	string getTipus() override {
		return "Guerrer";
	}

	string mostrarAtac() override {
		cout<< "Ataca amb la seva forca " << calcularPoder();
	}

	void mostrarInfo() override {
		cout << "Guerrer " << getNom() << "| Nivell: " << getNivell() << " | Forca: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
	}

	void pujarNivell() override{
		Aventurer::pujarNivell();
		forca = atributSegonsNivell(),
	}
};

class Mag : public Aventurer {
private:
	int mana;

public:
	Mag(string nom, int nivell = 1)
		: Aventurer(nom, nivell),
		mana(atributSegonsNivell()) {
	}

	int calcularPoder() override {
		return mana * 2 + bonusObjectes()*2;
	}

	string getTipus() override {
		return "Mag";
	}

	string descripcioAtac() override {
		cout << "Llanca un encanteri " << calcularPoder() << endl;
	}

	void mostrarInfo() override {
		cout << "Mag " << getNom() << "| Nivell: " << getNivell() << " | Mana: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
	}

	void pujarNivell() override {
		Aventurer::pujarNivell();
		mana = atributSegonsNivell(),
	}
};

class Arquer : public Aventurer {
private:
	int precisio;

public:
	Arquer(string nom, int nivell = 1)
		: Aventurer(nom, nivell),
		precisio(atributSegonsNivell()) {
	}

	int calcularPoder() override {
		return precisio * 2 + getNivell() * 5 + bonusObjectes();
	}

	string getTipus() override {
		return "Arquer";
	}

	string descripcioAtac() override {
		cout << "Dispara amb precisio " << calcularPoder() << endl;
	}

	void mostrarInfo() override {
		cout << "Arquer " << getNom() << "| Nivell: " << getNivell() << " | Precisio: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
	}
	void pujarNivell() override {
		Aventurer::pujarNivell();
		precisio = atributSegonsNivell(),
	}

};

void mostrarFitxa(Aventurer& aventurer) {
	aventurer.mostrarInfo();
}

class Missio {
private:
	string nom;
	int dificultat;
	int recompensaOr;
	float recompensaExp;
	string estat;

public:
	Missio(string nom, int dificultat, int recompensaOr, float recompensaExp)
		:nom(nom),
		dificultat(dificultat),
		recompensaOr(recompensaOr),
		recompensaExp(recompensaExp),
		estat("Disponible") {
	}

	string getNom() const {
		return nom;
	}

	int getDificultat() const {
		return dificultat;
	}

	int getRecompensaOr() const {
		return recompensaOr;
	}

	float getRecompensaExp() const {
		return recompensaExp;
	}

	string getEstat() const {
		return estat;
	}

	void setEstat(string nouEstat) {
		estat = nouEstat;
	}

	void completar() {
		estat = "Completada";
		return true;
	}

	bool estaDisponible() {
		return estat == "Disponible";
	}

	void fallar() {
		estat = "Fallida";
	}

	void mostrar() {
		cout << "Nom: " << nom << " | Dificultat: " << dificultat << " | Recompensa: " << recompensaOr << " d'or i " << recompensExp << " XP[" << estat << "]" << endl;
	}
};


class Grup {
private:
	string nom;
	vector<Aventurer> membres;
	Missio* missio;

public:
	Grup(string nom)
		: nom(nom),
		missio(0) {
	}

	string getNom() {
		return nom;
	}

	Missio* getMissio() {
		return missio;
	}

	int getNumMembres() {
		int numMembres = 0;
		for (Aventurer* a : membres) {
			if (a != 0) {
				numMembres++;
			}
		}
		return numMembres;
	}

	bool afegirMembre(Aventurer& aventurer) {
		if (getNumMembres() >= 4) {
			cout << "ERROR: el grup ja te 4 membres (maxim)." << endl;
			return false;
		}
		if (aventurer.estaEnGrup()) {
			cout << "ERROR: " << aventurer.getNom() << " ja pertany al grup '"
				<< aventurer.getNomGrup() << "'." << endl;
			return false;
		}
		if (missio != 0) {
			cout << "ERROR: no es poden canviar els membres d'un grup amb una missio." << endl;
			return false;
		}
		membres.push_back(&aventurer);
		aventurer.entrarGrup(nom);
		return true;
	}

	bool eleminarMembre(string nomAventurer) {
		if (missio != 0) {
			cout << "ERROR: no es poden canviar els membres d'un grup amb una missio." << endl;
			return false;
		}
		vector<Aventurer*> queden;
		bool trobat = false;
		for (Aventurer* a : membres) {
			if (a->getNom() == nomAventurer) {
				a->sortirGrup();
				trobat = true;
			}
			else {
				queden.push_back(a);
			}
		}
		membres = queden;
		if (!trobat) cout << "ERROR: " << nomAventurer << " no es d'aquest grup." << endl;
		return trobat;
	}

	void buidar() {
		for (Aventurer* a: membres) {
			a->sortirGrup();
		}
		vector<Aventurer*> buit;
		membres = buit;
	}

	int calcularPoderTotal() {
		int poderTotal = 0;
		int poderTotal = 0;
		for (Aventurer* p : membres) {
			Aventurer& a = *p;               
			poderTotal += a.calcularPoder(); 
		}
		return poderTotal;
	}

	void mostrarAtacs() {
		for (Aventurer* p : membres) {
			Aventurer& a = *p;
			a.mostrarAtac();
		}
	}

	bool assignarMissio(Missio& novaMissio) {
		if (getNumMembres() == 0) {
			cout << "ERROR: el grup no te membres." << endl;
			return false;
		}
		if (missio != 0) {
			cout << "ERROR: el grup ja te una missio assignada." << endl;
			return false;
		}
		if (!novaMissio.estaDisponible()) {
			cout << "ERROR: la missio no esta disponible." << endl;
			return false;
		}
		missio = &novaMissio;
		novaMissio.setEstat("Assignada");
		return true;
	}

	void alliberarMissio() {
		missio = 0;
	}

	void repartirExperiencia(float exp) {
for (Aventurer* a : membres) {
if (a->guanyarExperiencia(exp)) {
cout << "  " << a->getNom() << " puja a nivell " << a->getNivell() << "!" << endl;
}
}
}

void rebreDany(int dany) {
for (Aventurer* a : membres) {
a->rebreDany(dany);
cout << "  " << a->getNom() << ": " << a->getVida() << "/100" << endl;
}
}

void mostrar() {
	int numMembres = getNumMembres();
	cout << "  " << nom << " (" << numMembres << "/4), ";
	if (missio == 0) {
		cout << "sense missio";
	}
	else {
		cout << "missio " << missio->getNom();
	}

	if (numMembres == 0) {
		cout << ": sense membres." << endl;
		return;
	}
	cout << ": ";
	int i = 0;
	for (Aventurer* a : membres) {
		cout << a->getNom();
		if (i < numMembres - 2) {
			cout << ", ";
		}
		else if (i == numMembres - 2) {
			cout << " i ";
		}
		i++;
	}
	cout << "." << endl;
}
};

class Gremi {
private:
	string nom;
	int orGremi;
	vector<Aventurer> aventurers;
	vector<Grup> grups;
	vector<Missio> missions;

	void eliminarMorts() {
		vector<Aventurer*> vius;
		for (Aventurer* a : aventurers) {
			if (a->getVida() == 0) {
				if (a->estaEnGrup()) {
					Grup* g = buscarGrup(a->getNomGrup());
					if (g != 0) g->eleminarMembre(a->getNom());
				}
				cout << "  " << a->getNom() << " ha mort i deixa el gremi." << endl;
				delete a;
			}
			else {
				vius.push_back(a);
			}
		}
		aventurers = vius;
	}

public:
	Gremi(int orGremi, string nom)
		: nom(nom),
		orGremi(orGremi) {
	}

	~Gremi() {
		for (Aventurer* a : aventurers) {
			delete a;
		}
		for (Grup* g : grups) {
			delete g;
		}
		for (Missio* m : missions) {
			delete m;
		}
	}

	string getNom() {
		return nom;
	}

	void setNom(string nouNom) {
		nom = nouNom;
	}

	int getOr() {
		return orGremi;
	}

	int getNumAventurers() {
		int n = 0;
		for (Aventurer* a : aventurers) {
			if (a != 0) n++;
		}
		return n;
	}

	int getNumGrups() {
		int n = 0;
		for (Grup* g : grups) {
			if (g != 0) n++;
		}
		return n;
	}

	int getNumMissions() {
		int n = 0;
		for (Missio* m : missions) {
			if (m != 0) n++;
		}
		return n;
	}

	bool reclutarAventurer(Aventurer* nou, bool pagar = true) {
		if (buscarAventurer(nou->getNom()) != 0) {
			cout << "ERROR: ja hi ha un aventurer amb aquest nom." << endl;
			delete nou;
			return false;
		}
		if (pagar && orGremi < 50) {
			cout << "ERROR: el gremi no te prou or (calen 50)." << endl;
			delete nou;
			return false;
		}
		if (pagar) orGremi -= 50;
		aventurers.push_back(nou);
		return true;
	}

	void llistarAventurers() {
		if (getNumAventurers() == 0) {
			cout << "El gremi no te aventurers." << endl;
			return;
		}
		for (Aventurer* a : aventurers) {
			mostrarFitxa(*a);
		}
	}

	bool modificarNomAventurer(string nomActual, string nouNom) {
		Aventurer* a = buscarAventurer(nomActual);
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom." << endl;
			return false;
		}
		if (buscarAventurer(nouNom) != 0) {
			cout << "ERROR: ja hi ha un aventurer amb aquest nom." << endl;
			return false;
		}
		a->setNom(nouNom);
		return true;
	}


	Aventurer* buscarAventurer(string nomAventurer) {
		for (Aventurer* a : aventurers) {
			if (a->getNom() == nomAventurer) return a;
		}
		return 0;
	}

	Grup* buscarGrup(string nomGrup) {
		for (int i = 0; i < (int)grups.size(); i++) {
			if (grups[i]->getNom() == nomG) {
				return grups[i];
			}
		}
		return nullptr;
	}

	bool afegirMembre(string nomGrup, string nomAventurer) {
		Grup* g = buscarGrup(nomGrup);
		Aventurer* a = buscarAventurer(nomAventurer);
		if (g == 0) {
			cout << "ERROR: no existeix el grup." << endl;
			return false;
		}
		if (a == 0) {
			cout << "ERROR: no existeix l'aventurer." << endl;
			return false;
		}
		return g->afegirMembre(*a);
	}

	bool treureMembre(string nomGrup, string nomAventurer) {
		Grup* g = buscarGrup(nomGrup);
		if (g == 0) {
			cout << "ERROR: no existeix el grup." << endl;
			return false;
		}
		return g->eleminarMembre(nomAventurer);
	}

	Missio* buscarMissio(string nomMissio) {
		for (Missio* m : missions) {
			if (m->getNom() == nomMissio) return m;
		}
		return 0;
	}

	bool eliminarAventurer(string nomAventurer) {
		Aventurer* a = buscarAventurer(nomAventurer);
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom." << endl;
			return false;
		}
		if (a->estaEnGrup()) {
			Grup* g = buscarGrup(a->getNomGrup());
			if (g != 0 && g->getMissio() != 0) {
				cout << nomAventurer << " esta en un grup que fa una missio. No es pot eliminar." << endl;
				return false;
			}
			if (g != 0) g->eleminarMembre(nomAventurer);
		}

		vector<Aventurer*> queden;
		for (Aventurer* x : aventurers) {
			if (x != a) queden.push_back(x);
		}
		aventurers = queden;
		delete a;

		orGremi += 25;
		cout << nomAventurer << " ha deixat el gremi. Es recuperen 25 d'or." << endl;
		return true;
	}
}

	void mostrarRanquing() {
		if (getNumAventurers() == 0) {
			cout << "El gremi no te aventurers." << endl;
			return;
		}
		vector<Aventurer*> pendents = aventurers;
		int posicio = 1;
		while (posicio <= getNumAventurers()) {
			Aventurer* millor = 0;
			for (Aventurer* a : pendents) {
				if (millor == 0 || a->calcularPoder() > millor->calcularPoder()) millor = a;
			}
			cout << "  " << posicio << ". " << millor->getNom() << " (" << millor->getTipus()
				<< "): " << millor->calcularPoder() << endl;

			vector<Aventurer*> queden;
			for (Aventurer* a : pendents) {
				if (a != millor) queden.push_back(a);
			}
			pendents = queden;
			posicio++;
		}
	}

	bool crearGrup(string nomGrup) {
		if (buscarGrup(nomGrup) != 0) {
			cout << "ERROR: ja hi ha un grup amb aquest nom." << endl;
			return false;
		}
		grups.push_back(new Grup(nomGrup));
		return true;
	}

	Grup* buscarGrup(string nomGrup) {
		for (Grup* g : grups) {
			if (g->getNom() == nomGrup) return g;
		}
		return 0;
	}

	void llistarGrup() {
		if (getNumGrups() == 0) {
			cout << "El gremi no te grups." << endl;
			return;
		}
		for (Grup* g : grups) {
			g->mostrar();
		}
	}

	bool eliminarGrup(string nomGrup) {
		Grup* g = buscarGrup(nomGrup);
		if (g == 0) {
			cout << "ERROR: no existeix el grup." << endl;
			return false;
		}
		if (g->getMissio() != 0) {
			cout << "ERROR: no es pot eliminar un grup amb una missio assignada." << endl;
			return false;
		}
		g->buidar();   

		vector<Grup*> queden;
		for (Grup* x : grups) {
			if (x != g) queden.push_back(x);
		}
		grups = queden;
		delete g;
		return true;
	}
	
	bool crearMissio(string nomMissio, int dificultat, int recompensaOr, float recompensaExp) {
		if (buscarMissio(nomMissio) != 0) {
			cout << "ERROR: ja hi ha una missio amb aquest nom." << endl;
			return false;
		}
		missions.push_back(new Missio(nomMissio, dificultat, recompensaOr, recompensaExp));
		return true;
	}

	void buscarMissionsPerEstat(string estat) {
		bool trobada = false;
		for (Missio* m : missions) {
			if (m->getEstat() == estat) {
				m->mostrar();
				trobada = true;
			}
		}
		if (!trobada) {
			cout << "  Cap missio amb aquest estat." << endl;
		}
	}

	bool assignarMissio(string nomGrup, string nomMissio) {
		Grup* g = buscarGrup(nomGrup);
		Missio* m = buscarMissio(nomMissio);
		if (g == 0) {
			cout << "ERROR: no existeix el grup." << endl;
			return false;
		}
		if (m == 0) {
			cout << "ERROR: no existeix la missio." << endl;
			return false;
		}
		return g->assignarMissio(*m);
	}

	bool eliminarMissio(string nomMissio) {
		Missio* m = buscarMissio(nomMissio);
		if (m == 0) {
			cout << "ERROR: no existeix la missio." << endl;
			return false;
		}
		if (m->getEstat() == "Assignada") {
			cout << "ERROR: la missio s'esta fent i no es pot eliminar." << endl;
			return false;
		}
		vector<Missio*> queden;
		for (Missio* x : missions) {
			if (x != m) queden.push_back(x);
		}
		missions = queden;
		delete m;
		return true;
	}

	bool enviarGruopMissio(Grup& grup) {
		Missio* m = grup.getMissio();
		if (m == 0) {
			cout << "ERROR: el grup no te cap missio assignada." << endl;
			return false;
		}

		cout << endl << grup.getNom() << " parteixen cap a " << m->getNom() << endl;
		cout << "Dificultat de la missio: " << m->getDificultat() << endl << endl;

		grup.mostrarAtacs();
		int poderTotal = grup.calcularPoderTotal();
		cout << "Poder total del grup: " << poderTotal << endl << endl;

		bool exit = poderTotal >= m->getDificultat();
		if (exit) {
			cout << "Missio completada!" << endl;
			m->completar();
			orGremi += m->getRecompensaOr();
			cout << "El gremi guanya " << m->getRecompensaOr()
				<< " d'or (en total en te " << orGremi << ")." << endl;

			float expPerMembre = m->getRecompensaExp() / grup.getNumMembres();
			cout << "Cada membre guanya " << expPerMembre << " XP." << endl;
			grup.repartirExperiencia(expPerMembre);
		}
		else {
			cout << "Missio fallida..." << endl;
			m->fallar();
			cout << "Cada membre perd 20 de vida:" << endl;
			grup.rebreDany(20);
		}

		grup.alliberarMissio();
		eliminarMorts();
		return exit;
	}

	void mostrarEstat() {
		int guerrers = 0, mags = 0, arquers = 0;
		Aventurer* mesPoderos = 0;
		for (Aventurer* a : aventurers) {
			if (a->getTipus() == "Guerrer") guerrers++;
			else if (a->getTipus() == "Mag") mags++;
			else arquers++;

			if (mesPoderos == 0 || a->calcularPoder() > mesPoderos->calcularPoder()) {
				mesPoderos = a;
			}
		}

		int completades = 0, fallides = 0, disponibles = 0, assignades = 0;
		for (Missio* m : missions) {
			if (m->getEstat() == "Completada") completades++;
			else if (m->getEstat() == "Fallida") fallides++;
			else if (m->getEstat() == "Disponible") disponibles++;
			else assignades++;
		}

		cout << "Estat del gremi" << endl;
		cout << "Nom: " << nom << endl;
		cout << "Or: " << orGremi << endl;
		cout << "Aventurers: " << getNumAventurers() << " (" << guerrers << " guerrers, "
			<< mags << " mags i " << arquers << " arquers)" << endl;
		cout << "Grups: " << getNumGrups() << endl;
		cout << "Missions: " << completades << " completades, " << fallides << " fallides, "
			<< assignades << " assignades i " << disponibles << " disponibles" << endl;
		if (mesPoderos != 0) {
			cout << "Aventurer mes poderos: " << mesPoderos->getNom()
				<< " (" << mesPoderos->calcularPoder() << ")" << endl;
		}
	}

	void carregarMissions() {
		crearMissio("CovaDelDrac", 300, 150, 90);
		crearMissio("CastellMaleit", 500, 300, 150);
		crearMissio("BoscFosc", 150, 60, 30);
	}

	void carregarDadesProva() {
		Guerrer* susan = new Guerrer("Susan", 1);
		susan->afegirObjecte(Objecte("Espasa", "arma", 15));
		reclutarAventurer(susan, false);
		reclutarAventurer(new Mag("Jan", 2), false);
		reclutarAventurer(new Arquer("Eric", 1), false);

		crearGrup("prova");
		afegirMembre("prova", "Susan");
		afegirMembre("prova", "Jan");
		afegirMembre("prova", "Eric");
	}
};

class Jugador {
private:
	string nom;

public:
	Jugador(string nom)
		:nom(nom) {
	}

	string getNom() {
		return nom;
	}

	void setNom(string nouNom) {
			nom = nouNom;
	}
};

class Joc { 
private:
	Jugador jugador;
	Gremi gremi;

public:

	string llegirText(string pregunta) {
		string text;
		cout << pregunta;
		getLine(cin, text);
		return text;
	}

	int llegirEnter(string pregunta, int minim, int maxim) {
		while (true) {
			string text = llegirText(pregunta);
			bool esNumero = true;
			int valor = 0;

			if (text == "" || (int)text.size() > 6) {
				esNumero = false;
			}
			for (int i = 0; i < (int)text.size(); i++) {
				if (text[i] >= '0' && text[i] <= '9') {
					valor = valor * 10 + (text[i] - '0');
				}
				else {
					esNumero = false;
				}
			}
			if (esNumero && valor >= minim && valor <= maxim) {
				return valor;
			}
			cout << "Valor no valid. Ha de ser entre " << minim << " i " << maxim << "." << endl;
		}
	}

	bool confirmar(string pregunta) {
		string resposta = llegirText(pregunta + " (s/n) ");
		if (resposta == "s" || resposta "S") {
			return true;
		}
		else {
			return false;
		}
	}

	void menuAventurers() {
		int opcio = -1;
		while (opcio != 0) {
			cout << endl << "Aventurers" << endl;
			cout << "1. Reclutar aventurer" << endl;
			cout << "2. Llistar aventurers " << endl;
			cout << "3. Buscar aventurer " << endl;
			cout << "4. Modificar aventurer " << endl;
			cout << "5. Eliminar aventurer " << endl;
			cout << "6. Ranquing per poder " << endl;
			cout << "0. Tornar " << endl;
			opcio = llegirEnter("Opcio:", 0, 6);
			cout << endl;

			if (opcio == 1) {
				reclutar();
			}
			else if (opcio == 2) {
				gremi.llistarAventurers();
			}
			else if (opcio == 3) {
				gremi.buscarAventurer();
			}
			else if (opcio == 4) {
				gremi.modificarAventurer();
			}
			else if (opcio == 5) {
				gremi.eliminarAventurer(llegirParaula("Nom de l'aventuirer: ");
			}
			else if (opcio == 6) {
				gremi.mostrarRanquing();
			}
			
		}
	}

	void reclutar() {
		cout << "Reclutar aventurer (cost: 50 d'or)" << endl;
		int tipus = llegirEnter("Tipus(1. Guerrer 2. Mag 3. Arquer):"1, 3);
		string nom = llegirParaula("Nom(una paraula)");

		Aventurer* nou = 0;
		if (tipus == 1) { 
			nou = new Guerrer(nom);
		}
		else if (tipus == 2) {
			nou = new Mag(nom);
		}
		string tipusText = nou->getTipus();
		int poder = nou->calcularPoder();
		if (gremi.reclutarAventurer(nou)) {
			cout << nom << " s'ha unit al gremi com a " << tipusText << "! Poder inicial: " << poder << ". Or restant: " << gremi.getOr() << "." << endl;
		}
	}

	void buscarAventurer() {
		string nom = llegirParaula("Nom de l'aventurer: ");
		Aventurer* a = gremi.buscarAventurer(nom);
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom. " << endl;
		}
		else {
			mostrarFitxa(*a);
		}
	}

	void buscarAventurer() {
		string nom = llegirParaula("Nom de l'aventurer: ");
		Aventurer* a = gremi.busacarAventurer(nom);
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquets nom." << endl;
			return;
		}
		string nouNom = llegirParaula("Nou nom (una paraula: )");
		if (gremi.modificarNomAventurer(nom, nouNom)) {
			cout << "Aventurer modificat." << endl;
		}
	}

	void menuObjectes() {
		int opcio = -1;
		while (opcio != 0) {
			cout << endl << "Objectes" << endl;
			cout << "1. Afegir objecte a un aventurer" << endl;
			cout << "2. Treure objecte d'un aventurer" << endl;
			cout << "3. Utilitzar pocio" << endl;
			cout << "0. Tornar" << endl;
			opcio = llegirEnter("Opcio: ", 0, 3);
			cout << endl

			if (opcio == 1) {
				afegirObjecte();
			}
			else if (opcio == 2) {
				treureObjecte();
			}else if (opcio == 3) {
				utilitzarPocio();
			}
		}
	}

	void afegirObjecte() {
		Aventurer* a = gremi.buscarAventurer(llegirParaula("Aventurer: "));
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom." << endl;
			return;
		}
		if (a->getNumObjectes() >= 5) {
			cout << a->getNom() << "ja porta 5 objectes (maxim)." << endl;
			return;
		}
		string nomObjecte = llegirParaula("Nom de l'objecte (una paraula): ");
		int tipus = llegirEnter("Tipus (1. Arma 2. Pocio 3. Amulet): ", 1, 3);
		string tipusText = "arma";
		int bonus;
		if (tipus == 2) {
			tipusText = "pocio";
			bonus = llegirEnter("Vida que recupera(1-50): ", 1, 50);
		}
		else {
			if (tipus == 3) {
				tipusText = "amulet";
				bonus = llegirEnter("Bonus de poder (0-50): ", 0, 50);
			}
		}
		a->afegirObjecte(Objecte(nomObjecte, tipusText, bonus));
		cout << a->getNom() << " s'ha equipat" << nomObjecte << "(+" << bonus << "). Nou poder de " << a->getNom() << ": " << a->calcularPoder() << "." << endl;
	}

	void treureObjete() {
		Aventurer* a = gremi.buscarAventurer(llegirParaula("Aventurer: "));
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom." << endl;
			return;
		}
		if (a->eliminarObjecte(llegirParaula("Nom de l'objecte: "))) {
			cout << "Objecte retirat." << endl;
		}
		else {
			cout << "ERROR:" << a->getNom() << " no porta aquest objecte." << endl;
		}
	}

	void utilitzarPocio() {
		Aventurer* a = gremi.buscarAventurer(llegirParaula("Aventurer: "));
		if (a == 0) {
			cout << "No hi ha cap aventurer amb aquest nom." << endl;
			return;
		}
		if (a->getVida() == 100) {
			cout << a->getNom() << "ja te la vida al maxim. No cal gastar la pocio." << endl;
			return;
		}
		int recuperada = a->utilitzarPocio();
		if (recuperada == 0) {
			cout << "ERROR: " << a->getNom() << " no porta cap pocio." << endl;
		}
		else {
			cout << a->getNom() << " recupera" << recuperada << " de vida (" << a->getVida() << "/100)." << endl;
		}
	}

	void menuGrups() {
		int opcio = -1;
		while (opcio != 0) {
			cout << endl << "Grups" << endl;
			cout << "1. Crear grup" << endl;
			cout << "2. Afegir membre" << endl;
			cout << "3. Treure membre" << endl;
			cout << "4. Llistar grups" << endl;
			cout << "5. Eliminar grup" << endl;
			cout << "0. Tornar" << endl;
			opcio = llegirEnter("Opcio: ", 0, 5);
			cout << endl;

			if (opcio == 1) {
				string nom = llegirParaula("Nom del nou grup(una paraula): ");
				if (gremi.crearGremi(nom)) {
					cout << "Grup " << nom << " creat (0/4 membres)." << endl;
				}
			}
			else if (opcio == 2) {
				string nomGrup = llegirParaula("Grup: ");
				string nomAventurer = llegirParaula("Aventurer a treure: ");
				if (gremi.treureMembre(nomGrup, nomAventurer)) {
					cout << nomAventurer << " ha deixat el grup" << nomGrup << "." << endl;
				}
			}
			else if (opcio == 4) {
				gremi.llistarGrup();
			}
			else if (opcio == 5) {
				if (gremi.eliminarGrup(llegirParaula("Grup a eliminar: "))) {
					cout << "Grup eliminat. Els seus aventurers continuen al gremi." << endl;
				}
			}
		}
	}

	void menuMissions() {
		int opcio = -1;
		while (opcio != 0) {
			cout << endl << "Missions" << endl;
			cout << "1. Crear missio" << endl;
			cout << "2. Buscar missions" << endl;
			cout << "3. Assignar missio a un grup" << endl;
			cout << "4. Enviar grup a missio" << endl;
			cout << "5. Eliminar missio" << endl;
			cout << "0. Tornar" << endl;
			opcio = llegirEnter("Opcio: ", 0, 5);
			cout << endl;

			if (opcio == 1) crearMissio();
			else if (opcio == 2) buscarMissions();
			else if (opcio == 3) {
				string nomGrup = llegirParaula("Grup: ");
				string nomMissio = llegirParaula("Missio: ");
				if (gremi.assignarMissio(nomGrup, nomMissio)) {
					cout << nomGrup << " han acceptat la missio '" << nomMissio << "'!" << endl;
				}
			}
			else if(opcio == 4){
				Grup* g = gremi.buscarGrup(llegirParaula("Grup que vols enviar: "));
				if (g == 0) {
					cout << "ERROR: no existeix el grup." << endl;
				}
				else {
					gremi.enviarGruopMissio(*g);
				}
			}
			else if(opcio == 5){
				if (gremi.eliminarMissio(llegirParaula("Missio a eliminar: "))) {
					cout << "Missio eliminada." << endl;
				}
			}
		}
	}

	void crearMissio() {
		string nom = llegirParaula("Nom de la missio (una paraula): ");
		int dificultat = llegirEnter("Dificultat (1- 1000):", 1, 1000);
		int recompensaOr = llegirEnter("Recompensa en or (1-1000):", 1, 1000);
		int recompensaExp = llegirEnter("Recompensa en XP (1-500):" 1, 500);
		if (gremi.crearMissio(nom, dificultat, recompensaOr, recompensaExp)) {
			cout << "Missio" << nom << " creada." << endl;
		}
	}

	void buscarMissio() {
		int criteri = llegirEnter("Buscar per(1. Nom 2. Estat): " 1, 2);
		if (criteri == 1) {
			Missio* m = gremi.buscarMissio(llegirParaula("Nom de la missio: "));
			if (m == 0) {
				cout << "No hi ha cap missio amb aquest nom." << endl;
			}else{
				m->mostrar();
				cout << " Estat: " << m->getEstat() << endl;
			}
		}
		else {
			int e = llegirEnter("Estat (1. Disponible 2. Assignada 3. Completada 4. Fallida):" 1, 4);
			if (e == 1) {
				gremi.buscarMissionsPerEstat("Disponible");
			}
			else if (e == 2) {
				gremi.buscarMissionsPerEstat("Assignada");
			}else if(e == 3){
				gremi.buscarMissionsPerEstat("Completada");
			}
			else if (e == 4) {
				gremi.buscarMissionsPerEstat("Fallida");
			}
		}

	}

	Joc() :
		jugador("Mestre"),
		gremi(500, "") {
	}

	void executar() {
		cout << "El Gremi d'Aventurers" << endl;
		cout << "Benvingut, mestre del gremi!" << endl;
		jugador.setNom(llegirParaula("Com et dius?"));
		gremi.setNom(llegirParaula("Com es dira el teu gremi?"));
		gremi.carregarMissions();

		cout << "El gremi " << gremi.getNom() << " comenca amb " << gremi.getOr() << " d'or. Recluta els teus primers aventurers!" << endl;

		int opcio = -1;
		while (opcio != 0) {
			mostrarMenu();
			opcio = llegirOpcio();
			cout << endl;

			if (opcio == 1) menuAventurers();
			else if (opcio == 2) menuObjectes();
			else if (opcio == 3) menuGrups();
			else if (opcio == 4) menuMissions();
			else if (opcio == 5) gremi.mostrarEstat();
			else if (opcio == 0) {
				if (confirmar("Segur que vols sortir?")) {
					cout << "Fins aviat, mestre " << jugador.getNom() << "! El gremi t'esperara." << endl;
				}
				else {
					opcio = -1;   
				}
			}
		}
	}

	void mostrarMenu() {
		cout << endl << "Menu principal" << endl;
		cout << "Gremi: " << gremi.getNom() << "|Or:" << gremi.getOr() << endl;
		cout << "1.Aventurers" << endl;
		cout << "2.Objectes" << endl;
		cout << "3.Grups" << endl;
		cout << "4.Missions" << endl;
		cout << "5.Estat del gremi" << endl;
		cout << "0.Sortir" << endl;
	}

	int llegirOpcio() {
		return llegirEnter("Opcio:", 0, 5);
	}
};

int main() {
	Joc joc;
	joc.executar;
}