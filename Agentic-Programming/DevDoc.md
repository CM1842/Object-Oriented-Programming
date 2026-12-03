# Memory Guessing Game

## Purpose:
Phasor link: https://phaser.io/oss/examples/v4.1.0/games/card%20memory/view/card-memory 

Create a game that counts the number of attempts it takes for a user to match cards with numbers on a 4x4 grid. The main objective of the game is to take in the user's input, check if the two cards selected match and add an attempt. If the two cards clicked by the user has the same number, keep the number revealed and add an attempt. If two cards clicked by the user has different numbers, keep the numbers hidden and add an attempt. The game ends when all pairs are found.

## Design:
Game Class:
The Game class should have the possible numbers stored in a vector and the current and previous input from the user. 

Board Class:
The Board class should handle the setup of the 4x4 grid and the assignment of numbers associated with each square on the grid. A constraint for this would be to check if 8 pairs of numbers are on the board. 

Rules Class:
The Rules class should handle all the conditions. The goal of this class is to create functions that determine the output based on the user selections. If the user selects the same number, then the squares should stay reveal. Alternativly, if the user selects different numbers, then the squares should be shown and then rehidden. In both conditions correct or incorrect pairs, an attempt should be added after two squares are clicked by the user. Once all pairs are found, then the game will end and display the number of attempts it took. Some constrains would be to make sure the user doesn't select the same square for one round. Another constraint would be to make sure the user doesn't click an already revealed square.

UML diagram:
Game
-vector <int> numbers
-pSelection:int
-cSelection:int

+startGame():void
+input():void


Board
-int grid[4][4]

+createGrid:void
+randomNum():void
+checkPairs():bool
+displayBoard():void


Rules
-attemps:int
-matched:int

+checkMatch(int pSelection, int cSelection):bool
+correctPair():void
+incorrectPair():void
+gameOver:bool
+displayScore():void

## Methods of Execution and Validation:
Developer Agent:
Responsible for creating all the code for the game based on the development document.

Evaluator Agent:
Review the code that the Developer Agent created and check if it followed development document and follows object oriented programming principles.

Tester Agent:
Run the application and verify the game works as described in the development document.

## Programmer in the loop:
I will look at the suggestions from the Evaluator Agent and determine what needs to be changed. The code ran in the terminal, so I'm going to extend the code to run on a website. 

Prompt For Website:  The website should display 16 squares with numbers behind each of them. Then, instead of using rows and columns, allow the user to click on the specific square they want to select.

1st Iteration:
The Developer agent created the code based on the development document. Afterwards, the Evaluator agent brought up an edge case that would change the code if the vector with all the numbers was less than 16. I asked the agent to fix the issue and also change how the user inputs work. The Tester agent tested the code and it worked.
 
2nd Iteration:
After having the Evaluator and Tester agent check the code and alter it, the Evaluator brought up another potential issue that doesn’t check if the two values are already matched. The Developer agent made the changes from and the code runs with no issues.

3rd Iteration:
The Developer agent added the code to a website. I asked the agent to keep the remaining code the same and create a web interface for the game. The Evaluator and Tester checked the code and there were no issues.
