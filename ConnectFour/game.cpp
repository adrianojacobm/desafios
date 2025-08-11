#include "piece.cpp"
#include "positionboard.h"
#include  "direction.h"
#include <list>
#include <string>

using namespace std;

class Game
{
    private:
        const static int _size = 7;
        const static int _numberForWinner = 4;

        Piece* _board[_size][_size];
        Piece* test[_size][_size];

        int _positionA = 0;
        int _positionB = 1;
        int _positionC = 2;
        int _positionD = 3;
        int _positionE = 4;
        int _positionF = 5;
        int _positionG = 6;

        int _positionAPieces = 0;
        int _positionBPieces = 0;
        int _positionCPieces = 0;
        int _positionDPieces = 0;
        int _positionEPieces = 0;
        int _positionFPieces = 0;
        int _positionGPieces = 0;

        bool _hasWinner = false;

        PieceColor _colorWinner ;

        list<string> _moviments;

        Piece * CreatePiece(string moviment)
        {
            const string COLOR_RED = "RED";

            int length = moviment.length();
            char position = moviment[0];
            string pieceColor;

            if(length == 5)
            {
                pieceColor = moviment.substr(2,3);
            }
            else
            {
                pieceColor = moviment.substr(2,6);
            }

            PositionBoard positionBoard = static_cast<PositionBoard>(position);
            PieceColor color =  pieceColor == COLOR_RED ? PieceColor::RED : PieceColor::YELLOW;

            Piece * piecePointer = new Piece(color, positionBoard);

            return piecePointer;
        }

        void PlayPiece(Piece* piece)
        {
   
            switch(piece->GetPosition())
            {
                case PositionA:

                    piece->SetLocation(_positionAPieces, _positionA);
                    _board[_positionAPieces][_positionA] = piece;

                    _positionAPieces++;

                break;

                case PositionB:

                    piece->SetLocation(_positionBPieces, _positionB);
                    _board[_positionBPieces][_positionB] = piece;
                    _positionBPieces++;

                break;

                case PositionC:

                    piece->SetLocation(_positionCPieces, _positionC);
                    _board[_positionCPieces][_positionC] = piece;
                    _positionCPieces++;

                break;

                case PositionD:

                    piece->SetLocation(_positionDPieces, _positionD);
                    _board[_positionDPieces][_positionD] = piece;
                    _positionDPieces++;

                break;

                case PositionE:

                    piece->SetLocation(_positionEPieces, _positionE);
                    _board[_positionEPieces][_positionE] = piece;
                    _positionEPieces++;

                break;

                case PositionF:

                    piece->SetLocation(_positionFPieces, _positionF);   
                    _board[_positionFPieces][_positionF] = piece;
                    _positionFPieces++;

                break;

                case PositionG:

                    piece->SetLocation(_positionGPieces, _positionG);
                    _board[_positionGPieces][_positionG] = piece;
                    _positionGPieces++;

                break;

            }          
        }

        void CheckWinner(Piece* piece)
        {
            const int positionX = 0;
            const int positionY = 1;

            int axisX = piece->GetLocation()[positionX];
            int axixY = piece->GetLocation()[positionY];
            int totalPieces = 1;

            CheckWinnerWithDirection(piece, &axisX, &axixY, &totalPieces, Direction::SOUTH);
            ResetVariables(piece, &axisX, &axixY, &totalPieces);
            CheckWinnerWithDirection(piece, &axisX, &axixY, &totalPieces, Direction::WEST);
            ResetVariables(piece, &axisX, &axixY, &totalPieces);
            CheckWinnerWithDirection(piece, &axisX, &axixY, &totalPieces, Direction::EAST);
            ResetVariables(piece, &axisX, &axixY, &totalPieces);
            CheckWinnerWithDirection(piece, &axisX, &axixY, &totalPieces, Direction::SOUTHWEST);
            ResetVariables(piece, &axisX, &axixY, &totalPieces);
            CheckWinnerWithDirection(piece, &axisX, &axixY, &totalPieces, Direction::SOUTHEAST);
        }

        void CheckWinnerWithDirection(Piece* piece, int * axisX, int * axisY, int * totalPieces, Direction direction)
        {
            if(_hasWinner == true)
            {
                return;
            }
             
            if(*totalPieces == _numberForWinner)
            {
                piece->MarkPiece();
                _hasWinner = true;
                _colorWinner = piece->GetPieceColor();
    
                return;
            }

            SetDirection(axisX, axisY, direction);

            if(*axisY == _size || *axisX < 0 || *axisX == _size || *axisY < 0)
                return;

            Piece * pieceOnBoard = _board[*axisX][*axisY];

            if(_board[*axisX][*axisY] == nullptr)
                return;           

            if(pieceOnBoard-> GetPieceColor() == piece->GetPieceColor())
            {
                piece->MarkPiece();
                *totalPieces = *totalPieces + 1;
                CheckWinnerWithDirection(pieceOnBoard, axisX, axisY, totalPieces, direction);
                if(_hasWinner == false)             
                    piece->DismarkPiece();
                

            }

            return;
        }

        void SetDirection(int * axisX, int * axisY, Direction direction)
        {
            switch(direction)
            {
                case Direction::SOUTH:

                    *axisX = *axisX - 1;

                break;

                case Direction::EAST: 

                    *axisY = *axisY + 1;

                break;

                case Direction::WEST: 

                    *axisY = *axisY - 1;

                break;

                case Direction::SOUTHEAST:

                    *axisY = *axisY + 1;
                    *axisX = *axisX - 1;

                break;

                case Direction::SOUTHWEST:

                    *axisY = *axisY - 1;
                    *axisX = *axisX - 1;

                break;
            }
        }

        void ResetVariables(Piece* piece, int * axisX, int * axisY, int * totalPieces)
        {
            const int positionX = 0;
            const int positionY = 1;

            *axisX = piece->GetLocation()[positionX];
            *axisY = piece->GetLocation()[positionY];
            *totalPieces = 1;
        }

    public:

        void Play(list<string> moviments)
        {
            for(string moviment : moviments)
            {
                Piece *piece = CreatePiece(moviment);

                PlayPiece(piece);
                
                CheckWinner(piece);

                if(_hasWinner)
                {
                    break;
                }
                    
            }

            for (int axisX = _size -1; axisX >= 0; --axisX) 
            {
                for (int axisY = 0; axisY < _size; ++axisY) 
                {
                    if(_board[axisX][axisY] != nullptr)
                        cout << _board[axisX][axisY]->GetPieceColorDescription() <<"\t";
                    else
                        cout << "0"<<"\t";
                }
                cout << endl;
            }

            cout<<endl;

            if(_hasWinner)            
                cout<< "Winner: " <<GetWinnerDescription() << endl;
            else
                cout<<"Draw"<<endl;
                                       
            _moviments = moviments;
        }

        void ResetBoard()
        {
            _moviments.clear();
        }

        string GetWinnerDescription()
        {
            if(_colorWinner == PieceColor::RED)
                return "RED";
            
            return "YELLOW";
        }

};