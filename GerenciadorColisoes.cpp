#include "GerenciadorColisoes.h"
#include "Entidade.h"
#include "Jogador.h"
#include "Osso.h"
#include "Obstaculo.h"
#include "Inimigo.h"
#include "Teia.h"
#include "Espinho.h"
#include <iostream>

namespace Tripulacao_Amaldicoada {
	namespace Gerenciadores {
		GerenciadorColisoes::GerenciadorColisoes(): limiteChao(0) {}
		GerenciadorColisoes::~GerenciadorColisoes() 
		{
			LJs.clear();
			LIs.clear();
			LOs.clear();
			LPs.clear();
		}
		void GerenciadorColisoes::incluirJogador(Entidades::Personagens::Jogador* pJogador) {
			if (pJogador)
			{
				LJs.push_back(pJogador);
			}
		}
		bool const GerenciadorColisoes::verificarColisao(
			Entidades::Entidade* pE1,
			Entidades::Entidade* pE2) const
		{
			if (pE1 == NULL || pE2 == NULL) {
				return false;
			}

			if (!pE1->estaAtivo() || !pE2->estaAtivo()) {
				return false;
			}

			return pE1->getBody().getGlobalBounds().intersects(pE2->getBody().getGlobalBounds());
		}
		void GerenciadorColisoes::incluirInimigo(Entidades::Personagens::Inimigo* pI) 
		{
			if (pI != NULL) {
				LIs.push_back(pI);
			}
		}
		
		void GerenciadorColisoes::incluirObstaculo(Entidades::Obstaculos::Obstaculo* pO) 
		{
			if (pO != NULL) {
				LOs.push_back(pO);
			}
		}

		void GerenciadorColisoes::incluirProjetil(Entidades::Osso* pO) 
		{
			if (pO != NULL) {
				LPs.insert(pO);
			}
		}

		void GerenciadorColisoes::tratarColisoesJogsObstaculos() 
		{
			for(unsigned int i = 0; i < LJs.size(); i++)
			{
				Entidades::Personagens::Jogador* pJogador = LJs[i];

				if(pJogador == NULL)
				{
					continue;
				}

				std::list<Entidades::Obstaculos::Obstaculo*>::iterator it;

				for (it = LOs.begin(); it != LOs.end(); it++)
				{
					Entidades::Obstaculos::Obstaculo* pObstaculo = *it;

					if (pObstaculo != NULL)
					{
						if (dynamic_cast<Entidades::Obstaculos::Espinho*>(pObstaculo) != NULL)
							continue;

						if (verificarColisao(pJogador, pObstaculo))
						{
							pObstaculo->obstaculizar(pJogador);

							Entidades::Obstaculos::Teia* pTeia =
								dynamic_cast<Entidades::Obstaculos::Teia*>(pObstaculo);

							if (pTeia != NULL && pTeia->ehDanoso())
							{
								pJogador->receberDano(1);
							}

							if (pTeia == NULL)
							{
								tratarColisaoEntidadeObstaculo(pJogador, pObstaculo);
							}
						}
					}
				}
			}

		}	
		void GerenciadorColisoes::tratarColisoesJogsInimigos()
		{
			for (unsigned int i = 0; i < LJs.size(); i++)
			{
				Entidades::Personagens::Jogador* pJogador = LJs[i];

				if (pJogador == NULL)
					continue;

				for (unsigned int j = 0; j < LIs.size(); j++)
				{
					Entidades::Personagens::Inimigo* pInim = LIs[j];

					if (pInim == NULL)
						continue;

					if (verificarColisao(pJogador, pInim))
					{
						sf::FloatRect corpoJog = pJogador->getBody().getGlobalBounds();
						sf::FloatRect corpoIni = pInim->getBody().getGlobalBounds();

						float baseJog   = corpoJog.top + corpoJog.height;
						float metadeIni = corpoIni.top + corpoIni.height / 2.f;

						bool caindo = pJogador->getVelocidadeY() > 0;

						if (caindo && baseJog <= metadeIni)
						{
							pInim->receberDano(1);
							pJogador->operator++(pInim->getNivelMaldade());
							pJogador->setNoChao(true);	
							pJogador->pular();
						}
						else
						{
							pInim->danificar(pJogador);
						}
					}
				}
			}
		}
		void GerenciadorColisoes::tratarColisoesJogsProjeteis()
		{
			for(unsigned int i = 0; i < LJs.size(); i++)
			{
				Entidades::Personagens::Jogador* pJogador = LJs[i];

				if(pJogador == NULL)
				{
					continue;
				}

				std::set<Entidades::Osso*>::iterator it; 
				for(it = LPs.begin(); it != LPs.end(); it++)
				{
					Entidades::Osso* pOsso = *it;

					if(pOsso != NULL)
					{
						if(verificarColisao(pJogador, pOsso))
						{
							pOsso->danificar(pJogador);
						}
					}
				}
			}
		}

		void GerenciadorColisoes::tratarColisoesObsDificil()
		{
			
			for (unsigned int i = 0; i < LJs.size(); i++)
			{
				Entidades::Personagens::Jogador* pJogador = LJs[i];

				if (pJogador == NULL || !pJogador->estaAtivo())
					continue;

				std::list<Entidades::Obstaculos::Obstaculo*>::iterator it;

				for (it = LOs.begin(); it != LOs.end(); it++)
				{
					Entidades::Obstaculos::Espinho* pEspinho =
						dynamic_cast<Entidades::Obstaculos::Espinho*>(*it);

					if (pEspinho == NULL || !pEspinho->estaAtivo())
						continue;

					if (verificarColisao(pJogador, pEspinho))
					{
						pEspinho->obstaculizar(pJogador);
						tratarColisaoEntidadeObstaculo(pJogador, pEspinho);
					}
				}
			}
		}

		void GerenciadorColisoes::executar() 
		{

			for (unsigned int i = 0; i < LJs.size(); i++)
			{
				if (LJs[i] != NULL)
				{
					LJs[i]->setNoChao(false);
					LJs[i]->setLento(false);
					LJs[i]->setQuedaLenta(false);
				}
			}

			for (unsigned int i = 0; i < LJs.size(); i++)
			{
    			if (LJs[i] != NULL)
        		LimiteLateral(LJs[i]);
			}

			for (unsigned int i = 0; i < LIs.size(); i++)
			{
				if (LIs[i] != NULL)
					LimiteLateral(LIs[i]);
			}

			for (unsigned int i = 0; i < LJs.size(); i++)
			{
				if (LJs[i] != NULL && LJs[i]->estaAtivo())
				{
					tratarColisaoChao(LJs[i]);
				}
			}
			for (unsigned int i = 0; i < LIs.size(); i++) {
				if (LIs[i] != NULL && LIs[i]->estaAtivo()) 
				{
					if(!LIs[i]->ehVoador())
					{
						tratarColisaoChao(LIs[i]);
					}	
				}
			}

			tratarColisoesObsDificil();
			tratarColisoesJogsObstaculos();
			tratarColisoesJogsInimigos();
			tratarColisoesJogsProjeteis();
		}


		void GerenciadorColisoes::setLimiteChao(int limite)
		{
			limiteChao = limite;
		}

		void GerenciadorColisoes::tratarColisaoChao(
			Entidades::Entidade* pEntidade)
		{
			if (pEntidade == NULL || !pEntidade->estaAtivo())
				return;

			sf::FloatRect corpo = pEntidade->getBody().getGlobalBounds();

			float base = corpo.top + corpo.height;

			if (base >= limiteChao)
			{
				pEntidade->setPosicao(
					pEntidade->getX(),
					static_cast<int>(pEntidade->getY() - (base - limiteChao))
				);

				pEntidade->zerarVelocidadeY();
				pEntidade->setNoChao(true);
			}
		}

		void GerenciadorColisoes::tratarColisaoEntidadeObstaculo(Entidades::Entidade* pEntidade, Entidades::Obstaculos::Obstaculo* pObstaculo) {
			if (pEntidade == NULL || pObstaculo == NULL) {
				return;
			}

			const float toleranciaColisao = 25.0f;

			sf::FloatRect entidade = pEntidade->getBody().getGlobalBounds();
			sf::FloatRect obstaculo = pObstaculo->getBody().getGlobalBounds();

			float baseEntidade = entidade.top + entidade.height;
			float topoEntidade = entidade.top;

			float baseObstaculo = obstaculo.top + obstaculo.height;
			float topoObstaculo = obstaculo.top;

			bool dentroHorizontal = entidade.left + entidade.width > obstaculo.left &&
				entidade.left < obstaculo.left + obstaculo.width;

			bool bateuCima = pEntidade->getVelocidadeY() >= 0.0f &&
				baseEntidade >= topoObstaculo &&
				baseEntidade <= topoObstaculo + toleranciaColisao &&
				dentroHorizontal;

			bool bateuBaixo = pEntidade->getVelocidadeY() < 0.0f &&
				topoEntidade <= baseObstaculo &&
				topoEntidade >= baseObstaculo - toleranciaColisao &&
				dentroHorizontal;

			if (bateuCima) {
				int novoY = static_cast<int>(topoObstaculo - entidade.height);

				pEntidade->setPosicao(pEntidade->getX(), novoY);
				pEntidade->zerarVelocidadeY();
				pEntidade->setNoChao(true);
			}
			else if (bateuBaixo) {
				int novoY = static_cast<int>(baseObstaculo);

				pEntidade->setPosicao(pEntidade->getX(), novoY);
				pEntidade->zerarVelocidadeY();
			}
			else
			{
				float centroEntidade = entidade.left + entidade.width / 2.0f;
				float centroObstaculo = obstaculo.left + obstaculo.width / 2.0f;

				if (centroEntidade < centroObstaculo)
				{
					int novoX = static_cast<int>(obstaculo.left - entidade.width);
					pEntidade->setPosicao(novoX, pEntidade->getY());
				}
				else
				{
					int novoX = static_cast<int>(obstaculo.left + obstaculo.width);
					pEntidade->setPosicao(novoX, pEntidade->getY());
				}
			}
		}

		void GerenciadorColisoes::LimiteLateral(Entidades::Entidade* pEnti)
		{
			if (pEnti == NULL || !pEnti->estaAtivo())
				return;

			const int limiteEsquerdo = 0;
			const int limiteDireito = 1950;

			int x = pEnti->getX();
			int largura = static_cast<int>(pEnti->getBody().getSize().x);

			if (x < limiteEsquerdo)
				pEnti->setPosicao(limiteEsquerdo, pEnti->getY());

			if (x + largura > limiteDireito)
				pEnti->setPosicao(limiteDireito - largura, pEnti->getY());


			const int limiteTeto = 0;

			sf::FloatRect corpo = pEnti->getBody().getGlobalBounds();

			float teto = corpo.top;
			float base = corpo.top + corpo.height;

			if (teto < limiteTeto)
			{
				pEnti->setPosicao(pEnti->getX(), static_cast<int>(pEnti->getY() - teto + limiteTeto));
			}

			if (base > limiteChao) 
			{
       	 		pEnti->setPosicao(
            		pEnti->getX(), 
            		static_cast<int>(pEnti->getY() - (base - limiteChao))
        		);
			}

		}
		
		void GerenciadorColisoes::limparDinamicos()
		{
			LJs.clear();
			LIs.clear();
			LPs.clear();
		}

	}
}

//Codigo baseado e adaptado de:
// https://youtube.com/playlist?list=PLR17O9xbTbIBBoL3lli44N8LdZVvg-_uZ&si=bWkYbvrihA60RYc5