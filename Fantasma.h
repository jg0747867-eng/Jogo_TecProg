
#ifndef INIM_FACIL_H_
#define INIM_FACIL_H_
#include "Inimigo.h"


#define RAIO_PERSEGUIR_X 200.0f

#define RAIO_PERSEGUIR_Y 200.0f

class Jogador;

namespace Tripulacao_Amaldicoada {
    namespace Entidades {
        namespace Personagens
        {
            class Fantasma : public Inimigo
            {
                private:

                    Tripulacao_Amaldicoada::Entidades::Personagens::Jogador* jogador;
                    sf::Clock relogio;
                    short moveAleatorio;

                    void inicializa();
                    void movimentoAleatorio();
                public:
                    Fantasma(Jogador* pJogador);
                    ~Fantasma();

                    bool ehVoador() const {return true;}

                    void danificar(Jogador* pJogador);
                    void salvar() override {salvarEm("Fantasma.txt");}
                    void salvarDataBuffer(std::ostringstream& buffer) const override;
                    void carregarDataBuffer(std::istringstream& buffer) override;
                    void executar();
                    void mover();
                    void persegueJogador(sf::Vector2f posJogador, sf::Vector2f posInimigo);
                    void aplicarEmpuxo();
                    
            };
        }
    }
}

#endif

