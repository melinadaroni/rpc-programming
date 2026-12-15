#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PUERTO 5000

int esPrimo(int n) {
    if (n < 2)
        return 0;

    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int siguientePrimo(int n) {
    int num = n + 1;

    while (!esPrimo(num)) {
        num++;
    }

    return num;
}

int main() {

    int servidor_fd;
    int cliente_fd;

    struct sockaddr_in direccion;
    int addrlen = sizeof(direccion);

    // Crear socket
    servidor_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (servidor_fd == -1) {
        perror("Error al crear socket");
        exit(EXIT_FAILURE);
    }

    // Configuración del servidor
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = INADDR_ANY;
    direccion.sin_port = htons(PUERTO);

    // Asociar socket al puerto
    if (bind(servidor_fd,
             (struct sockaddr *)&direccion,
             sizeof(direccion)) < 0) {

        perror("Error en bind");
        exit(EXIT_FAILURE);
    }

    // Escuchar conexiones
    if (listen(servidor_fd, 5) < 0) {
        perror("Error en listen");
        exit(EXIT_FAILURE);
    }

    printf("Servidor escuchando en puerto %d...\n", PUERTO);

    // Bucle infinito
    while (1) {

        printf("\nEsperando cliente...\n");

        // Aceptar conexión
        cliente_fd = accept(servidor_fd,
                            (struct sockaddr *)&direccion,
                            (socklen_t*)&addrlen);

        if (cliente_fd < 0) {
            perror("Error en accept");
            continue;
        }

        printf("Cliente conectado\n");

        int numero;
        int resultado;

        // Recibir número
        recv(cliente_fd, &numero, sizeof(numero), 0);

        printf("Número recibido: %d\n", numero);

        // Procesar
        resultado = siguientePrimo(numero);

        printf("Siguiente primo: %d\n", resultado);

        // Enviar resultado
        send(cliente_fd, &resultado, sizeof(resultado), 0);

        // Cerrar conexión con el cliente
        close(cliente_fd);

        printf("Cliente atendido y desconectado\n");
    }

    // Nunca llega acá normalmente
    close(servidor_fd);

    return 0;
}
