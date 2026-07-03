#include "socketutil.h"


typedef struct AcceptedSocket {
    int acceptedSocktFD;
    struct sockaddr_in adress;
    int error;
    bool acceptedSuccefully;
} AcceptedSocket;

AcceptedSocket* acceptIncomingConnection(int socketServer) {
    struct sockaddr_in clientAdress;
    socklen_t clientAdressSize = sizeof(struct sockaddr_in);

    int ClientSocketFD = accept(socketServer, (struct sockaddr*)&clientAdress, &clientAdressSize);

    AcceptedSocket *acceptedsocket = malloc(sizeof(AcceptedSocket));
    if (acceptedsocket == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    acceptedsocket->adress = clientAdress;
    acceptedsocket->acceptedSocktFD = ClientSocketFD;
    acceptedsocket->acceptedSuccefully = ClientSocketFD >= 0;

    if (!acceptedsocket->acceptedSuccefully)
        acceptedsocket->error = errno;

    return acceptedsocket;
}

// pthread khasha function b signature: void* (*)(void*)
void* receiveAndPrintIncomingData(void *arg) {
    int SockFd = *(int*)arg;
    free(arg);   // kna 3malna malloc lih bach n3ddiwh b sécurité l thread

    char recevied[1024];

    while (1) {
        ssize_t amountRecevied = recv(SockFd, recevied, sizeof(recevied) - 1, 0);

        if (amountRecevied > 0) {
            recevied[amountRecevied] = 0;
            printf("%s\n", recevied);
        } else if (amountRecevied == 0) {
            printf("Client disconnected.\n");
            break;
        } else {
            perror("recv failed");
            break;
        }
    }
    close(SockFd);
    return NULL;
}

void* receiveAndPrintIncomingDataOnSeparateSocket(void *arg) {
    AcceptedSocket *pSocket = (AcceptedSocket*)arg;

    int *sockFdCopy = malloc(sizeof(int));
    *sockFdCopy = pSocket->acceptedSocktFD;

    pthread_t id;
    pthread_create(&id, NULL, receiveAndPrintIncomingData, sockFdCopy);
    pthread_detach(id);   // ma khassnash n-joiniwh, ntsanaw ykml wa7du

    free(pSocket);
    return NULL;
}

void* acceptNewConnectionAndListenAndreveviedAndPrintItsData(void *arg) {
    int socketServer = *(int*)arg;
    free(arg);

    while (1) {
        AcceptedSocket *clientSocket = acceptIncomingConnection(socketServer);

        if (!clientSocket->acceptedSuccefully) {
            printf("Accept failed, error: %d\n", clientSocket->error);
            free(clientSocket);
            continue;
        }

        pthread_t id;
        pthread_create(&id, NULL, receiveAndPrintIncomingDataOnSeparateSocket, clientSocket);
        pthread_detach(id);
    }
    return NULL;
}



void StartAcceptincomingConnections(int socketServer) {
    pthread_t id;
    int *socketServerCopy = malloc(sizeof(int));
    *socketServerCopy = socketServer;

    pthread_create(&id, NULL, acceptNewConnectionAndListenAndreveviedAndPrintItsData, socketServerCopy);
    pthread_join(id, NULL);   // bla hadi, main() ghadi ykhrj w y-shutdown l-server f lwe9t
}

int main() {
    int socketServer = CreateTcpIpv4Socket();
    struct sockaddr_in *serverAdress = CreateIpv4Adress("", 8080);

    int result = bind(socketServer, (struct sockaddr*)serverAdress, sizeof(*serverAdress));
    if (result == 0)
        printf("socket was bound successfully\n");
    fflush(stdout);

    int listenResult = listen(socketServer, 10);
    if (listenResult != 0) {
        perror("listen failed");
        return 1;
    }
    fflush(stdout);

    StartAcceptincomingConnections(socketServer);

    shutdown(socketServer, SHUT_RDWR);
    return 0;
}