#include<iostream>
#include<cstdlib>
#include<ctime>
#include<limits>
using namespace std;

// This function generates a random number between minVal and maxVal
int generateRandomNumber(int minVal,int maxVal)
{
    return rand() % (maxVal-minVal+1) + minVal;
}

// This function safely takes an integer input
void getValidatedInput(int &input)
{
    while(!(cin >> input))
    {
        cout<<"Invalid input. Please enter a number: ";
        cin.clear(); // clear the error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove invalid input
    }
}

// This function runs one round of the guessing game
void playGame(int &bestScore)
{
    int minVal,maxVal,maxAttempts;

    cout<<"\n----------------------------"<<endl;
    cout<<"      New Game Started      "<<endl;
    cout<<"----------------------------"<<endl;

    // Ask user to enter range
    cout<<"\nEnter minimum value: ";
    getValidatedInput(minVal);

    cout<<"Enter maximum value: ";
    getValidatedInput(maxVal);

    // Check if range is valid
    while(maxVal <= minVal)
    {
        cout<<"Invalid range. Maximum must be greater than minimum."<<endl;
        cout<<"Enter maximum value: ";
        getValidatedInput(maxVal);
    }

    // Ask how many tries the user wants
    cout<<"Enter max number of attempts allowed: ";
    getValidatedInput(maxAttempts);
    while(maxAttempts <= 0)
    {
        cout<<"Invalid input. Enter a positive number of attempts: "<<endl;
        getValidatedInput(maxAttempts);
    }

    // Make the hidden number (target)
    int target = generateRandomNumber(minVal,maxVal);
    int guess,attempts = 0;
    bool guessed = false;

    // Let user guess until they use all attempts
    while(attempts < maxAttempts)
    {
        cout<<"\nGuess a number between "<<minVal<<" and "<<maxVal<<": ";
        getValidatedInput(guess);

        // Check if guess is within the valid range
        if(guess < minVal || guess > maxVal) {
            cout << "Please enter a number inside the range!" << endl;
            continue; // don't count this as an attempt
        }
        attempts++; // count this try

        // If user guessed right
        if(guess == target)
        {
            cout<<"\nCONGRATS! You guessed the number in "<<attempts<<" attempt(s)!"<<endl;
            guessed = true;

            // Check if this is the best score
            if(attempts < bestScore)
            {
                bestScore = attempts;
                cout<<"New Best Score: "<<bestScore<<" attempt(s)!"<<endl;
            }
            else
            {
                cout<<"Best Score remains: "<<bestScore<<" attempt(s)\n";
            }
            break; // stop the loop
        }

        // If guess is too big
        else if(guess > target)
        {
            cout<<"Too high!"<<endl;
        }

        // If guess is too small
        else
        {
            cout<<"Too low!"<<endl;
        }
    }

    // If user could not guess the number
    if(!guessed)
    {
        cout<<"\nOut of attempts! The correct number was: "<<target<<endl;
        cout<<"Best Score so far: ";
        if(bestScore == numeric_limits<int>::max())
        {
            cout<<"N/A (no successful attempts yet)"<<endl;
        }
        else
        {
            cout<<bestScore<<" attempt(s)"<<endl;
        }
    }
    cout<<"--------------------------------------------"<<endl;
}

// Main function
int main()
{
    srand(time(0)); // Set random seed using current time
    int bestScore = numeric_limits<int>::max(); // Start best score with very big number
    char playAgain;

    cout<<"======================================="<<endl;
    cout<<"  Welcome to the Number Guessing Game  "<<endl;
    cout<<"======================================="<<endl;

    // Repeat the game until user says no
    do
    {
        playGame(bestScore); // Play one game

        cout<<"Do you want to play again? (y/n): ";
        cin>>playAgain;

        // clear input if user types more than one character
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"--------------------------------------------"<<endl;
    }
    while(playAgain == 'y' || playAgain == 'Y');

    cout<<"\nThanks for playing!"<<endl;
    cout<<"--------------------------------------------"<<endl;
    return 0;
}
