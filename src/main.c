//main.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>
#include <sys/time.h>
#include "pso.h" 

//Exemplo de função objetivo: Sphere Function (mínimo global em 0)
//Podemos usar uma mais complexa
double sphere_function(double *pos, int dimensions){
    double sum = 0.0;
    for(int i = 0; i < dimensions; i++){
        sum += pos[i] * pos[i];
    }
    return sum;
}

int main(){
    srand(time(NULL));

    //Configura os parâmetros do PSO
    PSO_Params my_params = {
        .dimensions = 3, //x, y, z
        .num_particles = 40000,
        .max_iter = 15000,
        .w_max = 0.9, //Valor comum para o peso de inércia inical
        .w_min = 0.4, //Valor comum para o peso de inércia final
        .c1 = 1.5, //Valor comum para o coeficiente cognitivo
        .c2 = 1.5, //Valor comum para o coeficiente social. Normalmente c1 + c2 = 3.0 para balancear a influência entre pBest e gBest
        .min_pos = -10.0,
        .max_pos = 10.0 
    };

    //Aloca memória para armazenar a melhor posição e fitness encontrados
    double *best_position = malloc(my_params.dimensions * sizeof(double));
    double best_fitness;

    struct timeval start, end;

    gettimeofday(&start, NULL); 
    run_pso(my_params, sphere_function, best_position, &best_fitness);
    gettimeofday(&end, NULL); 

    double time_spent = (double)(end.tv_sec - start.tv_sec) * 1e6 + (double)(end.tv_usec - start.tv_usec);

    printf("Melhor custo: %f\n", best_fitness);
    printf("Tempo de execução: %f \n", time_spent);
    
    free(best_position);
    return 0;
}