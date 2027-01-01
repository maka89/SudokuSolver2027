#include "board.hpp"

std::string Board::printBoard() {
        std::stringstream ss;
        for (uint8_t i = 0; i < 3; i++) {
            ss << (unsigned)squares[i][0] << " " << (unsigned)squares[i][1] << " " << (unsigned)squares[i][2] << "\t";
            ss << (unsigned)squares[i][3] << " " << (unsigned)squares[i][4] << " " << (unsigned)squares[i][5] << "\t";
            ss << (unsigned)squares[i][6] << " " << (unsigned)squares[i][7] << " " << (unsigned)squares[i][8] << std::endl;
        }

        ss << std::endl;
        for (uint8_t i = 3; i < 6; i++) {
            ss << (unsigned)squares[i][0] << " " << (unsigned)squares[i][1] << " " << (unsigned)squares[i][2] << "\t";
            ss << (unsigned)squares[i][3] << " " << (unsigned)squares[i][4] << " " << (unsigned)squares[i][5] << "\t";
            ss << (unsigned)squares[i][6] << " " << (unsigned)squares[i][7] << " " << (unsigned)squares[i][8] << std::endl;
        }

        ss << std::endl;
        for (uint8_t i = 6; i < 9; i++) {
            ss << (unsigned)squares[i][0] << " " << (unsigned)squares[i][1] << " " << (unsigned)squares[i][2] << "\t";
            ss << (unsigned)squares[i][3] << " " << (unsigned)squares[i][4] << " " << (unsigned)squares[i][5] << "\t";
            ss << (unsigned)squares[i][6] << " " << (unsigned)squares[i][7] << " " << (unsigned)squares[i][8] << std::endl;
        }
        return ss.str();

    }

std::string Board::printBoardOneLine(){
    std::stringstream ss;
    for (uint8_t i = 0; i<9;i++){
        for(uint8_t j = 0; j < 9; j++)
            ss << (unsigned)squares[i][j];
    }
    return ss.str();

}
int Board::setBoardString(std::string board) {
    std::stringstream ss(board);
    std::string line;

    std::string single_liner;

    while (getline(ss, line)) {
        std::replace(line.begin(),line.end(),'.','0'); // Accept . as empty square
        line = std::regex_replace(line, std::regex(R"([^0-9])"),"");
        if (line.size() == 9)
            single_liner += line;
    }
    return setBoardSingleLine(single_liner);
}
uint8_t Board::getSquare(const uint8_t &i, const uint8_t &j){return squares[i][j];}
std::vector<uint8_t> Board::getBoard(){
    std::vector<uint8_t> v;
    for(uint8_t i=0;i<9;i++){
        for(uint8_t j=0;j<9;j++){
            v.push_back(squares[i][j]);
        }
    }
    return v;
}
void Board::setBoard(uint8_t board[9][9]) {
    initialize_pre();
    for (uint8_t i = 0; i < 9; i++) {
        for (uint8_t j = 0; j < 9; j++) {
            setSquare(i,j,board[i][j],true,false);
        }
    }
    initialize();
}

int Board::setBoard(std::string filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        std::stringstream strStream;
        strStream << file.rdbuf();
        return setBoardString(strStream.str());
    }
    else {
        return 2;
    }
}
