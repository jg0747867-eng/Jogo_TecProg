#include "Personagem.h"

#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace Tripulacao_Amaldicoada {
    namespace Entidades {
        namespace Personagens {
            Personagem::Personagem() : Entidade(), num_vidas(1)
            {
            }

            Personagem::~Personagem()
            {
                num_vidas = 0;
            }

            void Personagem::salvarDataBuffer(std::ostringstream& buffer) const
            {
                Entidade::salvarDataBuffer(buffer);
                buffer << num_vidas << ' ';
            }

            void Personagem::carregarDataBuffer(std::istringstream& buffer)
            {
                Entidade::carregarDataBuffer(buffer);
                buffer >> num_vidas;
            }
        }
    }
}


