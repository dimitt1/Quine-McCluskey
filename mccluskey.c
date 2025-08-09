#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int mintermo;
    char * termoQueCobre; // talvez seja melhor armazenar so o termo mais geral que cobre o mintermo
}Mintermo;

int accDif2 = 0;
int vezes = 0;
int qntMintermos = 0;

void inicializaMintermo(Mintermo *mintermo, int qntBits){
    mintermo->mintermo = 0;
    mintermo->termoQueCobre = (char*) malloc(qntBits * sizeof(char)); 
}

int converteBinarioPraDecimal(char *numBinario){
    int decimal = 0;
    for(int i = strlen(numBinario) - 1, j = 0; i >= 0 ; i--,j++){
        decimal += (numBinario[i] - 48)*pow(2,j); 
    }
    return decimal;
}

/* Funcao criada para ler o arquivo e armazenar informacoes essenciais, essas sendo a quantidade de linhas com resultado 1 que serao
armazenadas na nossa matriz e a quantidade de bits de entrada.*/
int * getEssenciais(FILE *arquivo){
    char texto[515],textoCopia[515];
    char *temp;
    char *rest;
    int valorDaLinha, flag1 = 0, qntBitsEntrada;
    //PRIMEIRA PARTE - LENDO O ARQUIVO 
    while(fgets(texto,sizeof(texto),arquivo)){
        if(texto[1] == 'i') {
            strcpy(textoCopia,texto);
            rest = textoCopia;
            temp = strtok(rest, " ");
            temp = strtok(NULL," ");
            qntBitsEntrada = atoi(temp);
        }
        else if (texto[0] >= '0' && texto[0] <= '9'){
            valorDaLinha = texto[strcspn(texto, " ") + 1] - 48;
            if(valorDaLinha){
                flag1++;
            }
        }
    }
    int * retorno = (int*) malloc(sizeof(int)*2);
    retorno[0] = flag1;
    retorno[1] = qntBitsEntrada;
    return retorno;
}
/* Funcao que cria a nossa matriz, que na verdade eh um array de strings contendo as expressoes logicas que devem ser comparadas
e simplificadas */
char ** criarMatriz(FILE * arquivo, int flag1, int qntBits,Mintermo * mintermos){
    char texto[515];
    char *temp;
    //SEGUNDA PARTE - Armazenando as expressoes que vamos usar
    char ** matriz = (char **)malloc(flag1 * sizeof(char *));
    int i = 0;
    for(int b = 0; b < flag1; b++){
        matriz[b] = (char*)malloc(qntBits * sizeof(char));
    }
    while(fgets(texto,sizeof(texto),arquivo)){
        if (texto[0] >= '0' && texto[0] <= '9' && texto[strcspn(texto, " ") + 1] == '1'){
            temp = strtok(texto, " ");
            strcpy(matriz[i],temp);
            strcpy(mintermos[qntMintermos].termoQueCobre,temp);
            mintermos[qntMintermos].mintermo = converteBinarioPraDecimal(temp);
            qntMintermos++;
            i++;
        }
    }
    return matriz;
}
/*A funcao conta as ocorrencias dos grupos de mintermos. Por exemplo, se a matriz tiver 0100, contGrupos[1] eh acrescentada, porque
0100 tem apenas um bit 1. Com isso, a gente tem o numero exato de mintermos de cada grupo, alocando exatamente o que eh preciso*/
int * contaGrupos(char ** matriz, int flag1, int qntBits){
    int qnt1 = 0;
    int * contGrupos = (int *) malloc((qntBits+1) * sizeof(int));
    if(!contGrupos){
        printf("IMPOSSIVEL ALOCAR A MEMORIA DO CONT GRUPOS\n");
    }
    for(int i = 0; i < qntBits+1; i++){
        contGrupos[i] = 0;
    }
    //PRIMEIRA PARTE -> SABENDO QUANTOS ESTARAO EM CADA GRUPO 0_0
    for (int i = 0; i < flag1; i++){
        for (int j = 0; j < qntBits; j++){
            if (matriz[i][j] == '1'){
                qnt1++;
            }
            
        }   
        contGrupos[qnt1]++;
        qnt1 = 0;
    }
    return contGrupos;
}
/* Funcao para agrupar os mintermos em seus devidos grupos, eh utilizado um array tridimensional de char, que seria equivalente
a uma matriz de strings, na qual a primeira posicao indica o grupo do mintermo e a segunda 
posicao indica a posicao da string guardada dentro do grupo.   */
char *** agrupar(char ** matriz, int qntBits, int * contGrupos){
    int qnt1 = 0;
    int posicaoDaString[qntBits+1];
    //Esse array posicao da string eh utilizado para saber em qual posicao do grupo devera ser inserida a string.
    for(int i = 0; i < qntBits+1; i++){
        posicaoDaString[i] = 0; 
    }

    char *** grupos = (char ***)malloc(qntBits * sizeof(char **));
    if(!grupos){
        printf("ERRO AO ALOCAR MEMORIA DOS GRUPOS\n");
    }
    int acc = 0; // acc usado para percorrer todos os elementos da matriz sem resetar do zero

    //for pra alocar a memoria antes:
    for (int i = 0; i < qntBits+1; i++){
        grupos[i] = (char**) malloc(contGrupos[i] * sizeof(char*));
        for (int j = 0; j < contGrupos[i]; j++){
            grupos[i][j] = (char*) malloc((qntBits+1) * sizeof(char));
        }   
    }

    //Primeiro for percorre os grupos
    for (int i = 0; i < qntBits+1; i++){
        //Segundo for as linhas de cada grupo
        for (int j = 0; j < contGrupos[i]; j++){
            for(int k = 0; k < qntBits; k++){
                if (matriz[acc][k] == '1'){
                    qnt1++;
                }
            }
            // numero do grupo no i --> qnt de coisa com 1 no j -> 001 no k
            strcpy(grupos[qnt1][posicaoDaString[qnt1]], matriz[acc]);
            posicaoDaString[qnt1]++;
            acc++;
            qnt1 = 0;
        }   
    }
    return grupos;
}
/*Funcao para printar o conteudo dos grupos.*/
void printarGrupos(char*** grupos, int qntBits, int * contGrupos){
    printf("INICIANDO PRINT DOS GRUPOS\n");
    for(int j = 0; j< qntBits+1; j++){
        printf("\n\nGRUPO %d : \n\n", j);
        printf("QUANTIDADE DE COISAS NO GRUPO: %d\nCONTEUDO DO GRUPO:\n",contGrupos[j]);
        for(int k = 0; k < contGrupos[j]; k++){
            printf("COISA %d: %s\n", k+1 , grupos[j][k]);
        }
    }
}

void printarComparados(char ** comparados, int tamanho){
    if(tamanho == 0) printf("Nada para printar!\n");
    else{
        for(int i = 0;i< tamanho; i++){
            printf("Posicao %d: %s\n",i+1,comparados[i]);
        }
    }
}

/* Funcao para liberar a memoria alocada para nossa matriz, ou array de strings.*/
void liberarMemoriaMatriz(char** matriz,int tamanho){
    for(int i = 0; i < tamanho; i++){
        free(matriz[i]);
    }
    free(matriz);
}
/* Funcao para liberar a memoria alocada para nossos grupos.*/
void liberarMemoriaGrupos(char ***grupos,int * contGrupos,int tamanho){
    for (int i = 0; i < tamanho; i++){
        if(contGrupos[i] == 0) continue;
        for (int j = 0; j < contGrupos[i]; j++){
            free(grupos[i][j]); 
        }   
        free(grupos[i]);
    }
    free(grupos);
}

/* Funcao para liberar a memoria alocada para nosso array contGrupos.*/
void liberarMemoriacontGrupos(int * contGrupos){
    free(contGrupos);
}

/*Funcao que vai calcular quantos termos combinados existirao */
int getAccDif(char *** grupos, int qntBits, int * contGrupos){
    int flagIgual = 0,accDif = 0;
    for(int i = 0; i < qntBits; i++){
        for(int linha1 = 0; linha1 < contGrupos[i]; linha1++){
            for (int linha2 = 0; linha2 < contGrupos[i+1]; linha2++){
                for (int letra = 0; letra < qntBits; letra++){
                    if (grupos[i][linha1][letra] != grupos[i+1][linha2][letra]){
                        flagIgual++;
                    }
                }
                if(flagIgual == 1) accDif++;
                flagIgual = 0;
            }
        }
    }
    
    return accDif;
}

int getAccDifComparados(char ** comparados, int qntBits,int accDif){
    int flagIgual = 0, tracoCerto = 1;
    int accDifAux = 0;
    for(int i = 0; i < accDif; i++){
        for(int j = i+1; j < accDif; j++){
            for(int letra = 0; letra < qntBits; letra++){
                if (comparados[i][letra] != comparados[j][letra]){
                    if(comparados[i][letra] == '-') tracoCerto = 0;
                }
            }
            for(int letra = 0; letra < qntBits; letra++){
                if (comparados[i][letra] != comparados[j][letra] && tracoCerto){
                    flagIgual++;
                }
            }
            if(flagIgual == 1) {
                accDifAux++;
            }
            flagIgual = 0;
            tracoCerto = 1;
        }
    }
    return accDifAux;
}

char ** comparar(char *** grupos, int qntBits, int * contGrupos,int accDif, Mintermo * mintermos){
    //Criando um array de strings, onde cada posicao sera um mintermo simplificado( com tracinho - );
    char ** comparados  = (char**) malloc(accDif * sizeof(char*));

    int indexAux = 0, flagIgual = 0;
    accDif = 0;
    for(int i = 0; i < qntBits; i++){
        for(int linha1 = 0; linha1 < contGrupos[i]; linha1++){
            for (int linha2 = 0; linha2 < contGrupos[i+1]; linha2++){
                for (int letra = 0; letra < qntBits; letra++){
                    if (grupos[i][linha1][letra] != grupos[i+1][linha2][letra]){
                        flagIgual++;
                        indexAux = letra;
                    }
                }
                if(flagIgual == 1) {
                    comparados[accDif] = (char*) malloc((qntBits) * sizeof(char));
                    strcpy(comparados[accDif], grupos[i][linha1]);
                    comparados[accDif][indexAux] = '-';  
                    for(int b = 0; b < qntMintermos; b++){
                        if(mintermos[b].mintermo == converteBinarioPraDecimal(grupos[i][linha1])){
                            strcpy(mintermos[b].termoQueCobre, comparados[accDif]);
                        }
                        if(mintermos[b].mintermo == converteBinarioPraDecimal(grupos[i+1][linha2])){
                            strcpy(mintermos[b].termoQueCobre, comparados[accDif]);
                        }
                    }
                    accDif++; 
                }
                flagIgual = 0;
            }
        }
    }
    
    return comparados;
}

char ** comparar2(char ** comparados, int qntBits, int accDif, Mintermo * mintermos){
    char ** reComparados = (char **) malloc((accDif2)*sizeof(char*)); //Alocando o espaco para nossos novos comparado
    
    //A variavel tracoCerto verifica se as duas strings podem realmente ser comparadas, ou seja, 
    //se seus tracos estao na posicao correta.
    int flagIgual = 0, tracoCerto = 1, indexAux = 0; 
    int accDifAux = 0;
    
    for(int i = 0; i < accDif; i++){
        for(int j = i+1; j < accDif; j++){
            for(int letra = 0; letra < qntBits; letra++){
                if (comparados[i][letra] != comparados[j][letra]){
                    if(comparados[i][letra] == '-') tracoCerto = 0; //Defino a variavel como 0 pq o caractere que variou foi o -
                }
            }
            for(int letra = 0; letra < qntBits; letra++){
                if (comparados[i][letra] != comparados[j][letra] && tracoCerto){
                    flagIgual++;
                    indexAux = letra;
                }
            }
            if(flagIgual == 1){
                reComparados[accDifAux] = (char*) malloc((qntBits+1)*sizeof(char));
                strcpy(reComparados[accDifAux],comparados[i]);
                reComparados[accDifAux][indexAux] = '-';

                for(int b = 0; b < qntMintermos; b++){
                    if(strcmp(mintermos[b].termoQueCobre,comparados[i]) == 0){
                        strcpy(mintermos[b].termoQueCobre,reComparados[accDifAux]);
                    }
                    if(strcmp(mintermos[b].termoQueCobre,comparados[j]) == 0){
                        strcpy(mintermos[b].termoQueCobre,reComparados[accDifAux]);
                    }
                }
                accDifAux++;
            }
            flagIgual = 0;
            tracoCerto = 1;
        }
    }

    if(accDifAux == 0) return comparados;

    return reComparados;
}

void simbolos(int posicao,int negativo){
    if (negativo==0) printf("~");
    
    if(posicao < 26) printf("%c",'A' + posicao);
    else printf("%c%d",'A' + (posicao % 26), posicao / 26);
}

void Final(char** expressaoFinal,int linha, int entradas){
    for(int i = 0;i < linha;i++){
        for(int j = 0; j < entradas;j++){
            if(expressaoFinal[i][j] != '-'){
                if(expressaoFinal[i][j] == '0') simbolos(j,0);
                else simbolos(j,1);
            }
        }
        if(i!=linha-1) printf(" + ");
        else printf("\n");
    }
}

char** retiraIguais(char ** comparados, int qntBits){
    //if(vezes == 0) return comparados;

    char ** arrayAux = comparados;
    char strAux[qntBits];

    vezes = 0;
    //Ordenando para que os iguais fiquem em índices vizinhos
    for(int i = 0; i < accDif2-1; i++){
        for(int j = 0; j < accDif2; j++){
            if(strcmp(arrayAux[i], arrayAux[j]) < 0){
                strcpy(strAux,arrayAux[i]);
                strcpy(arrayAux[i],arrayAux[j]);
                strcpy(arrayAux[j],strAux);
            }
        }
    }

    int flag = 0;
    do{
        for(int i = 0; i < accDif2-1; i++ ){
            if(arrayAux[i]!=NULL && arrayAux[i+1]!=NULL){
                if(strcmp(arrayAux[i], arrayAux[i+1]) == 0){
                    for(int j = i; j < accDif2-1; j++){
                        strcpy(arrayAux[j], arrayAux[j+1]);
                    }
                }
    
            }
        }
        flag++;
    }while(strcmp(arrayAux[0], arrayAux[1]) == 0  && flag < 10);

    flag = 0;
    for(int i = 0; i < accDif2 - 1; i++){
        if(arrayAux[i+1]!=NULL && arrayAux[i+1]!=NULL){
            if(strcmp(arrayAux[i], arrayAux[i+1]) != 0) vezes++;
            else{
                if(!flag) vezes++;
                flag++;
            }
        }
    }
    

    for(int i = vezes; i < accDif2; i++){
        free(arrayAux[i]);
    }
    
    if(vezes) accDif2 = vezes;
    return arrayAux;
}   

void printarMintermos(Mintermo * mintermos , int flag1){
    for(int i = 0; i < flag1; i++){
        printf("m%d ",mintermos[i].mintermo);
        if(mintermos[i].termoQueCobre != NULL) printf("Termo que cobre ele: %s\n",mintermos[i].termoQueCobre);
    }
}

char ** ultimato(Mintermo * mintermos, int qntBits){
    char stringAux[qntBits];
    int acc = 0, aux;
    for(int i = 0; i <qntMintermos-1; i++){
        for(int j = i+1; j < qntMintermos; j++){
            if(strcmp(mintermos[i].termoQueCobre,mintermos[j].termoQueCobre) == 0 && strcmp(mintermos[i].termoQueCobre,stringAux) != 0) {
                strcpy(stringAux,mintermos[i].termoQueCobre);
                acc++;
            }
        }
    }

    char ** ultimos = (char**) malloc((qntMintermos - acc) * sizeof(char*));
    acc = 0;
    for(int i = 0; i < qntMintermos-1; i++){
        aux = 1;
        for(int j = i+1; j < qntMintermos; j++){
            if(mintermos[i].termoQueCobre != NULL || mintermos[j].termoQueCobre != NULL){
                if(strcmp(mintermos[i].termoQueCobre, mintermos[j].termoQueCobre) != 0){
                    for(int l = 0; l < acc; l++){
                        if(strcmp(mintermos[i].termoQueCobre, ultimos[l]) == 0) aux = 0;
                    }
                    if(aux){
                        ultimos[acc] = (char*) malloc(qntBits * sizeof(char));
                        strcpy(ultimos[acc],mintermos[i].termoQueCobre);
                        acc++;
                    }
                }
            }
        }
    }
    accDif2 = acc;
    return ultimos;
}

int main(){
    FILE * arquivo;
    char* nomeArq = "../benchmark/tests/ex02_funcao4var.pla";

    arquivo = fopen(nomeArq,"r");
    if(!arquivo){
		printf("Erro ao abrir o arquivo!\n");
		return 0;
	}
    // preciso do flag1 e do qntBitsEntrada
    int *essenciais = getEssenciais(arquivo);
    int flag1 = essenciais[0], qntBitsEntrada = essenciais[1];
    fclose(arquivo);

    Mintermo mintermos[flag1];
    for(int i = 0; i < flag1; i++){
        inicializaMintermo(&mintermos[i],qntBitsEntrada);
    }

    
    arquivo = fopen(nomeArq,"r");
    char ** matriz = criarMatriz(arquivo,flag1,qntBitsEntrada,mintermos);
    int * contGrupos = contaGrupos(matriz,flag1,qntBitsEntrada);
    char*** grupos = agrupar(matriz,qntBitsEntrada,contGrupos);
    
    //Esse accDif vai ser a quantidade de termos combinados na primeira comparacao.
    int accDif = getAccDif(grupos,qntBitsEntrada,contGrupos);
    
    int aux;
    char ** comparados = comparar(grupos,qntBitsEntrada,contGrupos,accDif,mintermos);

    aux = getAccDifComparados(comparados,qntBitsEntrada,accDif);
    if(aux != 0) accDif2 = aux;
    char ** reComparados = comparar2(comparados,qntBitsEntrada,accDif,mintermos);
    reComparados = retiraIguais(reComparados,qntBitsEntrada);
    do{
        accDif = accDif2;
        aux = getAccDifComparados(reComparados,qntBitsEntrada,accDif2);
        if(aux != 0) accDif2 = aux;
        if(aux){
            reComparados = comparar2(reComparados,qntBitsEntrada,accDif,mintermos);
            reComparados = retiraIguais(reComparados,qntBitsEntrada);
        }
    }while(aux);
    
    char ** expressaoFinal = ultimato(mintermos,qntBitsEntrada);
    Final(expressaoFinal,accDif2,qntBitsEntrada);
    //liberando a memoria
    fclose(arquivo);
    liberarMemoriaMatriz(matriz,flag1);
    liberarMemoriaGrupos(grupos,contGrupos,qntBitsEntrada+1);
    liberarMemoriacontGrupos(contGrupos); 
    liberarMemoriaMatriz(comparados,accDif);
    liberarMemoriaMatriz(expressaoFinal,accDif2);
    liberarMemoriaMatriz(reComparados,accDif);
    for(int i = 0; i < flag1; i++) free(mintermos[i].termoQueCobre);
    
    return 1;
}
