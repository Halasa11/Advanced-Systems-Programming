#include <chrono>
#include <iostream>
#include <string>

class Benchmark {
public:
    // Variadic template to benchmark any function with any number of arguments
    template <typename Func, typename... Args>
    static double benchmark(Func&& func, Args&&... args) { // Function returns `benchmark` as double where it takes in any function and any amount of arguments
        using namespace std::chrono;

        // Capture start time
        auto start = high_resolution_clock::now(); // Save the time now in variable `start`

        // Execute the function with the provided arguments using perfect forwarding
        std::forward<Func>(func)(std::forward<Args>(args)...);

        // Capture end time
        auto end = high_resolution_clock::now(); // save the time now in variable `end`

        // Calculate duration in nanoseconds
        auto duration = duration_cast<nanoseconds>(end - start).count(); // Subtract the start from the end to get the duration in nano seconds and saved in variable `duration`
        return static_cast<double>(duration);  // Return duration as double to get the number in decimal points
    }

    // Utility function to print benchmark results
    template <typename Func, typename... Args>
    static void printBenchmark(const std::string& description, Func&& func, Args&&... args) {
        double duration = benchmark(std::forward<Func>(func), std::forward<Args>(args)...);
        std::cout << description << " took " << duration << " ns.\n";
    }
};