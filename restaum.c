// Autor: Diego Spagnuolo Sugai

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Variaveis globais

int restaUm[9][9];

int resposta[33][9][9]; 
int win = 0;
int k = 0;
int *loop = 0;

void saveMatrix(int matrix[9][9]){ // Função para salvar cada passo da matriz para impressão da resposta

    for(int i = 0; i < 9; i++){

        for(int j = 0; j < 9; j++){

            resposta[k][i][j] = matrix[i][j]; // Salva o tabuleiro na matriz resposta

        }

    }

    k += 1; // Indice

}

void mudaPeca(int matrix[9][9], int mov){ // Função para movimentar as peças
    
    if(mov == 32 || win == 1) return; // Caso já tenha achado a resposta não entra na função
    
    int qntPecas = 0; // Declara váriavel para verificar a quantidade de peças do tabuleiro atual

    for(int i = 0; i < 9; i++){

        for(int j = 0; j < 9; j++){

            if(matrix[i][j] == 1){  // Caso uma peça seja encontrada 

                qntPecas += 1; // Aumenta a quantidade de peça caso encontre uma

                if(i-2 >= 0 && matrix[i-2][j] == 0 && matrix[i-1][j] == 1){ // Come pra cima

                    int copyMatrix[9][9];
                    memcpy(copyMatrix,matrix, 9*9*sizeof(int)); // Cria uma cópia para utilizar na nova função
                    copyMatrix[i][j] = 0;
                    copyMatrix[i-1][j] = 0;
                    copyMatrix[i-2][j] = 1;
                    mudaPeca(copyMatrix, mov + 1); // Chama a função para ver novas possibilidades de movimentos
                }
                if(i+2 < 9 && matrix[i+2][j] == 0 && matrix[i+1][j] == 1){ // Come pra baixo
                    
                    int copyMatrix[9][9];
                    memcpy(copyMatrix,matrix, 9*9*sizeof(int)); // Cria uma cópia para utilizar na nova função
                    copyMatrix[i][j] = 0;
                    copyMatrix[i+1][j] = 0;
                    copyMatrix[i+2][j] = 1;
                    mudaPeca(copyMatrix, mov + 1); // Chama a função para ver novas possibilidades de movimentos

                }
                if(j-2 >= 0 && matrix[i][j-2] == 0 && matrix[i][j-1] == 1){ // Come pra esquerda
                    
                    int copyMatrix[9][9];
                    memcpy(copyMatrix,matrix, 9*9*sizeof(int)); // Cria uma cópia para utilizar na nova função
                    copyMatrix[i][j] = 0;
                    copyMatrix[i][j-1] = 0;
                    copyMatrix[i][j-2] = 1;
                    mudaPeca(copyMatrix, mov + 1); // Chama a função para ver novas possibilidades de movimentos

                }
                if(j+2 < 9 && matrix[i][j+2] == 0 && matrix[i][j+1] == 1){ // Come pra direita
                    
                    int copyMatrix[9][9];
                    memcpy(copyMatrix,matrix, 9*9*sizeof(int)); // Cria uma cópia para utilizar na nova função
                    copyMatrix[i][j] = 0;
                    copyMatrix[i][j+1] = 0;
                    copyMatrix[i][j+2] = 1;
                    mudaPeca(copyMatrix, mov + 1); // Chama a função para ver novas possibilidades de movimentos
                }

            }

        }

    }


    if(win || (qntPecas == 1 && matrix[4][4] == 1)){ // Condição de parada para o fim do backtracking
        win = 1; // Condição de vitória = True
        saveMatrix(matrix); // Função para salvar a matriz em uma matriz 3d para a impressão do resultado
        return;
    }

}

int main(){
    
    FILE *pf; // Declaração dde arquivo e 
    char value; // do valor para a matriz
    
    pf = fopen("input.txt", "r");  // Abre o arquivo para leitura
    if (pf == NULL) {
        printf("Erro ao abrir o arquivo\n");
        exit(1);
    }
    else {
        printf("Arquivo input.txt aberto com sucesso!");
    }

    // Leitura dos dados do arquivo e armazenamento na matriz
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 10; j++) {
            
            if(j == 9){} // Caso seja '\n'
            
            else{
                fscanf(pf, "%c", &value);  // Lê cada caractere
            }

            // Ignora a nova linha (caso exista no arquivo)
            if (value == '\n') {
                j--;  // Não conta o \n como parte da matriz
            }
            
            else {
                restaUm[i][j] = value;  // Armazena o caractere na matriz
            }
        }
    }

    fclose(pf);
    
    printf("Matriz lida a partir do arquivo 'input.txt':\n\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%c", restaUm[i][j]);
        }
        printf("\n");
    }
    
    for (int i = 0; i < 9; i++) { // Transforma os char do .txt em número para o código funcionar
        for (int j = 0; j < 9; j++) {
            
            if (restaUm[i][j] == '#'){
                restaUm[i][j] = 2;
            }
            
            if (restaUm[i][j] == 'o'){
                restaUm[i][j] = 1;
            }
            
            if (restaUm[i][j] == ' '){
                restaUm[i][j] = 0;
            }
        }
    }
    printf("\n\n         +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
    printf("         | Programa resolvedor de RestaUm começou a funcionar, espere a resolucao! |\n");
    printf("         +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n\n");
    mudaPeca(restaUm, 0);
    
    FILE *newFile;
    
    newFile = fopen("restaum.out", "w");  // Abre o arquivo para escrita (ou cria se não existir)
    if (newFile != NULL){
        printf("\nArquivo restaum.out aberto/criado com sucesso!\n");
    }
    
    for (int it = k - 1, passo = 0; it >= 0; it--, passo+=1){ // Função de impressão no arquivo output
        
        fprintf(newFile,"Passo: %d\n\n", passo+1);
        
        
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                
                if (resposta[it][i][j] == 0){
                    fprintf(newFile, "%c", ' ');
                }
                
                if (resposta[it][i][j] == 1){
                    fprintf(newFile, "%c", 'o');
                }
                
                if (resposta[it][i][j] == 2){
                    fprintf(newFile, "%c", '#');
                }
            }
            fprintf(newFile, "\n");
        }
        if (it!= 0){
            fprintf(newFile, "\n------------------------------------------\n\n");
        }
        
        else{
            printf("\nFIM DA EXECUCAO:\nArquivo restaum.out completo com as informações de saída!");
            printf("\n\nProjeto criado por Diego Sugai.");
            printf("\n\nMuito obrigado por utilizar o programa! Tenha um ótimo dia!");
        }
    }
    fclose(newFile);
}