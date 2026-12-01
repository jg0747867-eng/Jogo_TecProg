#ifndef PERSONAGEM_H_
#define PERSONAGEM_H_

#include "Entidade.h"

namespace Tripulacao_Amaldicoada {
    namespace Entidades {
        namespace Personagens
        {
            class Personagem : public Entidade
            {
            protected:

                int num_vidas;

            public:

                Personagem();
                ~Personagem();

                virtual void salvarDataBuffer(std::ostringstream& buffer) const override;
                virtual void carregarDataBuffer(std::istringstream& buffer) override;

                virtual void executar() = 0;
                virtual void salvar() = 0;
                virtual void mover() = 0;
            };
        }
    }
}


#endif