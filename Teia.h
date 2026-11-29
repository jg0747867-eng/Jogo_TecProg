#ifndef TEIA_H_
#define TEIA_H_

#include "Obstaculo.h"


namespace Tripulacao_Amaldicoada {
	namespace Entidades {
		namespace Obstaculos {

			class Teia : public Obstaculo
			{
			private:

				bool baseDefinida;
				bool causarDano;

				int baseY;
				int empuxo;

			public:
				Teia();
				~Teia();

				void executar();

				void salvar() override {salvarEm("Teia.txt");}
				bool getCausarDano() const {return causarDano;}

				void obstaculizar(Tripulacao_Amaldicoada::Entidades::Personagens::Jogador* pJogador);

				virtual void aplicarEmpuxo();
			};
		}
	}
}

#endif
