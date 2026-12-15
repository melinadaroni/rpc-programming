#include <stdio.h>
#include <stdlib.h>
#include "calculadora.h"

int main(int argc, char *argv[])
{
    CLIENT *cl;

    operandos ops;

    int *resultado;

    if(argc != 2)
    {
        printf("Uso: %s localhost\n", argv[0]);
        exit(1);
    }

    cl = clnt_create(argv[1],
                     CALCULADORA_PROG,
                     CALCULADORA_VERS,
                     "udp");

    if(cl == NULL)
    {
        clnt_pcreateerror(argv[1]);
        exit(1);
    }

    printf("Primer operando: ");
    scanf("%d",&ops.op1);

    printf("Segundo operando: ");
    scanf("%d",&ops.op2);

    resultado = suma_1(&ops, cl);
    printf("Suma = %d\n", *resultado);

    resultado = resta_1(&ops, cl);
    printf("Resta = %d\n", *resultado);

    resultado = divide_1(&ops, cl);
    printf("Division = %d\n", *resultado);

    resultado = multiplica_1(&ops, cl);
    printf("Multiplicacion = %d\n", *resultado);

    clnt_destroy(cl);

    return 0;
}
