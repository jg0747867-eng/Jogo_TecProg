#include "Entidade.h"
#include <iomanip>
#include <limits>

#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace Tripulacao_Amaldicoada {
    namespace Entidades {
        Entidade::Entidade() :
            x(0),
            y(0),
            velocidadeY(0),
            noChao(false),
            quedaLenta(false),
            ativo(true) {}

        Entidade::~Entidade() {}

        void Entidade::setPosicao(int x, int y) {
            this->x = x;
            this->y = y;

            body.setPosition(static_cast<float>(this->x), static_cast<float>(this->y));
        }
        int Entidade::getX() const {
            return x;
        }
        int Entidade::getY() const {
            return y;
        }
        int Entidade::getVelocidadeY() const {
            return velocidadeY;
        }
        void Entidade::zerarVelocidadeY() {
            velocidadeY = 0;
        }
        void Entidade::setNoChao(bool estado) {
            noChao = estado;
        }
        void Entidade::aplicarGravidade()
        {
            if (noChao && velocidadeY >= 0)
            {
                velocidadeY = 0;
                return;
            }

            const int gravidade = 1;
            const int velocidadeMaxima = quedaLenta ? 2 : 20;

            velocidadeY += gravidade;

            if (velocidadeY > velocidadeMaxima)
            {
                velocidadeY = velocidadeMaxima;
            }

            setPosicao(getX(), getY() + velocidadeY);
        }
        void Entidade::ativar() {
            ativo = true;
        }

        void Entidade::desativar() {
            ativo = false;
            setPosicao(-1000, -1000);
        }

        bool Entidade::estaAtivo() const {
            return ativo;
        }

        void Entidade::salvarDataBuffer(std::ostringstream& buffer) const
        {
            Ente::salvarDataBuffer(buffer);          // sobe a cadeia
            buffer << x << ' ' << y << ' ' << velocidadeY << ' '
                << noChao << ' ' << quedaLenta << ' ' << ativo << ' ';
        }

        void Entidade::carregarDataBuffer(std::istringstream& buffer)
        {
            Ente::carregarDataBuffer(buffer);
            int novoX, novoY;
            buffer >> novoX >> novoY >> velocidadeY >> noChao >> quedaLenta >> ativo;
            setPosicao(novoX, novoY);                // atualiza o body também!
        }

        void Entidade::pular()
        {
            if (noChao)
            {
                velocidadeY = -25;
                noChao = false;
            }
        }

        void Entidade::setQuedaLenta(bool lento)
        {
            quedaLenta = lento;
        }

        void Entidade::salvarEm(const char* nomeArquivo)
        {
            std::ofstream arquivo(nomeArquivo, std::ios::app);
            std::ostringstream buffer;
            buffer << std::setprecision(std::numeric_limits<float>::max_digits10);
            salvarDataBuffer(buffer);                           
            arquivo << buffer.str() << '\n';
        }

    }
}
