//main.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <omp.h>
#include <sys/time.h>
#include "pso.h" 

#define _USE_MATH_DEFINES

//Exemplo de função objetivo: Sphere Function (mínimo global em 0)
double sphere_function(double *pos, int dimensions){
    double sum = 0.0;
    for(int i = 0; i < dimensions; i++){
        sum += pos[i] * pos[i];
    }
    return sum;
}

//Rastrigin Function: altamente multimodal, testa escapa de mínimos locais
//f(x) = 10*n + Σ(x_i² - 10*cos(2π*x_i)) — Mínimo global em (0,0,...,0) = 0
double rastrigin_function(double *pos, int dimensions){
    double sum = 10.0 * dimensions;
    for(int i = 0; i < dimensions; i++){
        sum += pos[i] * pos[i] - 10.0 * cos(2.0 * M_PI * pos[i]);
    }
    return sum;
}

int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr, "Uso: %s <num_particles> <max_iter>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int num_particles = atoi(argv[1]);
    int max_iter = atoi(argv[2]);

    if(num_particles <= 0 || max_iter <= 0){
        fprintf(stderr, "Os parâmetros devem ser inteiros positivos.\n");
        return EXIT_FAILURE;
    }

    srand(time(NULL));

    //Configura os parâmetros do PSO
    PSO_Params my_params = {
        .dimensions = 25, //Quanto mais, mais desafiador
        .num_particles = num_particles,
        .max_iter = max_iter,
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
    run_pso(my_params, rastrigin_function, best_position, &best_fitness);
    gettimeofday(&end, NULL); 

    double time_spent = (double)(end.tv_sec - start.tv_sec) * 1e6 + (double)(end.tv_usec - start.tv_usec);

    printf("Melhor custo: %f\n", best_fitness);
    printf("Tempo de execução: %f \n", time_spent);
    
    free(best_position);
    return 0;
}