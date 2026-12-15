struct resultado {
    int es_par;
};

program PARIMPAR_PROG {
    version PARIMPAR_VER {

        resultado VERIFICAR_PARIDAD(int) = 1;

    } = 1;
} = 0x12345678;
