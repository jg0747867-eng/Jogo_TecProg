#include "Mansao.h"
#include "Lobisomem.h"
#include "Teia.h"
#include "Jogador.h"
#include <iostream>
#include "GerenciadorGrafico.h"

namespace Tripulacao_Amaldicoada{
	namespace Fases {
		Mansao::Mansao(int quantidadeJogadores, 
			Entidades::Personagens::Jogador* pJog1,
			Entidades::Personagens::Jogador* pJog2, 
			bool novaFase):
			Fase(quantidadeJogadores, pJog1, pJog2),
			maxInimMedio(3),
			maxObsMedio(5)
		{
			carregaFundo("assets/cenario1.png");
			if(novaFase)
			{
				criarCenario();
			}
		}
		Mansao::~Mansao() {}

		void Mansao::criarInimigos()
		{
			criarInimMedio();
			criarFantasmas();
		}
		void Mansao::criarObstaculos()
		{
			criarObsMedio();
			criarPlataformas();
		}

		void Mansao::carregaFundo(const std::string& caminho)
		{
			if (!texturaFundo.loadFromFile(caminho)) {
				std::cout << "Erro ao carregar fundo: " << caminho << std::endl;
				return;
			}

			fundo.setTexture(texturaFundo);

			sf::Vector2u tamTextura = texturaFundo.getSize();
			sf::Vector2u tamJanela = pGG->getJanela().getSize();

			fundo.setScale(
				static_cast<float>(tamJanela.x) / tamTextura.x,
				static_cast<float>(tamJanela.y) / tamTextura.y
			);
		}
		void Mansao::criarInimMedio()
		{
			int quantidade = gerarQuantidadeAleatoria(maxInimMedio);

			int posicoes[5][2] = 
			{
				{400, 800},
				{750, 800},
				{1100, 800},
				{1400, 800},
				{1700, 800}
			};

			for(int i = 0; i < quantidade; i++)
			{
				Entidades::Personagens::Inimigo* pInim =
					new Entidades::Personagens::Lobisomem(pJog1);

					pInim->setPosicao(posicoes[i][0], posicoes[i][1]);

					listaEnts.incluir(pInim);

					if(pGC != NULL)
					{
						pGC->incluirInimigo(pInim);
					}
					inimigosVivos++;
			}

		}
		void Mansao::criarObsMedio()
		{
			int quantidade = gerarQuantidadeAleatoria(maxObsMedio);

			int posicoes[10][2] = {
				{300, 840},
				{650, 600},
				{1000, 750},
				{1450, 610},
				{450, 450},
				{900, 810},
				{1300, 450},
				{1650, 450},
				{200, 300},
				{1100, 550}
			};

			for (int i = 0; i < quantidade; i++)
			{
				Entidades::Obstaculos::Teia* pTeia =
					new Entidades::Obstaculos::Teia();

				pTeia->setPosicao(
					posicoes[i][0],
					posicoes[i][1]
				);

				listaEnts.incluir(pTeia);

				if (pGC != NULL)
				{
					pGC->incluirObstaculo(pTeia);
				}
			}
		}
		bool Mansao::jogadorVivo() const {
			return (pJog1 != NULL && pJog1->estaAtivo()) ||
				   (pJog2 != NULL && pJog2->estaAtivo());
		}
	}
}