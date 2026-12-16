// Mercer University | EGR 126 - Programming for Engineers
// Project #2: Rocket Challenge
// Student name(s): Ava Pinkett
// Complete all TODO sections using the project outline.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <string>

const double PI = 3.141592653589793;

// Function prototypes
bool readConfig(double& speed, double& angle, double& gravity,
                double& step, double& animation, int& points) {
    // TODO A: Read rocket_simulation.txt and validate all six values.
    std::ifstream inFile("Project2_Config.txt");

    //if not opened. 
    if (!inFile) {
        std::cout<<"Could not open Project2_Config.txt\n"; 
        return false; 
    }
    //if values 
    if (!(inFile >> speed)) {
        std::cout << "Error: Missing or malformed speed value.\n";
        return false; 
    }
        if (!(inFile >> angle)) {
        std::cout << "Error: Missing or malformed angle value.\n";
        return false; 
    }
        if (!(inFile >> gravity)) {
        std::cout << "Error: Missing or malformed gravity value.\n";
        return false; 
    }
        if (!(inFile >> step)) {
        std::cout << "Error: Missing or malformed step value.\n";
        return false; 
    }
        if (!(inFile >> animation)) {
        std::cout << "Error: Missing or malformed animation value.\n";
        return false; 
    }
        if (!(inFile >> points)) {
        std::cout << "Error: Missing or malformed points value.\n";
        return false; 
    }
    char extra; 
        if (inFile >> extra) {
            std::cout<<"Error: Extra data found in configuration file.\n";
            return false; 
        }
    
    //implement ranges 
        if ((speed<10) || (speed>40)) {
            std::cout << "Error: speed must be from 10 to 40."; 
            return false; 
        }
        if ((angle<15) || (angle>75)) {
            std::cout << "Error: angle must be from 15 to 75."; 
            return false; 
        }
        if ((gravity<1) || (gravity>20)) {
            std::cout << "Error: gravity must be from 1 to 20."; 
            return false; 
        }
        if ((step<0.01) || (step>0.10)) {
            std::cout << "Error: step must be from 0.01 to 0.10."; 
            return false; 
        }
        if ((animation<6) || (animation>20)) {
            std::cout << "Error: animation must be from 6 to 20."; 
            return false; 
        }
        if ((points<1) || (points>10000)) {
            std::cout << "Error: points must be from 1 to 10000."; 
            return false; 
        }

            return true; 
    }

double flightTime(double speed, double angle, double gravity){
    // TODO B: Calculate physical flight duration in seconds.
    
        //used cmath function sin(x)
        double duration =  2*speed*sin(angle) / gravity; 
        return duration; 
    }

double maximumHeight(double speed, double angle, double gravity){
    
        double tempheight = (speed * sin(angle)); 
        double bottom = 2*gravity; 
        //required cmath equation that raises it to 2nd power
        double height = std::pow(tempheight, 2) / bottom;
        return height; 

}
double horizontalRange(double speed, double angle, double duration){

        double range = speed*cos(angle)*duration; 
        return range; 

}

bool playGame(std::istream& input, double animation, double step, bool& completed){
    // TODO C: Read and validate a badge-button time from input.

    double time;

    if (!(input >> time)) {
        completed = false;
        std::cout << "Invalid input.\n";
        return false;
    }

    if (time != -1.0 && (time < 0.0 || time > animation)) {
        completed = false;
        std::cout << "Invalid input.\n";
        return false;
    }

    completed = true;

    if (time == -1.0) {
        return false;
    }

    double sampledTime = std::round(time / step) * step; //used as variable to find final result, only final result is returned
    double middleTime = animation / 2.0;
    double difference = std::abs(sampledTime - middleTime);

    return difference <= 0.45 + 1e-9;
}


bool playAgain(std::istream& input){
    //UNFINISHED
    // TODO E: Read and validate the Y/N replay response from input.
        std::string response; 
    while (input >> response) {
        if (response == "Y" || response == "y") {
            return true;
        }
        if (response == "N" || response == "n") {
            return false;
        }

        std::cout << "Invalid response. Enter Y or N: ";
    }
    return false;

}
void displayMenu() {
    std::cout << "\nEGR 126 - Rocket Challenge\n"
              << "1: Generate simulation\n"
              << "2: Read game attempts\n"
              << "3: Console test\n"
              << "Enter your selection: ";
}



int main() {
    double speed = 0, angle = 0, gravity = 0, step = 0, animation = 0, degangle = 0; //added degangle 
    int points = 0, mode = 0;
    double duration = 0, height = 0, range = 0;
    int attempts = 0, wins = 0, losses = 0, score = 0;
    bool won = false, completed = false;

    // TODO A: Call readConfig and handle unsuccessful configuration reading.
    if (!readConfig(speed, angle, gravity, step, animation, points)) {
        return 1; 
    } //configuration handled within the bool 
        
        //this saves angle in degrees before we change it (saved for later use)
        degangle = angle; 
        //now we can configure angle to be radians, for the following calculations. 
        angle = angle*PI /180; 

    // TODO B: Call the three engineering calculation functions.
        //first calculation
    duration = flightTime(speed, angle, gravity); 
        //second calculation 
    height = maximumHeight(speed, angle, gravity); 
        //third calculation 
    range = horizontalRange(speed, angle, duration); 



    
    displayMenu();
    //we can configure errors entered here, since the void above called already outputs the first prompt. 
        std::string selection;

        std::cout << "Enter 1, 2, or 3: ";

        while (true) {
            if (!std::getline(std::cin, selection)) {
                return 0; // Input ended; exit main.
            }

            if (selection == "1") {
                mode = 1;
                break;
            }
            if (selection == "2") {
                mode = 2;
                break;
            }
            if (selection == "3") {
                mode = 3;
                break;
            }

            std::cout << "Invalid selection. Enter 1, 2, or 3: ";
        }
    
    /*while (!(std::cin >> mode) || mode <1 || mode > 3) {
        std::cin.clear(); 
        std::cin.ignore(10000, '\n'); 
        std::cout << "Invalid selection. Enter 1, 2, or 3: ";
    } */
    if (mode == 1) {
        std::ofstream outFile("rocket_simulation.txt"); 
            //required outfile check (prob for all outFiles)
            if (!outFile) {
                std::cerr << "Error: Could not create rocket_simulation.txt.";
                return 1; 
            }
                // Write six whitespace-separated values in this exact order:
                // animation step points duration height range
                // Use sufficient precision; check file creation and writing.
            outFile <<  animation << " " << std::fixed << std::setprecision(17) << step
                    << " " << points << " " << duration 
                    << " " << height << " " << range; 
        
            outFile.close(); 
                   if (!outFile) {
                        std::cerr << "Error: Could not write rocket_simulation.txt.\n";
                        return 1;
                    }

        return 0;
    }
                // TODO: Mode 2 - open game_attempts.txt and check for errors.
    if (mode == 2) {
                std::ifstream input("game_attempts.txt");

                if (!input) {
                    std::cerr << "Error: Could not open game_attempts.txt.\n";
                    return 1;
                }

                std::ofstream outFile("rocket_results.txt");

                if (!outFile) {
                    std::cerr << "Error: Could not create rocket_results.txt.\n";
                    return 1;
                }

                
                // Write the report header, final totals, and success rate here.
                    outFile << "ROCKET CHALLENGE REPORT" << std::endl; 
                    outFile << "Initial speed (m/s): " << std::fixed << std::setprecision(2) << speed << std::endl; 
                    outFile << "Angle (deg): " << std::fixed << std::setprecision(2) << degangle << std::endl; //needs to be set
                    outFile << "Gravity (m/s^2): " << std::fixed << std::setprecision(2) << gravity << std::endl; 
                    outFile << "Time step (s): " << std::fixed << std::setprecision(2) << step << std::endl; 
                    outFile << "Animation duration (s): " << std::fixed << std::setprecision(2) << animation << std::endl; 
                    outFile << "Points per win: " << points << std::endl; 
                    outFile << "Flight time (s): " << std::fixed << std::setprecision(2) << duration << std::endl; 
                    outFile << "Maximum height (m): " << std::fixed << std::setprecision(2) << height << std::endl; 
                    outFile << "Range (m): " << std::fixed << std::setprecision(2) << range << std::endl; 
        
                    
                    // TODO C/E: Process attempts, update counters and score, and write
                    outFile << "\nAttempt  Result  Score\n";
                        /*Use std::ofstream to create rocket_results.txt once per session. Include all six input param
                        eters, three predicted flight metrics, each attempt number, result and points, and final totals for
                        attempts, wins, losses, score and success rate.*/
                        /*Report zero success rate if no attempts were completed. Use two decimal places for floating-point
                        values. Check file creation and write success.*/



                            /*Implement separate functions for configuration reading, flight duration, maximum height, range,
                        attempt evaluation, and replay. Use meaningful names, parameters, return values, and readable
                        comments. No classes or networking are required.*/


                            /*After each completed attempt, increment attempts and either wins or losses. Award the configured
                        points for a win and zero for a loss. After a loss, in console mode prompt Play Again? (Y/N). In
                        reporting mode read the recorded response from the attempts file. Accept uppercase or lowercase
                        responses and reprompt other responses. Reset attempt state while preserving cumulative totals.
                        A win or N ends the session. Handle end of input gracefully.*/

                while (input) {
                    completed = false;
                    won = playGame(input, animation, step, completed);

                    if (!completed) {
                        if (input.eof()) {
                            break; // No more entries to read.
                        }

                        input.clear();              // Let the file be read again.
                        input.ignore(10000, '\n');  // Skip the rest of the bad line.
                        continue;                   // Try the next line.
                    }

                    attempts++;

                    if (won) {
                        wins++;
                        score += points;
                        outFile << std::setw(9) << std::left << attempts
                                << "SUCCESS  " << points << '\n';
                        break;
                    }

                    losses++;
                    outFile << std::setw(9) << std::left << attempts
                            << "FAILED   0\n";

                    if (!playAgain(input)) {
                        break; // Stop on N or end-of-file.
                    }
                }

                    double successRate = 0.0; 

                    if (attempts > 0) {
                        successRate = 100.0 * wins / attempts; 

                    }
                    
                    outFile << "\nTotal attempts: " << attempts << '\n'
                            << "Successful attempts: " << wins << '\n'
                            << "Failed attempts: " << losses << '\n'
                            << "Success rate: " << std::fixed
                            << std::setprecision(2) << successRate << "%\n"
                            << "Total score: " << score << '\n';

                outFile.close();

                    if (!outFile) {
                        std::cerr << "Error: Could not write rocket_results.txt.\n";
                        return 1;
                    }

}


    if (mode == 3) {
            std::ofstream outFile("rocket_results.txt");
            if (!outFile) {
                std::cerr << "Error: Could not create rocket_results.txt.\n";
                return 1;
            }

            outFile << "ROCKET CHALLENGE REPORT\n"
                    << "Initial speed (m/s): " << std::fixed << std::setprecision(2) << speed << '\n'
                    << "Angle (deg): " << degangle << '\n'
                    << "Gravity (m/s^2): " << gravity << '\n'
                    << "Time step (s): " << step << '\n'
                    << "Animation duration (s): " << animation << '\n'
                    << "Points per win: " << points << '\n'
                    << "Flight time (s): " << duration << '\n'
                    << "Maximum height (m): " << height << '\n'
                    << "Range (m): " << range << "\n\n"
                    << "Attempt  Result  Score\n";

            while (true) {
                std::cout << "Enter button time (or -1): ";
                completed = false;
                won = playGame(std::cin, animation, step, completed);

                if (!completed) {
                    if (std::cin.eof()) {
                        break;
                    }

                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                }

                attempts++;

                if (won) {
                    wins++;
                    score += points;
                    outFile << std::setw(9) << std::left << attempts
                            << "SUCCESS  " << points << '\n';
                    break;  
            }

                losses++;
                outFile << std::setw(9) << std::left << attempts
                        << "FAILED   0\n";

                std::cout << "Play Again? (Y/N): ";
                if (!playAgain(std::cin)) {
                    break;  
                }
            }

            double successRate = 0.0;
            if (attempts > 0) {
                successRate = 100.0 * wins / attempts;
            }

            outFile << "\nTotal attempts: " << attempts << '\n'
                    << "Successful attempts: " << wins << '\n'
                    << "Failed attempts: " << losses << '\n'
                    << "Success rate: " << std::fixed << std::setprecision(2)
                    << successRate << "%\n"
                    << "Total score: " << score << '\n';

            outFile.close();

            if (!outFile) {
                std::cerr << "Error: Could not write the results report.\n";
                return 1;
            }
}
 return 0; //end to main 
}
