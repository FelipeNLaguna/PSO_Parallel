//pso.h
#ifndef PSO_H
#define PSO_H

//Tipo para o ponteiro da Função Objetivo
typedef double(*FitnessFunction)(double* position, int dimensions);

//Estrutura para os parâmetros do PSO
typedef struct{
    int dimensions; //Número de variáveis do problema (3 no caso da função Sphere)
    int num_particles; //Número de partículas no enxame
    int max_iter; //Número máximo de iterações
    double w_max; //Inércia = Tendência da partícula de manter sua velocidade      
    double w_min; //Muda dinamicamente para melhorar a convergência
    double c1; //Cognitivo = Tendência da partícula de seguir seu melhor resultado pessoal (pBest)    
    double c2; //Social = Tendência da partícula de seguir o melhor resultado global (gBest)    
    double min_pos; //Limite inferior para a posição das partículas
    double max_pos; //Limite superior para a posição das partículas
}PSO_Params;

//Declaração da função pública para rodar o PSO
void run_pso(PSO_Params params, FitnessFunction evaluate_fitness, double *out_best_pos, double *out_best_fitness);

#endif