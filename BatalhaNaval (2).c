#include <stdio.h>

//zerar o mapa
void zerarMapa(int mapa[][10],int tamanhoMapa ){
	for(int i = 0; i < tamanhoMapa; i++){
	    for(int j = 0; j < tamanhoMapa; j++){
	        	mapa[i][j] = 0;
	    }
	}
}

//mostrar o mapa
void mostraMapa(int mapa[][10], int tamanhoMapa){
	for(int i = 0; i < tamanhoMapa ; i++){
	    for(int j = 0; j < tamanhoMapa; j++){
	        	printf("%d ", mapa[i][j]);
	    }
	    	printf("\n");
	}
	printf("\n");
}

//distribui navios
void distribuirNavios(int mapa[][10], int tamanhoMapa, int jogador){
    int navio[10] = {5, 4, 4, 3, 3, 3, 2, 2, 2, 2};
    
    for(int i = 0; i < 10; i++){
        int posicaoValida = 0;
        int linha, coluna, orientacao;
        while(!posicaoValida){
            printf("Navio de tamanho %d\n", navio[i]);
            printf("Joagador%d Digite 1- Horizontal e 2- Vertical: ", jogador);
            scanf("%d", &orientacao);
            printf("-> Jogador%d digite a linha e a coluna para posicionar o navio de tamanho %d.\n Linha:", jogador, navio[i]);
            scanf("%d", &linha);
            printf(" Coluna:");
            scanf("%d", &coluna);
            
            
            // checa se cabe no mapa
           if(orientacao == 1){ // horizontal
           if(coluna < 0 || coluna + navio[i] > tamanhoMapa || linha < 0 || linha >= tamanhoMapa){
        printf("-> O navio nao cabe na horizontal!\n");
        continue;
    }
}      else { // vertical
       if(linha < 0 || linha + navio[i] > tamanhoMapa || coluna < 0 || coluna >= tamanhoMapa){
        printf("-> O navio nao cabe na vertical!\n");
        continue;
    }
}

       // checa se espaço está livre
       int ocupada = 0;
       for(int j = 0; j < navio[i]; j++){
       if(orientacao == 1){ // horizontal
         if(mapa[linha][coluna + j] != 0){
            ocupada = 1;
            break;
        }
    }    else { // vertical
           if(mapa[linha + j][coluna] != 0){
            ocupada = 1;
            break;
        }
    }
}

      if(ocupada){
      printf("-> Posicao ocupada! Escolha outra.\n");
      mostraMapa(mapa, tamanhoMapa);
        continue;
}

      // se passou nas duas checagens
       posicaoValida = 1;
        }
        
        // marca o navio no mapa
        for(int j = 0; j < navio[i]; j++){
            if(orientacao == 1){
                  mapa[linha][coluna + j] = navio[i];
            }else{
                mapa[linha+j][coluna] = navio[i];
            }
          
        }
        
        mostraMapa(mapa, tamanhoMapa);
         printf("------------------------------------------\n");
    }
}

//atacar navios
int atacar(int mapaOfc[][10], int mapaVisaoAtk[][10], int jogador){
   
   int linha, coluna;
      
    printf("-> Jogador%d escolha a linha e coluna do ataque:\n Linha:", jogador);
    scanf("%d", &linha);
    printf("Coluna:");
    scanf("%d", &coluna);
    mostraMapa(mapaVisaoAtk, 10);

    
    //valida posicao
   while(linha < 0 || linha > 9 || coluna < 0 || coluna > 9 ){
       printf("-> Posicao invalida! Tente novamente!\n");
         scanf("%d %d", &linha, &coluna);
       
   }
    while(mapaVisaoAtk[linha][coluna] != 0){
        printf("-> Essa posicao ja foi atacada! Tente outra!\n");
     scanf("%d %d", &linha, &coluna);
    }
   
    if(mapaOfc[linha][coluna] != 0){
        printf("-> Voce acertou um navio!\n");
        mapaVisaoAtk[linha][coluna] = mapaOfc[linha][coluna];
        printf("\n-----Mapa de apoio do jogador%d-----\n", jogador);
        mostraMapa(mapaVisaoAtk, 10);
     
      return 1;
       
        
    }else{
        printf("-> Voce errou o navio!\n");
        mapaVisaoAtk[linha][coluna] = -1;
        printf("\n-----Mapa de apoio do jogador%d-----\n", jogador);
        mostraMapa(mapaVisaoAtk, 10);
      
        return 0;
    }
     }
  
int main(){

    int mapaJg1[10][10]; 
     zerarMapa(mapaJg1, 10);
     
    int mapaVisaoJg1[10][10];
    zerarMapa(mapaVisaoJg1, 10);
    
    int pontosJg1 = 0;
    printf("Mapa atual Jogador 1:\n");
    mostraMapa(mapaJg1, 10);
    
    distribuirNavios(mapaJg1, 10, 1);
    
//----------------------------------------------------------

   int mapaJg2[10][10]; 
   zerarMapa(mapaJg2, 10);
     
    int mapaVisaoJg2[10][10];
    zerarMapa(mapaVisaoJg2, 10);
    
    int pontosJg2 = 0;
    printf("Mapa atual Jogador 2:\n");
    mostraMapa(mapaJg2, 10);
    
    distribuirNavios(mapaJg2 ,10, 2);
    
//----------------------------------------------------------

    //controla pontos
    while(pontosJg1 < 3 && pontosJg2 < 3){
    pontosJg1 += atacar(mapaJg2, mapaVisaoJg1, 1);
    printf("\n-> pontos jogador 1: %d\n", pontosJg1);
    printf("***************\n");
    
   if(pontosJg1 == 3){
        printf("-> Jogador 1 venceu!");
        break;
    }
    
    pontosJg2 += atacar(mapaJg1, mapaVisaoJg2, 2);
    printf("\n-> pontos jogador 2: %d\n", pontosJg2);
    printf("***************\n");
    
    if(pontosJg2 == 3){
        printf("-> Jogador 2 venceu!");
        break;
     }
    }
    
   	return 0;
}

