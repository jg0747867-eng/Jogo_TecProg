#ifndef ENTE_H_
#define	ENTE_H_

#include <iostream>
#include "SFML/Graphics.hpp"

namespace Tripulacao_Amaldicoada {
    namespace Gerenciadores {
        class GerenciadorGrafico;
    }
    class Ente
    {
    protected:
        int ID;
        static Gerenciadores::GerenciadorGrafico* pGG;
        sf::Texture texturaEntidade;
        sf::RectangleShape body;

    public:
        Ente();
        virtual ~Ente();

        virtual void executar() = 0;
        void desenhar();
        
        virtual void salvarDataBuffer(std::ostringstream& buffer) const;
        virtual void carregarDataBuffer(std::istringstream& buffer);


        static void setGG(Gerenciadores::GerenciadorGrafico* pG);
        bool carregarTextura(const char* caminho);

        sf::RectangleShape& getBody();
    };
}




#endif