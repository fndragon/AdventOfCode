#include <iostream>
#include <string>
#include <fstream>

//The robot has a program (your puzzle input) which tells it which color of waypoint to go to next.
//The robot always goes to the very next waypoint of the indicated color. So, if the robot were at
//a red waypoint, an instruction of o would cause it to travel a distance of 1 (to the waypoint
// directly in front of it), while an instruction of r would cause it to travel a distance
// of 6 before it found the next red waypoint.

// Can be optimized if necessary:
int getDistanceFrom( char begin, char end )
{
    char array[] = { 'r','o','y','g','b','v' };
    int beginLoc = -1;
    int endLoc = -1;
    for( int i=0;i<6;i++)
    {
        if( begin == array[i] )
        {
            beginLoc = i;
            break;
        }
    }
    for( int i=0;i<6;i++)
    {
        if( end == array[i] )
        {
            endLoc = i;
            break;
        }
    }
    // check neg if error case could occur.  With these inputs, it can't.
    if( endLoc <= beginLoc )
    {
        endLoc += 6; // skip to next
    }
    return endLoc - beginLoc;
}

void computeDistance( std::string inputString )
{
    int totalDistance = 0;
    int currentChar = 'r'; // start on r
    for(int i=0;i< inputString.length();i++)
    {
        totalDistance += getDistanceFrom( currentChar, inputString[i] );
        currentChar = inputString[i];
    }
    std::cout << "Distance travelled for " << inputString << " is " << totalDistance << "\n";
}

// part2
void computeDistanceLongest( std::string inputString )
{
    // Algorithm change.  Now we want to rearrange the letters to get the longest distance travelled.
    // We start at "r".  The longest distance is to go from r to r.
    // The next longest distance is between r and v if it exists.  Then recurse from v-v, then from v-o, etc.
    // So we want to count all of the characters roygbv, then re-write them in the sorted order:
    // r,v,b,g,y,o
    char orig[6] = {'r','o','y','g','b','v'};
    int counts[6] = {0,0,0,0,0,0};
    int remap[6] = {0,5,4,3,2,1}; // index to the original counts for output
    for(int i=0;i<inputString.length();i++)
    {
        if(inputString[i] == 'r') counts[0]++;
        if(inputString[i] == 'o') counts[1]++;
        if(inputString[i] == 'y') counts[2]++;
        if(inputString[i] == 'g') counts[3]++;
        if(inputString[i] == 'b') counts[4]++;
        if(inputString[i] == 'v') counts[5]++;
    }
    // reassemble in reverse order.  This could probably be done more optimal.
    std::string outputString;
    for(int i=0;i<6;i++)
    {
        for(int j=0;j<counts[remap[i]];j++)
        {
            outputString += orig[remap[i]];
        }
    }
    std::cout << "converted input of " << inputString << " to " << outputString << "\n  ";
    computeDistance(outputString);
}

int main()
{
    std::cout << "Hello\n";
    std::cout << "distance from r to b is " << getDistanceFrom( 'r', 'b' ) << " should be 4\n";
    std::cout << "distance from r to r is " << getDistanceFrom( 'r', 'r' ) << " should be 6\n";
    // pt1:
    // examples:
    computeDistance("roygbv");
    computeDistance("vbgyor");
    computeDistance("vvvvvv");
    
    std::ifstream input;
    input.open( "part1.txt" );
    std::string line;
    std::getline(input, line);
    input.close();
    computeDistance( line );

    // pt2 examples:
    computeDistanceLongest( "vrvbvg" );
    computeDistanceLongest("groovyyoyo");
    computeDistanceLongest("roygbvroygbvroygbv");
    computeDistanceLongest(line);
    return 0;
}