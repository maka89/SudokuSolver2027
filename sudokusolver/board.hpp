#pragma once


#include <algorithm>
#include <tuple>
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
#include <vector>
#include "bitmask.hpp"
#include <iostream>

class Board {

public:
    Board(){};
    Board(const Board &b0) {
        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                squares[i][j] = b0.squares[i][j];
                possible_values[i][j] = b0.possible_values[i][j];
            }
        }
        num_set = b0.num_set;
    }
    void setBoard(uint8_t board[9][9]);
    int setBoard(std::string filename);
    int setBoardString(std::string board);
    int setBoardSingleLine(std::string boardstr){
        initialize_pre();
        std::replace(boardstr.begin(),boardstr.end(),'.','0');
        //boardstr = std::regex_replace(boardstr, std::regex(R"([^0-9])"),"");
        if(boardstr.size() < 81)
            return 1;
        else{
            for (int i = 0; i< 9;i++){
                for(int j = 0;j<9;j++){
                    setSquare(i,j,(uint8_t)((int)(boardstr[i*9+j]-'0')),true,false);

                }
            }
        }
        initialize();
        return 0;

    }
    std::string printBoard();
    std::string printBoardOneLine();

    void fill_singles() {
        bool flag = false;
        while (!flag) {
            auto t = findSingle(); //Get the first cell with the lowest number of candidates
            uint8_t i = std::get<0>(t);
            uint8_t j = std::get<1>(t);
            bool multi = std::get<2>(t);
            if(i<10)
                setSquare(i,j,get_first_possible_value(i,j),true,!multi);
            else
                flag = true;
        }
    }
    std::vector<std::tuple<uint8_t, uint8_t>> getBestOptions() {
        uint8_t minvalue = (uint8_t)1000;

        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                if (getNumVals(i,j) < minvalue && squares[i][j] == 0)
                    minvalue = getNumVals(i,j);
            }
        }
        std::vector<std::tuple<uint8_t, uint8_t>> ret;

        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                if (getNumVals(i,j) == minvalue && squares[i][j] == 0)
                    ret.push_back(std::make_tuple(i, j));
            }
        }
        return ret;
    }

    std::tuple<uint8_t, uint8_t> getBestOption() {
        uint8_t minvalue = (uint8_t)1000;
        uint8_t nv;
        uint8_t last_i=10;
        uint8_t last_j=10;

        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                if(squares[i][j] == 0){
                    nv = getNumVals(i,j);
                    if (nv < minvalue){
                        minvalue = nv;
                        last_i=i;
                        last_j=j;

                    }
                }
            }
        }

        return std::make_tuple(last_i,last_j);
    }

    bool checkBoard() {
        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                if (possible_values[i][j].empty() && squares[i][j] == 0)
                    return false;
            }
        }
        return true;
    }
    bool checkDone() {
        return (num_set==81);
    }
    bool checkValid() {
        Bitmask9 tmp;
        for (uint8_t i = 0; i < 9; i++) {
            tmp.reset();
            for (uint8_t j = 0; j < 9; j++) {
                if(squares[i][j]>0){
                    if(tmp[squares[i][j]-1])
                        return false;
                    else
                        tmp.set(squares[i][j]-1);
                }
            }
        }

        for (uint8_t j = 0; j < 9; j++) {
            tmp.reset();
            for (uint8_t i = 0; i < 9; i++) {
                if(squares[i][j]>0){
                    if(tmp[squares[i][j]-1])
                        return false;
                    else
                        tmp.set(squares[i][j]-1);
                }
            }
        }

        for (uint8_t i = 0; i < 3; i++) {
            for (uint8_t j = 0; j < 3; j++) {
                tmp.reset();

                for (uint8_t ii = 0; ii < 3; ii++) {
                    for (uint8_t jj = 0; jj < 3; jj++) {
                        if(squares[i*3+ii][j*3+jj]>0){
                            if(tmp[squares[i*3+ii][j*3+jj]-1])
                                return false;
                            else
                                tmp.set(squares[i*3+ii][j*3+jj]-1);
                        }
                    }
                }

            }
        }



        return true;
    }

    Bitmask9 get_possible_values(uint8_t ii, uint8_t jj){
        return possible_values[ii][jj];
    }
    uint8_t get_first_possible_value(uint8_t ii, uint8_t jj){
        return possible_values[ii][jj].first()+1;
    }

    uint8_t getNumVals(uint8_t i, uint8_t j) { return (uint8_t)possible_values[i][j].count(); }


    void setSquare(const uint8_t &i, const uint8_t &j, const uint8_t &v,bool erase=true, bool run_strat=true){
        if(v<1 || v>9)
            return;

        if(squares[i][j]==0)
            num_set+=1;
        squares[i][j] = v;
        possible_values[i][j].reset();


        if(erase){

            for(uint8_t k=0;k<9;k++){
                erase_possible(i,k,v);
                erase_possible(k,j,v);
            }
            for(uint8_t k=0;k<3;k++){
                for(uint8_t l=0;l<3;l++){
                    uint8_t idxi = 3*(i/3)+k;
                    uint8_t idxj = 3*(j/3)+l;
                    erase_possible(idxi,idxj,v);
                }
            }
        }
        if(run_strat){
            hidden_single();
        }
        return;




    }
    uint8_t getSquare(const uint8_t &i, const uint8_t &j);
    std::vector<uint8_t> getBoard();
private:











    void and_not(uint8_t i, uint8_t j, const Bitmask9 &v){
        possible_values[i][j] = (possible_values[i][j]&(~v));
    }

    void reset_all_possible(){
        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                reset_possible(i,j);
            }
        }
    }
    void reset_possible(const uint8_t &i,const uint8_t &j){
        if(squares[i][j]==0)
            possible_values[i][j].set();
        else
            possible_values[i][j].reset();
    }
    void erase_possible(const uint8_t &i, const uint8_t &j){
        possible_values[i][j].reset();
    }
    void erase_possible(const uint8_t &i, const uint8_t &j,const uint8_t &v){
        possible_values[i][j].reset(v-1);
    }
    void add_possible(const uint8_t &i, const uint8_t &j, const uint8_t &v){
        possible_values[i][j].set(v-1);
    }



    void initialize(){
        hidden_single();
    }
    void initialize_pre(){
        for (uint8_t i = 0; i < 9; i++) {
                for (uint8_t j = 0; j < 9; j++) {
                    squares[i][j] = 0;
                    possible_values[i][j].set();
                }
            }
            num_set=0;
    }







    /*uint8_t Board::pv_count(uint8_t ii, uint8_t jj){
        return possible_values[ii][jj].count();
    }*/





    std::tuple<uint8_t,uint8_t,bool> findSingle(){
        uint8_t nv=0;
        uint8_t last_i=10;
        uint8_t last_j=10;
        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {
                if(possible_values[i][j].single()){
                    nv +=1;
                    last_i=i;
                    last_j=j;
                    if(nv>1)
                        return std::make_tuple(last_i,last_j,(nv>1));
                }

            }
        }

        return std::make_tuple(last_i,last_j,(nv>1));

    }




//private:
    uint8_t num_set;
    uint8_t squares[9][9];
    Bitmask9 possible_values[9][9];

    int setOneBox(uint8_t i, uint8_t j, Bitmask9 oneSet){
        int k=oneSet.first();
        if(k<0)
            return k;
        for (uint8_t ii = 0; ii< 3;ii++)
        {
            for(uint8_t jj=0;jj<3;jj++){
                if(possible_values[i*3+ii][j*3+jj][k]){
                    erase_possible(i*3+ii,j*3+jj);
                    add_possible(i*3+ii,j*3+jj,k+1);
                    return k;
                }
            }
        }
        return k;
    }
    int setOneRow(uint8_t i, Bitmask9 oneSet){
        int k=oneSet.first();
        if(k<0)
            return k;
        for(uint8_t j=0;j<9;j++){
            if(possible_values[i][j][k]){
                erase_possible(i,j);
                add_possible(i,j,k+1);
                return k;
            }
        }
        return k;
    }
    int setOneCol(uint8_t j, Bitmask9 oneSet){
        int k=oneSet.first();
        if(k<0)
            return k;
        for(uint8_t i=0;i<9;i++){
            if(possible_values[i][j][k]){
                erase_possible(i,j);
                add_possible(i,j,k+1);
                return k;
            }
        }
        return k;
    }

    void hidden_single_box(uint8_t i,uint8_t j){
        Bitmask9 oneSet,tmp;

        for (uint8_t ii = 0; ii< 3;ii++)
        {
            for(uint8_t jj=0;jj<3;jj++){
                tmp |= oneSet & possible_values[i*3+ii][j*3+jj];
                oneSet ^= possible_values[i*3+ii][j*3+jj];
            }
        }
        oneSet =  oneSet & (~tmp);
        if(oneSet.empty()){
            return;
        }
        else if(oneSet.single()){
            setOneBox(i,j,oneSet);
        }
        else{
            int k=setOneBox(i,j,oneSet);
            while(k >= 0){
                oneSet.reset(k);
                k=setOneBox(i,j,oneSet);
            }

        }

    }


    void hidden_single_row(uint8_t i){
        Bitmask9 oneSet,tmp;

        for (uint8_t j = 0; j< 9;j++)
        {
            tmp |= oneSet & possible_values[i][j];
            oneSet ^= possible_values[i][j];
        }
        oneSet =  oneSet & (~tmp);
        if(oneSet.empty()){
            return;
        }
        else if(oneSet.single()){
            setOneRow(i,oneSet);
        }
        else{

            int k=setOneRow(i,oneSet);
            while(k >= 0){
                oneSet.reset(k);
                k=setOneRow(i,oneSet);
            }

        }

    }


    void hidden_single_column(uint8_t j){
        Bitmask9 oneSet,tmp;

        for (uint8_t i = 0; i< 9;i++)
        {
            tmp |= oneSet & possible_values[i][j];
            oneSet ^= possible_values[i][j];
        }
        oneSet =  oneSet & (~tmp);
        if(oneSet.empty()){
            return;
        }
        else if(oneSet.single()){
            setOneCol(j,oneSet);
        }
        else{
            int k=setOneCol(j,oneSet);
            while(k >= 0){
                oneSet.reset(k);
                k=setOneCol(j,oneSet);
            }

        }

    }

    void hidden_single(){

        for(uint8_t i=0;i<3;i++){
            for(uint8_t j=0;j<3;j++)
                hidden_single_box(i,j);
        }

        for(uint8_t i=0;i<9;i++){
            hidden_single_row(i);
            hidden_single_column(i);
        }

    }
    void calc_candidates(){
        Bitmask9 rows[9];
        Bitmask9 cols[9];
        Bitmask9 boxes[3][3];

        for(int i=0;i<9;i++){
            for(int j=0;j<9;j++){
                if(squares[i][j]!=0){
                    rows[i].set(squares[i][j]-1);
                    cols[j].set(squares[i][j]-1);
                    boxes[i/3][j/3].set(squares[i][j]-1);
                }
            }
        }



        for (uint8_t i = 0; i < 9; i++) {
            for (uint8_t j = 0; j < 9; j++) {

                    if (squares[i][j] == 0){
                        reset_possible(i,j);

                        //Row scan
                        and_not(i,j,rows[i]);

                        //Col scan
                        and_not(i,j,cols[j]);

                        //Box scan
                        and_not(i,j,boxes[i/3][j/3]);
                    }

            }
        }
    }
};
