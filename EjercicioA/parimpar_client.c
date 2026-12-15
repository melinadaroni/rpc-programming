#include <stdio.h>
#include <stdlib.h>
#include "parimpar.h"

int main(int argc, char *argv[]) {

    CLIENT *cl;

    int numero;

    resultado *res;

    if (argc != 2) {
        printf("Uso: %s <ip_servidor>\n", argv[0]);
        exit(1);
    }

    cl = clnt_create(argv[1],
                     PARIMPAR_PROG,
                     PARIMPAR_VER,
                     "udp");

    if (cl == NULL) {
        clnt_pcreateerror(argv[1]);
        exit(1);
    }

    printf("Ingrese un numero: ");
    scanf("%d", &numero);

    res = verificar_paridad_1(&numero, cl);

    if (res == NULL) {
        clnt_perror(cl, "Error RPC");
        exit(1);
    }

    if (res->es_par)
        printf("El numero es PAR\n");
    else
        printf("El numero es IMPAR\n");

    clnt_destroy(cl);

    return 0;
}
