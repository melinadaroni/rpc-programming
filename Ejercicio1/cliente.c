#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PUERTO 5000

int main() {
    int sock;
    struct sockaddr_in servidor;

    // Crear socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        perror("Error al crear socket");
        exit(EXIT_FAILURE);
    }

    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(PUERTO);

    // IP del servidor
    inet_pton(AF_INET, "127.0.0.1", &servidor.sin_addr);

    // Conectar al servidor
    if (connect(sock, (struct sockaddr *)&servidor, sizeof(servidor)) < 0) {
        perror("Error en connect");
        exit(EXIT_FAILURE);
    }

    int numero;
    int resultado;

    printf("Ingrese un número: ");
    scanf("%d", &numero);

    // Enviar número
    send(sock, &numero, sizeof(numero), 0);

    // Recibir resultado
    recv(sock, &resultado, sizeof(resultado), 0);

    printf("El siguiente primo es: %d\n", resultado);

    close(sock);

    return 0;
}
