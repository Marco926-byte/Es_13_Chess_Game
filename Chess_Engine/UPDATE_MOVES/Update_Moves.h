#ifndef UPDATE_MOVES_H
#define UPDATE_MOVES_H

#include "../../Draw_board.h"

#include "../FEN/Handle_Fen_String.h"
#include "../ENPASSANT/Handle_Enpassant.h"
#include "../CASTLING/Castling.h"
#include "../MOVEMENT_PIECE/Movement_Piece.h"
#include "../PIN/Handle_Pin.h"
#include "../FIND_KING/Find_King.h"
#include "../CHECK/Check.h"
#include "../CHESSBOARD_TURN/Handle_Chessboard.h"

#include <memory> 

class Update_Moves
{
private:
    std::shared_ptr<Handle_Fen_String> fen_shared;
    std::shared_ptr<Handle_Enpassant> enpassant_shared;
    Movement_Piece* movement_ptr;
    std::shared_ptr<Find_King> find_king_shared;
    std::shared_ptr<Castling> castling_shared;
    std::shared_ptr<Handle_Pin> pin_ptr_smart;
    std::shared_ptr<Check> check_shared;
    Handle_Chessboard* chessboard_turn_ptr;

    std::vector<int> attacked_square;
    
    int debug_var = 0;
public:
    Update_Moves
    (
        std::shared_ptr<Handle_Fen_String> fen,
        std::shared_ptr<Handle_Pin> pin,
        std::shared_ptr<Handle_Enpassant> enpassant,
        Movement_Piece * movement,
        std::shared_ptr<Find_King> find_king_ptr,
        std::shared_ptr<Check> check_smart,
        Handle_Chessboard * turn_ptr,
        std::shared_ptr<Castling> castling
    );    

    int get_debug_var() const;
    void set_debug_var(int debug);

    
    void update_moves_all_piece();

    void update_move_in_check
    (
        Color team_turn,
        std::vector<int> v_attack
    );   
};


#endif //UPDATE_MOVES_H