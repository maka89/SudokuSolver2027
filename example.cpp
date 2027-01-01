#include "sudokusolver/solver.hpp"
#include <fstream>
#include <string>
void ex() {

    uint8_t input_board[9][9] =
    {
    { 7, 0, 0, 0, 9, 0, 0, 8, 0 },
    { 0, 3, 0, 0, 6, 0, 0, 0, 4 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },

    { 2, 0, 0, 0, 0, 0, 0, 0, 5 },
    { 8, 0, 0, 0, 2, 6, 4, 0, 0 },
    { 6, 0, 0, 0, 7, 0, 0, 0, 3 },

    { 0, 1, 0, 0, 4, 0, 0, 0, 9 },
    { 0, 0, 0, 2, 0, 5, 0, 0, 0 },
    { 0, 7, 0, 9, 0, 0, 5, 0, 0 }
    };

    Board b;
    b.setBoard(input_board);
    std::cout << b.checkValid() << std::endl;
    auto t = solve(b);
    std::cout << StringSolution(t) << std::endl;

}

void ex2() {

    Board b;
    b.setBoard("example_board.txt");

    auto t = solve(b);

    std::cout << StringSolution(t) << std::endl;

}


void read_multi(){
    // Create an input file stream object named 'file' and
    // open the file "GFG.txt".
    std::ifstream file("data/puzzles5_forum_hardest_1905_11+");
 // puzzles3_magictour_top1465
 //puzzles2_17_clue
 // puzzles5_forum_hardest_1905_11+
    // String to store each line of the file.
    std::string line;
    if (file.is_open()) {
        // Read each line from the file and store it in the
        // 'line' variable.
        auto start = std::chrono::system_clock::now();
        int n = 0;

        while(getline(file,line)){
            Board b;
            b.setBoardSingleLine(line);

            auto t = solve(b);

            Board solution = std::get<0>(t);
            auto code = std::get<1>(t);
            //std::cout << line << std::endl;

            //std::cout << solution.printBoardOneLine() << ", " << code <<", " <<  n <<  std::endl;

            if(n%100==0)
                std::cout << n << std::endl;
            n++;

        }

        // Close the file stream once all lines have been
        // read.
        auto end = std::chrono::system_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << elapsed.count()/1000000.0 << '\n';
        file.close();
    }
    else {
        // Print an error message to the standard error
        // stream if the file cannot be opened.
        std::cerr << "Unable to open file!" << std::endl;
    }


}

int main()
{

    //ex();
    //ex2();


    read_multi();




}
