#include "ListaEntidade.h"
#include "Osso.h"

namespace Tripulacao_Amaldicoada
{
    namespace Listas
    {
        ListaEntidades::ListaEntidades(): LEs()
        {
            limpaLista();
        }

        ListaEntidades::~ListaEntidades()
        {
            limpaLista();
        }

        void ListaEntidades::limpaLista()
        {
            LEs.limpaLista();
        }

        void ListaEntidades::incluir(Entidades::Entidade* pE)
        {
            if(pE)
                LEs.incluir(pE);
        }

        void ListaEntidades::apagar(Entidades::Entidade* pE)
        {
            if (pE)
            {
                LEs.apagar(pE);
            }
        }

        void ListaEntidades::apagar(size_t indice)
        {
            LEs.apagar(indice);
        }

        Entidades::Entidade* ListaEntidades::operator[](int indice) const
        {
            return LEs[indice];
        }

        void ListaEntidades::percorrer()
        {
            LEs.percorrer();
        }
        void ListaEntidades::desenhar() {
            for (int i = 0; i < LEs.getTamanho(); i++) {
                Entidades::Entidade* pEntidade = LEs[i];

                if (pEntidade != NULL && pEntidade->estaAtivo()) {
                    pEntidade->desenhar();
                }
            }
        }
        
        void ListaEntidades::salvar()
        {
            for (int i = 0; i < (int)LEs.getTamanho(); i++)
            {
                Entidades::Entidade* pEntidade = LEs[i];
                if (pEntidade != NULL && (pEntidade->estaAtivo() || dynamic_cast<Entidades::Osso*>(pEntidade) != NULL))
                {
                    pEntidade->salvar();
                }
            }
        }

    }
}