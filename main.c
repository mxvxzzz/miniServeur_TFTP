#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <stdint.h>

#define BUFFER_SIZE 516

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in serverAddr, clientAddr;
    int clientAddrLen;
    uint8_t buffer[BUFFER_SIZE];
    int recvLen;
    uint8_t ackPacket[4] = {0x00, 0x04, 0x00, 0x00}; // ACK pour bloc 0

    // Initialiser Winsock
    if (WSAStartup(MAKEWORD(2,0), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }

    // creer socket UDP
    if ((sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP)) == INVALID_SOCKET) {
        printf("socket() failed.\n");
        WSACleanup();
        return 1;
    }

    // configurer adresse serveur
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddr.sin_port = htons(7); // Serveur sur port 7 (classique TFTP)

    // associer socket
    if (bind(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("bind() failed.\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    printf("Serveur en ecoute sur UDP port 7...\n");

    // Attendre un message
    clientAddrLen = sizeof(clientAddr);
    recvLen = recvfrom(sock, (char *)buffer, BUFFER_SIZE, 0,
                       (struct sockaddr *)&clientAddr, &clientAddrLen);

    if (recvLen > 0) {
        printf("Requete recu de %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));
        printf("Taille du message : %d octets\n", recvLen);

        // Afficher les octets recu
        for (int i = 0; i < recvLen; i++) {
            printf("%02X ", buffer[i]);
        }
        printf("\n");

        // Envoyer ACK pour bloc 0
        sendto(sock, (char *)ackPacket, 4, 0,
               (struct sockaddr *)&clientAddr, clientAddrLen);

        printf("ACK envoye au client.\n");
    } else {
        printf("Erreur lors de la reception.\n");
    }

    // nettoyage
    closesocket(sock);
    WSACleanup();

    return 0;
}
