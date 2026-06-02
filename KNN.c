#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>
#include <ctype.h>

FILE * entrada;
int **conjunto_entrenamiento;
int NUM_REGISTROS;
int NUM_ATRIBUTOS;
int NUM_CLASES = 0;
int K;

struct dato_pruba{
	//vector de atributos
	int* vector;
	//vector de distancia con los datos de entrenamiento
	double** distancias;
	//clase a la quepertenece
	int clase;
};
typedef struct dato_pruba Dato_Prueba;

struct clase{
	int id;
	int votos;
};
typedef struct clase Clase;

int cambiar(void * cadena){
	char *texto = (char *)cadena;
   	int suma = 0;
   	for (int i = 0; i<strlen(texto); i++){
    	if(texto[i]!= '\n'){
    		suma = suma + (int)texto[i];
    	}
	}

	return suma;
}

int* separa(char* linea, int NUM_ATRIBUTOS){
	int * conjunto_entrenamiento = (int*) malloc(NUM_ATRIBUTOS * sizeof(int));
	char *l;
	int i,k,j;
	k = 0;
	j = 0;
	int v_convertido;
	int es_caracter=0;
	for(i=0;i<=strlen(linea);i++){
		if(linea[i] == ' ' || (linea[i] == '\n')){
			l = (char*) malloc(i-k * sizeof(char));
			strncpy(l, linea+k, i-k);
			for (int j = 0; j < strlen(l); ++j)
			{
				if(!(isdigit(l[j])) && l[j]!='\r'){
					es_caracter =1;
			 	}
			}
			if(es_caracter){
				if (l[0] != '\0'){
					v_convertido=cambiar(l);
					conjunto_entrenamiento[j] = v_convertido;
				}
			}else{
				conjunto_entrenamiento[j] = atoi(l);
			}
			k = i+1;
			j++;
		}
	}
	return conjunto_entrenamiento;
}

int* Busca_clases(int NUM_ATRIBUTOS){
	int existe;
	int i,j;
	int *clases = (int*) malloc(NUM_REGISTROS * sizeof(int));
	for(i=0;i<NUM_REGISTROS;i++){
		if(i == 0){
			clases[i] = conjunto_entrenamiento[i][NUM_ATRIBUTOS-1];
		}else{
			existe = 0;
			for(j=0;j<i;j++){
				if(conjunto_entrenamiento[i][NUM_ATRIBUTOS-1] == clases[j]){
					existe = 1;
					break;
				}
			}
			if(existe == 0){
				clases[i] = conjunto_entrenamiento[i][NUM_ATRIBUTOS-1];
			}else{
				clases[i] = -1;
			} 
		}
	}
	return clases;
}

int calcula_atributos(void* linea){
	char* l = (char*)linea;
	int i;
	int contador = 0;
	for (i=0;i < strlen(l); i++ ){
		if (l[i] == ' ' && i < strlen(l)-2){
			contador++;
		}
	}
	return contador+1;
}

void imprime(int* vector, int n){
	int i;
	for(i=0;i<n;i++){	
		printf("%d ", vector[i]);
	}
	printf("\n");
}

double ** Calcula_distancias(int* vector, int n){
	int i,j;
	double suma = 0;
	double** distancias = (double**) malloc(2*sizeof(double*));
	distancias[0] = (double*) malloc(NUM_REGISTROS*sizeof(double));
	distancias[1] = (double*) malloc(NUM_REGISTROS*sizeof(double));
	for(i=0;i<NUM_REGISTROS;i++){
		suma = 0;
		if(i != n){
			for(j=0;j<NUM_ATRIBUTOS-1;j++){
				suma = suma + pow((vector[j]-conjunto_entrenamiento[i][j]),2);
			}
			distancias[0][i] = (double)conjunto_entrenamiento[i][NUM_ATRIBUTOS-1]; 
			distancias[1][i] = sqrt(suma);
		}
	}
	return distancias;
}

int* copia(int* vector, int* atributos){
	int i;
	for(i=0;i<NUM_ATRIBUTOS-1;i++){
		vector[i] = atributos[i];
	}
	return vector;
}

void Intercambia(double **arr, int ini, int mitad, int fin) {
   	int i, j, k;
   	int b[NUM_REGISTROS];
   	int a[NUM_REGISTROS];
   	for(i = ini, j = mitad + 1, k = ini; i <= mitad && j <= fin; k++) {
    	if(arr[1][i] <= arr[1][j]){
    		b[k] = arr[1][i];
    		a[k] = arr[0][i];
    		i++;	
    	}else{
         	b[k] = arr[1][j];
         	a[k] = arr[0][j];
         	j++;
      	}
    }
   	while(i <= mitad) {
   		b[k] = arr[1][i];
   		a[k] = arr[0][i];
   		k++;
   		i++;
   	}         	
   	while(j <= fin){
   		b[k] = arr[1][j];
   		a[k] = arr[0][j];
   		k++;
   		j++;
   	}   
   	for(k = ini; k <= fin; k++){
      	arr[1][k] = b[k];
      	arr[0][k] = a[k];
    }
}

void MergeSortRec(double **arr, int ini, int fin){
	int mitad;
	if(ini < fin){
		mitad = ((ini +fin)/2);
		MergeSortRec(arr, ini, mitad);
		MergeSortRec(arr, (mitad+1), fin);
		Intercambia(arr, ini, mitad, fin);
	}
}

int votacion(double **distancias, Clase *clases){
	int i,j;
	double **votacion = (double**)malloc(2*sizeof(double*));
	votacion[0] = (double*)malloc(NUM_CLASES*sizeof(double));
	votacion[1] = (double*)malloc(NUM_CLASES*sizeof(double));
	for(i=1;i<=K;i++){
		for(j=0;j<NUM_CLASES;j++){
			if((int)distancias[0][i]==clases[j].id){
				clases[j].votos++;
				break;
			}
		}
	}
	for(i=0;i<NUM_CLASES;i++){
		votacion[0][i] = (double)clases[i].id;
		votacion[1][i] = (double)clases[i].votos;
		clases[i].votos = 0;
	}
	MergeSortRec(votacion,0,NUM_CLASES-1);
	return (int)votacion[0][NUM_CLASES-1];
}

int** cuenta(int *vector,Clase *clases){
	int i,j;
	int **conteo = (int**)malloc(2*sizeof(int*));
	conteo[0] = (int*)malloc(NUM_CLASES*sizeof(int));
	conteo[1] = (int*)malloc(NUM_CLASES*sizeof(int));
	for(i=0;i<NUM_REGISTROS;i++){
		for(j=0;j<NUM_CLASES;j++){
			if(vector[i]==clases[j].id){
				clases[j].votos++;
				break;
			}
		}
	}
	for(i=0;i<NUM_CLASES;i++){
		conteo[0][i] = clases[i].id;
		conteo[1][i] = clases[i].votos;
		clases[i].votos = 0;
	}
	return conteo;
}

int main(int argc, char *argv[]){
	char nombre[100];
	char lee[128];
	int *c;;
	char **lineas;
	int i;
	int **datos_reales;
	int **datos_prediccion;
	int *vector_clsificacion;
	int *vector_entrnamiento;
	Dato_Prueba **conjunto_prueba;
	Clase *clases;
	float bc = 0;
	float efe;

	printf("Proporcione el nombre del archivo (*.dat)\n");
	scanf("%s", nombre);

	char archivo [strlen(nombre)];
	strcpy(archivo, nombre);

	//Abre el archivo para contar el numero de registros
	entrada = fopen(archivo,"r");
	i=0;
	if (entrada == NULL){
		printf("Error al abrir el archivo\n");
		return -1;
	}
	while(fgets(lee, 128, entrada)) {
    	NUM_REGISTROS++;
	}

	c = (int*) malloc(NUM_REGISTROS*sizeof(int));
	lineas = (char**) malloc(NUM_REGISTROS * sizeof(char*));
	conjunto_prueba = (Dato_Prueba**) malloc(NUM_REGISTROS * sizeof(Dato_Prueba));
	vector_clsificacion = (int*) malloc(NUM_REGISTROS*sizeof(int));
	vector_entrnamiento = (int*) malloc(NUM_REGISTROS*sizeof(int));

	entrada = fopen(archivo,"r");
	i=0;
	while(fgets(lee, 128, entrada)) {
    	lineas[i] = (char*) malloc(128 * sizeof(char));
    	//almacena cada linea en la matriz de lineas
    	strncpy(lineas[i], lee, strlen(lee));
    	i++;
	}
	NUM_ATRIBUTOS = calcula_atributos(lineas[0]);

	conjunto_entrenamiento = (int**) malloc(NUM_REGISTROS * sizeof(int**));
	for(i = 0; i < NUM_REGISTROS; i++){
		conjunto_entrenamiento[i]= (int*) malloc(NUM_ATRIBUTOS  * sizeof(int));
		if (i==(NUM_REGISTROS-1)){
			strcat(lineas[i],"\n ");
		}
		conjunto_entrenamiento[i]= separa(lineas[i], NUM_ATRIBUTOS);
	}
	printf("\n");
	c = Busca_clases(NUM_ATRIBUTOS);
	for(i=0;i<NUM_REGISTROS;i++){
		if(c[i]!=-1){
			NUM_CLASES++;
		}
	}

	clases = (Clase*) malloc(NUM_CLASES*sizeof(Clase));
	int j = 0;
	for(i=0;i<NUM_REGISTROS;i++){
		vector_entrnamiento[i] = conjunto_entrenamiento[i][NUM_ATRIBUTOS-1];
		if(c[i]!=-1){
			clases[j].id = c[i];
			j++;
		}
	}
	printf("*****Dimensiones de la base de datos*****\n");
	printf("Numero de registros: %d\n", NUM_REGISTROS);
	printf("Numero de atributos: %d\n", NUM_ATRIBUTOS);
	printf("clases presentes: ");
	for(i=0;i<NUM_CLASES;i++){
		printf("%d, ", clases[i].id);
	}
	printf("\n");
	printf("Numero de clases: %d \n", NUM_CLASES);

	printf("\n");
	printf("ingresa el valor para la variable k(vecinos)\n");
	scanf("%d", &K);
	printf("\n");
 	#pragma omp parallel for
		for(i=0;i<NUM_REGISTROS;i++){
			conjunto_prueba[i] = (Dato_Prueba*) malloc(sizeof(Dato_Prueba));
			conjunto_prueba[i]->vector = (int*) malloc(NUM_ATRIBUTOS-1 * sizeof(int));
			conjunto_prueba[i]->distancias = (double**) malloc(2 * sizeof(double*));
			conjunto_prueba[i]->distancias[0] = (double*) malloc(NUM_REGISTROS * sizeof(double));
			conjunto_prueba[i]->distancias[1] = (double*) malloc(NUM_REGISTROS * sizeof(double));
			conjunto_prueba[i]->vector = copia(conjunto_prueba[i]->vector, conjunto_entrenamiento[i]);
			conjunto_prueba[i]->distancias = Calcula_distancias(conjunto_prueba[i]->vector, i);
			MergeSortRec(conjunto_prueba[i]->distancias,0,NUM_REGISTROS-1);
			conjunto_prueba[i]->clase = votacion(conjunto_prueba[i]->distancias, clases);
			vector_clsificacion[i] = conjunto_prueba[i]->clase; 
		}

	if(NUM_REGISTROS<=16){
		printf("Conjunto de Entrenamiento: \n\n");
		for(i=0;i<NUM_REGISTROS;i++){
			imprime(conjunto_entrenamiento[i], NUM_ATRIBUTOS);
		}
		printf("\n");
		printf("Conjunto de Prueba: \n\n");
		for(i=0;i<NUM_REGISTROS;i++){
			imprime(conjunto_prueba[i]->vector, NUM_ATRIBUTOS-1);
		}
		printf("\n");
		printf("Vector de Clasificacion: \n\n");
		printf("[");
		for(i=0;i<NUM_REGISTROS;i++){
			printf("%d, ", vector_clsificacion[i]);	
		}
		printf("]");
		printf("\n\n");	
	}
	

	
	datos_reales =(int**) malloc(2*sizeof(int*));
	datos_reales[0] =(int*) malloc(NUM_CLASES*sizeof(int));
	datos_reales[1] =(int*) malloc(NUM_CLASES*sizeof(int));
	datos_reales = cuenta(vector_entrnamiento, clases);
	/*printf("datos reales:\n");
	for(i=0;i<NUM_CLASES;i++){
		printf("clase %d: %d\n", datos_reales[0][i], datos_reales[1][i]);
	}
	printf("\n");*/
	datos_prediccion =(int**) malloc(2*sizeof(int*));
	datos_prediccion[0] =(int*) malloc(NUM_CLASES*sizeof(int));
	datos_prediccion[1] =(int*) malloc(NUM_CLASES*sizeof(int));	
	datos_prediccion = cuenta(vector_clsificacion, clases);
	/*printf("datos predicion:\n");
	for(i=0;i<NUM_CLASES;i++){
		printf("clase %d: %d\n", datos_prediccion[0][i], datos_prediccion[1][i]);
	}*/

	bc = 0;
    #pragma omp parallel for reduction(+:bc)
		for (int i = 0; i < NUM_CLASES; ++i){
			if(datos_reales[1][i] <= datos_prediccion[1][i]){
				bc = bc + datos_reales[1][i];
			}else{
				bc = bc + datos_prediccion[1][i];
			}
		}

	efe = (bc/NUM_REGISTROS)*100;
	printf("\nLa efectividad obtenida por K-NN fue de = %.2f%s\n ",efe,"%");
}