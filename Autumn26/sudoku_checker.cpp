#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <fstream>






int twod_to_oned(int row, int col, int rowlen) { //coverts row and column into vector's index
    return row*rowlen + col;
}

int mfind(int n, const std::vector<int>& v) { //finds the position of a number in a vector (as index)
    int length = v.size();

    for (int i = 0; i < length; i++) { //checks whether number is present in order
        if(v[i] == n) {
            return i; //returning the index of the number
        }
    }

    return -1; //return -1 if n is not present

}

bool check_sequence(const std::vector<int>& v) {
    int length = v.size();

    for(int n = 1; n <= length; n++) { //n starts from 1 because the rule is to contain every number from 1 to n
        if(mfind(n, v) == -1) {
            return false;
        }
    }
    return true;
}

void get_row(int r, const std::vector<int>& in, std::vector<int>& out) { //storing rows of the sudoku into vectors
    int side = std::sqrt(in.size());

    out.clear(); //starting from empty out vector

    for (int col = 0; col < side; col++) {
        out.push_back(in[twod_to_oned(r, col, side)]);
    }

}

void get_col(int c, const std::vector<int>& in, std::vector<int>& out) {
    int side = std::sqrt(in.size());

    out.clear(); 

    for (int row = 0; row < side; row++) {
        out.push_back(in[twod_to_oned(row, c, side)]);

    }

}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out) { //converting sub squares into vectors
    int side = std::sqrt(in.size());
    int subsq_side = std::sqrt(side);

    int first_row = (subs/subsq_side) * subsq_side; //row where the sub square starts, the top left element
    int first_column = (subs%subsq_side) * subsq_side; //column where the sub square starts, 

    out.clear(); //the output vector must be cleared. 

    for (int row = first_row; row < first_row + subsq_side; row++) {
        for(int column = first_column; column < first_column + subsq_side; column++) {
            out.push_back(in[twod_to_oned(row, column, side)]);
        }
    }
}

bool valid_sudoku(const std::vector<int>& g) {
    int side = std::sqrt(g.size());
    std::vector<int> seq;

    for(int i = 0; i < side; i++) {
        seq.clear();

        get_row(i, g, seq);

        if(!check_sequence(seq)) {
            return false;
        }
    }

    for (int i = 0; i < side; i++) {
        seq.clear();
        get_col(i, g, seq);

        if(!check_sequence(seq)) {
            return false;
        }
    }

    for (int i = 0; i < side; i++) {
        seq.clear();
        get_subsq(i, g, seq);

        if(!check_sequence(seq)) {
            return false;
        }
    }

    return true;
}


int main(int argc, char* argv[]) {
    if(argc != 2) {
        std::cout << "one argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s; //creating empty vector s to store the file
    std::ifstream infile;
    
    infile.open(argv[1]); //opening the file typed in the terminal

    if(!infile.is_open()) {
        std::cout << "error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp; //to store the numbers inside the file

    while(infile >> tmp) {
        s.push_back(tmp);
    }

    int side = std::sqrt(s.size());

    for (int i = 0; i < side; i++) { //printing vector into square grid
        for (int j = 0; j < side; j++) {
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }

    bool valid = valid_sudoku(s);

    if (valid) {
        std::cout << "valid" << std::endl;

    }

    else {
        std::cout << "not valid" << std::endl;
    }

}