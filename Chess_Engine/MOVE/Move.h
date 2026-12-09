#ifndef MOVE_H
#define MOVE_H

#include "../../Piece_factory/Piece.h"
#include <wx/wx.h>

//TODO: 
//      Perfezionare questa classe togliendo i puntatori e usando 
//      enum per identificare la mossa 

class Move
{
private:
    int from_square, to_square;

    int enpassant_square = -1;
    
    Color color_piece;
    Character type_piece;

public:
    Move();

    int get_from_square() const;
    void set_from_square(int from);
    
    int get_to_square() const;
    void set_to_square(int to);
    
    Color get_color_piece() const;
    void set_color_piece(Color piece_color);

    Character get_type_piece() const;
    void set_type_piece(Character type);

    int get_enpassant_square() const;
    void set_enpassant_square(int enpassant);
};


#endif //MOVE_H