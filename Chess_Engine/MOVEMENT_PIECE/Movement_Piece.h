#ifndef MOVEMENT_PIECE_H
#define MOVEMENT_PIECE_H

#include <iostream>
#include <memory>
#include <stack>

#include "../../Piece_factory/Piece.h"
#include "../FEN/Handle_Fen_String.h"
#include "../CHESSBOARD_TURN/Handle_Chessboard.h"
#include "../MOVE/Move.h"

class Draw_board;

class Movement_Piece
{
private:
    int draw_counter;   //Todo:
    
    int enpassant_flag = -1;

    int prova_var_locale = 0;

    char piece_capture= ' ';
    
    bool is_moved_piece_to = false;
    bool is_moved_piece_from = false;
    bool is_moved_piece_from_enpassant = false;
    bool is_case_enpassant = false;

    int num_debug = 0; 

    std::stack<Move>stack;

    std::shared_ptr<Handle_Fen_String> fen_shared;        
public:
    Movement_Piece
    (
        std::shared_ptr<Handle_Fen_String> fen
    );

    std::stack<Move> get_stack() const;
    char get_piece_capture() const;

    void set_piece_capture(char capture);

    bool handle_move(int from, int to);
    bool unmake_move(int from, int to);

    void print_all_move();

    int get_num_debug() const;
    bool get_is_case_enpassant() const;
    
    //Enpassant flag è un attributo per la mossa
    int get_enpassant_flag() const;
    void set_enpassant_flag(int enpassant);

    void set_num_debug(int num);
};

#endif //MOVEMENT_PIECE_H