struct operandos {
    int op1;
    int op2;
};

program CALCULADORA_PROG {
    version CALCULADORA_VERS {

        int SUMA(operandos) = 1;

        int RESTA(operandos) = 2;

        int DIVIDE(operandos) = 3;

        int MULTIPLICA(operandos) = 4;

    } = 1;

} = 0x20000001;
