// pso.c
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include "pso.h"

//Estrutura interna de cada Partícula
typedef struct{
    double *position; //Vetor de posição da partícula
    double *velocity; //Vetor de velocidade da partícula
    double *pBest_position; //Vetor da melhor posição pessoal encontrada pela partícula
    double pBest_fitness; //Valor do fitness da melhor posição pessoal
} Particle;

//Função auxiliar
static double get_random(double min, double max){
    return min + (max - min) * ((double)rand() / RAND_MAX);
}

//Implementação completa do PSO
void run_pso(PSO_Params params, FitnessFunction check_fitness, double *out_best_pos, double *out_best_fitness){
    Particle *swarm = malloc(params.num_particles * sizeof(Particle));
    *out_best_fitness = DBL_MAX; //Inicializa o melhor fitness global com o maior valor possível

    //1. Inicialização do Enxame
    for(int i = 0; i < params.num_particles; i++){
        //Aloca memória para posição, velocidade e melhor posição pessoal
        swarm[i].position = malloc(params.dimensions * sizeof(double));
        swarm[i].velocity = malloc(params.dimensions * sizeof(double));
        swarm[i].pBest_position = malloc(params.dimensions * sizeof(double));

        //Inicializa posição e velocidade aleatoriamente dentro dos limites
        for(int d = 0; d < params.dimensions; d++){
            swarm[i].position[d] = get_random(params.min_pos, params.max_pos);
            swarm[i].velocity[d] = get_random(-1.0, 1.0);
            swarm[i].pBest_position[d] = swarm[i].position[d];
        }

        //Avalia o fitness inicial e define pBest
        swarm[i].pBest_fitness = check_fitness(swarm[i].position, params.dimensions);

        //Atualiza gBest global se necessário
        if(swarm[i].pBest_fitness < *out_best_fitness){
            *out_best_fitness = swarm[i].pBest_fitness;
            for(int d = 0; d < params.dimensions; d++){
                out_best_pos[d] = swarm[i].position[d];
            }
        }
    }

    //2. Loop Principal do PSO
    for(int iter = 0; iter < params.max_iter; iter++){
        /*
        Atualiza o peso de inércia (w) dinamicamente para melhorar a convergência
        Estratégia comum: diminui linearmente de um valor máximo para um mínimo ao 
        longo das iterações (ou seja, começa explorando mais, e termina explorando 
        mais localmente).
        */
        double current_w = params.w_max - ((params.w_max - params.w_min) / params.max_iter) * iter;
        
        //Para cada partícula, avalia o fitness, atualiza pBest e gBest, e depois atualiza velocidade e posição
        for(int i = 0; i < params.num_particles; i++){
            double current_fitness = check_fitness(swarm[i].position, params.dimensions);

            //Atualiza pBest
            if(current_fitness < swarm[i].pBest_fitness){
                swarm[i].pBest_fitness = current_fitness;
                for(int d = 0; d < params.dimensions; d++){
                    swarm[i].pBest_position[d] = swarm[i].position[d];
                }
            }

            //Atualiza gBest
            if(current_fitness < *out_best_fitness){
                *out_best_fitness = current_fitness;
                for(int d = 0; d < params.dimensions; d++){
                    out_best_pos[d] = swarm[i].position[d];
                }
            }
        }

        //3. Atualiza velocidade e posição
        for(int i = 0; i < params.num_particles; i++){
            for(int d = 0; d < params.dimensions; d++){
                double r1 = get_random(0.0, 1.0);
                double r2 = get_random(0.0, 1.0);
                
                //v_ik = w * v_ik + c1 * r1 * (pbest_ik − x_ik) + c2 * r2 * (gbest_k − x_ik)
                swarm[i].velocity[d] = (current_w * swarm[i].velocity[d]) + 
                                       (params.c1 * r1 * (swarm[i].pBest_position[d] - swarm[i].position[d])) + 
                                       (params.c2 * r2 * (out_best_pos[d] - swarm[i].position[d]));
                //x_ik+1 = x_ik + v_ik+1
                swarm[i].position[d] += swarm[i].velocity[d];
            }
        }
    }

    //4. Libera memória
    for(int i = 0; i < params.num_particles; i++){
        free(swarm[i].position);
        free(swarm[i].velocity);
        free(swarm[i].pBest_position);
    }
    free(swarm);
}