#include <iostream>
#include <vector>
#include <string>
//row_check checks all the rows and returns the row it was found on if found (rindex),
//and -1 if not found
//rindex is row index
//cindex is column index
void row_check(const std::string& word,const std::vector<std::string>& compare
    ,int&rindex, int& cindex)
{
    //the word we are looking for can only be a certain size so we dont check any further
    //when we have reached the last possible word
    int condition=compare[0].size()-word.size()+1;
    //checking if the word is too big
    if (condition<1)
    {
        rindex=-1;
        return;
    }
    //checking every row
    for (int r=0;r<compare.size();r++)
    {
        //checking each possible word in the row
        for (int c=0;c<condition;c++)
        {
            //comparing substring (possible word) with word
            if (compare[r].substr(c,word.size())==word)
            {
                rindex=r;
                cindex=c;
                return;
            }
        }
    }
    rindex=-1;
}
//get_column takes in input the grid, and the column index and
//outputs a string of the column
void get_column(const std::vector<std::string>& grid,int cindex, std::string& outstring)
{
    for (int i=0;i<grid.size();i++)
    {
        outstring.push_back(grid[i][cindex]);
    }
}
//column_check checks every column for the word
//rindex and cindex mean the same thing as in row_check
void column_check(const std::string&word,const std::vector<std::string>&compare
    ,int& rindex, int& cindex)
{
    //again, we don't need to check for words towards the end of the column
    int condition=compare.size()-word.size()+1;
    //checking if the word is too big
    if (condition<1)
    {
        rindex=-1;
        return;
    }
    //checking each column
    std::string columnstr;
    for (int c=0;c<compare[0].size();c++)
    {
        get_column(compare,c, columnstr);
        //checking each possible word in the column
        for (int r=0; r<condition;r++)
        {
            //comparing word with every possible place it can be on the column
            if (columnstr.substr(r,word.size())==word)
            {
                cindex=c;
                rindex=r;
                return;
            }
        }
        columnstr.clear();
    }
    rindex=-1;
}


void find_words(
const std::vector<std::string>& grid,
const std::vector<std::string>& words,
std::vector<std::string>& solution,
std::vector<std::string>& not_found
)
{
    //generating the initial solution
    //generating the row
    std::string temp;
    for (int i=0;i<grid[0].size();i++)
    {
        temp.push_back('#');
    }
    //generating the grid
    for (int i=0;i<grid.size();i++)
    {
        solution.push_back(temp);
    }
    //checking each word
    //rowindex is the row index, colindex is the column index
    int rowindex,colindex;
    for (int i=0;i<words.size();i++)
    {
        //checking the rows
        row_check(words[i],grid,rowindex,colindex);
        if (rowindex!=-1)
        {
            for (int j=0;j<words[i].size();j++)
            {
                solution[rowindex][colindex+j]=words[i][j];
            }
        }
        //if the word is found in the rows, it is not in the columns
        else
        {
            //checking the columns
            column_check(words[i],grid,rowindex,colindex);
            if (rowindex!=-1)
            {
                for (int k=0;k<words[i].size();k++)
                {
                    solution[rowindex+k][colindex]=words[i][k];
                }
            }
            else
            {
                not_found.push_back(words[i]);
            }
        }

    }

}

int main(){

    //test case #1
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
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
    //test case #2
    grid = {
        "zapplexyzwxbotyz"
    };

    words = {"bot", "apple"};
    solution.clear();
    not_found.clear();
    find_words(grid, words, solution, not_found);

    expected_solution = {
        "#apple#####bot##"
    };
    expected_not_found.clear();
    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
    //test case #3
    grid = {
        "jdsfshdaksl",
        "dsafljkadsl",
        "adsfjkjkald",
        "aksdfjljkad"
    };

    words = {"specific","veryspecific"};
    solution.clear();
    not_found.clear();
    find_words(grid, words, solution, not_found);

    expected_solution={"###########",
        "###########","###########","###########"};
    expected_not_found = {"specific","veryspecific" };
    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
    //test case #4
    grid = {
        "jdsfshdaksl",
        "dsafljkadsl",
        "adsfjkjkald",
        "aksdfjljkad"
    };

    words = {"specific","veryspecific"};
    solution.clear();
    not_found.clear();
    find_words(grid, words, solution, not_found);

    expected_solution={"###########",
        "###########","###########","###########"};
    expected_not_found = {"specific","veryspecific" };
    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
    //test case #5
    grid = {
        "p",
        "e",
        "a",
        "n",
        "u",
        "t",
        "s"
    };

    words = {"specific","peanuts"};
    solution.clear();
    not_found.clear();
    find_words(grid, words, solution, not_found);

    expected_solution={
        "p",
        "e",
        "a",
        "n",
        "u",
        "t",
        "s"
    };
    expected_not_found = {"specific"};
    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}
