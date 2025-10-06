#include <zmq.h>
#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstring>

int main() {
    // Create ZMQ context
    void* context = zmq_ctx_new();

    // Create REQ (request) socket
    void* requester = zmq_socket(context, ZMQ_REQ);
    int rc = zmq_connect(requester, "tcp://localhost:5555");
    if (rc != 0) {
        std::cerr << "Failed to connect: " << zmq_strerror(zmq_errno()) << std::endl;
        return 1;
    }

    std::cout << "Connected to ping server at tcp://localhost:5555" << std::endl;
    std::cout << "Running 100 ping tests..." << std::endl;

    const int NUM_PINGS = 100;
    std::vector<double> ping_times;
    ping_times.reserve(NUM_PINGS);

    const char* message = "ping";
    char buffer[256];

    for (int i = 0; i < NUM_PINGS; ++i) {
        // Get timestamp before sending
        auto start = std::chrono::high_resolution_clock::now();

        // Send ping message
        zmq_send(requester, message, strlen(message), 0);

        // Receive response
        int size = zmq_recv(requester, buffer, sizeof(buffer) - 1, 0);
        if (size == -1) {
            std::cerr << "Error receiving: " << zmq_strerror(zmq_errno()) << std::endl;
            break;
        }

        // Get timestamp after receiving
        auto end = std::chrono::high_resolution_clock::now();

        // Calculate ping time in microseconds
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        ping_times.push_back(duration.count());
    }

    // Close connection
    zmq_close(requester);
    zmq_ctx_destroy(context);

    // Sort ping times for percentile calculations
    std::sort(ping_times.begin(), ping_times.end());

    // Calculate statistics
    double min_time = ping_times.front();
    double max_time = ping_times.back();
    double median = ping_times[ping_times.size() / 2];
    double p90 = ping_times[static_cast<size_t>(ping_times.size() * 0.90)];
    double p95 = ping_times[static_cast<size_t>(ping_times.size() * 0.95)];

    // Calculate average
    double sum = 0;
    for (double time : ping_times) {
        sum += time;
    }
    double avg = sum / ping_times.size();

    // Display results
    std::cout << "\n=== Ping Statistics (in microseconds) ===" << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Min:            " << min_time << " μs" << std::endl;
    std::cout << "Max:            " << max_time << " μs" << std::endl;
    std::cout << "Average:        " << avg << " μs" << std::endl;
    std::cout << "Median:         " << median << " μs" << std::endl;
    std::cout << "90th percentile: " << p90 << " μs" << std::endl;
    std::cout << "95th percentile: " << p95 << " μs" << std::endl;

    return 0;
}

