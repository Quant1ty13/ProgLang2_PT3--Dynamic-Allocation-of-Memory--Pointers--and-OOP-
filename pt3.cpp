#include <iostream>
#include <conio.h>
#include <future> // Useful for our timed questions; countdown
using namespace std;

class Answers // class for the quiz answers
{
	public: // class is defined as public
		char correctAnswer; // char syntax makes it so the variable can only store 1 character/letter
		char userChoice; // char syntax makes it so the variable can only store 1 character/letter
		string inputAnswers; // a string for the user's inputted answers (will be used later)
		
		Answers(char answer) // Constructor for correct answers
		{
			correctAnswer = answer; // Holds our (developer) input for the correct answer
		}
		
		char validateInput(char* input) // Method for user input: for single character letters and loop
		{
			string rawInput; // string for user input
			
			while(true) // prompts the user to enter a valid input
			{
				cin >> rawInput; // user input becomes rawInput's value
				
				*input = tolower(rawInput.at(0)); // takes only one character/letter of the user's input and lowercases them: "AAA" -> "a" 
				
				if(*input == 'a' || *input == 'b' || *input == 'c' || *input == 'd') // If user input is either a, b, c, or d...
				{
					return *input; // Return the dereference value of user input
				}
				else
				{
					cout << "Invalid input! Try again" << '\n'; // if the user input does not meet the condition, it would be invalid and asks the user to input again.
				}
			}
		}
		
		char timedValidateInput(char* input) // Same as validateInput except for timed questions
		{
    		auto fut = async(launch::async, []() -> string // creates a new thread with a no arguments lambda expression returning a string.
														   // the lambda expression will contain the user's input and used for 'fut' whose variable is automatically determined.
			{
        		string rawInput;	// attributes the user's input into a string
        		cin >> rawInput;	// user's input is the stored data for rawInput
        		return rawInput;	// returns the user's input
    		});

    	const int totalSeconds = 5; // our timer countdown is 5 seconds.

    	// Tick once per second, updating the countdown and checking for input.
    	for (int remaining = totalSeconds; remaining > 0; --remaining) // remaining equals to totalSeconds, as long as remaining is greater than zero, minus increments by 1.
    	{
        	cout << "\rTime left: " << remaining << "s " << flush;  // overrides the countdown in real time.
																	// \r keeps the cursor to the same line; flush forces the output to immediately write to the screen.
        	// Wait up to 1 second for input to become ready.
        	if (fut.wait_for(1s) == future_status::ready)
        	{
            	cout << "\r                     \r" << flush; // clears the countdown line; overwrites the previous characters as seen above.
            	string rawInput = fut.get();				  // the input we got from fut thread (line 41) previously will be retrieved and used here.
            	*input = tolower(rawInput.at(0));
            	if (*input == 'a' || *input == 'b' || *input == 'c' || *input == 'd')
            	{
                	return *input;
            	}
            	else
            	{
                	cout << "Invalid input! Automatic deduction" << '\n'; // invalid but on time.
                	return 'x'; // acts as a placeholder to show that the question was answered on time but didn't follow the conditions as seen above.
            	}
        	}
    	}

    	// Final immediate check in case input arrived right at the end.
    	if (fut.wait_for(0s) == future_status::ready) // Same process as the previous if statement, but will not wait and immediately checks and grabs any last second input.
    	{
        	cout << "\r                     \r" << flush;
        	string rawInput = fut.get();
        	*input = tolower(rawInput.at(0));
        	if (*input == 'a' || *input == 'b' || *input == 'c' || *input == 'd')
        	{
            	return *input;
        	}
        	else
        	{
            	cout << "Invalid input! Automatic deduction" << '\n';
            	return 'x';
        	}
    	}

    	cout << "\r                     \r" << flush; //
    	cout << "\nTime's up! No answer selected. Press any button to proceed.\n"; // When no input is given, this message will show up instead.
    	return 'x';
	}
};

int main()
{
	int totalScore = 0; // the score for the quiz
	
	Answers inputAnswers[5] = // string array for the user's inputted answers
	{
		Answers('d'), Answers('c'), Answers('a'), Answers('b'), Answers('d') // The user's (test taker) input will be compared to our previous input.
																			 // The user's input will also be stored here.
	};
	
	
	string options[5][4] = // string array for question options (5 arrays) (4 items).
	{
		{"A. India", "B. Thailand", "C. Indonesia", "D. Philippines"},
		{"A. 3", "B. 4", "C. 7,641", "D. 5"},
		{"A. Juan Luna", "B. Antonio Luna", "C. Gregorio del Pilar", "D. Emilio Aguinaldo"},
		{"A. America", "B. Spain", "C. Japan", "D. Britain"},
		{"A. English", "B. Spanish", "C. Japanese", "D. Filipino"}
	};
	
	cout << "In which country is Metro Manila located in?" << '\n'; // The question itself
	for(int i = 0; i < 4; i++) // i is equal to zero, for as long as i is less than 4, it will increase by 1.
	{
		cout << options[0][i] << '\n'; // uses the first array of the options array, and 'i' makes it so all items in the row are printed
	}
	inputAnswers[0].validateInput(&inputAnswers[0].userChoice); // inputAnswers array will call for the validateInput() method to run.
																// the user's input stored by the pointer (*input) would then be stored directly into userChoice's
																// address located in inputAnswers
	
	cout << "How many main islands does the Philippines have? (TIMED)" << '\n';
	for(int i = 0; i < 4; i++)
	{
		cout << options[1][i] << '\n';
	}
	inputAnswers[1].timedValidateInput(&inputAnswers[1].userChoice); // same process as above, except it now uses the timedValidateInput
	
	cout << "Which among the Filipino heroes do not belong to this particular group?" << '\n';
	for(int i = 0; i < 4; i++)
	{
		cout << options[2][i] << '\n';
	}
	inputAnswers[2].validateInput(&inputAnswers[2].userChoice);
	
	cout << "What nation occupied the Philippines first? (TIMED)" << '\n';
	for(int i = 0; i < 4; i++)
	{
		cout << options[3][i] << '\n';
	}
	inputAnswers[3].timedValidateInput(&inputAnswers[3].userChoice);
	
	cout << "What is the national language of the Philippines?" << '\n';
	for(int i = 0; i < 4; i++)
	{
		cout << options[4][i] << '\n';
	}
	inputAnswers[4].validateInput(&inputAnswers[4].userChoice);
	
	cout << "<==== DISPLAYING ALL USER CHOICES ====>" << '\n';
	
	for(int i = 0; i < 5; i++)
	{
		cout << inputAnswers[i].userChoice << '\n'; // Displays all of the user's answers
	}
	
	cout << "<==== DISPLAYING SCORE ====>" << '\n';
	
	for(int i = 0; i < 5; i++)
	{
		if(inputAnswers[i].userChoice == inputAnswers[i].correctAnswer) // If the user's input is the same as the developer's input (correct answer)...
		{
			totalScore = totalScore + 1; // Score is added
		}
	}
	
	cout << "Total score: " << totalScore << "/5"; // Shows the total score as per the function above.
	
	getch();
	return 0;
}