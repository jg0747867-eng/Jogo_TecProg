#include "Ente.h"
#include "GerenciadorGrafico.h"
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace Tripulacao_Amaldicoada {

    Gerenciadores::GerenciadorGrafico* Ente::pGG = NULL;

    Ente::Ente() : ID(0), body(sf::Vector2f(100.f, 100.f))
    {
    }

    Ente::~Ente()
    {
    }

    void Ente::setGG(Gerenciadores::GerenciadorGrafico* pG)
    {
        pGG = pG;
    }

    void Ente::desenhar()
    {
        if (pGG != NULL)
        {
            pGG->desenharEnte(this);
        }
    }
    sf::RectangleShape& Ente::getBody()
    {
        return body;
    }
    
    void Ente::salvarDataBuffer(std::ostringstream& buffer) const
    {
        buffer << ID << ' '
            << body.getSize().x << ' ' << body.getSize().y << ' ';
    }

    void Ente::carregarDataBuffer(std::istringstream& buffer)
    {
        float larg, alt;
        buffer >> ID >> larg >> alt;
        body.setSize(sf::Vector2f(larg, alt));
    }
   
    bool Ente::carregarTextura(const char* caminho)
    {
        try {
            if (caminho == NULL) {
                throw std::runtime_error("Caminho da textura nulo.");
            }

            if (!texturaEntidade.loadFromFile(caminho)) {
                throw std::runtime_error(std::string("Erro ao carregar textura: ") + caminho);
            }

            body.setTexture(&texturaEntidade);

            return true;
        }
        catch (const std::exception& erro) {
            std::cout << erro.what() << std::endl;
            return false;
        }
    }
}

// imagens pegas e geradas atraves dos sites:
// https://chatgpt.com/c/6a32055d-4488-83e9-95c7-6b9d50bb2959