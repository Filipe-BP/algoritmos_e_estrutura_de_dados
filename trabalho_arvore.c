#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAM_ALFABETO 26
#define TAM_PALAVRA 100

typedef struct Nodo{
	char palavra[TAM_PALAVRA];
	int ocorrencias;
	struct Nodo *esq;
	struct Nodo *dir;
} Nodo;

Nodo* letras[TAM_ALFABETO];

int indiceLetra(char c) {
    return tolower(c) - 'a';
}

Nodo* novo_nodo(char *palavra){
	Nodo* novo=(Nodo*) malloc(sizeof(Nodo));
	strcpy(novo->palavra, palavra);
	novo->ocorrencias = 1;
	novo->esq=NULL;
	novo->dir=NULL;
	return novo;
}

Nodo* inserir_abp(Nodo* raiz,char* palavra){
	if(raiz==NULL){
		return novo_nodo(palavra);
	}

	int comparacao= strcmp(palavra, raiz->palavra);

	if(comparacao < 0){
		raiz->esq=inserir_abp(raiz->esq,palavra);
	}
	else if(comparacao > 0){
		raiz->dir=inserir_abp(raiz->dir,palavra);
	}
	else{
		raiz->ocorrencias++;	
	}
	return raiz;
}

Nodo* buscar_abp(Nodo*raiz,char* palavra){
	if(raiz==NULL){
		return NULL;
	}

	int comparacao= strcmp(palavra,raiz->palavra);
	if(comparacao < 0){
		return buscar_abp(raiz->esq,palavra);
	}
	else if(comparacao > 0){
		return buscar_abp(raiz->dir,palavra);
	}
	return raiz;
}

Nodo* encontrar_menor_nodo(Nodo* raiz){
	while(raiz!=NULL && raiz->esq!=NULL){
		raiz=raiz->esq;
	}
	return raiz;
}

Nodo* remover_abp(Nodo* raiz, char* palavra){
	if(raiz==NULL){
		return NULL;
	}

	int comparacao = strcmp(palavra, raiz->palavra);

	if(comparacao < 0){
		raiz->esq=remover_abp(raiz->esq,palavra);
	}
	else if(comparacao > 0){
		raiz->dir=remover_abp(raiz->dir,palavra);
	}
	else{
		if(raiz->esq==NULL){
			Nodo *temp = raiz->dir;
			free(raiz);
			return temp;
		}
		else if(raiz->dir==NULL){
			Nodo *temp = raiz->esq;
			free(raiz);
			return temp;
		}
		else{
			Nodo *temp = encontrar_menor_nodo(raiz->dir);
			strcpy(raiz->palavra, temp->palavra);
			raiz->ocorrencias = temp -> ocorrencias;
			raiz->dir = remover_abp(raiz->dir, temp->palavra);
		}
	}
	return raiz;
}

int contar_palavras(Nodo* raiz){
	if(raiz==NULL){
		return 0;
	}
	return 1 + contar_palavras(raiz->esq)+contar_palavras(raiz->dir);
}

int contar_ocorrencias(Nodo* raiz){
	if(raiz==NULL){
		return 0;
	}
	return raiz->ocorrencias + contar_ocorrencias(raiz->esq) + contar_ocorrencias(raiz->dir);
}

void exibir_palavras(Nodo* raiz, int com_ocorrencias, int ordem) {
    if (raiz == NULL) return;

    if (ordem == 1) { 
        exibir_palavras(raiz->esq, com_ocorrencias, ordem);
        if (com_ocorrencias==1){
            printf("%s (%d)\n", raiz->palavra, raiz->ocorrencias);
        }
        if (com_ocorrencias==2){
            printf("%s\n", raiz->palavra);
        }
        exibir_palavras(raiz->dir, com_ocorrencias, ordem);
    }
    if (ordem == 2){ 
        exibir_palavras(raiz->dir, com_ocorrencias, ordem);
        if (com_ocorrencias==1){
            printf("%s (%d)\n", raiz->palavra, raiz->ocorrencias);
        }
        if (com_ocorrencias==2){
            printf("%s\n", raiz->palavra);
        }
        exibir_palavras(raiz->esq, com_ocorrencias, ordem);
    }
}

void palavras_uma_ocorrencia(Nodo* raiz){
	if(raiz==NULL){
		return;
	}
	palavras_uma_ocorrencia(raiz->esq);
	if(raiz->ocorrencias == 1){
		printf("%s\n",raiz->palavra);
	}
	palavras_uma_ocorrencia(raiz->dir);
}

void maior_ocorrencia(Nodo* raiz, int* max, char resultado[][TAM_PALAVRA], int* count){
	if(raiz==NULL){
		return;
	}
	maior_ocorrencia(raiz->esq, max, resultado, count);
	if(raiz->ocorrencias > *max){
		*max=raiz->ocorrencias;
		*count=0;
		strcpy(resultado[(*count)++],raiz->palavra);
	}
	else if(raiz->ocorrencias == *max){
		strcpy(resultado[(*count)++], raiz->palavra);
	}
	maior_ocorrencia(raiz->dir, max, resultado, count);
}

int altura_abp(Nodo* raiz) {
    if (raiz == NULL) return 0;
    int esq = altura_abp(raiz->esq);
    int dir = altura_abp(raiz->dir);
    if (esq > dir) return esq + 1;
    else return dir + 1;
}

void exibir_palavras_com_n_ocorrencias(Nodo* raiz, int n) {
    if (raiz == NULL) return;
    exibir_palavras_com_n_ocorrencias(raiz->esq, n);
    if (raiz->ocorrencias == n) {
        printf("%s\n", raiz->palavra);
    }
    exibir_palavras_com_n_ocorrencias(raiz->dir, n);
}

// Interface de comandos
void insere(char* palavra){
	int i=indiceLetra(palavra[0]);
	letras[i] = inserir_abp(letras[i], palavra);
}

void consulta(char* palavra){
	int i = indiceLetra(palavra[0]);
	Nodo* nodo = buscar_abp(letras[i], palavra);
	if(nodo){
		printf("'%s' ocorre %d vezes\n", palavra, nodo->ocorrencias);
	}
	else{
		printf("'%s' nao encontrada.\n",palavra);
	}
}

void remover(char* palavra){
	int i = indiceLetra(palavra[0]);
	letras[i] = remover_abp(letras[i],palavra);
}

void conta_total() {
    int total = 0;
    for (int i = 0; i < TAM_ALFABETO; i++)
        total += contar_palavras(letras[i]);
    printf("Total de palavras: %d\n", total);
}

void conta_ocorrencias_total() {
    int total = 0;
    for (int i = 0; i < TAM_ALFABETO; i++)
        total += contar_ocorrencias(letras[i]);
    printf("Total de ocorrencias: %d\n", total);
}

void exibe_palavras(int com_ocorrencias, int ordem) {
    if (ordem == 1) {
        for (int i = 0; i < TAM_ALFABETO; i++){
            exibir_palavras(letras[i], com_ocorrencias, ordem);
        }
    }
    if (ordem == 2) {
        for (int i = TAM_ALFABETO - 1; i >= 0; i--){
            exibir_palavras(letras[i], com_ocorrencias, ordem);
        }
    }
}

void exibe_palavras_por_letra(char letra, int com_ocorrencias, int ordem) {
    int i = indiceLetra(letra);
    exibir_palavras(letras[i], com_ocorrencias, ordem);
}

void palavras_maior_ocorrencia() {
    int max = 0, count = 0;
    char resultado[100][TAM_PALAVRA];
    for (int i = 0; i < TAM_ALFABETO; i++)
        maior_ocorrencia(letras[i], &max, resultado, &count);
    printf("Palavra(s) com maior ocorrencia (%d):\n", max);
    for (int i = 0; i < count; i++)
        printf("%s\n", resultado[i]);
}

void palavras_uma_ocorrencia_total() {
    for (int i = 0; i < TAM_ALFABETO; i++)
        palavras_uma_ocorrencia(letras[i]);
}

void altura_maxima_arvore() {
    int max = 0;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        int alt = altura_abp(letras[i]);
        if (alt > max) {
            max = alt;
        }
    }
    printf("Altura maxima das arvores: %d\n", max);
}

void palavras_com_n_ocorrencias() {
    int n;
    printf("Digite o numero de ocorrencias: ");
    scanf("%d", &n);
    for (int i = 0; i < TAM_ALFABETO; i++) {
        exibir_palavras_com_n_ocorrencias(letras[i], n);
    }
}

int main() {
    int opcao, com, ordem;
    char palavra[TAM_PALAVRA], letra;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Inserir palavra\n");
        printf("2. Consultar palavra\n");
        printf("3. Remover palavra\n");
        printf("4. Contar total de palavras\n");
        printf("5. Contar total de ocorrencias\n");
        printf("6. Exibir todas as palavras (com ou sem ocorrências, A-Z ou Z-A)\n");
		printf("7. Exibir palavras por letra (com ou sem ocorrências, A-Z ou Z-A)\n");
        printf("8. Palavra(s) com maior numero de ocorrencias\n");
        printf("9. Palavras com apenas uma ocorrencia\n");
        printf("10. Altura maxima das arvores\n");
        printf("11. Palavras com N ocorrencias\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite a palavra: ");
                scanf("%s", palavra);
                insere(palavra);
                break;
            case 2:
                printf("Digite a palavra para consulta: ");
                scanf("%s", palavra);
                consulta(palavra);
                break;
            case 3:
                printf("Digite a palavra a ser removida: ");
                scanf("%s", palavra);
                remover(palavra);
                break;
            case 4:
                conta_total();
                break;
            case 5:
                conta_ocorrencias_total();
                break;
            case 6:
            	do {
			    printf("Exibir com ocorrências? (1 = sim, 2 = não): ");
			    scanf("%d", &com);
				} while (com != 1 && com != 2);
				do {
			    printf("Ordem (1 = A-Z, 2 = Z-A): ");
			    scanf("%d", &ordem);
			    } while (ordem != 1 && ordem != 2);
			    exibe_palavras(com, ordem);
			    break;
			case 7:
				do {
			    printf("Digite a letra (a-z): ");
			    scanf(" %c", &letra);
			    } while (letra < 'a' || letra > 'z');
			    do {
			    printf("Exibir com ocorrências? (1 = sim, 2 = não): ");
			    scanf("%d", &com);
				} while (com != 1 && com != 2);
				do {
			    printf("Ordem (1 = A-Z, 2 = Z-A): ");
			    scanf("%d", &ordem);
			    } while (ordem != 1 && ordem != 2);
			    exibe_palavras_por_letra(letra, com, ordem);
			    break;
            case 8:
                palavras_maior_ocorrencia();
                break;
            case 9:
                palavras_uma_ocorrencia_total();
                break;
            case 10:
                altura_maxima_arvore();
                break;
            case 11:
                palavras_com_n_ocorrencias();
                break;
            case 0:
                printf("Saindo...\n");
                return 0;

            default:
                printf("Opcao invalida.\n");
        }
    }

    return 0;
}
