#include "Inimigo.h"

#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace Tripulacao_Amaldicoada {
	namespace Entidades {
		namespace Personagens {

			Inimigo::Inimigo() : 
				Personagem(), 
				nivel_maldade(0),
				vel(0.0f, 0.0f)
			{
				num_vidas = 1;
			}

			Inimigo::~Inimigo()
			{

			}

			void Inimigo::salvarDataBuffer(std::ostringstream& buffer) const
			{
				Personagem::salvarDataBuffer(buffer);
				buffer << nivel_maldade << ' ' << vel.x << ' ' << vel.y << ' ';
			}

			void Inimigo::carregarDataBuffer(std::istringstream& buffer)
			{
				Personagem::carregarDataBuffer(buffer);
				buffer >> nivel_maldade >> vel.x >> vel.y;
			}


			bool Inimigo::receberDano(int dano)
			{
				if (!estaAtivo() || dano <= 0)
					return false;

				num_vidas -= dano;

				if (num_vidas <= 0)
				{
					desativar();
				}

				return true;
			}
		}
	}
}



