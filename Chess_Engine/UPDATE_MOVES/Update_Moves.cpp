#include "Update_Moves.h"

Update_Moves::Update_Moves
(
    std::shared_ptr<Handle_Fen_String> fen,
    std::shared_ptr<Handle_Pin> pin,
    std::shared_ptr<Handle_Enpassant> enpassant,
    Movement_Piece* movement,
    std::shared_ptr<Find_King> find_king_ptr,
    std::shared_ptr<Check> check_smart,
    Handle_Chessboard* turn_ptr,
    std::shared_ptr<Castling> castling
)
    :fen_shared(fen),
    pin_ptr_smart(pin),
    enpassant_shared(enpassant),
    movement_ptr(movement),
    find_king_shared(find_king_ptr),
    check_shared(check_smart),
    chessboard_turn_ptr(turn_ptr),
    castling_shared(castling)
{
    
}

int Update_Moves::get_debug_var() const
{
    return debug_var;
}

void Update_Moves::set_debug_var(int debug)
{
    debug_var=debug;
}

void Update_Moves::update_moves_all_piece()
{
    const auto& piece=fen_shared.get()->get_piece();   
    
    for(int i=0; i<64; ++i)
    {
        if
        (
            piece[i] 
            && 
            piece[i]->get_color() == chessboard_turn_ptr->get_turn()
        )
        {
            piece[i]->update_legal_moves(fen_shared);
        }
    }

    enpassant_shared.get()->is_enpassant();
    movement_ptr->set_enpassant_flag
    (
        enpassant_shared.get()->get_enpassant_value()
    );

    castling_shared.get()->is_castling_dx();
    castling_shared.get()->is_castling_sx();

    pin_ptr_smart.get()->handle_pin_on_king_diagonal
    (
        fen_shared.get()->get_piece(),
        chessboard_turn_ptr->get_turn()
        //fen_shared.get()->get_turn_ptr()->get_turn()
    );
    pin_ptr_smart.get()->handle_pin_on_king_straight
    (
        fen_shared.get()->get_piece(),
        chessboard_turn_ptr->get_turn()
        //fen_shared.get()->get_turn_ptr()->get_turn()
    );

    Piece *king = find_king_shared.get()->find_king_current_turn
    (
        fen_shared.get()->get_piece(),
        chessboard_turn_ptr->get_turn()
        //fen_shared.get()->get_turn_ptr()->get_turn()
    );

    //Pulisco v_check_attack ogni volta che verifico lo scacco
    check_shared.get()->clear_v_check_attack();

    if
    (
        check_shared.get()->handle_check_on_king_straight
        (
            king->get_square(),
            fen_shared.get()->get_piece(),
            chessboard_turn_ptr->get_turn()
            //fen_shared.get()->get_turn_ptr()->get_turn()
        )
    )
    {
        update_move_in_check
        (
            //fen_shared.get()->get_turn_ptr()->get_turn(),
            chessboard_turn_ptr->get_turn(),
            check_shared.get()->get_v_check_attack()
        );
    }
    
    //Pulisco v_check_attack ogni volta che verifico lo scacco
    check_shared.get()->clear_v_check_attack();

    if
    (
        check_shared.get()->handle_check_on_king_diagonal
        (
            king->get_square(),
            fen_shared.get()->get_piece(),
            chessboard_turn_ptr->get_turn()
            //fen_shared.get()->get_turn_ptr()->get_turn()
        )
    )
    {
        update_move_in_check
        (
            chessboard_turn_ptr->get_turn(),
            check_shared.get()->get_v_check_attack()
        );
    }

    //Pulisco v_check_attack ogni volta che verifico lo scacco
    check_shared.get()->clear_v_check_attack();

    if
    (
        check_shared.get()->handle_check_on_king_knight
        (
            king->get_square(),
            fen_shared.get()->get_piece(),
            chessboard_turn_ptr->get_turn()
        )
    )
    {
        update_move_in_check
        (
            //fen_shared.get()->get_turn_ptr()->get_turn(),
            chessboard_turn_ptr->get_turn(),
            check_shared.get()->get_v_check_attack()
        );
    }
    //Pulisco v_check_attack ogni volta che verifico lo scacco
    check_shared.get()->clear_v_check_attack();

}

void Update_Moves::update_move_in_check
(
    Color team_color,
    std::vector<int> v_attack
)
{
    //std::cout<<"ciao da update_move_in_check\n";
    const auto& piece=fen_shared.get()->get_piece();
    
    //Itero tutto
    for (int i=0; i<64; i++)
    {
        //pulisco il vettore delle mosse per ogni pezzo
        attacked_square.clear();

        //Controllo se il pezzo è giusto...
        if
        (
            piece[i] 
            && 
            piece[i]->get_color()==team_color 
            &&
            !piece[i]->is_king()
        )
        {
            //Itero tutte le mosse legali del pezzo:
            for(int itr_normal_legal_move : piece[i]->get_legal_moves())
            {                
                //Itero tutto il vettore dell'attacco:
                for(int itr_attack : v_attack)
                {                   
                    //Se un vettore di attacco contiene una mossa legale del pezzo allora inserisci:   
                    if(itr_attack == itr_normal_legal_move)
                    {
                        attacked_square.push_back(itr_attack);
                    }
                }
            }
            //Imposto le nuove mosse legali...
            piece[i]->set_legal_moves(attacked_square);
        }
    }
}