#include<iostream>
#include"../include/board.hpp"
char switch_turn(char turn){
       if(turn=='w'){
            turn='b';
        }else{
            turn='w';
    }
    return turn;
}
int main(){
    unsigned int height = 600;
    unsigned int width = 600;
    unsigned int window_height = 625;
    unsigned int window_width = 900;
    char p;
    int notations_size=0;
    int scrolloffset=0;
    int items =10;
    int init_x,init_y,final_x,final_y;
    int gap_x=200;
    int gap_y=100;
    sf::Vector2f mousepos;
    bool promotion = false;
    bool seleted = false;
    char turn = 'w';
    int promoting_piece;
    int promoting_pawn_x;
    int promoting_pawn_y;
    sf::RenderWindow window(sf::VideoMode({window_width,window_height}),"chess");
    
    window.setPosition({gap_x, gap_y});
    board chess(window, height, width);
    std::vector<std::vector<int>> postions;

    while(window.isOpen())
    {
        

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()){
                window.close();
                break;
                
            
            }
            
            if(event->is<sf::Event::MouseButtonPressed>() && promotion){
                promotion=false;
                mousepos = sf::Vector2f(sf::Mouse::getPosition(window));
                promoting_piece= mousepos.x/(chess.getcellsizex());
                chess.pawn_promotion(promoting_pawn_x,promoting_pawn_y,promoting_piece,turn);
                turn = switch_turn(turn);
                



            }

            if(event->is<sf::Event::MouseButtonPressed>() && seleted){
                seleted = false;
                chess.unselect();
                mousepos = sf::Vector2f(sf::Mouse::getPosition(window));
                final_x= mousepos.x/(chess.getcellsizex());
                final_y = mousepos.y/(chess.getcellsizex());
                if(final_x>7 || final_y>7 || final_x<0 || final_y<0){
                    seleted = false;
                    continue;
                    
                }
                if(chess.is_valid_move(init_x,init_y,final_x,final_y,p) && !chess.leaves_on_check(init_x,init_y,final_x,final_y,p,turn)){

                    chess.setpiece(init_x,init_y,final_x,final_y,p,turn);
                    if(chess.can_promote(final_y,p)){
                    promoting_pawn_x=final_x;
                    promoting_pawn_y=final_y;

                    promotion = true;
                    continue;
                }
                
                turn =switch_turn(turn);

                                        

                    chess.undoter(true);
                    chess.converter_finalise();

                    chess.get_king();
                    if(chess.check_mate(turn)){
                        window.close();
                    }
                    if(chess.stalemate(turn)){
                        std::cout<<"STALEMATEEEEEE";
                    }
                    //chess.print_all_moves_on_board(turn);
                    
                     notations_size= chess.get_notation_size();
                    //chess.print_moved_pieces();
                   
                }
   
            }
            else if (event->is<sf::Event::MouseButtonPressed>()){
                mousepos = sf::Vector2f(sf::Mouse::getPosition(window));
                init_x = mousepos.x/(chess.getcellsizex());
                init_y = mousepos.y/(chess.getcellsizex());
                if(init_x >7 || init_y > 7 || init_x < 0 || init_y < 0){ 
                std::cout<<"x: "<<mousepos.x<<" y: "<<mousepos.y<<std::endl;
                    if(mousepos.x> 640 && mousepos.y >550 &&  mousepos.x< 710 && mousepos.y<575 ){
                        chess.undo_move();
                        turn = switch_turn(turn);
                        std::cout<<"calling undo\n";
                        continue;
                    }
                    else if(mousepos.x> 735 && mousepos.y >550 &&  mousepos.x< 815 && mousepos.y<575 ){
                        chess.reset_move();
                    }

                    continue;

                }
                p= chess.getpiece(init_x,init_y);
                if(turn=='w' && std::islower((p)) || (turn=='b' && std::isupper(p))){
                    chess.select(init_x,init_y);
                    seleted = true;

                    postions =chess.allowedpos(init_x,init_y,p,turn);
                    chess.undoter(false);

                    

                }
               
            }else if(auto scroll= event->getIf<sf::Event::MouseWheelScrolled>() ){
                if(scroll->delta <0)scrolloffset++;
                if(scroll->delta >0)scrolloffset--;
                if(scrolloffset<0) scrolloffset=0;
                else if(scrolloffset > (int)notations_size-10) scrolloffset= (int)notations_size;
              std::cout<<scrolloffset<<std::endl;

            }else if(event->is<sf::Event::KeyPressed>()){
                chess.print_all_moves_on_board(turn);
                auto sm=chess.random_move_select();
                chess.setpiece(sm.from_x,sm.from_y,sm.to_x,sm.to_y,sm.p,sm.turn);
                chess.undoter(true);
                turn=switch_turn(turn);

            }

             
        }

        window.clear(sf::Color(25, 35, 33));
        
        chess.draw(window);
        chess.draw_piece(window);
        chess.draw_allowedpostions(window,postions);
        chess.draw_menu(window,gap_x,gap_y);
        chess.draw_rol_col(window);
        chess.draw_notations(window,scrolloffset,items);
        chess.promotion_box(window);

        window.display();
    }



       
}