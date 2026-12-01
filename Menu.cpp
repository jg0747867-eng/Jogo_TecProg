#include <iostream>
#include <algorithm>
#include "Menu.h"
#include <string>
#include <fstream>
#include "Ente.h"

namespace Tripulacao_Amaldicoada {
        Menu::Menu() :
            telaAtual(MENU_PRINCIPAL),
            faseSelecionada(1),
            quantidadeJogadores(1),
            pontuacaoFinal(0),
            semSave(false)
        {
            fonte.loadFromFile("assets/fonte.ttf");

            titulo.setFont(fonte);
            titulo.setCharacterSize(55);
            titulo.setFillColor(sf::Color(235, 203, 131));
            titulo.setString("Definir");

            if (!texturaFundo.loadFromFile("assets/menu.png")) {
                std::cout << "Erro ao carregar fundo do menu!" << std::endl;
            }
            else {
                fundo.setTexture(texturaFundo);

                sf::Vector2u tamanho = texturaFundo.getSize();

                fundo.setScale(
                    1920.f / tamanho.x,
                    1080.f / tamanho.y
                );
            }
            carregarRanking();

        }

        Menu::~Menu()
        {
        }

        void Menu::adicionarBotao(
            const std::string& texto,
            Acao acao,
            float x,
            float y
        )
        {
            Botao botao;

            botao.acao = acao;

            botao.forma.setSize(sf::Vector2f(360.f, 65.f));
            botao.forma.setPosition(x, y);
            botao.forma.setFillColor(sf::Color::Transparent);

            botao.texto.setFont(fonte);
            botao.texto.setString(texto);
            botao.texto.setCharacterSize(27);
            botao.texto.setFillColor(sf::Color(235, 203, 131));

            sf::FloatRect limites = botao.texto.getLocalBounds();

            botao.texto.setOrigin(
                limites.left + limites.width / 2.f,
                limites.top + limites.height / 2.f
            );

            botao.texto.setPosition(
                x + 180.f,
                y + 32.5f
            );

            botoes.push_back(botao);
        }

        void Menu::criarBotoes(sf::RenderWindow& janela)
        {
            botoes.clear();

            float centroX = janela.getSize().x / 2.f;
            float centroY = janela.getSize().y / 2.f;

            if (telaAtual == MENU_PRINCIPAL) {

                titulo.setString("Tripulacao Amaldicoada");

                adicionarBotao(
                    "NOVO JOGO",
                    NOVO_JOGO,
                    centroX - 180.f,
                    centroY - 60.f
                );

                adicionarBotao(
                    "CONTINUAR",
                    CONTINUAR,
                    centroX - 180.f,
                    centroY + 0.f
                );

                adicionarBotao(
                    "RANK",
                    RANK,
                    centroX - 180.f,
                    centroY + 60.f
                );

                adicionarBotao(
                    "SAIR",
                    SAIR,
                    centroX - 180.f,
                    centroY + 110.f
                );
            }

            else if (telaAtual == SELECIONAR_FASE) {

                titulo.setString("SELECIONE A FASE");

                adicionarBotao(
                    "FASE 1",
                    FASE_1,
                    centroX - 180.f,
                    centroY - 60.f
                );

                adicionarBotao(
                    "FASE 2",
                    FASE_2,
                    centroX - 180.f,
                    centroY + 20.f
                );

                adicionarBotao(
                    "VOLTAR",
                    VOLTAR_MENU,
                    centroX - 180.f,
                    centroY + 100.f
                );
            }

            else if (telaAtual == SELECIONAR_JOGADORES) {

                titulo.setString("QUANTIDADE DE JOGADORES");

                adicionarBotao(
                    "1 JOGADOR",
                    UM_JOGADOR,
                    centroX - 180.f,
                    centroY - 60.f
                );

                adicionarBotao(
                    "2 JOGADORES",
                    DOIS_JOGADORES,
                    centroX - 180.f,
                    centroY + 20.f
                );

                adicionarBotao(
                    "VOLTAR",
                    VOLTAR_MENU,
                    centroX - 180.f,
                    centroY + 100.f
                );
            }
            else if (telaAtual == TELA_RANKING) {

                titulo.setString("RANKING");

                adicionarBotao(
                    "VOLTAR",
                    VOLTAR_MENU,
                    centroX - 180.f,
                    centroY + 180.f
                );
            }
            else if (telaAtual == MENU_PAUSA)
            {
                titulo.setString("JOGO PAUSADO");

                adicionarBotao(
                    "CONTINUAR",
                    CONTINUAR,
                    centroX - 180.f,
                    centroY - 120.f
                );

                adicionarBotao(
                    "REINICIAR",
                    REINICIAR,
                    centroX - 180.f,
                    centroY - 10.f
                );

                adicionarBotao(
                    "MENU PRINCIPAL",
                    VOLTAR_MENU,
                    centroX - 180.f,
                    centroY + 55.f
                );

                adicionarBotao(
                    "SAIR",
                    SAIR,
                    centroX - 180.f,
                    centroY + 110.f
                );

                adicionarBotao(
                    "SALVAR",
                    SALVAR,
                    centroX - 180.f,
                    centroY - 60.f
                );
            }
            else if (telaAtual == DIGITAR_NOME)
            {
                titulo.setString("DIGITE SEU NOME");

                adicionarBotao(
                    "CONTINUAR",
                    CONFIRMAR_NOME,
                    centroX - 180.f,
                    centroY + 80.f
                );
            }
            else if (telaAtual == TELA_RESULTADO)
            {
                titulo.setString("FIM DE JOGO");

                adicionarBotao(
                    "VOLTAR AO MENU",
                    CONFIRMAR_RESULTADO,
                    centroX - 180.f,
                    centroY + 150.f
                );
            }

            sf::FloatRect limites = titulo.getLocalBounds();

            titulo.setOrigin(
                limites.left + limites.width / 2.f,
                limites.top + limites.height / 2.f
            );

            titulo.setPosition(centroX, centroY - 200.f);
        }

        void Menu::desenhar(sf::RenderWindow& janela)
        {
            janela.draw(fundo);
            criarBotoes(janela);
            janela.draw(titulo);

            if (telaAtual == TELA_RANKING) {
                desenharRanking(janela);
            }

            for (unsigned int i = 0; i < botoes.size(); i++) {
                janela.draw(botoes[i].forma);
                janela.draw(botoes[i].texto);
            }
            if (telaAtual == DIGITAR_NOME)
            {
                sf::Text textoNome;
                textoNome.setFont(fonte);
                textoNome.setCharacterSize(30);
                textoNome.setFillColor(sf::Color::White);
                textoNome.setString(nomeJogador + "_");

                sf::FloatRect limites = textoNome.getLocalBounds();

                textoNome.setOrigin(
                    limites.left + limites.width / 2.f,
                    limites.top + limites.height / 2.f
                );

                textoNome.setPosition(
                    janela.getSize().x / 2.f,
                    janela.getSize().y / 2.f
                );

                janela.draw(textoNome);
            }
            if (telaAtual == TELA_RESULTADO)
            {
                sf::Text resultado;
                resultado.setFont(fonte);
                resultado.setCharacterSize(35);
                resultado.setFillColor(sf::Color::White);

                resultado.setString(
                    nomeFinal + "          " +
                    std::to_string(pontuacaoFinal) + " pontos"
                );

                sf::FloatRect limites = resultado.getLocalBounds();

                resultado.setOrigin(
                    limites.left + limites.width / 2.f,
                    limites.top + limites.height / 2.f
                );

                resultado.setPosition(
                    janela.getSize().x / 2.f,
                    janela.getSize().y / 2.f
                );

                janela.draw(resultado);
            }

            if (semSave && telaAtual == MENU_PRINCIPAL)
            {
                sf::Text aviso("Nenhum jogo salvo encontrado!", fonte, 24);
                aviso.setFillColor(sf::Color::Red);
                aviso.setPosition(janela.getSize().x / 2.f - 170.f, janela.getSize().y / 2.f + 190.f);    janela.draw(aviso);
            }
        }

        Menu::Resultado Menu::tratarEventos(
            sf::Event evento,
            sf::RenderWindow& janela
        )
        {
            if (telaAtual == DIGITAR_NOME &&
                evento.type == sf::Event::TextEntered)
            {
                if (evento.text.unicode == 8)
                {
                    if (!nomeJogador.empty())
                        nomeJogador.pop_back();
                }
                else if (evento.text.unicode >= 32 &&
                    evento.text.unicode < 127 &&
                    nomeJogador.size() < 16)
                {
                    nomeJogador += static_cast<char>(
                        evento.text.unicode
                        );
                }

                return NENHUM;
            }

            if (evento.type != sf::Event::MouseButtonPressed ||
                evento.mouseButton.button != sf::Mouse::Left) {
                return NENHUM;
            }

            criarBotoes(janela);

            sf::Vector2f mouse = janela.mapPixelToCoords(
                sf::Vector2i(
                    evento.mouseButton.x,
                    evento.mouseButton.y
                )
            );

            semSave = false;

            for (unsigned int i = 0; i < botoes.size(); i++) {

                if (!botoes[i].forma.getGlobalBounds().contains(mouse))
                    continue;

                switch (botoes[i].acao) {

                case NOVO_JOGO:
                    nomeJogador.clear();
                    telaAtual = DIGITAR_NOME;
                    break;

               case CONTINUAR:

                   if (telaAtual == MENU_PAUSA)
                       return RETOMAR_PARTIDA;

                   return CONTINUAR_PARTIDA;

               case RANK:
                   telaAtual = TELA_RANKING;
                   break;

               case SAIR:
                   return SAIR_DO_JOGO;

               case FASE_1:
                   faseSelecionada = 1;
                   telaAtual = SELECIONAR_JOGADORES;
                   break;

               case FASE_2:
                   faseSelecionada = 2;
                   telaAtual = SELECIONAR_JOGADORES;
                   break;

               case UM_JOGADOR:
                   quantidadeJogadores = 1;
                   telaAtual = MENU_PRINCIPAL;
                   return INICIAR_PARTIDA;

               case DOIS_JOGADORES:
                   quantidadeJogadores = 2;
                   telaAtual = MENU_PRINCIPAL;
                   return INICIAR_PARTIDA;

               case REINICIAR:
                   return REINICIAR_FASE;

               case VOLTAR_MENU:

                   if (telaAtual == MENU_PAUSA)
                       return VOLTAR_MENU_PRINCIPAL;

                   if (telaAtual == SELECIONAR_FASE)
                       telaAtual = MENU_PRINCIPAL;

                   else if (telaAtual == SELECIONAR_JOGADORES)
                       telaAtual = SELECIONAR_FASE;

                   else if (telaAtual == TELA_RANKING)
                       telaAtual = MENU_PRINCIPAL;

                   break;

               case CONFIRMAR_NOME:

                   if (nomeJogador.empty())
                       nomeJogador = "Pirata";

                   telaAtual = SELECIONAR_FASE;
                   break;

               case CONFIRMAR_RESULTADO:
                   telaAtual = MENU_PRINCIPAL;
                   return VOLTAR_MENU_PRINCIPAL;
                
                case SALVAR:
                    return SALVAR_PARTIDA;
               }

           }

           return NENHUM;
       }

       int Menu::getFaseSelecionada() const
        {
           return faseSelecionada;
       }

       int Menu::getQuantidadeJogadores() const
       {
           return quantidadeJogadores;
       }

       void Menu::desenharRanking(sf::RenderWindow& janela)
       {
           sf::Text texto;
           texto.setFont(fonte);
           texto.setCharacterSize(30);
           texto.setFillColor(sf::Color(235, 203, 131));

           std::string resultado = "";

           int limite = std::min(5, (int)pontuacoes.size());

           for (int i = 0; i < limite; i++) {
               resultado += std::to_string(i + 1) + " - ";
               resultado += pontuacoes[i].first + " : ";
               resultado += std::to_string(pontuacoes[i].second);
               resultado += "\n";
           }

           if (pontuacoes.empty()) {
               resultado = "Nenhuma pontuacao registrada";
           }

           texto.setString(resultado);

           sf::FloatRect limites = texto.getLocalBounds();

           texto.setOrigin(
               limites.left + limites.width / 2.f,
               limites.top + limites.height / 2.f
           );

           texto.setPosition(
               janela.getSize().x / 2.f,
               janela.getSize().y / 2.f
           );

           janela.draw(texto);
       }

       void Menu::abrirPausa()
       {
           telaAtual = MENU_PAUSA;
       }

       void Menu::abrirMenuPrincipal()
       {
           telaAtual = MENU_PRINCIPAL;
       }

       void Menu::desenharPausa(sf::RenderWindow& janela)
       {
           criarBotoes(janela);

           sf::RectangleShape escurecimento;

           escurecimento.setSize(sf::Vector2f(
               (float)janela.getSize().x,
               (float)janela.getSize().y
           ));

           escurecimento.setFillColor(
               sf::Color(0, 0, 0, 170)
           );

           janela.draw(escurecimento);
           janela.draw(titulo);

           for (unsigned int i = 0; i < botoes.size(); i++) {
               janela.draw(botoes[i].forma);
               janela.draw(botoes[i].texto);
           }
       }

       void Menu::registrarResultado(int pontos)
       {
           nomeFinal = nomeJogador.empty() ? "Pirata" : nomeJogador;
           pontuacaoFinal = pontos;

           pontuacoes.push_back(
               std::make_pair(nomeFinal, pontuacaoFinal)
           );

           std::sort(
               pontuacoes.begin(),
               pontuacoes.end(),
               [](const std::pair<std::string, int>& a,
                  const std::pair<std::string, int>& b) {
                   return a.second > b.second;
               }
           );

           if (pontuacoes.size() > 5)
           {
               pontuacoes.resize(5);
           }

           salvarRanking();
       }
       
       void Menu::salvarRanking()
       {
           std::ofstream arquivo("ranking.txt");
           if (!arquivo.is_open())
               return;

           int limite = std::min(5, (int)pontuacoes.size());
           for (int i = 0; i < limite; i++)
           {
               arquivo << pontuacoes[i].first << ' ' << pontuacoes[i].second << '\n';
           }

           arquivo.close();
       }

       void Menu::carregarRanking()
       {
           std::ifstream arquivo("ranking.txt");
           if (!arquivo.is_open())
               return;

           pontuacoes.clear();

           std::string linha;
           while (std::getline(arquivo, linha))
           {
               size_t posEspaco = linha.rfind(' ');
               if (posEspaco == std::string::npos)
                   continue;

               std::string nome = linha.substr(0, posEspaco);
               int pontos = std::stoi(linha.substr(posEspaco + 1));

               pontuacoes.push_back(std::make_pair(nome, pontos));
           }

           arquivo.close();
       }

       void Menu::abrirResultado()
       {
           telaAtual = TELA_RESULTADO;
       }
}

// C�digo adaptado de:
// https://github.com/terroo/menu-sfml
// Modificado para atender os requisitos do trabalho e nossas especifica��es