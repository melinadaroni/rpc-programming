#include <iostream>
#include <memory>

#include <grpcpp/grpcpp.h>

#include "calculadora.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using calculadora::Operacion;
using calculadora::Resultado;
using calculadora::Calculadora;

class CalculadoraCliente {

private:

    std::unique_ptr<Calculadora::Stub> stub_;

public:

    CalculadoraCliente(
        std::shared_ptr<Channel> channel)
        : stub_(
            Calculadora::NewStub(channel))
    {
    }

    int suma(int a, int b)
    {
        Operacion op;

        op.set_op1(a);
        op.set_op2(b);

        Resultado res;

        ClientContext context;

        Status status =
            stub_->Suma(
                &context,
                op,
                &res
            );

        if(status.ok())
            return res.valor();

        return -1;
    }

    int resta(int a, int b)
    {
        Operacion op;

        op.set_op1(a);
        op.set_op2(b);

        Resultado res;

        ClientContext context;

        Status status =
            stub_->Resta(
                &context,
                op,
                &res
            );

        if(status.ok())
            return res.valor();

        return -1;
    }

    int divide(int a, int b)
    {
        Operacion op;

        op.set_op1(a);
        op.set_op2(b);

        Resultado res;

        ClientContext context;

        Status status =
            stub_->Divide(
                &context,
                op,
                &res
            );

        if(status.ok())
            return res.valor();

        return -1;
    }

    int multiplica(int a, int b)
    {
        Operacion op;

        op.set_op1(a);
        op.set_op2(b);

        Resultado res;

        ClientContext context;

        Status status =
            stub_->Multiplica(
                &context,
                op,
                &res
            );

        if(status.ok())
            return res.valor();

        return -1;
    }
};

int main()
{
    CalculadoraCliente cliente(
        grpc::CreateChannel(
            "localhost:50051",
            grpc::InsecureChannelCredentials()
        )
    );

    int op1;
    int op2;

    std::cout << "Operando 1: ";
    std::cin >> op1;

    std::cout << "Operando 2: ";
    std::cin >> op2;

    std::cout << "\nSuma = "
              << cliente.suma(op1, op2);

    std::cout << "\nResta = "
              << cliente.resta(op1, op2);

    std::cout << "\nDivision = "
              << cliente.divide(op1, op2);

    std::cout << "\nMultiplicacion = "
              << cliente.multiplica(op1, op2);

    std::cout << std::endl;

    return 0;
}
