#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Objecte {
private:
	string nom;
	int bonusPoder;

public:
	Objecte(string nom, int bonusPoder)
		:nom(nom),
		bonusPoder(bonusPoder){
	}
};

class Aventurer {
private:
	string nom;
	int nivell;
	int vida;
	vector<Objecte> objectes;

public:
	Aventurer(string nom)
		:nom(nom),
		nivell(1),
		vida(100) {
	}
	virtual ~Aventurer() {

	}

	virtual int calcularPoder() const{

	}

	virtual void mostrarInfo() const{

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
	int calcularPoder() const override{
	
	}

	void mostrarInfo() const override {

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
	int calcularPoder() const override {

	}

	void mostrarInfo() const override {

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
	int calcularPoder() const override {

	}

	void mostrarInfo() const override {

	}
};

class Missio {
private:
	string nom;
	int dificultat;

public:
	Missio(string nom, int dificultat)
		:nom(nom),
		dificultat(dificultat){
	}
};

class Grup {
private:
	string nom;
	vector <Aventurer*> membres;
	Missio* missio;

public:
	Grup(string nom)
		: nom(nom),
		missio(nullptr) {
	}

	void afegirMembre(){
	
	}

	int calcularPoderTotal() {

	}
};

class Gremi {
private:
	int orGremi;
	string nomGremi;
	vector <Aventurer*> aventurers;
	vector <Grup*> grups;
	vector <Missio*> missions;

public:

	Gremi(int orGremi, string nomGremi)
		: orGremi(orGremi),
		nomGremi(nomGremi){

	}

	void reclutarAventurer() {

	}

	void crearGrup() {

	}

	void crearMissio() {

	}

	void enviarGrupMissio() {

	}
};

class Jugador {
private:
	string nom;
	int numJugador;

public:
	Jugador(string nom, int numJugador)
		:nom(nom),
		numJugador(numJugador) {

	}
};

class Joc {
private:
	Jugador jugador;
	Gremi gremi;

public:
	Joc():
		jugador("nomJugador", 1),
		gremi (500, "nomGremi"){

	}

	void executar() {

	}
};