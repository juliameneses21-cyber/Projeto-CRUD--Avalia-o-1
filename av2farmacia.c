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
int main() {
    ListaProdutos* lista = criar_lista();
    if (lista == NULL) {
        printf("Erro ao inicializar o sistema.\n");
        return 1;
    }

    int opcao = 0;

    while (1) {
        printf("\n=== MENU DE AVALIACAO DE PRODUTOS ===\n");
        printf("1. REGISTRAR PRODUTO\n");
        printf("2. LISTAR PRODUTOS\n");
        printf("3. BUSCAR PRODUTO POR ID\n");
        printf("4. EDITAR PRODUTO\n");
        printf("5. EXCLUIR PRODUTO\n");
        printf("6. SAIR\n");
        printf("\nESCOLHA UMA OPCAO: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            int continuar = 1;

            while (continuar == 1) {
                char nome[50];
                int codigo;
                float nota;

                printf("Digite o nome do medicamento: ");
                scanf("%49s", nome);

                printf("Digite o codigo do produto: ");
                scanf("%d", &codigo);

                printf("Digite a nota (1.0 a 5.0): ");
                scanf("%f", &nota);

                int resultado = registrar_produto(lista, codigo, nome, nota);

                if (resultado == 1) {
                    printf("\nAvaliacao salva!\n");
                    printf("Resumo: Medicamento %s (ID: %d) recebeu nota %.2f.\n",
                           nome, codigo, nota);
                } else if (resultado == -1) {
                    printf("LIMITE DE PRODUTOS ATINGIDO!\n");
                    break;
                } else if (resultado == -2) {
                    printf("\nNota invalida!\n");
                }

                printf("\nDeseja avaliar outro produto? (1-Sim / 0-Nao): ");
                scanf("%d", &continuar);
            }
        }
        else if (opcao == 2) {
            printf("\n--- PRODUTOS REGISTRADOS ---\n");
            listar_produtos(lista);
        }
        else if (opcao == 3) {
            int id_busca;
            char nome_encontrado[50];
            float nota_encontrada;

            printf("\nDigite o ID que deseja pesquisar: ");
            scanf("%d", &id_busca);

            if (buscar_produto(lista, id_busca, nome_encontrado, &nota_encontrada)) {
                printf("\nProduto encontrado!\n");
                printf("ID: %d | Medicamento: %s | Nota: %.2f\n",
                       id_busca, nome_encontrado, nota_encontrada);
            } else {
                printf("\nProduto nao encontrado.\n");
            }
        }
        else if (opcao == 4) {
            int id_busca;
            char nome_encontrado[50];
            float nota_atual;

            printf("\nDigite o ID do produto que deseja modificar: ");
            scanf("%d", &id_busca);

            if (buscar_produto(lista, id_busca, nome_encontrado, &nota_atual)) {
                float nova_nota;

                printf("\nProduto encontrado: %s\n", nome_encontrado);
                printf("Digite a nova nota de eficacia (1.0 a 5.0): ");
                scanf("%f", &nova_nota);

                if (editar_produto(lista, id_busca, nova_nota) == 1) {
                    printf("Nota modificada com sucesso!\n");
                } else {
                    printf("Nota invalida! Alteracao cancelada.\n");
                }
            } else {
                printf("\nProduto nao encontrado.\n");
            }
        }
        else if (opcao == 5) {
            int id_busca;

            printf("\nDigite o ID do produto que deseja deletar: ");
            scanf("%d", &id_busca);

            if (excluir_produto(lista, id_busca)) {
                printf("\nProduto deletado com sucesso!\n");
            } else {
                printf("\nProduto nao encontrado.\n");
            }
        }
        else if (opcao == 6) {
            printf("\nSistema de avaliacao encerrado.\n");
            break;
        }
        else {
            printf("\nOpcao invalida! Escolha um numero de 1 a 6.\n");
        }
    }

    destruir_lista(lista);
    return 0;
}

