#ifndef ENTIDADE_H_
#define ENTIDADE_H_

#include "Ente.h"
#include <fstream>

namespace Tripulacao_Amaldicoada {
    namespace Entidades
    {
        class Entidade : public Ente
        {
        protected:
            int x;
            int y;

            int velocidadeY;
            bool noChao;

            bool ativo;
            bool quedaLenta;
            void salvarEm(const char* nomeArquivo);

        public:
            Entidade();
            virtual ~Entidade();
            virtual void executar() = 0;
            virtual void salvar() = 0;

            void setPosicao(int x, int y);
            int getX() const;
            int getY() const;

            virtual void aplicarGravidade();
            virtual void pular();

            void salvarDataBuffer(std::ostringstream& buffer) const override;
            void carregarDataBuffer(std::istringstream& buffer) override;

            int getVelocidadeY() const;
            void zerarVelocidadeY();

            void setNoChao(bool estado);

            void ativar();
            void desativar();
            bool estaAtivo() const;
            void setQuedaLenta(bool lento);

        };
    }
}


#endif