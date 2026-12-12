#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUTOS 100

typedef struct lista_produtos ListaProdutos;

ListaProdutos* criar_lista();
void destruir_lista(ListaProdutos* lista);

int registrar_produto(ListaProdutos* lista, int codigo, const char* nome, float nota);
void listar_produtos(const ListaProdutos* lista);
int buscar_produto(const ListaProdutos* lista, int codigo, char* nome_out, float* nota_out);
int editar_produto(ListaProdutos* lista, int codigo, float nova_nota);
int excluir_produto(ListaProdutos* lista, int codigo);

typedef struct {
    int codigo;
    char nome[50];
    float nota_eficacia;
} Produto;

struct lista_produtos {
    Produto itens[MAX_PRODUTOS];
    int total;
};

static int buscar_indice(const ListaProdutos* lista, int codigo) {
    for (int i = 0; i < lista->total; i++) {
        if (lista->itens[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

ListaProdutos* criar_lista() {
    ListaProdutos* lista = (ListaProdutos*) malloc(sizeof(ListaProdutos));
    if (lista != NULL) {
        lista->total = 0;
    }
    return lista;
}

void destruir_lista(ListaProdutos* lista) {
    free(lista);
}

int registrar_produto(ListaProdutos* lista, int codigo, const char* nome, float nota) {
    if (lista == NULL || lista->total >= MAX_PRODUTOS) {
        return -1; 
    }
    if (nota < 1.0f || nota > 5.0f) {
        return -2; 
    }

    int indice = lista->total;
    lista->itens[indice].codigo = codigo;
    strncpy(lista->itens[indice].nome, nome, sizeof(lista->itens[indice].nome) - 1);
    lista->itens[indice].nome[sizeof(lista->itens[indice].nome) - 1] = '\0';
    lista->itens[indice].nota_eficacia = nota;

    lista->total++;
    return 1; 
}

void listar_produtos(const ListaProdutos* lista) {
    if (lista == NULL || lista->total == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    for (int i = 0; i < lista->total; i++) {
        printf("ID: %d | Nome: %s | Nota: %.2f\n",
               lista->itens[i].codigo,
               lista->itens[i].nome,
               lista->itens[i].nota_eficacia);
    }
}

int buscar_produto(const ListaProdutos* lista, int codigo, char* nome_out, float* nota_out) {
    if (lista == NULL) return 0;

    int indice = buscar_indice(lista, codigo);
    if (indice == -1) {
        return 0; 
    }

    strcpy(nome_out, lista->itens[indice].nome);
    *nota_out = lista->itens[indice].nota_eficacia;
    return 1; 
}

int editar_produto(ListaProdutos* lista, int codigo, float nova_nota) {
    if (lista == NULL) return 0;

    int indice = buscar_indice(lista, codigo);
    if (indice == -1) {
        return 0; 
    }

    if (nova_nota < 1.0f || nova_nota > 5.0f) {
        return -2; 
    }

    lista->itens[indice].nota_eficacia = nova_nota;
    return 1; 
}

int excluir_produto(ListaProdutos* lista, int codigo) {
    if (lista == NULL) return 0;

    int indice = buscar_indice(lista, codigo);
    if (indice == -1) {
        return 0; 
    }

    for (int j = indice; j < lista->total - 1; j++) {
        lista->itens[j] = lista->itens[j + 1];
    }
    lista->total--;
    return 1; 
}

