#include <iostream>
#include <string>
#include <vector>
#include <fstream>

int calcSquare( int distance, std::string input, int rowWidth, int numRows )
{
    int localCount =0;
    // start at 0,0, loop over all possible squares and test for a match.
    for(int startCol = 0; startCol < (rowWidth - distance); startCol++)
    {
        for(int startRow = 0; startRow < ( input.length() / numRows ) - distance; startRow++)
        {
            char array[4];
            array[0] = input[startRow +            startCol             * rowWidth];
            array[1] = input[startRow + distance + startCol             * rowWidth]; // +x
            array[2] = input[startRow +           (startCol + distance) * rowWidth ];// +y
            array[3] = input[startRow + distance +(startCol + distance) * rowWidth ];// +xy
            //std::cout << "["<< startRow<<","<<startCol<<"] size("<<distance<<") = \"" << array[0] << array[1] << array[2] << array[3] << "\"\n";
            if(( array[0] == '#' ) &&
               ( array[1] == '#' ) &&
               ( array[2] == '#' ) &&
               ( array[3] == '#' ) )
            {
                localCount++;
            }
        }
    }
    return localCount;
}

void calcSquares(std::string input, int rowWidth, int numRows)
{
    int total=0;
    for( int i=1; i<rowWidth;i++)
    {
        total += calcSquare( i, input, rowWidth, numRows);
    }
    std::cout << "Total squares is " << total << "\n";
}

int main()
{
    // I speak for the trees!

    // Part 1:  Given a grid of boolean on/off flags, figure out how many squares of trees exist.
    // .....
    // .#.#.
    // .....
    // .#.#.
    // .....
    // There's one square above.  Squares are only counted, not rectangles.
    // tests:
    std::string input;
    input = "......#.#.......#.#......";
    calcSquares( input, 5, 5 );
    input = "#.#.#.....#.#.#.....#.#.#";
    calcSquares(input, 5, 5);
    input = "#########################";
    calcSquares(input,5,5);

    // Process input and concatenate/etc:
    input.clear();
    int rows = 0;
    int columns = 0;
    std::ifstream inputFile;
    inputFile.open( "input.txt" );
    std::string line;
    while( std::getline(inputFile, line) )
    {
        columns = line.length();
        rows++;
        input += line;
    }
    inputFile.close();
    calcSquares(input, columns, rows);
    return 0;
}