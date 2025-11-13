#include "repo.h"
#include "menu.h"
#include <stdio.h>

int main() {

    // 1. Inicializa o repositório
    Repo repo;
    repo_init(&repo, "reservas.csv");
    printf("Sistema de Agendamento iniciado.\n");

    // 2. Carrega os dados do arquivo
    if (repo_carregar(&repo)) {
        printf("Dados carregados com sucesso do arquivo '%s'.\n", repo.path);
    } else {
        // repo_carregar retorna 1 mesmo se o arquivo não existir
        // A mensagem de erro só é relevante se ocorrer um erro de alocação, etc.
        fprintf(stderr, "Atencao: nao foi possivel carregar os dados. Iniciando com repositorio vazio.\n");
    }
    
    // 3. Loop principal
    int opcao;
    do {
        opcao = menu_principal();
        menu_processar(&repo, opcao);
    } while (opcao != 0);

    // 4. Salva os dados (se Sair for escolhido)
    if (repo_salvar(&repo)) {
        printf("Dados salvos no arquivo '%s'.\n", repo.path);
    } else {
        fprintf(stderr, "ERRO FATAL: Falha ao salvar os dados no arquivo '%s'.\n", repo.path);
    }

    // 5. Libera a memória
    repo_free(&repo);
    return 0;
}