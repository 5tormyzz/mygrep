#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <algorithm>

std::string toLower(std::string input){
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c){return std::tolower(c);}); // char variable usage added to avoid garbage
    return input;                                                                                            // data if we have to iterate over something that isn't a letter..
}

void fileRead(const std::string search, const std::string& filename){
    
    std::ifstream inputfile(filename);
    if (!inputfile.is_open()) {
        std::cerr << "Error: Could not open file.\nDoes '" << filename << "' exist?" << std::endl;
        return;
    }

    std::string line;
    bool found = false;

    while(std::getline(inputfile, line)) {
        size_t pos = line.find(search);
        if(pos != std::string::npos){
            std::cout << line << std::endl;
            found = true;
        }
    }

    if(!found) std::cout << "No matches found." << std::endl;
}

void filereadCommand(const std::string search, const std::string& filename, const std::string command){

    std::ifstream inputfile(filename);
    if(!inputfile.is_open()){
        std::cerr << "Error: Could not open file.\nDoes '" << filename << "' exist?" << std::endl;
        return;
    }

    if (command.length() < 2 || command[0] != '-' || command[1] != 'o'){
        std::cerr << "Error: Invalid usage, all commands must start with -o\nCorrect usage: mygrep [command] [arg1] [arg2]";
        return;
    }  

    bool reverse = (command.find('r', 2) != std::string::npos);
    bool ignoreCase = (command.find('i', 2) != std::string::npos);
    bool showLines = (command.find('l', 2) != std::string::npos);
    bool showTotal = (command.find('o', 2) != std::string::npos);

    std::string iSearch = ignoreCase ? toLower(search) : search;
    std::string r = "";
    std::string line;
    bool found = false;
    int linecount = 0;
    int occurences = 0;

    if(reverse) r = "NOT ";

    while (std::getline(inputfile, line)) {
        linecount++;

        std::string itoSearch = ignoreCase ? toLower(line) : line;
        bool foundInLine = (itoSearch.find(iSearch) != std::string::npos);
        bool match = reverse ? !foundInLine : foundInLine;

        if (match){
            occurences++;
            found = true;

            if(showLines) {
                std::cout << linecount << ": " << line << std::endl;
            }else{
                std::cout << line << std::endl;
            }
        }
    }

    if(showTotal){
        std::cout << "Occurences of lines " << r << "containing \"" << search << "\": " << occurences << std::endl;
    }

    if(!found){
        std::cout << "No matches found";
    }

}

int main(int argc, char *argv[]){

    std::string search, searchtrg, filename, command;

    if(argc >= 5){
        std::cout << "Error: Invalid usage\nCorrect usage: mygrep [command] [arg1] [arg2]" << std::endl;
    }

    else if(argc >= 4){
        command = argv[1];
        search = argv[2];
        filename = argv[3];
        filereadCommand(search, filename, command);
    }

    else if(argc >= 3){
        search = argv[1];
        filename = argv[2];
        fileRead(search, filename);
    }

    else if(argc >= 2){
        std::cout << "Error: Invalid usage\nCorrect usage: mygrep [command] [arg1] [arg2]" << std::endl;
    }

    else {

        while (true){
            std::cout << "Give a string from which to search for: ";
            std::getline(std::cin, searchtrg);

            if(std::cin.fail()){
                std::cin.clear();
                std::cin.ignore();
                std::cout << "Invalid input, please input an ASCII string.";
                continue;
            }

            std::cout << "Give search string: ";
            std::getline(std::cin, search);
            if(std::cin.fail()){
                std::cin.clear();
                std::cin.ignore();
                 std::cout << "Invalid input, please input an ASCII string.";
                continue;
            }
            break;
        }

        size_t index = searchtrg.find(search);
        if(searchtrg.find(search) != std::string::npos){
            std::cout << "\"" << search << "\"" << " found in " << "\"" << searchtrg << "\"" << " in position " << index << std::endl;
        }else{
            std::cout << "\"" << search << "\"" << " NOT found in " << "\"" << searchtrg << "\"" << std::endl;
        }
    
    }

    return 0;

}