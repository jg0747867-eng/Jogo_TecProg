#include "Fantasma.h"
#include "Jogador.h"
#include "cmath"
#include <sstream>
#include <stdexcept>
#define VELOCIDADE_INIMIGOFACIL_X 1.0f
#define VELOCIDADE_INIMIGOFACIL_Y 1.0f

namespace
{
    struct TexturaFantasma
    {
        sf::Texture textura;
        bool carregada;

        TexturaFantasma()
        {
            carregada = textura.loadFromFile("assets/fantasma.png");

            if (!carregada)
                std::cout << "Erro ao carregar assets/fantasma.png" << std::endl;
        }
    };

    TexturaFantasma& obterTexturaFantasma()
    {
        static TexturaFantasma recurso;
        return recurso;
    }
}

namespace Tripulacao_Amaldicoada {
	namespace Entidades {
		namespace Personagens {

			Fantasma::Fantasma(Jogador* pJogador): Inimigo(), jogador(pJogador), relogio(), moveAleatorio(rand()%4)
            {
                body.setFillColor(sf::Color::White);
                inicializa();
            }

            Fantasma::~Fantasma()
            {

            }

            void Fantasma::inicializa()
            {
                Ente::ID = 2;
                num_vidas = 1;
                vel = sf::Vector2f(VELOCIDADE_INIMIGOFACIL_X,  VELOCIDADE_INIMIGOFACIL_Y);

                TexturaFantasma& carregar = obterTexturaFantasma();

                if (carregar.carregada)
                {
                    body.setTexture(&carregar.textura);

                    body.setTextureRect(sf::IntRect(
                        0, 0,
                        carregar.textura.getSize().x,
                        carregar.textura.getSize().y
                    ));
                }
                nivel_maldade = 1;
            }

            void Fantasma::persegueJogador(sf::Vector2f posJogador, sf::Vector2f posInimigo)
            {
                int novoX = getX();
                int novoY = getY();
                float dx = posJogador.x - posInimigo.x;
                float dy = posJogador.y - posInimigo.y;

                if (dx > vel.x)
                {
                    novoX += vel.x;
                }       
                else if (dx < -vel.x) 
                {
                    novoX -= vel.x;
                }
                if (dy > vel.y) 
                {
                    novoY += vel.y;
                }
                else if (dy < -vel.y) 
                {
                    novoY -= vel.y;
                }
                setPosicao(novoX, novoY);
            }
            
            void Fantasma::executar()
            {
                mover();
                aplicarEmpuxo();

            }

            void Fantasma::movimentoAleatorio()
            {
                sf::Vector2f posAtual = body.getPosition();
                float novoX = posAtual.x;
                float novoY = posAtual.y;

                if(moveAleatorio == 0)
                {
                   novoX += vel.x;
                }
                else if(moveAleatorio == 1)
                {
                    novoX -= vel.x;
                }
                else if(moveAleatorio == 2)
                {
                    novoY += vel.y;
                }
                else
                {
                    novoY -= vel.y;
                }

                setPosicao(novoX, novoY);

                float dt = relogio.getElapsedTime().asSeconds();
                if (dt >= 1.0f)
                {
                    moveAleatorio = rand()%4;
                    relogio.restart();
                }
            }

            void Fantasma::mover()
            {
                sf::Vector2f posJogador = jogador->getBody().getPosition();
                sf::Vector2f posInimigo = body.getPosition();

                if(fabs(posJogador.x - posInimigo.x) <= RAIO_PERSEGUIR_X && 
                    fabs(posJogador.y - posInimigo.y) <= RAIO_PERSEGUIR_Y)
                    persegueJogador(posJogador, posInimigo);
                else
                {
                    movimentoAleatorio();
                }
            }

            void Fantasma::danificar(Jogador* pJogador)
            {
                if (pJogador && pJogador->getVida() > 0)
                {
                    pJogador->receberDano(nivel_maldade * 1);
                }
            }

            void Fantasma::salvarDataBuffer(std::ostringstream& buffer) const
            {
                Inimigo::salvarDataBuffer(buffer);
                buffer << moveAleatorio << ' ';
            }

            void Fantasma::carregarDataBuffer(std::istringstream& buffer)
            {
                Inimigo::carregarDataBuffer(buffer);
                buffer >> moveAleatorio;
            }
    
            void Fantasma::aplicarEmpuxo()
            {
                
                int xAntes = getX();
                int yAntes = getY();

                aplicarGravidade();

                setPosicao(xAntes, yAntes); 
                zerarVelocidadeY();                      
            }
    }   }
}   