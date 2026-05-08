/*
 *
 * Code File Name: Chapter7Exercise11.cpp
 *
 * Programmer: Avery Ayers
 *
 * Due Date: 5/8/2026
 *
 * Requirements: Create a program that compares a student's answers
 * to the answer key and provides results based on that comparison.
 */


//////////////////// PSEUDOCODE //////////////////// 
/*
 * Greet user, and tell them how to use the program
 * Read CorrectAnswers.txt into an array
 *     Create a  file object
 *     Read the first character of the line
 *     Put that character into the array at the correct index
 *     Jump to next line and read that character and repeat process
 * Read StudentAnswer.txt into an array
 *     Like the last reading, create a file object and read the
 *         contents into an array with the same method.
 * Compare the two arrays using a for loop
 * Display the student's score based off comparison.
 */

#include <iostream>
#include <fstream>
#include <string>

// Establish necessary global variables
const char KEY_FILENAME[] = "CorrectAnswers.txt";
const char STU_FILENAME[] = "StudentAnswers.txt";
/* The program specifications imply that the array length will always be 20
* because of that. I will hardcode the value rather than making it dynamic.
*/
const int TEST_LENGTH = 20;

void Read_Answers(const char* filename, char* answers) {
    std::ifstream key_file(filename);
    
    char c;
    int i = 0;
    do {
        c = key_file.get();
        if(c == '\n' || c == ' ') {
            continue;
        } else {
            answers[i] = c;
            i++;
        }
    } while(!key_file.eof());
}
     

int main() {
    // Greet user
    std::cout << "Hello, this is a program for determining students'" <<
        "test scores" << '\n' << "Please ensure the test answers are " <<
        "stored in CorrectAnswers.txt \nand the student's answers are " <<
        "stored in StudentAnswers.txt\n" << "The results will be " <<
        "displayed below \n";
    // Get the contents of the first file and put them into an array
    char key_answers[TEST_LENGTH];
    char stu_answers[TEST_LENGTH];
    Read_Answers(KEY_FILENAME, key_answers);
    Read_Answers(STU_FILENAME, stu_answers);
    // This is a double so it can be converted to a percentage later
    double wrong = 0;
    for(int i = 0; i<TEST_LENGTH; i++) {
        if(!(key_answers[i] == stu_answers[i])) {
            std::cout << "On question number " << i + 1 << " the student answered "
            << stu_answers[i] << " the correct answer was " << key_answers[i]
            << '\n';
            wrong += 1;
        }
    }
    double stu_score_percent = ((TEST_LENGTH - wrong) / TEST_LENGTH) * 100;
    std::cout << "The student missed " << wrong << " questions \n"
              << "This gives them a score of "
              << stu_score_percent << "%\n";
    if(stu_score_percent < 70) {
        std::cout << "This student's score was below 70%, as a result they \n"
                  << "failed the exam";
    } else {
        std::cout << "This student's score was greater than 70%, as a result\n"
                  << "they have passed the exam";
    }
}