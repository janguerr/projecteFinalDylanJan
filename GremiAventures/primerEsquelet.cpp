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
		cout << nom << "( " << tipus << ", +" << bonusPoder << ")" << endl;
	}
};

const int MAX_OBJECTES = 5;
const int VIDA_MAX = 100;
const float EXP_NIVELL = 100;

class Aventurer {
private:
	string nom;
	int nivell;
	int vida;
	float experiencia;
	vector<Objecte> objectes;
	string nomGrup;

protected:
	int bonusObjectes() {
		int total = 0;
		for (int i = 0; i < (int)objectes.size(); i++) {
			if (objectes[i].getTipus() != "pocio") {
				total += objectes[i].getBonusPoder();
			}
		}
		return total;
	}

public:
	Aventurer(string nom)
		:nom(nom),
		nivell(1),
		vida(100),
		experiencia(0),
		enGrup(false) {
	}
	
	virtual ~Aventurer() {
		cout << "Aventurer " << nom << " eliminat" << endl;
	}

	virtual int calcularPoder() = 0;
	virtual string getTipus() = 0;
	virtual string descripcioAtac() = 0;
	
	virtual void mostrarInfo() {
		cout << " Vida: " << vida << "/" << VIDA_MAX << endl;
		if (nomGrup == "") { cout << "Sense grup" << endl; }
		else { cout << "Grup: " << nomGrup << endl; }

		if ((int)objectes.size() > 0) {
			for (int i = 0; i < (int)objectes.size(); i++) {
				objectes[i].mostrar();
			}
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

	string getGrup() const {
		return nomGrup;
	}

	int getNumObjectes() const {
		return (int)objectes.size();
	}

	bool estaEnGrup() {
		return nomGrup != "";
	}

	void setNom(string nouNom) {
		if (nouNom != "") {
			nom = nouNom;
		}
	}

	void setNomGrup(string nouGrup) {
		nomGrup = nouGrup;
	}

	bool afegirObjecte(Objecte objecte) {
		if ((int)objectes.size() >= MAX_OBJECTES) {
			return false;	
		}
		objectes.push_back(objecte);
		return true;
	}

	bool eliminarObjecte() {
		for (int i = 0; i < (int)objectes.size(); i++) {
			if (objectes[i].getNom() == nomObjecte) {
				objectes.erase(objectes.begin() + i);
				return true;
			}
		}
		return false;
	}

	void utilitzarPocio() {
		for (int i = 0; i < (int)objectes.size(); i++) {
			if (objectes[i].getTipus() == "pocio") {
				int vidaAbans = vida;
				vida += objectes[i].getBonusPoder();
				if (vida > VIDA_MAXIMA) {
					vida = VIDA_MAX;
					objectes.erase(objectes.begin() + i);
					return vida - vidaAbans;
				}
			}
		}
		return 0;
	}

	void guanyarExperiencia(float exp) {
		experiencia += exp;
		bool haPujat = false;
		while (experiencia >= EXP_NIVELL) {
			experiencia -= EXP_NIVELL;
			nivell++;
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
	Guerrer(string nom, int forca, int nivell = 1)
		: Aventurer(nom, nivell),
		forca(forca) {
	}

	int calcularPoder() override {
		return forca*2 + getNivell() * 5 + bonusObjectes();
	}

	string getTipus() override {
		return "Guerrer";
	}

	string descripcioAtac() override {
		return "Ataca amb la seva forca";
	}

	void mostrarInfo() override {
		cout << "Guerrer " << getNom() << "| Nivell: " << getNivell() << " | Forca: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
	}
};

class Mag : public Aventurer {
private:
	int mana;

public:
	Mag(string nom, int mana, int nivell)
		: Aventurer(nom, nivell),
		mana(mana) {
	}

	int calcularPoder() override {
		return mana * 3 / 2 * getNivell() * 8 + bonusObjectes();
	}

	string getTipus() override {
		return "Mag";
	}

	string descripcioAtac() override {
		return "Llanca un encanteri";
	}

	void mostrarInfo() override {
		cout << "Mag " << getNom() << "| Nivell: " << getNivell() << " | Mana: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
	}
};

class Arquer : public Aventurer {
private:
	int precisio;

public:
	Arquer(string nom, int precisio, int nivell)
		: Aventurer(nom, nivell),
		precisio(precisio) {
	}

	int calcularPoder() override {
		return precisio * 2 + getNivell() * 4 + bonusObjectes();
	}

	string getTipus() override {
		return "Arquer";
	}

	string descripcioAtac() override {
		return "Dispara amb precisio";
	}

	void mostrarInfo() override {
		cout << "Arquer " << getNom() << "| Nivell: " << getNivell() << " | Precisio: " << forca << " | Poder: " << calcularPoder() << endl;
		Aventurer::mostrarInfo();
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

	bool completar() {
		return false;
	}

	bool estaDisponible() {
		return false;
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

	void afegirMembre(Aventurer& aventurer) {

	}

	bool eleminarMembre(string nom) {
		return false;
	}

	int calcularPoderTotal() {
		return 0;
	}

	bool assignarMissio(Missio& missio) {
		return false;
	}

	void mostrar() {

	}
};

const int COST_RECLUTAR = 50;
CONST INT DANY_MISSIO_FALLIDA = 20;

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

	bool eliminarAventurer(string nom) {
		return false;
	}

	bool enviarGruoMissio(Grup& grup) {
		return false;
	}

	void mostrarEstat() {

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
	Joc() :
		jugador("nomJugador"),
		gremi(500, "nomGremi") {
	}

	void executar() {

	}

	void mostrarMenu() {

	}

	int llegirOpcio() {
		return 0;
	}
};