#include "calculadora.h"

int * suma_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int resultado;

    resultado = argp->op1 + argp->op2;

    return &resultado;
}

int * resta_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int resultado;

    resultado = argp->op1 - argp->op2;

    return &resultado;
}

int * divide_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int resultado;

    if(argp->op2 == 0)
        resultado = 0;
    else
        resultado = argp->op1 / argp->op2;

    return &resultado;
}

int * multiplica_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int resultado;

    resultado = argp->op1 * argp->op2;

    return &resultado;
}
