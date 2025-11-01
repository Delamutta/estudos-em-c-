#include <stdio.h>
#include <string.h>


typedef struct {
    char nome[50];
    float preco_unitario;
    
} Produto;

typedef struct {
    char nome[50];
    float preco_unitario;
    int quantidade;
} ItemCompra;


#define MAX_CATALOGO 5
Produto catalogo[MAX_CATALOGO] = {
    {"Notebook Gamer", 3499.99, 0},
    {"Mouse Sem Fio", 45.50, 0},
    {"Teclado Mecânico", 189.90, 0},
    {"Monitor 27 Polegadas", 1250.00, 0},
    {"Webcam HD", 79.99, 0}
};


void exibir_catalogo() {
    printf("\n==================================\n");
    printf("📚 PRODUTOS DISPONÍVEIS\n");
    printf("==================================\n");
    printf("CÓD. | NOME DO PRODUTO          | PREÇO\n");
    printf("-----|--------------------------|---------\n");
    for (int i = 0; i < MAX_CATALOGO; i++) {
        
        printf("%-4d | %-24s | R$ %.2f\n", 
               i + 1, 
               catalogo[i].nome, 
               catalogo[i].preco_unitario);
    }
    printf("==================================\n");
}



void adicionar_item_do_catalogo(ItemCompra *item) {
    int codigo_produto;
    int quantidade;

    
    printf("\nDigite o CÓDIGO do produto que deseja (1 a %d): ", MAX_CATALOGO);
    if (scanf("%d", &codigo_produto) != 1) {
        printf("⚠️ Leitura de código falhou. Cancelando adição.\n");
        item->quantidade = 0; 
        return;
    }

    
    if (codigo_produto < 1 || codigo_produto > MAX_CATALOGO) {
        printf("⚠️ Código de produto inválido! Tente novamente.\n");
        item->quantidade = 0; 
        return;
    }
    
    
    int indice = codigo_produto - 1;

    
    printf("Digite a QUANTIDADE que deseja: ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0) {
        printf("⚠️ Quantidade inválida! Usando 1.\n");
        quantidade = 1;
    }

    
    strcpy(item->nome, catalogo[indice].nome);
    item->preco_unitario = catalogo[indice].preco_unitario;
    item->quantidade = quantidade;
}


float calcular_valor_total(ItemCompra itens[], int num_itens) {
    float total = 0.0;
    for (int i = 0; i < num_itens; i++) {
        total += itens[i].preco_unitario * itens[i].quantidade;
    }
    return total;
}


#define MAX_CARRINHO 20 

int main() {
    ItemCompra carrinho[MAX_CARRINHO];
    int num_itens = 0;
    int opcao;
    
    printf("🛒 INÍCIO DA COMPRA - BEM-VINDO(A)!\n");

    do {
        
        exibir_catalogo();
        
        
        if (num_itens >= MAX_CARRINHO) {
            printf("\n⚠️ Limite máximo de %d itens atingido! Finalizando a compra.\n", MAX_CARRINHO);
            break;
        }

        
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        
        ItemCompra novo_item;
        adicionar_item_do_catalogo(&novo_item);
        
        if (novo_item.quantidade > 0) {
            
            carrinho[num_itens] = novo_item;
            num_itens++; 
            printf("\n✅ Item **%s** adicionado com sucesso!\n", novo_item.nome);
        } else {
            
            printf("\nNão foi possível adicionar o item.\n");
        }


        printf("\n----------------------------------\n");
        printf("Deseja adicionar **outro item**?\n");
        printf("[1] Sim (Continuar Comprando)\n");
        printf("[0] Não (Finalizar Compra)\n");
        printf("Sua opção: ");
        
        if (scanf("%d", &opcao) != 1) {
            opcao = 0; 
        }
        
    } while (opcao != 0);

    
    
    if (num_itens == 0) {
        printf("\nCompra finalizada. Carrinho vazio.\n");
    } else {
        
        float valor_final = calcular_valor_total(carrinho, num_itens);
        
        printf("\n==================================\n");
        printf("🧾 **RESUMO FINAL DA COMPRA** (%d itens diferentes)\n", num_itens);
        printf("==================================\n");
        
        
        for (int i = 0; i < num_itens; i++) {
            float subtotal = carrinho[i].preco_unitario * carrinho[i].quantidade;
            printf("%d x %s (R$ %.2f un.)\n", 
                   carrinho[i].quantidade, 
                   carrinho[i].nome, 
                   carrinho[i].preco_unitario);
            printf("   -> Subtotal: R$ %.2f\n", subtotal);
        }
        
        printf("----------------------------------\n");
        printf("💰 **VALOR TOTAL A PAGAR: R$ %.2f**\n", valor_final);
        printf("==================================\n");
    }

    return 0;
}