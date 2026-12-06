#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

#define VALUE(string) #string
#define TO_LITERAL(string) VALUE(string)

struct IDStorage
{
    IDStorage() { a=0;b=0;c=0;};
    int a;
    int b;
    int c;
};

IDStorage part1(std::string filename, bool lowest=false)
{
    // Problem:  Identify the three most common ID's in the list.
    // Solution:  Assume enough bins to fit in memory (1000).
    //            Read line, convert to number, add one to that bin.
    //            Find the top 3 bins and multiply the bin id(number) together
    std::ifstream input;
    //std::cout << "dir is " << TO_LITERAL(INPUTDIR) << "\n";
    
    input.open( filename);
    std::string line;
    std::vector< std::pair<int, int> > bins(1000); // number, count
    for(int i=0;i<1000;i++)
    {
        bins[i].first = i;
        bins[i].second = 0;
    }
    while( std::getline(input, line) )
    {
        // process
        if( line.empty() ) break;
        int num = atoi( line.c_str() );
        //std::cout << "line is " << num << "\n";
        bins[num].second++;        
    }
    input.close();

    // Find out which bins have the most data:
    std::sort(bins.begin(), bins.end(), [](const std::pair<int,int>& a, const std::pair<int,int>& b)
    {
        return a.second > b.second;  // sort based on the count
    });

    IDStorage temp;
    
    if(!lowest)
    {
        // Now the first three spots have the highest count, spit them out:
    
        temp.a = bins[0].first;
        temp.b = bins[1].first;
        temp.c = bins[2].first;
    }
    else
    {
        // find the first bin that has zero:
        auto spot = std::find_if(bins.begin(), bins.end(), [](const std::pair<int,int>& s)
        {
            return (s.second == 0);
        });
        // error check if needed
        spot--;
        temp.c = spot->first;
        spot--;
        temp.b = spot->first;
        spot--;
        temp.a = spot->first;
    }
    return temp;
}

int main(void)
{
    std::string inputFilename;
    IDStorage partResults;

    inputFilename = TO_LITERAL(INPUTDIR) + std::string("/example");
    partResults = part1(inputFilename);
    //std::cout << "IDS are " << partResults.a << ", " << partResults.b << ", " << partResults.c << " == " << partResults.a * partResults.b * partResults.c << "\n";

    inputFilename = TO_LITERAL(INPUTDIR) + std::string("/input");
    partResults = part1(inputFilename);
    //std::cout << "IDS are " << partResults.a << ", " << partResults.b << ", " << partResults.c << " == " << partResults.a * partResults.b * partResults.c << "\n";

    // part 2:  Identify the id's of the three lowest id's and multiply them:
    inputFilename = TO_LITERAL(INPUTDIR) + std::string("/example");
    partResults = part1(inputFilename, true);

    inputFilename = TO_LITERAL(INPUTDIR) + std::string("/input");
    partResults = part1(inputFilename, true);
    std::cout << "IDS are " << partResults.a << ", " << partResults.b << ", " << partResults.c << " == " << partResults.a * partResults.b * partResults.c << "\n";

    return 0;
}