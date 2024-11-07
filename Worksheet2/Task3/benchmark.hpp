#include <chrono>
#include <iostream>
#include <string>

class Benchmark {
public:
    // Variadic template to benchmark any function with any number of arguments
    template <typename Func, typename... Args>
    static double benchmark(Func&& func, Args&&... args) {
        using namespace std::chrono;

        // Capture start time
        auto start = high_resolution_clock::now();

        // Execute the function with the provided arguments
        std::forward<Func>(func)(std::forward<Args>(args)...);

        // Capture end time
        auto end = high_resolution_clock::now();

        // Calculate duration in nanoseconds
        auto duration = duration_cast<nanoseconds>(end - start).count();
        return static_cast<double>(duration);  // Return duration in nanoseconds
    }

    // Utility function to print benchmark results
    template <typename Func, typename... Args>
    static void printBenchmark(const std::string& description, Func&& func, Args&&... args) {
        double duration = benchmark(std::forward<Func>(func), std::forward<Args>(args)...);
        std::cout << description << " took " << duration << " ns.\n";
    }
};