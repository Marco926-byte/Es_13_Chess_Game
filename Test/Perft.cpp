#include <gtest/gtest.h>
#include <memory>

#include "../Chess_Engine/MOVEMENT_PIECE/Movement_Piece.h"
#include "../Chess_Engine/FEN/Handle_Fen_String.h"
#include "../Chess_Engine/MOVE/Move.h"
#include "../Chess_Engine/UPDATE_MOVES/Update_Moves.h"
#include "../Chess_Engine/ENPASSANT/Handle_Enpassant.h"

class Perft: public ::testing::Test
{
protected:
    std::shared_ptr<Handle_Chessboard> chess_logic;
    std::shared_ptr<Find_King> engine_find_king;
    std::shared_ptr<Handle_Fen_String> fen_string;
    std::unique_ptr<Movement_Piece> engine;
    std::shared_ptr<Handle_Enpassant> engine_enpassant;
    std::shared_ptr<Check> engine_check_logic;  
    std::shared_ptr<Castling> engine_castling_logic;
    std::shared_ptr<Handle_Pin> engine_pin;
    std::unique_ptr<Update_Moves> engine_update_moves;
public:
    void SetUp() override
    {
        chess_logic = std::make_shared<Handle_Chessboard>
        (
            
        );
        chess_logic.get()->set_turn(WHITE);

        engine_find_king= std::make_shared<Find_King>
        (
            
        );

        //Inizializzo la fen:
        fen_string = std::make_shared<Handle_Fen_String>
        (
            chess_logic.get(),
            engine_find_king
        );

        std::string start_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR - w KQkq - 0 1";
        fen_string.get()->set_board_fenstring(start_fen);
        
        //Inizializzo il motore delle mosse:
        engine = std::make_unique<Movement_Piece>
        (
            fen_string
        );
        
        engine_enpassant = std::make_shared<Handle_Enpassant>
        (
            fen_string,
            engine.get()
        );

        engine_check_logic = std::make_shared<Check>
        (

        );

        engine_castling_logic = std::make_shared<Castling>
        (
            fen_string,
            engine.get(),
            engine_check_logic,
            chess_logic.get(),
            engine_find_king
        );

        engine_pin = std::make_shared<Handle_Pin>
        (
            engine_find_king,
            engine_check_logic
        );

        engine_update_moves = std::make_unique<Update_Moves>
        (
            fen_string,
            engine_pin,
            engine_enpassant,
            engine.get(),
            engine_find_king,
            engine_check_logic,
            chess_logic.get(),
            engine_castling_logic
        );
    }

    int pert_test
    (
        int depth = 0,
        Color playing_color = WHITE
    )
    {
        if(depth == 0)
        { 
            return 1;
        }

        engine_update_moves.get()->update_moves_all_piece();

        /*--- INIZIALIZZAZIONE LISTA DELLE MOSSE: ---*/
        std::map<int,std::vector<int>> m_piece_move;
        std::vector<int> moves;

        for(int i =0; i<64; i++)
        {
            if
            (
                fen_string.get()->get_piece()[i] 
                && 
                fen_string.get()->get_piece()[i]->get_color()==playing_color
            )
            {                
                moves = fen_string.get()->get_piece()[i]->get_legal_moves();

                if(moves.size()>0)
                {
                    m_piece_move[fen_string.get()->get_piece()[i]->get_square()]= moves;
                }                                                                                       
            }
        }

        //std::cout<<"La fen è: "<<fen_string.get()->get_fen_string()<<std::endl;

        int number_position = 0;
        Color next_turn;
        
        for(auto move : m_piece_move)
        {
            int start_square_piece = move.first;
    
            for(auto i: move.second)
            {
                //1) Salvo lo stato:
                std::string fen_saved = fen_string.get()->get_fen_string();
                
                if(chess_logic.get()->get_turn()==WHITE)
                {
                    next_turn = BLACK;
                }
                else
                {
                    next_turn = WHITE;
                }

                //2) Faccio la mossa e cambio turno:
                bool execute_move = engine.get()->handle_move(start_square_piece,i);
                chess_logic.get()->set_turn(next_turn);
                
                //3) Ricorsione, accumulo i risultati:
                number_position+= pert_test(depth-1,next_turn);

                //4) Cancella la mossa pk non ci sono più mosse da fare:
                fen_string.get()->set_board_fenstring(fen_saved);
                chess_logic.get()->set_turn(playing_color);
            }
        }
        return number_position;
    }      

    int perft_debug = 0;

    int divide
    (
        int depth,
        int initial_depth,
        Color playing_color
    )
    {
        if(depth==0)
        {
            return 1;
        }

        chess_logic.get()->set_turn(playing_color);
        
        engine_update_moves.get()->update_moves_all_piece();
    
        std::map<int,std::vector<int>> m_piece_move;

        //REGISTRO TUTTE LE MOSSE LEGALI DISPONIBILI
        for(int i =0; i<64; i++)
        {
            if
            (
                fen_string.get()->get_piece()[i] 
                && 
                fen_string.get()->get_piece()[i]->get_color()==playing_color
            )
            {                
                std::vector<int> moves = 
                fen_string.get()->get_piece()[i]->get_legal_moves();

                if(moves.size()>0)
                {
                    m_piece_move
                    [
                        fen_string.get()->get_piece()[i]->get_square()
                    ]= moves;
                }                    
            }
        }

        int number_position = 0;
        Color next_turn;
        
        for(auto move : m_piece_move)
        {
            
            int start_square_piece = move.first;
    
            for(auto i: move.second)
            {  
                //Importante variabile per gestire se è mosso oppure no
                bool is_moved;
                bool is_enpassant_divide;

                if(chess_logic.get()->get_turn()==WHITE)
                {
                    next_turn = BLACK;
                }
                else
                {                
                    next_turn = WHITE;                
                }
                
                //Imposto il turno di gioco
                chess_logic.get()->set_turn(playing_color);

                if(fen_string.get()->get_piece()[start_square_piece])
                {
                    is_moved = fen_string.get()->get_piece()[start_square_piece]->get_ismoved();
                }

                //Eseguo la mossa
                bool execute_move = engine.get()->handle_move(start_square_piece,i);
                
                if(!execute_move)
                {
                    if(fen_string.get()->get_piece()[start_square_piece])
                        std::cout<<(fen_string.get()->get_piece()[start_square_piece]->get_ismoved() ? "SI È MOSSO" : "NON SI È MOSSO")<<std::endl;
                    std::cout<<"depth = "<<depth<<std::endl;
                    std::cout<<"fen: "<<fen_string.get()->get_fen_string()<<std::endl;
                    std::cout<<"MOSSA NON FATTA!! da: "<<start_square_piece<<" a: "<<i<<std::endl;
                    std::cout<<"-----------------------------\n";
                    continue;
                }

                //Registro il pezzo eventualmente catturato 
                char capture_piece = engine.get()->get_piece_capture();
                
                //Stampo mossa depth 2 futura
                if(depth == initial_depth+1)
                {
                    std::cout<<start_square_piece<<" --> "<<i<<std::endl;
                }
                
                //Cambio turno e aggiorno le mosse legali per tutti i pezzi
                chess_logic.get()->set_turn(next_turn);
                
                engine_update_moves.get()->update_moves_all_piece();

                
                //3) Effettuo ricorsione 
                number_position += divide(depth-1,initial_depth, next_turn);
                
                engine.get()->set_piece_capture(capture_piece);
                engine_enpassant.get()->set_is_enpassant(is_enpassant_divide);
                
                //4) torno indietro            
                bool is_capture_case = engine.get()->unmake_move(i,start_square_piece);

                if(fen_string.get()->get_piece()[start_square_piece])
                {
                    fen_string.get()->get_piece()[start_square_piece]->set_ismoved(is_moved);
                    fen_string.get()->get_piece()[start_square_piece]->set_square(start_square_piece);
                }
                
                if(!is_capture_case)
                {
                    fen_string.get()->get_piece()[i]=nullptr;
                }

                chess_logic.get()->set_turn(playing_color);

                engine_update_moves.get()->update_moves_all_piece();        
            }
        }
        if(depth==initial_depth)
        {
            std::cout<<"Numero totale di mosse: "<<number_position<<std::endl;
            std::cout<<"-----------------------------------------\n";
        }
        return number_position;
    }

    void TearDown() override
    {
        //Distruttore
    }
};



TEST_F(Perft, Perft_deep_start_white)
{
    engine_update_moves.get()->update_moves_all_piece();
    chess_logic.get()->set_turn(WHITE);

    int legal_moves_white = 0;
    bool success = false;

    for (int i = 0; i < 64; i++)
    {
        if 
        (
            fen_string.get()->get_piece()[i] 
            &&
            fen_string.get()->get_piece()[i]->get_color()==WHITE
        )
        {
            legal_moves_white += fen_string.get()->get_piece()[i]->get_legal_moves().size(); 
        }        
    }

    std::cout<<"legal_moves_white: "<<legal_moves_white<<std::endl;
    std::cout<<"fen_string: "<<fen_string.get()->get_fen_string()<<std::endl;

    int total_moves_in_deap_zero = 20;

    if(legal_moves_white == total_moves_in_deap_zero)
    {
        success = true;    
    }
    ASSERT_TRUE(success);
}

TEST_F(Perft, Perft_deep_start_black)
{
    engine_update_moves.get()->update_moves_all_piece();
    
    chess_logic.get()->set_turn(BLACK);

    int legal_moves_black = 0;
    bool success = false;

    for (int i = 0; i < 64; i++)
    {
        if 
        (
            fen_string.get()->get_piece()[i] 
            &&
            fen_string.get()->get_piece()[i]->get_color()==WHITE
        )
        {
            legal_moves_black += fen_string.get()->get_piece()[i]->get_legal_moves().size(); 
        }        
    }
    
    std::cout<<"legal_moves_black: "<<legal_moves_black<<std::endl;
    std::cout<<"fen_string: "<<fen_string.get()->get_fen_string()<<std::endl;

    int total_moves_in_deap_zero = 20;

    if(legal_moves_black == total_moves_in_deap_zero)
    { 
        success = true;    
    }
    ASSERT_TRUE(success);
}

//Profondità 1: 20
TEST_F(Perft, Divide_test_deep_1)
{
    bool success = false;
    int pertf = divide(1,0,WHITE);

    if(pertf == 20)
    {
        success = true;       
    }
    ASSERT_TRUE(success);
}

TEST_F(Perft, Divide_test_deep_2)
{
    bool success = false;
    int pertf = divide(2,1,WHITE);

    if(pertf == 400)
    {
        success = true;       
    }
    ASSERT_TRUE(success);
}
//Profondità 3: 8902
TEST_F(Perft, Divide_test_depth_3)
{
    engine_update_moves.get()->update_moves_all_piece();
    
    //int pertf = divide(3,2,BLACK);
    int pertf = divide(3,2,WHITE);
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<pertf<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
    
    bool success;
    
    if(pertf == 8902)
    {
        success = true;
    }
    else
    {
        success = false;
    }
    
    ASSERT_TRUE(success);
}

//Profondità 4: 197281
TEST_F(Perft, Divide_test_depth_4)
{
    engine_update_moves.get()->update_moves_all_piece();
    
    std::cout<<"Fen di partenza: "<<fen_string.get()->get_fen_string()<<std::endl;

    int pertf = divide(4,3,WHITE);
    
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<pertf<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
    
    bool success;
    if(pertf == 197281)
    {
        success = true;
    }    
    else
    {
        success = false;
    }
    
    ASSERT_TRUE(success); //Stampo: 197702
}

TEST_F(Perft, Perft_divide_debug_3)
{
    //PROBLEMA e7e5 problema conteggio depth 1 da depth 3
    std::string fen = "r1bqkbnr/pppppppp/2n5/8/8/P7/1PPPPPPP/RNBQKBNR b KQkq - 0 1";
    fen_string.get()->set_board_fenstring(fen);   

    engine_update_moves.get()->update_moves_all_piece();
    bool success = false;
    int pertf = divide(3,2,BLACK);
    
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<pertf<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
    
    ASSERT_FALSE(success);
}

TEST_F(Perft, Divide_doubleknight)
{
    std::string fen = "3pkp2/3p1p2/2np1p2/3p1p2/3p1p2/3p1p2/3p1p2/3P1P1K w - - 0 1";
    fen_string.get()->set_board_fenstring(fen);
    engine_update_moves.get()->update_moves_all_piece();
    
    bool success = false;
    int pertf = divide(3,2,BLACK);
    
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<pertf<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
    
    ASSERT_FALSE(success);
}


TEST_F(Perft, Divide_handle_capture)
{
    //MOSSA da: a3(40) a: b2: (49)
    //problema w perft 1 6pk/6p1/6pP/6P1/1p6/pP6/KP6/1P6 w - - 0 1
    //stato base partenza: 6p1/6pk/6pP/6P1/1p6/pP6/KP6/1P6 b - - 0 1
    std::string fen = "6p1/6pk/6pP/6P1/1p6/pP6/KP6/1P6 b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);
    engine_update_moves.get()->update_moves_all_piece();
    
    bool success = false;
    int pertf = divide(2,1,BLACK);
    
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<pertf<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
    
    ASSERT_FALSE(success);
}

TEST_F(Perft, capire_divide)
{
    std::string fen = "r1bqkbnr/1ppppppp/2n5/p7/8/P7/1PPPPPPP/RNBQKBNR w KQkq - 0 1";
    fen_string.get()->set_board_fenstring(fen);   

    engine_update_moves.get()->update_moves_all_piece();
    
    int a = divide(2,1,WHITE);
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------"<<std::endl;
}

TEST_F(Perft, debug_pawn_is_moved)
{
    std::string fen = "1p4pk/1P4p1/1P4p1/1P4p1/1P4p1/1P4p1/1P1P2p1/KP4P1 w - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(3,2,WHITE);
    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";    
}

TEST_F(Perft, debug_enpassant)
{
    //DA DEBUGGARE PROBLEMATICA
    std::string fen = "k7/5p2/8/6P1/2p5/8/3P4/7K b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(3,2,BLACK);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";        
}

TEST_F(Perft, enpassant_test_forzabro)
{
    std::string fen = "kn6/1p1p2p1/pPpP1p2/P1P2P2/1p3p1p/1P2pPpP/P3P1P1/6NK b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(3,2,BLACK);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";        

}

TEST_F(Perft, enpassant_test_forzabro2)
{
    std::string fen = "kn6/1p1p1p2/pPpP4/P1P3P1/5p1p/4pPpP/4P1P1/6NK b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(3,2,BLACK);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}

TEST_F(Perft, Perft_divide_debug_3_error_pawn)
{
    //Problema pedone mosso in realtà non mosso...
    //Debug: in setfenstring inserisci un controllo e guarda se il pedone parte
    //dalla sua casella di partenza

    std::string fen = "r1bqkbnr/pppppppp/2n5/8/8/P7/1PPPPPPP/RNBQKBNR w KQkq - 0 1";
    fen_string.get()->set_board_fenstring(fen);  
    
    bool success = false;
    int pertf = divide(1,0,WHITE);

    ASSERT_FALSE(success);
}

// 
//C2->C3
TEST_F(Perft, Perft_debug_4_c2c3_perft3_black)
{
    std::string fen = "rnbqkbnr/pppppppp/8/8/8/2P5/PP1PPPPP/RNBQKBNR b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(3,2,BLACK);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}

TEST_F(Perft, Perft_4_c2c3d7d6_perft2_white)
{
    std::string fen = "rnbqkbnr/ppp1pppp/3p4/8/8/2P5/PP1PPPPP/RNBQKBNR w - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(2,1,WHITE);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}

TEST_F(Perft, Perft_4_c2c3d7d6d1a4_perft1_black)
{
    std::string fen = "rnbqkbnr/ppp1pppp/3p4/8/Q7/2P5/PP1PPPPP/RNB1KBNR b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(1,0,BLACK);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}


TEST_F(Perft, Perft_4_c2c3b8a6_perft2_white)
{
    std::string fen = "r1bqkbnr/pppppppp/n7/8/8/2P5/PP1PPPPP/RNBQKBNR w - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(2,1,WHITE);

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}

//DA DEBUGGARE: 
//a DEVE essere 18, problema pinnare il pedone pk sotto attacco regina 
TEST_F(Perft, Perft_4_c2c3b8a6d1a4_perft1_black)
{
    std::cout<<"INIZIO TEST c2c3b8a6d1a4.....\n";
    std::string fen = "3pkp2/3p1p2/p4P2/P1p5/Q1P5/PP1p1p2/P2P1P2/3PKP2 b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(1,0,BLACK);  //DEVE TORNARE 0

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n";
}

TEST_F(Perft, Perft_c2c3b8a6d1a4_multiple_attack_black)
{
    std::string fen = "8/p6p/P1ppp2P/R1pkp2R/P6P/2PPP3/8/4K3 b - - 0 1";
    fen_string.get()->set_board_fenstring(fen);

    engine_update_moves.get()->update_moves_all_piece();
    int a = divide(1,0,BLACK);  //DEVE TORNARE 0

    std::cout<<"---------------------------------\n";
    std::cout<<"| Nodi trovati: "<<a<<"             |"<<std::endl;
    std::cout<<"---------------------------------\n"; 
}


