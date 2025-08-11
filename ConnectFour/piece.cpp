#include "piececolor.h"
#include "positionboard.h"
#include <iostream>
#include <map>
#include <string>
using namespace std;

class Piece
{
    private:
        PositionBoard _position;
        PieceColor _color;
        int _location[2];
        bool _markPiece;

    public:

        Piece(PieceColor color, PositionBoard position)
        {
            _color = color;
            _position = position;
        }

        PieceColor GetPieceColor()
        {
            return _color;
        }

        string GetPieceColorDescription()
        {
            if(_color == PieceColor::RED && _markPiece)
                return "[RED]";

            if(_color == PieceColor::RED)
                return "RED";            

            if(_color == PieceColor::YELLOW && _markPiece)
                return "[YELLOW]";
                
            return "YELLOW";
        }

        PositionBoard  GetPosition()
        {
            return _position;
        }

        void SetLocation(int xAxis, int yAxis)
        {
            const int position1 = 0;
            const int position2 = 1;

            _location[position1] = xAxis;
            _location[position2] = yAxis;
        }

        int* GetLocation()
        {
            return _location;
        }

       void MarkPiece()
        {
            _markPiece = true;
        }

        void DismarkPiece()
        {
            _markPiece = false;
        }

        bool GetMark()
        {
            return _markPiece;
        }
        
        
};