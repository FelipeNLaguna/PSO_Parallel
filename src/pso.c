// pso.c
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <omp.h>
#include "pso.h"

//Estrutura interna de cada Partícula
typedef struct{
    double *position; //Vetor de posição da partícula
    double *velocity; //Vetor de velocidade da partícula
    double *pBest_position; //Vetor da melhor posição pessoal encontrada pela partícula
    double pBest_fitness; //Valor do fitness da melhor posição pessoal
} Particle;

//Função auxiliar — thread-safe usando estado local por thread
static double get_random(double min, double max, unsigned int *seed){
    return min + (max - min) * ((double)rand_r(seed) / RAND_MAX);
}

//Implementação completa do PSO
void run_pso(PSO_Params params, FitnessFunction check_fitness, double *out_best_pos, double *out_best_fitness){
    Particle *swarm = malloc(params.num_particles * sizeof(Particle));
    *out_best_fitness = DBL_MAX; //Inicializa o melhor fitness global com o maior valor possível
    const double FITNESS_GOAL = 0.0; // Valor mínimo conhecido para Sphere e Rastrigin
    const double FITNESS_EPS = 1e-12; // Tolerância para comparação de ponto flutuante

    //1. Inicialização do Enxame
    // [OPENMP] Paraleliza a inicialização das partículas.
    // Cada thread inicializa um subconjunto de partículas de forma independente.
    // A redução de gBest é feita com `critical` para evitar race condition.
    #pragma omp parallel
    {
        #pragma omp for
        for(int i = 0; i < params.num_particles; i++){
            // Semente determinística baseada no índice da partícula
            unsigned int seed = (unsigned int)(i * 1234567 + 42);

            swarm[i].position      = malloc(params.dimensions * sizeof(double));
            swarm[i].velocity      = malloc(params.dimensions * sizeof(double));
            swarm[i].pBest_position = malloc(params.dimensions * sizeof(double));

            for(int d = 0; d < params.dimensions; d++){
                swarm[i].position[d]       = get_random(params.min_pos, params.max_pos, &seed);
                swarm[i].velocity[d]       = get_random(-1.0, 1.0, &seed);
                swarm[i].pBest_position[d] = swarm[i].position[d];
            }

            swarm[i].pBest_fitness = check_fitness(swarm[i].position, params.dimensions);

            // [OPENMP] Região crítica: apenas uma thread por vez atualiza gBest
            #pragma omp critical
            {
                if(swarm[i].pBest_fitness < *out_best_fitness){
                    *out_best_fitness = swarm[i].pBest_fitness;
                    for(int d = 0; d < params.dimensions; d++){
                        out_best_pos[d] = swarm[i].position[d];
                    }
                }
            }
        }
    } // fim parallel (inicialização)

    //2. Loop Principal do PSO
    int should_stop = (*out_best_fitness <= FITNESS_GOAL + FITNESS_EPS) ? 1 : 0;
    for(int iter = 0; iter < params.max_iter && !should_stop; iter++){
        double current_w = params.w_max - ((params.w_max - params.w_min) / params.max_iter) * iter;

        // [OPENMP] Paraleliza a avaliação de fitness e atualização de pBest/gBest.
        // A variável current_w é somente leitura — sem race condition.
        // A atualização de gBest usa `critical` pois out_best_fitness e out_best_pos
        // são compartilhados entre todas as threads.
        #pragma omp parallel
        {
            #pragma omp for
            for(int i = 0; i < params.num_particles; i++){
                double current_fitness = check_fitness(swarm[i].position, params.dimensions);

                //Atualiza pBest (privado por partícula — sem race condition)
                if(current_fitness < swarm[i].pBest_fitness){
                    swarm[i].pBest_fitness = current_fitness;
                    for(int d = 0; d < params.dimensions; d++){
                        swarm[i].pBest_position[d] = swarm[i].position[d];
                    }
                }

                // [OPENMP] Região crítica: atualiza gBest de forma segura
                #pragma omp critical
                {
                    if(current_fitness < *out_best_fitness){
                        *out_best_fitness = current_fitness;
                        for(int d = 0; d < params.dimensions; d++){
                            out_best_pos[d] = swarm[i].position[d];
                        }
                    }
                }
            }

            //3. Atualiza velocidade e posição
            // [OPENMP] Loop já dentro da região parallel — cada thread trata suas partículas.
            // out_best_pos é lido, não escrito aqui — sem race condition.
            #pragma omp for
            for(int i = 0; i < params.num_particles; i++){
                // Semente determin\u00edstica baseada no \u00edndice da part\u00edcula e itera\u00e7\u00e3o
                unsigned int seed = (unsigned int)(i * 1234567 + iter * 7654321);
                for(int d = 0; d < params.dimensions; d++){
                    double r1 = get_random(0.0, 1.0, &seed);
                    double r2 = get_random(0.0, 1.0, &seed);

                    //v_ik = w * v_ik + c1 * r1 * (pbest_ik − x_ik) + c2 * r2 * (gbest_k − x_ik)
                    swarm[i].velocity[d] = (current_w * swarm[i].velocity[d]) +
                                           (params.c1 * r1 * (swarm[i].pBest_position[d] - swarm[i].position[d])) +
                                           (params.c2 * r2 * (out_best_pos[d] - swarm[i].position[d]));
                    //x_ik+1 = x_ik + v_ik+1
                    swarm[i].position[d] += swarm[i].velocity[d];
                }
            }
        } // fim parallel (iteração)

        if(*out_best_fitness <= FITNESS_GOAL + FITNESS_EPS){
            should_stop = 1;
        }
    }

    //4. Libera memória (sem dependências — loop simples)
    for(int i = 0; i < params.num_particles; i++){
        free(swarm[i].position);
        free(swarm[i].velocity);
        free(swarm[i].pBest_position);
    }
    free(swarm);
}