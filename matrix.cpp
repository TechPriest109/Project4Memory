//Heap is possible
// Global Data Section is possible 
//Needs to be 20480 Rows
//Manual Page G++
//Optimization options -o 
//read values need to be used, and at the end a meaningless ouput.
//experiement with the read and write operations.
//Windows vs Linux study at home vs on the ssh server.
//Using A LRU strategy format record the number of page faults.
#include <chrono>
#include <iomanip>
#include <iostream>
//Global Variables.
constexpr int rows = 20480;
constexpr int cols = 4096;
constexpr int runs = 10;

char matrix[rows][cols];

volatile char read_sink = 0;

template <typename Func>

double measureAvgMs(Func&& fn) {
    using clock = std::chrono::steady_clock;
    auto start = clock::now();
    for (int iter = 0; iter < runs; ++iter) {
        fn();
    }
    auto end = clock::now();
    std::chrono::duration<double, std::milli> total_ms = end - start;
    return total_ms.count() / runs;
}

void write_row(char val){
    volatile char* base = &matrix[0][0];
    for (int r = 0; r < rows; ++r){
        for(int c = 0; c < cols; ++c){
            base[static_cast<std::size_t>(r)* cols + c] = val;
        }
    }
}

void write_col(char val){
    volatile char* base = &matrix[0][0];
    for (int c = 0; c < cols; ++c){
        for(int r = 0; r < rows; ++r){
            base[static_cast<std::size_t>(r) * cols + c] = val;
        }
    }
}

void readRow(){
    volatile char* base = &matrix[0][0];
    char local_acc = 0;
    for(int r = 0; r <rows; ++r){
        for (int c = 0; c < cols; ++c){
            local_acc ^= base[static_cast<std::size_t>(r) * cols + c];

        }
    }
    read_sink = local_acc;
}

void readCol(){
    volatile char* base = &matrix[0][0];
    char local_acc = 0;
    for(int c = 0; c < cols; ++c){
        for(int r = 0; r < rows; ++r){
            local_acc ^= base[static_cast<std::size_t>(r) * cols + c];
        }
    }
    read_sink = local_acc;
}
int main(){
    double avgWriteRow = measureAvgMs([]() {write_row('a');});
    double avgWriteCol = measureAvgMs([]() {write_col('b');});
    double avgReadRow = measureAvgMs([]() {readRow(); });
    double avgReadCol = measureAvgMs([]() {readCol(); });

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Average execution time over " << runs << " Runs:\n";
    std::cout << "1. Write Row" << avgWriteRow << "ms\n";
    std::cout << "2. Write Col" << avgWriteCol << "ms\n";
    std::cout << "3. Read Row" << avgReadRow << "ms\n";
    std::cout << "4. Read Col" << avgReadCol << "ms\n";

    return 0;

}