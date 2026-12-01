#ifndef INIM_MEDIO_H_
#define INIM_MEDIO_H_

#include "Inimigo.h"


namespace Tripulacao_Amaldicoada
{
    namespace Entidades
    {
        namespace Personagens
        {
            class Lobisomem : public Inimigo
            {
                private:

                    Tripulacao_Amaldicoada::Entidades::Personagens::Jogador* jogador;
                    sf::Clock relogioPatrulha;
                    sf::Clock relogioPulo;
                    float intervaloPulo;
                    short direcaoPatrulha;
                    void inicializa();
                    void patrulhar();
                    void pulosAleatorios();

                public:

                    Lobisomem(Jogador* pJogador);
                    ~Lobisomem();

                    bool ehVoador() const {return false;}

                    void danificar(Jogador* pJogador);
                    void salvar() override;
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
