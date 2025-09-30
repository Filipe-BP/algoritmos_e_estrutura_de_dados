#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOME 100

struct aluno{
	int cod_grupo; //-1 se ainda não está em um grupo
	int cod_aluno;
	char nome[MAX_NOME];
	struct aluno *prox;
};
typedef struct aluno Aluno;

struct grupo{
	int cod_grupo;
	struct grupo *prox;
	Aluno *inicio_alunos;
};
typedef struct grupo Grupo;

struct turma{
	int cod_turma;
	struct turma *prox;
	Aluno *inicio_alunos;
    Grupo *inicio_grupos;
};
typedef struct turma Turma;


Turma *inicio_turma = NULL;

// Funções auxiliares

void liberar_alunos(Aluno *inicio){
	Aluno *aux = inicio;
	while(aux != NULL){
		Aluno *temp = aux;
		aux=aux->prox;
		free(temp);
	}
}

void liberar_grupos(Grupo *inicio){
	Grupo *aux=inicio;
	while(aux!=NULL){
		Grupo *temp=aux;
		liberar_alunos(temp->inicio_alunos);
		aux=aux->prox;
		free(temp);
	}
}

// Funções principais

void insere_turma(){
	Turma *novo;
	Turma *aux=inicio_turma;
	int cod;

	printf("Digite o código da turma:");
	scanf("%d",&cod);

	while(aux!=NULL){
		if(aux->cod_turma==cod){
			printf("\nTurma já existe, por favor digite outro código\n");
			return;
		}
		else{
			aux=aux->prox;
		}
	}

	novo=(Turma*)malloc(sizeof(Turma));
	novo->cod_turma=cod;
	novo->inicio_alunos=NULL;
	novo->inicio_grupos=NULL;
	novo->prox=inicio_turma;
	inicio_turma=novo;

	printf("Turma %d inserida com sucesso.\n",cod);

}

void remover_turma(){
	int cod;
	printf("Digite o código da turma que deve ser removida: ");
	scanf("%d", &cod);

	// Lista vazia
	if(inicio_turma == NULL){
		printf("Nenhuma turma cadastrada.\n");
		return;
	}

	Turma *aux = inicio_turma;
	Turma *anterior = NULL;

	// Procurar a turma com o código informado
	while(aux != NULL){
		if(aux->cod_turma == cod){
			if(anterior == NULL){
				inicio_turma = aux->prox;
			}
			else{
				anterior->prox = aux->prox;
			}
			liberar_alunos(aux->inicio_alunos);
			liberar_grupos(aux->inicio_grupos);
			free(aux);
			printf("Turma %d removida com sucesso.\n", cod);
			return;
		}
		anterior = aux;
		aux = aux->prox;
	}

	printf("Turma %d não encontrada.\n", cod);
}

void escreve_turma(){
	Turma *aux = inicio_turma;

	if(aux==NULL){
		printf("Nenhuma turma cadastrada.\n");
		return;
	}

	printf("Turmas cadastradas:\n");
	while(aux!=NULL){
		printf("%d\n",aux->cod_turma);
		aux=aux->prox;
	}
}


void insere_aluno_turma(){
	int cod_turma, cod_aluno;
	Turma *aux_turma=inicio_turma;

	printf("Digite a turma que o aluno deve ser inserido:\n");
	scanf("%d",&cod_turma);

	while(aux_turma!=NULL && aux_turma->cod_turma!=cod_turma){
		aux_turma=aux_turma->prox;
	}
	if(aux_turma==NULL){
		printf("Turma não encontrada.\n");
		return;
	}

	Aluno *aux_aluno=aux_turma->inicio_alunos;


	printf("Digite o código do novo aluno:\n");
	scanf("%d",&cod_aluno);
	
	while(aux_aluno!=NULL){
		if(aux_aluno->cod_aluno == cod_aluno){
			printf("Aluno já cadastrado na turma.\n");
			return;
		}
		aux_aluno = aux_aluno->prox;
	}
	Aluno *novo = (Aluno *) malloc(sizeof(Aluno));
	novo->cod_aluno=cod_aluno;
	novo->cod_grupo=-1;

    printf("Digite o nome do aluno:\n");
    getchar();  // Limpar o buffer
    fgets(novo->nome, MAX_NOME, stdin);
    novo->nome[strcspn(novo->nome, "\n")] = '\0';

	novo->prox=aux_turma->inicio_alunos;
	aux_turma->inicio_alunos = novo;

	printf("Aluno %d inserido na turma %d.\n",cod_aluno,cod_turma);
}

void remove_aluno(){
	int cod_aluno, cod_turma;

	printf("Digite o codigo da turma que o aluno deve ser removido\n");
	scanf("%d",&cod_turma);

	Turma *aux=inicio_turma;

	while(aux != NULL && aux->cod_turma != cod_turma){
		aux = aux->prox;
	}
	if(aux==NULL){
		printf("Turma nao encontrada.\n");
		return;
	}

	printf("Digite o codigo do aluno a ser removido.\n");
	scanf("%d",&cod_aluno);

	Aluno *atual= aux->inicio_alunos;
	Aluno *anterior= NULL;

	while(atual != NULL && atual->cod_aluno != cod_aluno){
		anterior = atual;
		atual = atual->prox;
	}

	if(atual==NULL){
		printf("Aluno nao encontrado na turma.\n");
		return;
	}
	if(atual->cod_grupo != -1){
	    Grupo *grupo = aux->inicio_grupos;
	    while(grupo != NULL){
	        if(grupo->cod_grupo == atual->cod_grupo){
	            Aluno *a = grupo->inicio_alunos;
	            Aluno *prev = NULL;
	            while(a != NULL){
	                if(a->cod_aluno == cod_aluno){
	                    if(prev == NULL){
	                        grupo->inicio_alunos = a->prox;
	                    } else {
	                        prev->prox = a->prox;
	                    }
	                    free(a);
	                    break;
	                }
	                prev = a;
	                a = a->prox;
	            }
	            break;
	        }
	        grupo = grupo->prox;
	    }
	}
	if(anterior==NULL){
		aux->inicio_alunos=atual->prox;
	}
	else{
		anterior->prox=atual->prox;
	}
	free(atual);
	printf("Aluno removido com sucesso.\n");
}

void consulta_alunos(){
	int cod_turma;

	printf("Digite o codigo da turma.\n");
	scanf("%d",&cod_turma);

	Turma *aux=inicio_turma;

	while(aux != NULL && aux->cod_turma != cod_turma){
		aux = aux->prox;
	}
	if(aux==NULL){
		printf("Turma nao encontrada.\n");
		return;
	}

	if(aux->inicio_alunos == NULL){
		printf("Nenhum aluno cadastrado nessa turma.\n");
		return;
	}

	printf("Alunos da turma %d:\n", cod_turma);
	Aluno *inicio=aux->inicio_alunos;

	while(inicio!=NULL){
		printf("Aluno: %s (Código: %d)\n", inicio->nome, inicio->cod_aluno);
		inicio=inicio->prox;
	}
}

void inclui_aluno_grupo(){
	int cod_turma,cod_grupo,cod_aluno;

	printf("Digite o codigo da turma que deseja adicionar o aluno a um grupo:\n");
	scanf("%d",&cod_turma);

	Turma *aux=inicio_turma;

	while(aux!=NULL && aux->cod_turma!=cod_turma){
		aux = aux->prox;
	}
	if(aux==NULL){
		printf("Turma nao cadastrada.\n");
		return;
	}

	printf("Digite o codigo do aluno que deve ser inserido no grupo.\n");
	scanf("%d",&cod_aluno);

	Aluno *atual = aux->inicio_alunos;

	while(atual != NULL && atual->cod_aluno!=cod_aluno){
		atual = atual->prox;
	}
	if(atual==NULL){
		printf("Aluno não encontrado na turma.\n");
		return;
	}
	printf("Digite o grupo que o aluno irá participar.\n");
	scanf("%d", &cod_grupo);

	if(cod_grupo==-1){
		printf("Código do grupo inválido, por favor digite outro código.\n");
		return;
	}
	atual->cod_grupo=cod_grupo;

	Grupo *grupo = aux->inicio_grupos;
	while (grupo != NULL && grupo->cod_grupo!=cod_grupo){
		grupo=grupo->prox;
	}

	if(grupo==NULL){
		grupo=(Grupo*)malloc(sizeof(Grupo));
		grupo->cod_grupo=cod_grupo;
		grupo->inicio_alunos=NULL;
		grupo->prox=aux->inicio_grupos;
		aux->inicio_grupos=grupo;
	}

	Aluno *aluno_grupo = (Aluno*)malloc(sizeof(Aluno));
	aluno_grupo->cod_aluno = cod_aluno;
	aluno_grupo->cod_grupo = cod_grupo;
	aluno_grupo->prox = grupo->inicio_alunos;
	grupo->inicio_alunos = aluno_grupo;

	printf("Aluno %d incluído no grupo %d da turma %d.\n", cod_aluno, cod_grupo, cod_turma);

}

void remove_aluno_grupo(){
	int cod_turma, cod_aluno;

	printf("Digite a turma que deseja remover um aluno de um grupo:\n");
	scanf("%d",&cod_turma);

	Turma *turma_aluno = inicio_turma;

	while(turma_aluno!=NULL && turma_aluno->cod_turma!=cod_turma){
		turma_aluno=turma_aluno->prox;
	}
	if(turma_aluno==NULL){
		printf("Turma não está cadastrada.\n");
		return;
	}
	printf("Digite o código do aluno que deve ser removido de um grupo.\n");
	scanf("%d",&cod_aluno);

	Aluno *atual = turma_aluno->inicio_alunos;

	while(atual != NULL && atual->cod_aluno!=cod_aluno){
		atual=atual->prox;
	}

	if(atual==NULL){
		printf("Aluno não está cadastrado.\n");
		return;
	}
	if(atual->cod_grupo==-1){
		printf("Aluno já está sem grupo.\n");
		return;
	}
	
	Grupo *grupo = turma_aluno->inicio_grupos;
	while(grupo != NULL){
	    if(grupo->cod_grupo == atual->cod_grupo){
	        Aluno *a = grupo->inicio_alunos;
	        Aluno *prev = NULL;
	        while(a != NULL){
	            if(a->cod_aluno == cod_aluno){
	                if(prev == NULL){
	                    grupo->inicio_alunos = a->prox;
	                } else {
	                    prev->prox = a->prox;
	                }
	                free(a);
	                break;
	            }
	            prev = a;
	            a = a->prox;
	        }
	        break;
	    }
	    grupo = grupo->prox;
	}

	atual->cod_grupo=-1;
	printf("Aluno removido do grupo.\n");
}

void consultar_alunos_e_grupos_de_uma_turma(){
	int cod_turma;

	printf("Digite o codigo de uma turma que queira ver os grupos e alunos.\n");
	scanf("%d",&cod_turma);

	Turma *aux_turma=inicio_turma;

	while(aux_turma!=NULL && aux_turma->cod_turma!=cod_turma){
		aux_turma=aux_turma->prox;
	}
	if(aux_turma==NULL){
		printf("Turma não cadastrada.\n");
		return;
	}
	Grupo *aux_grupo = aux_turma->inicio_grupos;

	printf("Grupos:\n");
	while(aux_grupo!=NULL){
		printf("%d\n",aux_grupo->cod_grupo);
		aux_grupo=aux_grupo->prox;
	}

	Aluno *aux_aluno = aux_turma->inicio_alunos;

	printf("Alunos:\n");
	while(aux_aluno!=NULL){
		printf("Aluno: %s (Código: %d)\n",aux_aluno->nome, aux_aluno->cod_aluno);
		aux_aluno=aux_aluno->prox;
	}
}

void alunos_sem_grupo(){
	Turma *aux_turma=inicio_turma;
	int cod_turma;

	printf("Digite o codigo da turma para verificar quais são os alunos que não tem grupo.\n");
	scanf("%d",&cod_turma);

	while(aux_turma!=NULL && aux_turma->cod_turma!=cod_turma){
		aux_turma=aux_turma->prox;
	}
	if(aux_turma==NULL){
		printf("Turma não cadastrada.\n");
		return;
	}
	Aluno *aux_aluno=aux_turma->inicio_alunos;

	while(aux_aluno != NULL){
		if(aux_aluno->cod_grupo==-1){
			printf("Aluno: %s (Código: %d)\n",aux_aluno->nome, aux_aluno->cod_aluno);
		}
		aux_aluno=aux_aluno->prox;
	}
}

void alunos_em_mais_de_uma_turma(){
	if(inicio_turma==NULL){
		printf("Nenhuma turma cadastrada.\n");
		return;
	}

	typedef struct Contador{
		int cod_aluno;
		int cont;
		char nome[MAX_NOME];
		struct Contador *prox;
	} Contador;

	Contador *inicio_contador=NULL;
	Turma *aux_turma=inicio_turma;

	while(aux_turma!=NULL){
		Aluno *aluno=aux_turma->inicio_alunos;
		while(aluno!=NULL){
			Contador *busca=inicio_contador;
			while(busca!=NULL && busca->cod_aluno!=aluno->cod_aluno){
				busca=busca->prox;
			}
			if (busca == NULL) {
                Contador *novo_contador = (Contador *) malloc(sizeof(Contador));
                novo_contador->cod_aluno = aluno->cod_aluno;
                novo_contador->cont = 1;
                strncpy(novo_contador->nome, aluno->nome, MAX_NOME);
                novo_contador->prox = inicio_contador;
                inicio_contador = novo_contador;
            } 
            else {
            	busca->cont++;
            }
            aluno=aluno->prox;
		}
		aux_turma=aux_turma->prox;
	}
	printf("Alunos que estão em mais de uma turma:\n");
    int encontrou = 0;
    Contador *aux = inicio_contador;
    while (aux != NULL) {
        if (aux->cont > 1) {
            printf("Aluno %s (Código: %d) está em %d turmas.\n", aux->nome, aux->cod_aluno, aux->cont);
            encontrou = 1;
        }
        aux = aux->prox;
    }

    if (!encontrou) {
        printf("Nenhum aluno está em mais de uma turma.\n");
    }

    // Libera memória usada pela lista de contadores
    while (inicio_contador != NULL) {
        Contador *temp = inicio_contador;
        inicio_contador = inicio_contador->prox;
        free(temp);
    }
}

void alunos_em_apenas_uma_turma(){
	if(inicio_turma==NULL){
		printf("Nenhuma turma cadastrada.\n");
		return;
	}

	typedef struct Contador{
		int cod_aluno;
		int cont;
		char nome[MAX_NOME];
		struct Contador *prox;
	} Contador;

	Contador *inicio_contador=NULL;
	Turma *aux_turma=inicio_turma;

	while(aux_turma!=NULL){
		Aluno *aluno=aux_turma->inicio_alunos;
		while(aluno!=NULL){
			Contador *busca=inicio_contador;
			while(busca!=NULL && busca->cod_aluno!=aluno->cod_aluno){
				busca=busca->prox;
			}
			if (busca == NULL) {
                Contador *novo_contador = (Contador *) malloc(sizeof(Contador));
                novo_contador->cod_aluno = aluno->cod_aluno;
                novo_contador->cont = 1;
                strncpy(novo_contador->nome, aluno->nome, MAX_NOME);
                novo_contador->prox = inicio_contador;
                inicio_contador = novo_contador;
            } 
            else {
            	busca->cont++;
            }
            aluno=aluno->prox;
		}
		aux_turma=aux_turma->prox;
	}
	printf("Alunos que estão em apenas uma turma:\n");
    int encontrou = 0;
    Contador *aux = inicio_contador;
    while (aux != NULL) {
        if (aux->cont == 1) {
            printf("Aluno %s (Código: %d) está em %d turmas.\n", aux->nome, aux->cod_aluno, aux->cont);
            encontrou = 1;
        }
        aux = aux->prox;
    }

    if (!encontrou) {
        printf("Nenhum aluno está em apenas uma turma.\n");
    }

    while (inicio_contador != NULL) {
        Contador *temp = inicio_contador;
        inicio_contador = inicio_contador->prox;
        free(temp);
    }
}

void menu(){
	int opcao;

	do {
		printf("\n===== MENU =====\n");
		printf("1. Inserir turma\n");
		printf("2. Remover turma\n");
		printf("3. Listar turmas\n");
		printf("4. Inserir aluno em turma\n");
		printf("5. Remover aluno de uma turma\n");
		printf("6. Consultar alunos de uma turma\n");
		printf("7. Incluir aluno em grupo\n");
		printf("8. Remover aluno de um grupo\n");
		printf("9. Consultar alunos e grupos de uma turma\n");
		printf("10. Consultar alunos sem grupo de uma turma\n");
		printf("11. Listar alunos em mais de uma turma\n");
		printf("12. Listar alunos em apenas uma turma\n");
		printf("0. Sair\n");
		printf("Escolha uma opção: ");
		scanf("%d", &opcao);

		switch(opcao){
			case 1:
				insere_turma();
				break;
			case 2:
				remover_turma();
				break;
			case 3:
				escreve_turma();
				break;
			case 4:
				insere_aluno_turma();
				break;
			case 5:
				remove_aluno();
				break;
			case 6:
				consulta_alunos();
				break;
			case 7:
				inclui_aluno_grupo();
				break;
			case 8:
				remove_aluno_grupo();
				break;
			case 9:
	    		consultar_alunos_e_grupos_de_uma_turma();
    			break;
    		case 10:
	    		alunos_sem_grupo();
    			break;
    		case 11:
			    alunos_em_mais_de_uma_turma();
			    break;
			case 12:
			    alunos_em_apenas_uma_turma();
			    break;
			case 0:
				printf("Saindo...\n");
				break;
			default:
				printf("Opção inválida.\n");
		}
	} while(opcao != 0);
}

void liberar_turmas() {
    Turma *aux = inicio_turma;
    while(aux != NULL) {
        Turma *temp = aux;
        liberar_alunos(temp->inicio_alunos);
        liberar_grupos(temp->inicio_grupos);
        aux = aux->prox;
        free(temp);
    }
}


int main(){
	menu();
	liberar_turmas();
	return 0;
}