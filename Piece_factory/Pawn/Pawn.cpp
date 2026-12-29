#include "Pawn.h"
#include "../../Chess_Engine/FEN/Handle_Fen_String.h"

Pawn::Pawn(int pos, char character)
    :Piece(pos,character)
    {
        
    }

/*Idea: usare attributo al pedone che fa enpasssant   */
bool Pawn::get_is_pawn_enpassant() const
{
    return is_pawn_enpassant;
}

void Pawn::set_is_pawn_enpassant(bool enpassant)
{
    is_pawn_enpassant = enpassant;
}
/*----------------------------------------------------*/
/*---------FUNZIONE VIRTUALE------------------*/
void Pawn::update_legal_moves(std::shared_ptr<Handle_Fen_String> ptr_smart)
{
    std::vector<int> legal_moves={};

    Piece** piece = ptr_smart.get()->get_piece();

    this->handle_movement(piece,legal_moves);
    this->handle_offensive(piece,legal_moves);
    
    set_legal_moves(legal_moves);
}
/*---------FINE FUNZIONE VIRTUALE-------------*/

/*---------FUNZIONI DEL PEDONE-----------------*/
void Pawn::handle_movement(Piece** ptr, std::vector<int>& legal_moves)
{
    //Ovviamente il pedone si può muovere di una casella avanti 
    int directions[2]{8,16};

    /*if(ptr[this->get_square()]->get_square() == 11)
    {
        debug_num = 69;
        std::cout<<"PAWN handle_movement: Ciao dal pedone nero! this->get_square() = "<<this->get_square()<<std::endl;
    }
    else
    {
        debug_num = -1;
    }*/

    //Se il pedone non si è mosso può sfruttare il doppio salto
    int stop_index=get_ismoved() ? 1 : 2;

    /*if(debug_num == 69)
    {
        std::cout<<"stop_index = "<<stop_index<<std::endl;
    }*/

    //Siccome la mia scacchiera parte con 00 la parte superiore
    //allora siccome il bianco parte dal lato inferiore della 
    //scacchiera allora devo sottrarre a un numero già grande 
    int color_team=this->get_color()==WHITE ? -1 : 1;

    //Parto con il ciclo, serve per poter dire se nel quadrato è 
    //presente un pezzo, sennò aggiungi la posizione alle mosse possibili e legali
    /*if(debug_num == 69)
    {
        std::cout<<"color_team = "<<color_team<<std::endl;
        std::cout<<"Entro nel ciclo for..... fino a stop_index = "<<stop_index<<std::endl;
    }*/

    for(int i=0; i<stop_index; i++)
    {
        int square= this->get_square() + directions[i] * color_team;

        /*if(debug_num == 69)
        {
            std::cout<<"square= this->get_square() + directions[i] * color_team"<<std::endl;
            std::cout<<"this->get_square() = "<<this->get_square()<<" directions[i] = "<<directions[i]<<" color_team = "<<color_team<<std::endl;
            std::cout<<"i: "<<i<<" square: "<<square<<std::endl;
        }*/

        if(square>=0 && square<64)
        {
            /*if(debug_num == 69)
            {
                std::cout<<"la casella square è tra: 0<=square<64"<<std::endl;
            }*/
            if(ptr[square]==nullptr)
            {
                /*if(debug_num == 69)
                {
                    std::cout<<"la casella square è nullptr, la aggiungo alle mosse legali :)"<<std::endl;
                }*/
                
                legal_moves.push_back(square);
            }
            else
            {
                /*if(debug_num == 69)
                {
                    std::cout<<"la casella square non è nullptr, esco :( "<<std::endl;
                }*/

                break;
            }
                
        }
    }
    /*if(debug_num == 69)
        std::cout<<"-------------------FINE HANDLE_MOVEMENT------------------------------"<<std::endl;
    */
}

void Pawn::handle_offensive(Piece**ptr, std::vector<int>& legal_moves)
{
    /*if(ptr[this->get_square()]->get_square() == 11)
    {
        debug_num = 96;
        std::cout<<"PAWN handle_offensive: Ciao dal pedone nero! this->get_square() = "<<this->get_square()<<std::endl;
    }*/
    //le due direzioni di attacco
    int directions[2]{7,9};
    
    //Ottengo il colore della squadra
    int color_team= this->get_color()==WHITE? -1 : 1;
    
    /*if(debug_num == 96)
    {
        std::cout<<"color_team = "<<color_team<<std::endl;
        std::cout<<"Entro nel ciclo for per le due direzioni d'attacco...."<<std::endl;
    }*/

    //Ciclo le due direzioni d'attacco:
    for(int i=0; i<2; i++)
    {
        //Inizializzo square come la casella d'attacco
        int square= this->get_square()+directions[i]*color_team;

        /*if(debug_num == 96)
        {
            std::cout<<"i: "<<i<<std::endl;
            std::cout<<"square = this->get_square()+directions[i]*color_team = "<<square<<std::endl;
            std::cout<<"this->get_square() = "<<this->get_square()<<" directions[i] = "<<directions[i]<<" color_team: "<<color_team<<std::endl;
        }*/

        if(square>=0 && square < 64 && abs(this->get_col()- square %8)<=1)
        {
            /*if(debug_num == 96)
            {
                std::cout<<"square è uscito bene"<<std::endl;
            }*/

            if(ptr[square] != nullptr && this->get_color()!=ptr[square]->get_color())
            {
                /*if(debug_num == 96)
                {
                    std::cout<<"in square c'è un pezzo, e il pezzo in square ha colore diverso da questo pezzo in this->get_square() "<<std::endl;
                    std::cout<<"Pusho square nelle legal_moves :) "<<std::endl;
                }*/

                legal_moves.push_back(square);
                this->get_map_path()[directions[i]].push_back(square);

            }
            /*else
            {
                if(debug_num == 96)
                {
                    std::cout<<"Non pusho nel legal_moves lo square...."<<std::endl;
                } 
            }*/
        }
    }
    /*if(debug_num == 96)
        std::cout<<"-------------------FINE HANDLE_OFFENSIVE------------------------------"<<std::endl;
    */
}

void Pawn::get_attack(Piece **board, std::vector<int> &attacked_squares)
{
    int direction = (this->get_color() == WHITE) ? -8 : 8; 

    int attack_offsets[] = {direction - 1, direction + 1};

    for(int offset : attack_offsets)
    {
        int target = this->get_square() + offset;
        
        // Controllo se è fuori dalla scacchiera (verticalmente)
        if(target < 0 || target >= 64) 
            continue;

        // Controllo fondamentale: Il pedone non può "fare il giro" del bordo
        // Se sono sulla colonna H (7) non posso attaccare a destra (colonna 0)
        int current_col = this->get_col();
        int target_col = target % 8;

        if(abs(current_col - target_col) <= 1) 
        {
            // Aggiungo SEMPRE la casella, anche se è vuota!
            // Il Re non può andare lì perché è una "kill zone"
            attacked_squares.push_back(target);
        }
    }
}

void Pawn::handle_en_passant(int square)
{
    //Creo il vettore nuovo che copia shallow le mosse legali
    std::vector<int> v_legal_move = this->get_legal_moves();

    //Aggiungo un nuovo valore nel nuovo vettore
    v_legal_move.push_back(square);

    //Aggiungo alle mosse legali il nuovo vettore
    this->set_legal_moves(v_legal_move);
}
/*-----------FINE FUNZIONI DEL PEDONE---------------*/
