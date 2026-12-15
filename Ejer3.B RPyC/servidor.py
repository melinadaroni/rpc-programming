import rpyc
from rpyc.utils.server import ThreadedServer

class CalculadoraService(rpyc.Service):

    def exposed_suma(self, a, b):
        return a + b

    def exposed_resta(self, a, b):
        return a - b

    def exposed_divide(self, a, b):

        if b == 0:
            return 0

        return a // b

    def exposed_multiplica(self, a, b):
        return a * b


if __name__ == "__main__":

    servidor = ThreadedServer(
        CalculadoraService,
        port=18861
    )

    print("Servidor Calculadora iniciado")

    servidor.start()
