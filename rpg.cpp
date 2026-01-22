#include <iostream>
#include <string>
using namespace std;

//CLASSE BASE
class Personagem {
protected: // Encapsulamento: Protegido permite acesso às classes filhas
    string nome;
    int vida;
    int vidaMaxima;

public:
    // Construtor
    Personagem(string n, int v) : nome(n), vida(v), vidaMaxima(v) {}

    // Getters (Encapsulamento: Leitura segura)
    string getNome() const { return nome; }
    int getVida() const { return vida; }

    // Método para sofrer dano (Lógica encapsulada)
    void receberDano(int dano) {
        vida -= dano;
        if (vida < 0) vida = 0;
        cout << nome << " sofreu " << dano << " de dano! Vida restante: " << vida << endl;
    }

    // Método genérico de ataque
    void atacar() {
        cout << nome << " fez um ataque basico" << endl;
    }

    // Exercício 2: Verifica se está vivo
    bool estaVivo() {
        return vida > 0;
    }
};

//GUERREIRO
class Guerreiro : public Personagem {
private:
    int forca; // Atributo exclusivo do Guerreiro

public:
    // Construtor do Guerreiro chama o construtor do Pai (Personagem)
    Guerreiro(string n, int v, int f) : Personagem(n, v), forca(f) {}

    // Sobrescrita do método atacar (Exercício 3: atacar outro personagem)
    void atacar(Personagem &alvo) {
        cout << nome << " brande a sua espada com forca " << forca << "!" << endl;
        alvo.receberDano(forca);
    }

    // Método exclusivo
    void gritoDeGuerra() {
        cout << nome << " grita: POR SPARTA!!" << endl;
    }
};

//MAGO
class Mago : public Personagem {
private:
    int magia; // Atributo exclusivo do Mago

public:
    Mago(string n, int v, int m) : Personagem(n, v), magia(m) {}

    void atacar() {
        cout << nome << " lanca uma bola de fogo com poder " << magia << "!" << endl;
    }

    void curar() {
        vida += 10;
        if (vida > vidaMaxima) vida = vidaMaxima;
        cout << nome << " curou-se. Vida atual: " << vida << endl;
    }
};

//LADINO
class Ladino : public Personagem {
private:
    int furtividade; // Atributo exclusivo do Ladino

public:
    Ladino(string n, int v, int f) : Personagem(n, v), furtividade(f) {}

    void atacar() {
        cout << "O " << nome << " ataca das sombras!" << endl;
    }
};

int main() {
    cout << "--- INICIO DA BATALHA ---" << endl;

    // Instanciar objetos
    Guerreiro g1("Thor", 100, 20); // Nome, Vida, Força
    Mago m1("Shevuc", 60, 35);    // Nome, Vida, Magia
    Ladino l1("Frank", 70, 50);     // Nome, Vida, Furtividade

    // Usar métodos da classe Base (Getters)
    cout << "O guerreiro " << g1.getNome() << " entrou na arena." << endl;
    cout << "O mago " << m1.getNome() << " entrou na arena." << endl;
    cout << "O ladino " << l1.getNome() << " entrou na arena." << endl;

    cout << "\n--- COMBATE ---" << endl;

    // Guerreiro ataca se estiver vivo
    if (g1.estaVivo()) {
        g1.atacar(m1);  
        g1.gritoDeGuerra();
    }
    
    // Mago reage se estiver vivo
    if (m1.estaVivo()) {
        m1.atacar();
        m1.curar();
    }

    // Ladino ataca se estiver vivo
    if (l1.estaVivo()) {
        l1.atacar(); 
    }

    return 0;
} 
