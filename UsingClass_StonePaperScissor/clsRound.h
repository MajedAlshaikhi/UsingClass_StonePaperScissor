#pragma once
#include "GameTypes.h"
#include <iostream>
using namespace std;

class clsRound
{
private:
	enChoice _PlayerChoice;
	enChoice _ComputerChoice;
	enWinner _Winner;

	int GetRandomNumber(int From, int To)
	{
		return rand() % (To - From + 1) + From;
	}

	short _ReadPlayerChoice()
	{
		short Choice = 0;
		do
		{
			cout << "\n\nYour Choice: Stone[1] Paper[2] Scissors[3] ?  ";
			cin >> Choice;

		} while (Choice < 1 || Choice > 3);

		return Choice;
	}

	enChoice _GetComputerChoice()
	{
		// cout << "\nTime for Computer to choose! ";
		cout << "\nPress any key to show results ";
		cout << system("pause > 0");
		return (enChoice)GetRandomNumber(1, 3);
	}

	enWinner _DecideRoundWinner(enChoice PlayerChoice, enChoice ComputerChoice)
	{
		if (PlayerChoice == ComputerChoice)
			return enWinner::Draw;

		switch (PlayerChoice)
		{
		case Stone:
			return (ComputerChoice == enChoice::Paper ? enWinner::Computer : enWinner::Player);
		case Paper:
			return (ComputerChoice == enChoice::Scissors ? enWinner::Computer : enWinner::Player);
		case Scissors:
			return (ComputerChoice == enChoice::Stone ? enWinner::Computer : enWinner::Player);
		}
		return enWinner::Draw;
	}

	string _WinnerToString(enWinner w) const
	{
		return w == enWinner::Draw ? "Draw" : (w == enWinner::Computer ? "Computer" : "Player");
	}

	string _ChoiceToString(enChoice c) const
	{
		return c == Stone ? "Stone" : (c == Paper ? "Paper" : "Scissors");
	}

public:

	enWinner GetWinner() const
	{
		return _Winner;
	}

	void PlaySingleRound(short roundNumber)
	{
		cout << "\n______Round [" << roundNumber << "] Begins_________";

		_PlayerChoice = (enChoice)_ReadPlayerChoice();
		_ComputerChoice = _GetComputerChoice();
		_Winner = _DecideRoundWinner(_PlayerChoice, _ComputerChoice);
	}

	void ChangeScreenColor(enWinner w)
	{
		switch (w)
		{
		case Player:
			system("Color 2F");
			break;
		case Computer:
			system("color 4F");
			cout << "\a";
			break;
		case Draw:
			system("color 6F");
			break;
		}
	}

	void PrintSingleRoundResult(short roundNumber)
	{
		cout << "\n\n========[Round \"" << roundNumber << "\" Results]========";
		cout << "\nPlayer Choice   : " << _ChoiceToString(_PlayerChoice);
		cout << "\nComputer Choice : " << _ChoiceToString(_ComputerChoice);
		cout << "\nRound Winner    : " << _WinnerToString(_Winner);
		cout << "\n====================================\n";

		ChangeScreenColor(_Winner);
	}
};
