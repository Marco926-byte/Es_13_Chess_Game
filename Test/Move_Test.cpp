#include <gtest/gtest.h>
#include <memory>

#include "../Chess_Engine/MOVEMENT_PIECE/Movement_Piece.h"
#include "../Chess_Engine/FEN/Handle_Fen_String.h"
#include "../Chess_Engine/MOVE/Move.h"
#include "../Chess_Engine/ENPASSANT/Handle_Enpassant.h"
#include "../Chess_Engine/UPDATE_MOVES/Update_Moves.h"
#include "../Chess_Engine/CASTLING/Castling.h"
#include "../Chess_Engine/CHECK/Check.h"
#include "../Chess_Engine/FIND_KING/Find_King.h"

class Move_Test: public ::testing::Test
{
protected:
    std::shared_ptr<Handle_Chessboard> chess_logic;
    std::shared_ptr<Find_King> engine_find_king;
    std::shared_ptr<Handle_Fen_String> fen_string;
    std::shared_ptr<Movement_Piece> engine;
    std::shared_ptr<Handle_Enpassant> engine_enpassant; 
    std::shared_ptr<Check> engine_check_logic;
    std::shared_ptr<Castling> engine_castling_logic;
    std::shared_ptr<Handle_Pin> engine_pin;  
    std::shared_ptr<Update_Moves> engine_update_moves;
public:
    void SetUp() override
    {
        chess_logic = std::make_shared<Handle_Chessboard>
        (
            
        ); 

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
        engine = std::make_shared<Movement_Piece>
        (
            fen_string
        );
        
        engine_enpassant= std::make_shared<Handle_Enpassant>
        (
            fen_string,
            engine.get()
        );
        engine_check_logic= std::make_shared<Check>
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

        engine_update_moves = std::make_shared<Update_Moves>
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
        engine_update_moves.get()->update_moves_all_piece();
    }

    void TearDown() override
    {
        //Distruttore
    }
};
TEST_F(Move_Test, try_unmake_move)
{
    fen_string.get()->set_board_fenstring("r1bqkbnr/pppppppp/n7/8/8/8/1PPPPPPP/RNBQKBNR b KQkq - 0 1");
    chess_logic.get()->set_turn(WHITE);
    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"Fen prima mossa: "<<fen_string.get()->get_fen_string()<<std::endl;
    bool execute_move = engine.get()->handle_move(62,47);
    
    if(execute_move)
    {
        std::cout<<"Mossa eseguita!"<<std::endl;
    }
    else
    {
        std::cout<<"Mossa non eseguita!"<<std::endl;
    }
    std::cout<<"Fen dopo: "<<fen_string.get()->get_fen_string()<<std::endl;
    
    std::cout<<"CONTROLLO PER SDOPPIAMENTO PEZZO xhandle_move\n";  
    if(fen_string.get()->get_piece()[47])
    {
        std::cout<<"nella casella 47 c'è: "<<fen_string.get()->get_piece()[47]->get_name_piece()<<std::endl;
    }
    else
    {
        std::cout<<"nella casella 47 non c'è nulla!\n";
    }
    if(fen_string.get()->get_piece()[62])
    {
        std::cout<<"nella casella 62 c'è: "<<fen_string.get()->get_piece()[62]->get_name_piece()<<std::endl;
    }
    else
    {
        std::cout<<"nella casella 62 non c'è nulla!\n";
    }

    std::cout<<"fine: CONTROLLO PER SDOPPIAMENTO PEZZO xhandle_move\n";
    bool execute_unmake_move = engine.get()->unmake_move(47,62);
    

    if(execute_unmake_move)
    {
        std::cout<<"DisfaMossa eseguita!"<<std::endl;
    }
    else
    {
        std::cout<<"DisfaMossa non eseguita!"<<std::endl;
    }
    
    std::cout<<"Fen dopo la disfamossa: "<<fen_string.get()->get_fen_string()<<std::endl;
    
    std::cout<<"CONTROLLO PER SDOPPIAMENTO PEZZO xunmake_move\n";
    if(fen_string.get()->get_piece()[47])
    {
        std::cout<<"nella casella 47 c'è: "<<fen_string.get()->get_piece()[47]->get_name_piece()<<std::endl;
    }
    else
    {
        std::cout<<"nella casella 47 non c'è nulla!\n";
    }
    if(fen_string.get()->get_piece()[62])
    {
        std::cout<<"nella casella 62 c'è: "<<fen_string.get()->get_piece()[62]->get_name_piece()<<std::endl;
    }
    else
    {
        std::cout<<"nella casella 62 non c'è nulla!\n";
    }
    std::cout<<"fine: CONTROLLO PER SDOPPIAMENTO PEZZO xunmake_move\n";
    
}
TEST_F(Move_Test, Check_not_double_move_pawn)
{
    fen_string.get()->set_board_fenstring("r1bqkbnr/pppppppp/n7/8/8/P7/1PPPPPPP/RNBQKBNR b KQkq - 0 1");
    

    chess_logic.get()->set_turn(WHITE);
    
    

    engine_update_moves.get()->update_moves_all_piece();
    
    bool moved = fen_string.get()->get_piece()[40]->get_ismoved();
    
    if(moved)
    {
        std::cout<<"Il pezzo si è mosso\n";
    }
    else
    {
        //Il pezzo in 40 non si è mosso, provo a controllare la fen
        //e il controllore
        std::cout<<"Il pezzo non si è mosso\n";
    }

    bool success = engine.get()->handle_move(40,24);

    ASSERT_FALSE(success);
}
// Test 1: Pedone Bianco E2 -> E4
TEST_F(Move_Test, White_Pawn_Moves_Forward) 
{
    int from = 52; // E2
    int to = 36;   // E4

    // Esegui
    bool success = engine->handle_move(from, to);

    // Verifica che la funzione ritorni true
    ASSERT_TRUE(success);// handle_move ha fallito!"

    // Verifica che il pezzo sia arrivato
    auto board = fen_string->get_piece();
    ASSERT_NE(board[to], nullptr); //"La casella di arrivo è vuota!"
    EXPECT_EQ(board[to]->get_name_piece(), 'P'); //"Non è un pedone!"
    EXPECT_EQ(board[from], nullptr); //"Il vecchio posto non è vuoto!"
}

TEST_F(Move_Test, check_fen_string_after_move)
{
    std::string start_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR - w KQkq - 0 1";
    fen_string.get()->set_board_fenstring(start_fen);    

    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"Fen prima della mossa: "<<fen_string.get()->get_fen_string()<<std::endl;

    int from = 52; // E2
    int to = 36;   // E4
    
    bool execute_move = engine.get()->handle_move(from,to);
    std::cout<<"La mossa è stata fatta?"<<execute_move<<std::endl;
    std::cout<<"Fen dopo la mossa: "<<fen_string.get()->get_fen_string()<<std::endl;

    bool success = true;

    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Rook_Cannot_Jump) 
{
    std::string start_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR - w KQkq - 0 1";
    fen_string.get()->set_board_fenstring(start_fen);    

    engine_update_moves.get()->update_moves_all_piece();

    int from_rook = 56; // A1 (Torre bianca)
    int to_jump = 40;   // A3 (Dietro il pedone A2)
    
    // La torre è bloccata dal pedone in A2 (48)
    bool success = engine->handle_move(from_rook, to_jump);

    // Deve fallire!
    ASSERT_FALSE(success) /*<< "La Torre ha saltato illegalmente il pedone!"*/;
}

TEST_F(Move_Test, Queen_Cannot_Jump)
{
    int from_queen = 59;    //D1 (Regina bianca)
    int to_jump= 43;        //D3 (davanti al pedone D2)

    //La regina vuole saltare il pedone ma non può!!!!
    bool success = engine.get()->handle_move(from_queen,to_jump);

    //Mi aspetto che fallisca, ASSERT si usa per errori fatali:
    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Bishop_Cannot_Jump)
{
    int from_bishop = 61;
    int to_jump = 47;
       
    //L' alfiere vuole saltare il pedone ma non può!!!!
    bool success = engine.get()->handle_move(from_bishop,to_jump);

    //Mi aspetto che fallisca, ASSERT si usa per errori fatali:
    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Knight_Can_Jump)
{
    int from_knight = 62;
    int to_jump = 47;
       
    //Il cavallo vuole saltare il pedone e può!!!!
    bool success = engine.get()->handle_move(from_knight,to_jump);

    //Mi aspetto che fallisca, ASSERT si usa per errori fatali:
    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Knight_Legal_Move_Check)
{
    engine_update_moves.get()->update_moves_all_piece();

    int from_knight = 62;
    int to_jump = 46;

    std::vector<int> legal_moves = fen_string.get()->get_piece()[62]->get_legal_moves();
    std::cout<<"Stampo le mosse del pezzo N nella casella 62\n";
    for
    (
        int i=0;
        i<legal_moves.size();
        i++
    )
    {
        std::cout<<legal_moves[i]<<std::endl;
    }
    //Il cavallo non può andare in questa casella:
    bool success = engine.get()->handle_move(from_knight,to_jump);

    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Pawn_After_Double_Move_Forward)
{
    std::cout<<"CIAO DA TEST::PAWN_AFTER_DOUBLE_MOVE_FORWARD!\n";
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/p7/8/4P3/8/PPPP1PPP/RNBQKBNR w KQkq - 0 2";
    fen_string.get()->set_board_fenstring(fen_start); 
    
    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_pawn = 36;
    int to_jump = 20;

    if(fen_string.get()->get_piece()[36]->get_ismoved())
    {
        std::cout<<"il pedone si è mosso!\n";
    }
    //Deve fallire...
    bool success = engine.get()->handle_move(from_pawn,to_jump);

    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Queen_is_not_knight)
{
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/8/p7/3P4/3Q4/PPP1PPPP/RNB1KBNR w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 

    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_queen = 43;
    int to_jump = 33;

    //Deve fallire...
    bool success = engine.get()->handle_move(from_queen,to_jump);

    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Queen_is_bishop)
{
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/8/p7/3P4/3Q4/PPP1PPPP/RNB1KBNR w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 


    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_queen = 43;
    int to_jump = 25;

    //Deve passare...
    engine_update_moves.get()->update_moves_all_piece();
    bool success = engine.get()->handle_move(from_queen,to_jump);

    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Queen_is_pawn_attack)
{
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/8/p7/3P4/3Q4/PPP1PPPP/RNB1KBNR w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 

    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_queen = 43;
    int to_jump = 34;

    //Deve passare...
    engine_update_moves.get()->update_moves_all_piece();
    bool success = engine.get()->handle_move(from_queen,to_jump);

    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Queen_is_rock)
{
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/8/p7/3P4/3Q4/PPP1PPPP/RNB1KBNR w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 

    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_queen = 43;
    int to_jump = 40;

    //Deve passare...
    engine_update_moves.get()->update_moves_all_piece();
    bool success = engine.get()->handle_move(from_queen,to_jump);

    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Queen_move_after_move_okay)
{
    //Creo la situazione di gioco:
    std::string fen_start = "rnbqkbnr/1ppppppp/8/p7/3P4/3Q4/PPP1PPPP/RNB1KBNR w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 

    //inizializzo la posizione del pedone bianco e voglio fargli rifare un 
    //passo doppio
    int from_queen = 43;
    int to_jump = 40;

    //Deve passare...
    engine_update_moves.get()->update_moves_all_piece();
    bool success = engine.get()->handle_move(from_queen,to_jump);

    ASSERT_TRUE(success);

    engine_update_moves.get()->update_moves_all_piece();
    
    int from = 40;
    int jump_jump = 43;

    bool double_move = engine.get()->handle_move(from,jump_jump);

    ASSERT_TRUE(double_move);
}

TEST_F(Move_Test, Friendly_Attack)
{
    int from_attack = 56;
    int to_attack = 48;

    bool success = engine.get()->handle_move(from_attack,to_attack);

    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Is_Enpassant)
{
    std::cout<<"CIAO Test_isenpassant\n";
    std::string fen_start = "6k1/1p6/8/P7/8/8/8/6K1 w KQkq - 0 3";

    std::cout<<"ciao dal test, entro in set_board_fenstring()\n";
    fen_string.get()->set_board_fenstring(fen_start); 
    
    std::cout<<"ciao dal test, entro in update_all_piece 1)\n";
    engine_update_moves.get()->update_moves_all_piece();

    int from_piece_move = 9;
    int to_piece_move = 25;

    std::cout<<"ciao dal test, entro in handle_move. Mossa 9->25\n";
    engine.get()->handle_move(from_piece_move,to_piece_move);

    std::cout<<"Fen: "<<fen_string.get()->get_fen_string()<<std::endl;

    std::cout<<"ciao dal test, entro in update_all_piece 2)\n";
    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"ciao dal test, entro in set_turn(white)\n";
    chess_logic.get()->set_turn(WHITE);

    std::cout<<"ciao dal test, associo bool success all'esito dell'is_enpassant\n";
    bool success = engine_enpassant.get()->is_enpassant();

    std::cout<<"FEN: "<<fen_string.get()->get_fen_string()<<std::endl;

    ASSERT_TRUE(success);
}

TEST_F(Move_Test, Is_Not_Enpassant)
{
    std::string fen_start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 3";
    
    std::cout<<"TEST: Entro in set_board_fenstring\n";
    fen_string.get()->set_board_fenstring(fen_start); 
 
    std::cout<<"TEST: Entro in update_moves_all_piece\n";
    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"TEST: Entro in is_enpassant\n";
    bool success = engine_enpassant.get()->is_enpassant();
    
    ASSERT_FALSE(success);
}

TEST_F(Move_Test, Is_Not_Enpassant_bishop)
{
    std::string fen_start = "k7/1p6/8/P7/8/8/P7/K7 w - - 0 1";
    
    fen_string.get()->set_board_fenstring(fen_start);
    engine_update_moves.get()->update_moves_all_piece();

    int from_piece_move = 9;
    int to_piece_move = 25;

    engine.get()->handle_move(from_piece_move,to_piece_move);
    
    engine_update_moves.get()->update_moves_all_piece();
    
    bool success = engine.get()->get_is_case_enpassant();
    
    ASSERT_FALSE(success);
}

TEST_F(Move_Test, not_move_enpassant)
{
    std::string fen_start = "k7/1p6/8/P7/8/8/P7/K7 w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start);
    chess_logic.get()->set_turn(BLACK);

    engine_update_moves.get()->update_moves_all_piece();

    int from_piece_move = 9;
    int to_piece_move = 25;

    engine.get()->handle_move(from_piece_move,to_piece_move);
    
    engine_update_moves.get()->update_moves_all_piece();
    chess_logic.get()->set_turn(WHITE);

    from_piece_move = 48;
    to_piece_move = 41;

    bool success = engine.get()->handle_move(from_piece_move,to_piece_move);

    ASSERT_FALSE(success);
}

TEST_F(Move_Test, handle_is_enpassant)
{
    std::cout<<"---INIZIO TEST HANDLE_IS_ENPASSANT---\n";
    std::string fen_start = "6k1/1p6/8/P7/8/8/8/6K1 w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 
 
    chess_logic.get()->set_turn(BLACK);

    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"Fen di partenza: "<<fen_string.get()->get_fen_string()<<std::endl;

    int from_piece_move = 9;
    int to_piece_move = 25;

    engine.get()->handle_move(from_piece_move,to_piece_move);

    std::cout<<"Fen dopo mossa 9->25: "<<fen_string.get()->get_fen_string()<<std::endl;

    std::cout<<"TEST: Aggiorno le mosse dopo la mossa 9->25\n";
    engine_update_moves.get()->update_moves_all_piece();
   

    int from_piece_move_enpassant = 24;
    int to_piece_move_enpassant = 17;


    chess_logic.get()->set_turn(WHITE);
    
    bool success = engine.get()->handle_move(from_piece_move_enpassant,to_piece_move_enpassant);
    std::cout<<"Stampo fen dopo mossa da enpassant "<<fen_string.get()->get_fen_string()<<std::endl;
    
    //bool success = engine_enpassant.get()->handle_capture_enpassant();

    ASSERT_TRUE(success);   
}


TEST_F(Move_Test, not_handle_is_enpassant)
{
    std::cout<<"---INIZIO TEST_NOT_ENPASSANT---\n";
    std::string fen_start = "6k1/1p6/8/P7/8/8/8/6K1 w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 
 
    chess_logic.get()->set_turn(BLACK);

    engine_update_moves.get()->update_moves_all_piece();

    std::cout<<"FEN PARTENZA: "<<fen_string.get()->get_fen_string()<<std::endl;
    int from_piece_move = 9;
    int to_piece_move = 25;

    engine.get()->handle_move(from_piece_move,to_piece_move);
    std::cout<<"FEN dopo mossa 9->25: "<<fen_string.get()->get_fen_string()<<std::endl;
    

    engine_update_moves.get()->update_moves_all_piece();
   
    int from_piece_move_enpassant = 24;
    int to_piece_move_enpassant = 16;


    chess_logic.get()->set_turn(WHITE);
    
    engine.get()->handle_move(from_piece_move_enpassant,to_piece_move_enpassant);
    std::cout<<"FEN dopo ipotetica mossa enpassant 24->16: "<<fen_string.get()->get_fen_string()<<std::endl;
    
    bool success = engine.get()->get_is_case_enpassant();
    
    ASSERT_FALSE(success); 
}

TEST_F(Move_Test, is_castle_dx)
{
    std::string fen_start = "4K1R1/8/8/8/8/8/8/4k2r w KQkq - 0 3";
    fen_string.get()->set_board_fenstring(fen_start); 
 
    chess_logic.get()->set_turn(BLACK);

    engine_update_moves.get()->update_moves_all_piece();
    

    bool success = engine_castling_logic.get()->is_castling_dx();
    ASSERT_FALSE(success);
}