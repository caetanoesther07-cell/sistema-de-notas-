#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALUNOS 100
#define ARQUIVO_DADOS "notas_alunos.dat"

// Estrutura para armazenar dados do aluno
typedef struct {
    int matricula;
    float nota;
} Aluno;

// Função para limpar o buffer de entrada
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para salvar dados em arquivo
void salvar_dados(Aluno alunos[], int quantidade) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "wb");
    
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita!\n");
        return;
    }
    
    // Salva a quantidade de alunos
    fwrite(&quantidade, sizeof(int), 1, arquivo);
    
    // Salva os dados de cada aluno
    fwrite(alunos, sizeof(Aluno), quantidade, arquivo);
    
    fclose(arquivo);
    printf("\nDados salvos com sucesso em '%s'!\n", ARQUIVO_DADOS);
}

// Função para carregar dados do arquivo
int carregar_dados(Aluno alunos[]) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "rb");
    
    if (arquivo == NULL) {
        printf("Arquivo de dados nao encontrado. Iniciando com lista vazia.\n");
        return 0;
    }
    
    int quantidade;
    
    // Lê a quantidade de alunos
    fread(&quantidade, sizeof(int), 1, arquivo);
    
    if (quantidade > 0 && quantidade <= MAX_ALUNOS) {
        // Lê os dados dos alunos
        fread(alunos, sizeof(Aluno), quantidade, arquivo);
    } else {
        quantidade = 0;
    }
    
    fclose(arquivo);
    
    if (quantidade > 0) {
        printf("Dados carregados com sucesso! (%d aluno(s) encontrado(s))\n", quantidade);
    }
    
    return quantidade;
}

// Função para adicionar um novo aluno
void adicionar_aluno(Aluno alunos[], int *quantidade) {
    if (*quantidade >= MAX_ALUNOS) {
        printf("Numero maximo de alunos atingido!\n");
        return;
    }
    
    printf("\n--- ADICIONAR NOVO ALUNO ---\n");
    printf("Matricula: ");
    scanf("%d", &alunos[*quantidade].matricula);
    
    printf("Nota: ");
    scanf("%f", &alunos[*quantidade].nota);
    
    // Validar nota
    if (alunos[*quantidade].nota < 0 || alunos[*quantidade].nota > 10) {
        printf("Nota invalida! Deve estar entre 0 e 10.\n");
        return;
    }
    
    (*quantidade)++;
    printf("Aluno adicionado com sucesso!\n");
}

// Função para listar todos os alunos
void listar_alunos(Aluno alunos[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum aluno registrado!\n");
        return;
    }
    
    printf("\n========================================\n");
    printf("         LISTA DE ALUNOS E NOTAS        \n");
    printf("========================================\n");
    printf("%-15s %-10s\n", "Matricula", "Nota");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < quantidade; i++) {
        printf("%-15d %-10.2f\n", alunos[i].matricula, alunos[i].nota);
    }
    
    printf("========================================\n");
}

// Função para calcular a média das notas
void calcular_media(Aluno alunos[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum aluno registrado!\n");
        return;
    }
    
    float soma = 0;
    
    for (int i = 0; i < quantidade; i++) {
        soma += alunos[i].nota;
    }
    
    float media = soma / quantidade;
    printf("\nMedia das notas: %.2f\n", media);
}

// Função para encontrar a maior nota
void maior_nota(Aluno alunos[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum aluno registrado!\n");
        return;
    }
    
    float maior = alunos[0].nota;
    int indice = 0;
    
    for (int i = 1; i < quantidade; i++) {
        if (alunos[i].nota > maior) {
            maior = alunos[i].nota;
            indice = i;
        }
    }
    
    printf("\nMaior nota: %.2f (Matricula: %d)\n", maior, alunos[indice].matricula);
}

// Função para encontrar a menor nota
void menor_nota(Aluno alunos[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum aluno registrado!\n");
        return;
    }
    
    float menor = alunos[0].nota;
    int indice = 0;
    
    for (int i = 1; i < quantidade; i++) {
        if (alunos[i].nota < menor) {
            menor = alunos[i].nota;
            indice = i;
        }
    }
    
    printf("\nMenor nota: %.2f (Matricula: %d)\n", menor, alunos[indice].matricula);
}

// Função para buscar aluno por matricula
void buscar_aluno(Aluno alunos[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum aluno registrado!\n");
        return;
    }
    
    int matricula;
    printf("\nDigite a matricula a buscar: ");
    scanf("%d", &matricula);
    
    for (int i = 0; i < quantidade; i++) {
        if (alunos[i].matricula == matricula) {
            printf("\nAluno encontrado!\n");
            printf("Matricula: %d\n", alunos[i].matricula);
            printf("Nota: %.2f\n", alunos[i].nota);
            return;
        }
    }
    
    printf("\nAluno nao encontrado!\n");
}

// Função para exibir o menu
void exibir_menu() {
    printf("\n========================================\n");
    printf("    SISTEMA DE GERENCIAMENTO DE NOTAS   \n");
    printf("========================================\n");
    printf("1. Adicionar novo aluno\n");
    printf("2. Listar todos os alunos\n");
    printf("3. Calcular media das notas\n");
    printf("4. Encontrar maior nota\n");
    printf("5. Encontrar menor nota\n");
    printf("6. Buscar aluno por matricula\n");
    printf("7. Salvar dados\n");
    printf("8. Sair\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

// Função principal
int main() {
    Aluno alunos[MAX_ALUNOS];
    int quantidade = 0;
    int opcao;
    
    printf("====== SISTEMA DE NOTAS DOS ALUNOS ======\n");
    printf("Carregando dados...\n");
    
    // Carrega dados do arquivo ao iniciar
    quantidade = carregar_dados(alunos);
    
    // Loop do menu
    while (1) {
        exibir_menu();
        scanf("%d", &opcao);
        limpar_buffer();
        
        switch (opcao) {
            case 1:
                adicionar_aluno(alunos, &quantidade);
                break;
                
            case 2:
                listar_alunos(alunos, quantidade);
                break;
                
            case 3:
                calcular_media(alunos, quantidade);
                break;
                
            case 4:
                maior_nota(alunos, quantidade);
                break;
                
            case 5:
                menor_nota(alunos, quantidade);
                break;
                
            case 6:
                buscar_aluno(alunos, quantidade);
                break;
                
            case 7:
                salvar_dados(alunos, quantidade);
                break;
                
            case 8:
                printf("\nDeseja salvar os dados antes de sair? (s/n): ");
                char resposta;
                scanf("%c", &resposta);
                
                if (resposta == 's' || resposta == 'S') {
                    salvar_dados(alunos, quantidade);
                }
                
                printf("Encerrando programa...\n");
                return 0;
                
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    }
    
    return 0;
}