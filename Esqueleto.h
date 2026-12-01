#ifndef ESQUELETO_H_
#define ESQUELETO_H_

#include "Inimigo.h"


namespace Tripulacao_Amaldicoada
{
    namespace Entidades
    {
        class Osso;

        namespace Personagens
        {
            class Jogador;

            class Esqueleto: public Inimigo
            {
                private:

                    Tripulacao_Amaldicoada::Entidades::Personagens::Jogador* jogador;
                    Osso* pOsso;
                    sf::Clock lancarProjetil;
                    sf::Clock relogioPulo;
                    float intervaloPulo;
                    bool pulando;

                    void inicializa();
                    void pulosAleatorios();                 
                   
                public:

                    Esqueleto(Jogador* pJogador, Osso* pO = NULL);
                    ~Esqueleto();

                    bool ehVoador() const {return false;}
                    void setOsso(Osso* pO) {pOsso = pO;}
                    void danificar(Jogador* pJogador);
                    void salvar() override {salvarEm("Esqueleto.txt");}
                    void salvarDataBuffer(std::ostringstream& buffer) const override;
                    void carregarDataBuffer(std::istringstream& buffer) override;                    
                    void executar();
                    void mover();
                    void pular() override;
            };
        }
    }
}

#endif