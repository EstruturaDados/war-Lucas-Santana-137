#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para strcspn()
#include <time.h>

// Variáveis globais
int maxTerritorios;
int nTeritorios = 0;
int idMissao;
struct Territorio *mapa;

// Missões das missões
char missoes[5][30] = {
    "Time Branco: Destrua o time verde",
    "Time Amarelo: Conquiste o mundo",
    "Time Azul: Capture a USSR",
    "Time Vermelho: Destrua o time azul",
    "Time Verde: Capture a China"
};

// Estrutura do mapa
struct Territorio
{
    char nome[15];
    char cor[10];
    int tropas;
};

// Limpa o buffer
void limparBufferEntrada()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ; // Tira do \n do scanf
};


void exibirMenuJogo() {
    printf("===========================\n");
    printf("    War v0.3\n");
    printf("===========================\n");
    printf("1 - Cadastrar territorio\n");
    printf("2 - Listar todos \n");
    printf("3 - Atacar \n");
    printf("0 - Sair\n");
    printf("===========================\n");
    printf("Escolha uma opcao: ");
}

// Função de cadastro de território
void cadastrarTerritorio()
{
    if (nTeritorios < maxTerritorios)
    {
        // Coleta o nome
        printf("Digite o nome do territorio (Max: 15 letras): ");
        fgets(mapa[nTeritorios].nome, 30, stdin);
        // coleta a cor do territorio
        printf("Digite a cor a qual o territorio pertence (Max: 10 letras): ");
        fgets(mapa[nTeritorios].cor, 10, stdin);
        // Faz um abra-cadabra com as quebras de linha
        mapa[nTeritorios].nome[strcspn(mapa[nTeritorios].nome, "\n")] = '\0';
        mapa[nTeritorios].cor[strcspn(mapa[nTeritorios].cor, "\n")] = '\0';
        // Coleta a quantia de tropas
        printf("Digite a quantia de tropas: ");
        scanf("%d", &mapa[nTeritorios].tropas);
        limparBufferEntrada();
        // Incrementa o contador
        nTeritorios++;
        printf("\n Cadastro concluido \n");
    }
    else
    {
        // Se tiver cheio
        printf("\n Mapa preenchido \n");
    };
}

// Lista os terrirórios
void listarTerritório()
{
    // Verica se está vazio
    if (nTeritorios == 0)
    {
        printf("Nenhum mapa cadastrado. \n");
    }
    else
    { // Vai item por item
        printf("===========================\n");
        for (int i = 0; i < nTeritorios; i++)
        {
            size_t lNome = 16 - strlen(mapa[i].nome);
            size_t lCor = 11 - strlen(mapa[i].cor);
            printf("%-*s", lNome,mapa[i].nome);
            printf("(Exercito %-*s,", lCor,mapa[i].cor);
            printf("Tropas: %d)\n", mapa[i].tropas);
        };
        ;
    };
}

// Verficica condição de vitoria
int verificarVitoria(int atk, int def) {
    switch (idMissao)
    {
    case 0:
        if (mapa[atk].cor == "Branco") {
            for (int i = 0; i < nTeritorios; i++){
                if (mapa[i].cor == "Verde") {
                    continue;
                } else {
                    printf("Vitória com sucesso");
                    return 0;
                    break;
                };
            };
        };
        break;
    case 1:
        if (mapa[atk].cor == "Amarelo") {
            for (int i = 0; i < nTeritorios; i++) {
                if (mapa[i].cor != "Amarelo") {
                    break;
                } else {
                    printf ("Vitória com sucesso");
                    return 0;
                    break;
                }
            }
        }
        break;
    case 2: 
        if (mapa[atk].cor == "Azul") {
            if (mapa[def].nome == "USSR") {
                printf ("Vitória com sucesso");
                return 0;
                break;
            }
        }
        break;
    case 3: 
        if (mapa[atk].cor == "Vermelho") {
            for (int i = 0; i < nTeritorios; i++){
                if (mapa[i].cor == "Azul") {
                    continue;
                } else {
                    printf("Vitória com sucesso");
                    return 0;
                    break;
                };
            };
        }        
        break;
    case 4:
        if (mapa[atk].cor == "Verde") {
            if (mapa[def].nome == "China") {
                printf ("Vitória com sucesso");
                return 0;
                break;
            }
        }
        break;
    default:
        return 999;
        break;
    }
}

void atacar()
{
    // int rolada = (rand() % 6) + 1;
    // Variáveis locais
    int atacante, defensor;
    int dadoAtaque, dadoDefesa;
    do
    {
        
        // Listar para informar o usuário
        printf("===========================\n");
        printf("    MUNDO ATUAL \n");
        printf("===========================\n");
        listarTerritório();
        printf("===========================\n");
        printf("Missao: %s", missoes[idMissao]); // Missão do jogador
        // Escolher o atacante
        printf("=== Fase de ataque ===\n\n");
        printf("Digite o terrirório atacante (1 a %d, ou 0 para sair): ", nTeritorios);
        scanf("%d", &atacante);
        limparBufferEntrada();
        // Escolher o defensor
        printf("Digite o terrirório defensor (1 a %d): ", nTeritorios);
        scanf("%d", &defensor);
        limparBufferEntrada();

        // Teste dos inputs
        if (atacante == 0) {
            continue;
        }else if ((atacante < 0) || (atacante > nTeritorios))
        {
            printf("Erro: Atacante Fora dos limites :( \n"); // Atacante inválido
        }
        else
        {
            if ((defensor < 0) || (defensor > nTeritorios))
            {
                printf("Erro: Defensor Fora dos limites :( \n"); // Defensor inválido
            }
            else if (defensor == atacante)
            {
                printf("Erro: Atacante e Defensor Iguais :( \n"); // Atacando a si mesmo
            }
            else
            { // Faz o ataque
                printf("---------\n");
                dadoAtaque = ((rand()) % 6) + 1;
                dadoDefesa = ((rand()) % 6) + 1;
                printf("Valor do atacante: %d \n", dadoAtaque);
                printf("Valor do defensor: %d \n", dadoDefesa);

                if (dadoAtaque > dadoDefesa)
                { // Atacante vitorioso
                    printf("VITORIA DO ATAQUE! O defensor perdeu 1 tropa\n");
                    printf("O território %s, foi conquistado pelo exercito %s. \n", mapa[defensor - 1].nome, mapa[atacante - 1].cor);
                    mapa[atacante - 1].tropas = mapa[atacante - 1].tropas / 2 + 1; // atualizando tropas
                    mapa[defensor - 1].tropas = mapa[atacante - 1].tropas / 2;
                    // Mudando as cores
                    /*for (int i = 0; i < 10; i++) { // Forma equivalente
                        mapa[defensor-1].cor[i] = mapa[atacante-1].cor[i];
                    }*/
                    strcpy(mapa[defensor-1].cor, mapa[atacante-1].cor);
                    
                    atacante = verificarVitoria(atacante - 1,defensor - 1); // Testa se a missão foi concluida e sai se for o caso
                }
                else
                { // Defensor vitorioso
                    printf("FRACASSO DO ATAQUE! O atacante perdeu 1 tropa\n");
                    mapa[atacante - 1].tropas--; // Atualização das tropas do atacante
                }
            };
        };
        printf("\n Aperte Enter para continuar...");
        getchar();
    } while (atacante != 0);
}

// Função Principal
int main()
{
    srand(time(NULL)); // Semente do número aleatório
    idMissao = rand() % 5;
    int opcao;
    // Pede ao usuário quantos territórios se deseja usar
    printf("Por favor insira o numero máximo de territórios que se deseja: ");
    scanf("%d", &maxTerritorios);
    limparBufferEntrada(); // Tira do \n do scanf
    
    // Inicialização do ponteiro dos terrirórios
    mapa = (struct Territorio *)calloc(maxTerritorios, sizeof(struct Territorio));
    // Teste de memória
    if (mapa == NULL)
    {
        printf("Erro: Falha de memória.\n");
        return 1;
    };
    // Laço principal do menu
    do
    {
        // Exibe o menu
        exibirMenuJogo();

        // Lê a opcao do usuario
        scanf("%d", &opcao);
        limparBufferEntrada(); // Tira do \n do scanf

        // Procesa a opção
        switch (opcao)
        {
        case 1: // Cadastra o novo territorio
            printf("=== Cadastro de livro === \n\n");
            cadastrarTerritorio();
            break;
        case 2: // Lista todos os territórios
            printf("=== Listar ===\n");
            listarTerritório();
            printf("===========================");
            // continua
            printf("\n Aperte Enter para continuar...");
            getchar();
            break;
        case 3: // Um território ataca outro
            printf("=== Atacar ===\n");
            atacar();
            break;
        case 0: // Sair
            printf("\n Saindo do sistema... \n");
            break;
        default: // Em caso de opção inesperada
            printf("\n Erro, opção invalida");
            printf("\n Aperte Enter para continuar...");
            getchar();
            break;
        };
    } while (opcao != 0);

    // Limpar memória
    free(mapa);
    return 0;
};
