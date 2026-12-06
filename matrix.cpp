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
//Defining the matrix
char matrix[rows][cols];
//Volatile being used to enforce read sink isnt forgotten by compiler
//Read sink is essentially run time totalizer and is declared globally to avoid over flow.
volatile char read_sink = 0;
//Function to measure runs times and computes the average
template <typename Func>
double measureAvgMs(Func&& fn) {
    //declare clock and starty clock
    using clock = std::chrono::steady_clock;
    auto start = clock::now();
    //loop run time to execute the program under set parameters
    for (int iter = 0; iter < runs; ++iter) {
        fn();
    }
    //stop clock
    auto end = clock::now();
    //compute the duration of time passed divided by runs, and return it. 
    std::chrono::duration<double, std::milli> total_ms = end - start;
    return total_ms.count() / runs;
}
//Function that writes a value into each row. 
void write_row(char val){
    //Using volatile to bypass the compiler trying to be smart. 
    //Volatile pointer to force every write enters memory.
    volatile char* base = &matrix[0][0];
    //Iterate through the outer loop
    for (int r = 0; r < rows; ++r){
        //Iterate through the inner loop
        for(int c = 0; c < cols; ++c){
            //Correct for the directional offset, use size_t to avoid integer overflow.
            base[static_cast<std::size_t>(r)* cols + c] = val;
        }
    }
}
//Function that writes a value into each column.
void write_col(char val){
    //Using volatile to bypass the compiler trying to be smart. 
    //Volatile pointer to force every write enters memory.
    volatile char* base = &matrix[0][0];
    //Iterate through the outer loop.
    for (int c = 0; c < cols; ++c){
        // Iterate through the inner loop.
        for(int r = 0; r < rows; ++r){
            //Correct for the directional offset, use size_t to avoid integer overflow.
            base[static_cast<std::size_t>(r) * cols + c] = val;
        }
    }
}
//Function that read a value in each row.
void readRow(){
    //Volatile to help avoid compiler optimization.
    volatile char* base = &matrix[0][0];
    //the local accumulator
    char local_acc = 0;
    //Iterate the outer loop.
    for(int r = 0; r <rows; ++r){
        //Iterate the outer loop.
        for (int c = 0; c < cols; ++c){
            //read the byte from memory and input it into the local accumulator. 
            local_acc ^= base[static_cast<std::size_t>(r) * cols + c];

        }
    }
    //input local accumulator into the global read sink.
    read_sink = local_acc;
}
//Function That reads a value in each col
void readCol(){
    //Volatile to avoid compiler optimization.
    volatile char* base = &matrix[0][0];
    //the local accumulator.
    char local_acc = 0;
    //Iterate through the outer row.
    for(int c = 0; c < cols; ++c){
        //Iterate through the inner row.
        for(int r = 0; r < rows; ++r){
            //Read the byte from memory and input it into the local accumulator.
            local_acc ^= base[static_cast<std::size_t>(r) * cols + c];
        }
    }
    //input local accumulator into the global read sink.
    read_sink = local_acc;
}
int main(){
    //Define each average by calling the row or column wise order
    double avgWriteRow = measureAvgMs([]() {write_row('a');});
    double avgWriteCol = measureAvgMs([]() {write_col('b');});
    double avgReadRow = measureAvgMs([]() {readRow(); });
    double avgReadCol = measureAvgMs([]() {readCol(); });
    //Set floating point to 3
    //output.
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Average execution time over " << runs << " Runs:\n";
    std::cout << "1. Write Row " << avgWriteRow << "ms\n";
    std::cout << "2. Write Col " << avgWriteCol << "ms\n";
    std::cout << "3. Read Row " << avgReadRow << "ms\n";
    std::cout << "4. Read Col " << avgReadCol << "ms\n";
    //and its over
    return 0;

}