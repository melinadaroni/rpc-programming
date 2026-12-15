from concurrent import futures
import grpc

import calculadora_pb2
import calculadora_pb2_grpc


class CalculadoraServicer(
    calculadora_pb2_grpc.CalculadoraServicer):

    def Suma(self, request, context):

        return calculadora_pb2.Resultado(
            valor=request.op1 + request.op2
        )

    def Resta(self, request, context):

        return calculadora_pb2.Resultado(
            valor=request.op1 - request.op2
        )

    def Divide(self, request, context):

        if request.op2 == 0:
            return calculadora_pb2.Resultado(
                valor=0
            )

        return calculadora_pb2.Resultado(
            valor=request.op1 // request.op2
        )

    def Multiplica(self, request, context):

        return calculadora_pb2.Resultado(
            valor=request.op1 * request.op2
        )


def serve():

    server = grpc.server(
        futures.ThreadPoolExecutor(
            max_workers=10
        )
    )

    calculadora_pb2_grpc.\
        add_CalculadoraServicer_to_server(
            CalculadoraServicer(),
            server
        )

    server.add_insecure_port(
        '[::]:50051'
    )

    server.start()

    print("Servidor iniciado")

    server.wait_for_termination()


if __name__ == '__main__':
    serve()
