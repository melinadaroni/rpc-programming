#include "parimpar.h"

resultado * verificar_paridad_1_svc(int *num, struct svc_req *req) {

    static resultado res;

    if ((*num % 2) == 0)
        res.es_par = 1;
    else
        res.es_par = 0;

    return &res;
}
