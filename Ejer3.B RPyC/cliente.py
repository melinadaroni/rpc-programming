import rpyc

conexion = rpyc.connect(
    "localhost",
    18861
)

a = int(input("Operando 1: "))
b = int(input("Operando 2: "))

print("Suma =", conexion.root.suma(a,b))

print("Resta =", conexion.root.resta(a,b))

print("Division =", conexion.root.divide(a,b))

print("Multiplicacion =",
      conexion.root.multiplica(a,b))
