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

class Aventurer {
private:
	string nom;
	int nivell;
	int vida;
	float experiencia;
	vector<Objecte> objectes;
	bool enGrup;

public:
	Aventurer(string nom)
		:nom(nom),
		nivell(1),
		vida(100),
		experiencia(0),
		enGrup(false) {
	}

	virtual int calcularPoder() {
		return 0;
	}

	virtual void mostrarInfo() {

	}

	bool afegirObjecte() {
		return false;
	}

	bool eliminarObjecte() {
		return false;
	}

	void utilitzarPocio() {

	}

	void guanyarExperiencia() {

	}
};

class Guerrer : public Aventurer {
private:
	int forca;

public:
	Guerrer(string nom, int forca)
		: Aventurer(nom),
		forca(forca) {
	}

	int calcularPoder() override {
		return 0;
	}

	void mostrarInfo() override {

	}
};

class Mag : public Aventurer {
private:
	int mana;

public:
	Mag(string nom, int mana)
		: Aventurer(nom),
		mana(mana) {
	}

	int calcularPoder() override {
		return 0;
	}

	void mostrarInfo() override {

	}
};

class Arquer : public Aventurer {
private:
	int precisio;

public:
	Arquer(string nom, int precisio)
		: Aventurer(nom),
		precisio(precisio) {
	}

	int calcularPoder() override {
		return 0;
	}

	void mostrarInfo() override {

	}
};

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

	}

	bool reclutarAventurer() {
		return false;
	}

	Aventurer buscarAventurer(string nom) {
		return Aventurer(nom);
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