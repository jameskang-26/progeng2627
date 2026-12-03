#include <iostream>
#include <string>
#include <vector>



bool matches_at(const std::string& line, const std::string& word, int start){
    int word_length = word.size();

  
    for(int i = 0; i < word_length; i++){
        if(line[start + i] != word[i]){
            
            return false;
        }
    }

   
    return true;
}



int find_in_line(const std::string& line, const std::string& word){
    int line_length = line.size();
    int word_length = word.size();

    
    for(int start = 0; start + word_length <= line_length; start++){
        if(matches_at(line, word, start)){
            return start;
        }
    }

    
    return -1;
}



std::string get_column(const std::vector<std::string>& grid, int col){
    int number_of_rows = grid.size();
    std::string column;

    
    for(int row = 0; row < number_of_rows; row++){
        column.push_back(grid[row][col]);
    }

    return column;
}



bool find_horizontally(
    const std::vector<std::string>& grid,
    const std::string& word,
    std::vector<std::string>& solution
){
    int number_of_rows = grid.size();
    int word_length = word.size();
    bool found = false;

    for(int row = 0; row < number_of_rows; row++){
        int start = find_in_line(grid[row], word);

        if(start != -1){
           
            for(int i = 0; i < word_length; i++){
                solution[row][start + i] = word[i];
            }
            found = true;
        }
    }

    return found;
}



bool find_vertically(
    const std::vector<std::string>& grid,
    const std::string& word,
    std::vector<std::string>& solution
){
    
    int number_of_columns = 0;
    if(!grid.empty()){
        number_of_columns = grid[0].size();
    }

    int word_length = word.size();
    bool found = false;

    for(int col = 0; col < number_of_columns; col++){
        int start = find_in_line(get_column(grid, col), word);

        if(start != -1){
            
            for(int i = 0; i < word_length; i++){
                solution[start + i][col] = word[i];
            }
            found = true;
        }
    }

    return found;
}


void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    int number_of_rows = grid.size();
    int number_of_words = words.size();

   
    solution = grid;
    for(int row = 0; row < number_of_rows; row++){
        int row_length = solution[row].size();
        for(int col = 0; col < row_length; col++){
            solution[row][col] = '#';
        }
    }

   
    not_found.clear();

    
    for(int i = 0; i < number_of_words; i++){
        bool found_in_a_row = find_horizontally(grid, words[i], solution);
        bool found_in_a_column = find_vertically(grid, words[i], solution);

        if(!found_in_a_row && !found_in_a_column){
            not_found.push_back(words[i]);
        }
    }
}


void print_lines(const std::vector<std::string>& lines){
    int number_of_lines = lines.size();

    for(int i = 0; i < number_of_lines; i++){
        std::cout << lines[i] << std::endl;
    }
}



void run_test(
    const std::string& test_name,
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    const std::vector<std::string>& expected_solution,
    const std::vector<std::string>& expected_not_found
){
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed: " << test_name << std::endl;
    }
    else{
        std::cout << "test failed: " << test_name << std::endl;
    }
}

int main(){

    

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};

    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    print_lines(solution);

    std::cout << "not found:" << std::endl;
    print_lines(not_found);

    // more test cases

    std::cout << std::endl << "more tests:" << std::endl;

    run_test("two words in the same row (second example on the coursework page)",
             {"zapplexyzwxbotyz"},
             {"bot", "apple"},
             {"#apple#####bot##"},
             {});

    run_test("word going down the last column and ending in the bottom row",
             {"abc", "dex", "fgy", "hiz"},
             {"xyz"},
             {"###", "##x", "##y", "##z"},
             {});

    run_test("two words crossing at a shared letter",
             {"catx", "axxx", "rxxx"},
             {"cat", "car"},
             {"cat#", "a###", "r###"},
             {});

    run_test("words that fill a whole row and a whole column",
             {"tree", "oxxx", "pxxx"},
             {"tree", "top"},
             {"tree", "o###", "p###"},
             {});

    run_test("words are not read right to left or bottom to top",
             {"elppa", "xxxxx"},
             {"apple"},
             {"#####", "#####"},
             {"apple"});

    run_test("a word longer than the grid is not found",
             {"ab", "cd"},
             {"abc"},
             {"##", "##"},
             {"abc"});

    run_test("the search starts again after a partial match",
             {"aaab"},
             {"aab"},
             {"#aab"},
             {});

    run_test("a grid with only one column",
             {"c", "a", "t", "s"},
             {"cat", "at"},
             {"c", "a", "t", "#"},
             {});

    run_test("words not found keep their original order",
             {"dog", "xxx"},
             {"zebra", "dog", "ant", "cow"},
             {"dog", "###"},
             {"zebra", "ant", "cow"});

    run_test("no word found at all",
             {"abc", "def"},
             {"xyz", "fed"},
             {"###", "###"},
             {"xyz", "fed"});

}