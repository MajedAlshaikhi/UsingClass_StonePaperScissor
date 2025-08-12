#pragma once
#include <string>
#include <iostream>
#include <ctime>

using namespace std;

class clsGame
{
private:
	string _Player1Name;
	const string Player2Name = "COMPUTER";
	short _PlayerWins = 0;
	short _ComputerWins = 0;
	short _Draws = 0;
	enWinner _FinalWinner;

	short _ReadTotalRounds()
	{
		short TotalRounds = 0;
		do
		{
			cout << "\n How many rounds you want to play from [1 to 10]  ";
			cin >> TotalRounds;

		} while (TotalRounds < 1 || TotalRounds > 10);
		return TotalRounds;
	}

	void _UpdateScore(enWinner w)
	{
		w == enWinner::Draw ? _Draws++ : (w == enWinner::Player ? _PlayerWins++ : _ComputerWins++);
	}

	void _PlaySingleRound(short roundNumber)
	{
		clsRound round;
		round.PlaySingleRound(roundNumber);

		enWinner winner = round.GetWinner();

		_UpdateScore(winner);

		round.PrintSingleRoundResult(roundNumber);
	}

	void _DecideFinalWinner()
	{
		_FinalWinner = (_PlayerWins == _ComputerWins ? enWinner::Draw : (_PlayerWins > _ComputerWins ? enWinner::Player : enWinner::Computer));
	}

	void _PrintGameResults(short totalRounds)
	{
		cout << "\n*********** Game Final Results ************";
		cout << "\nPlayer1 Name is         : " << _Player1Name;
		cout << "\nPlayer2 Name is         : " << Player2Name;
		cout << "\nTotal Rounds of Game is : " << totalRounds;
		cout << "\nPlayer Wins Times is    : " << _PlayerWins;
		cout << "\nComputer Wins Times is  : " << _ComputerWins;
		cout << "\nDraws Times             : " << _Draws;
		cout << "\n*********************************\n";
	}

	string FinalWinnerToString(enWinner w)
	{
		return w == Player ? "Player" : (w == Computer ? "Computer" : "No Winner");
	}

	void _ResetGame()
	{
		srand((unsigned)time(0));
		system("cls");
		_PlayerWins = 0;
		_ComputerWins = 0;
		_Draws = 0;
		_FinalWinner = Draw;
		system("color 0F");
	}

	void _PrintGameOver()
	{
		cout << "\n\n\t\t\tGame Over";
		cout << "\n\t\tFinal Winner is: " << FinalWinnerToString(_FinalWinner) << endl;
	}

	void _Play()
	{
		_ResetGame();
		short totalRounds = _ReadTotalRounds();

		for (short roundNumber = 1; roundNumber <= totalRounds; roundNumber++)
		{
			_PlaySingleRound(roundNumber);
		}
		_DecideFinalWinner();

		_PrintGameResults(totalRounds);
	}

public:

	clsGame()
	{
		_ResetGame();
	}

	void SetPlayerName(string Player1Name)
	{
		_Player1Name = Player1Name;
	}

	void StartGame()
	{
		char PlayAgain = 'y';
		do
		{
			_Play();
			_PrintGameOver();

			cout << "\n Do you want to play again ? Y or N  ";
			cin >> PlayAgain;
		} while (PlayAgain == 'y' || PlayAgain == 'Y');
	}
};