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
		missio(nullptr) {
	}

	string getNom() {
		return nom;
	}

	Missio* getMissio() {
		return missio;
	}

	int getNumMembres() {
		return (int)membres.size();
	}

	vector<Aventurer*>& getMembres() {
		return membres;
	}

	bool afegirMembre(Aventurer& aventurer) {
		if ((int)membres.size() >= MAX_MEMBRES) {
			cout << "ERROR: el grup ja te " << MAX_MEMBRES << " membres (maxim)." << endl;
			return false;
		}
		if (aventurer.estaEnGrup()) {
			cout << "ERROR: " << aventurer.getNom() << " ja pertany al grup " << aventurer.getNomGrup() << "." << endl;
			return false;
		}
		if (missio != nullptr) {
			cout << "ERROR: no es poden canviar memebres d'un grup amb missio." << endl;
			return false;
		}
		if (aventurer.getVida() == 0) {
			cout << "ERROR: " << aventurer.getNom() << " no te vida i no pot unir-se al grup." << endl;
			return false;
		}
		membres.push_back(&aventurer);
		aventurer.setNomGrup(nom);
		return true;
	}

	bool eleminarMembre(string nomAventurer) {
		if (missio != nullptr) {
			cout << "ERROR: no es poden canviar memebres d'un grup amb missio." << endl;
			return false;
		}
		for (int i = 0; i < (int)membres.size(); i++) {
			if (membres[i]->getNom() == nomAventurer) {
				membres[i]->getNomGrup("");
				vector <Aventurer*> nous;
				for (int j = 0; j < (int)membres.size(); j++) {
					if (j != i) {
						nous.push_back(membres[j]);
					}
				}
				membres = nous;
				return true;
			}
		}
		cout << "ERROR: " << nomAventurer << " no es d'aquest grup." << endl;
		return false;
	}

	void buidar() {
		for (int i = 0; i < (int)membres.size(); i++) {
			membres[i]->getNomGrup("");
		}
		vector<Aventurer*> buit;
		membres = buit;
	}

	int calcularPoderTotal() {
		int poderTotal = 0;
		for (int i = 0; i < membres.size(); i++) {
			Aventurer* a = *membres[i];
			poderTotal += a->calcularPoder();
		}
		return poderTotal;
	}

	bool assignarMissio(Missio& novaMissio) {
		if ((int)membres.size() == 0) {
			cout << "ERROR: el grup ja te una missio assignada." << endl;
			return false;
		}
		if (missio != nullptr) {
			cout << "ERROR: el grup ja te una missio assignada." << endl;
			return false;
		}
		if (novaMissio.estaDisponible() == false) {
			cout << "ERROR: la missio no esta disponible." < endl;
			return false;
		}
		missio = &novaMissio;
		novaMissio.getEstat("Assignada");
		return true;
	}

	void alliberarMissio() {
		missio = nullptr;
	}

	void mostrar() {
		cout << "Nom: " << nom << " (" << (int)membre.size() << "/ " << MAX_MEMBRES << ")";
		if (missio == nulptr) {
			cout << "Sense missio";
		}
		else {
			cout << "missio " << missio->getNom();
		}
		if ((int)membres.size() == 0) {
			cout << ": sense memebres." << endl;
		}
		for (int i = 0; i < (int)membres.size(); i++) {
			cout << memebres[i]->getNom();
			if (i < (int)membres.size() - 2) {
				cout << ", ":
			}
			else if (i == (int)memebres.size() - 2) cout << " i ";
		}
		cout << "." << endl;
	}
};

const int COST_RECLUTAR = 50;
const INT DANY_MISSIO_FALLIDA = 20;

class Gremi {
private:
	string nom;
	int orGremi;
	vector<Aventurer> aventurers;
	vector<Grup> grups;
	vector<Missio> missions;

public:
	Gremi(int orGremi, string nom)
		: nom(nom),
		orGremi(orGremi) {
	}

	~Gremi() {
		for (int i = 0; i < (int)aventurers.size(); i++) {
			delete aventurers[i];
		}
		for (int i = 0; i < (int)grups.size(); i++) {
			delete grups[i];
		}
		for (int i = 0; i < (int)missions.size(); i++) {
			delete missions[i];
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

	bool reclutarAventurer(Aventurer* nou, bool pagar = true) {
		if (buscarAventurer(nou->getNom()) != nullptr || (pagar && orGremi < COST_RECLUTAR)) {
			COUT << "ERROR: nom repetit o no hi ha prou or." << endl;
			delete nou;
			return false;
		}
		if (pagar) {
			orGremi -= COST_RECLUTAR;
			aventurers.push_back(nou);
			return true;
		}
	}

	void llistarAventurers() {
		for (int i = 0; i < (int)aventurers.size(); i++) {
			mostrarFitxa(*aventurers[i]);
		}
	}

	Aventurer* buscarAventurer(string nomA) {
		for (int i = 0; i < (int)aventurers.size(); i++) {
			if (aventurers[i]->getNom() == nomA) {
				return aventurers[i];
			}
		}
		return nullptr;
	}

	Grup* buscarGrup(string nomG) {
		for (int i = 0; i < (int)grups.size(); i++) {
			if (grups[i]->getNom() == nomG) {
				return grups[i];
			}
		}
		return nullptr;
	}

	Missio* buscarMissio(string nomM) {
		for (int i = 0; i < (int)missions.size(); i++) {
			if (missions[i]->getNom() == nomM) {
				return missions[i];
			}
		}
		return nullptr;
	}

	bool eliminarAventurer(string nomA) {
		for (int i = 0; i < (int)aventurers.size(); i++) {
			if (aventurers[i]->getNom() != nomA) {
				continue;
			}
			Grup* g = buscarGrup(aventurers[i]->getNomGrup()) {
				if (g != nullptr && g->getMissio() != nullptr) {
					cout << "ERROR:" << nomA << "esta en un grup que fa una missio." << endl;
					return false;
				}
			}
			if (g != null) {
				g->eliminaMembre(nomA);
			}
			delete aventurers[i];

			vector<Aventurer*>nou;
			for (int j = 0; j < (int)aventurer.size(); j++) {
				if (j != i) {
					nou.push_back(aventurers[j]);
				}
			}
			aventurers = nou;

			orGremi += COST_RECLUTAR / 2;
			cout << nomA << " ha deixat el gremi.";
			return true;
		}
		cout << "No hi ha cap aventurer amb aquest nom." << endl;
		return false;
	}

	void mostrarRanquing() {
		vector<Aventurer*>v = aventurers;
		for (int i = 0; i < v.size(); i++) {
			for (int j = 0; j < (int)v.size(); j++) {
				if (v[j]->calcularPoder() > v[i]->calcularPoder()) {
					Aventurer* aux = v[i];
					v[i] = v[j];
					v[j] = aux;
				}
			}
		}
		for (int i = 0; i < (int)v.size(); i++) {
			cout << " " << i + 1 << ". " << v[i]->getNom() << ": " << v[i]->calcularPoder() << endl;
		}
	}

	bool crearGrup(string nomG) {
		if (nomG == "" || buscarGrup(nomG) != nullptr){
			return false;
		}
		grups.push_back(new Grup(nomG));
		return true;
	}

	void llistarGrup() {
		for (int i = 0; i < (int)grups.size(); i++) {
			grups[i]->mostrar();
		}
	}

	bool eliminarGrup(string nomG) {
		for (int i = 0; i < (int)grups.size(); i++) {
			if (grups[i]->getNom() == nomG && grups[i]->getMissio() == nullptr) {
				grups[i]->buidar();
				delete grups[i];
				vector<Grup*> nou;
				for (int j = 0; j < (int)grups.size(); j++) {
					if (j != i) {
						nou.push_back(grups[j]);
					}
				}
				grups = nou;
				return true;
			}
		}
		return false;
	}
	
	bool crearMissio(string nomM, int dificultat, int recompensaOr, float recompensaExp) {
		if (nomM == "" || buscarMissio(nomM) != nullptr) {
			return false;
		}
		missions.push_back(new Missio(nomM, dificultat, recompensaOr, recompensaExp));
		return true;
	}

	void buscarMissionsPerEstat(string estat) {
		for (int i = 0; i < (int)missions.size(); i++) {
			if (missions[i]->getEstat() == estat) {
				missions[i]->mostrar();
			}
		}
	}

	bool eliminarMissio(string nomM) {
		for (int i = 0; i < (int)missions.size(); i++) {
			if (missions[i]->getNom() == nomM && missions[i]->getEstat() != "Assignada") {
				delete missions[i];
				vector<Missio*> nou;
				for (int j = 0; j < (int)missions.size(); j++) {
					if (j != i) {
						nou.push_back(missions[j]);
					}
				}
				missions = nou;
				return true;
			}
		}
		return false;
	}

	bool enviarGruopMissio(string nomG) {
		Grup* g = buscarGrup(nomG);
		if (g == nullptr || g->getMissio() == nullptr) {
			cout << "ERROR: el grup no existeix o no te missio." << endl;
			return false;
		}
		Missio* m = g->getMissio();
		vector<Aventurer*>& membres = g->getMembres();
		cout << g->getNom() << " parteixen cap a " << m->getNom() << " dificultat " << m->getDificultat() << endl;

		for (int i = 0; i < (int)membres.size(); i++) {
			Aventurer& a = *membres[i];
			cout << a.getNom() << " (" << a.getTipus() << ") " << a.descripcioAtatc() << ": " << a.calcularPoder() << endl;
		}
		int poderTotal = g->calcularPoderTotal();
		cout << " PODER TOTAL: " << poderTotal << endl;
		if (poderTotal >= m->getDificultat()) {
			orGremi += m->getRecompensaOr();
			float exp = m->getRecompensaExp() / (int)membres.size();
			cout << "MISSIO COMPLETADA! + " << m->getRecompensaOr() << " d'or, + " << exp << "EXP." << endl;
			for (int i = 0; i < (int)membres.size(); i++) {
				if (membres[i]->guanyarExperiencia(exp)) {
					cout << membres[i]->getNom() << " puja de nivell " << membres[i]->getNivell() << "!" << endl;
				}
			}
			m->completar(true);
			g->alliberarMissio();
			return true;
		}
		else {
			cout << "MISSIO FALLIDA... Cada memebre perd " << DANY_MISSIO_FALLIDA << " de vida." << endl;
			for (int i = 0; i < (int)membres.size(); i++) {
				membres[i]->rebreDany(DANY_MISSIO_FALLIDA);
			}
			m->completar(false);
			g->alliberarMissio();
			return false;
		}

	}

	void mostrarEstat() {
		cout << "Gremi: " << nom << " | Or: " << orGremi << " | Aventurers: " << aventurers.size() << " | Grups: " << grups.size() << " | Missions: " << missions.size() << endl;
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
		if (nouNom != "") {
			nom = nouNom;
		}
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