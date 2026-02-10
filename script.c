#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char nomeArquivo[100];

typedef struct {
    int prioridade;
    int categoria;
    int tempo;
} Paciente;

Paciente *filaPacientes;
int numPacientes=0;

void leDados(char* nomeArquivo){

    FILE *pontArq = fopen(nomeArquivo, "r");
    
    char linha[256]; 

    while (fgets(linha, sizeof(linha), pontArq) != NULL) { numPacientes++;} // to pegando o nmr de linhas no arq
    fclose(pontArq);

    filaPacientes = (Paciente *)malloc(numPacientes * sizeof(Paciente));    

    pontArq = fopen(nomeArquivo, "r");
    
    int index=0;
    while (fgets(linha, sizeof(linha), pontArq) != NULL) {
        char *token;
        token = strtok(linha, ",");
        
        if(strcmp(token,"Vermelho")==0)
            filaPacientes[index].prioridade = 1;
        if(strcmp(token,"Laranja")==0)
            filaPacientes[index].prioridade = 2;
        if(strcmp(token,"Amarelo")==0)
            filaPacientes[index].prioridade = 3;
        if(strcmp(token,"Verde")==0)
            filaPacientes[index].prioridade = 4;
        if(strcmp(token,"Azul")==0)
            filaPacientes[index].prioridade = 5;

        token = strtok(NULL, ","); 

        //Idoso, PCD, Gravida, Pessoa Obesa, Recem Nascido, N/A 

        if(strcmp(token,"Idoso")==0)
            filaPacientes[index].categoria = 1;
        if(strcmp(token,"PCD")==0)
            filaPacientes[index].categoria = 2;
        if(strcmp(token,"Gravida")==0)
            filaPacientes[index].categoria = 3;
        if(strcmp(token,"Pessoa Obesa")==0)
            filaPacientes[index].categoria = 4;
        if(strcmp(token,"Recem Nascido")==0)
            filaPacientes[index].categoria = 5;
        if(strcmp(token,"N/A")==0)
            filaPacientes[index].categoria = 6;

        token = strtok(NULL, ",");
        filaPacientes[index].tempo = atoi(token);

        index++;
    }   
    fclose(pontArq);
}

void escalonaPrioridades(Paciente *pacientes){
    for(int i=0;i<numPacientes;i++){
        if(pacientes[i].prioridade==2 && pacientes[i].tempo > 10){
            pacientes[i].prioridade=1;
        }
        else if(pacientes[i].prioridade==3 && pacientes[i].tempo > 60){
            pacientes[i].prioridade=2;
        }
        else if(pacientes[i].prioridade==4 && pacientes[i].tempo > 120){
            pacientes[i].prioridade=3;
        }
        else if(pacientes[i].prioridade==5 && pacientes[i].tempo > 240){
            pacientes[i].prioridade=4;
        }
    }
}

int comparaPacientes(Paciente a, Paciente b){ //criterio p troca no quikcsort
    if(a.prioridade != b.prioridade){
        return a.prioridade < b.prioridade; 
    }

    if(a.prioridade==1| a.prioridade==2){
        return a.tempo > b.tempo; 
    }
    
    if((a.categoria!=6 && b.categoria==6) || (b.categoria!=6 && a.categoria==6)){
        return a.categoria < b.categoria; //sinao um for n/a, o outro vai primeiro q ele
    }

    return a.tempo > b.tempo;
}

int particao (Paciente * A, int p, int r) {
    int x, i, j;
    Paciente pacx = A[r];
    i = p - 1;
    j = p;
    while(j <= r-1) {
        if(comparaPacientes(A[j], pacx)) 
        {
            i++;
            Paciente temp = A[i];
            A[i] = A[j];
            A[j] = temp;
        }
        ++j;
    }

    Paciente temp = A[i+1];
    A[i+1] = A[r];
    A[r] = temp;

    return (i+1);
}

void organizacaoPrioridade(Paciente * A, int p, int r) {
    int q;
    if( p < r )
    {
        q = particao(A, p, r);
        organizacaoPrioridade(A, p, q-1);
        organizacaoPrioridade(A, q+1, r);
    }
}

void imprimeFila(Paciente * fila){

    FILE *ponteiro_arquivo;
    ponteiro_arquivo = fopen("OrdemDeAtendimentos.csv", "w");

    char prioridade[256];
    char categoria[256];


    for(int i=0; i<numPacientes;i++){
        switch (fila[i].prioridade)
        {
        case 1:
            strcpy(prioridade,"Vermelho");
            break;
        case 2:
            strcpy(prioridade,"Laranja");
            break;
        case 3:
            strcpy(prioridade,"Amarelo");
            break;
        case 4:
            strcpy(prioridade,"Verde");
            break;
        case 5:
            strcpy(prioridade,"Azul");
            break;
        default:
            break;
        }
       

        switch (fila[i].categoria)
        {
        case 1:
            strcpy(categoria,"Idoso");
            break;
        case 2:
            strcpy(categoria,"PCD");
            break;
        case 3:
            strcpy(categoria,"Gravida");
            break;
        case 4:
            strcpy(categoria,"Pessoa Obesa");
            break;
        case 5: 
            strcpy(categoria, "Recem Nascido");
            break;
        case 6:
            strcpy(categoria,"N/A");
            break;
        }

        fprintf(ponteiro_arquivo,"%s,%s,%d\n", prioridade, categoria, filaPacientes[i].tempo );
    }
}

int main(int argc, char *argv[]){
    strcpy(nomeArquivo, argv[1]); 
    leDados(nomeArquivo); 
    escalonaPrioridades(filaPacientes);
    organizacaoPrioridade(filaPacientes, 0, numPacientes-1);
    imprimeFila(filaPacientes);
}