#include <zmq.h>
#include <iostream>
#include <cstring>

int main() {
    // Create ZMQ context
    void* context = zmq_ctx_new();

    // Create REP (reply) socket
    void* responder = zmq_socket(context, ZMQ_REP);
    int rc = zmq_bind(responder, "tcp://*:5555");
    if (rc != 0) {
        std::cerr << "Failed to bind: " << zmq_strerror(zmq_errno()) << std::endl;
        return 1;
    }

    std::cout << "Ping server listening on tcp://*:5555" << std::endl;

    char buffer[256];
    while (true) {
        // Receive request
        int size = zmq_recv(responder, buffer, sizeof(buffer) - 1, 0);
        if (size == -1) {
            std::cerr << "Error receiving: " << zmq_strerror(zmq_errno()) << std::endl;
            break;
        }

        buffer[size] = '\0';

        // Send reply immediately
        zmq_send(responder, buffer, size, 0);
    }

    zmq_close(responder);
    zmq_ctx_destroy(context);

    return 0;
}

