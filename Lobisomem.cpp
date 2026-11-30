#include "Lobisomem.h"
#include "Jogador.h"

#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

#define VELOCIDADE_LOBISOMEM_X 2.0f


namespace
{
    struct TexturaLobisomem
    {
        sf::Texture textura;
        bool carregada;

        TexturaLobisomem()
        {
            carregada = textura.loadFromFile("assets/lobisomem.png");

            if (!carregada)
                std::cout << "Erro ao carregar assets/lobisomem.png" << std::endl;
        }
    };

    TexturaLobisomem& obterTexturaLobo()
    {
        static TexturaLobisomem recurso;
        return recurso;
    }
}

namespace Tripulacao_Amaldicoada
{
    namespace Entidades
    {
        namespace Personagens
        {
            Lobisomem::Lobisomem(Jogador* pJogador): 
                Inimigo(), 
                jogador(pJogador), 
                relogioPatrulha(), 
                direcaoPatrulha(rand()%2),
                relogioPulo(), 
                intervaloPulo(2.0f)
            {
                num_vidas = 2;

                body.setFillColor(sf::Color::White);
                inicializa();

                TexturaLobisomem& carregar = obterTexturaLobo();

                if (carregar.carregada)
                {
                    body.setTexture(&carregar.textura);

                    body.setTextureRect(sf::IntRect(
                        0, 0,
                        carregar.textura.getSize().x,
                        carregar.textura.getSize().y
                    ));
                }
            }

            Lobisomem::~Lobisomem()
            {

            }

            void Lobisomem::inicializa()
            {
                vel = sf::Vector2f(VELOCIDADE_LOBISOMEM_X, 0.0f);
                nivel_maldade = 2;
            }

            void Lobisomem::patrulhar()
            {
                sf::Vector2f posAtual = body.getPosition();
                float novoX =  posAtual.x;

                if(direcaoPatrulha == 0)
                {
                    novoX += vel.x;
                }
                else if (direcaoPatrulha == 1)
                {
                    novoX -= vel.x;
                }

                setPosicao(novoX, getY());

                if(relogioPatrulha.getElapsedTime().asSeconds() >= 2.0f)
                {
                    direcaoPatrulha = rand() % 2;
                    relogioPatrulha.restart();
                }
            }

            void Lobisomem::pular()
            {
                if(noChao)
                {
                    velocidadeY = -15;
                    noChao = false;
                }
            }

            void Lobisomem::pulosAleatorios()
            {
                if(relogioPulo.getElapsedTime().asSeconds() >= intervaloPulo)
                {
                    pular();
                    intervaloPulo = 1.5f + (rand() % 30) / 10.0f;
                    relogioPulo.restart();
                }
            }

            void Lobisomem::executar()
            {
                mover();
                pulosAleatorios();
                aplicarGravidade();
            }

            void Lobisomem::mover()
            {
                int largura = static_cast<int>(body.getSize().x);

                if(getX() <= 0)
                {
                    direcaoPatrulha = 0;
                    pular();
                }
                else if(getX() + largura >= 1900)
                {
                    direcaoPatrulha = 1;
                    pular();
                }
                
                patrulhar();
            }

            void Lobisomem::salvar()
            {
                salvarEm("Lobisomem.txt");
            }

            void Lobisomem::salvarDataBuffer(std::ostringstream& buffer) const
            {
                Inimigo::salvarDataBuffer(buffer);
                buffer << direcaoPatrulha << ' ' << intervaloPulo << ' ';
            }

            void Lobisomem::carregarDataBuffer(std::istringstream& buffer)
            {
                Inimigo::carregarDataBuffer(buffer);
                buffer >> direcaoPatrulha >> intervaloPulo;
            }

            void Lobisomem::danificar(Jogador* pJogador)
            {
                if(pJogador && pJogador->getVida() > 0)
                {
                    pJogador->receberDano(nivel_maldade * 1);
                }
            }
        }
    }
}