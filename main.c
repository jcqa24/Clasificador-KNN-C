#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "knn.h"

int lista(char *, char **, int);

int main()
{

    char *nameFileTraining = (char *)malloc(100 * sizeof(char *));
    char *nameFileTesting = (char *)malloc(100 * sizeof(char *));
    FILE *FT, *F;
    int i;

    int **DatosEn = (int **)malloc(25010 * sizeof(int *));
    for (int i = 0; i < 25010; i++)
    {
        DatosEn[i] = (int *)malloc(11 * sizeof(int));
    }

    int **DatosP = (int **)malloc(1000000 * sizeof(int *));

    for (int i = 0; i < 25010; i++)
    {
        DatosP[i] = (int *)malloc(11 * sizeof(int));
    }
    char *word = (char *)malloc(20 * sizeof(char));
    char *lines = (char *)malloc(100 * sizeof(char));
    int res;
    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
    printf("\n\t\tSistema de clasificacion KNN\n\n");
    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

    printf("\n\nProporcione el nombre del archivo de entrenamiento\n");

    scanf("%s", nameFileTraining);

    int *Clasifiacion = (int *)malloc(10 * sizeof(int));
    int col = 0;
    int row = 0;
    int rowp = 0;
    int atrib = 0;
    int suma;
    int nclases = 0;
    int k;

    FT = fopen(nameFileTraining, "r");

    if (FT == NULL)
    {
        printf("Error al abrir archivo:\n");
        return 1;
    }
    while (fgets(lines, 100 * sizeof(char), (FILE *)FT))
    {
        word = strtok(lines, ",");
        while (word != NULL)
        {
            suma = 0;
            for (i = 0; i < strlen(word); i++)
            {
                suma += word[i];
            }

            DatosEn[row][col] = suma;
            col++;

            word = strtok(NULL, ",");
        }
        atrib = col;
        col = 0;
        row++;
    }

    printf("El numero de registros es: %d\n", row);
    printf("El numero de atributos es: %d\n", atrib);

    printf("Ingresa el numero de vecinos (k)\n");
    scanf("%d", &k);

    printf("El archivo de prueba es el mismo que de entrenamiento?:\n1-Si\n2-No\n");
    scanf("%d", &res);

    //Buscamos clases

    int cla;
    int add = 1;
    nclases = 0;

    int *Clases = (int *)malloc(15 * sizeof(int));

    for (int i = 0; i < row; i++)
    {
        add = 1;
        cla = DatosEn[i][atrib - 1];
        for (int j = 0; j < nclases; j++)
        {

            if (cla == Clases[j])
            {
                add = 0;
            }
        }
        if (add)
        {

            Clases[nclases] = cla;
            nclases++;
        }
    }

    printf("EL numero de clases es: %d\n", nclases);
    printf("Las clases son:");

    for (i = 0; i < nclases; i++)
    {
        printf(" %d \t", Clases[i]);
    }
    printf("\n");

    int total = 0;
    double accurry = 0.0;

    if (res == 1)
    {
        Clasifiacion = knn(DatosEn, DatosEn, Clases, nclases, row, atrib, k);

        for (i = 0; i < row; i++)
        {
            //printf("clasificacion %d\t\t Original %d\n",Clasifiacion[i],Datos[i][4]);
            if (Clasifiacion[i] == DatosEn[i][atrib - 1])
            {
                total++;
            }
        }
        accurry = (total / (double)row) * 100;
    }
    else
    {
        printf("\n\nProporcione el nombre del archivo de prueba\n");

        scanf("%s", nameFileTesting);

        F = fopen(nameFileTesting, "r");

        if (F == NULL)
        {
            printf("Error al abrir archivo:\n");
            return 1;
        }

        while (fgets(lines, 100 * sizeof(char), (FILE *)F))
        {
            word = strtok(lines, ",");
            while (word != NULL)
            {
                suma = 0;
                for (i = 0; i < strlen(word); i++)
                {
                    suma += word[i];
                }

                DatosP[rowp][col] = suma;

                col++;

                word = strtok(NULL, ",");
            }
            atrib = col;
            col = 0;
            rowp++;
        }
        Clasifiacion = knn(DatosEn, DatosP, Clases, nclases, rowp, atrib, k);
        for (i = 0; i < rowp; i++)
        {
            //printf("clasificacion %d\t\t Original %d\n",Clasifiacion[i],Datos[i][4]);
            if (Clasifiacion[i] == DatosP[i][atrib - 1])
            {
                total++;
            }
        }

        accurry = (total / (double)rowp) * 100;
    }

    printf("La exactitud es: %f\n", accurry);

    return 0;
}

int lista(char *word, char **lista, int n)
{
    int i;
    if (n == 0)
    {
        return 1;
    }
    for (i = 0; i < n; i++)
    {
        if (strcmp(lista[i], word))
        {
            return 0;
        }
    }

    return 1;
}
